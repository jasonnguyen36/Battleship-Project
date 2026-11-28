#include "random_targeting.h"
#include <vector>

// Initialize rng with seed
RandomTargeting::RandomTargeting(unsigned int seed) : rng_(seed) {}

Status RandomTargeting::choose(const BoardSnapshot& theirs, Coord& out) {
    std::vector<Coord> available_cells;

    // Populate available_cells vector with cells that were never fired at (unknown)
    // .at uses cells[y * width + x], better to iteratre through y in the outer loop
    for (int y=0; y<theirs.height; y++) {
        for (int x=0; x<theirs.width; x++) {
            if (theirs.at(x,y) == CellState::Unknown) {
                available_cells.push_back(Coord{x,y});
            }
        }
    }

    // If no available cells are left, returns InvalidArgument
    // Should only happen when board is full
    if (available_cells.empty()) {
        return Status::InvalidArgument;
    }

    // Uniform distribution for the available cells
    // .size() return size_t, static_cast needed
    std::uniform_int_distribution<int> distribution(0, static_cast<int>(available_cells.size()) - 1);

    int random_index = distribution(rng_);

    // Select random cell from the available ones and assign its coordinate to out, return Ok
    out = available_cells[random_index];
    return Status::Ok;
}