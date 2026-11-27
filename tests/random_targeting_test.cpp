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
    Coord c = r.choose(snapshot);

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
    Coord c = r.choose(snapshot);

    // Expected coord of (-1,-1)
    EXPECT_TRUE(c.x == -1);
    EXPECT_TRUE(c.y == -1);
}