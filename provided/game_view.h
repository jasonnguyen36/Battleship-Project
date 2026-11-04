// game_view.h — rendering.
// Staff-provided interface. Implement it; do not modify it.
//
// Implementations: AsciiView (terminal, written by hand) and a graphical view
// (agent-built, wired in via the `ui` block of CMakeLists.txt). The engine
// talks to either through this interface and cannot tell them apart.

#ifndef EC327_GAME_VIEW_H
#define EC327_GAME_VIEW_H

#include <string>
#include <vector>

#include "game_types.h"
#include "match.h"

class GameView {
 public:
  virtual ~GameView() = default;

  // A match was found and configured.
  virtual void onMatchStart(const MatchInfo& info) = 0;

  // Fresh snapshots after every state change. `mine` is this player's board;
  // `theirs` holds only revealed information (Unknown / Miss / Hit / Sunk).
  virtual void onBoards(const BoardSnapshot& mine,
                        const BoardSnapshot& theirs) = 0;

  // Every MatchEvent, as it happens. A GameOver event is always the last.
  virtual void onEvent(const MatchEvent& event) = 0;

  // Errors and status notes ("saved game g_0042").
  virtual void onMessage(const std::string& text) = 0;

  // Optional: a targeting heatmap, width * height values, row-major, each in
  // [0, 1]. The default does nothing.
  virtual void onHeatmap(int width, int height,
                         const std::vector<double>& values) {}
};

#endif  // EC327_GAME_VIEW_H
