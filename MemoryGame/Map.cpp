#include "Map.h"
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

void Map::Resize(int x, int y)
{
	sizeX = x;
	sizeY = y;
	// the squares scale so the board still fills the window
	squareSizeX = (GRID_WIDTH - BORDER_X * 2) / sizeX;
	squareSizeY = (GRID_HEIGHT - BORDER_Y * 2) / sizeY;
}

Vector2 Map::RandomCell(int margin) const
{
	return Vector2{
		(float)GetRandomValue(margin, sizeX - 1 - margin),
		(float)GetRandomValue(margin, sizeY - 1 - margin)
	};
}

Vector2 Map::IndexToScreenPos(Vector2 index) const
{
	return Vector2{
		BORDER_X + (index.x + 0.5f) * squareSizeX,
		BORDER_Y + (index.y + 0.5f) * squareSizeY
	};
}

bool Map::IsInBounds(Vector2 cell) const
{
	return cell.x >= 0 && cell.x < sizeX
		&& cell.y >= 0 && cell.y < sizeY;
}

void Map::Generate()
{
	grid.clear(); // throw away the old map

	// populate the grid
	for (int row = 0; row < sizeY; row++)
	{
		std::vector<Node> rowNodes;
		float y = BORDER_Y + squareSizeY * row;
		for (int col = 0; col < sizeX; col++)
		{
			float x = BORDER_X + squareSizeX * col;
			Node node = Node(row, col, { x, y }, squareSizeX);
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
