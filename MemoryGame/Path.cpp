#include "Path.h"
#include "Grid.h"

void Path::CalculatePath(Vector2 headPosition, Vector2 foodPosition)
{
	path.clear();
	path.push_back(headPosition);
	path.push_back(foodPosition);
}

Vector2 Path::GetNextWaypoint()
{
	if(path.size() < 1)
	{
		throw "Called Waypoint when no path exists";
	}
	return path[path.size()-1];
}

void Path::Render()
{
	// Draw a line between each pair of neighbouring waypoints
	for (int i = 0; i + 1 < (int)path.size(); i++)
	{
		DrawLineV(IndexToScreenPos(path[i]), IndexToScreenPos(path[i + 1]), BLUE);
	}
}
