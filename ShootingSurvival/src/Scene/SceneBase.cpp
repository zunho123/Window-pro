#include "pch.h"
#include "IEngineModule.h"

#include "Utils/Parsers/SceneParser.h"

#include "Core/Event/EventDataImpl/SceneEventData.h"
#include "Core/Event/EventDataImpl/ResourceEventData.h"
#include "Core/Event/EventDataImpl/FileEventData.h"
#include "Scene/World/World.h"
#include "Core/IO/InputMgr.h"

#include "Scene/SceneType.h"

#include "Scene/SceneBase.h"

SceneBase::SceneBase()
	: 
	SceneBase(SceneType::None)
{
}

SceneBase::SceneBase(SceneType type)
	:
	IEngineModule(),
	type{ type }, 
	world{}
{
}

void SceneBase::DispatchInputSnapshot(const InputSnapshot& snapshot)
{
	if (!world) return;
	world->UpdateInputSnapshot(snapshot);
}

void SceneBase::Update(double frameTime, double deltaTime)
{
	if (!world) return;
	world->Run(frameTime, deltaTime);
}


void SceneBase::DispatchWorldEvent(std::vector<Event>&& worldEvent)
{
	// TODO : move events to World after implementation
	if (!world) return;
	world->MergeWorldEvents(std::move(worldEvent));
}

std::vector<Event> SceneBase::CollectSystemEvents()
{
	std::vector<Event> tmp;
	tmp.reserve(_generatedEvents.size());
	tmp.append_range(_generatedEvents | std::views::as_rvalue);
	_generatedEvents.clear();
	if (world)
	{
		auto worldSystemEvents = world->TakeSystemEvents();
		tmp.reserve(tmp.size() + worldSystemEvents.size());
		tmp.append_range(worldSystemEvents | std::views::as_rvalue);
	}
	return tmp;
}

std::vector<GDIRenderCommand> SceneBase::CollectRenderCommands()
{
	std::vector<GDIRenderCommand> tmp{};
	if (world)
	{
		auto renderCommands = world->CollectRenderCommands();
		tmp.reserve(renderCommands.size());
		tmp.append_range(renderCommands | std::views::as_rvalue);
	}
	return tmp;
}

bool SceneBase::isSameScene(SceneType Type) const
{
	return type == Type;
}

void SceneBase::BeginLoad(const ResourceStorage* storage, const Vector2<LONG>& initClientSize, Bytes&& bytes)
{
	// Init Load State
	state = ResourceLoadState{};
	// Make World
	world = std::make_unique<World>();
	// Parse Required Additional Files
	data = Parser<ParseType::Scene>::Parse(std::move(bytes));

	// Init World
	world->Init(WorldContext{ storage, initClientSize, data._fontTable });

	// Request Additional Files
	for (const auto& [filePath, alias] : data._resourceTables)
	{	
		RequestLoad(
			alias,
			filePath,
			LoadType::ResourceTable
		);
	}

	for (const auto& [filePath, alias] : data._definitions)
	{
		RequestLoad(
			alias,
			filePath,
			LoadType::Definition
		);
	}

	// Enter Scene if requested file is 0.
	CheckAllLoadsCompleted();
}

void SceneBase::Enter(const Vector2<LONG>& initCameraSize)
{
	if (world)
	{
		world->BuildFromSceneData(std::move(data));
	}
}

void SceneBase::OnEvent(Event& event)
{
	const auto code = event.code();
	const auto action = event.action();
	switch (code)
	{
	case EventCode::Load:
	{
		if (action == EventAction::Notify)
		{
			auto* resourceLoadNotify = event.FetchDesiredData<LoadEventData,
				EventData::LoadEventNotify>();
			if (!resourceLoadNotify)
			{
				assert(false && "Invalid LoadNotifyPayload");
				break;
			}
			auto it = _pendingLoads.find(resourceLoadNotify->requestID);
			if (it == _pendingLoads.end())
			{
				assert(false && "Unknown or duplicated load notify requestID");
				break;
			}
			if (resourceLoadNotify->result != 
				LoadResult::Ok)
			{
				OnLoadFailed(*resourceLoadNotify);
				break;
			}
			OnLoadSucceeded(*resourceLoadNotify);

		}
		break;
	}
	}
}


void SceneBase::CompleteLoad(uint64 requestID)
{
	if (_pendingLoads.erase(requestID) == 0)
	{
		assert(false && "CompleteLoad called with unknown requestID");
		return;
	}

	++state.completed;
}

void SceneBase::FailLoad(uint64 requestID)
{
	if (_pendingLoads.erase(requestID) == 0)
	{
		assert(false && "FailLoad called with unknown requestID");
		return;
	}

	++state.failed;
}

