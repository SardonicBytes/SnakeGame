#pragma once
#include "Raylib.h"
#include <functional>
#include <string>
class Tile
{
public:
	Tile(Rectangle position, Color color, Vector2 index, std::function<void(Vector2)> onClick)
		:position(position), color(color), index(index), OnClick(std::move(onClick))
	{
	}

	Rectangle position;
	Color color;
	Vector2 index;
	std::function<void(Vector2)> OnClick;
	std::string text = "";

	void Update();
	void Render();
};

