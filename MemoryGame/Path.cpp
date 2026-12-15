#include "Path.h"
#include <vector>
#include "raymath.h"
#include <queue>
#include <algorithm>
#include <iostream>
#include <climits>
#include <functional>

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

void Path::CalculatePath(Map& map, Vector2 headPosition, Vector2 foodPosition, std::vector<Segment>& segments)
{
	path.clear();

	// the snake's head and tail are walls, treated as fixed points for this search
	for (int row = 0; row < map.grid.size(); row++)
		for (int col = 0; col < map.grid[row].size(); col++)
			map.grid[row][col].blocked = false;

	for (int i = 0; i < segments.size(); i++)
		map.grid[(int)segments[i].position.y][(int)segments[i].position.x].blocked = true;

	Node* start = &map.grid[(int)headPosition.y][(int)headPosition.x];
	Node* end = &map.grid[(int)foodPosition.y][(int)foodPosition.x];

	AStar(map, start, end);

	// no path found, so don't show one
	if (aStarTracedPath.empty())
		return;

	path.push_back(headPosition);

	for (Node* node : aStarTracedPath)
		path.push_back(Vector2{ (float)node->col, (float)node->row });
}

void Path::ResetVisited(Map& map)
{
	for (int row = 0; row < map.grid.size(); row++)
		for (int col = 0; col < map.grid[row].size(); col++)
			map.grid[row][col].visited = false;
}

void Path::AStar(Map& map, Node* start, Node* end)
{
	ResetVisited(map);
	aStarTracedPath.clear();

	// step is the shortest known distance from start, so every node begins at "infinity"
	for (int row = 0; row < map.grid.size(); row++)
		for (int col = 0; col < map.grid[row].size(); col++)
			map.grid[row][col].step = FLT_MAX;

	// (distance, node) pairs, greater makes the smallest distance come out first
	typedef std::pair<float, Node*> QueueEntry;
	std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> openSet; // stores in vector, sorts by greater

	start->step = 0;
	openSet.push({ 0, start });

	while (!openSet.empty())
	{
		Node* current = openSet.top().second;
		openSet.pop();

		if (current->visited)
			continue; // an outdated entry, this node was already finished with a shorter distance

		current->visited = true;

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				aStarTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(aStarTracedPath.begin(), aStarTracedPath.end());

			return;
		}

		for (Node* neighbor : GetNeighbors(map, current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;

			float newStep = current->step + neighbor->difficulty;

			if (newStep < neighbor->step)
			{
				neighbor->step = newStep;
				neighbor->parent = current;
				neighbor->distanceToGoal = abs(neighbor->col - end->col) + abs(neighbor->row - end->row);
				openSet.push({ newStep + neighbor->distanceToGoal, neighbor });
			}
		}
	}

	std::cout << "No path found.\n";
}

std::vector<Node*> Path::GetNeighbors(Map& map, Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
		{
			return row >= 0 &&
				col >= 0 &&
				row < map.sizeY &&
				col < map.sizeX;
		};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&map.grid[node->row - 1][node->col]);

	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&map.grid[node->row + 1][node->col]);

	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&map.grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&map.grid[node->row][node->col + 1]);

	return neightbors;
}

void Path::Render(const Map& map)
{
	// Draw a line between each pair of neighbouring waypoints
	for (int i = 0; i < (int)path.size()-1; i++)
	{
		DrawLineEx(map.IndexToScreenPos(path[i]), map.IndexToScreenPos(path[i + 1]), 15, BLUE);
		DrawCircleV(map.IndexToScreenPos(path[i]),15,BLUE);
	}
}
