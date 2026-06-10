#pragma once

class InputMgr;
using SceneConfig = class Table;
enum class SceneType;
class SceneMgr : public IEngineModule
{
	std::unique_ptr<class SceneBase> scene;
	std::unique_ptr<class ResourceTableLoader> _resourceTableLoader;
	std::unique_ptr<class DefineLoader> _defineLoader;

	bool isLoading;
	SceneType requestedScene;
	SceneConfig _sceneConfig;
	Vector2<LONG> _initClientResolution;
	const ResourceStorage* _storage;
public:
	SceneMgr();
	~SceneMgr();

	void Init(const Vector2<LONG>& resolution, const SceneConfig& config,
		const class ResourceStorage* storage);
	void RequestSceneChange(SceneType type);

	void MoveSceneEvents(std::vector<Event>&& sceneEvents);
	void MoveWorldEvents(std::vector<Event>&& worldEvents);

	void DispatchInputSnapshot(const struct InputSnapshot& snapshot);

	virtual void Update(double frameTime, double deltaTime);

	std::vector<class GDIRenderCommand> CollectRenderCommands();
	std::vector<Event> TakeSystemEvents();

	virtual void OnEvent(Event&) override;

	void EnterScene();
private:
	void CreateScene(Event& event);
};
