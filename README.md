# Snake

A grid-based snake game written in C++ with raylib.

![Snake gameplay](SnakeGame.gif)

## How to Play

Steer the snake to eat the red food. Each piece adds to your score and grows the snake. The game ends if you hit a wall or your own body.

After every second piece of food, the snake briefly takes over and moves in random directions on its own, so be ready to take back control.

## Controls

| Key | Action |
|---|---|
| W / A / S / D | Move up / left / down / right |
| P | Pause or resume |
| R | Restart after a game over |
| Numpad + / - | Bigger / smaller board (starts a new game) |
| C (hold) | Show the path from the snake's head to the food |

## Building

Requirements:

- Visual Studio 2022 (MSVC v143 toolset)
- The raylib 6.2.0 NuGet package (Visual Studio restores it on build)

Open `MemoryGame.sln` and build. The solution and project still use the name MemoryGame because this game started from that project.

## Project Layout

- `main.cpp` - game loop, scoring, food spawning, and rendering
- `Snake` - snake movement, growth, and collision
- `Segment` - one drawn piece of the snake or food
- `Grid.h` - fixed board layout: borders, corners and line color
- `Tile` - background grid cells
- `Line` - grid lines
- `Map` - grid size, cell-to-screen conversion, the grid of nodes and its difficult terrain
- `Path` - path calculation and drawing from head to food
