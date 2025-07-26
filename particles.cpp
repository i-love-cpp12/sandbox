#include"particles.hpp"

Particle::Particle()
{
}

Rock_particle::Rock_particle(): Particle()
{
	color = getRandomColor();
}

Color Rock_particle::getRandomColor() const
{
	unsigned char color_num = GetRandomValue(28, 80);
	//std::cout << "color: " << (int)color_num << '\n';
	return Color{ color_num, color_num, color_num, 255};
}

my::Vector2<int> Rock_particle::getNewPosition(int x, int y, std::vector<std::vector<std::shared_ptr<Particle>>>& grid) const
{
	return {x, y};
}

Color Sand_particle::getRandomColor() const
{
	const unsigned char r = 232;
	const unsigned char g = GetRandomValue(170, 217);
	const unsigned char b = 53;
	return Color{ r, g, b ,255};
}

Sand_particle::Sand_particle(): Particle()
{
	color = getRandomColor();
}

my::Vector2<int> Sand_particle::getNewPosition(int x, int y, std::vector<std::vector<std::shared_ptr<Particle>>>& grid) const
{
	const int height = grid.size();
	if (!grid[y][x] || y + 1 >= height) return { x , y };
	const int width = grid[0].size();

	if (y + 1 >= height)
		return {x, y};

	if (!grid[y + 1][x])//if down blobk is nullptr
	{
		return{ x, y + 1 };
	}
	if (x + 1 < width && !grid[y + 1][x + 1] && x - 1 >= 0 && !grid[y + 1][x - 1])//if both left and right down block are empty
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
	
	if (x + 1 < width && !grid[y + 1][x + 1] && !grid[y][x + 1])//if left is nullptr
	{
		return { x + 1, y + 1 };
	}
	if (x - 1 >= 0 && !grid[y + 1][x - 1] && !grid[y][x - 1])//if right is nullptr
	{
		return { x - 1, y + 1 };
	}
	return { x, y };
}

