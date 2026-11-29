#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "game_state.h"

static GameConfig small_config()
{
	GameConfig cfg;
	cfg.boardWidth = 5;
	cfg.boardHeight = 5;
	cfg.fleetLengths = { 3, 2 };
	return cfg;
}

static std::vector<ShipPlacement> small_fleet()
{
	return { ShipPlacement{ 3, Coord{ 0, 0 }, true }, ShipPlacement{ 2, Coord{ 2, 3 }, false } };
}

TEST(GameState, NewGame)
{
	GameState game(small_config());

	EXPECT_EQ(game.mine().at(0, 0), CellState::Water);     // we know our sea is empty
	EXPECT_EQ(game.theirs().at(0, 0), CellState::Unknown); // we know nothing about theirs though :(
}

TEST(GameState, PlaceFleet)
{
    // New gaem from our small config gameconfig which we check about ship and water
	GameState game(small_config());

	EXPECT_EQ(game.place_fleet(small_fleet()), Status::Ok);
	EXPECT_EQ(game.mine().at(0, 0), CellState::Ship);
	EXPECT_EQ(game.mine().at(4, 4), CellState::Water);

	// placing twice is out of order so we get bad arg
	EXPECT_EQ(game.place_fleet(small_fleet()), Status::InvalidArgument);
}

TEST(GameState, BadFleet)
{
	GameState game(small_config());

	// second ship crosses the first at (1,0) so its overlapping and should return these 
	std::vector<ShipPlacement> overlapping = { ShipPlacement{ 3, Coord{ 0, 0 }, true }, ShipPlacement{ 2, Coord{ 1, 0 }, false } };

	EXPECT_EQ(game.place_fleet(overlapping), Status::InvalidArgument);
	EXPECT_EQ(game.mine().at(0, 0), CellState::Water); // nothing got kept because bad fleet :thumbs_down
}

TEST(GameState, IncomingShots)
{
	GameState game(small_config());
	game.place_fleet(small_fleet());

	MatchEvent me;
	me.type = MatchEventType::IncomingShot;

	me.target = Coord{ 2, 3 };
	me.outcome = ShotOutcome::Hit;
	EXPECT_EQ(game.apply(me), Status::Ok);
	EXPECT_EQ(game.mine().at(2, 3), CellState::Hit);

	me.target = Coord{ 2, 4 };
	me.outcome = ShotOutcome::Sunk;
	EXPECT_EQ(game.apply(me), Status::Ok);
	EXPECT_EQ(game.mine().at(2, 3), CellState::Sunk); // the whole ship shows sunk now so test
	EXPECT_EQ(game.mine().at(2, 4), CellState::Sunk);

	// server says hit where we have no ship, something is wrong so prot error
	me.target = Coord{ 4, 4 };
	me.outcome = ShotOutcome::Hit;
	EXPECT_EQ(game.apply(me), Status::ProtocolError);
}