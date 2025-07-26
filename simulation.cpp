#include "simulation.hpp"

Simulation::Simulation(int width, int height, int CELL_SIZE, int SPEED):
	rows(height / CELL_SIZE), columns(width / CELL_SIZE), CELL_SIZE(CELL_SIZE), SPEED(SPEED), selected_particle(ParticleType::rock)
{
	grid.resize(rows);
	for(auto& row : grid) row.resize(columns);

	//if (grid.size() != rows) std::cout << "err row\n";
	//if (grid[0].size() != columns) std::cout << "err col\n";
	//if (grid[0][1] != nullptr) std::cout << "not all nullptr\n";
}

void Simulation::update()
{
	my::Vector2<int> hovered_cell = { int(GetMouseX() / CELL_SIZE), int(GetMouseY() / CELL_SIZE) };
	if (IsKeyPressed(KEY_RIGHT)) selected_particle = static_cast<ParticleType>(selected_particle + 1);
	if (IsKeyPressed(KEY_LEFT)) selected_particle = static_cast<ParticleType>(selected_particle - 1);

	if (selected_particle > ParticleType::sand) selected_particle = ParticleType::sand;
	if (selected_particle < 0) selected_particle = static_cast<ParticleType>(0);

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		if (in_bounds(hovered_cell.x, hovered_cell.y))
		{
			std::unique_ptr<Particle> particle;
			switch (selected_particle)
			{
				case ParticleType::rock:
					particle = std::make_unique<Rock_particle>();
				break;

				case ParticleType::water:
					particle = std::make_unique<Water_particle>();
				break;
				
				case ParticleType::sand:
					particle = std::make_unique<Sand_particle>();
				break;
			}
			if(
				in_bounds(hovered_cell.x, hovered_cell.y) &&
				!grid[hovered_cell.y][hovered_cell.x] ||
				grid[hovered_cell.y][hovered_cell.x]->getType() != particle->getType()
			)
			{
				set_cell(hovered_cell.x, hovered_cell.y, std::move(particle));
			}
		}
	}
	for (int row = rows - 2; row >= 0; row--)
	{
		for (int col = 0; col < columns; col++)
		{

			if (grid[row][col] != nullptr)
			{
				my::Vector2<int> new_pos = grid[row][col]->getNewPosition(col, row, grid);

				if ((new_pos.x != col || new_pos.y != row) && in_bounds(new_pos.x, new_pos.y))
				{
					set_cell(new_pos.x, new_pos.y, std::move(grid[row][col]));
				}
			}
		}
	}
}

void Simulation::set_cell(int x, int y, std::unique_ptr<Particle> particle)
{
	if (in_bounds(x, y))
	{
		grid[y][x] = std::move(particle);
	}
}

void Simulation::delete_cell(int x, int y)
{
	if (in_bounds(x, y) && grid[y][x])
	{
		//Particle* temp = grid[y][x];
		grid[y][x] = nullptr;
		//delete temp;
	}
}

void Simulation::draw() const
{
	for (int row = 0; row < rows; row++)
	{
		for (int col = 0; col < columns; col++)
		{
			if (grid[row][col])
			{
				//std::cout << "drawed\n";
				//DrawRectangle(col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, CELL_SIZE, GRAY);
				DrawRectangle(col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, CELL_SIZE, grid[row][col]->getColor());
			}
		}
	}
}

bool Simulation::in_bounds(int x, int y) const
{
	return x >= 0 && x < columns && y >= 0 && y < rows;
}
