#include "engine.h"


Engine::Engine(const GameConfig& cfg) : cfg_(cfg) , player_{ Board(cfg.boardWidth, cfg.boardHeight, CellState::Water), Ships(cfg) }
	, enemy_{ Board(cfg.boardWidth, cfg.boardHeight, CellState::Water), Ships(cfg) }
{

}

Engine::Player Engine::other(Player p)
{
	// If player isn't us then its enemy, helper for distinguishing eachother
	// returns the enemy_ side if use and player if not
	if (p == Player::You) return Player::Opponent;
	return Player::You;
}

// Again the two cosnt and non const bloc kfor different const and non const callers that return whatever side we are asking for
Engine::Side& Engine::side(Player p)
{
	if (p == Player::You) return player_;
	return enemy_;
}

const Engine::Side& Engine::side(Player p) const
{
	if (p == Player::You) return player_;
	return enemy_;
}

// Game is over when the ships are sunk
bool Engine::game_over() const
{
	return player_.ships.all_sunk() || enemy_.ships.all_sunk();
}

Status Engine::fire(Player shooter, Coord target, ShotOutcome& outcome)
{
	// Every rejection happens before turn_ changes, so an illegal shot
	// doesnt uses up shooter's turn.
	
	// If the game is over how can we fire? so set as invalid which i believe is what its used for
	if (game_over()) return Status::InvalidArgument; 
	// again if its not the shoote's turn
	if (shooter != turn_) return Status::InvalidArgument;

	// We have to set the otehr person's board as the defender
	Side& defender = side(other(shooter));

	// We can't make illegal moves so we handle the error here instead of blocking at call
	if (!defender.board.in_bounds(target)) return Status::InvalidArgument;
	if (defender.board.at(target) != CellState::Water) return Status::InvalidArgument;

	const ShotOutcome result = defender.ships.receive_shot(target);

	// If we miss report miss and if not record hit for our defenders board
	if (result == ShotOutcome::Miss) defender.board.set(target, CellState::Miss);
	else defender.board.set(target, CellState::Hit);

	// It's now the other person's turn, set the outcome of the fire to the result and return that everything is ay okay :)
	turn_ = other(shooter);

	outcome = result;
	return Status::Ok;

}

