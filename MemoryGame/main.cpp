#include <raylib.h>
#include <raymath.h>

#include <array>
#include <vector>
#include "Tile.h"
#include "Grid.h"
#include "Segment.h"
#include "Snake.h"
#include "Line.h"
#include "Map.h"
#include "Path.h"
#include <algorithm>
#include <random>


constexpr int AUTOPLAY_TICKS = 60;
constexpr int FREQUENCY_OF_AUTOPLAY = 10;
int autoplayTickRemaining = 0;
bool autoplayPathFound = false;  // whether the last autoplay tick followed an A* path (or went random)

constexpr int WINDOW_SIZE_X = 800;
constexpr int WINDOW_SIZE_Y = 800;

int frameCounter = 0;
bool isPaused = false;
int moveSpeed = 10;

std::vector<Line> lines;
Tile* startTile = nullptr;
Snake snake = Snake();
Segment food = Segment{ Vector2{0,0}, 1.0f / 3, YELLOW };
int score = 0;

Map map;
Path path;


void SpawnFood()
{
	// Keep picking until we land on a cell the snake isn't on
	do
	{
		food.position = map.RandomCell();
	} while (snake.Occupies(food.position));

	// the special fruit is the one that starts autoplay when eaten
	if ((score + 1) % FREQUENCY_OF_AUTOPLAY == 0)
		food.color = Color{ 0, 255, 255, 255 }; // cyan
	else
		food.color = YELLOW;
}

void ResetGame()
{
	map.Generate();  // new difficult terrain every game
	path.path.clear();  // the old route doesn't fit the new map
	snake.Reset(map.RandomCell(3));  // at least 3 cells from the walls so there's time to react
	score = 0;  // before SpawnFood, which picks the fruit's color from the score
	SpawnFood();
	frameCounter = 0;
	autoplayTickRemaining = 0;  // don't carry leftover random moves into a new game
}

void CreateGridLines()
{
	lines.clear();  // throw away the lines from the old size

	// Vertical lines: map.sizeX + 1 of them, so the outer edges are included
	for (int i = 0; i <= map.sizeX; i++)
	{
		float lineX = BORDER_X + i * map.squareSizeX;
		lines.push_back(Line(Vector2{ lineX, TOP_LEFT_CORNER.y }, Vector2{ lineX, BOTTOM_LEFT_CORNER.y }, GRID_LINE_COLOR));
	}

	// Horizontal lines
	for (int i = 0; i <= map.sizeY; i++)
	{
		float lineY = BORDER_Y + i * map.squareSizeY;
		lines.push_back(Line(Vector2{ TOP_LEFT_CORNER.x, lineY }, Vector2{ TOP_RIGHT_CORNER.x, lineY }, GRID_LINE_COLOR));
	}
}

enum UpOrDown {UP, DOWN};
int gameSize = 1;
std::array<Vector2,3> sizes = 
{
	Vector2{10,10},
	Vector2{13,13},
	Vector2{16,16}
};

void ResizeGame( UpOrDown upOrDown )
{
	int oldGameSize = gameSize;

	switch (upOrDown)
	{
	case UP:
		gameSize = (gameSize + 1 < (int)sizes.size()) ? gameSize + 1 : (int)sizes.size() - 1;
		break;
	case DOWN:
		gameSize = (gameSize - 1 >= 0) ? gameSize - 1 : 0;
		break;
	}

	if (gameSize == oldGameSize)
		return;  // already at the biggest or smallest size

	map.Resize((int)sizes[gameSize].x, (int)sizes[gameSize].y);
	CreateGridLines();
	ResetGame();
}

void Initialization()
{
	map.Resize((int)sizes[gameSize].x, (int)sizes[gameSize].y);
	CreateGridLines();
	ResetGame();
}

