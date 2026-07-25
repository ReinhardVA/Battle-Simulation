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

	std::vector<std::vector<Cell>> cells; // 8
	int columns, rows;
	float cellSize;

public:
	SpatialGrid(float worldWidth, float worldHeight, float cellSize);

	void Insert(Unit* unit);
	void Remove(Unit* unit);
	void Update(Unit* unit);

	void Query(const Core::Vector2<float>& position, float radius, std::vector<Unit*>& results);
};