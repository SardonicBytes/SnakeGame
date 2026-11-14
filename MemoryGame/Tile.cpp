#include "Tile.h"

void Tile::Update()
{
	if(CheckCollisionPointRec(GetMousePosition(),position)
		&& IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		if (OnClick)
		{
			OnClick(index);
		}
	}
}

void Tile::Render()
{
	const float roundness = 0.5;
	const int segments = 3;

	std::string renderText = text;

	Vector2 centerOfTile = Vector2{ position.x + position.width / 2, position.y + position.height / 2 };
	float fontSize = position.height / 2;
	float textWidth = MeasureText(renderText.c_str(), fontSize);
	Vector2 textTopCorner = Vector2{ centerOfTile.x - textWidth / 2,centerOfTile.y - fontSize / 2 };

	DrawRectangleRounded(position, roundness, segments, color);
	DrawText(renderText.c_str(), textTopCorner.x, textTopCorner.y, fontSize, BLACK);
}
