#pragma once
#include <raylib.h>
#include "Map.h"

struct Segment
{
	Vector2 position; // grid cell (column, row), not pixels
	float size = 0.5f; // radius as a fraction of a cell, so 0.5 fills it
	Color color = DARKGREEN;

	void Render(const Map& map);
};
