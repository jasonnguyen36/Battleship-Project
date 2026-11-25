#pragma once
#include "game_types.h"
#include <vector>

class PlacementPolicy
{
public:
	virtual ~PlacementPolicy() = default;

	// Returns our full cfg based fleet so we cant match to Cody's policy code
	virtual std::vector<ShipPlacement> place_fleet(const GameConfig& cfg) = 0;
};