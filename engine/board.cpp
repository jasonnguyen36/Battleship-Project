#include "board.h"
#include <cassert>

Board::Board(int w, int h, CellState initial) : w_(w), h_(h), cells_(w * h, initial) // <- Calling this out, we should sanitize creation earlier sicne negative of w or h or 2.1 billion will crash vector stuff later 
{
	assert(w > 0 && h > 0); // addresses above for debugging
}

CellState Board::at(Coord c) const 
{
	assert(inBounds(c));
	return cells_[index(c)];
}

void Board::set(Coord c, CellState s) 
{
	assert(inBounds(c));
	cells_[index(c)] = s;
}