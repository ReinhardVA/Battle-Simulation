#include "ScopeTimer.h"
#include <iostream>

ScopeTimer::ScopeTimer(const std::string& name) : timerName(name)
{
	startTime = std::chrono::high_resolution_clock::now();
}

ScopeTimer::~ScopeTimer()
{
	auto endTime = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();

	double ms = duration * 0.001;

	std::cout << timerName << "Frame Time: " << ms << " ms" << std::endl;
}
