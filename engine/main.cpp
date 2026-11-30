// main.cpp — the composition root: the one place that names concrete
// implementations. Everything else uses Store<T>, Match, and GameView
// through pointers.
//
// This stub only proves the build works. Replace it.

#include <cstdlib>
#include <string>
#include <random>
#include <iostream>
#include <sstream>
#include <vector>
#include "practice_match.h"
#include "remote_match.h"
#include "ascii_view.h"

// So the tests are being annoying on github so i cooked up a little solution
//Wrapped cmake inside a definition for HAVE_GRAPHICSand if we dont have X11 we set BUILD_GRAPHICS off and get a GraphicalView thats just ASCII view
// and then we just do the same hold_open but make a Graphical view of Ascii. We need hold open as a dummy so it does nothing

// Bascially jsut copy and paste ascii to graphical view dummy to satisfy all code calls, liek i said duct tape
#ifdef HAVE_GRAPHICS
#include "graphical_view.h"
#else
class GraphicalView : public AsciiView
{
public:
explicit GraphicalView(int delay) : AsciiView(delay) {}
void holdOpen() {}
};
#endif

#include "smart.h"
#include "random.h"
#include "random_targeting.h"
#include "smart_targeting.h"
#include "engine.h"
#include "line_connection.h"
#include "game_types.h"
#include "util.h"
#include "in_memory_store.h"
#include "local_file_store.h"
#include "cloud_store.h"

std::string ask(const std::string& question, const std::vector<std::string>& options)
{
	while (true)
	{
		std::cout << question;

		std::string answer {};
		std::getline(std::cin, answer);

		if (answer.empty()) return options[0];

		for (const std::string& option : options)
		{
			if (answer == option) return answer;
		}

		std::cout << "Please type one of the options.\n";
	}
}

int ask_number(const std::string& question, int low, int high, int fallback)
{
	while (true)
	{
		std::cout << question;

		std::string answer {};
		std::getline(std::cin, answer);

		if (answer.empty()) return fallback;

		std::istringstream in(answer);
		int number {};
		char extra {};
		if (in >> number && !(in >> extra) && number >= low && number <= high) return number;

		std::cout << "Please type a number from " << low << " to " << high << ".\n";
	}
}

// I hate poitners so im going to use 4 helpers in order to allow whichever window we want from our objects
GameView& c_v(const std::string& graphics, AsciiView& ascii, GraphicalView& window)
{
	if (graphics == "y") return window;
	return ascii;
}

Match& c_m(const std::string& mode, PracticeMatch& practice, RemoteMatch& remote)
{
	if (mode == "local" || mode == "server") return remote;
	return practice;
}

PlacementPolicy& c_p(const std::string& strategy, RandomPlace& random_placement, smartPlace& smart_placement)
{
	if (strategy == "smart") return smart_placement;
	return random_placement;
}

TargetingPolicy& c_t(const std::string& strategy, RandomTargeting& random_targeting, SmartTargeting& smart_targeting)
{
	if (strategy == "smart") return smart_targeting;
	return random_targeting;
}

template <typename T>
Store<T>& c_s(const std::string& storage, InMemoryStore<T>& memory, LocalStore<T>& file, CloudStore<T>& cloud)
{
	if (storage == "file") return file;
	if (storage == "cloud") return cloud;
	return memory;
}

// We use the interfaces getall from our implementation depending on teh currently constructed one such as cloud etc...
// If we see game outcome we can assign the win or loss to each player matchign ours to display their history!
void show_history(const Store<GameRecord>& games, const std::string& player)
{
	std::vector<GameRecord> all {};
	games.getAll(all); // if loading fails its empty and we just show no games

	std::cout << "\n" << player << "'s games\n";
	for (const GameRecord& game : all)
	{
		if (game.player != player) continue;

		std::string result = "LOSS";
		if (game.outcome == GameOutcome::Win) result = "WIN";

		std::cout << result << " vs " << game.opponent << "\n";
	}
}

int main() 
{
	// So we using ductape right now basic cli for demo
	
	std::string player {};
	std::cout << "Player name: ";
    std::getline(std::cin, player);
    if (player.empty()) player = "player";

	// our token and host for locality just some random token for local since it takes anything
	std::string host = "localhost";
	std::string token = "baconbits";

	std::string mode = ask("Play against (practice/local/server): ", {"practice", "local","server" });
    int size = ask_number("Board size (5-20): ", 5, 20, 10);
    int delay = ask_number("Turn delay in ms (0 for none): ", 0, 5000, 0);

	std::string bot = ask("Which bot to play? (staff-random / staff-hunter): ", {"staff-random", "staff-hunter"});
	std::string graphics= ask("Use graphics?(n/y): ", { "n","y" });
	std::string strategy = ask("Strategy (random/smart): ", {"random", "smart"});
	std::string storage = ask("Save games to (memory/file/cloud): ", {"memory", "file","cloud" });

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
	AsciiView ascii(delay);
	GraphicalView window(delay);

	// Get our view from ascii and set view to windwo if we want graphics
	PracticeMatch practice;
	TcpLineClient connection;
	RemoteMatch remote(connection, token, bot, size);

	RandomPlace random_placement;
	smartPlace smart_placement;
	RandomTargeting random_targeting(std::random_device{}());
	SmartTargeting smart_targeting(std::random_device{}()); 

	InMemoryStore<GameRecord> mem_g;
	InMemoryStore<PlayerProfile> mem_p;
	LocalStore<GameRecord> file_games("games.txt");
	LocalStore<PlayerProfile> file_profiles("profiles.txt");
	CloudStore<GameRecord> cloud_games(host, 32780, token, "games");
	CloudStore<PlayerProfile> cloud_profiles(host, 32780, token, "profiles");

	if (mode == "local" || mode == "server")
	{
		if (connection.connect(host, 32700) != Status::Ok)
		{
			std::cout << "Couldn't reach " << host << "\n";
			return 1;
		}
	}

	// Playing by making a beautiful engine
	Engine engine(c_m(mode, practice, remote), c_v(graphics, ascii, window),
				c_p(strategy, random_placement, smart_placement), c_t(strategy, random_targeting, smart_targeting),
				c_s(storage, mem_g, file_games, cloud_games), c_s(storage, mem_p, file_profiles, cloud_profiles), player);

	Status s = engine.play();
	if (s != Status::Ok) std::cout << "Game ended with " << statusName(s) << "\n";

	show_history(c_s(storage, mem_g, file_games, cloud_games), player);

	// Keep the window up until it's closed
	if (graphics == "y") window.holdOpen();

	return 0;
}
