// game_types.h — value types shared by every interface.
// Staff-provided. Do not modify.
//
// Conventions, project-wide:
//   * No exceptions. Anything that can fail returns a Status.
//   * A fallible function returns Status and fills a non-const reference
//     out-parameter. An infallible function returns its value directly.
//   * Coordinates are 0-indexed; x is the column, y is the row.

#ifndef EC327_GAME_TYPES_H
#define EC327_GAME_TYPES_H

#include <string>
#include <vector>

// Returned by every operation that can fail.
enum class Status {
  Ok,
  InvalidArgument,  // nonsensical argument or call out of sequence
  NotFound,         // store: no record with that id
  IoError,          // a file could not be read or written
  NetworkError,     // connection failed or dropped
  ProtocolError,    // malformed or unexpected protocol line
};

// Name of a Status, for error messages and test failures.
const char* statusName(Status s);

struct Coord {
  int x = 0;  // column
  int y = 0;  // row
};

enum class ShotOutcome { Miss, Hit, Sunk };

// One placed ship.
struct ShipPlacement {
  int length = 0;
  Coord origin;            // topmost / leftmost cell
  bool horizontal = true;  // false = vertical
};

// Board size and fleet for one match. Filled from what the match reports
// (the server's CONFIG line, or PracticeMatch's fixed setup) — never from
// the request.
struct GameConfig {
  int boardWidth = 10;
  int boardHeight = 10;
  std::vector<int> fleetLengths;  // e.g. {5, 4, 3, 3, 2}
};

// Identity of one match. start() fills one in.
struct MatchInfo {
  std::string gameId;
  std::string opponent;
  GameConfig config;
};

// One shot, from either side, in the order it happened.
struct ShotRecord {
  int turn = 0;
  bool mine = false;  // true: fired by this client
  Coord target;
  ShotOutcome outcome = ShotOutcome::Miss;
  int sunkLength = 0;  // meaningful only when outcome == Sunk
};

enum class GameOutcome { Win, Loss };

// A finished game, persisted via Store<GameRecord>; its store id is gameId.
struct GameRecord {
  std::string gameId;
  std::string player;    // name entered at launch; the history screen's filter key
  std::string opponent;  // e.g. "staff-random"
  GameConfig config;
  std::vector<ShipPlacement> myFleet;
  std::vector<ShotRecord> shots;  // both sides, chronological
  GameOutcome outcome = GameOutcome::Loss;
  std::string endReason;  // e.g. "ALL_SHIPS_SUNK"
};

// Lifetime stats for one player. Persisted via Store<PlayerProfile>; its
// store id is `name`.
struct PlayerProfile {
  std::string name;
  int wins = 0;
  int losses = 0;
  int shotsFired = 0;
  int shotsHit = 0;
};

// One board cell, as rendered.
enum class CellState {
  Unknown,  // opponent board: never fired at
  Water,    // own board: empty sea
  Miss,
  Ship,     // own board: intact ship cell
  Hit,
  Sunk,
};

// Render-ready picture of one board. The engine produces these; every
// GameView consumes them. cells.size() == width * height, row-major.
struct BoardSnapshot {
  int width = 0;
  int height = 0;
  std::vector<CellState> cells;

  CellState at(int x, int y) const { return cells[y * width + x]; }
};

#endif  // EC327_GAME_TYPES_H
