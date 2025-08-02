#pragma once

#include<raylib.h>
#include<vector>
#include"my.hpp"
#include<iostream>
#include<memory>
class Particle;
class GridAccess;
// using Grid = std::vector<std::vector<std::unique_ptr<Particle>>>;
bool isCellEmpty(int x, int y, const GridAccess& grid);

// class ParticlePhysicsPrperties
// {
// 	friend Particle;
// 		ParticlePhysicsPrperties();
// 		Particle::ParticleType type;
// 		size_t dencity;
// 		size_t speed;
// 		size_t burning_level;
// };

class Particle
{
	public:
		enum ParticleType
		{
			rock,
			water,
			sand
		};
		Particle(const ParticleType& type, size_t dencity);
		virtual ~Particle() = default;
		Color getColor() const { return color; }
		const ParticleType& getType() const { return type; }
		virtual my::Vector2<int> getNewPosition(int x, int y, const GridAccess& grid) const;
	protected:
		virtual Color getRandomColor() const = 0;
		Color color;
		size_t dencity;
	private:
		Particle::ParticleType type;
};

class Soil_particle : public Particle
{
	public:
		Soil_particle(const ParticleType& type);
		virtual ~Soil_particle() = default;
		virtual my::Vector2<int> getNewPosition(int x, int y, const GridAccess& grid) const override;
};

class Liquid_particle : public Particle
{
	public:
		Liquid_particle(const ParticleType& type);
		virtual ~Liquid_particle() = default;
		virtual my::Vector2<int> getNewPosition(int x, int y, const GridAccess& grid) const override;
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
class Water_particle : public Liquid_particle
{
	public:
		Water_particle();
	private:
		Color getRandomColor() const override;
};