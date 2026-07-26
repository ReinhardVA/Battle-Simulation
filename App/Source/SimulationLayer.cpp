#include "SimulationLayer.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <Core/Renderer/Renderer.h>
#include <Core/Application.h>
#include "SpatialGrid.h"
#include "ScopeTimer.h"

#define CELL_SIZE 100.0f
#define MARGIN 100
#define GAP_BETWEEN_UNITS 25
#define GAP_BETWEEN_ARMIES 50

SimulationLayer::SimulationLayer() : grid(static_cast<float>(GetScreenSize().getX()), static_cast<float>(GetScreenSize().getY()), CELL_SIZE)
{
	Core::Vector2<uint32_t> screenSize = GetScreenSize();
	screenWidth = static_cast<float>(screenSize.getX());
	screenHeight = static_cast<float>(screenSize.getY());
	InitializeUnits();

	for (auto& unit : allUnits) {
		grid.Insert(unit.get());
	}
}

SimulationLayer::~SimulationLayer()
{
}

void SimulationLayer::OnUpdate(float deltaTime)
{
	//BruteForce(deltaTime);
	SpatialPartitioning(deltaTime);
	allUnits.erase(
		std::remove_if(
			allUnits.begin(),
			allUnits.end(),
			[](const std::unique_ptr<Unit>& unit) {
				return !unit->isAlive();
			}), allUnits.end()
	);
}

void SimulationLayer::SpatialPartitioning(float deltaTime)
{
	ScopeTimer timer("Spatial Partitioning");
	for (auto& unit : allUnits) {
		Unit* closestEnemy = nullptr;
		float closestDistance = std::numeric_limits<float>::max();
		grid.Query(unit->getPosition(), 100.0f, nearbyUnits);
		for (auto& otherUnit : nearbyUnits) {

			if (otherUnit == unit.get()) continue;

			if (!otherUnit->isAlive()) continue;

			if (unit->getTeam() != otherUnit->getTeam()) {
				float distance = (unit->getPosition() - otherUnit->getPosition()).LengthSquarred();
				if (distance < closestDistance) {
					closestDistance = distance;
					closestEnemy = otherUnit;
				}
			}
		}
		
		if (closestEnemy)
		{
			unit->setVelocity(
				(closestEnemy->getPosition() - unit->getPosition()).Normalized() * 50.0f);
		}
		else
		{
			if (unit->getTeam() == 1)
				unit->setVelocity({ 50.0f, 0.0f });   // sağa ilerle
			else
				unit->setVelocity({ -50.0f, 0.0f });  // sola ilerle
		}

		unit->setPosition(unit->getPosition() + unit->getVelocity() * deltaTime);
		if (closestDistance < 20.0f) {
			closestEnemy->setHealth(closestEnemy->getHealth() - unit->getAttackDamage());
			if (closestEnemy->getHealth() <= 0) {
				closestEnemy->death();
				grid.Remove(closestEnemy);
			}
		}

		grid.Update(unit.get());
	}
}

void SimulationLayer::BruteForce(float deltaTime)
{
	ScopeTimer timer("Brute Force");
	for (auto& unit : allUnits) {
		Unit* closestEnemy = nullptr;
		float closestDistance = std::numeric_limits<float>::max();
		for (auto& otherUnit : allUnits) {
			if (unit->getTeam() != otherUnit->getTeam()) {
				float distance = (unit->getPosition() - otherUnit->getPosition()).Length();
				if (distance < closestDistance) {
					closestDistance = distance;
					closestEnemy = otherUnit.get();
				}
			}
		}
		unit->setVelocity(closestEnemy ? (closestEnemy->getPosition() - unit->getPosition()).Normalized() * 50.0f : Core::Vector2<float>(0.0f, 0.0f));
		unit->setPosition(unit->getPosition() + unit->getVelocity() * deltaTime);
		if (closestDistance < 20.0f && closestEnemy) {
			closestEnemy->setHealth(closestEnemy->getHealth() - unit->getAttackDamage());
			if (closestEnemy->getHealth() <= 0) {
				closestEnemy->death();
			}
		}
	}
}

void SimulationLayer::OnRender()
{
	for (const auto& unit : allUnits) {
		sf::CircleShape shape(10.0f);
		shape.setFillColor(unit->getTeam() == 1 ? sf::Color::Red : sf::Color::Blue);
		shape.setPosition({ unit->getPosition().getX(), unit->	getPosition().getY() });
		Renderer::Draw(shape);
	}
	
}

void SimulationLayer::InitializeUnits()
{
	for (int i = 0; i < 1000; ++i) {
		int team = (i < 500) ? 1 : 2;
		if (team == 1) {
			auto red = std::make_unique<Unit>(Core::Vector2<float>(0.0f, 0.0f), Core::Vector2<float>(0.0f, 0.0f), 100, team, 1, 10);
			redTeamUnits.push_back(red.get());
			allUnits.push_back(std::move(red));
		}
		else {
			auto blue = std::make_unique<Unit>(Core::Vector2<float>(0.0f, 0.0f), Core::Vector2<float>(0.0f, 0.0f), 100, team, 1, 10);
			blueTeamUnits.push_back(blue.get());
			allUnits.push_back(std::move(blue));
		}
	}
	SpawnFormation(redTeamUnits, MARGIN, MARGIN, static_cast<int>(screenWidth) / 2 - 2 * MARGIN, screenHeight, true);
	// 200, 200, 440, 620
	SpawnFormation(blueTeamUnits,static_cast<int>(screenWidth) / 2 + 2 * MARGIN, MARGIN, static_cast<int>(screenWidth) / 2 - 2 * MARGIN, screenHeight, false);
	// 1040, 200, 440, 620
}

void SimulationLayer::SpawnFormation(std::vector<Unit*>& teamUnits, int startX, int startY, int formationWidth, float formationHeight, bool leftAligned)
{
	int unitCount = teamUnits.size(); // 250
	int rows = formationWidth / GAP_BETWEEN_UNITS; // 20
	rows = std::max(rows, 1);// 20
	int columns = std::ceil(unitCount / static_cast<float>(rows)); // 13

	float firstColumnX;
	if (leftAligned) {
		firstColumnX = MARGIN; // 150
	}
	else {
		float formationPixelWidth = (columns - 1) * GAP_BETWEEN_UNITS; // 300
		firstColumnX = (screenWidth - MARGIN) - formationPixelWidth; // 770
	} 

	for (int i = 0; i < unitCount; ++i) {
		int columnIndex = i / rows;
		int rowIndex = i % rows;
		float xPos = firstColumnX + columnIndex * GAP_BETWEEN_UNITS;
		float yPos = startY + rowIndex * GAP_BETWEEN_UNITS;
		teamUnits[i]->setPosition({ xPos, yPos });
	}
}


