#pragma once
class TimeMgr : public IEngineModule
{
	uint64 oldCount, freqency;
	double deltaTime, frameTime;
	double capturedFrameTime, accumulatedFrameTime;
	double remainTime;
	// how many frames are elapsed since the game is on

	uint64 frameCount;
	uint64 frameTimer;
	uint64 fps;
	// game frame's version since the count is overflowed
	uint64 version;

	double frameUpdateRatioTime{};

public:
	// default constructor
	TimeMgr();
	~TimeMgr() = default;

	TimeMgr(const TimeMgr&) = delete;
	TimeMgr& operator= (const TimeMgr&) = delete;

	TimeMgr(TimeMgr&&) = default;
	TimeMgr& operator= (TimeMgr&&) = default;

	void Init(const int);
	void Reset();
	void UpdateTick();
	bool CanUpdateFrame();

	double DeltaTime() const { return deltaTime; }
	double FrameTime() const { return capturedFrameTime; }
	double SimulatedFrameTime() const { return std::min(capturedFrameTime, frameUpdateRatioTime); }
	double AccumulatedFrameTime() const { return accumulatedFrameTime; }
	double RemainTime() const { return remainTime; }
	uint64 Fps() const { return fps; }

};
