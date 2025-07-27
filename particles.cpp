#include"particles.hpp"

bool isCellEmpty(int x, int y, const Grid& grid)
{
	return x >= 0 && x < grid[0].size() && y >= 0 && y < grid.size() && !grid[y][x];
}

Particle::Particle(const ParticleType &type, size_t dencity): type(type), dencity(dencity)
{
}

my::Vector2<int> Particle::getNewPosition(int x, int y, const Grid &grid) const
{
	return {x, y};
}

Soil_particle::Soil_particle(const ParticleType &type): Particle(type, 50)
{
}

my::Vector2<int> Soil_particle::getNewPosition(int x, int y, const Grid &grid) const
{
	const int height = grid.size();
	const int width = grid[0].size();
	if (y >= height - 1) return { x , height - 1 };

	if (isCellEmpty(x, y + 1, grid))//if down block is nullptr
	{
		return{ x, y + 1 };
	}
	if (isCellEmpty(x + 1, y, grid) && isCellEmpty(x - 1, y, grid) && isCellEmpty(x + 1, y + 1, grid) && isCellEmpty(x - 1, y + 1, grid))
		//if both left and right down block are empty
	{
		if (GetRandomValue(0, 1))//random choose one
		{
			return { x + 1, y + 1 };
		}
		else
		{
			return { x - 1, y + 1 };
		}
	}
	
	if (isCellEmpty(x + 1, y, grid) && isCellEmpty(x + 1, y + 1, grid))//if right is nullptr
	{
		return { x + 1, y + 1 };
	}
	if (isCellEmpty(x - 1, y, grid) && isCellEmpty(x - 1, y + 1, grid))//if left is nullptr
	{
		return { x - 1, y + 1 };
	}
	return { x, y };
}

Liquid_particle::Liquid_particle(const ParticleType &type): Particle(type, 20)
{
}

my::Vector2<int> Liquid_particle::getNewPosition(int x, int y, const Grid &grid) const
{
    const int height = grid.size();
	const int width = grid[0].size();
	if (y >= height - 1) return { x , height - 1 };

	if (isCellEmpty(x, y + 1, grid))//if down block is nullptr
	{
		return{ x, y + 1 };
	}
	if (isCellEmpty(x + 1, y, grid) && isCellEmpty(x - 1, y, grid))
		//if both left and right blocks are empty
	{
		if (GetRandomValue(0, 1))//random choose one
		{
			return { x + 1, y };
		}
		else
		{
			return { x - 1, y };
		}
	}
	
	if (isCellEmpty(x + 1, y, grid))//if right is nullptr
	{
		return { x + 1, y };
	}
	if (isCellEmpty(x - 1, y, grid))//if left is nullptr
	{
		return { x - 1, y };
	}
	return { x, y };
}

Rock_particle::Rock_particle(): Particle(rock, 80)
{
	color = getRandomColor();
}

Color Rock_particle::getRandomColor() const
{
	unsigned char color_num = GetRandomValue(28, 80);
	//std::cout << "color: " << (int)color_num << '\n';
	return Color{ color_num, color_num, color_num, 255};
}

Color Sand_particle::getRandomColor() const
{
	const unsigned char r = 232;
	const unsigned char g = GetRandomValue(170, 217);
	const unsigned char b = 53;
	return Color{ r, g, b ,255};
}

Sand_particle::Sand_particle(): Soil_particle(sand)
{
	color = getRandomColor();
}

Water_particle::Water_particle(): Liquid_particle(water)
{
	color = getRandomColor();
}

Color Water_particle::getRandomColor() const
{
    const unsigned char r = 10;
	const unsigned char g = GetRandomValue(20, 100);
	const unsigned char b = 232;
	return Color{ r, g, b ,255};
}