void Render()
{

	for (int i = 0; i < map.grid.size(); i++)
		for (int j = 0; j < map.grid[i].size(); j++)
			map.grid[i][j].DrawTerrain();

	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].Render();
	}


	if (IsKeyDown(KEY_C))
	{
		//path.CalculatePath(snake.GetHeadPosition(), food.position);
		//auto direction = path.GetDirectionToNextWaypoint();
		//snake.OverrideDirection();
		path.Render(map);
	}

	food.Render(map);
	snake.Render(map);

	DrawText(TextFormat("Score: %i", score), (int)BORDER_X, 0, 20, WHITE);

	// Path mode along the bottom: label, then the mode, then the time left in autoplay
	const char* pathModeLabel = "Pathmode: ";
	const char* pathMode = "MANUAL ";
	Color pathModeColor = GREEN;
	if (autoplayTickRemaining > 0 && autoplayPathFound)
	{
		pathMode = "A-STAR ";
		pathModeColor = Color{ 0, 255, 255, 255 }; // cyan
	}
	else if (autoplayTickRemaining > 0)
	{
		pathMode = "RANDOM ";
		pathModeColor = RED;
	}

	// ticks left * frames per tick / 60 frames per second
	float autoplaySecondsLeft = autoplayTickRemaining * moveSpeed / 60.0f;

	int bottomTextSize = 20;
	int bottomTextX = (int)BORDER_X;
	int bottomTextY = WINDOW_SIZE_Y - bottomTextSize;
	DrawText(pathModeLabel, bottomTextX, bottomTextY, bottomTextSize, WHITE);
	bottomTextX += MeasureText(pathModeLabel, bottomTextSize);
	DrawText(pathMode, bottomTextX, bottomTextY, bottomTextSize, pathModeColor);
	bottomTextX += MeasureText(pathMode, bottomTextSize);
	// hide the time when it would show as 0.0
	if (autoplaySecondsLeft >= 0.05f)
		DrawText(TextFormat("%.1f", autoplaySecondsLeft), bottomTextX, bottomTextY, bottomTextSize, WHITE);

	if (isPaused && !snake.isDead)
	{
		const char* message = "Paused - press P to resume";
		int fontSize = 40;
		int textWidth = MeasureText(message, fontSize);
		DrawText(message, WINDOW_SIZE_X / 2 - textWidth / 2, WINDOW_SIZE_Y / 2 - fontSize / 2, fontSize, WHITE);
	}

	if (snake.isDead)
	{
		const char* message = "Game Over - press R to restart";
		int fontSize = 40;
		int textWidth = MeasureText(message, fontSize);
		DrawText(message, WINDOW_SIZE_X / 2 - textWidth / 2, WINDOW_SIZE_Y / 2 - fontSize / 2, fontSize, WHITE);
	}
}

void Update()
{
	if (IsKeyPressed(KEY_P))
		isPaused = !isPaused;

	if (IsKeyPressed(KEY_KP_ADD))
	{
		ResizeGame(UP);
	}
	else if (IsKeyPressed(KEY_KP_SUBTRACT))
	{
		ResizeGame(DOWN);
	}

	if (!isPaused)
		frameCounter++;

	if (snake.isDead)
	{
		if (IsKeyPressed(KEY_R))
		{
			ResetGame();
		}
		return;
	}
	if (isPaused) return;
	
	
	snake.Update();

	if(frameCounter % moveSpeed == 0)
	{
		if (autoplayTickRemaining > 0)
		{
			// follow the A* path to the food, or go a random direction if there isn't one
			path.CalculatePath(map, snake.GetHeadPosition(), food.position, snake.segments);

			autoplayPathFound = path.path.size() >= 2;

			if (autoplayPathFound) snake.OverrideDirection(path.GetDirectionToNextWaypoint());
			else snake.OverrideDirection(); // random if not specified

			autoplayTickRemaining--;
		}
		snake.Tick(map, food.position);

		if (snake.ateFood)
		{
			score++;
			SpawnFood();
			if(score % FREQUENCY_OF_AUTOPLAY == 0)
			{
				autoplayTickRemaining = AUTOPLAY_TICKS;
			}
		}
	}

	if (IsKeyDown(KEY_C))
	{
		path.CalculatePath(map, snake.GetHeadPosition(), food.position, snake.segments);
	}

}


int main()
{
	InitWindow(WINDOW_SIZE_X, WINDOW_SIZE_Y, "Snake!");
	SetTargetFPS(60);

	Initialization();


	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);

		Update();
		Render();
		EndDrawing();
	}

	return 0;
}