void SceneBase::OnLoadFailed(const EventData::LoadEventNotify& notification)
{
	FailLoad(notification.requestID);
	CheckAllLoadsCompleted();
}

void SceneBase::OnLoadSucceeded(EventData::LoadEventNotify& notification)
{
	bool loadConfirmed{ true };

	auto visitor = [&](auto& payloadType)
	{
		using PayloadType = std::remove_cvref_t<decltype(payloadType)>;
		if constexpr (std::same_as<PayloadType, std::monostate>)
		{
			assert(false && "Load succeeded with empty payload");
			FailLoad(notification.requestID);
			loadConfirmed = false;
			return;
		}
		else if constexpr (std::same_as<PayloadType, ResourceTable>)
		{
			OnResourceTableLoaded(notification.key, payloadType);
		}
		else if constexpr (std::same_as<PayloadType, BlueprintDefinitionTable>)
		{
			OnBlueprintTableLoaded(notification.key, std::move(payloadType));
		}
		else if constexpr (std::same_as<PayloadType, ResourceHandle>)
		{
			OnResourceLoaded(notification.key, payloadType);
		}
	};
	std::visit(visitor, notification.payload);
	if(loadConfirmed && !notification.hasMoreInBatch)
	{
		CompleteLoad(notification.requestID);
	}
	CheckAllLoadsCompleted();
}

void SceneBase::OnResourceTableLoaded(std::wstring_view key, const ResourceTable& table)
{
	std::wstring fileAlias{ std::wstring{key} + L'.' };

	for (const auto& [localKey, path] : table._bitmaps)
	{
		RequestLoad(fileAlias + localKey, path, Resource::Type::Bitmap);
	}
	for (const auto& [localKey, path] : table._sounds)
	{
		RequestLoad(fileAlias + localKey, path, Resource::Type::Sound);
	}
	for (const auto& [localKey, path] : table._animations)
	{
		RequestLoad(fileAlias + localKey, path, Resource::Type::Animation);
	}
	for (const auto& [localKey, path] : table._fonts)
	{
		RequestLoad(fileAlias + localKey, path, Resource::Type::Font);
	}
}

void SceneBase::OnBlueprintTableLoaded(std::wstring_view key, BlueprintDefinitionTable&& table)
{
	world->RegisterBlueprint(std::wstring{ key }, std::move(table));
}

void SceneBase::OnResourceLoaded(std::wstring_view key, ResourceHandle handle)
{
	world->RegisterResource(std::wstring{ key }, handle);
}

void SceneBase::CheckAllLoadsCompleted()
{
	bool loadCompleted{ false };
	if (!loadCompleted && state.requested == state.completed + state.failed)
	{
		loadCompleted = true;

		PublishSystemEvent(Event::Create()
			.Subscribers(EventSubscriber::Game)
			.Code(EventCode::SceneLoaded)
			.Action(EventAction::Notify)
			.Data(SceneEventData{
				EventData::SceneLoadNotify{}
				})
			.Issue(EventSubscriber::Scene)
		);
	}
}

EventSubscriber SceneBase::FindLoadTarget
(
	const LoadFormat& type
)
{
	if (auto* resourceType = std::get_if<Resource::Type>(&type))
	{
		if (*resourceType == Resource::Type::None)
			return EventSubscriber::None;
		return EventSubscriber::ResourceLoader;
	}

	if (auto* loadType = std::get_if<LoadType>(&type))
	{
		switch (*loadType)
		{
		case LoadType::ResourceTable:
			return EventSubscriber::ResourceTableLoader;
		case LoadType::Definition:
			return EventSubscriber::DefineLoader;
		default:
			return EventSubscriber::None;
		}
	}

	return EventSubscriber::None;
}

void SceneBase::RequestLoad
(
	const std::wstring& key, 
	const std::wstring& path, 
	const LoadFormat& type
)
{
	EventSubscriber target = FindLoadTarget(type);
	if (target == EventSubscriber::None)
	{
		assert(false && "Invalid load target");
		state.failed++;
		CheckAllLoadsCompleted();
		return;
	}

	uint64 requestID = ++_nextRequestID;
	state.requested++;

	_pendingLoads.emplace(requestID);

	PublishSystemEvent(Event::Create()
		.Subscribers(target)
		.Code(EventCode::Load)
		.Action(EventAction::Request)
		.Data(LoadEventData{
			EventData::LoadEventRequest{
				key,
				path,
				type,
				EventSubscriber::Scene,
				requestID
			}
			}
		)
		.Issue(EventSubscriber::Scene)
	);
}

ObjectID SceneBase::CreateObject(
	EventData::ObjectCreate&& data
)

{
	if (!world) return ObjectID{};
	return world->CreateObject(std::move(data));
}

ObjectID SceneBase::FindMainCamera()
{
	if (!world) return ObjectID{};
	return world->FindMainCamera();
}
