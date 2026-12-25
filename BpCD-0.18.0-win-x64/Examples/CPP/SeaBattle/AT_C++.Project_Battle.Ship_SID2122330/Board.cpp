#include "Board.h"

/// <summary>
/// Constructor initializes the board with empty cells ('.')
/// </summary>
Board::Board()
{
    grid = vector<vector<char>>(SIZE, vector<char>(SIZE, '.'));
}

/// <summary>
/// Displays the board in the console with optional hiding of ships and cursor highlighting.
/// </summary>
void Board::display(int X, int Y, bool hideShips, bool Aib, char ChinCha)
{
    cout << "   ";
    for (int i = 0; i < SIZE; i++) {
        cout << i << " ";
    }
    cout << "\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i << " |";
        for (int j = 0; j < SIZE; j++)
        {
            bool isCursor = false;

            // Determine cursor position based on mode
            if (ChinCha == 'P')
            {
                if (direction == 'H' && i == cursorX && j >= cursorY && j < cursorY + cursorSize)
                    isCursor = true;

                if (direction == 'V' && j == cursorX && i >= cursorY && i < cursorY + cursorSize)
                    isCursor = true;
            }
            else if (ChinCha == 'A' && Aib)
            {
                if (i == cursorX && j == cursorY)
                    isCursor = true;
            }

            // Render grid cell based on content
            if (isCursor)
            {
                cout << "[]";
            }
            else if (grid[i][j] == 'S')
            {
                cout << (hideShips ? ". " : "S ");
            }
            else if (grid[i][j] == 'X')
            {
                cout << "X ";
            }
            else if (grid[i][j] == '*')
            {
                cout << (ShipAlive ? ". " : "* ");
            }
            else if (grid[i][j] == 'O')
            {
                cout << "O ";
            }
            else
            {
                cout << ". ";
            }
        }
        cout << "|\n";
    }
}

/// <summary>
/// Sets the cursor's coordinates and size based on direction.
/// </summary>
void Board::coursor(int x, int y, int size, char dir)
{
    direction = dir;

    if (dir == 'H')
    {
        cursorX = x;
        cursorY = y;
        cursorSize = size;
    }
    else if (dir == 'V')
    {
        cursorX = y;
        cursorY = x;
        cursorSize = size;
    }
}

/// <summary>
/// Places a ship on the board at specified coordinates and direction.
/// </summary>
bool Board::placeShip(int x, int y, int size)
{
    if (direction == 'H')
    {
        if (y + size > SIZE) return false;

        for (int i = 0; i < size; i++)
        {
            if (grid[x][y + i] != '.') return false;
        }

        for (int i = 0; i < size; i++) grid[x][y + i] = 'S';

        // Mark surrounding cells with '*'
        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= size; j++)
            {
                int nx = x + i;
                int ny = y + j;
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny] == '.')
                    grid[nx][ny] = '*';
            }
        }
    }
    else if (direction == 'V')
    {
        if (x + size > SIZE) return false;

        for (int i = 0; i < size; i++)
        {
            if (grid[x + i][y] != '.') return false;
        }

        for (int i = 0; i < size; i++) grid[x + i][y] = 'S';

        for (int i = -1; i <= size; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                int nx = x + i;
                int ny = y + j;
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny] == '.')
                    grid[nx][ny] = '*';
            }
        }
    }
    else return false;

    return true;
}

