#pragma once
#include "game_types.h"

class TargetingPolicy
{
public:
	virtual ~TargetingPolicy() = default;

	// Picks the next cell to fire at, given everything revealed so far matching Cody's work, no longer returns coords due to possible failure (returns status)
	virtual Status choose(const BoardSnapshot& theirs, Coord& out) = 0;
};