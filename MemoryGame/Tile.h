#pragma once
#include "Raylib.h"
#include <functional>
#include <string>
class Tile
{
public:
	Tile(Rectangle position, Color color, Vector2 index)
		:position(position), color(color), index(index)
	{
	}

	Rectangle position;
	Color color;
	Vector2 index;
	std::string text = "";

	void Update();
	void Render();
};

