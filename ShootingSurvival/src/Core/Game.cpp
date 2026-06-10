#include "pch.h"
#include "Utils/Parsers/ConfigParser.h"

// Basic Configs
#include "Parse/Config/Table.h"
// Game Loop Components
#include "Core/Game.h"
#include "Core/IO/MiniIO.h"
#include "Core/TimeMgr.h"
#include "Core/Event/EventBus.h"
#include "Core/WindowMgr.h"
#include "Core/IO/FileMgr.h"
#include "Core/IO/InputMgr.h"
#include "Parse/Loader/ResourceLoader.h"
#include "Resource/ResourceStorage.h"
#include "Scene/SceneMgr.h"
#include "Graphic/Graphic.h"
#include "Sound/Sound.h"

// EventData
#include "Core/Event/EventDataImpl/FileEventData.h"
#include "Core/Event/EventDataImpl/WindowEventData.h"
// 
#include "Scene/SceneType.h"
#include "Graphic/API/GDIRenderCommand.h"
Game::Game()
	:
	IEngineModule(),

	_timeMgr{},
	_eventBus{},
	_windowMgr{},
	_fileMgr{},
	_inputMgr{},
	_resourceLoader{},
	_resourceStorage{},
	_sceneMgr{},
	_graphic{},
	_sound{},

	// Data
	_engineConfig{}
{

}

Game::~Game()
{
	timeEndPeriod(1);
	CoUninitialize();
}

bool Game::Init(HINSTANCE hInstance)
{
	// Initialize to Use COM Object
	HRESULT hr;
	hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	if (FAILED(hr))
	{
		return false;
	}

	// Check if the runtime environment is x64 Environment
	std::array<int, 4> cpui{};
	std::vector<std::array<int, 4>> data{};
	__cpuid(cpui.data(), 0);
	int nIds = cpui[0];

	for (int i = 0; i <= nIds; ++i)
	{
		__cpuidex(cpui.data(), i, 0);
		data.push_back(cpui);
	}

	std::bitset<32> f_1_ECX{};
	std::bitset<32> f_7_EBX{};
	if (nIds >= 1)
	{
		f_1_ECX = data[1][2];
	}
	if (nIds >= 7)
	{
		f_7_EBX = data[7][1];
	}

	bool AVXSupport = f_1_ECX[27] && f_1_ECX[28] && f_7_EBX[5];
	if (!AVXSupport)
	{
		MessageBoxW(NULL, L"Game requires AVX2 Support!", L"Error", MB_ICONERROR);
		return false;
	}

	timeBeginPeriod(1);

	// Read Config data from the file
	_engineConfig.Reset((ConfigParser::Parse(MiniIO::ReadAllString(L"Data/Configs/Engine.config"))));
	// Apply Data to Components
	_timeMgr = std::make_unique<TimeMgr>();
	_timeMgr->Init(_engineConfig.maxFps);

	_eventBus = std::make_unique<EventBus>();

	_windowMgr = std::make_unique<WindowMgr>();
	_windowMgr->Init(_engineConfig.resolution);
	_windowMgr->CreateGameWindow(hInstance);

	_fileMgr = std::make_unique<FileMgr>();
	_inputMgr = std::make_unique<InputMgr>(_windowMgr->InjectHwnd());

	_resourceLoader = std::make_unique<ResourceLoader>();

	_resourceStorage = std::make_unique<ResourceStorage>();
	_sceneMgr = std::make_unique<SceneMgr>();
	_sceneMgr->Init(_engineConfig.resolution,
		ConfigParser::Parse(MiniIO::ReadAllString(L"Data/Configs/Scene.config")), _resourceStorage.get());

	_graphic = std::make_unique<Graphic>(_windowMgr->InjectHwnd());
	_graphic->Init(_resourceStorage.get());
	_sound = std::make_unique<Sound>();
	_sound->Init(_resourceStorage.get());
	_resourceLoader->Init(_sound->InjectSystem());

	return true;
}

void Game::Run()
{
	_sceneMgr->RequestSceneChange(SceneType::Game);
	while (true)
	{
		if (!_windowMgr->ProcessWindowEvent())
		{
			break;
		}

		if (_windowMgr->FocusJustLost())
		{
			_inputMgr->Clear();
			_sceneMgr->DispatchInputSnapshot(_inputMgr->TakeSnapshot());
		}

		if (_windowMgr->FocusJustGained())
		{
			_timeMgr->Reset();
			_inputMgr->Clear();
			_sceneMgr->DispatchInputSnapshot(_inputMgr->TakeSnapshot());
		}
		// Updates Tick before the game update.
			
		if(_windowMgr->IsWindowFocused())
		{
			_timeMgr->UpdateTick();
			if (_timeMgr->CanUpdateFrame())
			{
				_eventBus->FlushEvent();
				DispatchEvents();
				Update();
				Render();
			}
			else
			{
				double remain = _timeMgr->RemainTime();
				if (remain > 0.006)
				{
					DWORD sleepMs = static_cast<DWORD>(remain * 1000.f) - 1;
					if (sleepMs > 0)
						Sleep(sleepMs);
				}
				else
				{
					_mm_pause();
				}
			}
		}
		else
		{
			Sleep(10);
		}

		_windowMgr->CommitFocusChange();
	}
}

