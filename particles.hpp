#pragma once

#include<raylib.h>
#include<vector>
#include"my.hpp"
#include<iostream>
#include<memory>

class Particle
{
	public:
		Particle();
		Color get_color() const { return color; }
		virtual my::Vector2<int> getNewPosition(int x, int y, std::vector<std::vector<std::shared_ptr<Particle>>>& grid) const = 0;
	protected:
		virtual Color getRandomColor() const = 0;
		Color color;
};

class Rock_particle : public Particle
{
	public:
		Rock_particle();
		my::Vector2<int> getNewPosition(int x, int y, std::vector<std::vector<std::shared_ptr<Particle>>>& grid) const override;
	private:
		Color getRandomColor() const override;
};
class Sand_particle : public Particle
{
	public:
		Sand_particle();
		my::Vector2<int> getNewPosition(int x, int y, std::vector<std::vector<std::shared_ptr<Particle>>>& grid) const override;
	private:
		Color getRandomColor() const override;
};