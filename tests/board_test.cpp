#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "board.h"
#include "util.h"

TEST(Board, BoardOutBounds)
{
	Board five_board(5, 5, CellState::Water);
	Coord c { 6, 6 };
	bool is_in = five_board.in_bounds(c);

	EXPECT_EQ(is_in, false);
}

TEST(Board, InBounds)
{
	Board six_board(6, 6, CellState::Water);
	Coord c{ 5, 5 };
	bool is_in = six_board.in_bounds(c);

	EXPECT_EQ(is_in, true); // I learned that EXPECT_TRUE / EXPECT_FALSE is a thing so stuff after this uses that
	// I think this is more readable though for these specific tests
}

TEST(Board, InBoundsEdges)
{
	Board b(3, 7, CellState::Water); 

	EXPECT_TRUE(b.in_bounds(Coord{ 0, 0 }));
	EXPECT_TRUE(b.in_bounds(Coord{ 2, 6 }));

	EXPECT_FALSE(b.in_bounds(Coord{ 3, 0 }));
	EXPECT_FALSE(b.in_bounds(Coord{ 0, 7 }));

	EXPECT_FALSE(b.in_bounds(Coord{ -1, 0 }));
	EXPECT_FALSE(b.in_bounds(Coord{ 0, -1 }));

	EXPECT_FALSE(b.in_bounds(Coord{ 6, 2 }));
}

TEST(Board, atTest)
{
	Board b(7, 7, CellState::Water);

	// see if eachj in a 7x7 board is actually water
	for (int y = 0; y < 7; ++y)
	{
		for (int x = 0; x < 7; ++x)
		{
			EXPECT_EQ(b.at(Coord{ x, y }), CellState::Water);
		}
	}

	// testing to see if whjat we pass through works
	Board unknown_board(3, 7, CellState::Unknown);
	EXPECT_EQ(unknown_board.at(Coord{ 2, 6 }), CellState::Unknown);
}

TEST(Board, setTest)
{
	Board b(7, 7, CellState::Water);

	// Simulate a hit on the board
	b.set(Coord{ 1, 6 }, CellState::Hit);
	EXPECT_EQ(b.at(Coord{ 1, 6 }), CellState::Hit);

	// Check to see if every otehr square is actually still water
	for (int y = 0; y < 7; ++y)
	{
		for (int x = 0; x < 7; ++x)
		{
			if (x == 1 && y == 6) continue;
			EXPECT_EQ(b.at(Coord{ x, y }), CellState::Water) << "at (" << x << ", " << y << ")";
		}
	}

	// change it again to see if it actuall overwrites the board
	b.set(Coord{ 1, 6 }, CellState::Miss);
	EXPECT_EQ(b.at(Coord{ 1, 6 }), CellState::Miss);
}