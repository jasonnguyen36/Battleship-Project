// example_test.cpp — two working tests to copy from.
//
// These test provided/ code, so they pass on a fresh clone. New tests go in
// new files next to this one; add each file to the unit_tests list in
// CMakeLists.txt.
//
// Run them:   cmake -S . -B build && cmake --build build && ctest --test-dir build
//
// REMEMBER: tests are by-hand code. No AI wrote this file, and none may write
// student tests.

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "game_types.h"
#include "util.h"

// Anatomy of a test: TEST(SuiteName, WhatIsBeingAsserted) { ... }
// Set up a known input, call the function, assert on the result.
TEST(Split, BreaksOnRunsOfSpaces) {
  std::vector<std::string> tokens = split("CONFIG g_0001 BOARD 10 10");

  ASSERT_EQ(tokens.size(), 5u);
  EXPECT_EQ(tokens[0], "CONFIG");
  EXPECT_EQ(tokens[4], "10");

  // The server may emit runs of spaces; split() never returns an empty token.
  EXPECT_EQ(split("FIRE 2    3").size(), 3u);
  EXPECT_TRUE(split("   ").empty());
}

// ASSERT_* aborts the test on failure; EXPECT_* records it and keeps going.
// Use ASSERT when everything after it would crash or be meaningless.
TEST(Status, HasAReadableNameForEveryValue) {
  EXPECT_STREQ(statusName(Status::Ok), "OK");
  EXPECT_STREQ(statusName(Status::NotFound), "NOT_FOUND");
}

// Once InMemoryStore exists, a test like this needs no disk, network, or
// server.
//
// TEST(InMemoryStore, GetReturnsWhatPutStored) {
//   InMemoryStore<GameRecord> store;
//   GameRecord in;
//   in.gameId = "g_0001";
//   ASSERT_EQ(store.put(in.gameId, in), Status::Ok);
//
//   GameRecord out;
//   ASSERT_EQ(store.get("g_0001", out), Status::Ok);
//   EXPECT_EQ(out.gameId, "g_0001");
//   EXPECT_EQ(store.get("nope", out), Status::NotFound);
// }
