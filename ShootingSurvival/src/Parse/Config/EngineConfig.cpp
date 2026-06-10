#include "pch.h"
#include "Parse/Config/Table.h"
#include "Parse/Config/EngineConfig.h"

EngineConfig::EngineConfig()
	:
	maxFps{ 60 },
	resolution{ 1600,900 }
{
}

void EngineConfig::Reset(const Table& table)
{
	maxFps = table.Convert<int>(L"Time.maxFPS").value_or(maxFps);
	resolution.x = table.Convert<LONG>(L"Window.width").value_or(resolution.x);
	resolution.y = table.Convert<LONG>(L"Window.height").value_or(resolution.y);
}