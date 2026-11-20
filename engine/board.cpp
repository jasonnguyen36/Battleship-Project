#include "board.h"
#include <cassert>

Board::Board(int w, int h, CellState initial) : w_(w), h_(h), cells_(w * h, initial) // <- Calling this out, we should sanitize creation earlier sicne negative of w or h or 2.1 billion will crash vector stuff later 
{
	assert(w > 0 && h > 0); // addresses above for debugging
}

bool Board::in_bounds(Coord c) const
{
	// Splitting the return to two if statement about if a cell is in bounds between row and columns for readability
	if (c.x < 0 || c.x >= w_) return false;
	if (c.y < 0 || c.y >= h_) return false;

	// If we're all good then we return true for the assertions
	return true;
}

CellState Board::at(Coord c) const 
{
	assert(in_bounds(c));
	return cells_[index(c)];
}

void Board::set(Coord c, CellState s) 
{
	assert(in_bounds(c));
	cells_[index(c)] = s;
}