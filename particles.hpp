#pragma once

#include<raylib.h>
#include<vector>
#include"my.hpp"
#include<iostream>
#include<memory>

class Particle
{
	public:
		enum ParticleType
		{
			rock,
			water,
			sand
		};
		Particle(const ParticleType& type);
		virtual ~Particle() = default;
		using Grid = std::vector<std::vector<std::unique_ptr<Particle>>>;
		Color getColor() const { return color; }
		const ParticleType& getType() const { return type; }
		virtual my::Vector2<int> getNewPosition(int x, int y, const Grid& grid) const;
		protected:
		virtual Color getRandomColor() const = 0;
		static bool isEmpty(int x, int y, const Grid& grid);
		Color color;
	private:
		Particle::ParticleType type;
};

class Soil_particle : public Particle
{
	public:
		Soil_particle(const ParticleType& type);
		virtual ~Soil_particle() = default;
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