#include <raylib.h>
#include <raymath.h>

//#include "DuckTools.h"
#include <vector>
#include "Tile.h"
#include "Grid.h"
#include "Segment.h"
#include "Snake.h"
#include "Line.h"
#include "Path.h"
#include <algorithm>
#include <random>


constexpr int AUTOPLAY_TICKS = 10;
constexpr int FREQUENCY_OF_AUTOPLAY = 2;
int autoplayTickRemaining = 0;

constexpr int WINDOW_SIZE_X = 800;
constexpr int WINDOW_SIZE_Y = 800;

int frameCounter = 0;
bool isPaused = false;
int moveSpeed = 10;

std::vector<Tile> tiles;
std::vector<Line> lines;
Tile* startTile = nullptr;
Snake snake = Snake();
Segment food = Segment{ Vector2{0,0}, SQUARE_SIZE_X / 3, RED };
int score = 0;

Path path;


void SpawnFood()
{
	// Keep picking until we land on a cell the snake isn't on
	do
	{
		food.position = RandomCell();
	} while (snake.Occupies(food.position));
}

void ResetGame()
{
	snake.Reset(RandomCell(3));  // at least 3 cells from the walls so there's time to react
	SpawnFood();
	score = 0;
	frameCounter = 0;
	autoplayTickRemaining = 0;  // don't carry leftover random moves into a new game
}

void CreateGridLines()
{
	// Vertical lines: GRID_SIZE_X + 1 of them, so the outer edges are included
	for (int i = 0; i <= GRID_SIZE_X; i++)
	{
		float lineX = BORDER_X + i * SQUARE_SIZE_X;
		lines.push_back(Line(Vector2{ lineX, TOP_LEFT_CORNER.y }, Vector2{ lineX, BOTTOM_LEFT_CORNER.y }, GRID_LINE_COLOR));
	}

	// Horizontal lines
	for (int i = 0; i <= GRID_SIZE_Y; i++)
	{
		float lineY = BORDER_Y + i * SQUARE_SIZE_Y;
		lines.push_back(Line(Vector2{ TOP_LEFT_CORNER.x, lineY }, Vector2{ TOP_RIGHT_CORNER.x, lineY }, GRID_LINE_COLOR));
	}
}

void CreateGridTiles()
{
	tiles.reserve(GRID_SIZE_X * GRID_SIZE_Y);
	for (int c = 0; c < GRID_SIZE_Y; c++)
	{
		for (int r = 0; r < GRID_SIZE_X; r++)
		{
			Color color = DARKGRAY;
			// Rectangles are positioned by their top-left corner, so step back half a cell from the centre
			Vector2 center = IndexToScreenPos(Vector2{ (float)r,(float)c });
			Rectangle rect = Rectangle{ center.x - SQUARE_SIZE_X / 2, center.y - SQUARE_SIZE_Y / 2, SQUARE_SIZE_X, SQUARE_SIZE_Y };
			tiles.push_back(Tile(rect, color, Vector2{ (float)r,(float)c }));
		}
	}
}

void Initialization()
{

	CreateGridTiles();
	CreateGridLines();
	ResetGame();
}

void Render()
{

	for (int i = 0; i < tiles.size(); i++)
	{
		tiles[i].Render();
	}
	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].Render();
	}


	if (IsKeyDown(KEY_C))
	{
		//path.CalculatePath(snake.GetHeadPosition(), food.position);
		//auto direction = path.GetDirectionToNextWaypoint();
		//snake.OverrideDirection();
		path.Render();
	}

	food.Render();
	snake.Render();

	DrawText(TextFormat("Score: %i", score), (int)BORDER_X, 0, 20, WHITE);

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
			snake.OverrideDirection();
			autoplayTickRemaining--;
		}
		snake.Tick(food.position);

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
		path.CalculatePath(snake.GetHeadPosition(), food.position);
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
