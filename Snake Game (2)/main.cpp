#include "ConsoleUI.hpp"
#include "GameLogic.hpp"
#include "SnakeConfig.hpp"
#include "StopWatch.hpp"

#include <conio.h>
#include <iostream>
#include <string>

using namespace std;

int main() {
    SetConsoleTitleA("Snake Game - Marcin Jasak");    // It's better than 'system("title Snake Game - Marcin Jasak")' as cmd.exe process is not run
    SetConsoleSize(consoleCols, consoleRows);
    LockConsoleWindowSize();
    ConfigureConsoleWindowButtons();
    DisableConsoleMouseInput();

    bool playAgain = true;
    while (playAgain) {
        system("cls");
        SetConsoleCursorVisible(true);

        DrawSnakeBanner();
        SetColor(ConsoleColor::Yellow);
        cout << "\t\t>>> Keyboard controls only (mouse clicks are not supported). <<<\n\n";
        SetColor(ConsoleColor::Default);

        string playerName;
        SetColor(ConsoleColor::LightBlue);
        cout << "\t\tEnter your name: ";
        SetColor(ConsoleColor::Default);
        getline(cin, playerName);

        string difficultyLabel;
        SetColor(ConsoleColor::LightBlue);
        int dfc = SetDifficulty(difficultyLabel);
        SetColor(ConsoleColor::Default);

        string boardSizeLabel;
        SetColor(ConsoleColor::LightBlue);
        SetBoardSize(boardSizeLabel);
        SetColor(ConsoleColor::Default);

        if (!SelectStartAction()) {
            break;
        }

        GameInit();
        SetConsoleCursorVisible(false);
        DrawStaticLayout(playerName, difficultyLabel, boardSizeLabel);

        while (!isGameOver) {
            GameRender();
            UserInput();
            UpdateGame();
            Sleep(static_cast<DWORD>(dfc));
        }

        SyncStopwatchState();
        GameRender();
        SetConsoleCursorVisible(true);

        while (_kbhit()) {
            (void)_getch();
        }

        SetConsoleCursor(leftMargin, statsStartRow + 13);
        SetColor(ConsoleColor::White);
        cout << "Game over. Press 'R' to play again or 'X' to exit...";
        SetColor(ConsoleColor::Default);

        playAgain = false;
        while (true) {
            int ch = _getch();
            if (ch == 'r' || ch == 'R') {
                playAgain = true;
                break;
            }
            if (ch == 'x' || ch == 'X') {
                playAgain = false;
                break;
            }
        }
    }

    return 0;
}