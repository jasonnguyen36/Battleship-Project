#pragma once
#include "game_types.h"

class TargetingPolicy
{
public:
	virtual ~TargetingPolicy() = default;

	// Picks the next cell to fire at, given everything revealed so far matching Cody's work
	virtual Coord choose(const BoardSnapshot& theirs) = 0;
};