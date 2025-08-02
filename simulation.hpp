#pragma once
#include<vector>
#include"particles.hpp"
#include<raylib.h>
#include<iostream>
#include<memory>
class GridAccess
{
	public:
		GridAccess(size_t rows, size_t columns);
		void set_cell(int x, int y, std::unique_ptr<Particle> particle);
		void delete_cell(int x, int y);
		bool in_bounds(int x, int y) const;
		Particle* at(size_t x, size_t y) const;
		std::unique_ptr<Particle> take(size_t x, size_t y);
		const size_t rows, columns;
	private:
		std::vector<std::vector<std::unique_ptr<Particle>>> grid;
};
class Simulation
{
	public:
		using ParticleType = Particle::ParticleType;
		Simulation(int width, int heigth, int CELL_SIZE, int SPEED);
		Simulation(const Simulation&) = delete;
		Simulation& operator=(const Simulation&) = delete;
		void update();
		void draw() const;
	private:
		GridAccess gridAccess;
		const int CELL_SIZE;
		const int SPEED;
		ParticleType selected_particle;
};