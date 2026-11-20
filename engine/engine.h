#pragma once
#include "game_types.h"
#include "board.h"
#include "ships.h"

class Engine
{
public:
	explicit Engine(const GameConfig& cfg); // Again dont want this to be copy-initialized because then we will implicily convert breaking the engine object
	
	bool game_over() const; // We do not want to modify anyhting inside game over, this just tracks if the game is still going or ended.

private:

};