// match.h — one game, from the player's side.
// Staff-provided interface. Implement it; do not modify it.
//
// Implementations: PracticeMatch (provided) is a built-in offline opponent;
// RemoteMatch plays a live game against the staff server over a
// LineConnection.
//
// Call order: start(), placeFleet() once, then nextEvent() until GameOver,
// calling fire() for each YourTurn. Implementations do not police this
// order; the server answers out-of-order traffic with a labeled ERROR.
//
//   match.start(info);
//   match.placeFleet(fleet);
//   MatchEvent e;
//   while (match.nextEvent(e) == Status::Ok && e.type != MatchEventType::GameOver) {
//     if (e.type == MatchEventType::YourTurn) match.fire(shot);
//   }

#ifndef EC327_MATCH_H
#define EC327_MATCH_H

#include <string>
#include <vector>

#include "game_types.h"

enum class MatchEventType {
  YourTurn,      // fire exactly one shot
  ShotResult,    // this client's shot: target, outcome, sunkLength
  IncomingShot,  // the opponent's shot: target, outcome, sunkLength
  GameOver,      // won, reason
};

// Tagged struct: `type` selects which other fields are meaningful.
struct MatchEvent {
  MatchEventType type = MatchEventType::GameOver;
  Coord target;
  ShotOutcome outcome = ShotOutcome::Miss;
  int sunkLength = 0;
  bool won = false;
  std::string reason;
};

class Match {
 public:
  virtual ~Match() = default;

  // Begins the match, blocking until it is ready. Fills `out` with the
  // game's id, opponent and config.
  virtual Status start(MatchInfo& out) = 0;

  // Submits the full fleet, which is then in play exactly as sent.
  // InvalidArgument if it does not satisfy the config.
  virtual Status placeFleet(const std::vector<ShipPlacement>& fleet) = 0;

  // Fires this turn's shot, answering the most recent YourTurn event.
  virtual Status fire(const Coord& shot) = 0;

  // Blocks until the next event arrives and fills `out`. GameOver is the
  // last event.
  virtual Status nextEvent(MatchEvent& out) = 0;
};

#endif  // EC327_MATCH_H
