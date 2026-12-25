#pragma once

#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <conio.h>
#include <fstream>
#include <windows.h>
#include <limits>
#include <tuple>
#include <cstdlib>

#include "Utilitiys.h"

using namespace std;

/// <summary>
/// Console color enumeration for text/background manipulation.
/// </summary>
enum Color
{
    Black, Blue, Green, Cyan, Red, Magenta, Brown, LightGray,
    DarkGray, LightBlue = 9, LightGreen, LightCyan,
    LightRed, LightMagenta, Yellow, White
};

/// <summary>
/// Utility class providing common visual and system-related functionality
/// such as color output, cursor manipulation, and ASCII banners.
/// </summary>
class Utilitiys
{
private:
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE); ///< Handle to standard console output

public:
    /// <summary>
    /// Sets console text and background color.
    /// </summary>
    void setColor(Color text, Color background);

    /// <summary>
    /// Moves the console cursor to specific coordinates.
    /// </summary>
    void SetCursor(int x, int y);

    /// <summary>
    /// Clears the console screen.
    /// </summary>
    void Clear();

    /// <summary>
    /// Simulates F11 key press to toggle fullscreen.
    /// </summary>
    void FullScreen();

    /// <summary>
    /// Displays the ASCII art for the Options screen.
    /// </summary>
    void Options();

    /// <summary>
    /// Displays the ASCII art for the Game Over screen.
    /// </summary>
    void GameOver();

    /// <summary>
    /// Displays the ASCII art for the Pause screen.
    /// </summary>
    void Pause();

    /// <summary>
    /// Displays the ASCII art for the Main Menu.
    /// </summary>
    void Menu();

    /// <summary>
    /// Displays the ASCII art for the Battleship title.
    /// </summary>
    void BattleShip();

    /// <summary>
    /// Displays predefined game messages by index.
    /// </summary>
    /// <param name="n">Message ID (0 to 9)</param>
    void Words(int n);
};