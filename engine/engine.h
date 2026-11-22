#pragma once
#include "game_types.h"
#include "board.h"
#include "ships.h"

class Engine
{
public:
	Engine(Match& match, GameView& view, PlacementPolicy& placement, TargetingPolicy& targeting);

	Status play();

private:

// Current match, the view, and targetting for the game
	Match& match_; // match.h defiens this with all the helpers including start etc...
	GameView& view_; // constains rendering helpers 
	PlacementPolicy& placement_; 
	TargetingPolicy& targeting_;
};