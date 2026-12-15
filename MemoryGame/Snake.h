#pragma once
#include <raylib.h>
#include <vector>
#include "Segment.h"

class Snake
{
public:
	std::vector<Segment> segments;
	Vector2 headVelocity;             // cells moved per tick, e.g. {1,0} = right
	Vector2 nextVelocity;             // set by input, applied on the next Tick
	bool isDead = false;
	bool ateFood = false;             // set by Tick when the head lands on food

	Snake();

	void Reset(Vector2 startPosition);
	void Update();
	void Tick(const Map& map, Vector2 foodPosition);
	bool Occupies(Vector2 cell);
	void Render(const Map& map);
	void OverrideDirection(Vector2 newDirection = Vector2{-99,-99});

	const Vector2& GetHeadPosition()
	{
		return segments[0].position;
	}
};
