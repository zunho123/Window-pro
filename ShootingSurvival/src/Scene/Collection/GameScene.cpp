#include "pch.h"
#include "Scene/SceneType.h"
#include "Scene/SceneBase.h"
#include "Scene/World/World.h"
#include "Scene/Collection/GameScene.h"

GameScene::GameScene()
	: SceneBase(SceneType::Game)
{
}

GameScene::~GameScene()
{
}

void GameScene::Enter(const Vector2<LONG>& initCameraSize)
{
	SceneBase::Enter(initCameraSize);

	Vector2<float> resolutionF{ static_cast<float>(initCameraSize.x),
	static_cast<float>(initCameraSize.y) };
	player = world->FindPlayer();

	auto playerComponent = world->TryGetComponent<PlayerComponent>(player);
	auto collisionState = world->TryGetComponent<CollisionComponent>(player);
	auto rigidBody = world->TryGetComponent<RigidBodyComponent>(player);
	auto render = world->TryGetComponent<RenderComponent>(player);
	auto animation = world->TryGetComponent<AnimationComponent>(player);
	// HUD

	auto uiFontHandle = world->FindFontHandle(L"system");

	// Create UI
	waveLabel = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 200, 500.f})
			.Size(Vector2<float>{100.f, 20.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"웨이브")
				.Color(Colors::White4I)
				.FontSize(20)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);

	waveCounter = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 200, 530.f})
			.Size(Vector2<float>{100.f, 48.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"0")
				.Color(Colors::White4I)
				.FontSize(48)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);

	remainingEnemiesLabel = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 200, 600.f})
			.Size(Vector2<float>{100.f, 20.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"남은 적 수")
				.Color(Colors::White4I)
				.FontSize(20)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);

	remainingEnemiesCounter = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 200, 630.f})
			.Size(Vector2<float>{100.f, 48.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"0")
				.Color(Colors::White4I)
				.FontSize(48)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);
	// Create Crosshair
	crosshair = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{100.f, 100.f})
			.Size(Vector2<float>{100.f, 100.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Ellipse2D::Create()
				.Outlined(Colors::White4I, 5)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
			.FollowMouse(true)
		)
	);

	weaponLabel = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 200.f, 700.f })
			.Size(Vector2<float>{100.f, 20.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"무기")
				.Color(Colors::White4I)
				.FontSize(20)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);
	weaponAmmoLabel = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 200.f, 730.f})
			.Size(Vector2<float>{100.f, 48.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"0")
				.Color(Colors::White4I)
				.FontSize(48)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);

	weaponMaxAmmoLabel = CreateObject(EventData::ObjectCreate::Create()
		.Add(
			ObjectData::Transform::Create()
			.Pos(Vector2<float>{resolutionF.x - 128.f, 730.f})
			.Size(Vector2<float>{100.f, 24.f})
		)
		.Add(
			ObjectData::Render::Create()
			.Layer(RenderLayer::UI)
			.Space(RenderSpace::Screen)
			.Payload(
				RenderSpec::Text2D::Create()
				.Handle(uiFontHandle)
				.Label(L"0")
				.Color(Colors::White4I)
				.FontSize(24)
			)
		)
		.Add
		(
			ObjectData::UI::Create()
		)
	);

	playerComponent->weapons.emplace(L"gun", CreateObject(EventData::ObjectCreate::FromBlueprint(L"weapon.gun")));
	playerComponent->weapons.emplace(L"knife", CreateObject(EventData::ObjectCreate::FromBlueprint(L"weapon.knife")));
	playerComponent->currentWeapon = playerComponent->weapons[L"knife"];

	//StressObjectTest({ 8000,4000 }, 100);
}

void GameScene::GameRule()
{
	Vector2<float> playerPos = GetComponent<TransformComponent>(player).pos;
	PlayerState playerState = GetComponent<PlayerComponent>(player).state;

	float crosshairX = GetComponent<TransformComponent>(crosshair).pos.x;

	auto* sprite =
		std::get_if<RenderSpec::Sprite2D>(&world->GetComponent<RenderComponent>(player)._payload);

	auto cameraHandle = FindMainCamera();
	if(cameraHandle.valid() && sprite && playerState.action != ActionState::Attack)
	{
		const auto& cameraTransform = world->GetComponent<TransformComponent>(cameraHandle);
		const auto& camera = world->GetComponent<CameraComponent>(cameraHandle);
		Camera2 snapshot{};
		snapshot.PlaceAt(cameraTransform.pos + camera.offset);
		snapshot.ResizeViewport(camera.viewport);
		snapshot.ZoomTo(camera.zoom);
		snapshot.RotateTo(camera.rotation);

		playerPos = snapshot.ProjectPosToScreen(playerPos);
		if (playerPos.x < crosshairX)
		{
			sprite->_flipX = false;
		}
		else
		{
			sprite->_flipX = true;
		}
	}

	
}

void GameScene::Update(double frameTime, double deltaTime)
{
	GameRule();
	SceneBase::Update(frameTime, deltaTime);
}

void GameScene::StressObjectTest(const Vector2<LONG>& worldSize, size_t stressCount)
{

	std::uniform_real_distribution<float> spawnX{worldSize.x * -0.5f, worldSize.x * 0.5f};
	std::uniform_real_distribution<float> spawnY{ worldSize.y* -0.5f, 0.f };


}
