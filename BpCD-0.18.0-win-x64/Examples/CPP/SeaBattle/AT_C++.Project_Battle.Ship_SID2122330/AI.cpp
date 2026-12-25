#include "AI.h"

/// <summary>
/// Makes the AI perform a move based on the specified difficulty.
/// </summary>
/// <param name="playerBoard">Reference to the player's board</param>
/// <param name="difficulty">Difficulty level: Easy, Medium, Hard</param>
void AI::makeMove(Board& playerBoard, string difficulty)
{
    int x, y;
    srand(time(nullptr));

    Grid = playerBoard.grid;

    if (difficulty == "Easy")
    {
        lvl = 'E';

        /// Generate random coordinates and perform attack
        x = rand() % 10;
        y = rand() % 10;

        AI_attack(x, y);
        playerBoard.grid = Grid;
        hitList.clear();
    }
    else if (difficulty == "Medium")
    {
        lvl = 'M';

        /// If we have recorded a hit, try to finish the ship
        if (!hitList.empty())
        {
            randA = true;
            destroid = false;
            tie(x, y) = hitList.back();
            hitList.pop_back();

            hit = AI_attack(x, y);

            if (destroid)
            {
                hitList.clear();
                Miss = false;
                hit = false;
            }
            else if (!destroid)
            {
                if (Miss)
                {
                    if (hit)
                    {
                        Miss = false;
                        hited(x, y);
                    }
                    else
                    {
                        miss(x, y);
                        hited(x, y);
                        Miss = true;
                    }
                }
                else if (!Miss)
                {
                    if (hit)
                    {
                        destroing = true;
                        hited(x, y);
                        Miss = false;
                    }
                    else
                    {
                        miss(x, y);
                        hited(x, y);
                        Miss = true;
                    }
                }

                hitList.push_back(make_pair(x, y));
            }
        }
        else
        {
            /// No previous hits - perform random attack
            x = rand() % 10;
            y = rand() % 10;

            randA = false;
            hit = AI_attack(x, y);

            if (hit) addAdjacentCells(x, y);
        }
    }
    else if (difficulty == "Hard")
    {
        lvl = 'H';

        if (!hitList.empty())
        {
            randA = true;
            destroid = false;
            tie(x, y) = hitList.back();
            hitList.pop_back();

            hit = AI_attack(x, y);

            if (destroid)
            {
                hitList.clear();
                Miss = false;
                hit = false;
            }
            else
            {
                if (Miss)
                {
                    if (hit)
                    {
                        Miss = false;
                        hited(x, y);
                    }
                    else
                    {
                        miss(x, y);
                        hited(x, y);
                        Miss = true;
                    }
                }
                else
                {
                    if (hit)
                    {
                        destroing = true;
                        hited(x, y);
                        Miss = false;
                    }
                    else
                    {
                        hited(x, y);
                        Miss = true;
                    }
                }

                hitList.push_back(make_pair(x, y));
            }
        }
        else
        {
            /// No targets - attack randomly
            x = rand() % 10;
            y = rand() % 10;

            randA = false;
            hit = AI_attack(x, y);

            if (hit) addAdjacentCells(x, y);
        }
    }

    playerBoard.grid = Grid;
}

/// <summary>
/// Executes an AI attack on the given coordinates.
/// </summary>
/// <returns>True if hit, false if miss</returns>
bool AI::AI_attack(int x, int y)
{
    U.Words(0); Sleep(1100);

    while (true)
    {
        if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
        {
            miss(x, y);
            hited(x, y);
        }
        else if (Grid[x][y] == 'X' || Grid[x][y] == 'O')
        {
            if (lvl == 'E')
            {
                x = rand() % 10;
                y = rand() % 10;
            }
            else if (lvl == 'M')
            {
                if (randA)
                {
                    if (Grid[x][y] == 'X')
                    {
                        x = rand() % 10;
                        y = rand() % 10;

                        destroid = true;
                    }
                    else
                    {
                        miss(x, y);
                        hited(x, y);
                    }
                }
                else if (!randA)
                {
                    x = rand() % 10;
                    y = rand() % 10;
                }
               
            }
            else if (lvl == 'H')
            {
                if (!randA)
                {
                    x = rand() % 10;
                    y = rand() % 10;
                }
                else if (randA)
                {
                    if (Grid[x][y] == 'X')
                    {
                        hited(x, y);
                    }
                    else if (Grid[x][y] == 'O')
                    {
                        if (Finishing)
                        {
                            x = rand() % 10;
                            y = rand() % 10;

                            destroid = true;
                            Finishing = false;
                        }
                        else
                        {
                            ChangeDir();
                            hited(x, y);
                        }
                    }
                }
                
            }
        }
        else if (Grid[x][y] == '.' || Grid[x][y] == '*')
        {
            Grid[x][y] = 'O';
            U.Words(1); Sleep(700);
            return false;
        }
        else if (Grid[x][y] == 'S')
        {
            Grid[x][y] = 'X';
            U.Words(2); Sleep(700);
            hit = true;
            return true;
        }
    }
}

/// <summary>
/// Adds neighboring cells to hit list for further attacks.
/// </summary>
void AI::addAdjacentCells(int x, int y)
{
    srand(time(nullptr));

    vector<pair<int, int>> options = 
    {
        {x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}
    };

    int randomIndex = rand() % options.size();
    pair<int, int> chosen = options[randomIndex];

    if (x > SIZE || x < 0 || y > SIZE || y < 0)
        addAdjacentCells(x, y);

    hitList.push_back(chosen);

    right = left = down = up = false;

    if (chosen == make_pair(x + 1, y)) right = true;
    else if (chosen == make_pair(x - 1, y)) left = true;
    else if (chosen == make_pair(x, y + 1)) down = true;
    else if (chosen == make_pair(x, y - 1)) up = true;
}

/// <summary>
/// Adjusts coordinates after a successful hit based on direction.
/// </summary>
void AI::hited(int& x, int& y)
{
    if (right) { x++; dir = 'H'; hit = true; if (x >= SIZE) miss(x, y); }
    else if (left) { x--; dir = 'H'; hit = true; if (x < 0) miss(x, y); }
    else if (down) { y++; dir = 'V'; hit = true; if (y >= SIZE) miss(x, y); }
    else if (up) { y--; dir = 'V'; hit = true; if (y < 0) miss(x, y); }
}

/// <summary>
/// Reverses direction when an expected hit turns into a miss.
/// </summary>
void AI::miss(int& x, int& y)
{
    if (left) 
    { 
        x++; left = false; right = true; 
        if (x >= SIZE) { x--; miss(x, y); } 
    }
    else if (right) 
    { 
        x--; right = false; down = true; 
        if (x < 0) { x++; miss(x, y); } 
    }
    else if (down) 
    { 
        y--; down = false; up = true; 
        if (y >= SIZE) { y--; miss(x, y); } 
    }
    else if (up) 
    { 
        y++; up = false; left = true; 
        if (y < 0) { y++; miss(x, y); } 
    }
}

/// <summary>
/// Flips direction when trying to finish off a ship.
/// </summary>
void AI::ChangeDir()
{
    if (right) { right = false; left = true; }
    else if (left) { left = false; right = true; }
    else if (up) { up = false; down = true; }
    else if (down) { down = false; up = true; }

    Finishing = true;
}