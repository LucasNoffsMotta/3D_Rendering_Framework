#include <vector>
#include <string>
#ifndef CLASS_H_TIME_HELPER
#define CLASS_H_TIME_HELPER


static class TimeHelper 
{
private:
	static float CurrentFrame;
	static float LastFrame;
public:
	static float dt;
	static float GetDeltaTime();
	static void Update();
	static void ShowFps();
	static void CountFrames(bool shouldCount, int& num);
	static float FPS;
	static std::vector<float>  FPSCounter;
	static std::string PrintFPS();
	static void UpdateFPS();
	static int averageFpsFrameCount;
};


#endif // !CLASS_H_TIME_HELPER
