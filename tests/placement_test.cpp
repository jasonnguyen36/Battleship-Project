#include <gtest/gtest.h>
#include "random.h"
#include "smart.h"
#include "ships.h"
#include "game_types.h"
#include <vector>

GameConfig testConfig(int size = 10){
    GameConfig config;
    config.boardWidth = size;
    config.boardHeight = size;
    config.fleetLengths = {5,4,3,3,2};

    return config;
}

// Below will test the random placement

TEST(RandomPlacementTest, withinBounds){
    RandomPlace random;
    GameConfig config = testConfig();

    auto result = random.place_fleet(config);
    ASSERT_EQ(result.size(), config.fleetLengths.size());

    for (const ShipPlacement& p : result){
        EXPECT_GE(p.origin.x, 0);
        EXPECT_GE(p.origin.y, 0);

        if (p.horizontal){
            EXPECT_LE(p.origin.x + p.length, config.boardWidth);
            EXPECT_LT(p.origin.y, config.boardHeight);
        }
        else{
            EXPECT_LT(p.origin.x, config.boardWidth);
            EXPECT_LE(p.origin.y + p.length, config.boardHeight);
        }
    }
}

TEST(RandomPlacementTest, NoOverlap){
    RandomPlace random;
    GameConfig config = testConfig();

    auto result = random.place_fleet(config);

    Ships ships(config);

    for (const ShipPlacement& p : result){
        EXPECT_TRUE(ships.place(p));
    }

    EXPECT_TRUE(ships.all_placed());
}

TEST(RandomPlacementTest, ShipLengths){
    RandomPlace random;
    GameConfig config = testConfig();

    auto result = random.place_fleet(config);

    ASSERT_EQ(result.size(), config.fleetLengths.size());

    for (int i = 0; i < result.size(); i++){
        EXPECT_EQ(result[i].length, config.fleetLengths[i]);
    }
}

// smart placement tests
TEST(SmartPlacementTest, LargestShipOnEdge){
    smartPlace smart;
    GameConfig config = testConfig();

    auto result = smart.place_fleet(config);

    ASSERT_FALSE(result.empty());

    ShipPlacement p = result[0];
    EXPECT_EQ(p.length, config.fleetLengths[0]);

    if (p.horizontal){
        EXPECT_TRUE(
            p.origin.y == 0 ||
            p.origin.y == config.boardHeight - 1
        );
    }
    else{
        EXPECT_TRUE(
            p.origin.x == 0 ||
            p.origin.x == config.boardWidth - 1
        );
    }
}

TEST(SmartPlacementTest, WithinBounds){
    smartPlace smart;
    GameConfig config = testConfig();

    auto result = smart.place_fleet(config);

    ASSERT_EQ(result.size(), config.fleetLengths.size());

    for (const ShipPlacement& p : result){
        EXPECT_GE(p.origin.x, 0);
        EXPECT_GE(p.origin.y, 0);

        if (p.horizontal){
            EXPECT_LE(p.origin.x + p.length, config.boardWidth);
            EXPECT_LT(p.origin.y, config.boardHeight);
        }
        else{
            EXPECT_LT(p.origin.x, config.boardWidth);
            EXPECT_LE(p.origin.y + p.length, config.boardHeight);
        }
    }
}

TEST(SmartPlacementTest, NoOverlap){
    smartPlace smart;
    GameConfig config = testConfig();

    auto result = smart.place_fleet(config);

    Ships ships(config);

    for (const ShipPlacement& p : result){
        EXPECT_TRUE(ships.place(p));
    }

    EXPECT_TRUE(ships.all_placed());
}





