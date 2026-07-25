#pragma once
#include <string>
#include <chrono>

class ScopeTimer
{
public:
	ScopeTimer(const std::string& name);
	~ScopeTimer();

private:
	std::string timerName;
	std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
};