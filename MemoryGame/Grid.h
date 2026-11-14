#pragma once
#include <raylib.h>

// Grid layout shared by main.cpp, Snake and Segment
constexpr float BORDER_X = 20;
constexpr float BORDER_Y = 20;
constexpr float GRID_WIDTH = 800;
constexpr float GRID_HEIGHT = 800;
constexpr int GRID_SIZE_X = 17;
constexpr int GRID_SIZE_Y = 17;
constexpr float SQUARE_SIZE_X = (GRID_WIDTH - BORDER_X * 2) / GRID_SIZE_X;
constexpr float SQUARE_SIZE_Y = (GRID_HEIGHT - BORDER_Y * 2) / GRID_SIZE_Y;
constexpr Vector2 TOP_LEFT_CORNER = Vector2 { BORDER_X, BORDER_Y };
constexpr Vector2 TOP_RIGHT_CORNER = Vector2 { GRID_WIDTH - BORDER_X, BORDER_Y };
constexpr Vector2 BOTTOM_LEFT_CORNER = Vector2 { BORDER_X, GRID_HEIGHT - BORDER_Y };
constexpr Vector2 BOTTOM_RIGHT_CORNER = Vector2 { GRID_WIDTH - BORDER_X, GRID_HEIGHT - BORDER_Y };
constexpr Color GRID_LINE_COLOR = GREEN;
constexpr Vector2 TILE_SIZE = Vector2{SQUARE_SIZE_X,SQUARE_SIZE_Y};

// Random grid cell, at least `margin` cells away from every wall
inline Vector2 RandomCell(int margin = 0)
{
	return Vector2{
		(float)GetRandomValue(margin, GRID_SIZE_X - 1 - margin),
		(float)GetRandomValue(margin, GRID_SIZE_Y - 1 - margin)
	};
}

// Grid cell (column, row) -> pixel position of the centre of that cell
inline Vector2 IndexToScreenPos(Vector2 index)
{
	return Vector2{
		BORDER_X + (index.x + 0.5f) * SQUARE_SIZE_X,
		BORDER_Y + (index.y + 0.5f) * SQUARE_SIZE_Y
	};
}

inline bool IsInBounds(Vector2 cell)
{
	return cell.x >= 0 && cell.x < GRID_SIZE_X
		&& cell.y >= 0 && cell.y < GRID_SIZE_Y;
}
