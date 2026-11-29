#include "engine.h"
#include "game_state.h"

Engine::Engine(Match& match, GameView& view, PlacementPolicy& placement, TargetingPolicy& targeting,
               Store<GameRecord>& games, Store<PlayerProfile>& profiles, const std::string& player)
	: match_(match), view_(view), placement_(placement), targeting_(targeting) , games_(games), profiles_(profiles), player_(player)
{}

Status Engine::play()
{
	// Had to refactor old engine because server gives us a lot of info that I had as members of engine so we use the predefined stuff
	MatchInfo info; // What ever match info we get from the server, contains gameid opponent and the config
	Status s = match_.start(info); // match from mathc event start with the given info from cosntructed engine
	if (s != Status::Ok) return s;

	view_.onMatchStart(info);

	GameState game(info.config);

	const std::vector<ShipPlacement> fleet { placement_.place_fleet(info.config) }; //place the fleet according to the match info config

	// lets our screen actually see the ships, sicne the server doesnt send us our fleet.
	s = game.place_fleet(fleet); // actually place the fleet inside of the game with the game status knowing about it

	// IF we get a bad status back from placement then we made an oopsie on config so return s for status and debug
	if (s != Status::Ok)
	{
		view_.onMessage("placement policy produced an invalid fleet");
		return s;
	}

	// If we are good then we send it, if still no good somethign seriously is messed up
	s = match_.placeFleet(fleet); // Actually sending to server
	if (s != Status::Ok) return s;

	// We meed tjos top update the board snapshot and view from revealed info
	view_.onBoards(game.mine(), game.theirs());

	// Save inside of a game record by storing what our gameid is our plyer our oppnent config and fleet all to be saved in one of the methods
	GameRecord record;
	record.gameId = info.gameId;
	record.player = player_;
	record.opponent = info.opponent;
	record.config = info.config;
	record.myFleet = fleet;

	int turn {}; // We need to coutn turns for saving unfortunately

	MatchEvent me;

	while (true)
	{
		// Send the next block to server
		s = match_.nextEvent(me);

		//Checkling to see if the next event isnt gaem over and if someone did then concat the last match with the status
		if (s != Status::Ok)
		{
			view_.onMessage(std::string("lost the match: ") + statusName(s));
			return s;
		}

		// On event of thje current match event
		view_.onEvent(me);

		// This is temporary whjen we do game record this changes to actually doing game record
		if (me.type == MatchEventType::GameOver)
		{
			if (me.won) record.outcome = GameOutcome::Win;
			else record.outcome = GameOutcome::Loss;
			record.endReason = me.reason;

			return save_game(record);
		}

		// if its our turn then we chosoe what to fire at and then send it over
		if (me.type == MatchEventType::YourTurn)
		{
			// fixed to account for possible failure in targeting function if board is full
			++turn;
			Coord target;
			s = targeting_.choose(game.theirs(), target);
			if (s != Status::Ok){
				view_.onMessage("targeting policy found no cell to fire at");
				return s;
			}
			s = match_.fire(target);
			if (s != Status::Ok) return s;
			continue;
		}

		// Shot result or whats incoming added to our game record for saving
		ShotRecord shot;
		shot.turn = turn;
		shot.mine = (me.type == MatchEventType::ShotResult); // true if we fired it
		shot.target = me.target;
		shot.outcome = me.outcome;
		shot.sunkLength = me.sunkLength;
		record.shots.push_back(shot);

		// Apply the match event to the status and catch if its not okay
		s = game.apply(me);
		if (s != Status::Ok)
		{
			view_.onMessage("server sent a shot that doesn't fit the board");
			return s;
		}

		// Do the snapshot of the boards for the event
		view_.onBoards(game.mine(), game.theirs());
	}  
}

Status Engine::save_game(const GameRecord& record)
{
	Status s = games_.put(record.gameId, record);
	if (s != Status::Ok)
	{
		view_.onMessage(std::string("couldn't save the game: ") + statusName(s));
		return s;
	}

	PlayerProfile profile;
	s = profiles_.get(player_, profile);
	if (s == Status::NotFound)
	{
		profile = PlayerProfile();
		profile.name = player_;
	}
	else if (s != Status::Ok)
	{
		view_.onMessage(std::string("couldn't load player stats: ") + statusName(s));
		return s;
	}

	if (record.outcome == GameOutcome::Win) profile.wins++;
	else profile.losses++;

	// Our shots sohuld only be the ones adding to accuracy so we add those to profile to be saved
	for (const ShotRecord& shot : record.shots)
	{
		if (!shot.mine) continue;

		profile.shotsFired++;
		if (shot.outcome != ShotOutcome::Miss) profile.shotsHit++;
	}

	s = profiles_.put(player_, profile);
	if (s != Status::Ok)
	{
		view_.onMessage(std::string("couldn't save player stats: ") + statusName(s));
		return s;
	}

	view_.onMessage("saved game " + record.gameId);
	return Status::Ok;
}