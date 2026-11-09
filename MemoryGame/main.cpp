#include <raylib.h>
#include <raymath.h>

//#include "DuckTools.h"
#include <vector>
#include "MemoryTile.h"
#include <algorithm>
#include <random>


#define WINDOW_SIZE_X 800
#define WINDOW_SIZE_Y 800



constexpr int GAP = 1;
constexpr float x = 1;
constexpr float y = 1;
constexpr float GRID_WIDTH = 500;
constexpr float GRID_HEIGHT = 800;
constexpr int GRID_SIZE_X = 4;
constexpr int GRID_SIZE_Y = 4;
constexpr float SQUARE_SIZE_X = (GRID_WIDTH - GAP * (GRID_SIZE_X - 1)) / GRID_SIZE_X;
constexpr float SQUARE_SIZE_Y = (GRID_HEIGHT - GAP * (GRID_SIZE_Y - 1)) / GRID_SIZE_Y;

std::vector<std::string> items = {}; // Using strings>char for later expansion
std::vector<MemoryTile> tiles;

MemoryTile* selectedTile = nullptr;

const float MATCH_DELAY = 0.75f;  
const float MISMATCH_DELAY = 1.0f;
MemoryTile* pendingA = nullptr;
MemoryTile* pendingB = nullptr;
float revealTimer = 0;

void RandomizeVector(std::vector<std::string>& vec)
{
	std::random_device rd;
	std::mt19937 gen(rd());

	std::shuffle(vec.begin(), vec.end(), gen);
}

void FillPattern(std::vector<std::string>& vec, int length)
{
	for (int i = 0; i < length; i++)
	{
		vec.push_back(std::string(1, 'A' + (i / 2) % 26));
	}
}

void Match()
{

}

void ResolvePair()
{
	if (pendingA->text == pendingB->text)
	{
		pendingA->matched = true;
		pendingB->matched = true;
	}
	else
	{
		pendingA->isFlipped = false;
		pendingB->isFlipped = false;
	}

	pendingA = nullptr;
	pendingB = nullptr;
}

void SelectTile(Vector2 index)
{

	if (pendingA != nullptr)
		return;

	MemoryTile* newSelectedTile = &tiles[(int)index.x + (int)index.y * GRID_SIZE_X];

	if (newSelectedTile->matched || newSelectedTile == selectedTile)
		return;

	newSelectedTile->isFlipped = true;

	if (selectedTile == nullptr)
	{
		selectedTile = newSelectedTile;
		return;
	}

	pendingA = selectedTile;
	pendingB = newSelectedTile;
	revealTimer = (pendingA->text == pendingB->text) ? MATCH_DELAY : MISMATCH_DELAY;

	selectedTile = nullptr;
};

void Initialization()
{
	FillPattern(items,GRID_SIZE_X*GRID_SIZE_Y);
	RandomizeVector(items);
	tiles.reserve(GRID_SIZE_X*GRID_SIZE_Y);
	int i = 0;
	for (int c = 0; c < GRID_SIZE_Y; c++)
	{
		for (int r = 0; r < GRID_SIZE_X; r++)
		{
			Color color = ((c + r) % 2 == 0) ? LIGHTGRAY : RAYWHITE;
			float newX = x + r * GAP + r * SQUARE_SIZE_X;
			float newY = y + c * GAP + c * SQUARE_SIZE_Y;
			Rectangle rect = Rectangle{newX,newY,SQUARE_SIZE_X,SQUARE_SIZE_Y};
			tiles.push_back(MemoryTile(rect,color,Vector2{(float)r,(float)c},items[i++],SelectTile));
		}
	}
}

void Update()
{
	if (pendingA != nullptr)
	{
		revealTimer -= GetFrameTime();
		if (revealTimer <= 0)
			ResolvePair();
	}

	for(auto& tile : tiles)
	{
		tile.Update();
		tile.Render();
	}
}


int main()
{
	InitWindow(WINDOW_SIZE_X, WINDOW_SIZE_Y, "Chaos!");
	SetTargetFPS(60);

	Initialization();


	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);

		//BeginBlendMode(BLEND_ADDITIVE);

		Update();

		//EndBlendMode();

		EndDrawing();
	}

	return 0;
}
