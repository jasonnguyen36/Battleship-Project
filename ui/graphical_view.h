#ifndef LOWKEYEVIL_GRAPHICAL_VIEW_H
#define LOWKEYEVIL_GRAPHICAL_VIEW_H
#include "game_view.h"
#include <deque>
// Concrete display implementation of the staff-provided GameView interface.
class GraphicalView : public GameView {
    // Cached snapshots are for drawing only; the engine owns the actual game.
    BoardSnapshot own, enemy;
    // Friendly breed index per board cell (-1 means no breed assigned).
    std::vector<int> breeds;
    // Optional targeting probabilities supplied by the engine.
    std::vector<double> heat;
    // Recent messages, newest first.
    std::deque<std::string> log;
    std::string opponent, status;
    // Delay in milliseconds and display-only statistics.
    int delay, attempts = 0, hits = 0, flocks = 0, total = 0;
    // Window, heatmap toggle and match-completion flags.
    bool open = false, showHeat = false, finished = false;
    // Internal drawing, logging and delay helpers.
    void render();
    void note(const std::string&);
    void wait(int ms);
public:
    explicit GraphicalView(int delayMs = 0);
    ~GraphicalView() override;
    GraphicalView(const GraphicalView&) = delete;
    GraphicalView& operator=(const GraphicalView&) = delete;
    // Callbacks invoked by the engine through GameView.
    void onMatchStart(const MatchInfo&) override;
    void onBoards(const BoardSnapshot&, const BoardSnapshot&) override;
    void onEvent(const MatchEvent&) override;
    void onMessage(const std::string&) override;
    void onHeatmap(int, int, const std::vector<double>&) override;
    // Optional UI-only metadata: call after onMatchStart with OUR fleet only.
    void setOwnFleet(const std::vector<ShipPlacement>&);
    void holdOpen();
};
#endif
