#pragma once
#include "IEngineModule.h"
class ResourceTableLoader : public IEngineModule
{
	std::unordered_map<uint64, std::wstring> _pendingKeys{};
public:
	ResourceTableLoader() = default;
	~ResourceTableLoader() = default;

	virtual void OnEvent(Event& event) override;
};

