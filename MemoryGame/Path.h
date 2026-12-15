#pragma once
#include <raylib.h>
#include <vector>
#include "Map.h"
#include "Segment.h"

class Path
{
private:
	std::vector<Node*> GetNeighbors(Map& map, Node* node);
	void ResetVisited(Map& map); // marks every node in the grid as not visited

	void AStar(Map& map, Node* start, Node* end);
	std::vector<Node*> aStarTracedPath; // the path that A* found


public:
	std::vector<Vector2> path; // 0 = food, last = head
	const Vector2 GetDirectionToNextWaypoint();
	void CalculatePath(Map& map, Vector2 headPosition, Vector2 foodPosition, std::vector<Segment>& segments);
	void Render(const Map& map);
};
