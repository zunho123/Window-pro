#include "pch.h"

#include "Core/Event/EventDataImpl/WindowEventData.h"
#include "Core/Event/EventDataImpl/SoundEventData.h"

#include "Resource/ResourceStorage.h"
#include "Parse/Data/SceneData.h"

#include "Object/Data/ObjectCreator.h"
#include "Object/Data/ObjectBlueprintBuilder.h"

#include "Scene/World/World.h"

World::World()
{
}

World::~World()
{
}


void World::Init(const WorldContext& context)
{
	_resourceStorage = context.storage;
	_clientResolution = context.initViewportSize;
	_fontMap = context.fontTable;
}

void World::DispatchEvents()
{
	for (auto& event : _worldEvents)
	{
		const auto subscribers = event.subscribers();
		if (HasSubscriber(subscribers, EventSubscriber::World))
		{
			OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::PlayerSystem))
		{
			GetWorldSystem<PlayerSystem>().OnEvent(*this, event);
		}
	}
}

void World::Update(double frameTime, double deltaTime)
{	
	auto& playerSystem = GetWorldSystem<PlayerSystem>();
	auto& physicsSystem = GetWorldSystem<PhysicsSystem>();
	auto& uiSystem = GetWorldSystem<UISystem>();
	auto& collisionSystem = GetWorldSystem<CollisionSystem>();

	playerSystem.Update(*this, frameTime, _inputSnapshot);

	physicsSystem.PreUpdate(*this, frameTime);
	collisionSystem.Update(*this);
	physicsSystem.Update(*this, collisionSystem.TakePairs());

	playerSystem.PostUpdate(*this);

	uiSystem.Update(*this, _inputSnapshot);
	Camera2 camera = GetWorldSystem<CameraSystem>().Update(*this);
	GetWorldSystem<AnimationSystem>().Update(*this, frameTime, _resourceStorage);
	_renderCommandBuffer = GetWorldSystem<RenderSystem>().Update(*this, camera);

}

void World::RegisterResource(const std::wstring& key, ResourceHandle handle)
{
	auto [it, inserted] = _resourceMap.try_emplace(key, handle);
	if (!inserted)
	{
		// Key Duplicated!
		assert(inserted);
		return;
	}
}

void World::RegisterBlueprint(const std::wstring& blueprintKey, BlueprintDefinitionTable&& table)
{
	bool isDefaultGroup = blueprintKey == L"default";
	for(auto& [localKey, blueprintDef] : table)
	{
		std::wstring finalKey = (isDefaultGroup) ? localKey : blueprintKey + L"." + localKey;
		auto [it, inserted] = _blueprintDefinitions.try_emplace(
			finalKey,
			std::move(blueprintDef)
		);
		if (!inserted)
		{
			// Key Duplicated!
			assert(inserted && "Duplicated BlueprintDefinition key!");
			return;
		}
	}
}

void World::BuildFromSceneData(SceneData&& data)
{
	// Create Camera
	CreateMainCamera(std::move(data._mainCamera), *_clientResolution);

	// Build Blueprint from Definitions
	for (auto& [key, blueprintDef] : _blueprintDefinitions)
	{
		_blueprints.emplace(key, ObjectBlueprintBuilder::Build(_resourceStorage,_fontMap,std::move(blueprintDef)));
	}
	_blueprintDefinitions.clear();
	std::vector<std::wstring> deleteBlueprintKeys{};
	for (auto& [key, blueprint] : _blueprints)
	{
		if (blueprint.isDisposable)
		{
			CreateObject(EventData::ObjectCreate::FromBlueprint(key));
			deleteBlueprintKeys.push_back(key);
		}
	}

	for (const auto& key : deleteBlueprintKeys)
	{
		_blueprints.erase(key);
	}
}

void World::UpdateInputSnapshot(const InputSnapshot& snapshot)
{
	_inputSnapshot = snapshot;
}

void World::Run(double frameTime,double deltaTime)
{
	BeginFrame();
	FlushEvent();
	DispatchEvents();
	Update(frameTime, deltaTime);
	EndFrame();
}
void World::BeginFrame()
{
	ForEachActive<CollisionStateComponent>(
		[](ObjectID id, CollisionStateComponent& state)
		{
			state.BeginReadState();
		}
	);
}

void World::EndFrame()
{
	
}

void World::MergeWorldEvents(std::vector<Event>&& worldEvents)
{
	_pendingWorldEvents.reserve(_pendingWorldEvents.size() + worldEvents.size());
	_pendingWorldEvents.append_range(worldEvents | std::views::as_rvalue);
}

void World::MergeWorldEvent(Event&& worldEvent)
{
	_pendingWorldEvents.push_back(std::move(worldEvent));
}

std::vector<GDIRenderCommand> World::CollectRenderCommands()
{
	std::sort(_renderCommandBuffer.begin(), _renderCommandBuffer.end());
	std::vector<GDIRenderCommand> tmp;
	tmp.swap(_renderCommandBuffer);
	_renderCommandBuffer.clear();
	return tmp;
}

