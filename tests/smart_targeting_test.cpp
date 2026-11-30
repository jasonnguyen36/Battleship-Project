#include <gtest/gtest.h>

#include <vector>

#include "smart_targeting.h"

TEST(SmartTargeting, SpiralGoesClockwise)
{
    // 10x10 snapshot with every cell unknown
    BoardSnapshot snapshot;
    snapshot.width = 10;
    snapshot.height = 10;
    snapshot.cells = std::vector<CellState>(100, CellState::Unknown);

    SmartTargeting s(10);

    // Expected order: center (4,4), then (5,5), (3,5), (3,3), (5,3)
    int expected_x[5] = {4, 5, 3, 3, 5};
    int expected_y[5] = {4, 5, 5, 3, 3};

    for (int i=0; i<5; i++) {
        Coord c;
        // Ask s bot where to shoot and check if it worked
        ASSERT_EQ(s.choose(snapshot, c), Status::Ok);

        // Check bot answer against expected answer
        EXPECT_TRUE(c.x == expected_x[i]);
        EXPECT_TRUE(c.y == expected_y[i]);

        // Set the shot to miss so it is skipped on next pass
        // Uses row-major formula [y*width + x]
        snapshot.cells[c.y*snapshot.width + c.x] = CellState::Miss;
    }
}

TEST(SmartTargeting, NoRepeats)
{
    // 10x10 snapshot with every cell unknown
    BoardSnapshot snapshot;
    snapshot.width = 10;
    snapshot.height = 10;
    snapshot.cells = std::vector<CellState>(100, CellState::Unknown);

    SmartTargeting s(10);

    // Set all cells to miss, check if it stays in the board and does not repeat cells
    for (int i=0; i<100; i++) {
        Coord c;
        ASSERT_EQ(s.choose(snapshot, c), Status::Ok);

        // Check all cells within the board, assert so it breaks if false and doesn't crash reading c.x and c.y out of the board
        ASSERT_TRUE(c.x >= 0 && c.x < snapshot.width);
        ASSERT_TRUE(c.y >= 0 && c.y < snapshot.height);
        // Check no cell already fired at, no repeats
        EXPECT_TRUE(snapshot.at(c.x, c.y) == CellState::Unknown);

        // Set the shot to miss so it is skipped on next pass
        // Uses row-major formula [y*width + x]
        snapshot.cells[c.y*snapshot.width + c.x] = CellState::Miss;
    }
}

TEST(SmartTargeting, FullBoard)
{
    // 5x5 snapshot with every cell set to miss
    BoardSnapshot snapshot;
    snapshot.width = 5;
    snapshot.height = 5;
    snapshot.cells = std::vector<CellState>(25, CellState::Miss);

    SmartTargeting s(10);

    Coord c;

    // Expected a failure status since there is nothing to fire at
    EXPECT_EQ(s.choose(snapshot, c), Status::InvalidArgument);
}

TEST(SmartTargeting, LoneHitShootsNeighbor)
{
    // 10x10 snapshot with every cell unknown
    BoardSnapshot snapshot;
    snapshot.width = 10;
    snapshot.height = 10;
    snapshot.cells = std::vector<CellState>(100, CellState::Unknown);

    // Set (4,4) to hit
    snapshot.cells[4*snapshot.width + 4] = CellState::Hit;

    SmartTargeting s(10);

    // Fire multiple times, expect them all to be one of the four neighbors
    for (int i = 0; i < 20; i++) {
        Coord c;
        ASSERT_EQ(s.choose(snapshot, c), Status::Ok);

        // Checks if returned target is one of the four neighboring cells to the existing hit
        bool is_neighbor = (c.x == 3 && c.y == 4) || (c.x == 5 && c.y == 4) || (c.x == 4 && c.y == 3) || (c.x == 4 && c.y == 5);

        EXPECT_TRUE(is_neighbor);
    }
}

TEST(SmartTargeting, TwoHitsShootSides)
{
    // 10x10 snapshot with every cell unknown
    BoardSnapshot snapshot;
    snapshot.width = 10;
    snapshot.height = 10;
    snapshot.cells = std::vector<CellState>(100, CellState::Unknown);

    // Set (4,4) and (5,4) to hit
    snapshot.cells[4*snapshot.width + 4] = CellState::Hit;
    snapshot.cells[4*snapshot.width + 5] = CellState::Hit;

    SmartTargeting s(10);

    // Fire multiple times, expect them all to be one of the two sides of line of hits
    for (int i = 0; i < 20; i++) {
        Coord c;
        ASSERT_EQ(s.choose(snapshot, c), Status::Ok);

        // Checks if returned target is one of the two cells at ends of line of hits
        bool is_side = (c.x == 3 && c.y == 4) || (c.x == 6 && c.y == 4);

        EXPECT_TRUE(is_side);
    }
}

TEST(SmartTargeting, IgnoresSunkShipFinishesOpenHit)
{
    // 10x10 snapshot with every cell unknown
    BoardSnapshot snapshot;
    snapshot.width = 10;
    snapshot.height = 10;
    snapshot.cells = std::vector<CellState>(100, CellState::Unknown);

    // Set (1,1) to hit and (2,1) to sunk (sunk ship 2 long)
    snapshot.cells[1*snapshot.width + 1] = CellState::Hit;
    snapshot.cells[1*snapshot.width + 2] = CellState::Sunk;

    // Set (7,7) to hit (regular unsunk hit)
    snapshot.cells[7*snapshot.width + 7] = CellState::Hit;

    SmartTargeting s(10);

    // Fire multiple times, expect them all to be one of the four neighbors of lone hit (7,7)
    for (int i = 0; i < 20; i++) {
        Coord c;
        ASSERT_EQ(s.choose(snapshot, c), Status::Ok);

        // Checks if returned target is one of the four neighboring cells to the unsunk hit
        bool is_neighbor = (c.x == 6 && c.y == 7) || (c.x == 8 && c.y == 7) || (c.x == 7 && c.y == 6) || (c.x == 7 && c.y == 8);

        EXPECT_TRUE(is_neighbor);
    }
}
