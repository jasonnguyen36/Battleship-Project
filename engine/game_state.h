#pragma once
#include "game_types.h"
#include "match.h"
#include "board.h"
#include "ships.h"
#include <vector>

// This is what our game currently looks likes
class GameState
{
    public:

    // Once we know the config we can actually make the GameState with every fresh match
    explicit GameState(const GameConfig& cfg);

    Status place_fleet(const std::vector<ShipPlacement>& fleet);

    Status apply(const MatchEvent& me);

    BoardSnapshot mine() const;

    BoardSnapshot theirs() const;

    private:

	Status record_my_s(const MatchEvent& e);    
	Status record_their_s(const MatchEvent& e);  

	GameConfig cfg_;
	Board my_board_;   
	Ships my_ships_;      
	Board their_board_;  
    // We dont actually need their ships since we never know obviously or we can jsut cheat
};