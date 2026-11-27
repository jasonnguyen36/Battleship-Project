#ifndef SMART_H
#define SMART_H

#include "game_types.h"
#include "placement_policy.h"
#include <vector> 
#include <random>

class smartPlace : public PlacementPolicy{
    private: 
        std::mt19937 gen{std::random_device{}()}; // For middle fleets, main strat prio is the biggest ship
    public:
        bool turnHorizontal(); // Same one in random.h makes it easier to have something working 

        std::vector<ShipPlacement> place_fleet(const GameConfig& config) override;// gets the coordinates of our ships
};

#endif