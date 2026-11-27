#include "smart_targeting.h"

// Directions: right, down, left, up
static const int DX[4] = {1, 0, -1, 0};
static const int DY[4] = {0, 1, 0, -1};

std::vector<Coord> SmartTargeting::targetOptions(const BoardSnapshot& theirs) const {
    const int w = theirs.width;
    const int h = theirs.height;

    // True if (x, y) is on the board and has state s
    auto isState = [&](int x, int y, CellState s) {
        return x >= 0 && x < w && y >= 0 && y < h && theirs.at(x, y) == s;
    };

    std::vector<bool> resolved(w * h, false);  // vector distinguishing sunk cells from rest
    std::vector<Coord> sideOptions;            // cells at end of two inline hits
    std::vector<Coord> neighborOptions;        // cells surrounding lone hit

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            // Only does rest of for loop if is a hit and is not part of a sunken ship
            if (theirs.at(x, y) != CellState::Hit) continue; // if not a hit continue
            if (resolved[y * w + x]) continue;   // if already part of a sunk ship continue

            bool foundLine = false;
            bool foundSunk = false;
            std::vector<Coord> ends;

            // Check the horizontal line (d = 0) and the vertical line (d = 1) for inline hits
            for (int d = 0; d < 2 && !foundSunk; d++) {
                // Go forward through neighboring hits until one isn't a hit
                int fx = x, fy = y;
                while (isState(fx + DX[d], fy + DY[d], CellState::Hit)) { fx += DX[d]; fy += DY[d]; }

                // Backwards
                int bx = x, by = y;
                while (isState(bx - DX[d], by - DY[d], CellState::Hit)) { bx -= DX[d]; by -= DY[d]; }

                // The cells just past each end of the line
                int ax = fx + DX[d], ay = fy + DY[d];
                int zx = bx - DX[d], zy = by - DY[d];

                bool isLine = (fx != bx || fy != by);   // Is true if either of them not equal
                bool sunkAtEnd = isState(ax, ay, CellState::Sunk) || isState(zx, zy, CellState::Sunk); // True if sunk at end so no further hits

                // Line ending in sunk cell is a dead ship, add to vector of resolved
                // Sunk right next to single hit is 2 long ship
                if (sunkAtEnd && (isLine || !foundLine)) {
                    foundSunk = true;
                    for (int px = bx, py = by; ; px += DX[d], py += DY[d]) {
                        resolved[py * w + px] = true;
                        if (px == fx && py == fy) break;
                    }
                    break; // Break if sunk found
                }
                
                // Only gets here if hits in line and no sunk at end
                if (isLine) {
                    foundLine = true;
                    //Adds each end of the line to target options vector if isTarget is true
                    if (isTarget(theirs, ax, ay)) ends.push_back(Coord{ax, ay});
                    if (isTarget(theirs, zx, zy)) ends.push_back(Coord{zx, zy});
                }
            }

            if (foundSunk) continue;   // ship is done, nothing to add

            if (foundLine && !ends.empty()) {
                // 2+ hits: shoot one of the ends
                sideOptions.insert(sideOptions.end(), ends.begin(), ends.end());
            } else {
                // Lone hit or a line blocked at both ends: try its 4 neighbors, check all 4 neighbors to see if they are targets
                for (int d = 0; d < 4; d++) {
                    if (isTarget(theirs, x + DX[d], y + DY[d])) {
                        neighborOptions.push_back(Coord{x + DX[d], y + DY[d]});
                    }
                }
            }
        }
    }

    if (!sideOptions.empty()) return sideOptions;
    return neighborOptions;  // empty means every hit is resolved and goes to hunt mode
}

bool SmartTargeting::isTarget(const BoardSnapshot& theirs, int x, int y) {
    // checks if it is a valid target, within the range and unknown
    return x >= 0 && x < theirs.width &&
           y >= 0 && y < theirs.height &&
           theirs.at(x, y) == CellState::Unknown;
}