#pragma once
class GameScene : public SceneBase
{
	// UI Object Handle
	ObjectID waveLabel{};
	ObjectID waveCounter{};
	uint64 waveCount{};
	ObjectID remainingEnemiesLabel{};
	ObjectID remainingEnemiesCounter{};
	uint64 remainingEnemiesCount{};
	ObjectID crosshair{};

	ObjectID weaponLabel{};
	ObjectID weaponAmmoLabel{};
	ObjectID weaponMaxAmmoLabel{};

	// Player Object Handle
	ObjectID player{};
	ObjectID playerWeapon{};

	ObjectID playerHealthBar{};
	
	// Game Rule
	double elapsedGameTime{};
	double enemySpawnTick{};

	uint64 enemySpawnCount{};
public:
	GameScene();
	~GameScene();

	virtual void Enter(
		const Vector2<LONG>& initCameraSize
	) override;

	void GameRule();
	virtual void Update(double frameTime, double deltaTime);

private:
	void StressObjectTest(const Vector2<LONG>& worldSize ,size_t stressCount);
};
