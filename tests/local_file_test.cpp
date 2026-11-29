#include <gtest/gtest.h>
#include "local_file_store.h"
#include <filesystem>
#include <fstream>

PlayerProfile testPlayer (const std::string& id) {
    PlayerProfile test;
    test.name = id;
    test.wins = 5;
    test.losses = 3;
    test.shotsFired = 100;
    test.shotsHit = 60;
    return test;
}

GameRecord testGame (const std::string& id) {
    GameRecord test;
    test.gameId = id;
    test.player = "Jeff";
    test.opponent = "Mike";
    test.config.boardWidth = 10;
    test.config.boardHeight = 10;
    test.config.fleetLengths = {5, 4, 3, 3, 2};
    test.outcome = GameOutcome::Win;
    test.endReason = "ALL_SHIPS_SUNK";
    test.myFleet = {
        {5, {0, 0}, true},
        {4, {1, 0}, false},
        {3, {2, 0}, true},
        {3, {3, 0}, false},
        {2, {4, 0}, true}
    };
    test.shots = {
        {1, true, {0, 0}, ShotOutcome::Hit, 0},
        {2, false, {1, 1}, ShotOutcome::Miss, 0},
        {3, true, {2, 2}, ShotOutcome::Sunk, 3}
    };
    return test;
}

// test empty store
TEST(LocalStoreTest, emptyStore) {
    std::string fileName = "test_empty_store.txt";
    LocalStore<PlayerProfile> store(fileName);

    std::vector<PlayerProfile> profiles;
    EXPECT_EQ(store.getAll(profiles), Status::Ok);
    EXPECT_TRUE(profiles.empty());

    PlayerProfile retrieved;
    EXPECT_EQ(store.get("nonexistent", retrieved), Status::NotFound);

    EXPECT_EQ(store.remove("nonexistent"), Status::NotFound);

    std::filesystem::remove(fileName);
}

TEST(LocalStoreTest, missingRecord) {
    std::string fileName = "test_missing_record.txt";
    LocalStore<PlayerProfile> store(fileName);

    PlayerProfile profile = testPlayer("player1");
    EXPECT_EQ(store.put(profile.name, profile), Status::Ok);

    PlayerProfile retrieved;
    EXPECT_EQ(store.get("nonexistent", retrieved), Status::NotFound);

    EXPECT_EQ(store.remove("nonexistent"), Status::NotFound);

    std::filesystem::remove(fileName);
}



// Test put and get for player and game 
TEST(LocalStoreTest, PutGetPlayerProfile) {
    std::string fileName = "test_player_store.txt";
    LocalStore<PlayerProfile> store(fileName);

    PlayerProfile profile = testPlayer("player1");
    EXPECT_EQ(store.put(profile.name, profile), Status::Ok);

    PlayerProfile retrieved;
    EXPECT_EQ(store.get(profile.name, retrieved), Status::Ok);
    EXPECT_EQ(retrieved.name, profile.name);
    EXPECT_EQ(retrieved.wins, profile.wins);
    EXPECT_EQ(retrieved.losses, profile.losses);
    EXPECT_EQ(retrieved.shotsFired, profile.shotsFired);
    EXPECT_EQ(retrieved.shotsHit, profile.shotsHit);

    std::filesystem::remove(fileName);
}

TEST(LocalStoreTest, PutGetGameRecord) {
    std::string fileName = "test_game_store.txt";
    LocalStore<GameRecord> store(fileName);

    GameRecord game = testGame("game1");
    EXPECT_EQ(store.put(game.gameId, game), Status::Ok);

    GameRecord retrieved;
    EXPECT_EQ(store.get(game.gameId, retrieved), Status::Ok);
    EXPECT_EQ(retrieved.gameId, game.gameId);
    EXPECT_EQ(retrieved.player, game.player);
    EXPECT_EQ(retrieved.opponent, game.opponent);
    EXPECT_EQ(retrieved.config.boardWidth, game.config.boardWidth);
    EXPECT_EQ(retrieved.config.boardHeight, game.config.boardHeight);
    EXPECT_EQ(retrieved.config.fleetLengths, game.config.fleetLengths);
    EXPECT_EQ(retrieved.outcome, game.outcome);
    EXPECT_EQ(retrieved.endReason, game.endReason);
    ASSERT_EQ(retrieved.myFleet.size(), game.myFleet.size());
    for (size_t i = 0; i < retrieved.myFleet.size(); ++i) {
        EXPECT_EQ(retrieved.myFleet[i].length, game.myFleet[i].length);
        EXPECT_EQ(retrieved.myFleet[i].origin.x, game.myFleet[i].origin.x);
        EXPECT_EQ(retrieved.myFleet[i].origin.y, game.myFleet[i].origin.y);
        EXPECT_EQ(retrieved.myFleet[i].horizontal, game.myFleet[i].horizontal);
    }
    ASSERT_EQ(retrieved.shots.size(), game.shots.size());
    for (size_t i = 0; i < retrieved.shots.size(); ++i) {
        EXPECT_EQ(retrieved.shots[i].turn, game.shots[i].turn);
        EXPECT_EQ(retrieved.shots[i].mine, game.shots[i].mine);
        EXPECT_EQ(retrieved.shots[i].target.x, game.shots[i].target.x);
        EXPECT_EQ(retrieved.shots[i].target.y, game.shots[i].target.y);
        EXPECT_EQ(retrieved.shots[i].outcome, game.shots[i].outcome);
        EXPECT_EQ(retrieved.shots[i].sunkLength, game.shots[i].sunkLength);
    }
    std::filesystem::remove(fileName);
}

