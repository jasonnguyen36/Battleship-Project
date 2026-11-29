//Including Everything
#include "ascii_view.h"
#include <iostream>
#include <thread>
#include <chrono>

//Constructor for turn delay
AsciiView::AsciiView(int delay) : delayMs(delay)
{
}

//Displays supplied message
void AsciiView::onMessage(const std::string& text)
{
    std::cout << text << std::endl;
}

char AsciiView::cellToChar(CellState state)
{
    //Depending on the cellstate it returns a character to the ascii
    if (state == CellState::Unknown)
    {
        return '.';
    }

    if (state == CellState::Water)
    {
        return '.';
    }

    if (state == CellState::Miss)
    {
        return 'o';
    }

    if (state == CellState::Ship)
    {
        return '#';
    }

    if (state == CellState::Hit)
    {
        return 'X';
    }

    if (state == CellState::Sunk)
    {
        return 'S';
    }

    //Returns a character even if there is an unexpected state
    return '?';
}

//Receives numerical coordinates and converts to string coordinates relating to board
std::string AsciiView::coordToString(int x, int y)
{
    char letter = 'A' + x;
    int row = (y + 1);

    std::string result = letter + std::to_string((row));
    return result;
    
}

//Function receives match info from engine then displays
void AsciiView::onMatchStart(const MatchInfo& info)
{
    opponent = info.opponent;
    std::cout << "=== BATTLESHIP (MADE BY TEAM LOWKEYEVIL) ===" << std::endl;
    std::cout << "Match ID: " << info.gameId << std::endl;

    std::cout << "Opponent: " << opponent << std::endl;
    std::cout << "Board Size: " << info.config.boardWidth << "x" << info.config.boardHeight << std::endl;
    std::cout << "========================================\n" <<std::endl;
    std::cout << "Starting match..." << std::endl;

}

//Actual Ascii Board Visual
void AsciiView::onBoards(const BoardSnapshot& mine, const BoardSnapshot& theirs)
{
    // Prints board titles
    std::cout << "YOUR FLEET";

    int boardWidth = 3 + (2 * mine.width);

    // Subtracts the 10-character title length and add a 6-space gap.
    for (int i = 0; i < boardWidth - 4; i++)
    {
        std::cout << " ";
    }

    std::cout << "ENEMY BOARD" << std::endl;
    std::cout << std::endl;

    // Prints column letters for both boards
    std::cout << "   ";

    for (int x = 0; x < mine.width; x++)
    {
        std::cout << char('A' + x) << " ";
    }

    std::cout << "         ";

    for (int x = 0; x < theirs.width; x++)
    {
        std::cout << char('A' + x) << " ";
    }

    std::cout << std::endl;

    // Loops through each row
    for (int y = 0; y < mine.height; y++)
    {
        // Prints row number for our board
        if (y + 1 < 10)
        {
            std::cout << " ";
        }

        std::cout << y + 1 << " ";

        // Prints board
        for (int x = 0; x < mine.width; x++)
        {
            std::cout << cellToChar(mine.at(x, y)) << " ";
        }

        // Spacing between boards
        std::cout << "      ";

        // Prints enemy row number
        if (y + 1 < 10)
        {
            std::cout << " ";
        }

        std::cout << y + 1 << " ";

        // Prints enemy board
        for (int x = 0; x < theirs.width; x++)
        {
            std::cout << cellToChar(theirs.at(x, y)) << " ";
        }

        std::cout << std::endl;
    }

    // Prints legend
    std::cout << std::endl;
    std::cout << "# = Ship" << std::endl;
    std::cout << "X = Hit" << std::endl;
    std::cout << "o = Miss" << std::endl;
    std::cout << "S = Sunk" << std::endl;
    std::cout << ". = Empty/Unknown" << std::endl;

    // Applies turn delay
    std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
}

//Announces events
void AsciiView::onEvent(const MatchEvent& event)
{
    // Checks for our turn
    if (event.type == MatchEventType::YourTurn)
    {
        std::cout << "Your turn!" << std::endl;
    }

    // Checks for our shot result
    if (event.type == MatchEventType::ShotResult)
    {
        // Converts target coordinates
        std::string coordinate = coordToString(event.target.x, event.target.y);

        // Prints who fired and where
        std::cout << "Lowkeyevil fires at " << coordinate << " - ";

        // Checks the outcome
        if (event.outcome == ShotOutcome::Hit)
        {
            std::cout << "HIT";
        }

        else if (event.outcome == ShotOutcome::Miss)
        {
            std::cout << "MISS";
        }

        else if (event.outcome == ShotOutcome::Sunk)
        {
            std::cout << "SUNK (Ship length: " << event.sunkLength << ")";
        }

        std::cout << std::endl;
    }

    // Checks if it is an incoming shot
    if (event.type == MatchEventType::IncomingShot)
    {
        // Converts target coordinates
        std::string coordinate = coordToString(event.target.x, event.target.y);

        // Prints opponent name and coordinates
        std::cout << opponent << " fires at " << coordinate << " - ";

        // Checks the outcome
        if (event.outcome == ShotOutcome::Hit)
        {
            std::cout << "HIT";
        }
        else if (event.outcome == ShotOutcome::Miss)
        {
            std::cout << "MISS";
        }
        else if (event.outcome == ShotOutcome::Sunk)
        {
            std::cout << "SUNK (Ship length: " << event.sunkLength << ")";
        }

        std::cout << std::endl;
    }

    // Checks if the game is over
    if (event.type == MatchEventType::GameOver)
    {
        std::cout << "========================" << std::endl;

        // Checks whether we won or lost
        if (event.won)
        {
            std::cout << "GAME OVER - YOU WIN!" << std::endl;
        }

        else
        {
            std::cout << "GAME OVER - YOU LOSE!" << std::endl;
        }

        // Displays the reason
        std::cout << "Reason: " << event.reason << std::endl;

        std::cout << "========================" << std::endl;
    }
}