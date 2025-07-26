#pragma once
#include"my.hpp"
#include"simulation.hpp"
class Aplication
{
	public:
		Aplication(int width, int height, const char* title, int FPS, int CELL_SIZE);
		~Aplication();
		void draw() const;
		void update();
	private:
		my::Dimensions<int> window;
		const int CELL_SIZE;
		Simulation simulation;
};