#include<raylib.h>
#include"aplication.hpp"

int main()
{
	Aplication app(1000, 700, "sandbox", 120, 5);
	while (!WindowShouldClose())
	{
		app.update();
		app.draw();
	}
	return 0;
}