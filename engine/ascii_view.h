#ifndef ASCII_VIEW_H
#define ASCII_VIEW_H

#include <string>
#include "game_view.h"


class AsciiView : public GameView
{
    private:
        std::string opponent;
        int delayMs;

        char cellToChar(CellState state);
        std::string coordToString(int x, int y);


    public: 
    AsciiView(int delay);

    void onMatchStart(const MatchInfo& info) override;
    void onBoards(const BoardSnapshot& mine, const BoardSnapshot& theirs) override;
    void onEvent(const MatchEvent& event) override;
    void onMessage(const std::string& text) override;

};


#endif