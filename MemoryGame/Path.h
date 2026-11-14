#pragma once
#include <raylib.h>
#include <vector>

class Path
{
public:
	std::vector<Vector2> path; // 0 = food, last = head

	void CalculatePath(Vector2 headPosition, Vector2 foodPosition);
	Vector2 GetNextWaypoint();
	void Render();
};
