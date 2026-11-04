#include "practice_match.h"

namespace {

const int BoardSize = 5;

bool sameCell(const Coord& a, const Coord& b) {
  return a.x == b.x && a.y == b.y;
}

bool contains(const std::vector<Coord>& cells, const Coord& target) {
  for (const Coord& c : cells) {
    if (sameCell(c, target)) return true;
  }
  return false;
}

// The cells a placement covers, left-to-right or top-to-bottom.
std::vector<Coord> cellsOf(const ShipPlacement& ship) {
  std::vector<Coord> cells;
  for (int i = 0; i < ship.length; ++i) {
    Coord c = ship.origin;
    if (ship.horizontal) {
      c.x += i;
    } else {
      c.y += i;
    }
    cells.push_back(c);
  }
  return cells;
}

}  // namespace

Status PracticeMatch::start(MatchInfo& out) {
  info_ = MatchInfo();
  info_.gameId = "practice";
  info_.opponent = "practice";
  info_.config.boardWidth = BoardSize;
  info_.config.boardHeight = BoardSize;
  info_.config.fleetLengths = {3, 2};

  // This opponent's fleet, the same every game: a 3-ship across the top row
  // and a 2-ship down column C.
  own_.clear();
  Ship three;
  three.cells = {{0, 0}, {1, 0}, {2, 0}};
  three.length = 3;
  own_.push_back(three);
  Ship two;
  two.cells = {{2, 3}, {2, 4}};
  two.length = 2;
  own_.push_back(two);

  theirs_.clear();
  struckByThem_.clear();
  sweep_ = 0;
  pending_.clear();
  next_ = 0;

  out = info_;
  return Status::Ok;
}

Status PracticeMatch::placeFleet(const std::vector<ShipPlacement>& fleet) {
  // The fleet must use exactly the configured lengths. Cross one expected
  // length off per submitted ship; a leftover on either side is a mismatch.
  std::vector<int> expected = info_.config.fleetLengths;
  if (fleet.size() != expected.size()) return Status::InvalidArgument;
  for (const ShipPlacement& ship : fleet) {
    bool found = false;
    for (std::size_t i = 0; i < expected.size(); ++i) {
      if (expected[i] == ship.length) {
        expected[i] = -1;
        found = true;
        break;
      }
    }
    if (!found) return Status::InvalidArgument;
  }

  // Every cell in bounds, no overlaps.
  std::vector<Ship> placed;
  std::vector<Coord> taken;
  for (const ShipPlacement& ship : fleet) {
    Ship expanded;
    expanded.cells = cellsOf(ship);
    expanded.length = ship.length;
    for (const Coord& c : expanded.cells) {
      if (c.x < 0 || c.x >= BoardSize || c.y < 0 || c.y >= BoardSize) {
        return Status::InvalidArgument;
      }
      if (contains(taken, c)) return Status::InvalidArgument;
      taken.push_back(c);
    }
    placed.push_back(expanded);
  }

  theirs_ = placed;
  queueTurn();
  return Status::Ok;
}

Status PracticeMatch::fire(const Coord& shot) {
  // The client's shot, against this opponent's fleet. A repeated cell is a
  // miss.
  int sunkLength = 0;
  ShotOutcome outcome = ShotOutcome::Miss;
  if (!contains(struckByThem_, shot)) {
    struckByThem_.push_back(shot);
    outcome = adjudicate(own_, shot, sunkLength);
  }
  queueShot(MatchEventType::ShotResult, shot, outcome, sunkLength);
  if (allSunk(own_)) {
    queueGameOver(true);
    return Status::Ok;
  }

  // This opponent's shot: the next cell in a fixed sweep.
  Coord target;
  target.x = sweep_ % BoardSize;
  target.y = sweep_ / BoardSize;
  ++sweep_;
  sunkLength = 0;
  outcome = adjudicate(theirs_, target, sunkLength);
  queueShot(MatchEventType::IncomingShot, target, outcome, sunkLength);
  if (allSunk(theirs_)) {
    queueGameOver(false);
    return Status::Ok;
  }

  queueTurn();
  return Status::Ok;
}

Status PracticeMatch::nextEvent(MatchEvent& out) {
  if (next_ >= pending_.size()) return Status::InvalidArgument;
  out = pending_[next_];
  ++next_;
  return Status::Ok;
}

void PracticeMatch::queueTurn() {
  MatchEvent event;
  event.type = MatchEventType::YourTurn;
  pending_.push_back(event);
}

void PracticeMatch::queueShot(MatchEventType type, const Coord& target,
                              ShotOutcome outcome, int sunkLength) {
  MatchEvent event;
  event.type = type;
  event.target = target;
  event.outcome = outcome;
  event.sunkLength = sunkLength;
  pending_.push_back(event);
}

void PracticeMatch::queueGameOver(bool won) {
  MatchEvent event;
  event.type = MatchEventType::GameOver;
  event.won = won;
  event.reason = "ALL_SHIPS_SUNK";
  pending_.push_back(event);
}

ShotOutcome PracticeMatch::adjudicate(std::vector<Ship>& fleet,
                                      const Coord& target, int& sunkLength) {
  sunkLength = 0;
  for (Ship& ship : fleet) {
    if (!contains(ship.cells, target)) continue;
    ++ship.hits;
    if (ship.hits == ship.length) {
      sunkLength = ship.length;
      return ShotOutcome::Sunk;
    }
    return ShotOutcome::Hit;
  }
  return ShotOutcome::Miss;
}

bool PracticeMatch::allSunk(const std::vector<Ship>& fleet) {
  for (const Ship& ship : fleet) {
    if (ship.hits < ship.length) return false;
  }
  return true;
}
