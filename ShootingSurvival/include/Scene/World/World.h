# pragma once

#include "IEngineModule.h"

#include "Core/IO/InputSnapshot.h"
#include "Core/Event/EventDataImpl/World/WorldEventData.h"

#include "Parse/Data/SceneData.h"
#include "Graphic/RenderSpec.h"

#include "Scene/World/Camera2.h"
#include "Scene/World/ObjectRegistry.h"
#include "Object/Component/ComponentPools.h"

#include "Object/Data/BlueprintDefinition.h"
#include "Object/Data/ObjectBlueprint.h"

#include "Object/System/Systems.h"

template <typename Ty>
concept ComponentType =
std::same_as<std::remove_cvref_t<Ty>, Ty> &&
std::derived_from<Ty, ComponentBase>;

template <typename Ty>
concept SystemType =
std::same_as<std::remove_cvref_t<Ty>, Ty>&&
std::derived_from<Ty, SystemBase>;

using ComponentList = ObjectData::ComponentList;

struct WorldContext
{
	const ResourceStorage* storage{};
	Vector2<LONG> initViewportSize{};
	std::unordered_map<std::wstring, std::wstring> fontTable{};
};
class World : public IEngineModule
{
	friend class ObjectCreator;
	using CurrentRenderCommand = GDIRenderCommand;
	ObjectRegistry _objectRegistry{};

	ComponentPools _componentPools;
	// Systems
	using WorldSystems = std::tuple<
		PhysicsSystem,
		RenderSystem,
		CameraSystem,
		PlayerSystem,
		AnimationSystem,
		CollisionSystem,
		UISystem
	>;

	WorldSystems _worldSystems;

	// Event
	std::vector<Event> _worldEvents{};
	std::vector<Event> _pendingWorldEvents{};

	std::optional<InputSnapshot> _inputSnapshot{std::nullopt };
	std::optional<Vector2<LONG>> _clientResolution{ std::nullopt };

	// Util Functors
	
	// Render 
	ObjectID _mainCamera{};
	std::vector<CurrentRenderCommand> _renderCommandBuffer{};

	// Resources
	const class ResourceStorage* _resourceStorage{};
	std::unordered_map<std::wstring, ResourceHandle> _resourceMap{};
	std::unordered_map<std::wstring, std::wstring> _fontMap{};

	BlueprintDefinitionTable _blueprintDefinitions{};
	BlueprintTable _blueprints{};
public:
	World();
	~World();

	void Init(const WorldContext& context);
	void DispatchEvents();

	void RegisterResource(const std::wstring& key, ResourceHandle handle);
	void RegisterBlueprint(const std::wstring& blueprintKey, BlueprintDefinitionTable&& blueprint);

	void BuildFromSceneData(SceneData&& data);
	void UpdateInputSnapshot(const InputSnapshot& snapshot);
	void Run(double frameTime, double deltaTime);
	void BeginFrame();
	virtual void Update(double frameTime, double deltaTime);
	void EndFrame();

	void MergeWorldEvents(std::vector<Event>&&);
	void MergeWorldEvent(Event&& event);
	std::vector<GDIRenderCommand> CollectRenderCommands();

	ResourceHandle FindFontHandle(const std::wstring& fontKey);
	ResourceHandle FindResourceHandle(const std::wstring& fontKey);
	ObjectID FindPlayer()
	{
		ObjectID playerID{};

		ForEachActive<PlayerComponent>(
			[&](ObjectID id, PlayerComponent& player)
			{
				playerID = id;
			}
		);

		return playerID;
	}
private:

	// Helpers

	// Event Methods
	void PushWorldEvent(Event event);
	virtual void OnEvent(Event&) override;
	void FlushEvent();

	void BindCamera(ObjectID bindID)
	{
		bool bound = false;
		ObjectID cameraID = ObjectID{};
		// Find the unbound camera
		ForEachActive<CameraComponent>(
			[&](ObjectID id, CameraComponent& component)
			{
				if (bound) return;
				if (!component.followTarget)
				{
					component.followTarget = bindID;
					cameraID = id;
					bound = true;
				}
			}
		);
	}

private:
	ObjectID AddObject(EventData::ObjectCreate&& data);

	friend class SceneBase;
	//
	ObjectID CreateObject(EventData::ObjectCreate&& data);

	void UpdateObject(ObjectID id, ObjectData::ComponentList&& data);
	// Warn : CreateCamera & Current Camera system does not support
	// multiple camera instances.
	void CreateMainCamera(ComponentDefinition::Camera&& mainCameraDef, const Vector2<LONG>& clientSize);

	ObjectID FindMainCamera()
	{
		ObjectID mainCameraID{};
		ForEachActive<CameraComponent>(
			[&](ObjectID id, CameraComponent& camera) 
			{
				if (camera.isMain)
					mainCameraID = id;
			}
		);
		return mainCameraID;
	}
public:
	template <ComponentType MainComponent, ComponentType... Components, typename Fn>
		requires std::invocable<Fn&,ObjectID, MainComponent&, Components&...>
	void ForEachActive(Fn&& function)
	{
		auto& mainComponentPool = GetComponentPool<MainComponent>();
		mainComponentPool.ForEachActive(
			[&](ObjectID id, MainComponent& mainComponent)
			{
				if constexpr (sizeof...(Components) == 0)
				{
					std::invoke(function, id, mainComponent);
				}
				else
				{
					if ((HasComponent<Components>(id) && ...))
					{
						std::invoke(function,
							id,
							mainComponent,
							GetComponent<Components>(id)...
						);
					}
				}
			}
		);
	}

	template <ComponentType Component>
	const Component* TryGetComponent(ObjectID id) const
	{
		return GetComponentPool<Component>().Find(id);
	}

	template <ComponentType Component>
	const Component& GetComponent(ObjectID id) const
	{
		auto* component = TryGetComponent<Component>(id);
		// TODO : Make Assert Debugger
		assert(component);
		return *component;
	}

	template <ComponentType Component>
	Component& GetComponent(ObjectID id)
	{
		return const_cast<Component&>(
			static_cast<const World&>(*this).GetComponent<Component>(id));
	}

	template <ComponentType Component>
	Component* TryGetComponent(ObjectID id)
	{
		return const_cast<Component*>(
			static_cast<const World&>(*this).GetComponentPool<Component>().Find(id));
	}

	template <ComponentType Component>
	bool HasComponent(ObjectID id)
	{
		return TryGetComponent<Component>(id) != nullptr;
	}


	template <ComponentType Component>
	uint64 GetActiveComponentCount() const
	{
		return GetComponentPool<Component>().ActiveCount();
	}

	void PublishSoundEffectEvent(const std::wstring& soundKey);

	void PublishMusicEvent(const std::wstring& soundKey, bool loop = true);
private:
	template <ComponentType Component>
	const auto& GetComponentPool() const
	{
		return std::get<ComponentPool<Component>>(_componentPools);
	}
	template <ComponentType Component>
	auto& GetComponentPool()
	{
		return const_cast<ComponentPool<Component>&>(
			static_cast<const World&>(*this).GetComponentPool<Component>()
		);
	}

	template <SystemType System>
	auto& GetWorldSystem()
	{
		return std::get<System>(_worldSystems);
	}
};
