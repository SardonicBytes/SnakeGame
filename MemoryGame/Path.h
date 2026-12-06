#pragma once
#include <raylib.h>
#include <vector>
#include "Node.h"
#include "Segment.h"

class Path
{
private:
	std::vector<Vector2> GetNeighbors(Vector2 source);

	std::vector<Node*> GetNeighbors(Node* node);
	void ResetVisited(); // marks every node in the grid as not visited
	void PlaceDifficultTerrain(); // one random area of nodes that cost more to traverse

	void AStar(Node* start, Node* end);
	std::vector<Node*> aStarTracedPath; // the path that A* found


public:
	std::vector<std::vector<Node>> grid; // 2D vector of Nodes, [row][col] = [y][x]
	void Start(); // new map: the grid and its difficult terrain

	std::vector<Vector2> path; // 0 = food, last = head
	const Vector2 GetDirectionToNextWaypoint();
	void CalculatePath(Vector2 headPosition, Vector2 foodPosition, std::vector<Segment>& segments);
	void Render();
};
