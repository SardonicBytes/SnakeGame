#pragma once
#include "Raylib.h"
#include <functional>
#include <string>
class MemoryTile
{
public:
	MemoryTile(Rectangle position, Color color, Vector2 index, std::string value, std::function<void(Vector2)> onClick)
		:position(position), color(color), index(index), OnClick(std::move(onClick)), text(value)
	{
	}
	Rectangle position;
	Color color;
	Vector2 index;
	std::function<void(Vector2)> OnClick;
	std::string text;
	bool isFlipped = false;
	bool matched = false;

	void Update();
	void Render();
	void FlipTile()
	{
		isFlipped = !isFlipped;
	}
};

