#include "Memory.h"

void Memory::Main()
{
	Start();
	InitWindow(500, 500, "Memory");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);
		Update();
		EndDrawing();
	}

	CloseWindow();
}

void Memory::Start() {}
void Memory::Update()
{


}