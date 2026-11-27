#ifndef RANDOM_H
#define RANDOM_H

#include "placement_policy.h"
#include "game_types.h"
#include <vector> 
#include <random>

class RandomPlace : public PlacementPolicy{
    private:
        std::mt19937 gen{std::random_device{}()}; // uses the same random number generator
    public:
        bool turnHorizontal(); // Chooses if the ship is horizontal
    
        std::vector<ShipPlacement> place_fleet(const GameConfig& config) override; // Ship placements function using provided configurations  
};

#endif