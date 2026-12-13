#include "StopWatch.hpp"
#include "SnakeConfig.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std;

void ResetStopwatch() {
    accumulatedElapsed = Clock::duration::zero();
    isTimerRunning = false;
}

void SyncStopwatchState() {
    bool shouldRun = !isGameOver && !isPaused && (sDir != STOP);
    auto now = Clock::now();

    if (shouldRun && !isTimerRunning) {
        activeSegmentStart = now;
        isTimerRunning = true;
    }
    else if (!shouldRun && isTimerRunning) {
        accumulatedElapsed += (now - activeSegmentStart);
        isTimerRunning = false;
    }
}

string FormatStopwatch() {
    Clock::duration total = accumulatedElapsed;
    if (isTimerRunning) {
        total += (Clock::now() - activeSegmentStart);
    }

    auto totalCentiseconds = chrono::duration_cast<chrono::duration<long long, centi>>(total).count();
    if (totalCentiseconds < 0) totalCentiseconds = 0;

    long long centiseconds = totalCentiseconds % 100;
    long long totalSeconds = totalCentiseconds / 100;
    long long seconds = totalSeconds % 60;
    long long totalMinutes = totalSeconds / 60;
    long long minutes = totalMinutes % 60;
    long long hours = totalMinutes / 60;

    ostringstream oss;
    oss << setfill('0')
        << setw(2) << hours << ":"
        << setw(2) << minutes << ":"
        << setw(2) << seconds << ","
        << setw(2) << centiseconds;
    return oss.str();
}