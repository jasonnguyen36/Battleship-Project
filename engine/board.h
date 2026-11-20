#pragma once
#include "game_types.h"
#include <vector>

class Board {
	/* w x h grid of cell states is the best way to do this, we dotn want it owning ships either since we need live detection etc...*/
public:
	// Constrcutor for initializing our board from engine fillign them with water initially
	explicit Board(int w, int h, CellState intitial);

	// We dont want to change width and height after the game is made that would be really bad
	// So we have to use getters unfortunately for safety in my opinion
	int w() const { return w_; }
	int h() const { return h_; }

	// Are we in bounds? good for bad input sanitization later
	bool in_bounds(Coord c) const;

	// We have to get and set our cellstates in the board
	CellState at(Coord c) const;
	void set(Coord c, CellState s);

private:

	// useful for math in the index of our coord plane snce 2 y at 0 woudl return 0 plus x
	// [][] here -> [][]
	// [][][][]
	int index(Coord c) const { return c.y * w_ + c.x; }

	int w_;
	int h_;
	std::vector<CellState> cells_;
};