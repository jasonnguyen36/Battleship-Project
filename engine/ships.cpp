#include "ships.h"
#include <algorithm>

// Create a ship object to be placed on board for each game played
Ships::Ships(const GameConfig& cfg) : cfg_(cfg), ship_at_(cfg.boardWidth * cfg.boardHeight) {}

// Determines the span direction and length of a ship
Ships::Span Ships::span(const ShipPlacement& p) const
{
	const int after_o { p.length - 1 }; // minus one since 0 indexxed and we need this to get c or r after origin

	// We need to know if we lay the ship out to the horizontal or verticle so these ints will determine the stretch of the ship alog nan axis
	const int x_after = p.horizontal ? after_o : 0;
	const int y_after = p.horizontal ? 0 : after_o;

	// obviously just origin so we can calcualte offsets in place!
	const int x0 { p.origin.x };
	const int y0 { p.origin.y };

	// the span of the row or column based on orientation sop we can determien if this ship fits
	const int x1 { x0 + x_after };
	const int y1 { y0 + y_after };

	return Span { x0, y0, x1, y1 };
}

int Ships::index(int x, int y) const
{
	return y * cfg_.boardWidth + x; // multiply by amount of cells in the row by how many rows and then add our offset from origin for easy arithmetic conversion
}

bool Ships::in_bounds(const Span& s) const
{
	// We need to return false and reprompt or modulate whatever is placing ships outside of the board so this will be a nice preventative method later
	// specifically for use in ships but if we set it and its not inboudns we can use this, Cody take notes of these helpers
	if (s.x0 < 0 || s.y0 < 0) return false;
	if (s.x1 >= cfg_.boardWidth)  return false;
	if (s.y1 >= cfg_.boardHeight) return false;
	return true;
}

// Suprisingly not a O(n^2) masterpiece since one of thbem will be 1, meanign its O(n) :) happy days, for horizontal y0 == y1, and verticle x0 == x1
bool Ships::is_clear(const Span& s) const
{
	for (int y = s.y0; y <= s.y1; ++y)
	{
		// for the span of xs and ys of placed area we need to check the spots of the grid to see if theres a ship
		for (int x = s.x0; x <= s.x1; ++x)
		{
			// Told you this would come in handy :) if grid spot has value cant place
			if (ship_at_[index(x, y)].has_value()) return false;
		}
	}

	return true;
}

// Determines if the ship fits within board and does not overlap a ship so that the user or caller can replace
bool Ships::fits(const ShipPlacement& p) const
{
	if (p.length <= 0) return false;
	
	const Span s = span(p);

	// I assign this to a bool for readability extra line but less trace confusion
	bool does_fit { in_bounds(s) && is_clear(s) };

	return does_fit;
}

// Place the ship and push it back to the ships vector for safe keeping. Uses same loop as is_clear but just writes ship index to the ship_at_ vector
bool Ships::place(const ShipPlacement& p)
{
	if (!fits(p)) return false;

	const int ship_i = static_cast<int>(ships_.size());

	// gotta add the ship to the ships_ vector which woudl look like: ships_ = [ Ship{ {3,(0,0),true}, hits=0 } ]
	ships_.push_back(Ship { p, 0 } );

	const Span s = span(p);
	for (int y = s.y0; y <= s.y1; ++y)
	{
		// for the span of xs and ys of placed area we need to check the spots of the grid to see if theres a ship
		for (int x = s.x0; x <= s.x1; ++x)
		{
			// Told you this would come in handy :) place gird location so like if horizontal ship_at_ = [ 0, 0, 0, _, _, _, _, _, _, _, ... ]
			ship_at_[index(x, y)] = ship_i;
		}
	}
	
	return true;
}

// helper boolean to see if all our ships are sunk and the otehr team wins
// I did some cleanup to save space and make orals easier to deal with, using inline lambda to compress to 5 lines
bool Ships::all_sunk() const
{
	// No ships yet means nobody has lost
	return !ships_.empty() && std::all_of(ships_.begin(), ships_.end(), [](const Ship& s) { return s.sunk(); });
}

// are all of our ships placed? then our ships length sohuld be equal to the length of our config fleet
bool Ships::all_placed() const
{
	if (ships_.size() != cfg_.fleetLengths.size()) return false;

	return true;
}

// Receiving a shot using the cell position and ships at a specific point to ipdate the hits or misses of a player with returnign hit or miss.
ShotOutcome Ships::receive_shot(Coord c)
{

	const std::optional<int> ship_i = ship_at_[index(c.x, c.y)]; // we need the optional because the ships vector could have no integer at a place
	// This is dangerous to reerence without backup... so we use optional

	if (!ship_i) return ShotOutcome::Miss; // If theres no ship placement at that index then we missed so return it to the caller

	return ships_[*ship_i].take_hit(); // Return whichever ship in ships took the hit as a hit to the ship, we need to gaurd agaisnt illegal shots at caller
}

bool Ships::occupied(Coord c) const
{
	assert(in_bounds(Span{ c.x, c.y, c.x, c.y }));   // Just this cell from this cell to this cell
	return ship_at_[index(c.x, c.y)].has_value(); // We occupied in here!
}

bool Ships::sunk_at(Coord c) const
{
	assert(in_bounds(Span{ c.x, c.y, c.x, c.y }));
	const std::optional<int> ship_i = ship_at_[index(c.x, c.y)]; // schrodingers ship, just the index of our ship at ship at
	if (!ship_i) return false; // uh oh no ship
	return ships_[*ship_i].sunk(); // Is the ship here sunk?
}