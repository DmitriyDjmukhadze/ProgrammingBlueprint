#pragma once

#include "Board.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#pragma once

#include "Board.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include "Utilitiys.h"

using namespace std;

/// <summary>
/// AI class handles logic for computer-controlled player behavior.
/// Includes move decision-making for different difficulty levels.
/// </summary>
class AI {

    Utilitiys U; ///< Utility functions for display and messaging

private:
    int shipAlive = true;

    char dir = 'H'; ///< Current direction (H: horizontal, V: vertical)
    vector<pair<int, int>> hitList; ///< Cells to target based on previous hits
    int Miss = true; ///< Was the last move a miss?

    static const int SIZE = 10; ///< Board size

    bool left = false, right = false, up = false, down = false, hit = false, randA = false;
    bool Finishing = false; ///< Flag to finish ship
    

    bool destroid, destroing = false; ///< Ship status flags

    vector<vector<char>> Grid; ///< Copy of the opponent's board grid

    char lvl = 0; ///< Current difficulty level indicator ('E', 'M', 'H')

public:
    /// <summary>
    /// Determines and executes AI's move.
    /// </summary>
    void makeMove(Board& playerBoard, string difficulty);

    /// <summary>
    /// Performs attack logic and returns if it was a hit.
    /// </summary>
    bool AI_attack(int x, int y);

    /// <summary>
    /// Adds adjacent cells to the hit list for follow-up.
    /// </summary>
    void addAdjacentCells(int x, int y);

    /// <summary>
    /// Continues attack in the same direction after a hit.
    /// </summary>
    void hited(int& x, int& y);

    /// <summary>
    /// Reverses direction or changes axis after a miss.
    /// </summary>
    void miss(int& x, int& y);

    /// <summary>
    /// Switches attack direction logic when ship not found.
    /// </summary>
    void ChangeDir();
};