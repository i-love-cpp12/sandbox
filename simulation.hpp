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
			water,
			sand
		};
		// using end = Particle_num::sand;
		Simulation(int width, int heigth, int CELL_SIZE, int SPEED);
		Simulation(const Simulation&) = delete;
		Simulation& operator=(const Simulation&) = delete;
		void update();
		void draw() const;
		private:
		void set_cell(int x, int y, std::unique_ptr<Particle> particle);
		void delete_cell(int x, int y);
		bool in_bounds(int x, int y) const;
		const int rows, columns;
		const int CELL_SIZE;
		const int SPEED;
		Particle_num selected_particle;
		std::vector<std::vector<std::unique_ptr<Particle>>> grid;
};