#include <gtest/gtest.h>
#include "engine.h"
#include "ascii_view.h"
#include "in_memory_store.h"
#include "practice_match.h"
#include "random.h"
#include "random_targeting.h"

// Just implementing a practice match and seeing if it saves
TEST(Engine, PlaysAndSavesAGame)
{
	PracticeMatch match;
	AsciiView view(0);
	RandomPlace placement;
	RandomTargeting targeting(67);
	InMemoryStore<GameRecord> games;
	InMemoryStore<PlayerProfile> profiles;

	Engine engine(match, view, placement, targeting, games, profiles, "lowkeyevil");
	EXPECT_EQ(engine.play(), Status::Ok);

	// The game is in the store hopefully
	GameRecord game;
	EXPECT_EQ(games.get("practice", game), Status::Ok);

	// LEts see if it coutned 1 game or not !
	PlayerProfile profile;
	EXPECT_EQ(profiles.get("lowkeyevil", profile), Status::Ok);
	EXPECT_EQ(profile.wins + profile.losses, 1);
}