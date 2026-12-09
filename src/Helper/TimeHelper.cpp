#include "TimeHelper.h"
#include <GLFW/glfw3.h>
#include <iostream>


float TimeHelper::CurrentFrame = 0.f;
float TimeHelper::LastFrame = 0.f;
float TimeHelper::dt = 0.f;
float TimeHelper::FPS;
std::vector<float> TimeHelper::FPSCounter;
int TimeHelper::averageFpsFrameCount = 0;


float TimeHelper::GetDeltaTime()
{
	return dt;
}

void TimeHelper::Update()
{
	CurrentFrame = glfwGetTime();
	dt = CurrentFrame - LastFrame;
	LastFrame = CurrentFrame;
	UpdateFPS();

}

void TimeHelper::ShowFps()
{
	std::cout << "FPS: " << FPS << std::endl;
}

void TimeHelper::CountFrames(bool shouldCount, int& num)
{
	if (shouldCount) num++;
}

std::string TimeHelper::PrintFPS()
{
	int fps = FPS;
	return std::to_string(fps);
}

void TimeHelper::UpdateFPS()
{
	FPSCounter.push_back(std::round(1 / dt));
	averageFpsFrameCount++;

	if (averageFpsFrameCount >= 100)
	{
		float total = 0.f;

		for (int i = 0; i < FPSCounter.size(); i++)
		{
			total += FPSCounter.at(i);
		}

		FPS = total / FPSCounter.size();

		FPSCounter = std::vector<float>();
		averageFpsFrameCount = 0;
	}
}

