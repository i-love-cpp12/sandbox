#pragma once

#include<raylib.h>
#include<vector>
#include"my.hpp"
#include<iostream>
#include<memory>

class Particle
{
	public:
		using Grid = std::vector<std::vector<std::unique_ptr<Particle>>>;
		Particle();
		Color get_color() const { return color; }
		virtual my::Vector2<int> getNewPosition(int x, int y, const Grid& grid) const;
	protected:
		virtual Color getRandomColor() const = 0;
		static bool isEmpty(size_t x, size_t y, const Grid& grid);
		Color color;
};

class Soil_particle : public Particle
{
	public:
		virtual my::Vector2<int> getNewPosition(int x, int y, const Grid& grid) const;
};

class Rock_particle : public Particle
{
	public:
		Rock_particle();
	private:
		Color getRandomColor() const override;
};

class Sand_particle : public Soil_particle
{
	public:
		Sand_particle();
	private:
		Color getRandomColor() const override;
};
class Water_particle : public Particle
{
	public:
		Water_particle();
		my::Vector2<int> getNewPosition(int x, int y, const Grid& grid) const override;
	private:
		Color getRandomColor() const override;
};