#pragma once
#include "IEngineModule.h"
class DefineLoader : public IEngineModule
{
	std::unordered_map<uint64, std::wstring> _pendingKeys{};
	const ResourceStorage* _storage{ nullptr };
public:
	DefineLoader() = default;
	~DefineLoader() = default;

	virtual void OnEvent(Event& event) override;
};

