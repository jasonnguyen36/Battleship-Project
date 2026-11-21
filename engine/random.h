#ifndef RANDOM.H
#define RANDOM.H

#include "game_types.h"
#include <vector> 
#include <random>

class RandomPlace {
    private:
        std::mt19937 gen{std::random_device{}()}; // uses the same random number generator
    public:
        bool HorizontalShip (); // Chooses if the ship is horizontal
    
        std::vector<Coord> cordPlace (const gameConfig& config); // Ship placements function using provided configurations  
};

#endif