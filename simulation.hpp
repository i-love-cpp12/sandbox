#pragma once
#include<vector>
#include"particles.hpp"
#include<raylib.h>
#include<iostream>
#include<memory>
class Simulation
{
	public:
		enum Particle_num
		{
			rock,
			sand
		};
		Simulation(int width, int heigth, int CELL_SIZE, int SPEED);
		~Simulation();
		void update();
		void set_cell(int x, int y, std::shared_ptr<Particle> particle);
		void delete_cell(int x, int y);
		void draw() const;
	private:
		bool in_bounds(int x, int y) const;
		const int rows, columns;
		const int CELL_SIZE;
		const int SPEED;
		Particle_num selected_particle;
		std::vector<std::vector<std::shared_ptr<Particle>>> grid;
};