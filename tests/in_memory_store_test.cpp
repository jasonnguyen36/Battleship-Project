#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "in_memory_store.h"

GameRecord create_record (const std::string& id) {
    GameRecord record;

    record.gameId = id;
    record.player = "bernardo";
    record.opponent = "ed";
    
    return record;
}

TEST(InMemoryStore, PutGet)
{
    InMemoryStore<GameRecord> store;

    store.put("game1", create_record("game1"));

    GameRecord out;
    EXPECT_EQ(store.get("game1", out), Status::Ok);
    EXPECT_EQ(out.gameId, "game1");
    EXPECT_EQ(out.player, "bernardo");
}

TEST(InMemoryStore, PutOverwrites)
{
    InMemoryStore<GameRecord> store;

    store.put("game1", create_record("game1"));
    
    GameRecord newest = create_record("game1");
    newest.player = "john";
    EXPECT_EQ(store.put("game1", newest), Status::Ok);

    GameRecord out;
    EXPECT_EQ(store.get("game1", out), Status::Ok);
    EXPECT_EQ(out.player, "john");
}

TEST(InMemoryStore, GetMissing) 
{
    InMemoryStore<GameRecord> store;

    GameRecord out;
    EXPECT_EQ(store.get("not found", out), Status::NotFound);
}

TEST(InMemoryStore, GetAllEmpty)
{
    InMemoryStore<GameRecord> store;
    
    std::vector<GameRecord> all;
    EXPECT_EQ(store.getAll(all), Status::Ok);
    EXPECT_TRUE(all.empty());
}

TEST(InMemoryStore, ManyGetAll)
{
    InMemoryStore<GameRecord> store;

    EXPECT_EQ(Status::Ok, store.put("game1", create_record("game1")));
    EXPECT_EQ(Status::Ok, store.put("game2", create_record("game2")));
    EXPECT_EQ(Status::Ok, store.put("game3", create_record("game3")));

    std::vector<GameRecord> out;
    EXPECT_EQ(Status::Ok, store.getAll(out));
    EXPECT_EQ(3u, out.size()); // u make it unsigned, necessary due to size_t
}

TEST(InMemoryStore, GetAllClears)
{
    InMemoryStore<GameRecord> store;

    EXPECT_EQ(Status::Ok, store.put("game1", create_record("game1")));
    EXPECT_EQ(Status::Ok, store.put("game2", create_record("game2")));
    EXPECT_EQ(Status::Ok, store.put("game3", create_record("game3")));

    std::vector<GameRecord> out;
    EXPECT_EQ(Status::Ok, store.getAll(out));
    EXPECT_EQ(3u, out.size());

    // Using the same vector should not append as getAll clears it first (as explained in the header)
    EXPECT_EQ(Status::Ok, store.getAll(out));
    EXPECT_EQ(3u, out.size());
}

TEST(InMemoryStore, RemoveGet)
{
    InMemoryStore<GameRecord> store;

    EXPECT_EQ(Status::Ok, store.put("game1", create_record("game1")));
    EXPECT_EQ(Status::Ok, store.remove("game1"));

    GameRecord out;
    EXPECT_EQ(Status::NotFound, store.get("game1", out));
}

TEST(InMemoryStore, RemoveNA)
{
    InMemoryStore<GameRecord> store;

    EXPECT_EQ(Status::NotFound, store.remove("NeverThere"));
}

TEST(InMemoryStore, WithPlayerProfile)
{
    InMemoryStore<PlayerProfile> store;

    PlayerProfile p;
    p.name = "Messi";
    p.wins = 8;
    p.losses = 0;
    p.shotsFired = 91;
    p.shotsHit = 48;

    EXPECT_EQ(Status::Ok, store.put(p.name, p));

    PlayerProfile out;
    EXPECT_EQ(Status::Ok, store.get("Messi", out));
    EXPECT_EQ("Messi", out.name);
    EXPECT_EQ(8, out.wins);
}