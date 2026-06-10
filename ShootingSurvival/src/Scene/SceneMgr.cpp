#include "pch.h"
#include "IEngineModule.h"

#include "Core/Event/EventDataImpl/SceneEventData.h"
#include "Core/Event/EventDataImpl/WindowEventData.h"
#include "Core/Event/EventDataImpl/FileEventData.h"

#include "Parse/Config/Table.h"
#include "Parse/Config/SceneConfig.h"

#include "Parse/Loader/ResourceTableLoader.h"
#include "Parse/Loader/DefineLoader.h"

#include "Graphic/RenderCommand.h"
#include "Scene/SceneType.h"


#include "Scene/SceneBase.h"
#include "Scene/Collection/TitleScene.h"
#include "Scene/Collection/SelectScene.h"
#include "Scene/Collection/GameScene.h"
#include "Scene/Collection/TestScene.h"
#include "Scene/Collection/ResultScene.h"

#include "Scene/SceneMgr.h"

SceneMgr::SceneMgr()
	:
	IEngineModule(),
	scene{},
	_resourceTableLoader{std::make_unique<ResourceTableLoader>()},
	_defineLoader{std::make_unique<DefineLoader>()},
	_storage{nullptr},

	requestedScene{ SceneType::None },
	isLoading{ false }
{
}

SceneMgr::~SceneMgr()
{
}

void SceneMgr::Init
(
	const Vector2<LONG>& resolution,
	const SceneConfig& config, 
	const ResourceStorage* storage
)
{
	_initClientResolution = resolution;
	_sceneConfig = config;
	if (!storage)
	{
		assert(false && "Invalid Resource Storage!");
		return;
	}
	_storage = storage;
}

inline static bool ConcatScenePath(std::wstring& desiredPath, const
	std::optional<std::wstring>& configValue)
{
	if (!configValue) return false;
	desiredPath += *configValue;
	return true;
}
void SceneMgr::RequestSceneChange(SceneType type)
{
	// early return if the current scene is same with desired scene.
	if (isLoading
		|| type == SceneType::None
		|| (scene && scene->isSameScene(type)))
		return;
	// TODO : Absorb the Allocated Pool Data to the new Scene.
	_desiredFilePath.push_back(L"Data/Scene/");
	switch (type)
	{
	case SceneType::Title:
		if (!ConcatScenePath(_desiredFilePath.back(),
			_sceneConfig.Find(L"Scene.title")))
			return;
		break;
	case SceneType::Select:
		if (!ConcatScenePath(_desiredFilePath.back(),
			_sceneConfig.Find(L"Scene.select")))
			return;
		break;
	case SceneType::Game:
		if (!ConcatScenePath(_desiredFilePath.back(),
			_sceneConfig.Find(L"Scene.game")))
			return;
		break;
	case SceneType::Test:
		if (!ConcatScenePath(_desiredFilePath.back(),
			_sceneConfig.Find(L"Scene.test")))
			return;
		break;
	case SceneType::Result:
		if (!ConcatScenePath(_desiredFilePath.back(),
			_sceneConfig.Find(L"Scene.result")))
			return;
		break;
	}

	requestedScene = type;
	PublishSystemEvent(
		Event::Create()
		.Subscribers(EventSubscriber::FileMgr)
		.Action(EventAction::Request)
		.Code(EventCode::FileRead)
		.Data(FileEventData{
			EventData::FileReadRequest{_desiredFilePath.back()}
			})
		.Issue(EventSubscriber::SceneMgr)
	);
}

void SceneMgr::MoveSceneEvents(std::vector<Event>&& sceneEvents)
{
	if (!scene)
		return;

	for (auto& event : sceneEvents)
	{
		auto subscriber = event.subscribers();
		if (HasSubscriber(subscriber, EventSubscriber::Scene))
		{
			scene->OnEvent(event);
		}
		if (HasSubscriber(subscriber, EventSubscriber::ResourceTableLoader))
		{
			_resourceTableLoader->OnEvent(event);
		}
		if (HasSubscriber(subscriber, EventSubscriber::DefineLoader))
		{
			_defineLoader->OnEvent(event);
		}
	}
}

void SceneMgr::MoveWorldEvents(std::vector<Event>&& worldEvents)
{
	if (scene)
	{
		scene->DispatchWorldEvent(std::move(worldEvents));
	}
}

void SceneMgr::DispatchInputSnapshot(const InputSnapshot& snapshot)
{
	if (!scene || isLoading) return;
	scene->DispatchInputSnapshot(snapshot);
}
void SceneMgr::Update(double frameTime ,double deltaTime)
{
	if (!scene || isLoading) return;
	scene->Update(frameTime, deltaTime);
}

std::vector<GDIRenderCommand> SceneMgr::CollectRenderCommands()
{
	if (!scene) return std::vector<GDIRenderCommand>();
	return scene->CollectRenderCommands();
}

std::vector<Event> SceneMgr::TakeSystemEvents()
{
	std::vector<Event> tmp;
	tmp.reserve(_generatedEvents.size());
	tmp.append_range(_generatedEvents | std::views::as_rvalue);
	_generatedEvents.clear();

	if (scene)
	{
		auto sceneEvents = scene->CollectSystemEvents();
		tmp.reserve(tmp.size() + sceneEvents.size());
		tmp.append_range(sceneEvents | std::views::as_rvalue);
	}

	if (_resourceTableLoader)
	{
		auto loaderEvents = _resourceTableLoader->TakeSystemEvents();
		tmp.reserve(tmp.size() + loaderEvents.size());
		tmp.append_range(loaderEvents | std::views::as_rvalue);
	}

	if (_defineLoader)
	{
		auto loaderEvents = _defineLoader->TakeSystemEvents();
		tmp.reserve(tmp.size() + loaderEvents.size());
		tmp.append_range(loaderEvents | std::views::as_rvalue);
	}

	return tmp;
}

void SceneMgr::OnEvent(Event& event)
{
	auto action = event.action();

	switch (event.code())
	{
	case EventCode::FileRead:
	{
		if (action == EventAction::Response)
			CreateScene(event);
		break;
	}
	case EventCode::WindowResolution:
	{
		if (action == EventAction::Notify)
		{
			if (const auto* initWindowResolution = event.FetchDesiredData<
			WindowEventData, EventData::WindowResolution>())
			{
				_initClientResolution = initWindowResolution->_clientSize;
			}
		}
		break;
	}
	}
}

void SceneMgr::EnterScene()
{
	scene->Enter(_initClientResolution);
	isLoading = false;
}

void SceneMgr::CreateScene(Event& event)
{
	switch (requestedScene)
	{
	case SceneType::Title:
	{
		break;
	}
	case SceneType::Select:
	{
		break;
	}
	case SceneType::Game:
	{
		scene = std::make_unique<GameScene>();
		break;
	}
	case SceneType::Test:
	{
		scene = std::make_unique<TestScene>();
		break;
	}
	case SceneType::Result:
	{
		break;
	}
	}

	auto* sceneData = event.FetchDesiredData<FileEventData,
		EventData::FileReadResponse>();
	if (!sceneData->success || sceneData->bytes.empty())
	{
		isLoading = false;
		requestedScene = SceneType::None;
		return;
	}

	scene->BeginLoad(_storage, _initClientResolution ,std::move(sceneData->bytes));
	isLoading = true;
}

