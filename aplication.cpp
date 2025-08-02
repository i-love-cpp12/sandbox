#include "aplication.hpp"

Aplication::Aplication(int width, int height, const char* title, int CELL_SIZE):
	window{ width, height }, CELL_SIZE(CELL_SIZE), simulation(width, height, CELL_SIZE, 5)
{
	InitWindow(window.width, window.height, title);
	SetTargetFPS(120);
}

Aplication::~Aplication()
{
	CloseWindow();
}

void Aplication::draw() const
{
	BeginDrawing();
		ClearBackground(WHITE);
		simulation.draw();
		DrawFPS(10, 10);
	EndDrawing();
}

void Aplication::update()
{
	simulation.update();
}