void Game::DispatchEvents()
{
	// O(N) - N : Total Events in the current event vector

	// Move ownership to World from the EventBus.
	// Premise: all current events are consumed inside this single loop.

	std::vector<Event> sceneEventBuffer;
	std::vector<Event> worldEventBuffer;
	// extend lifetime of temporary events from the EventBus.
	auto events = _eventBus->Events();
	worldEventBuffer.reserve(events.size());
	for (auto& event : events)
	{
		auto subscribers = event.subscribers();
		// hell of mask chain wooh
		if (HasSubscriber(subscribers, EventSubscriber::Game))
		{
			OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::WindowMgr))
		{
			_windowMgr->OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::FileMgr))
		{
			_fileMgr->OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::ResourceLoader))
		{
			_resourceLoader->OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::ResourceStorage))
		{
			_resourceStorage->OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::Graphic))
		{
			_graphic->OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::SceneMgr))
		{
			_sceneMgr->OnEvent(event);
		}
		if (HasSubscriber(subscribers, EventSubscriber::Sound))
		{
			_sound->OnEvent(event);
		}

		// move-only ownership routing
		const bool toScene = HasSubscriber(subscribers, EventMask::Scene);
		const bool toWorld = HasSubscriber(subscribers, EventMask::World);

		if (toScene && toWorld)
		{
			assert(false && "Cannot move one Event to both Scene and World");
			continue;
		}

		if (HasSubscriber(subscribers, EventMask::Scene))
		{
			sceneEventBuffer.emplace_back(std::move(event));
		}
		if (HasSubscriber(subscribers,
			EventMask::World))
		{
			worldEventBuffer.emplace_back(std::move(event));
		}
	}
	if (!sceneEventBuffer.empty())
		_sceneMgr->MoveSceneEvents(std::move(sceneEventBuffer));
	// TODO : Move world events
	if (!worldEventBuffer.empty())
		_sceneMgr->MoveWorldEvents(std::move(worldEventBuffer));
}

void Game::Update()
{
	double deltaTime = _timeMgr->DeltaTime();
	double realFrameTime = _timeMgr->FrameTime();
	double simulatedFrameTime = _timeMgr->SimulatedFrameTime();
	_eventBus->Merge(TakeSystemEvents());

	_windowMgr->AccumulateFrameTime(realFrameTime);
	_windowMgr->Update(simulatedFrameTime, _timeMgr->Fps());

	_eventBus->Merge(_fileMgr->TakeSystemEvents());
	_eventBus->Merge(_windowMgr->TakeSystemEvents());

	_inputMgr->Update(simulatedFrameTime);
	_eventBus->Merge(_inputMgr->TakeSystemEvents());

	_sceneMgr->DispatchInputSnapshot(_inputMgr->TakeSnapshot());
	_sceneMgr->Update(simulatedFrameTime,deltaTime);
	_eventBus->Merge(_sceneMgr->TakeSystemEvents());

	_eventBus->Merge(_fileMgr->TakeSystemEvents());

	_eventBus->Merge(_resourceLoader->TakeSystemEvents());

	_eventBus->Merge(_resourceStorage->TakeSystemEvents());

	_sound->Update();
}

void Game::Render()
{
	_graphic->Render(_sceneMgr->CollectRenderCommands());
}

void Game::OnEvent(Event& event)
{
	switch (event.code())
	{
	case EventCode::WindowResolution:
	{
		if (event.action() == EventAction::Notify)
		{
			 const auto* windowResoultion = 
				 event.FetchDesiredData<WindowEventData,
				EventData::WindowResolution>();
			 if (!windowResoultion) return;
			 _engineConfig.resolution = windowResoultion->_clientSize;

			PublishSystemEvent(
				Event::Create()
				.Subscribers(EventSubscriber::FileMgr)
				.Action(EventAction::Request)
				.Code(EventCode::FileWrite)
				.Data(FileEventData{
					EventData::FileWriteRequest{
					L"Data/Configs/Engine.config",
					ConfigParser::Serialize(_engineConfig)
					} }
				)
				.Issue(EventSubscriber::Game)
			);
		}
		break;
	}
	case EventCode::SceneLoaded:
	{
		_sceneMgr->EnterScene();
		break;
	}
	}
}