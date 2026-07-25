#pragma once
#include <vector>
#include "Core/Layer.h"
#include "Unit.h"
#include "SpatialGrid.h"
#include <Core/Application.h>


class SimulationLayer : public Core::Layer{
private:
	SpatialGrid grid;
	std::vector<std::unique_ptr<Unit>> allUnits;
	std::vector<Unit*> redTeamUnits;
	std::vector<Unit*> blueTeamUnits;
	std::vector<Unit*> nearbyUnits;
	float screenWidth;
	float screenHeight;

public:
	SimulationLayer();
	virtual ~SimulationLayer();
	void OnUpdate(float deltaTime) override;
	void SpatialPartitioning(float deltaTime);
	void BruteForce(float deltaTime);
	void OnRender() override;
	void InitializeUnits();
	void SpawnFormation(std::vector<Unit*>& teamUnits, int startX, int startY, int formationWidth, float formationHeight, bool leftAligned);
	static Core::Vector2<uint32_t> GetScreenSize() {
		return Core::Application::Get().GetWindow()->GetFrameBufferSize();
	}
};