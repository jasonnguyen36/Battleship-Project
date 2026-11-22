#ifndef SMART_H
#define SMART_H

#include "game_types.h"
#include <vector> 
#include <random>

class smartPlace {
    private: 
        std::mt19937 gen{std::random_device{}()}; // For middle fleets, main strat prio is the biggest ship
    public:
        bool turnHorizontal(); // Same one in random.h makes it easier to have something working 

        std::vector<Coord> smartCord (const GameConfig& config); // gets the coordinates of our ships
};

#endif