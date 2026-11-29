#pragma once
#include "game_types.h"
#include "match.h"
#include "game_view.h"
#include "placement_policy.h"
#include "targeting_policy.h"
#include "store.h"
#include <string>

class Engine
{
public:
	Engine(Match& match, GameView& view, PlacementPolicy& placement, TargetingPolicy& targeting,
	       Store<GameRecord>& games, Store<PlayerProfile>& profiles, const std::string& player);

	Status play();

private:

// Current match, the view, and targetting for the game
	Match& match_; // match.h defiens this with all the helpers including start etc...
	GameView& view_; // constains rendering helpers 
	PlacementPolicy& placement_; 
	TargetingPolicy& targeting_;

	Store<GameRecord>& games_;
	Store<PlayerProfile>& profiles_;
	std::string player_;

	Status save_game(const GameRecord& record);
};