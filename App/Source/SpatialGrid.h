#pragma once
#include <vector>
#include "Unit.h"


struct Cell {
	int x, y;
	std::vector<Unit*> units;

	void addUnit(Unit* unit) {
		units.push_back(unit);
	}

	void clear() {
		units.clear();
	}
};
class SpatialGrid {

	std::vector<std::vector<Cell>> cells;
	int columns, rows;
	float cellSize;

public:
	SpatialGrid(float worldWidth, float worldHeight, float cellSize); // 12, 7, 100.0f

	void Insert(Unit* unit);
	void Remove(Unit* unit);
	void Update(Unit* unit);

	std::vector<Unit*> Query(const Core::Vector2<float>& position, float radius);
};