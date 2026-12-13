#include "GameLogic.hpp"
#include "SnakeConfig.hpp"
#include "StopWatch.hpp"

#include <conio.h>
#include <iostream>
#include <limits>
#include <random>

using namespace std;

int width = 30;                          // logical playable width (rendered across width * 2 console columns)
int height = 15;                         // playable height in rows
int visualWidth = width * cellStepX;
int statsStartRow = topMargin + height + 3;
int rightStatsCol = 62;
int rightValueCol = rightStatsCol + 8;   // aligns with value after "STATUS: " (8 chars)

int x = 0, y = 0;                        // Snake head coordinates (x-axis, y-axis)
int prevXPos = 0, prevYPos = 0;          // Previous snake head coordinates for incremental erase
int prevFruitX = 0, prevFruitY = 0;      // Previous fruit coordinates to clear when moved
int fruitCordX = 0, fruitCordY = 0;      // Food coordinates

int playerScore = 0;                     // variable to store the score of the player

vector<int> snakeTailX;                  // Dynamic array (vector) storing X coordinates of snake tail segments
vector<int> snakeTailY;                  // Dynamic array (vector) storing Y coordinates of snake tail segments
vector<int> prevTailX;                   // Previous tail X coordinates for incremental erase
vector<int> prevTailY;                   // Previous tail Y coordinates for incremental erase

snakesDirection sDir = STOP;             // snake direction variable
bool isGameOver = false;                 // boolean variable for checking game is over or not
bool isPaused = false;                   // boolean variable for checking if game is paused

Clock::duration accumulatedElapsed = Clock::duration::zero();
Clock::time_point activeSegmentStart;
bool isTimerRunning = false;

void UpdateBoardLayoutMetrics() {
    visualWidth = width * cellStepX;
    statsStartRow = topMargin + height + 3;

    int desiredCol = leftMargin + 48;
    int alignedWithRightEdge = leftMargin + visualWidth - 18;
    if (alignedWithRightEdge > desiredCol) {
        desiredCol = alignedWithRightEdge;
    }
    const int maxSafeCol = consoleCols - 22;
    if (desiredCol > maxSafeCol) {
        desiredCol = maxSafeCol;
    }
    rightStatsCol = desiredCol;
    rightValueCol = rightStatsCol + 8;
}

bool IsOccupiedBySnake(int candX, int candY) {
    if (candX == x && candY == y)
        return true;

    for (size_t i = 0; i < snakeTailX.size(); i++) {
        if (snakeTailX[i] == candX && snakeTailY[i] == candY)
            return true;
    }

    return false;
}

void SpawnFruit() {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> distX(0, width - 1);
    uniform_int_distribution<int> distY(0, height - 1);

    const int maxAttempts = width * height * 4;             // Protection against a theoretical infinite loop when the board is nearly full
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        int candX = distX(gen);
        int candY = distY(gen);

        if (!IsOccupiedBySnake(candX, candY)) {
            fruitCordX = candX;
            fruitCordY = candY;
            return;
        }
    }

    for (int row = 0; row < height; row++) {     // A fallback search for the first available slot, in case the random selection repeatedly lands on an occupied one
        for (int col = 0; col < width; col++) {
            if (!IsOccupiedBySnake(col, row)) {
                fruitCordX = col;
                fruitCordY = row;
                return;
            }
        }
    }
}

void GameInit() {
    isGameOver = false;
    isPaused = false;
    sDir = STOP;
    ResetStopwatch();
    snakeTailX.clear();
    snakeTailY.clear();
    prevTailX.clear();
    prevTailY.clear();
    x = width / 2;
    y = height / 2;
    prevXPos = x;
    prevYPos = y;
    playerScore = 0;
    SpawnFruit();
    prevFruitX = fruitCordX;
    prevFruitY = fruitCordY;
}

