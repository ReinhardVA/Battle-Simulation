#include "SimulationLayer.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <Core/Renderer/Renderer.h>
#include <Core/Application.h>
#include "SpatialGrid.h"
#include "ScopeTimer.h"

#define CELL_SIZE 100.0f

SimulationLayer::SimulationLayer() : grid(static_cast<float>(GetScreenSize().getX()), static_cast<float>(GetScreenSize().getY()), CELL_SIZE)
{
	Core::Vector2<uint32_t> screenSize = GetScreenSize();
	screenWidth = static_cast<float>(screenSize.getX());
	screenHeight = static_cast<float>(screenSize.getY());
	for (int i = 0; i < 10; ++i) {
		int team = (i < 5) ? 1 : 2;
		if (team == 1) {
			auto red = std::make_unique<Unit>(Core::Vector2<float>(0.0f, 0.0f), Core::Vector2<float>(10.0f, 10.0f), 100, team, 1, 10);
			redTeamUnits.push_back(red.get());
			allUnits.push_back(std::move(red));
		}
		else {
			auto blue = std::make_unique<Unit>(Core::Vector2<float>(0.0f, 0.0f), Core::Vector2<float>(10.0f, 10.0f), 100, team, 1, 10);
			blueTeamUnits.push_back(blue.get());
			allUnits.push_back(std::move(blue));
		}
	}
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
		auto nearbyUnits = grid.Query(unit->getPosition(), 200.0f);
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
		unit->setVelocity(closestEnemy ? (closestEnemy->getPosition() - unit->getPosition()).Normalized() * 50.0f : Core::Vector2<float>(10.0f, 10.0f));
		unit->setPosition(unit->getPosition() + unit->getVelocity() * deltaTime);
		if (closestDistance < 400.0f && closestEnemy) {
			closestEnemy->setHealth(closestEnemy->getHealth() - unit->getAttackDamage());
			if (closestEnemy->getHealth() <= 0) {
				grid.Remove(closestEnemy);
				closestEnemy->death();
			}
		}
		grid.Update(unit.get());
	}
}

void SimulationLayer::BruteForce(float deltaTime)
{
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
		unit->setVelocity(closestEnemy ? (closestEnemy->getPosition() - unit->getPosition()).Normalized() * 50.0f : Core::Vector2<float>(10.0f, 10.0f));
		unit->setPosition(unit->getPosition() + unit->getVelocity() * deltaTime);
		if (closestDistance < 20.0f) {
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
	float spacingY = 150.0f;
	float offsetX = 100.0f;
	int i = 0;
	int j = 0;
	for (auto& unit : allUnits) {
		if (unit->getTeam() == 1) {
			float xPos = screenWidth * 0.45f;
			float yPos = screenHeight * 0.2f;
			if (i < 3) {
				yPos += i * spacingY;
			}
			else {
				xPos += offsetX;
				yPos += spacingY * 0.5f + (i - 3) * spacingY;
			}
			unit->setPosition({ xPos, yPos });
			i++;
		}
		else {
			float xPos = screenWidth * 0.55f;
			float yPos = screenHeight * 0.2f;
			if (j < 3) {
				yPos += j * spacingY;
			}
			else {
				xPos -= offsetX;
				yPos += spacingY * 0.5f + (j - 3) * spacingY;
			}
			unit->setPosition({ xPos, yPos });
			j++;
		}
	}
}

