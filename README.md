# Conway's Game of Life — Enhanced Graphics Edition

## Project overview
An interactive C++ implementation of Conway's Game of Life using the raylib graphics library. It simulates a fixed 160 × 120 world with Conway's original four rules and a two-grid update method. The graphics layer adds camera movement, zoom, glowing animated cells, four colour themes and a heads-up display (HUD).

The simulation and the graphics are kept separate: a floating-point visual grid is used only for smooth fade-in and fade-out, and it never affects the actual rules.

## Learning concepts demonstrated
- Variables, constants, data types, operators and conditional statements
- Nested `for` loops and `while` loops
- Two-dimensional arrays (`grid`, `nextGrid`, `visualGrid`)
- User-defined functions and function declarations (prototypes)
- Splitting a program across header files (`#ifndef` include guards)
- Random numbers with `rand()` and `srand()`
- Simple keyboard and mouse input handling with raylib

This project deliberately avoids classes and object-oriented programming.

## Conway's rules
| Current state | Living neighbours | Next state |
|---|---|---|
| Alive | fewer than 2 | Dead |
| Alive | 2 or 3 | Alive |
| Alive | more than 3 | Dead |
| Dead | exactly 3 | Alive |

Cells outside the grid are treated as dead (the edges do not wrap around).

## Requirements
- A C++ compiler that supports C++17 (for example, g++)
- The raylib library installed
- Tested setup described by the author: MSYS2 UCRT64 on Windows

## Before you compile
Two small fixes are needed for the code to compile:

1. In `simulation.h`, add this declaration immediately after `randomDensity`:
   ```cpp
   void countPopulation();
   ```
2. In `rendering.h`, replace `(Color){ 12, 20, 36, 255 }` with `Color{ 12, 20, 36, 255 }` in both panel-drawing functions.

## Compile
Keep all three source files in the same folder. Only `main.cpp` is compiled; it includes the two headers.

Windows (MSYS2 UCRT64, PowerShell):
```powershell
g++ main.cpp -o game.exe -std=c++17 -O2 -Wall -Wextra -lraylib -lopengl32 -lgdi32 -lwinmm
```

Other operating systems need different link flags and have not been tested for this project.

## Run
Windows (PowerShell):
```powershell
.\game.exe
```

## Controls
| Input | Action |
|---|---|
| `SPACE` | Play / pause |
| `R` | Randomise the grid |
| `C` | Clear the grid (also pauses) |
| `N` | Advance exactly one generation |
| `UP` / `DOWN` | Increase / decrease speed (1–30 generations per second) |
| Left mouse | Create living cells |
| Right mouse | Remove living cells |
| Middle mouse drag | Move the camera |
| Mouse wheel | Zoom (0.15 to 5.0) |
| `M` | Change colour theme |
| `F` | Toggle fullscreen |
| `H` | Show / hide the controls panel |
| `+` / `-` | Increase / decrease cell size (minimum 5) |
| `[` / `]` | Decrease / increase random density (0.05 to 0.95) |
| `ESC` | Exit |

## Project structure
| File | Main responsibility |
|---|---|
| `main.cpp` | Input, timing, camera interaction and the main loop |
| `simulation.h` | Conway rules, grid updates and population counting |
| `rendering.h` | Cell glow, animations, themes, camera view and HUD |

## Design notes
- **Two-grid update:** each new state is computed from `grid` and written to `nextGrid`, then copied back. Updating in place would let already-changed cells affect the neighbour counts of cells processed later.
- **Fixed timestep:** the simulation runs at a set number of generations per second (default 5). At most five generations are computed per frame so a slow frame cannot freeze the program.
- **Fixed world size:** zooming and panning change only the view, never the simulation.

## Known limitations
- Cells outside the grid are dead, so patterns that reach the edge are disturbed.
- All 19,200 cells and grid lines are drawn every frame, even when off-screen, which can limit performance at high zoom.
- The mouse sets only the cell under the cursor once per frame, so fast strokes can leave gaps.
- There is no save, load or pattern library; everything is lost on exit.
- `setCell()` recounts the whole grid on every call.
- The random density is not shown on the HUD, and the cell size has no upper limit.
- The headers define global variables, so they can be included from only one source file.

## Possible improvements
- Optional wrap-around edges
- Line interpolation between mouse positions
- Drawing only the visible cells
- Saving and loading patterns to a text file
- A library of standard patterns (glider, blinker, and so on)
- Showing the random density on the HUD

## Repository contents
- `main.cpp`, `simulation.h`, `rendering.h`: source code
- `Game_of_Life_Report.pdf`: IEEE-style project report (test results must be filled in after running the program)
- `README.md`: this file
