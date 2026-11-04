// practice_match.h — a built-in opponent, so the engine has someone to play
// before RemoteMatch exists.
// Staff-provided. Do not modify.
//
// Deterministic on its own side: the same 5x5 board, the same fleet, and
// shots in the same order, every game. The submitted fleet is kept and
// genuinely played against, so the outcome depends on the placements and
// shots the client chooses. Also a worked example of implementing Match.

#ifndef EC327_PRACTICE_MATCH_H
#define EC327_PRACTICE_MATCH_H

#include <vector>

#include "game_types.h"
#include "match.h"

class PracticeMatch : public Match {
 public:
  // A 5x5 board with FLEET 3 2. gameId and opponent are both "practice".
  Status start(MatchInfo& out) override;

  // InvalidArgument if the fleet does not satisfy the config.
  Status placeFleet(const std::vector<ShipPlacement>& fleet) override;

  // Adjudicated against this opponent's hidden fleet. A cell fired at twice
  // counts as a miss.
  Status fire(const Coord& shot) override;

  // InvalidArgument if no event is owed (fire() answers each YourTurn).
  Status nextEvent(MatchEvent& out) override;

 private:
  struct Ship {
    std::vector<Coord> cells;
    int length = 0;
    int hits = 0;
  };

  void queueTurn();
  void queueShot(MatchEventType type, const Coord& target, ShotOutcome outcome,
                 int sunkLength);
  void queueGameOver(bool won);
  // Fires at `target` on `fleet`; returns the outcome and updates hit counts.
  ShotOutcome adjudicate(std::vector<Ship>& fleet, const Coord& target,
                         int& sunkLength);
  static bool allSunk(const std::vector<Ship>& fleet);

  MatchInfo info_;
  std::vector<Ship> own_;             // this opponent's fleet
  std::vector<Ship> theirs_;          // the submitted fleet, as cells
  std::vector<Coord> struckByThem_;   // cells the client has already fired at
  int sweep_ = 0;                     // this opponent's next shot, in a fixed order
  std::vector<MatchEvent> pending_;   // events owed to nextEvent()
  std::size_t next_ = 0;
};

#endif  // EC327_PRACTICE_MATCH_H
