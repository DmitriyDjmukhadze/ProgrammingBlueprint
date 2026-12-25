#include "Utilitiys.h"
#include "Menu.h"

// BpCD Event

/// <summary>
/// Entry point for the Battleship game.
/// Initializes utility and menu systems, and launches the main menu.
/// </summary>
int main()
{
	Utilitiys U; ///< Utility class instance for console control and visuals
	Menu M;      ///< Menu class instance for game menu and logic

	U.BattleShip(); ///< Display the Battleship ASCII title screen
	Sleep(700);     ///< Pause briefly for effect
	U.setColor(Color::Green, Color::Black); ///< Set console color scheme

	U.FullScreen(); ///< Enable fullscreen mode
	M.menu();       ///< Launch the game menu
	U.FullScreen(); ///< Re-apply fullscreen after menu if needed
}