#pragma once
#include <raylib.h>

// Fixed layout of the board in the window. The number of cells can change, so that lives in Map
constexpr float BORDER_X = 20;
constexpr float BORDER_Y = 20;
constexpr float GRID_WIDTH = 800;
constexpr float GRID_HEIGHT = 800;
constexpr Vector2 TOP_LEFT_CORNER = Vector2 { BORDER_X, BORDER_Y };
constexpr Vector2 TOP_RIGHT_CORNER = Vector2 { GRID_WIDTH - BORDER_X, BORDER_Y };
constexpr Vector2 BOTTOM_LEFT_CORNER = Vector2 { BORDER_X, GRID_HEIGHT - BORDER_Y };
constexpr Vector2 BOTTOM_RIGHT_CORNER = Vector2 { GRID_WIDTH - BORDER_X, GRID_HEIGHT - BORDER_Y };
constexpr Color GRID_LINE_COLOR = GREEN;
