#pragma once
#include <vector>
#include "Core/Layer.h"
#include "Unit.h"


class SimulationLayer : public Core::Layer{
private:
	std::vector<std::unique_ptr<Unit>> allUnits;
	std::vector<Unit*> redTeamUnits;
	std::vector<Unit*> blueTeamUnits;
	float screenWidth;
	float screenHeight;

public:
	SimulationLayer();
	virtual ~SimulationLayer();
	void OnUpdate(float deltaTime) override;
	void BruteForce(float deltaTime);
	void OnRender() override;
	void InitializeUnits();
};