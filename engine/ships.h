#pragma once
#include "game_types.h"
#include <vector>
#include <cassert>
#include <optional>

class Ships 
{
public:
    // We need to knwo how many ships are placed so we can call from placement strats
	explicit Ships(const GameConfig& cfg); // we dont want this beign copy-initted to a different type this would be very bad

    // Returns true if places false if not this is so we can place ships inside the ship vector
	bool place(const ShipPlacement& p);

    // Are we done placing ships yet? just so we can flag the next game stage
	bool all_placed() const;               

    // An outcome data strcutre if the shot is received and where
	ShotOutcome receive_shot(Coord c);

    // Determiens whether all ships are sunk, basically a win or loss flag
	bool all_sunk() const;

    // Is part of a ship on this cell? c must be on the board!
    bool occupied(Coord c) const;

    // Is the ship on this cell sunk? false if there's no ship here therefore, c must be on the board. Huzah!
    bool sunk_at(Coord c) const;

private:

    // Our actual ship it jsut tell us where placement is the hits it has and if its sunk or not so we can determine other flags such as wehn game ends or strategies.
    struct Ship 
    {
        ShipPlacement placement {};
        int hits {};
        bool sunk() const 
        {
            assert(hits <= placement.length); // IK this is weird but if we shoot same spot twice then thats an issue, should be handled as a miss upstream
            return hits == placement.length;
        };

        // Better than passign it as a reference and feedign cells as a poitner
        ShotOutcome take_hit()
        {
            ++hits;
            return sunk() ? ShotOutcome::Sunk : ShotOutcome::Hit;
        }

    };

    // So we have a degenerate triangel so we're going to do some shenanigans with the oriigin and our sedcond r1, c1 point so we can find if pieces fit
    struct Span { int x0, y0, x1, y1; };
    
    Span span(const ShipPlacement& p) const;

    // just converts x and y to our ship_at_ uisable index for easy conversion and prevention of math at every call site
    int index(int x, int y) const;

    // are we in bounds? good for checking if the ship fits within our board
    bool in_bounds(const Span& s) const;

    // make sure there are no ships there, using the handy dandy has_value()
    bool is_clear(const Span& s) const;

    // Needed a fits helper to see if the boat fits before placing piece in the board
    bool fits(const ShipPlacement& p) const;

    // Make a copy of cfg since we dont want undefined behavior
    GameConfig cfg_;

    // We need a flat vector of ships to placement purposes and to know where one is
    std::vector<Ship> ships_;

    // The amount of spaces the ships actually occupies and where in a 1d grid
    std::vector<std::optional<int>> ship_at_; // wrap an optional so we dont need to init in cosntrcutor of ships, this way we dont need sentinel values
};