#include <gtest/gtest.h>

#include <vector>

#include "random_targeting.h"

TEST(RandomTargeting, InBounds) 
{
    // 5x5 snapshot with every cell as "unknown"
    BoardSnapshot snapshot;
    snapshot.width = 5;
    snapshot.height = 5;
    snapshot.cells = std::vector<CellState>(25, CellState::Unknown);

    RandomTargeting r(10);

    // Random cell
    Coord c;
    ASSERT_EQ(r.choose(snapshot, c), Status::Ok);

    // Check the random coord is in the board
    EXPECT_TRUE(c.x >= 0 && c.x < snapshot.width);
    EXPECT_TRUE(c.y >= 0 && c.y < snapshot.height);
}

TEST(RandomTargeting, FullBoard)
{
    // 5x5 snapshot with every cell as "miss" (fired at)
    BoardSnapshot snapshot;
    snapshot.width = 5;
    snapshot.height = 5;
    snapshot.cells = std::vector<CellState>(25, CellState::Miss);

    RandomTargeting r(10);

    // Random cell but there are no "unknowns" available
    Coord c;

    // Expected a failure status, since there is nothing to fire at
    EXPECT_EQ(r.choose(snapshot, c), Status::InvalidArgument);
}

TEST(RandomTargeting, LastCell)
{
    // 5x5 snapshot with every cell as "miss" but one
    BoardSnapshot snapshot;
    snapshot.width = 5;
    snapshot.height = 5;
    snapshot.cells = std::vector<CellState>(25, CellState::Miss);

    // Set (1,1) as unkown - the last cell
    // Uses row-major formula [y*width + x]
    snapshot.cells[1*snapshot.width + 1] = CellState::Unknown;

    RandomTargeting r(10);

    // Random cell
    Coord c;
    ASSERT_EQ(r.choose(snapshot, c), Status::Ok);

    // Check if (1,1) was selected
    EXPECT_TRUE(c.x == 1);
    EXPECT_TRUE(c.y == 1);
}

TEST(RandomTargeting, OnlyUnknowns)
{
    // 5x5 snapshot with every cell as "miss"
    BoardSnapshot snapshot;
    snapshot.width = 5;
    snapshot.height = 5;
    snapshot.cells = std::vector<CellState>(25, CellState::Miss);

    // Set (1,2) , (2,3), (3, 4) as unknown
    snapshot.cells[2*snapshot.width + 1] = CellState::Unknown;
    snapshot.cells[3*snapshot.width + 2] = CellState::Unknown;
    snapshot.cells[4*snapshot.width + 3] = CellState::Unknown;

    RandomTargeting r(10);

    // Choose a bunch of time and expect them all to be 1 of the 3 coordinates
    for (int i=0; i<15; i++) {
        Coord c;
        ASSERT_EQ(r.choose(snapshot, c), Status::Ok);
        bool is_unknown = (c.x == 1 && c.y == 2) || (c.x == 2 && c.y == 3) || (c.x == 3 && c.y == 4);

        EXPECT_TRUE(is_unknown);
    }
}

TEST(RandomTargeting, NoRepeats)
{
    // 5x5 snapshot with every cell as "unknown"
    BoardSnapshot snapshot;
    snapshot.width = 5;
    snapshot.height = 5;
    snapshot.cells = std::vector<CellState>(25, CellState::Unknown);

    RandomTargeting r(10);

    // Simulate every shot as a miss and that it does not repeat cells
    for (int i=0; i<25; i++) {
        Coord c;
        ASSERT_EQ(r.choose(snapshot, c), Status::Ok);
        EXPECT_TRUE(snapshot.at(c.x, c.y) == CellState::Unknown);
        snapshot.cells[c.y*snapshot.width + c.x] = CellState::Miss;
    }
}