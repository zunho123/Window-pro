#include "pch.h"

#include "Core/Event/EventDataImpl/ResourceEventData.h"
#include "Resource/ResourceStorage.h"

ResourceStorage::ResourceStorage()
	: 
	_resources{},
	_freeHandles{},
	_handleMap{}
{
}

ResourceStorage::~ResourceStorage()
{
	_resources.clear();
}

void ResourceStorage::OnEvent(Event& event)
{
	auto action = event.action();
	switch (event.code())
	{
	case EventCode::Load:
	{
		if (action == EventAction::Response)
		{
			ResourceLoadResponse(event);
		}
		break;
	}
	}
}


void ResourceStorage::ResourceLoadResponse(Event& event)
{
	auto* eventData = event.FetchDesiredData<LoadEventData,
		EventData::LoadEventResponse>();
	if (!eventData)
	{
		assert(false && "Invalid Load Event!");
		return;
	}

	auto* payload = std::get_if<Resource::Payload>(&eventData->payload);
	if (eventData->result != LoadResult::Ok || !payload)
	{
		PublishSystemEvent(Event::Create()
			.Subscribers(eventData->root)
			.Code(EventCode::Load)
			.Action(EventAction::Notify)
			.Data(LoadEventData{
				EventData::LoadEventNotify
				{
					eventData->key,
					std::monostate{},
					eventData->result,
					eventData->hasMoreInBatch,
					eventData->requestID
				}
				})
			.Issue(EventSubscriber::ResourceStorage)
		);
	}
	else
	{
		ResourceLoadResult res = RegisterResource(eventData->key, std::move(*payload));
		PublishSystemEvent(Event::Create()
			.Subscribers(eventData->root)
			.Code(EventCode::Load)
			.Action(EventAction::Notify)
			.Data(LoadEventData{
				EventData::LoadEventNotify{
					eventData->key,
					res.handle,
					res.code,
					eventData->hasMoreInBatch,
					eventData->requestID
				}
				})
			.Issue(EventSubscriber::ResourceStorage)
		);
	}
}

ResourceStorage::ResourceLoadResult 
ResourceStorage::RegisterResource(const std::wstring& key,
	Resource::Payload&& payload)
{
	ResourceLoadResult res{};
	auto it = _handleMap.find(key);
	if (it != _handleMap.end())
	{
		res.handle = it->second;
		res.code = LoadResult::Duplicate;
		return res;
	}

	ResourceHandle handle{};
	if (!_freeHandles.empty())
	{
		handle = _freeHandles.back();
		_freeHandles.pop_back();
	}
	else
	{
		handle._value = ++_nextHandleID;
		handle._generation = 1;
	}

	_handleMap.try_emplace(key, handle);
	_resources.emplace(handle, std::move(payload));
	res.handle = handle;
	res.code = LoadResult::Ok;
	return res;
}

void ResourceStorage::UnregisterResource(const std::wstring& key)
{
	auto it = _handleMap.find(key);
	if (it == _handleMap.end()) return;

	ResourceHandle handle = it->second;
	_handleMap.erase(it);

	auto resourceIt = _resources.find(handle);
	if (resourceIt != _resources.end())
	{
		_resources.erase(handle);
	}

	++handle._generation;
	
	if (handle._generation == 0)
		handle._generation = 1;

	_freeHandles.push_back(handle);
}

std::optional<ResourceHandle> ResourceStorage::FindHandle(const std::wstring& key) const
{
	auto it = _handleMap.find(key);
	if (it == _handleMap.end())
		return std::nullopt;

	return it->second;
}

const Resource::Payload* ResourceStorage::FindPayload(ResourceHandle handle) const
{
	auto it = _resources.find(handle);
	if (it == _resources.end())
		return nullptr;

	return &it->second;
}
