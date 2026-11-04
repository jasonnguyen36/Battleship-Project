// main.cpp — the composition root: the one place that names concrete
// implementations. Everything else uses Store<T>, Match, and GameView
// through pointers.
//
// This stub only proves the build works. Replace it.

#include <iostream>

#include "game_types.h"
#include "util.h"

int main() {
  std::cout << "EC327 Battleship — baseline build is working.\n"
            << "statusName(Ok) = " << statusName(Status::Ok)
            << "\n\n"
            << "Start here:\n"
            << "  1. read provided/store.h, provided/match.h, "
               "provided/game_view.h\n"
            << "     then provided/practice_match.h — a finished Match to "
               "learn from\n"
            << "  2. build the first pass: in-memory store, practice opponent, "
               "terminal view\n"
            << "  3. wire them together in main\n";
  return 0;
}
