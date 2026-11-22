#pragma once
#include "game_types.h"
#include "board.h"
#include "ships.h"

class Engine
{
public:
	enum class Player { You, Opponent };

	explicit Engine(const GameConfig& cfg); // Again dont want this to be copy-initialized because then we will implicily convert breaking the engine object
	
	Status fire(Player shooter, Coord target, ShotOutcome& outcome);

	Player turn() const { return turn_; }
	bool   game_over() const; // We do not want to modify anyhting inside game over, this just tracks if the game is still going or ended.

private:

	struct Side
	{
		Board board;
		Ships ships;
	};

	static Player other(Player p);

	Side& side(Player p); // need cosnt for non modifying thigns since cosnt and non-const can't go together sicne coimpielr looks at const only

	const Side& side(Player p) const; // Need this for game over and snapshot read only so we dont see it as trying to modify const objects... 
	
	GameConfig cfg_;
	
	Side player_;
	Side enemy_;
	
	Player turn_ 
	{ 
		Player::You 
	};

};