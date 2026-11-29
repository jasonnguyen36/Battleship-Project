#pragma once

#include "targeting_policy.h"
#include <random> 
#include <vector>

class SmartTargeting : public TargetingPolicy {
    public:
        // Constructor, takes in seed (non-negative) to break ties in target mode
        explicit SmartTargeting(unsigned int seed);

        // Chooses the next cell to fire at into out. InvalidArgument if none are left
        Status choose(const BoardSnapshot& theirs, Coord& out) override;
    
    private:
        // Random number generator
        std::mt19937 rng_;

        // For target mode, cells next to hit or in line if 2 hits
        std::vector<Coord> targetOptions(const BoardSnapshot& theirs) const;

        // For hunt mode, clockwise checkerboard order
        static std::vector<Coord> spiralOrder(int width, int height);

        // True if (x, y) is on the board and hasn't been fired at
        static bool isTarget(const BoardSnapshot& theirs, int x, int y);

        // Picks cell at random in target mode
        Coord pickRandom(const std::vector<Coord>& targets);
};