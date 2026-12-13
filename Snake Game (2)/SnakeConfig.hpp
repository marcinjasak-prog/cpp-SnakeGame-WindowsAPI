#pragma once

#include <chrono>
#include <string>
#include <vector>

inline constexpr int consoleCols = 100;
inline constexpr int consoleRows = 40;
inline constexpr int cellStepX = 2;                 // horizontal console columns per logical X coordinate
inline constexpr int leftMargin = 4;                // left padding of the game layout
inline constexpr int topMargin = 1;                 // top padding of the game layout
inline constexpr int boardStartCol = leftMargin + 1;
inline constexpr int boardStartRow = topMargin + 1;
inline constexpr int leftValueCol = leftMargin + 8; // aligns with value after "PLAYER: " (8 chars)

extern int width;                          // logical playable width (rendered across width * 2 console columns)
extern int height;                         // playable height in rows
extern int visualWidth;
extern int statsStartRow;
extern int rightStatsCol;
extern int rightValueCol;

extern int x, y;                                // Snake head coordinates (x-axis, y-axis)
extern int prevXPos, prevYPos;                  // Previous snake head coordinates for incremental erase
extern int prevFruitX, prevFruitY;              // Previous fruit coordinates to clear when moved
extern int fruitCordX, fruitCordY;              // Food coordinates

extern int playerScore;                         // variable to store the score of the player

extern std::vector<int> snakeTailX;                  // Dynamic array (vector) storing X coordinates of snake tail segments
extern std::vector<int> snakeTailY;                  // Dynamic array (vector) storing Y coordinates of snake tail segments
extern std::vector<int> prevTailX;                   // Previous tail X coordinates for incremental erase
extern std::vector<int> prevTailY;                   // Previous tail Y coordinates for incremental erase

enum snakesDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };    // for storing snake's moving direction

extern snakesDirection sDir;                 // snake direction variable
extern bool isGameOver;                      // boolean variable for checking game is over or not
extern bool isPaused;                        // boolean variable for checking if game is paused

using Clock = std::chrono::steady_clock;
extern Clock::duration accumulatedElapsed;
extern Clock::time_point activeSegmentStart;
extern bool isTimerRunning;