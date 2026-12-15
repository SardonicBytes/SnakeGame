#include "Map.h"
#include "Grid.h"
#include <cstdlib>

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

void Map::Generate()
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

void Map::PlaceDifficultTerrain()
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
