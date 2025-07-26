#include "simulation.hpp"

Simulation::Simulation(int width, int height, int CELL_SIZE, int SPEED):
	rows(height / CELL_SIZE), columns(width / CELL_SIZE), CELL_SIZE(CELL_SIZE), SPEED(SPEED), selected_particle(Particle_num::rock)
{
	grid.resize(rows, std::vector<std::shared_ptr<Particle>>(columns, nullptr));

	//if (grid.size() != rows) std::cout << "err row\n";
	//if (grid[0].size() != columns) std::cout << "err col\n";
	//if (grid[0][1] != nullptr) std::cout << "not all nullptr\n";
}

Simulation::~Simulation()
{
	for (int row = 0; row < rows; row++)
	{
		for (int col = 0; col < columns; col++)
		{
			delete_cell(col, row);
		}
	}
}

void Simulation::update()
{
	my::Vector2<int> hovered_cell = { int(GetMouseX() / CELL_SIZE), int(GetMouseY() / CELL_SIZE) };
	if (IsKeyPressed(KEY_RIGHT)) selected_particle = static_cast<Particle_num>((int)selected_particle + 1);
	if (IsKeyPressed(KEY_LEFT)) selected_particle = static_cast<Particle_num>((int)selected_particle - 1);

	if (selected_particle > Particle_num::sand) selected_particle = Particle_num::sand;
	if (selected_particle < 0) selected_particle = static_cast<Particle_num>(0);

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		if (in_bounds(hovered_cell.x, hovered_cell.y))
		{
			std::shared_ptr<Particle> particle = nullptr;

			switch ((int)selected_particle)
			{
				case (int)Particle_num::sand:
					particle = std::make_shared<Sand_particle>();
				break;

				case (int)Particle_num::rock:
					particle = std::make_shared<Rock_particle>();
				break;
			}

			set_cell(hovered_cell.x, hovered_cell.y, particle);
			//std::cout << "placed at: x: "<<hovered_cell.x<<" y: "<<hovered_cell.y<< '\n';
		}
	}
	for (int row = rows - 2; row >= 0; row--)
	{
		for (int col = 0; col < columns; col++)
		{

			if (grid[row][col] != nullptr)
			{
				//Color color = grid[row][col]->get_color();
				//DrawCircle(0, 0, 50, color);
				my::Vector2<int> new_pos = grid[row][col]->getNewPosition(col, row, grid);

				if ((new_pos.x != col || new_pos.y != row) && in_bounds(new_pos.x, new_pos.y))
				{
					set_cell(new_pos.x, new_pos.y, grid[row][col]);
					delete_cell(col, row);
				}
			}
		}
	}
}

void Simulation::set_cell(int x, int y, std::shared_ptr<Particle> particle)
{
	if (in_bounds(x, y))
	{
		if (grid[y][x]) delete_cell(x, y);
		grid[y][x] = particle;
	}
	else
	{
		//delete particle;
		particle = nullptr;
	}
}

void Simulation::delete_cell(int x, int y)
{
	if (in_bounds(x, y) && grid[y][x] != nullptr)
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
				DrawRectangle(col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, CELL_SIZE, grid[row][col]->get_color());
			}
		}
	}
}

bool Simulation::in_bounds(int x, int y) const
{
	return x >= 0 && x < columns && y >= 0 && y < rows;
}
