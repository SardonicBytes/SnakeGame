#include "Snake.h"
#include <raymath.h>

Snake::Snake()
{
	Reset(Vector2{ 0,0 });  // ResetGame picks the real starting cell
}

void Snake::Reset(Vector2 startPosition)
{
	segments.clear();
	segments.push_back(Segment{startPosition,0.5f,GREEN});
	segments.push_back(Segment{startPosition});
	segments.push_back(Segment{startPosition});
	headVelocity = Vector2{ 0,0 };
	nextVelocity = Vector2{ 0,0 };
	isDead = false;
	ateFood = false;
}

void Snake::OverrideDirection(Vector2 newDirection)
{
	if (newDirection.x == -99)
	{
		switch (GetRandomValue(0, 2))
		{
			case 0:
			{
				newDirection = headVelocity; 
				break;
			}
			case 1:
			{
				newDirection.x = headVelocity.y;
				newDirection.y = headVelocity.x;
				break;
			}
			case 2:
			{
				newDirection.x = -headVelocity.y;
				newDirection.y = -headVelocity.x;
				break;
			}
		}
	}
	nextVelocity = newDirection;
}

void Snake::Update()
{
	// Velocity is in cells, so one step = 1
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

void Snake::Tick(const Map& map, Vector2 foodPosition)
{
	if (isDead)
		return;

	headVelocity = nextVelocity;
	ateFood = false;

	// Not moving yet (waiting for the first key press)
	if (headVelocity.x == 0 && headVelocity.y == 0)
		return;

	Vector2 newHead = Vector2Add(segments[0].position, headVelocity);

	if (!map.IsInBounds(newHead))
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

bool Snake::Occupies(Vector2 cell)
{
	for (int i = 0; i < (int)segments.size(); i++)
	{
		if (Vector2Equals(segments[i].position, cell))
			return true;
	}
	return false;
}

void Snake::Render(const Map& map)
{
	// Draw back to front so the head ends up on top
	for(int i = (int)segments.size() - 1; i >= 0; i--)
	{
		segments[i].Render(map);
	}
}
