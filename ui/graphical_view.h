#ifndef LOWKEYEVIL_GRAPHICAL_VIEW_H
#define LOWKEYEVIL_GRAPHICAL_VIEW_H
#include "game_view.h"
#include <deque>
class GraphicalView : public GameView {
    BoardSnapshot own, enemy;
    std::vector<int> breeds;
    std::vector<double> heat;
    std::deque<std::string> log;
    std::string opponent, status;
    int delay, attempts=0, hits=0, flocks=0, total=0;
    bool open=false, showHeat=false, finished=false;
    void render();
    void note(const std::string&);
    void wait(int ms);
public:
    explicit GraphicalView(int delayMs=0);
    ~GraphicalView() override;
    GraphicalView(const GraphicalView&)=delete;
    GraphicalView& operator=(const GraphicalView&)=delete;
    void onMatchStart(const MatchInfo&) override;
    void onBoards(const BoardSnapshot&,const BoardSnapshot&) override;
    void onEvent(const MatchEvent&) override;
    void onMessage(const std::string&) override;
    void onHeatmap(int,int,const std::vector<double>&) override;
    // Optional UI-only metadata: call after onMatchStart with OUR fleet only.
    void setOwnFleet(const std::vector<ShipPlacement>&);
    void holdOpen();
};
#endif
