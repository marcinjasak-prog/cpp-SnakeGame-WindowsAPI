#include "ConsoleUI.hpp"
#include "SnakeConfig.hpp"
#include "StopWatch.hpp"

#include <conio.h>
#include <iostream>

using namespace std;

void SetConsoleSize(int cols, int rows) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    // Minimize the window rectangle first to avoid a conflict with the buffer size
    SMALL_RECT tinyRect = { 0, 0, 1, 1 };
    SetConsoleWindowInfo(hOut, TRUE, &tinyRect);

    COORD bufferSize;
    bufferSize.X = static_cast<SHORT>(cols);
    bufferSize.Y = static_cast<SHORT>(rows);
    if (!SetConsoleScreenBufferSize(hOut, bufferSize)) return;

    SMALL_RECT windowRect;
    windowRect.Left = 0;
    windowRect.Top = 0;
    windowRect.Right = static_cast<SHORT>(cols - 1);
    windowRect.Bottom = static_cast<SHORT>(rows - 1);
    SetConsoleWindowInfo(hOut, TRUE, &windowRect);
}

void LockConsoleWindowSize() {
    HWND hwnd = GetConsoleWindow();
    if (!hwnd) return;

    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);             // [1] Remove the WS_SIZEBOX style flag so window borders cannot be dragged to resize
    style &= ~WS_SIZEBOX;
    SetWindowLongPtr(hwnd, GWL_STYLE, style);

    HMENU hMenu = GetSystemMenu(hwnd, FALSE);                       // [2] Disable ("gray out") the "Size" (SC_SIZE) item in the window's system menu
    if (hMenu) {
        EnableMenuItem(hMenu, SC_SIZE, MF_BYCOMMAND | MF_GRAYED);
    }

    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,                         // [3] Apply style and system menu changes immediately without moving/resizing the window
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
}

