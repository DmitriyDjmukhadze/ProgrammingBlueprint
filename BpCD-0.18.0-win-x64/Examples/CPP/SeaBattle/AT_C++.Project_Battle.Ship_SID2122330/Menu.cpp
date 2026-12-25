#include "Menu.h"

/// <summary>
/// Starts a new game session, handling ship placement and gameplay loop.
/// </summary>
bool Menu::Start()
{
    Menu::playerBoard, aiBoard;

    playerBoard.clearBoard();
    aiBoard.clearBoard();

    difficulty = Def_Difficulty;

    while (true)
    {
        srand(time(0));

        U.Clear();
        cout << "Do you want to place ships manually?\n";

        for (int i = 0; i < YnN_size; i++)
        {
            cout << (i == choice ? "--> " : "    ") << YnN_options[i] << endl;
        }

        key = _getch();
        choice = (key == 'W' || key == 'w' || key == 119) ? (choice - 1 + YnN_size) % YnN_size
            : (key == 'S' || key == 's' || key == 115) ? (choice + 1) % YnN_size
            : choice;

        if (key == 13)
        {
            switch (choice)
            {
            case 0:
                try
                {
                    playerBoard.placeShipsManually();
                }
                catch (const string& e) {
                    if (e == "PAUSE_EXIT") {
                        if (!PauseMenu()) return true;
                        continue;
                    }
                }
                break;
            case 1:
                playerBoard.placeShipsAutomatically();
                break;
            default:
                cout << "Wrong button, please try again." << endl;
            }
            break;
        }
    }

    U.Clear();
    aiBoard.placeShipsAutomatically();

    Game();

    U.Clear();
    U.GameOver();
    cout << endl;
    cout << "Press any button to continue" << endl;
    _getch();
}

/// <summary>
/// Displays options menu to set the game's difficulty.
/// </summary>
bool Menu::Options()
{
    while (true)
    {
        U.Clear();
        U.Options();

        cout << "Please choose the difficulty of the game.\nPresent Difficulty is: " << Def_Difficulty << endl;

        for (int i = 0; i < Def_size; i++)
        {
            cout << (i == choice ? "--> " : "    ") << Def_options[i] << endl;
        }

        key = _getch();
        choice = (key == 'w' || key == 'W' || key == 72) ? (choice - 1 + Def_size) % Def_size
            : (key == 'S' || key == 's' || key == 80) ? (choice + 1) % Def_size
            : choice;

        if (key == 13)
        {
            switch (choice)
            {
            case 0:
                Def_Difficulty = "Easy";
                return true;
            case 1:
                Def_Difficulty = "Medium";
                return true;
            case 2:
                Def_Difficulty = "Hard";
                return true;
            }
        }
        else if (key == 27)
        {
            return true;
        }
    }
}

/// <summary>
/// Main menu interface for the game.
/// </summary>
bool Menu::menu()
{
    string Difficulty;

    while (true)
    {
        U.Clear();
        U.Menu();
        cout << endl;

        for (int i = 0; i < menu_size; i++)
        {
            cout << (i == choice ? "--> " : "    ") << menu_options[i] << endl;
        }

        key = _getch();
        choice = (key == 72) ? (choice - 1 + menu_size) % menu_size
            : (key == 80) ? (choice + 1) % menu_size
            : (key == 119) ? (choice - 1 + menu_size) % menu_size
            : (key == 115) ? (choice + 1) % menu_size
            : choice;

        if (key == 13)
        {
            U.Clear();

            switch (choice)
            {
            case 0:
                Start();
                break;
            case 1:
                Options();
                break;
            case 2:
                return 0;
            }
        }
    }
}

/// <summary>
/// Pause menu shown during gameplay.
/// </summary>
bool Menu::PauseMenu() {
    while (true) {
        U.Clear();
        U.Pause();
        cout << endl;
        cout << (choice == 0 ? "--> " : "    ") << "Resume Game\n";
        cout << (choice == 1 ? "--> " : "    ") << "Main Menu\n";

        key = _getch();
        choice = (key == 'w' || key == 'W' || key == 72) ? (choice - 1 + 2) % 2 :
            (key == 's' || key == 'S' || key == 80) ? (choice + 1) % 2 : choice;

        if (key == 13) {
            if (choice == 0)
                return true;  // Resume
            else
                return false; // Go to main menu
        }
    }
}

/// <summary>
/// Handles the main game loop where the player and AI take turns attacking.
/// Continues until either the player's or AI's ships are completely destroyed.
/// Includes functionality to pause and resume gameplay.
/// </summary>
bool Menu::Game()
{
    try
    {
        /// Main game loop continues while both sides have ships remaining
        while (playerBoard.hasShipsRemaining() && aiBoard.hasShipsRemaining())
        {
            U.Clear();

            /// Display the player's current board state without hiding ships
            playerBoard.display(-1, -1, false, false, 0);

            /// Display the AI's board state, hiding AI ships for fair gameplay
            aiBoard.display(-1, -1, true, true, 'A');

            /// Inform the player how to perform attacks
            cout << "Enter coordinates to attack (x y): \n";
            cout << "Use W/A/S/D to move, Enter or Space to attack\n";

            /// Allow the player to attack AI's board using controls
            aiBoard.attackWithControls(playerBoard, aiBoard);

            /// Execute AI's turn based on selected difficulty
            ai.makeMove(playerBoard, difficulty);
            Sleep(500); ///< Brief pause for better readability and user experience

            /// Check if the AI has any ships remaining; if not, the player wins
            if (!aiBoard.hasShipsRemaining())
            {
                U.Words(7); ///< Display victory message for player
                Sleep(1000); ///< Pause to allow the player to read the message
                break; ///< End the game loop
            }

            /// Check if the player has any ships remaining; if not, AI wins
            if (!playerBoard.hasShipsRemaining())
            {
                U.Words(3); ///< Display defeat message for player
                Sleep(1000); ///< Pause to allow the player to read the message
                break; ///< End the game loop
            }
        }
    }
    catch (const string& e)
    {
        /// Handle pause functionality during gameplay
        if (e == "PAUSE_EXIT")
        {
            /// Display pause menu; if player chooses not to resume, exit to main menu
            if (!PauseMenu())
                return true;
            else
            {
                /// If player resumes, continue the game loop recursively
                return Game();
            }
        }
    }
}