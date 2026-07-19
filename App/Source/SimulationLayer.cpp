#include "SimulationLayer.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <Core/Renderer/Renderer.h>
#include <Core/Application.h>

SimulationLayer::SimulationLayer()
{
	Core::Vector2<uint32_t> screenSize = Core::Application::Get().GetWindow()->GetFrameBufferSize();
	screenWidth = static_cast<float>(screenSize.getX());
	screenHeight = static_cast<float>(screenSize.getY());

	for (int i = 0; i < 5; ++i) {
		redTeamUnits.emplace_back(Core::Vector2<float>(100.0f + i * 30.0f, 100.0f), Core::Vector2<float>(0.0f, 0.0f), 100, 1, 1, 10);
		blueTeamUnits.emplace_back(Core::Vector2<float>(400.0f + i * 30.0f, 400.0f), Core::Vector2<float>(0.0f, 0.0f), 100, 2, 1, 10);
	}
}

SimulationLayer::~SimulationLayer()
{
}

void SimulationLayer::OnUpdate(float deltaTime)
{

}

void SimulationLayer::OnRender()
{
	float spacingY = 150.0f;
	float offsetX = 100.0f;
	int i = 0;
	for (const auto& unit : redTeamUnits) {
		sf::CircleShape shape(10.0f);
		shape.setFillColor(sf::Color::Red);
		float xPos = screenWidth * 0.2f;
		float yPos = screenHeight * 0.2f;
		if (i < 3) {
			yPos += i * spacingY;
		}
		else {
			xPos += offsetX;
			yPos += spacingY * 0.5f + (i - 3) * spacingY;
		}
		shape.setPosition({ xPos, yPos });
		Renderer::Draw(shape);
		i++;
	}
	i = 0;
	for (const auto& unit : blueTeamUnits) {
		sf::CircleShape shape(10.0f);
		shape.setFillColor(sf::Color::Blue);
		float xPos = screenWidth * 0.8f;
		float yPos = screenHeight * 0.2f;
		if (i < 3) {
			yPos += i * spacingY;
		}
		else {
			xPos -= offsetX;
			yPos += spacingY * 0.5f + (i - 3) * spacingY;
		}
		shape.setPosition({ xPos, yPos });
		Renderer::Draw(shape);
		i++;
	}
}

void SimulationLayer::CreateUnits()
{
	
}
