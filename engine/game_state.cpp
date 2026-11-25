#include "game_state.h"

GameState::GameState(const GameConfig& cfg)
	: cfg_(cfg), my_board_(cfg.boardWidth, cfg.boardHeight, CellState::Water) // We know we have water at everything
	, my_ships_(cfg), their_board_(cfg.boardWidth, cfg.boardHeight, CellState::Unknown)  // we know nothing 
    // about theirs obviously so we dont know whats water or ship so safer to do unkown as sad by staff code
{
}

Status GameState::place_fleet(const std::vector<ShipPlacement>& fleet)
{
    if (my_ships_.all_placed()) return Status::InvalidArgument; // If we already placed everything then its 
    // invalid as we dont have anythign to place

    // First we have to check on a fresh iteration so we dont have to undo changes if soemthing is incorrect
    Ships check(cfg_);

    // For each of our ships we want to check if it can be placed using shipplacement and if they are false then we 
    // have an invalid arg
    for (const ShipPlacement& p : fleet)
	{
		if (!check.place(p)) return Status::InvalidArgument;   // off the board or overlapping
	}
	if (!check.all_placed()) return Status::InvalidArgument; //something is wrong liek extra ships or lengths are messed up

    // Now we can assign them to the my_ships and give the ay okay, if somethign went wrogn and we had no copy 
    // we would have to empty out my_ships_
    my_ships_ = check;
	return Status::Ok;
}

Status GameState::apply(const MatchEvent& me)
{
	if (me.type == MatchEventType::ShotResult) return record_my_shot(me);
	if (me.type == MatchEventType::IncomingShot) return record_their_shot(me);
	return Status::Ok;   // YourTurn and GameOver we do not!! change a board
}

Status GameState::record_my_s(const MatchEvent& me)
{
    // If our shot is out of bounds or there is unknown values at the shot location then we return protocol error hjandling
    if (!their_board_.in_bounds(me.target)) return Status::ProtocolError;
	if (their_board_.at(me.target) != CellState::Unknown) return Status::ProtocolError;  

    // These are the actual changes we set their board to miss hit or sunk depending on what their board returns based on shot
    if (me.outcome == ShotOutcome::Miss) their_board_.set(me.target, CellState::Miss);
	else if (me.outcome == ShotOutcome::Hit) their_board_.set(me.target, CellState::Hit);
	else their_board_.set(me.target, CellState::Sunk);

    // Now we can return that everything is ay okay
	return Status::Ok;
}

// Lowkey jsut a copy of above but with slight local changes
Status GameState::record_their_s(const MatchEvent& me)
{
    // If our shot is out of bounds or there is unknown values at the shot location then we return protocol error hjandling
    if (!my_board_.in_bounds(me.target)) return Status::ProtocolError;
	if (my_board_.at(me.target) != CellState::Water) return Status::ProtocolError;  

    const ShotOutcome local = my_ships_.receive_shot(me.target);

    // These are the actual changes we set their board to miss hit or sunk depending on what their board returns based on shot
    if (local == ShotOutcome::Miss) my_board_.set(me.target, CellState::Miss);
	else my_board_.set(me.target, CellState::Hit);

    // If we disagree the nsomthing is wrong here so we shoudl blare our sirens so this doesnt go undetected
	if (local != me.outcome) return Status::ProtocolError;

    // Now we can return that everything is ay okay
	return Status::Ok;
}

// BoardSnapshot is just the cells of[y* width + x]. So rows (y) go on the outside loop
// whic hbrigns columns on the inside whic his simialr to BoardSnapshot::at()

BoardSnapshot GameState::mine() const
{

    BoardSnapshot snap;
    snap.width  = cfg_.boardWidth;
	snap.height = cfg_.boardHeight;

    for (int y = 0; y < snap.height; ++y)
    {
        for (int x = 0; x < snap.width; ++x)
        {
            const Coord c { x, y };
            const CellState shot = my_board_.at(c) // Water or its a hit or its a miss so we have to handle each one

            if (shot == CellState::Miss) snap.cells.push_back(CellState::Miss);
            else if (my_ships_.sunk_at(c)) snap.cells.push_back(CellState::Sunk);
            else if (shot == CellState::Hit) snap.cells.push_back(CellState::Hit);
            else if (my_ships_.occupied(c)) snap.cells.push_back(CellState::Ship);
            else snap.cells.push_back(CellState::Water);
        }
    }

    return snap;
}

BoardSnapshot GameState::theirs() const
{
	BoardSnapshot snap;
	snap.width  = cfg_.boardWidth;
	snap.height = cfg_.boardHeight;

	// their_board_ already holds exactly what the view should see obviously so:
	for (int y = 0; y < snap.height; ++y)
	{
		for (int x = 0; x < snap.width; ++x)
		{
			snap.cells.push_back(their_board_.at(Coord{ x, y }));
		}
	}
	return snap;
}