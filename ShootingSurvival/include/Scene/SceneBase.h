#pragma once
#include "Parse/Data/SceneData.h"
#include "Scene/World/World.h"
#include "Core/Event/EventDataImpl/LoadEventData.h"

enum class SceneType;
namespace Resource
{
	enum class Type;
}

namespace EventData
{
	struct ObjectCreate;
}
class SceneBase : public IEngineModule
{
	SceneType type;
	SceneData data;

	static inline uint64 _nextRequestID{ 0 };
	std::unordered_set<uint64> _pendingLoads;

	struct ResourceLoadState
	{
		uint32 requested{0};
		uint32 completed{0};
		uint32 failed{0};
	};
protected:
	std::unique_ptr<class World> world;
	ResourceLoadState state;
public:
	SceneBase();
	SceneBase(SceneType type);
	virtual ~SceneBase() = default;

	void DispatchInputSnapshot(const struct InputSnapshot& snapshot);
	virtual void Update(double frameTime, double deltaTime);

	bool isSameScene(SceneType Type) const;
	//
	void BeginLoad(const ResourceStorage* storage, const Vector2<LONG>& initClientSize, Bytes&& bytes);
	virtual void Enter(const Vector2<LONG>& initCameraSize);
	virtual void OnEvent(Event& event);
	void Exit() 
	{
		// Request Font Cache Clear
	};

	void DispatchWorldEvent(std::vector<Event>&& worldEvent);
	std::vector<Event> CollectSystemEvents();
	std::vector<GDIRenderCommand> CollectRenderCommands();
protected:
	ObjectID CreateObject(EventData::ObjectCreate&& data);

	ObjectID FindMainCamera();
	template <ComponentType Component>
	Component& GetComponent(ObjectID id)
	{
		return world->GetComponent<Component>(id);
	}
private:
	void CompleteLoad(uint64 requestID);
	void FailLoad(uint64 requestID);

	void OnLoadFailed(const EventData::LoadEventNotify& notification);
	void OnLoadSucceeded(EventData::LoadEventNotify& notification);

	void OnResourceTableLoaded(std::wstring_view packKey, const ResourceTable& table);
	void OnBlueprintTableLoaded(std::wstring_view key, BlueprintDefinitionTable&& table);
	void OnResourceLoaded(std::wstring_view key, ResourceHandle handle);

	void CheckAllLoadsCompleted();
	EventSubscriber FindLoadTarget(const LoadFormat& type);

	void RequestLoad
	(
		const std::wstring& key,
		const std::wstring& path,
		const LoadFormat& type
	);
};
