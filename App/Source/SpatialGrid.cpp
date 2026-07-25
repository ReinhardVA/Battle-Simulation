#include "SpatialGrid.h"
#include <vector>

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
	int cellX = static_cast<int>(unit->getPosition().getX() / cellSize);
	int cellY = static_cast<int>(unit->getPosition().getY() / cellSize);

	unit->cellX = cellX;
	unit->cellY = cellY;

	cells[cellY][cellX].addUnit(unit);
}

void SpatialGrid::Remove(Unit* unit)
{

	cells[unit->cellY][unit->cellX].units.erase(std::remove(cells[unit->cellY][unit->cellX].units.begin(), cells[unit->cellY][unit->cellX].units.end(), unit),
		cells[unit->cellY][unit->cellX].units.end());
}

void SpatialGrid::Update(Unit* unit)
{
	int newCellX = static_cast<int>(unit->getPosition().getX() / cellSize);
	int newCellY = static_cast<int>(unit->getPosition().getY() / cellSize);

	if (unit->cellX != newCellX || unit->cellY != newCellY) {
		Remove(unit);
		unit->cellX = newCellX;
		unit->cellY = newCellY;
		Insert(unit);
	}
	
}

void SpatialGrid::Query(const Core::Vector2<float>& position, float radius, std::vector<Unit*>& results)
{
	results.clear();
	int cellX = static_cast<int>(position.getX() / cellSize);
	int cellY = static_cast<int>(position.getY() / cellSize);
	int cellRadius = static_cast<int>(radius / cellSize);
	for (int y = -cellRadius; y <= cellRadius; ++y) {
		for (int x = -cellRadius; x <= cellRadius; ++x) {
			int queryCellX = cellX + x;
			int queryCellY = cellY + y;
			if (queryCellX < 0 || queryCellX >= columns || queryCellY < 0 || queryCellY >= rows) {
				continue;
			}
			Cell& cell = cells[queryCellY][queryCellX];
			for (Unit* unit : cell.units) {
				results.push_back(unit);
			}
		}
	}
}
	