void UpdateGame() {
    SyncStopwatchState();

    if (isPaused)
        return;

    prevXPos = x;
    prevYPos = y;
    prevTailX = snakeTailX;
    prevTailY = snakeTailY;
    prevFruitX = fruitCordX;
    prevFruitY = fruitCordY;

    // Save previous head position before moving the head; appended to tail if fruit is eaten
    int prevHeadX = x;
    int prevHeadY = y;

    if (!snakeTailX.empty()) {
        int prevX = snakeTailX[0];
        int prevY = snakeTailY[0];
        int prev2X, prev2Y;
        snakeTailX[0] = x;
        snakeTailY[0] = y;

        for (size_t i = 1; i < snakeTailX.size(); i++) {
            prev2X = snakeTailX[i];
            prev2Y = snakeTailY[i];
            snakeTailX[i] = prevX;
            snakeTailY[i] = prevY;
            prevX = prev2X;
            prevY = prev2Y;
        }
    }

    switch (sDir) {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    case STOP:
        break;
    }

    if (x >= width || x < 0 || y >= height || y < 0)       // Checks for snake's collision with the wall
        isGameOver = true;

    for (size_t i = 0; i < snakeTailX.size(); i++) {       // Checks for collision with the tail (o)
        if (snakeTailX[i] == x && snakeTailY[i] == y)
            isGameOver = true;
    }

    if (x == fruitCordX && y == fruitCordY) {              // Checks for snake's collision with the food (#); update player's score
        playerScore += 10;
        snakeTailX.push_back(prevHeadX);
        snakeTailY.push_back(prevHeadY);
        SpawnFruit();
    }

    SyncStopwatchState();
}

int SetDifficulty(string& difficultyLabel) {
    int dfc, choice;
    cout << "\n\t\tChoose speed level (1 - Easy, 2 - Medium (default), 3 - Hard): ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        dfc = 165;
        difficultyLabel = "Medium";
        return dfc;
    }
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    switch (choice) {
    case 1:
        dfc = 240;  // Easy - slow
        difficultyLabel = "Easy";
        break;
    case 2:
        dfc = 165;  // Medium - normal
        difficultyLabel = "Medium";
        break;
    case 3:
        dfc = 100;  // Hard - fast
        difficultyLabel = "Hard";
        break;
    default:
        dfc = 165;
        difficultyLabel = "Medium";
        break;
    }
    return dfc;
}

void SetBoardSize(string& boardSizeLabel) {
    int choice;
    cout << "\n\t\tChoose board size (1 - Small, 2 - Medium (default), 3 - Large ): ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        width = 30;
        height = 15;
        boardSizeLabel = "Medium";
        UpdateBoardLayoutMetrics();
        return;
    }
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');

    switch (choice) {
    case 1:
        width = 15;
        height = 8;
        boardSizeLabel = "Small";
        break;
    case 2:
        width = 30;
        height = 15;
        boardSizeLabel = "Medium";
        break;
    case 3:
        width = 40;
        height = 20;
        boardSizeLabel = "Large";
        break;
    default:
        width = 30;
        height = 15;
        boardSizeLabel = "Medium";
        break;
    }
    UpdateBoardLayoutMetrics();
}

namespace {
    // Function to support UserInput function: When the snake has a tail, we prevent a 180-degree turn in the opposite direction
    void SetDirection(snakesDirection newDir) {
        if (!snakeTailX.empty()) {
            if (sDir == LEFT && newDir == RIGHT) return;
            if (sDir == RIGHT && newDir == LEFT) return;
            if (sDir == UP && newDir == DOWN) return;
            if (sDir == DOWN && newDir == UP) return;
        }
        sDir = newDir;
    }
}

void UserInput() {
    if (_kbhit()) {             // Checks if a key is pressed or not; This function checks whether there is data to read in the keyboard buffer.
        int ch = _getch();      // Getting the pressed key

        if (ch == 0 || ch == 224) {
            switch (_getch()) {         // Handling arrow keys (second byte of an extended code)
            case 75:
                if (!isPaused) SetDirection(LEFT);
                break;
            case 77:
                if (!isPaused) SetDirection(RIGHT);
                break;
            case 72:
                if (!isPaused) SetDirection(UP);
                break;
            case 80:
                if (!isPaused) SetDirection(DOWN);
                break;
            }
        }
        else {
            switch (ch) {               // Handling standard keys (WASD, pause, and exit)
            case ' ':
                isPaused = !isPaused;
                SyncStopwatchState();
                break;
            case 'a':
            case 'A':
                if (!isPaused) SetDirection(LEFT);
                break;
            case 'd':
            case 'D':
                if (!isPaused) SetDirection(RIGHT);
                break;
            case 'w':
            case 'W':
                if (!isPaused) SetDirection(UP);
                break;
            case 's':
            case 'S':
                if (!isPaused) SetDirection(DOWN);
                break;
            case 'x':
            case 'X':
                isGameOver = true;
                break;
            }
        }
    }
}