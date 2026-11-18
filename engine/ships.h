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
private:
    struct Ship 
    {
        ShipPlacement placement;
        int hits = 0;
        bool sunk() const;
    };

    GameConfig       cfg_;
    std::vector<Ship> ships_;
    std::vector<int>  occupancy_;
};