#include "Segment.h"

void Segment::Render()
{
	// Convert the grid cell to the pixel centre of that cell
	Vector2 center = Vector2{
		BORDER_X + (position.x + 0.5f) * SQUARE_SIZE_X,
		BORDER_Y + (position.y + 0.5f) * SQUARE_SIZE_Y
	};
	DrawCircleV(center, size, color);
}
