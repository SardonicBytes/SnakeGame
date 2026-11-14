#include <raylib.h>
#include <raymath.h>

//#include "DuckTools.h"
#include <vector>
#include "Tile.h"
#include <algorithm>
#include <random>


constexpr int WINDOW_SIZE_X = 800;
constexpr int WINDOW_SIZE_Y = 800;
constexpr float BORDER_X = 20;
constexpr float BORDER_Y = 20;
constexpr float GRID_WIDTH = 800;
constexpr float GRID_HEIGHT = 800;
constexpr int GRID_SIZE_X = 17;
constexpr int GRID_SIZE_Y = 17;
constexpr float SQUARE_SIZE_X = (GRID_WIDTH - BORDER_X * 2) / GRID_SIZE_X;
constexpr float SQUARE_SIZE_Y = (GRID_HEIGHT - BORDER_Y * 2) / GRID_SIZE_Y;
constexpr Vector2 TOP_LEFT_CORNER = Vector2 { BORDER_X, BORDER_Y };
constexpr Vector2 TOP_RIGHT_CORNER = Vector2 { GRID_WIDTH - BORDER_X, BORDER_Y };
constexpr Vector2 BOTTOM_LEFT_CORNER = Vector2 { BORDER_X, GRID_HEIGHT - BORDER_Y };
constexpr Vector2 BOTTOM_RIGHT_CORNER = Vector2 { GRID_WIDTH - BORDER_X, GRID_HEIGHT - BORDER_Y };
constexpr Color GRID_LINE_COLOR = GREEN;
constexpr Vector2 TILE_SIZE = Vector2{SQUARE_SIZE_X,SQUARE_SIZE_Y};



int frameCounter = 0;
int moveSpeed = 10;

struct Segment
{
	Vector2 position;                 // grid cell (column, row), not pixels
	float size = SQUARE_SIZE_X / 2;   // radius, so the circle fills one cell
	Color color = DARKGREEN;

	void Render()
	{
		// Convert the grid cell to the pixel centre of that cell
		Vector2 center = Vector2{
			BORDER_X + (position.x + 0.5f) * SQUARE_SIZE_X,
			BORDER_Y + (position.y + 0.5f) * SQUARE_SIZE_Y
		};
		DrawCircleV(center, size, color);
	}

};

// Random grid cell, at least `margin` cells away from every wall
Vector2 RandomCell(int margin = 0)
{
	return Vector2{
		(float)GetRandomValue(margin, GRID_SIZE_X - 1 - margin),
		(float)GetRandomValue(margin, GRID_SIZE_Y - 1 - margin)
	};
}

bool IsInBounds(Vector2 cell)
{
	return cell.x >= 0 && cell.x < GRID_SIZE_X
		&& cell.y >= 0 && cell.y < GRID_SIZE_Y;
}

class Snake
{
public:
	std::vector<Segment> segments;
	Vector2 headVelocity;             // cells moved per tick, e.g. {1,0} = right
	Vector2 nextVelocity;             // set by input, applied on the next Tick
	bool isDead = false;
	bool ateFood = false;             // set by Tick when the head lands on food

	Snake()
	{
		Reset(Vector2{ GRID_SIZE_X / 2, GRID_SIZE_Y / 2 });
	}

	void Reset(Vector2 startPosition)
	{
		segments.clear();
		segments.push_back(Segment{startPosition,SQUARE_SIZE_X / 2,GREEN});
		segments.push_back(Segment{startPosition});
		segments.push_back(Segment{startPosition});
		headVelocity = Vector2{ 0,0 };
		nextVelocity = Vector2{ 0,0 };
		isDead = false;
		ateFood = false;
	}

	void Update()
	{
		// Velocity is in cells, so one step = 1.
		// Checked against headVelocity (the direction actually moved last tick),
		// so two quick presses between ticks can't turn the snake back into itself.
		if(IsKeyPressed(KEY_W) && headVelocity.y == 0)
		{
			nextVelocity = Vector2 {0,-1};
		}
		if (IsKeyPressed(KEY_S) && headVelocity.y == 0)
		{
			nextVelocity = Vector2{ 0,1 };
		}
		if (IsKeyPressed(KEY_A) && headVelocity.x == 0)
		{
			nextVelocity = Vector2{ -1,0 };
		}
		if (IsKeyPressed(KEY_D) && headVelocity.x == 0)
		{
			nextVelocity = Vector2{ 1,0 };
		}
	}

