#pragma once

#include <string>

void UpdateBoardLayoutMetrics();
bool IsOccupiedBySnake(int candX, int candY);
void SpawnFruit();
void GameInit();
void UpdateGame();
int SetDifficulty(std::string& difficultyLabel);
void SetBoardSize(std::string& boardSizeLabel);
void UserInput();