ResourceHandle World::FindFontHandle(const std::wstring& fontKey)
{
	auto it = _fontMap.find(fontKey);
	if (it == _fontMap.end())
		return ResourceHandle{};
	auto handleIt = _resourceMap.find(it->second);
	if (handleIt == _resourceMap.end())
		return ResourceHandle{};

	return handleIt->second;
}

ResourceHandle World::FindResourceHandle(const std::wstring& fontKey)
{
	auto handleIt = _resourceMap.find(fontKey);
	if (handleIt == _resourceMap.end())
		return ResourceHandle{};

	return handleIt->second;
}

void World::PushWorldEvent(Event event)
{
	_pendingWorldEvents.push_back(std::move(event));
}

void World::OnEvent(Event& event)
{
	const EventCode code = event.code();
	const EventAction action = event.action();
	switch (code)
	{
	case EventCode::WindowResolution:
	{
		if (action == EventAction::Notify || action == EventAction::Response)
		{
			const auto* windowResolution = event.FetchDesiredData<WindowEventData,
				EventData::WindowResolution>();
			if (!windowResolution) return;
			_clientResolution = windowResolution->_clientSize;
			// Also Update Camera
			ForEachActive<CameraComponent>(
				[&](ObjectID id, CameraComponent& camera)
				{
					camera.viewport = windowResolution->_clientSize;
				}
			);

			GetWorldSystem<UISystem>().UpdateResolution(*this, windowResolution->_clientSize);
		}
		break;
	}
	case EventCode::AddObject:
	{
		if (action == EventAction::Request)
		{
			auto* objectCreateData = event.FetchDesiredData<WorldEventData,
				EventData::ObjectCreate>();
			if (!objectCreateData) return;
			ObjectID id = AddObject(std::move(*objectCreateData));
		}
		break;
	}
	case EventCode::UpdateObject:
	{
		if (action == EventAction::Request)
		{
			auto* updateObjectData = event.FetchDesiredData<WorldEventData,
				EventData::ObjectUpdate>();
			if (!updateObjectData) return;
			UpdateObject(updateObjectData->id,
				std::move(updateObjectData->updateList));
		}
		break;
	}
	}
}

ObjectID World::AddObject(EventData::ObjectCreate&& data)
{
	if (!data.blueprintKey.has_value() && data.createParam.empty()) return ObjectID{};

	ObjectData::ComponentList params{};

	if (data.blueprintKey)
	{
		auto it = _blueprints.find(*data.blueprintKey);
		if (it == _blueprints.end())
		{
			return ObjectID{};
		}
		params = it->second.params;
	}

	params.append_range(data.createParam | std::views::as_rvalue);

	return ObjectCreator::CreateObject(*this, std::move(params));

}

ObjectID World::CreateObject(EventData::ObjectCreate&& data)
{
	return AddObject(std::move(data));
}

void World::UpdateObject
(
	ObjectID id,
	ObjectData::ComponentList&& data
)
{
	if (data.empty() || !_objectRegistry.Contains(id)) return;

	auto visitor = [&](auto&& payload)
	{
		using PayloadType = std::remove_cvref_t<decltype(payload)>;
		using Component = typename ComponentFromParam<PayloadType>::Type;

		if constexpr (requires(Component& c, PayloadType && data)
		{
				c.ApplyData(std::move(data));
		})
		{
			if(auto* component = TryGetComponent<Component>(id))
				component->ApplyData(std::move(payload));
		}
	};

	for (auto&& payload : data)
	{
		std::visit(visitor, std::move(payload));
	}
}

void World::CreateMainCamera
(
	ComponentDefinition::Camera&& mainCameraDef,
	const Vector2<LONG>& clientSize
)
{
	CreateObject(
		EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(std::move(mainCameraDef._pos))
		)
		.Add(
			ObjectData::Camera::Create()
			.Zoom(std::move(mainCameraDef._zoom))
			.Rotation(std::move(mainCameraDef._rotation))
			.ViewportSize(clientSize)
			.IsMain(mainCameraDef._isMain)
		)
	);
}

void World::PublishSoundEffectEvent(const std::wstring& soundKey)
{
	if (!_resourceStorage)
		return;

	auto handle = _resourceStorage->FindHandle(soundKey);

	if (!handle)
		return;

	PublishSystemEvent(Event::Create()
		.Subscribers(EventSubscriber::Sound)
		.Code(EventCode::Sound)
		.Action(EventAction::Request)
		.Data(SoundEventData{ EventData::SoundEffectRequest{*handle} })
		.Issue(EventSubscriber::World)
	);
}

void World::PublishMusicEvent(const std::wstring& soundKey, bool loop)
{
	if (!_resourceStorage)
		return;

	auto handle = _resourceStorage->FindHandle(soundKey);

	if (!handle)
		return;

	PublishSystemEvent(Event::Create()
		.Subscribers(EventSubscriber::Sound)
		.Code(EventCode::Sound)
		.Action(EventAction::Request)
		.Data(SoundEventData{ EventData::MusicRequest{*handle, loop} })
		.Issue(EventSubscriber::World)
	);
}



void World::FlushEvent()
{
	_worldEvents = std::move(_pendingWorldEvents);
	_pendingWorldEvents.clear();
}

