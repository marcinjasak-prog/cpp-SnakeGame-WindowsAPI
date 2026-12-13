# Console Snake Game (C++17 / Win32 Console API)

A modular Windows console implementation of the classic **Snake** game written in **C++17**, featuring flicker-free incremental rendering, customizable difficulty and board dimensions, a pause-aware stopwatch, and keyboard-driven menu navigation.

---

## Features

- **Modular Architecture:** Separated into configuration, stopwatch, console UI, game logic, and application entry point modules.
- **Flicker-Free Rendering:** Incremental cell updates via `SetConsoleCursorPosition` instead of full-screen redraws (`system("cls")` during gameplay).
- **Custom Console Environment:**
  - Fixed console window dimensions (`100x40`) with disabled manual resizing and window button locking.
  - Disabled QuickEdit and mouse input events to prevent accidental console freezing on click.
  - Hidden blinking cursor during active gameplay and custom color palette via Win32 Console API.
- **Gameplay Mechanics:**
  - 3 speed presets (**Easy**, **Medium**, **Hard**) and 3 board sizes (**Small** `15x8`, **Medium** `30x15`, **Large** `40x20`).
  - Dynamic tail growth (`std::vector`) with 180-degree reverse-turn protection.
  - Unbiased fruit spawning on unoccupied cells using Mersenne Twister (`std::mt19937`).
  - Pause toggle (`Space`) integrated with a pause-aware `hh:mm:ss,xx` stopwatch (`std::chrono::steady_clock`).
  - Interactive start menu (`Start Game` / `Quit`) and post-game replay loop (`R` / `X`).

---
## Screenshots

### Start Menu
![Start Menu](docs/start-menu.png)

### Gameplay & Pause State
![Gameplay](docs/gameplay.png)
## Project Structure

```text
├── SnakeConfig.hpp     # Shared constants, layout metrics, and extern state declarations
├── StopWatch.hpp       # Pause-aware stopwatch interface
├── StopWatch.cpp       # Elapsed time calculation and hh:mm:ss,xx formatting
├── ConsoleUI.hpp       # Win32 console configuration and UI rendering declarations
├── ConsoleUI.cpp       # Window setup, ASCII banner, static frame, incremental board renderer, menu boxes
├── GameLogic.hpp       # Core gameplay, input handling, and setup declarations
├── GameLogic.cpp       # Snake movement, collision detection, fruit spawning, difficulty & board setup
└── main.cpp            # Application entry point and replay game loop