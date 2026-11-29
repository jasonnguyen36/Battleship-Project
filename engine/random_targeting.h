#pragma once

#include "targeting_policy.h"
#include <random> 

class RandomTargeting : public TargetingPolicy {
    public:
        // Constructor, takes in seed (non-negative) to generate randomness
        explicit RandomTargeting(unsigned int seed);

        // Chooses random unseen coordinate. InvalidArgument if no targets left
        Status choose(const BoardSnapshot& theirs, Coord& out) override;
    
    private:
        // Random number generator
        std::mt19937 rng_;
};