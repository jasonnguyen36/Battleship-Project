#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

#include "store.h"

#include <httplib.h>
#include <nlohmann/json.hpp>

// Okay this is all polisehd ot be easier to read, reused string ltierals are no in variables and we have ints for the protocls labelling them.
// Shortens the fetch to a tempalti check using a helper function to shorten the file.

// Just feeding NLohmann the fields lists such as the types of shot outcomes to seralize and the type of game outcomes to serialize
// So simply kind of like the enum to server protoco, is where im hgoing with the serialziation so SO::Miss turns into MISS in seralizations etc...
NLOHMANN_JSON_SERIALIZE_ENUM(ShotOutcome, { { ShotOutcome::Miss, "MISS" }, { ShotOutcome::Hit, "HIT" }, { ShotOutcome::Sunk, "SUNK" } })
NLOHMANN_JSON_SERIALIZE_ENUM(GameOutcome, { { GameOutcome::Win, "WIN" }, { GameOutcome::Loss, "LOSS" } })

// Serializing and deserializing of the objects to json keys using t and from json funcs from macro
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Coord, x, y)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ShipPlacement, length, origin, horizontal)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GameConfig, boardWidth, boardHeight, fleetLengths)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ShotRecord, turn, mine, target, outcome, sunkLength)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GameRecord, gameId, player, opponent, config, myFleet, shots, outcome, endReason)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlayerProfile, name, wins, losses, shotsFired, shotsHit)

// Definitions of strign literals to prevent magic strigns and magic nubmers for readability
const std::string API_PATH = "/api/v1/";
const std::string JSON_TYPE = "application/json";
const int HTTP_OK = 200; 
const int HTTP_SAVED = 204; 
const int HTTP_NOT_FOUND = 404;
const int TIMEOUT = 5;

// So we obviously have multipel object types so we do have to tempalte this
template <typename T>
class CloudStore : public Store<T>
{
    public:
	
    CloudStore(const std::string& host, int port, const std::string& token, const std::string& collection) : client_(host, port), path_(API_PATH + collection)
	{
		client_.set_default_headers({ { "Authorization", "Bearer " + token } });
		client_.set_connection_timeout(TIMEOUT); // throw in the towel w/ 5 seconds if the server isn't there
	}

    // Start implementing the store.h stuff in here so:
    
    // Put is just storing a body as our record type and then making an http request with storage path 
    // subdir of our safe id, and then dumpping PUT we need the application/json to specify JSON body tyoe
    Status put(const std::string& id, const T& record) override
	{
		std::string body = nlohmann::json(record).dump();
		return check(client_.Put(url(id), body, JSON_TYPE), HTTP_SAVED);
	}

	Status get(const std::string& id, T& out) const override { return fetch(url(id), out); }
	Status getAll(std::vector<T>& out) const override { return fetch(path_, out); }

	Status remove(const std::string& id) override { return check(client_.Delete(url(id)), HTTP_SAVED); }

    private:

    // Simple replace to safe id from otu bad ids since only letters digits and _ - and convert to url so just slice it and change bad inputs to underscore  
    // This way the server will actually take our info not some shenanigans
    std::string url(std::string id) const
	{
		auto not_allowed = [](unsigned char c) { return !std::isalnum(c) && c != '_' && c != '-'; };
		std::replace_if(id.begin(), id.end(), not_allowed, '_');
		return path_ + "/" + id;
	}

	static Status check(const httplib::Result& reply, int expected)
	{
		if (!reply) return Status::NetworkError;
		if (reply->status == expected) return Status::Ok;
		if (reply->status == HTTP_NOT_FOUND) return Status::NotFound;
		return Status::InvalidArgument;
	}

    template <typename Out>
	Status fetch(const std::string& path, Out& out) const
	{
		httplib::Result reply = client_.Get(path);
		Status s = check(reply, HTTP_OK);
		if (s != Status::Ok) return s;

		try { out = nlohmann::json::parse(reply->body).template get<Out>(); }
		catch (const nlohmann::json::exception&) { return Status::ProtocolError; } 
		return Status::Ok;
	}

	mutable httplib::Client client_; // we need to force mutability sicne even though get() is const our request changes connection to client so...
    std::string path_; // Like our /api/v1/games just where were accessing/storing

};