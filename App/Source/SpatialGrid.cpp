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
	unit->cellX = std::ceil(unit->getPosition().getX() / cellSize);
	unit->cellY = std::ceil(unit->getPosition().getY() / cellSize);
	cells[unit->cellY][unit->cellX].addUnit(unit);
}

void SpatialGrid::Remove(Unit* unit)
{

	cells[unit->cellY][unit->cellX].units.erase(std::remove(cells[unit->cellY][unit->cellX].units.begin(), cells[unit->cellY][unit->cellX].units.end(), unit),
		cells[unit->cellY][unit->cellX].units.end());
}

void SpatialGrid::Update(Unit* unit)
{
	int newCellX = std::ceil(unit->getPosition().getX() / cellSize);
	int newCellY = std::ceil(unit->getPosition().getY() / cellSize);

	if (unit->cellX != newCellX || unit->cellY != newCellY) {
		Remove(unit);
		unit->cellX = newCellX;
		unit->cellY = newCellY;
		Insert(unit);
	}
	
}

std::vector<Unit*> SpatialGrid::Query(const Core::Vector2<float>& position, float radius)
{
	int cellX = static_cast<int>(position.getX() / cellSize);
	int cellY = static_cast<int>(position.getY() / cellSize);
	int cellRadius = static_cast<int>(std::ceil(radius / cellSize));
	std::vector<Unit*> units;
	for (int y = -cellRadius; y <= cellRadius; ++y) {
		for (int x = -cellRadius; x <= cellRadius; ++x) {
			int queryCellX = cellX + x;
			int queryCellY = cellY + y;
			if (queryCellX < 0 || queryCellX >= columns || queryCellY < 0 || queryCellY >= rows) {
				continue;
			}
			Cell& cell = cells[queryCellY][queryCellX];
			for (Unit* unit : cell.units) {
				float distance = (unit->getPosition() - position).Length();
				if (distance <= radius) { // distance <= 100
					units.push_back(unit);
				}
			}
		}
	}
	return units;
}
