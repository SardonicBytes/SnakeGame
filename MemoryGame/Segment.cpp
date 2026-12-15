#include "Segment.h"

void Segment::Render(const Map& map)
{
	DrawCircleV(map.IndexToScreenPos(position), size * map.squareSizeX, color);
}
