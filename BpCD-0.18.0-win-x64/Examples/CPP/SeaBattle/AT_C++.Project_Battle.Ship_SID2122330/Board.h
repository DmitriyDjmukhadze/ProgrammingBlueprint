#pragma once

#include <conio.h>
#include <iostream>
#include <vector>
#include <tuple>
#include <cstdlib>
#include "Utilitiys.h"

using namespace std;

/// <summary>
/// The Board class represents the player's or AI's grid in the Battleship game.
/// Handles ship placement, display, attacks, and interaction logic.
/// </summary>
class Board
{
    Utilitiys U; ///< Utility instance for console output and effects

private:
    int x, y; ///< Coordinates for internal use
    int key; ///< Keyboard input

    vector<int> shipSizes = { 4, 3, 2, 2, 1, 1, 1 }; ///< Default ship sizes

    char direction = 'H'; ///< Direction of ship placement (H or V)
    int cursorX = 0, cursorY = 0; ///< Cursor position on the board
    int cursorSize = 0; ///< Length of the ship currently being placed

    static const int SIZE = 10; ///< Board size (10x10)

    bool ShipAlive = true; ///< Flag to determine if a ship is alive (used for visual)
    int choice = 0; ///< Menu selection variable

public:
    vector<vector<char>> grid; ///< The actual 2D grid representing the board

    /// <summary>
    /// Initializes an empty board.
    /// </summary>
    Board();

    /// <summary>
    /// Sets cursor properties based on current placement.
    /// </summary>
    void coursor(int x, int y, int size, char dir);

    /// <summary>
    /// Displays the board in the console.
    /// </summary>
    void display(int x, int y, bool hideShips, bool AiBo, char ChinCha);

    /// <summary>
    /// Attempts to place a ship at a given location.
    /// </summary>
    bool placeShip(int x, int y, int size);

    /// <summary>
    /// Allows manual ship placement via keyboard.
    /// </summary>
    void placeShipsManually();

    /// <summary>
    /// Automatically places ships randomly.
    /// </summary>
    void placeShipsAutomatically();

    /// <summary>
    /// Executes an attack and returns true if it's a hit.
    /// </summary>
    bool attack(int x, int y);

    /// <summary>
    /// Checks if any ships remain on the board.
    /// </summary>
    bool hasShipsRemaining();

    /// <summary>
    /// Allows attack input through WASD and Enter controls.
    /// </summary>
    bool attackWithControls(Board& playerBoard, Board& aiBoard);

    /// <summary>
    /// Clears and resets the board.
    /// </summary>
    void clearBoard();
};