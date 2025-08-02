#include "simulation.hpp"
GridAccess::GridAccess(size_t rows, size_t columns): rows(rows), columns(columns)
{
	grid.resize(rows);
	for(auto& row : grid) row.resize(columns);
}
bool GridAccess::in_bounds(int x, int y) const
{
	return x >= 0 && x < columns && y >= 0 && y < rows;
}
Particle *GridAccess::at(size_t x, size_t y) const
{
    if(!in_bounds(x, y)) return nullptr;
	return grid[y][x].get();
}
std::unique_ptr<Particle> GridAccess::take(size_t x, size_t y)
{
    if(!in_bounds(x, y)) return nullptr;
	return std::move(grid[y][x]);
}
void GridAccess::set_cell(int x, int y, std::unique_ptr<Particle> particle)
{
	if (in_bounds(x, y))
	{
		grid[y][x] = std::move(particle);
	}
}

void GridAccess::delete_cell(int x, int y)
{
	if (in_bounds(x, y) && grid[y][x])
	{
		//Particle* temp = grid[y][x];
		grid[y][x] = nullptr;
		//delete temp;
	}
}

Simulation::Simulation(int width, int height, int CELL_SIZE, int SPEED):
	gridAccess(height, width), CELL_SIZE(CELL_SIZE), SPEED(SPEED), selected_particle(ParticleType::rock)
{
	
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
		if (gridAccess.in_bounds(hovered_cell.x, hovered_cell.y))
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
			Particle* cell = gridAccess.at(hovered_cell.x, hovered_cell.y);
			if(
				gridAccess.in_bounds(hovered_cell.x, hovered_cell.y) &&
				!cell ||
				cell->getType() != particle->getType()
			)
			{
				gridAccess.set_cell(hovered_cell.x, hovered_cell.y, std::move(particle));
			}
		}
	}
	for (int row = gridAccess.rows - 2; row >= 0; row--)
	{
		for (int col = 0; col < gridAccess.columns; col++)
		{
			Particle* cell = gridAccess.at(col, row);
			if (cell)
			{
				my::Vector2<int> new_pos = cell->getNewPosition(col, row, gridAccess);

				if ((new_pos.x != col || new_pos.y != row) && gridAccess.in_bounds(new_pos.x, new_pos.y))
				{
					gridAccess.set_cell(new_pos.x, new_pos.y, std::move(gridAccess.take(col, row)));
				}
			}
		}
	}
}



void Simulation::draw() const
{
	for (size_t row = 0; row < gridAccess.rows; row++)
	{
		for (size_t col = 0; col < gridAccess.columns; col++)
		{
			Particle* cell = gridAccess.at(col, row);
			if (cell)
			{
				//std::cout << "drawed\n";
				//DrawRectangle(col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, CELL_SIZE, GRAY);
				DrawRectangle(col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, CELL_SIZE, cell->getColor());
			}
		}
	}
}

