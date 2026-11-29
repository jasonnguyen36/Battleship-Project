#include "remote_match.h"
#include <sstream>

namespace
{
	// True if there's nothing left to read on our line, jsut got tired of writing it to veriofy line end
	bool nothing_left(std::istringstream& in)
	{
		std::string extra {};
		return !(in >> extra);
	}

    // Reading the shot send to target
	bool read_shot(std::istringstream& in, MatchEvent& me)
	{
        // Using the woinders of stringstream, we strip in to the actual compenent from like RESUILT 1 2 HIT to eahc variable
		std::string outcome {};
		in >> me.target.x >> me.target.y >> outcome;
		if (!in) return false;   

        // just outcome reporting
		if (outcome == "MISS")
		{
			me.outcome = ShotOutcome::Miss;
		}
		else if (outcome == "HIT")
		{
			me.outcome = ShotOutcome::Hit;
		}
        // Take out the length of the ship that is sunk
		else if (outcome == "SUNK")
		{
			me.outcome = ShotOutcome::Sunk;
			in >> me.sunkLength;
			if (!in) return false;   
		}
		else
		{
			return false;
		}

        // Return true if shot is read meaning there is nothing left in in
		return nothing_left(in);
	}
}

RemoteMatch::RemoteMatch(LineConnection& connection, const std::string& token, const std::string& bot, int board_size)
	: connection_(connection) , token_(token) , bot_(bot) , board_size_(board_size)
{}

// Receiving our remote connection line
Status RemoteMatch::receive(std::string& line)
{
    // Use staff provided code when possible and if we get bad status return that status
	Status s = connection_.readLine(line);
	if (s != Status::Ok) return s;

    // Similar methoid before to split to command
	std::istringstream in(line);
	std::string command {}; 
	in >> command;

    // We have a malformed line or incomplete line, if error we get bad arg, and if not we ay okay
	if (command.empty()) return Status::ProtocolError;
	if (command == "ERROR") return Status::InvalidArgument;
	return Status::Ok;
}

// Status to check whether the received line is what was expected
Status RemoteMatch::expect(const std::string& expected, std::string& line)
{
    // Similar to above just we return okay if same and server error if not, just so we know if server is malfunctioning
	Status s = receive(line);
	if (s != Status::Ok) return s;

    // Take the first part of command and check to see if server matches so we don't have server errors
	std::istringstream in(line);
	std::string command {};
	in >> command;

	if (command != expected) return Status::ProtocolError;
	return Status::Ok;
}

// Send and expect using expected for what were sending's expectred outcome and what we get
Status RemoteMatch::send_and_expect(const std::string& request, const std::string& expected, std::string& reply)
{
	Status s = connection_.writeLine(request);
	if (s != Status::Ok) return s;

	return expect(expected, reply);
}

// We have to start a match remotely and when starting we have a couple very improtant checks to do
Status RemoteMatch::start(MatchInfo& out)
{
    // Start takes the reply and the status of the output
	std::string reply {};
	Status s;

    // We havent actually been welcome to server so we send syn look-alike and server sends a syn-ack lookalike
	if (!welcomed_)
	{
        // Our status is okay if these two match their comparison
		s = send_and_expect("HELLO v1 " + token_, "WELCOME", reply);
		if (s != Status::Ok) return s;

        // We in now so were welcomed, have to flip this when we leave
		welcomed_ = true;
	}

    // Shove all the play line full of our variables 
	std::ostringstream play {};
	play << "PLAY BOT " << bot_ << " BOARD " << board_size_ << " " << board_size_;

    // Then we send our beautiful request usign staff code writeline and then expect that match
	s = send_and_expect(play.str(), "MATCH", reply);
	if (s != Status::Ok) return s;

	MatchInfo info;

    // Grab the reply for our word, the game id and the opponent
	std::istringstream match(reply);
	std::string match_word {};
	match >> match_word >> info.gameId >> info.opponent;

    // If something null we got a connection issue gg return PE
	if (!match || !nothing_left(match)) return Status::ProtocolError;

    // We should get config layer and our current reply line
	s = expect("CONFIG", reply);
	if (s != Status::Ok) return s;

    // config varaible creation from reply and split it out to our variables for use later
	std::istringstream config(reply);
	std::string config_word, game_id, board_word, fleet_word {};
	config >> config_word >> game_id >> board_word >> info.config.boardWidth >> info.config.boardHeight >> fleet_word;

    // We got a problem if we have a malformed config line
	if (!config || board_word != "BOARD" || fleet_word != "FLEET") return Status::ProtocolError;

    // ITerate through to the end of config to get the gleet length and then push to config fleetlengths
	int length {};
	while (config >> length)
	{
		info.config.fleetLengths.push_back(length);
	}

    //If not at the end of the config line then we have a protocol error or we have an empty things we just did
	if (!config.eof()) return Status::ProtocolError;
	if (info.config.fleetLengths.empty()) return Status::ProtocolError;

    // Assign our info to out and call it ay okay
	out = info;
	return Status::Ok;
}

// Place the fleet throug hthe server
Status RemoteMatch::placeFleet(const std::vector<ShipPlacement>& fleet)
{
	std::string reply {};
	Status s;

    // For each of our created ships then we go through them and place them according to specs,
    // and then place according to their origin
	for (const ShipPlacement& p : fleet)
	{
		std::string direction = "V";
		if (p.horizontal) direction = "H";

		std::ostringstream place;
		place << "PLACE " << p.length << " " << p.origin.x << " " << p.origin.y << " " << direction;

        // Send our place as our string and expect our okay and get the reply
		s = send_and_expect(place.str(), "OK", reply);
        // We're not good return error
		if (s != Status::Ok) return s;  
	}

    // Send the ready signal after ships are placed and get reply.
	return send_and_expect("READY", "BEGIN", reply);
}

// Our firing send just add FIRE command and the location to the string stream and send it out
Status RemoteMatch::fire(const Coord& shot)
{
	std::ostringstream line {};
	line << "FIRE " << shot.x << " " << shot.y;

	return connection_.writeLine(line.str());
}

// Go to the next event in the output of the line
Status RemoteMatch::nextEvent(MatchEvent& out)
{
    // Receive the line and if we dont get a nice status GG
	std::string line {};
	Status s = receive(line);
	if (s != Status::Ok) return s;

    // Take the string stream creating in of line and then shoot it over to command
	std::istringstream in(line);
	std::string command {};
	in >> command;

	MatchEvent me;

    // Just some decision making thats easily understandable at a glance
    // We need to update match event with out actual match event type so we can use it in engine
	if (command == "YOUR_TURN")
	{
		me.type = MatchEventType::YourTurn;
		if (!nothing_left(in)) return Status::ProtocolError;
	}
	else if (command == "RESULT")
	{
		me.type = MatchEventType::ShotResult;
		if (!read_shot(in, me)) return Status::ProtocolError;
	}
	else if (command == "INCOMING")
	{
		me.type = MatchEventType::IncomingShot;
		if (!read_shot(in, me)) return Status::ProtocolError;
	}
    // This is alittle harder to understand from looking just if we get gameover and thers not a null input or game finishing result 
    // Then somethign messed up and then we report to match event
	else if (command == "GAMEOVER")
	{
		std::string result {};
		in >> result >> me.reason;
		if (!in || !nothing_left(in)) return Status::ProtocolError;
		if (result != "WIN" && result != "LOSS") return Status::ProtocolError;

		me.type = MatchEventType::GameOver;
		me.won = (result == "WIN");
	}
	else
	{
		return Status::ProtocolError;   // a command we don't know obviously return an error
	}

	out = me;
	return Status::Ok;
}