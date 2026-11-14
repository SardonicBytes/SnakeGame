#pragma once
#include <raylib.h>
#include <vector>

class Path
{
private:
	std::vector<Vector2> GetNeighbors(Vector2 source);


public:
	std::vector<Vector2> path; // 0 = food, last = head
	const Vector2 GetDirectionToNextWaypoint();
	void CalculatePath(Vector2 headPosition, Vector2 foodPosition);
	void Render();
};
