#pragma once
#include "IEngineModule.h"
#include "Resource/ResourceTypes.h"
#include "Core/Event/Event.h"
#include "Core/Event/EventDataImpl/LoadEventData.h"
class ResourceStorage : public IEngineModule
{
private:
	inline static uint64 _nextHandleID{ 0 };
	std::unordered_map<ResourceHandle, Resource::Payload> _resources;
	std::vector<ResourceHandle> _freeHandles;
	std::unordered_map<std::wstring, ResourceHandle> _handleMap;

public:
	ResourceStorage();
	~ResourceStorage();

	void Init();

	void OnEvent(Event& event) override;

	const Resource::Payload* FindPayload(ResourceHandle handle) const;
	std::optional<ResourceHandle> FindHandle(const std::wstring& key) const;
private:
	// This is temporary Buffer!
	// DO NOT EXTEND ITS LIFETIME
	struct ResourceLoadResult
	{
		ResourceHandle handle{};
		LoadResult code{};
	};
	void ResourceLoadResponse(Event& event);
	ResourceLoadResult RegisterResource(const std::wstring& key,
		Resource::Payload&& payload);
	void UnregisterResource(const std::wstring& key);

};
