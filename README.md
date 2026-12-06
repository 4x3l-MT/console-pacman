# Console Pacman in C

A complete, terminal-based implementation of the classic Pacman game written in C. The project is available in two architectural variants: a single-file monolithic version for simplified compilation and a modular multi-file version. Both versions are implemented using procedural programming principles without structs, enums, or explicit pointers, relying on parallel arrays and shared global state variables.

## Project Overview

This project simulates a console version of Pacman where the player navigates a 15x20 grid maze in real time to eat dots (.) while avoiding four distinct ghosts (F). It implements randomized level progression, score tracking, life management, collision detection, and cross-platform non-blocking keyboard input.

---

## Core Features

- **Procedural Data Management**: Uses parallel arrays and shared state variables instead of structs, enums, or custom pointers.
- **Randomized Level Progression**: Automatically loads one of three predefined 15x20 mazes at the start of each level.
- **Ghost AI Personalities**:
  - **Blinky**: Direct hunter that chases Pacman using Manhattan distance.
  - **Pinky**: Ambusher that targets 3 tiles ahead of Pacman's current direction.
  - **Inky**: Unpredictable ghost that calculates a reflection vector based on Blinky's and Pacman's positions.
  - **Clyde**: Chases Pacman when far away (> 5 tiles) and wanders randomly when close.
- **Real-Time Cross-Platform Controls**: Supports immediate input (W/A/S/D and Arrow keys) without pressing Enter, using `conio.h` on Windows and `termios.h` on Linux/macOS.
- **Collision & Life System**: Double-check collision detection (after player move and after ghost move) with 3 starting lives and position reset upon losing a life while preserving remaining dots.

---

## Map Legend

| Symbol | Description |
| :---: | :--- |
| `#` | Wall (impassable) |
| `.` | Dot (edible, adds 10 points) |
| `C` | Pacman (player character) |
| `F` | Ghost (enemy entity) |
| ` ` | Empty space |

---

## Game Controls

- **W / Up Arrow**: Move Up
- **A / Left Arrow**: Move Left
- **S / Down Arrow**: Move Down
- **D / Right Arrow**: Move Right
- **Q**: Quit current match to main menu

---

## Modular Architecture (Multi-File)

The codebase is separated into specialized header (`.h`) and implementation (`.c`) modules sharing state via `extern` declarations.

### Project Structure

```text
├── main.c        # Entry point, menus, game loop, input handling, and collision checks
├── mapa.h        # Map dimensions, shared board state declarations, and map prototypes
├── mapa.c        # Predefined 15x20 mazes, random loader, renderer, and wall validation
├── pacman.h      # Player coordinate declarations and movement prototype
├── pacman.c      # Pacman movement logic, dot consumption, and score updates
├── fantasma.h    # Parallel ghost array declarations and AI function prototypes
├── fantasma.c    # Implementation of Blinky, Pinky, Inky, and Clyde movement logic
├── .gitignore    # Excludes compiled executables and object files
└── README.md     # Project documentation
```

### Compilation and Execution

#### On Windows:
```bash
gcc main.c mapa.c pacman.c fantasma.c -o pacman.exe
pacman.exe
```

#### On Linux / macOS:
```bash
gcc main.c mapa.c pacman.c fantasma.c -o pacman
./pacman
```