	void Tick(Vector2 foodPosition)
	{
		headVelocity = nextVelocity;
		ateFood = false;

		// Not moving yet (waiting for the first key press)
		if (headVelocity.x == 0 && headVelocity.y == 0)
			return;

		Vector2 newHead = Vector2Add(segments[0].position, headVelocity);

		if (!IsInBounds(newHead))
		{
			isDead = true;
			return;
		}

		// Remember where the tail was, in case we grow this tick
		Vector2 oldTail = segments.back().position;

		// Each body segment moves into the spot of the one in front of it
		for(int i = (int)segments.size()-1; i > 0; i--)
		{
			segments[i].position = segments[i-1].position;
		}
		segments[0].position = newHead;

		// Ran into our own body (the tail has already moved out of the way)
		for (int i = 1; i < (int)segments.size(); i++)
		{
			if (Vector2Equals(segments[i].position, newHead))
			{
				isDead = true;
				return;
			}
		}

		if (Vector2Equals(newHead, foodPosition))
		{
			segments.push_back(Segment{ oldTail });
			ateFood = true;
		}
	}

	bool Occupies(Vector2 cell)
	{
		for (int i = 0; i < (int)segments.size(); i++)
		{
			if (Vector2Equals(segments[i].position, cell))
				return true;
		}
		return false;
	}


	void Render()
	{
		// Draw back to front so the head ends up on top
		for(int i = (int)segments.size() - 1; i >= 0; i--)
		{
			segments[i].Render();
		}
	}
};





struct Line
{
	Vector2 start, end;
	Color color;

	Line(Vector2 s,Vector2 e, Color color)
	{
		this->start = s;
		this->end = e;
		this->color = color;
	}

	void Render()
	{
		DrawLineV(start,end,color);
	}
};

std::vector<Tile> tiles;
std::vector<Line> lines;
Tile* startTile = nullptr;
Snake snake = Snake();
Segment food = Segment{ Vector2{0,0}, SQUARE_SIZE_X / 3, RED };
int score = 0;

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
}

void SelectTile(Vector2 index)
{

};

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

void Initialization()
{
	tiles.reserve(GRID_SIZE_X*GRID_SIZE_Y);
	for (int c = 0; c < GRID_SIZE_Y; c++)
	{
		for (int r = 0; r < GRID_SIZE_X; r++)
		{
			Color color = DARKGRAY;
			float newX = BORDER_X + r * SQUARE_SIZE_X;
			float newY = BORDER_Y + c * SQUARE_SIZE_Y;
			Rectangle rect = Rectangle{newX,newY,SQUARE_SIZE_X,SQUARE_SIZE_Y};
			tiles.push_back(Tile(rect,color,Vector2{(float)r,(float)c},SelectTile));
		}
	}

	CreateGridLines();
	ResetGame();
}



void Update()
{
	frameCounter++;

	if (snake.isDead)
	{
		if (IsKeyPressed(KEY_R))
			ResetGame();
	}
	else
	{
		snake.Update();

		if(frameCounter % moveSpeed == 0)
		{
			snake.Tick(food.position);

			if (snake.ateFood)
			{
				score++;
				SpawnFood();
			}
		}
	}

	for(int i = 0; i < tiles.size(); i++)
	{
		tiles[i].Render();
	}
	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].Render();
	}

	food.Render();
	snake.Render();

	DrawText(TextFormat("Score: %i", score), (int)BORDER_X, 0, 20, WHITE);

	if (snake.isDead)
	{
		const char* message = "Game Over - press R to restart";
		int fontSize = 40;
		int textWidth = MeasureText(message, fontSize);
		DrawText(message, WINDOW_SIZE_X / 2 - textWidth / 2, WINDOW_SIZE_Y / 2 - fontSize / 2, fontSize, WHITE);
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

		EndDrawing();
	}

	return 0;
}
