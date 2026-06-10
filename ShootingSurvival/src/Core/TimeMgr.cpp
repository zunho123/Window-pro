#include "pch.h"
#include "IEngineModule.h"
#include "Core/TimeMgr.h"
TimeMgr::TimeMgr()
	:
	IEngineModule(),
	deltaTime{}, frameTime{},
	capturedFrameTime{},accumulatedFrameTime {},
	remainTime{},
	frameCount{}, frameTimer{},
	fps{},version {}
{
	QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER*>(&freqency));
	QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&oldCount));
}

void TimeMgr::Init(const int maxFPS)
{
	frameUpdateRatioTime = 1.0 / maxFPS;
}
void TimeMgr::Reset()
{
	uint64 currentCount;
	QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&currentCount));
	oldCount = (currentCount);

	accumulatedFrameTime = 0.f;
	deltaTime = 0.f;
	frameTime = 0.f;
	fps = 0;
}
void TimeMgr::UpdateTick()
{
	uint64 currentCount;
	QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&currentCount));

	// update deltaTime
	deltaTime = (currentCount - oldCount) / static_cast<double>(freqency);
	oldCount = currentCount;

	frameTime += deltaTime;
	accumulatedFrameTime += deltaTime;
}

bool TimeMgr::CanUpdateFrame()
{
	if (accumulatedFrameTime >= 1.f)
	{
		fps = frameTimer;
		frameTimer = 0;
		accumulatedFrameTime = 0.f;

	}
	if (frameTime >= frameUpdateRatioTime)
	{
		frameCount++;
		frameTimer++;
		capturedFrameTime = frameTime;
		frameTime = 0.f;
		return true;
	}
	remainTime = frameUpdateRatioTime - frameTime;
	return false;
}