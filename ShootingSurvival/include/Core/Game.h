#pragma once
// Class Name : Game
#include "IEngineModule.h"
// Description : Basic Game class controller
#include "Parse/Config/EngineConfig.h"
class Game : public IEngineModule
{
	// Game Loop Classes
private:
	// Controls tick and game time clock.
	std::unique_ptr<class TimeMgr> _timeMgr;
	// System events are handled in the game class.
	std::unique_ptr<class EventBus> _eventBus;

	// Windows events are handled in the window manager class.
	std::unique_ptr<class WindowMgr> _windowMgr;

	std::unique_ptr<class FileMgr> _fileMgr;
	std::unique_ptr<class InputMgr> _inputMgr;
	std::unique_ptr<class ResourceLoader> _resourceLoader;

	std::unique_ptr<class ResourceStorage> _resourceStorage;

	// Scene :
	// World | Object Storage + Flag Storage + Camera
	// World Events are handled in the scene class.
	std::unique_ptr<class SceneMgr> _sceneMgr;

	// Multimedia Classes
	// GDI Based Graphic management class.
	std::unique_ptr<class Graphic> _graphic;
	std::unique_ptr<class Sound> _sound;

	// Data
	EngineConfig _engineConfig;
private:
	// Methods
public:
	//  Basic Initialization before Creating Window
	Game();
	// Destructor
	// Logger outputs the lastest log on game crash.
	~Game();

	// Create Window According to Loaded Config
	bool Init(HINSTANCE);
	void Run();

	// Game Loop Function Collection
private:

	// Load Events from the Event bus to the event queues.
	void DispatchEvents();
	// Update act
	// world and systems. Generated events are queued to the EventBus.
	void Update();
	// update main windows's bitmap while the render commands are not empty.
	void Render();

	void OnEvent(Event&) override;
};
