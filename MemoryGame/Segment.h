#pragma once
#include <raylib.h>
#include "Grid.h"

struct Segment
{
	Vector2 position;                 // grid cell (column, row), not pixels
	float size = SQUARE_SIZE_X / 2;   // radius, so the circle fills one cell
	Color color = DARKGREEN;

	void Render();
};
