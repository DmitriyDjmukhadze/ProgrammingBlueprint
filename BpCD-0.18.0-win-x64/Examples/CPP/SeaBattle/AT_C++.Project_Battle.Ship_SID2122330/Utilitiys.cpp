#include "Utilitiys.h"

/// <summary>
/// Sets the color of console text and background.
/// </summary>
void Utilitiys::setColor(Color text, Color background)
{
    SetConsoleTextAttribute(hStdOut, (WORD)((background << 4) | text));
}

/// <summary>
/// Moves the console cursor to a specified (x, y) coordinate.
/// </summary>
void Utilitiys::SetCursor(int x, int y)
{
    COORD myCoords = { x, y };
    SetConsoleCursorPosition(hStdOut, myCoords);
}

/// <summary>
/// Clears the console screen using system command.
/// </summary>
void Utilitiys::Clear()
{
    system("cls");
}

/// <summary>
/// Simulates pressing F11 to toggle fullscreen mode.
/// </summary>
void Utilitiys::FullScreen()
{
    keybd_event(VK_F11, 0, 0, 0);
    keybd_event(VK_F11, 0, KEYEVENTF_KEYUP, 0);
}

/// <summary>
/// Displays the ASCII banner for the Options screen.
/// </summary>
void Utilitiys::Options()
{
    cout << "########  #### ######## ####  ######  ##     ## ##       ######## ##    ##     \n"
        << "##     ##  ##  ##        ##  ##    ## ##     ## ##          ##     ##  ##   ## \n"
        << "##     ##  ##  ##        ##  ##       ##     ## ##          ##      ####    ## \n"
        << "##     ##  ##  ######    ##  ##       ##     ## ##          ##       ##        \n"
        << "##     ##  ##  ##        ##  ##       ##     ## ##          ##       ##     ## \n"
        << "##     ##  ##  ##        ##  ##    ## ##     ## ##          ##       ##     ## \n"
        << "########  #### ##       ####  ######   #######  ########    ##       ##        \n";
}

/// <summary>
/// Displays the ASCII banner for the Main Menu.
/// </summary>
void Utilitiys::Menu()
{
    cout << "##     ## ######## ##    ## ##     ##        \n"
        << "###   ### ##       ###   ## ##     ##     ## \n"
        << "#### #### ##       ####  ## ##     ##     ## \n"
        << "## ### ## ######   ## ## ## ##     ##        \n"
        << "##     ## ##       ##  #### ##     ##     ## \n"
        << "##     ## ##       ##   ### ##     ##     ## \n"
        << "##     ## ######## ##    ##  #######         \n";
}

/// <summary>
/// Displays the ASCII banner for the Game Over screen.
/// </summary>
void Utilitiys::GameOver()
{
    setColor(White, Blue);

    cout << " ######      ###    ##     ## ########     #######  ##     ## ######## ########    \n"
        << "##    ##    ## ##   ###   ### ##          ##     ## ##     ## ##       ##     ##   \n"
        << "##         ##   ##  #### #### ##          ##     ## ##     ## ##       ##     ##   \n"
        << "##   #### ##     ## ## ### ## ######      ##     ## ##     ## ######   ########    \n"
        << "##    ##  ######### ##     ## ##          ##     ##  ##   ##  ##       ##   ##     \n"
        << "##    ##  ##     ## ##     ## ##          ##     ##   ## ##   ##       ##    ##    \n"
        << " ######   ##     ## ##     ## ########     #######     ###    ######## ##     ##   \n";

    setColor(Green, Black);
}

/// <summary>
/// Displays the ASCII banner for the Pause screen.
/// </summary>
void Utilitiys::Pause()
{
    setColor(White, Black);

    cout << "########     ###    ##     ##  ######  ########       \n"
        << "##     ##   ## ##   ##     ## ##    ## ##           ##\n"
        << "##     ##  ##   ##  ##     ## ##       ##           ##\n"
        << "########  ##     ## ##     ##  ######  ######           \n"
        << "##        ######### ##     ##       ## ##           ##\n"
        << "##        ##     ## ##     ## ##    ## ##           ##\n"
        << "##        ##     ##  #######   ######  ########       \n";

    setColor(Green, Black);
}

/// <summary>
/// Displays the ASCII title screen for the game.
/// </summary>
void Utilitiys::BattleShip()
{
    setColor(White, Blue);
    SetCursor(24, 12);
    cout <<
        "\n ######  ########    ###       ########     ###    ######## ##       ########\n"
        "##    ## ##         ## ##      ##     ##   ## ##      ##    ##       ##\n"
        "##       ##        ##   ##     ##     ##  ##   ##     ##    ##       ##\n"
        " ######  ######   ##     ##    ########  ##     ##    ##    ##       ######\n"
        "      ## ##       #########    ##     ## #########    ##    ##       ##\n"
        "##    ## ##       ##     ##    ##     ## ##     ##    ##    ##       ##\n"
        " ######  ######## ##     ##    ########  ##     ##    ##    ######## ########" << endl;
}

/// <summary>
/// Displays different messages based on game events.
/// </summary>
/// <param name="n">Message index (0-9)</param>
void Utilitiys::Words(int n)
{
    char variant[11][50] =
    {
        "THE ENEMY IS THINKING...       ",
        "THE ENEMY MISSED!              ",
        "THE ENEMY HIT!                 ",
        "THE ENEMY WON... DONT BE SAD...",
        "YOUR TURN                      ",
        "YOU MISSED...                  ",
        "YOU HIT!                       ",
        "YOU WON, CONGRATULATIONS!      "
    };

    SetCursor(28, 12);
    setColor(Black, Black);

    for (size_t i = 0; i < 25; i++)
    {
        cout << variant[10][i];
        cout << variant[10][i];
    }

    SetCursor(28, 12);

    if (n > 0 && n < 4) 
        setColor(Red, Black);
    else if (n == 0)
        setColor(Green, Black);
    else
        setColor(White, Black);

    for (size_t i = 0; i < 30; i++)
    {
        cout << variant[n][i];
    }

    setColor(Green, Black);
}