#include <gtest/gtest.h>

#include <vector>

#include "ships.h"

// MAkign this a hleper so we dont have to set the config and length at every single line 
// default to empty ships so i dont need to type {} 9 million times
static GameConfig make_config(int w, int h, std::vector<int> ships = {})
{
	GameConfig cfg;
	cfg.boardWidth = w;
	cfg.boardHeight = h;
	cfg.fleetLengths = ships;
	return cfg;
}

TEST(Ships, PlaceInBounds)
{
	Ships ships(make_config(10, 10));

	EXPECT_TRUE(ships.place(ShipPlacement{ 3, Coord{ 0, 0 }, true }));   // horizontal, top left ship
	EXPECT_TRUE(ships.place(ShipPlacement{ 3, Coord{ 9, 7 }, false }));  // vertical ship, touching bottom right of the board
}

TEST(Ships, PlaceOffBoard)
{
	Ships ships(make_config(10, 10));

	// Place will return false if nothign was placed, which is useful when we call from smart oir random place

	EXPECT_FALSE(ships.place(ShipPlacement{ 3, Coord{ 8, 0 }, true }));   // ship runs off the right edge of the board
	EXPECT_FALSE(ships.place(ShipPlacement{ 3, Coord{ 0, 8 }, false }));  // runs off the bottom edge opf the board
	EXPECT_FALSE(ships.place(ShipPlacement{ 3, Coord{ -1, 0 }, true }));  // starts off the left edge of the board
	EXPECT_FALSE(ships.place(ShipPlacement{ 3, Coord{ 0, -1 }, false })); // starts off the top edge of the board
}

// Test to see if the false is detected for bad length palcement
TEST(Ships, PlaceBadLength)
{
	Ships ships(make_config(10, 10));

	// zeros and negatives are gaurded against! Eureka!
	EXPECT_FALSE(ships.place(ShipPlacement{ 0, Coord{ 0, 0 }, true }));
	EXPECT_FALSE(ships.place(ShipPlacement{ -2, Coord{ 0, 0 }, true }));
}

// We have to make sure that the ships palced do not overlap and return false when they do
TEST(Ships, PlaceOverlap)
{
	Ships ships(make_config(10, 10));

	ASSERT_TRUE(ships.place(ShipPlacement{ 3, Coord{ 0, 0 }, true }));   

	EXPECT_FALSE(ships.place(ShipPlacement{ 3, Coord{ 1, 0 }, false })); 
	EXPECT_TRUE(ships.place(ShipPlacement{ 3, Coord{ 0, 1 }, true }));  
}

// Place the ships on a non square board that has shorter length than width
TEST(Ships, PlaceNonSquareTall)
{
	Ships ships(make_config(3, 7));

	EXPECT_TRUE(ships.place(ShipPlacement{ 7, Coord{ 0, 0 }, false }));  // this one is exactly as tall as the board
}

// Place the ships on a non square board that has longer length than width
TEST(Ships, PlaceNonSquareWide)
{
	Ships ships(make_config(3, 7));

	EXPECT_FALSE(ships.place(ShipPlacement{ 4, Coord{ 0, 0 }, true }));  // wider than the board
}

TEST(Ships, ReceiveShotMissHitSunk)
{
	Ships ships(make_config(10, 10));
	ASSERT_TRUE(ships.place(ShipPlacement{ 2, Coord{ 0, 0 }, true }));   // covers (0,0) (1,0)

	EXPECT_EQ(ships.receive_shot(Coord{ 5, 5 }), ShotOutcome::Miss);
	EXPECT_EQ(ships.receive_shot(Coord{ 0, 0 }), ShotOutcome::Hit);
	EXPECT_EQ(ships.receive_shot(Coord{ 1, 0 }), ShotOutcome::Sunk);
}

TEST(Ships, AllSunk)
{
	Ships ships(make_config(10, 10));

	EXPECT_FALSE(ships.all_sunk());   // no ships yet means nobody has lost

	ASSERT_TRUE(ships.place(ShipPlacement{ 2, Coord{ 0, 0 }, true }));
	ASSERT_TRUE(ships.place(ShipPlacement{ 1, Coord{ 5, 5 }, true }));

	ships.receive_shot(Coord{ 0, 0 });
	ships.receive_shot(Coord{ 1, 0 });
	EXPECT_FALSE(ships.all_sunk());   // one ship down, one left

	ships.receive_shot(Coord{ 5, 5 });
	EXPECT_TRUE(ships.all_sunk());
}

// This is an important test since it initiates the start of the shooting phase
// We have to see if all ships are placed, so we do one with a 3 and 2 length ship on 10x10
TEST(Ships, AllPlaced)
{
	Ships ships(make_config(10, 10, { 3, 2 }));

	EXPECT_FALSE(ships.all_placed());

	ASSERT_TRUE(ships.place(ShipPlacement{ 3, Coord{ 0, 0 }, true }));
	EXPECT_FALSE(ships.all_placed());

	ASSERT_TRUE(ships.place(ShipPlacement{ 2, Coord{ 0, 2 }, true }));
	EXPECT_TRUE(ships.all_placed());
}

// We must detect that a failed placement must not leave anything behind
TEST(Ships, FailedPlaceChangesNothing)
{
    // standard 10x10 with 1 3 length ship
	Ships ships(make_config(10, 10, { 3 }));

	EXPECT_FALSE(ships.place(ShipPlacement{ 3, Coord{ 8, 0 }, true }));  // off the edge

	EXPECT_FALSE(ships.all_placed());                                    // didn't count as a ship since we cant place off the board
	EXPECT_EQ(ships.receive_shot(Coord{ 8, 0 }), ShotOutcome::Miss);     // didn't mark any cells since ship never got placed
}