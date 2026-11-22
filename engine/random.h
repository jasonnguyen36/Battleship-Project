#ifndef RANDOM_H
#define RANDOM_H

#include "game_types.h"
#include <vector> 
#include <random>

class RandomPlace {
    private:
        std::mt19937 gen{std::random_device{}()}; // uses the same random number generator
    public:
        bool turnHorizontal(); // Chooses if the ship is horizontal
    
        std::vector<Coord> cordPlace (const GameConfig& config); // Ship placements function using provided configurations  
};

#endif