void ConfigureConsoleWindowButtons() {
    HWND hwnd = GetConsoleWindow();
    if (!hwnd) return;

    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);     // [1] Remove Minimize and Maximize buttons from the window title bar
    style &= ~(WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
    SetWindowLongPtr(hwnd, GWL_STYLE, style);

    HMENU hMenu = GetSystemMenu(hwnd, FALSE);               // [2] Disable the Close (SC_CLOSE) command in the system menu (grays out the 'X' button)
    if (hMenu) {
        EnableMenuItem(hMenu, SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
    }

    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,                  // [3] Refresh the non-client frame so button/menu changes appear immediately
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
}

void DisableConsoleMouseInput() {
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    if (hIn == INVALID_HANDLE_VALUE) return;

    DWORD mode = 0;
    if (!GetConsoleMode(hIn, &mode)) return;

    mode &= ~ENABLE_QUICK_EDIT_MODE;
    mode &= ~ENABLE_MOUSE_INPUT;
    mode |= ENABLE_EXTENDED_FLAGS;

    SetConsoleMode(hIn, mode);
}

void SetConsoleCursor(int col, int row) {
    COORD coord;
    coord.X = static_cast<SHORT>(col);
    coord.Y = static_cast<SHORT>(row);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void SetConsoleCursorVisible(bool visible) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    CONSOLE_CURSOR_INFO cursorInfo;
    if (!GetConsoleCursorInfo(hOut, &cursorInfo)) return;

    cursorInfo.bVisible = visible ? TRUE : FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

void SetColor(ConsoleColor color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(color));
}

void DrawSnakeBanner() {
    SetColor(ConsoleColor::Green);
    cout << "\n";
    cout << "\t\t  SSSS                       kk\n";
    cout << "\t\t SS   SS                     kk\n";
    cout << "\t\t SS   SS                     kk\n";
    cout << "\t\t SS        nnnnn     aaaa    kk  kk    eeee\n";
    cout << "\t\t  SSS      nn  nn   aa  aa   kk kk    ee  ee\n";
    cout << "\t\t    SSS    nn  nn     aaaa   kkkk     eeeeee\n";
    cout << "\t\t      SS   nn  nn    aa aa   kkk      ee\n";
    cout << "\t\t SS   SS   nn  nn   aa  aa   kkkk     ee\n";
    cout << "\t\t SS   SS   nn  nn   aa  aa   kk kk    ee  ee\n";
    cout << "\t\t  SSSSS    nn  nn    aaaaa   kk  kk    eeee\n\n\n";
    SetColor(ConsoleColor::Default);
}

void DrawStaticLayout(const string& playerName, const string& difficultyLabel, const string& boardSizeLabel) {
    system("cls");

    int currentRow = topMargin;

    SetConsoleCursor(leftMargin, currentRow++);
    SetColor(ConsoleColor::Green);
    cout << static_cast<char>(201);         // 201 (╔)
    for (int i = 0; i < visualWidth; i++) { // Top horizontal double border matching visual width
        cout << static_cast<char>(205);     // 205 (═)
    }
    cout << static_cast<char>(187);         // 187 (╗)

    for (int i = 0; i < height; i++) {
        SetConsoleCursor(leftMargin, currentRow);
        SetColor(ConsoleColor::Green);
        cout << static_cast<char>(186);     // Left double border: 186 (║)

        SetConsoleCursor(leftMargin + visualWidth + 1, currentRow);
        cout << static_cast<char>(186);     // Right double border: 186 (║)
        currentRow++;
    }

    SetConsoleCursor(leftMargin, currentRow);
    SetColor(ConsoleColor::Green);
    cout << static_cast<char>(200);         // 200 (╚)
    for (int i = 0; i < visualWidth; i++) { // Bottom horizontal double border matching visual width
        cout << static_cast<char>(205);     // 205 (═)
    }
    cout << static_cast<char>(188);         // 188 (╝)

    // Left column: static info (PLAYER, SPEED, BOARD) with values aligned to leftValueCol
    SetConsoleCursor(leftMargin, statsStartRow);
    SetColor(ConsoleColor::LightBlue);
    cout << "PLAYER:";
    SetConsoleCursor(leftValueCol, statsStartRow);
    SetColor(ConsoleColor::White);
    cout << playerName;

    SetConsoleCursor(leftMargin, statsStartRow + 1);
    SetColor(ConsoleColor::LightBlue);
    cout << "SPEED:";
    SetConsoleCursor(leftValueCol, statsStartRow + 1);
    SetColor(ConsoleColor::White);
    cout << difficultyLabel;

    SetConsoleCursor(leftMargin, statsStartRow + 2);
    SetColor(ConsoleColor::LightBlue);
    cout << "BOARD:";
    SetConsoleCursor(leftValueCol, statsStartRow + 2);
    SetColor(ConsoleColor::White);
    cout << boardSizeLabel;

    // Right column: dynamic stats (SCORE, STATUS, TIME) with values aligned to rightValueCol
    SetConsoleCursor(rightStatsCol, statsStartRow);
    SetColor(ConsoleColor::LightBlue);
    cout << "SCORE:";

    SetConsoleCursor(rightStatsCol, statsStartRow + 1);
    SetColor(ConsoleColor::LightBlue);
    cout << "STATUS:";

    SetConsoleCursor(rightStatsCol, statsStartRow + 2);
    SetColor(ConsoleColor::LightBlue);
    cout << "TIME:";

    // Help messages below stats
    SetConsoleCursor(leftMargin, statsStartRow + 7);
    SetColor(ConsoleColor::LightBlue);
    cout << "Press any control key to start: 'W', 'A', 'S', 'D' or arrows.";

    SetConsoleCursor(leftMargin, statsStartRow + 8);
    cout << "Press 'X' to Exit.";

    SetConsoleCursor(leftMargin, statsStartRow + 9);
    cout << "Press Space to Pause and Play.";

    SetColor(ConsoleColor::Default);
}

void GameRender() {
    // Clear previous head, tail, and fruit cells inside playable bounds
    if (prevXPos >= 0 && prevXPos < width && prevYPos >= 0 && prevYPos < height) {
        SetConsoleCursor(boardStartCol + prevXPos * cellStepX, boardStartRow + prevYPos);
        cout << " ";
    }
    for (size_t i = 0; i < prevTailX.size(); i++) {
        if (prevTailX[i] >= 0 && prevTailX[i] < width && prevTailY[i] >= 0 && prevTailY[i] < height) {
            SetConsoleCursor(boardStartCol + prevTailX[i] * cellStepX, boardStartRow + prevTailY[i]);
            cout << " ";
        }
    }
    if (prevFruitX >= 0 && prevFruitX < width && prevFruitY >= 0 && prevFruitY < height) {
        SetConsoleCursor(boardStartCol + prevFruitX * cellStepX, boardStartRow + prevFruitY);
        cout << " ";
    }

    // Draw fruit
    if (fruitCordX >= 0 && fruitCordX < width && fruitCordY >= 0 && fruitCordY < height) {
        SetConsoleCursor(boardStartCol + fruitCordX * cellStepX, boardStartRow + fruitCordY);
        SetColor(ConsoleColor::Red);
        cout << "#";
    }

    // Draw tail segments
    SetColor(ConsoleColor::Yellow);
    for (size_t i = 0; i < snakeTailX.size(); i++) {
        if (snakeTailX[i] >= 0 && snakeTailX[i] < width && snakeTailY[i] >= 0 && snakeTailY[i] < height) {
            SetConsoleCursor(boardStartCol + snakeTailX[i] * cellStepX, boardStartRow + snakeTailY[i]);
            cout << "o";
        }
    }

    // Draw snake head
    if (x >= 0 && x < width && y >= 0 && y < height) {
        SetConsoleCursor(boardStartCol + x * cellStepX, boardStartRow + y);
        SetColor(ConsoleColor::Yellow);
        cout << "O";
    }

    // Update SCORE value
    SetConsoleCursor(rightValueCol, statsStartRow);
    SetColor(ConsoleColor::White);
    cout << playerScore << "    ";

    // Update STATUS value
    SetConsoleCursor(rightValueCol, statsStartRow + 1);
    if (isGameOver) {
        SetColor(ConsoleColor::Red);
        cout << "Game Over";
    }
    else if (isPaused || sDir == STOP) {
        SetColor(ConsoleColor::White);
        cout << "Paused   ";
    }
    else {
        SetColor(ConsoleColor::Green);
        cout << "Playing  ";
    }

    // Update TIME value (hh:mm:ss,xx)
    SetConsoleCursor(rightValueCol, statsStartRow + 2);
    SetColor(ConsoleColor::White);
    cout << FormatStopwatch();

    // Update or clear pause banner
    SetConsoleCursor(leftMargin, statsStartRow + 13);
    if (isPaused && !isGameOver) {
        SetColor(ConsoleColor::White);
        cout << "                       >>> GAME PAUSED (Press Space to resume) <<<";
    }
    else {
        cout << "                                                                     ";
    }

    SetColor(ConsoleColor::Default);
}

void DrawButtonBox(int startCol, int topRow, int innerWidth, const string& label, bool active) {
    ConsoleColor boxColor = active ? ConsoleColor::Green : ConsoleColor::LightBlue;
    SetColor(boxColor);

    SetConsoleCursor(startCol, topRow);
    cout << static_cast<char>(218); // ┌
    for (int i = 0; i < innerWidth; i++) {
        cout << static_cast<char>(196); // ─
    }
    cout << static_cast<char>(191); // ┐

    string content = active ? ("* " + label + " *") : ("  " + label + "  ");
    int leftPad = (innerWidth - static_cast<int>(content.size())) / 2;
    if (leftPad < 0) leftPad = 0;
    int rightPad = innerWidth - leftPad - static_cast<int>(content.size());
    if (rightPad < 0) rightPad = 0;

    SetConsoleCursor(startCol, topRow + 1);
    cout << static_cast<char>(179); // │
    for (int i = 0; i < leftPad; i++) cout << " ";
    cout << content;
    for (int i = 0; i < rightPad; i++) cout << " ";
    cout << static_cast<char>(179); // │

    SetConsoleCursor(startCol, topRow + 2);
    cout << static_cast<char>(192); // └
    for (int i = 0; i < innerWidth; i++) {
        cout << static_cast<char>(196); // ─
    }
    cout << static_cast<char>(217); // ┘

    SetColor(ConsoleColor::Default);
}

bool SelectStartAction() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int topBoxRow = 25;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        topBoxRow = csbi.dwCursorPosition.Y + 3;
        if (topBoxRow >= consoleRows - 4) {
            topBoxRow = consoleRows - 5;
        }
    }

    const int boxInnerWidth = 18;
    const int leftBoxCol = 18;
    const int rightBoxCol = 42; // gap of 6 columns (cols 37..42) aligned under 'k' in "Snake"

    SetConsoleCursorVisible(false);
    int selected = 0; // 0 = Start Game, 1 = Quit

    while (true) {
        DrawButtonBox(leftBoxCol, topBoxRow, boxInnerWidth, "Start Game", selected == 0);
        DrawButtonBox(rightBoxCol, topBoxRow, boxInnerWidth, "Quit", selected == 1);

        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int ext = _getch();
            if (ext == 75) {        // Left arrow
                selected = 0;
            }
            else if (ext == 77) {   // Right arrow
                selected = 1;
            }
        }
        else if (ch == 13) {        // Enter
            return (selected == 0);
        }
    }
}