#include "Segment.h"

void Segment::Render()
{
	DrawCircleV(IndexToScreenPos(position), size, color);
}
