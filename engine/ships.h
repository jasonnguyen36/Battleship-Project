#pragma once
#include "game_types.h"

class Ships 
{
public:
	explicit Ships(const GameConfig& cfg);

	bool place(const ShipPlacement& p);
	bool complete() const;               

	ShotOutcome receiveShot(Coord c);
	bool allSunk() const;
};