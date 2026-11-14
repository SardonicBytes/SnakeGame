#include "Path.h"
#include "Grid.h"
#include <vector>
#include "raymath.h"

Vector2 GetOffset(Vector2 origin, Vector2 goal)
{
	return Vector2{goal.x - origin.x,goal.y - origin.y};
}

std::vector<Vector2> Path::GetNeighbors(Vector2 source)
{
	std::vector<Vector2> neighbors;
	Vector2 neighborPos;
	for(int x = -1; x < 2; x++)
	{
		for(int y = -1; y < 2; y++)
		{
			if( x == 0 && y == 0) continue;
			neighborPos = Vector2{ source.x + x,source.y + y };
			if(!IsInBounds(neighborPos)) continue;
			neighbors.push_back(neighborPos);
		}
	}
	return neighbors;
}

Vector2 IntNormalize(Vector2 v)
{
	auto vector = Vector2
	{
		Clamp ((int)v.x,-1,1),
		Clamp ((int)v.y,-1,1),
	};
	if (vector.x != 0 && vector.y != 0) throw "Invalid Direction";
	if (vector.x * vector.x + vector.y * vector.y != 1) throw "Invalid Direction";
	return vector;
}

const Vector2 Path::GetDirectionToNextWaypoint()
{
	if (path.size() < 2) throw "No next waypoint";

	// path[0] is the head, path[1] is the next waypoint
	Vector2 head = path[0];
	Vector2 nextNode = path[1];
	Vector2 direction = IntNormalize(Vector2{nextNode.x - head.x, nextNode.y - head.y});

	return direction;
}

void Path::CalculatePath(Vector2 headPosition, Vector2 foodPosition)
{
	path.clear();

	int XOffset = headPosition.x - foodPosition.x;
	int YOffset = headPosition.y - foodPosition.y;

	path.push_back(headPosition);

	//No need for corner if already on same row/column
	if(headPosition.x != foodPosition.x && headPosition.y != foodPosition.y)
		path.push_back(Vector2{headPosition.x,foodPosition.y});
	
	// skip the food if the head is already on it
	if (!Vector2Equals(headPosition, foodPosition))
		path.push_back(foodPosition);
}

void Path::Render()
{
	// Draw a line between each pair of neighbouring waypoints
	for (int i = 0; i < (int)path.size()-1; i++)
	{
		DrawLineEx(IndexToScreenPos(path[i]), IndexToScreenPos(path[i + 1]), 15, BLUE);
		DrawCircleV(IndexToScreenPos(path[i]),15,BLUE);
	}
}
