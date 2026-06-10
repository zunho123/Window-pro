#pragma once
class Table;
struct EngineConfig
{
	// TimeMgr
	int maxFps;
	// WindowMgr
	Vector2<LONG> resolution;

	void Reset(const Table& table);

	EngineConfig();
	~EngineConfig() = default;
};