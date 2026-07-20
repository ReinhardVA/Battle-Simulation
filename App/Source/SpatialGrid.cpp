#include "SpatialGrid.h"

SpatialGrid::SpatialGrid(float worldWidth, float worldHeight, float cellSize) : cellSize(cellSize)
{
	columns = std::ceil(worldWidth / cellSize);
	rows = std::ceil(worldHeight / cellSize);

	for (int y = 0; y < rows; ++y) {
		std::vector<Cell> row;
		for (int x = 0; x < columns; ++x) {
			row.push_back(Cell{ x, y }); 
		}
		cells.push_back(row);
	}
}

void SpatialGrid::Insert(Unit* unit)
{
	float cellX = unit->getPosition().getX() / cellSize; // 2
	float cellY = unit->getPosition().getY() / cellSize; // 3

	cells[static_cast<int>(cellY)][static_cast<int>(cellX)].addUnit(unit);
}

void SpatialGrid::Remove(Unit* unit)
{
	int cellX = static_cast<int>(unit->getPosition().getX() / cellSize);
	int cellY = static_cast<int>(unit->getPosition().getY() / cellSize);

	cells[cellY][cellX].units.erase(std::remove(cells[cellY][cellX].units.begin(), cells[cellY][cellX].units.end(), unit), 
									cells[cellY][cellX].units.end());
}

void SpatialGrid::Update(Unit* unit)
{

}

std::vector<Unit*> SpatialGrid::Query(const Core::Vector2<float>& position, float radius)
{
	return std::vector<Unit*>();
}
