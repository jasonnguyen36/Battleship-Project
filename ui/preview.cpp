// Standalone visual fixture, NOT a game engine or bot.
#include "graphical_view.h"
int main() {
    // Set up a fake 10x10 match with the standard five ship lengths.
    GraphicalView view;
    MatchInfo info{"preview", "staff-random (demo)", {10, 10, {5, 4, 3, 3, 2}}};
    view.onMatchStart(info);
    // Fixed sample positions, not a placement algorithm.
    std::vector<ShipPlacement> fleet = {{5, {1, 1}, true}, {4, {7, 3}, false}, {3, {1, 6}, true}, {3, {4, 8}, true}, {2, {3, 3}, true}};
    view.setOwnFleet(fleet);
    // Prepare sample snapshots to demonstrate each visual state.
    BoardSnapshot a{10, 10, std::vector<CellState>(100, CellState::Water)}, b{10, 10, std::vector<CellState>(100, CellState::Unknown)};
    for (auto p:fleet)for (int i = 0;i<p.length;i++)a.cells[(p.origin.y+(p.horizontal?0:i))*10+p.origin.x+(p.horizontal?i:0)] = CellState::Ship;
    a.cells[12] = CellState::Hit;
    a.cells[6] = a.cells[58] = CellState::Miss;
    b.cells[22] = b.cells[37] = b.cells[78] = CellState::Miss;
    b.cells[54] = b.cells[55] = b.cells[56] = CellState::Sunk;
    view.onBoards(a, b);
    // Send six scripted shot results to demonstrate the event log and stats.
    for (int i = 0;i<6;i++) {
        MatchEvent e;
        e.type = MatchEventType::ShotResult;
        e.target =  i<3?Coord{4+i, 5}:Coord{i == 3?2:i == 4?7:8, i == 3?2:i == 4?3:7};
        e.outcome = i<2?ShotOutcome::Hit:i == 2?ShotOutcome::Sunk:ShotOutcome::Miss;
        view.onEvent(e);
    }
    // Keep the final sample frame visible until the window closes.
    view.holdOpen();
}
