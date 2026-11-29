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
#include "graphical_view.h"
#include "smart.h"
#include "smart_targeting.h"

int main() 
{
   // So we using ductape right now basic cli for demo
   std::string strategy;
	std::cout << "Strategy (random/smart): ";
	std::getline(std::cin, strategy);

   std::string mode;
	std::cout << "Play against (practice/local/server): ";
	std::getline(std::cin, mode);

	std::string graphics;
	std::cout << "Use graphics? (y/n): ";
	std::getline(std::cin, graphics);

   // our token and host for locality
   std::string host = "localhost";
	std::string token = "local";

   // I also duct taped this its just an env variablee on my arch distro, goign to add to laptop for demo
   if (mode == "server")
	{
		const char* env_token = std::getenv("BATTLESHIP_TOKEN");
		if (env_token == nullptr)
		{
			std::cout << "Set BATTLESHIP_TOKEN first\n";
			return 1;
		}
		host = "battleship.ed-bu.com";
		token = env_token;
	}

   // Make our window and ascii view
   AsciiView ascii(500);
	GraphicalView window(500);

   // Get our biew from ascii and set view to windwo if we want graphics
   GameView* view = &ascii;
	if (graphics == "y") view = &window;

   PracticeMatch practice;
	TcpLineClient connection;
	RemoteMatch remote(connection, token, "staff-random", 10);

   Match* match = &practice;
	if (mode == "local" || mode == "server")
	{
		if (connection.connect(host, 32700) != Status::Ok)
		{
			std::cout << "Couldn't reach " << host << "\n";
			return 1;
		}
		match = &remote;
	}

   RandomPlace random_placement;
	smartPlace smart_placement;
	PlacementPolicy* placement = &random_placement;

   RandomTargeting random_targeting(std::random_device{}());
	SmartTargeting smart_targeting(std::random_device{}()); 

   TargetingPolicy* targeting = &random_targeting;

	if (strategy == "smart")
	{
		placement = &smart_placement;
		targeting = &smart_targeting;
	}

	// Playing by making a beautiful engine
	Engine engine(*match, *view, *placement, *targeting);
	
	Status s = engine.play();
	if (s != Status::Ok) std::cout << "Game ended with " << statusName(s) << "\n";

	// Keep the window up until it's closed
	if (graphics == "y") window.holdOpen();

  return 0;
}
