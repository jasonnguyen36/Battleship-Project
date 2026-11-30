#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

#include "store.h"



#include <httplib.h>
#include <nlohmann/json.hpp>

// Bear with me hear a lot of this is from github readmes and is duct taped together

// Just feeding NLohmann the fields lists such as the types of shot outcomes to seralize and the type of game outcomes to serialize
// So simply kind of like the enum to server protoco, is where im hgoing with the serialziation so SO::Miss turns into MISS in seralizations etc...
NLOHMANN_JSON_SERIALIZE_ENUM(ShotOutcome, { { ShotOutcome::Miss, "MISS" }, { ShotOutcome::Hit, "HIT" }, { ShotOutcome::Sunk, "SUNK" } })
NLOHMANN_JSON_SERIALIZE_ENUM(GameOutcome, { { GameOutcome::Win, "WIN" }, { GameOutcome::Loss, "LOSS" } })

// Serializing and deserializing of the objects to jason keys using t and from json funcs from macro
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Coord, x, y)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ShipPlacement, length, origin, horizontal)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GameConfig, boardWidth, boardHeight, fleetLengths)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ShotRecord, turn, mine, target, outcome, sunkLength)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GameRecord, gameId, player, opponent, config, myFleet, shots, outcome, endReason)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlayerProfile, name, wins, losses, shotsFired, shotsHit)

// So we obviously have multipel object types so we do have to tempalte this
template <typename T>
class CloudStore : public Store<T>
{
    public:
    CloudStore(const std::string& host, int port, const std::string& token, const std::string& collection) : client_(host, port), path_("/api/v1/" + collection)
	{
		client_.set_default_headers({ { "Authorization", "Bearer " + token } });
		client_.set_connection_timeout(5); // throw in the towel w/ 5 seconds if the server isn't there
	}

    // Start implementing the store.h stuff in here so:
    
    // Put is just storing a body as our record type and then making an http request with storage path 
    // subdir of our safe id, and then dumpping PUT we need the application/json to specify JSON body tyoe
    Status put(const std::string& id, const T& record) override
	{
		nlohmann::json body = record;
		return status_of(client_.Put(url(id), body.dump(), "application/json"), 204);
	}

	Status get(const std::string& id, T& out) const override { return fetch(url(id), out); }

	Status getAll(std::vector<T>& out) const override { return fetch(path_, out); }

	Status remove(const std::string& id) override { return status_of(client_.Delete(url(id)), 204); }

    private:

    // Simple replace to safe id from otu bad ids since only letters digits and _ - and convert to url so just slice it and change bad inputs to underscore  
    // This way the server will actually take our info not some shenanigans
    std::string url(std::string id) const
	{
		auto not_allowed = [](unsigned char c) { return !std::isalnum(c) && c != '_' && c != '-'; };
		std::replace_if(id.begin(), id.end(), not_allowed, '_');
		return path_ + "/" + id;
	}

    // jsut what our server response comes back as and what that means we got hit with jsut makes error checking easier
    static Status status_of(const httplib::Result& reply, int expected)
	{
        // if we get no reply or if its not what we expected its invalid and if 404 we can't find it
		if (!reply) return Status::NetworkError; // no answer at all
		if (reply->status == expected) return Status::Ok;
		if (reply->status == 404) return Status::NotFound;
		return Status::InvalidArgument; // the server refused what we sent
	}

    template <typename Out>
	Status fetch(const std::string& path, Out& out) const
	{
		auto reply = client_.Get(path);

		Status s = status_of(reply, 200);
		if (s != Status::Ok) return s;

		try
		{
			out = nlohmann::json::parse(reply->body).template get<Out>();
			return Status::Ok;
		}
		catch (const nlohmann::json::exception&)
		{
			return Status::ProtocolError;
		}
	}

	mutable httplib::Client client_; // we need to force mutability sicne even though get() is const our request changes connection to client so...
    std::string path_; // Like our /api/v1/games just where were accessing/storing

};