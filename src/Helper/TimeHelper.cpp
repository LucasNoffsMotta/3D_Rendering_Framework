#include "TimeHelper.h"
#include <GLFW/glfw3.h>
#include <iostream>

float TimeHelper::CurrentFrame = 0.f;
float TimeHelper::LastFrame = 0.f;
float TimeHelper::dt = 0.f;
float TimeHelper::FPS;


float TimeHelper::GetDeltaTime()
{
	return dt;
}

void TimeHelper::Update()
{
	CurrentFrame = glfwGetTime();
	dt = CurrentFrame - LastFrame;
	LastFrame = CurrentFrame;
}

void TimeHelper::ShowFps()
{
	FPS = std::round(1 / dt);
	std::cout << "FPS: " << FPS << std::endl;
}

void TimeHelper::CountFrames(bool shouldCount, int& num)
{
	if (shouldCount) num++;
}

