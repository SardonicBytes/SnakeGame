#include "Path.h"
#include "Grid.h"
#include <vector>
#include "raymath.h"
#include <queue>
#include <algorithm>
#include <iostream>
#include <climits>
#include <functional>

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

void Path::CalculatePath(Vector2 headPosition, Vector2 foodPosition, std::vector<Segment>& segments)
{
	path.clear();

	// the snake's head and tail are walls, treated as fixed points for this search
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].blocked = false;

	for (int i = 0; i < segments.size(); i++)
		grid[(int)segments[i].position.y][(int)segments[i].position.x].blocked = true;

	Node* start = &grid[(int)headPosition.y][(int)headPosition.x];
	Node* end = &grid[(int)foodPosition.y][(int)foodPosition.x];

	AStar(start, end);

	// no path found, so don't show one
	if (aStarTracedPath.empty())
		return;

	path.push_back(headPosition);

	for (Node* node : aStarTracedPath)
		path.push_back(Vector2{ (float)node->col, (float)node->row });
}


Node* FindAnUnblockedNode(std::vector<std::vector<Node>>& grid)
{
	int ranRow, randCol;

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}


void Path::Start()
{
	grid.clear(); // throw away the old map

	// populate the grid
	for (int row = 0; row < GRID_SIZE_Y; row++)
	{
		std::vector<Node> rowNodes;
		float y = BORDER_Y + SQUARE_SIZE_Y * row;
		for (int col = 0; col < GRID_SIZE_X; col++)
		{
			float x = BORDER_X + SQUARE_SIZE_X * col;
			Node node = Node(row, col, { x, y }, SQUARE_SIZE_X);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}


	for (int i = 0; i < 6; i++)
		PlaceDifficultTerrain();
}

void Path::PlaceDifficultTerrain()
{
	Node* center = FindAnUnblockedNode(grid);
	int radius = GetRandomValue(1, 5);

	for (int row = 0; row < grid.size(); row++)
	{
		for (int col = 0; col < grid[row].size(); col++)
		{
			// squares away from the center, moving only to adjacent nodes (no diagonals)
			int distance = abs(row - center->row) + abs(col - center->col);

			if (distance > radius)
				continue;

			float difficulty = radius - 0.5f * distance; // the peak equals the radius

			// where areas overlap keep the hardest one, and never go below the default of 1
			if (difficulty > grid[row][col].difficulty)
				grid[row][col].difficulty = difficulty;
		}
	}
}

void Path::ResetVisited()
{
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].visited = false;
}

void Path::AStar(Node* start, Node* end)
{
	ResetVisited();
	aStarTracedPath.clear();

	// step is the shortest known distance from start, so every node begins at "infinity"
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].step = FLT_MAX;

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


		for (Node* neighbor : GetNeighbors(current))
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

std::vector<Node*> Path::GetNeighbors(Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
		{
			return row >= 0 &&
				col >= 0 &&
				row < GRID_SIZE_Y &&
				col < GRID_SIZE_X;
		};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);

	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);

	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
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
