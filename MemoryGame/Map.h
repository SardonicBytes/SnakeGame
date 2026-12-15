#pragma once
#include <vector>
#include "Node.h"
#include "Grid.h"

// The board: its size, the grid of nodes and the difficult terrain
class Map
{
private:
	void PlaceDifficultTerrain(); // Heatmap of difficult terrain randomly placed

public:
	int sizeX = 0;  // number of cells, set by Resize
	int sizeY = 0;
	float squareSizeX = 0;  // pixels per cell
	float squareSizeY = 0;

	std::vector<std::vector<Node>> grid; //[row][col]

	void Resize(int x, int y); // change the number of cells, call Generate afterwards to rebuild the grid
	void Generate(); // new map: the grid and its difficult terrain

	Vector2 RandomCell(int margin = 0) const; // at least given distance away from every wall
	Vector2 IndexToScreenPos(Vector2 index) const; // row/col to pixel pos
	bool IsInBounds(Vector2 cell) const;
};
