#pragma once
#include <vector>
#include "Node.h"

// The board: the grid of nodes and its difficult terrain
class Map
{
private:
	void PlaceDifficultTerrain(); // one random area of nodes that cost more to traverse

public:
	std::vector<std::vector<Node>> grid; // 2D vector of Nodes, [row][col] = [y][x]
	void Generate(); // new map: the grid and its difficult terrain
};
