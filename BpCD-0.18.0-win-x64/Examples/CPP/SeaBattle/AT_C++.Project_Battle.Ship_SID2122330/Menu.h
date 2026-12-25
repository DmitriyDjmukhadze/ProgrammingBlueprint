#pragma once

#include "AI.h"
#include "Utilitiys.h"

using namespace std;

#undef max 

/// <summary>
/// The Menu class handles user interactions with the main menu,
/// game start process, difficulty settings, and pause functionality.
/// </summary>
class Menu
{
    AI ai; ///< Instance of AI class to handle computer moves
    Utilitiys U; ///< Utility instance for visual console effects

public:
    Board playerBoard, aiBoard; ///< Player and AI game boards

private:
    string difficulty = Def_Difficulty; ///< Current difficulty setting

    int key; ///< Key input handler
    int choice = 0; ///< Current menu selection

    static const int menu_size = 3; ///< Number of options in main menu
    string menu_options[menu_size]; ///< Main menu option labels

public:
    /// <summary>
    /// Constructor initializes menu options.
    /// </summary>
    Menu() {
        menu_options[0] = "Start";
        menu_options[1] = "Options";
        menu_options[2] = "Exit";
    }

private:
    /// <summary>
    /// Launches a new game session.
    /// </summary>
    bool Start();

    static const int Def_size = 3; ///< Number of difficulty levels

    string Def_options[Def_size] = {
        "Easy",
        "Medium",
        "Hard",
    };

    string Def_Difficulty = "Medium"; ///< Default difficulty

    /// <summary>
    /// Opens the difficulty options menu.
    /// </summary>
    bool Options();

    static const int YnN_size = 2; ///< Options for Yes/No input
    string YnN_options[YnN_size] = {
        "Yes",
        "No",
    };

public:
    /// <summary>
    /// Displays the main game menu.
    /// </summary>
    bool menu();

    /// <summary>
    /// Displays the pause menu during a game.
    /// </summary>
    bool PauseMenu();

    bool Game();
};