/// <summary>
/// Allows player to place ships manually using keyboard input.
/// </summary>
void Board::placeShipsManually() 
{
    U.Clear();

    int x = 0, y = 0;
    char d = direction;

    for (int i = 0; i < shipSizes.size(); i++)
    {
        bool placed = false;
        while (!placed)
        {
            U.Clear();
            coursor(x, y, shipSizes[i], d);
            display(-1, -1, false, true, 'P');

            cout << "Placing ship of size " << shipSizes[i] << "\n"
                << "Use W/A/S/D to move, R to rotate, Enter to place\n";

            cout << "Position: ( x:" << x << ", y:" << y << ") Direction: "
                << (d == 'H' ? "Horizontal" : "Vertical") << "\n";

            int key = _getch();
            if (key == 27 || key == 'p' || key == 'P') {
                throw string("PAUSE_EXIT");
            }
            else if (key == 'S' || key == 's' || key == 80) x = min(x + 1, SIZE - 1);
            else if (key == 'w' || key == 'W' || key == 72) x = max(x - 1, 0);
            else if (key == 'a' || key == 'A' || key == 75) y = max(y - 1, 0);
            else if (key == 'd' || key == 'D' || key == 77) y = min(y + 1, SIZE - 1);
            else if (key == 'r' || key == 'R') d = (d == 'H') ? 'V' : 'H';
            else if (key == 13) {
                if (placeShip(x, y, shipSizes[i])) placed = true;
                else {
                    cout << "Invalid position! Try again.\n";
                    Sleep(200);
                }
            }
        }
    }
}

/// <summary>
/// Randomly places ships on the board for AI or auto placement.
/// </summary>
void Board::placeShipsAutomatically() 
{
    int x = 0;
    int y = 0;
    vector<int> shipSizes = { 4, 3, 2, 2, 1, 1, 1 };
    char der = direction;

    for (int size : shipSizes) 
    {
        bool placed = false;
        while (!placed) 
        {
            x = rand() % SIZE;
            y = rand() % SIZE;
            der = (rand() % 2 == 0) ? 'H' : 'V';
            placed = placeShip(x, y, size);
        }
    }
}

/// <summary>
/// Executes an attack at the given coordinates. Returns true if it's a hit.
/// </summary>
bool Board::attack(int x, int y)
{
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
    {
        cout << "Out of bounds! Try again.\n(Press any button)";
        _getch();
    }
    else if (grid[x][y] == 'X' || grid[x][y] == 'O')
    {
        cout << "Already attacked here! Try again.\n(Press any button)";
        _getch();
    }
    else if (grid[x][y] == '.' || grid[x][y] == '*')
    {
        U.Words(5);
        Sleep(700);
        grid[x][y] = 'O';
        return false;
    }
    else if (grid[x][y] == 'S')
    {
        U.Words(6);
        Sleep(700);
        grid[x][y] = 'X';
        return true;
    }
}

/// <summary>
/// Checks if any ships are remaining on the board.
/// </summary>
bool Board::hasShipsRemaining() {
    for (auto& row : grid) {
        for (char cell : row) {
            if (cell == 'S') return true;
        }
    }
    return false;
}

/// <summary>
/// Allows user to attack enemy board using W/A/S/D and Enter.
/// </summary>
bool Board::attackWithControls(Board& playerBoard, Board& aiBoard)
{
    while (true)
    {
        U.Clear();

        cout << "Your Board:\n";
        playerBoard.display(-1, -1, false, false, 0);
        cout << "\nEnemy Board:\n";
        aiBoard.display(cursorX, cursorY, true, true, 'A');
        cout << "\nMove: W/A/S/D, Attack: Enter\n'X' is Hit, 'O' is Miss." << endl;
        cout << "Position: ( X=" << cursorX << " Y=" << cursorY << ")" << endl;
        U.Words(4);

        key = _getch();
        if (key == 27 || key == 'p' || key == 'P') {
            throw string("PAUSE_EXIT");
        }
        else if (key == 'S' || key == 's' || key == 80) cursorX = min(cursorX + 1, SIZE - 1);
        else if (key == 'w' || key == 'W' || key == 72) cursorX = max(cursorX - 1, 0);
        else if (key == 'a' || key == 'A' || key == 75) cursorY = max(cursorY - 1, 0);
        else if (key == 'd' || key == 'D' || key == 77) cursorY = min(cursorY + 1, SIZE - 1);
        else if (key == 13 || key == 32) return aiBoard.attack(cursorX, cursorY);
    }
}

/// <summary>
/// Resets the board to its initial empty state.
/// </summary>
void Board::clearBoard()
{
    grid = vector<vector<char>>(SIZE, vector<char>(SIZE, '.'));
}