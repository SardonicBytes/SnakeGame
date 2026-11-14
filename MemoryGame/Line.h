#pragma once
#include <raylib.h>

struct Line
{
	Vector2 start, end;
	Color color;

	Line(Vector2 s, Vector2 e, Color color);

	void Render();
};
