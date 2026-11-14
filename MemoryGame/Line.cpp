#include "Line.h"

Line::Line(Vector2 s, Vector2 e, Color color)
{
	this->start = s;
	this->end = e;
	this->color = color;
}

void Line::Render()
{
	DrawLineV(start,end,color);
}
