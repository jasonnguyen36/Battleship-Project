// main.cpp — the composition root: the one place that names concrete
// implementations. Everything else uses Store<T>, Match, and GameView
// through pointers.
//
// This stub only proves the build works. Replace it.

#include <iostream>
#include <cstdlib>
#include <random>
#include <string>

#include "game_types.h"
#include "util.h"

#include "engine.h"
#include "line_connection.h"
#include "practice_match.h"
#include "remote_match.h"
#include "random.h"
#include "random_targeting.h"
#include "ascii_view.h"

int main() 
{
   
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

   const char* token = std::getenv("BATTLESHIP_TOKEN");

   if (token == nullptr)
   {
      std::cout << "Set BATTLESHIP_TOKEN first\n";
      return 1;
   }

   TcpLineClient connection;
	if (connection.connect("battleship.ed-bu.com", 32700) != Status::Ok)
	{
		std::cout << "Couldn't reach the server\n";
		return 1;
	}

   RemoteMatch match(connection, token, "staff-random", 10);

  return 0;
}
