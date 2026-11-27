#pragma once
#include "game_types.h"
#include "match.h"
#include "line_connection.h"
#include <string>
#include <vector>

// Playing the remote match against the remote server or local jar through the LC file from  staff files
class RemoteMatch : public Match
{
public:

    // Out constriuctor for our connect, the token string, the bot and the size of our board
    RemoteMatch(LineConnection& connection, const std::string& token, const std::string& bot, int board_size);

    // Some output match info for the start of the game
	Status start(MatchInfo& out) override;

    // Placing the fleet (fron Cody's portion)
	Status placeFleet(const std::vector<ShipPlacement>& fleet) override;
	
    // Fire the shot towards a coord 
    Status fire(const Coord& shot) override;

    // The next possible event from our match to be used
	Status nextEvent(MatchEvent& out) override;

private:
	
	Status receive(std::string& line);

	
	Status expect(const std::string& expected, std::string& line);

	
	Status send_and_expect(const std::string& request, const std::string& expected, std::string& reply);

	LineConnection& connection_;
	std::string token_;
	std::string bot_;
	int board_size_;
	bool welcomed_ = false;  
};