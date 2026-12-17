# Snake

A grid-based snake game written in C++ with raylib.

![Snake gameplay](SnakeGame.gif)

## How to Play

Steer the snake to eat the yellow food. Each piece adds to your score and grows the snake. The game ends if you hit a wall or your own body.

Every 10th piece of food is cyan. Eating it hands control to the snake for a short time: it follows an A* path to the next food, or moves in a random direction if no path exists. The bar at the bottom of the screen shows the current mode (MANUAL, A-STAR or RANDOM) and how long autoplay has left.

Each game generates a new map of difficult terrain, drawn as shaded cells. Terrain does not slow you down, but the A* search treats it as costlier and routes around it when it can.

## Controls

| Key | Action |
|---|---|
| W / A / S / D | Move up / left / down / right |
| P | Pause or resume |
| R | Restart after a game over |
| Numpad + / - | Bigger / smaller board: 10x10, 13x13 or 16x16 (starts a new game) |
| C (hold) | Show the A* path from the snake's head to the food |

## Building

Requirements:

- Visual Studio 2022 (MSVC v143 toolset)
- The raylib 6.2.0 NuGet package (Visual Studio restores it on build)

Open `MemoryGame.sln` and build. The solution and project still use the name MemoryGame because this game started from that project.

## Project Layout

- `main.cpp` - game loop, scoring, food spawning, autoplay, resizing and UI
- `Snake` - snake movement, growth and collision
- `Segment` - one drawn piece of the snake or food
- `Map` - board size, cell-to-screen conversion, the grid of nodes and its difficult terrain
- `Node` - one grid cell with its terrain cost, used by the pathfinding
- `Path` - A* path calculation and drawing from head to food
- `Grid.h` - fixed board layout: borders, corners and line color
- `Tile` - background grid cells
- `Line` - grid lines
