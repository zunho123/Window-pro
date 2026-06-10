#pragma once

#include "Base/SystemBase.h"
#include "../State/PlayerState.h"

namespace RenderSpec
{
	struct Sprite2D;
}
struct InputSnapshot;

struct PlayerComponent;
struct RigidBodyComponent;
struct RenderComponent;
struct AnimationComponent;
struct CollisionStateComponent;


struct GetHandleByState
{
	ResourceHandle operator()
	(
		World& world,
		AnimationComponent& animation,
		PlayerComponent& player
	);
};
struct ChangeAnimation
{
	GetHandleByState _getHandleByState;
	void operator()
	(
		World& world,
		PlayerComponent& player,
		AnimationComponent& animation
	);
};

struct ProcessMoveInput
{
	void operator()
	(
		PlayerComponent& player,
		CollisionStateComponent& state,
		RigidBodyComponent& transform,
		AnimationComponent& animation,
		const InputSnapshot& snapshot,

		RenderSpec::Sprite2D* sprite,
		float frameTime
	);
};

struct ProcessJumpInput
{
	void operator()
	(
		World& world,
		PlayerComponent& player,
		CollisionStateComponent& state,
		RigidBodyComponent& transform,
		AnimationComponent& animation,
		const InputSnapshot& snapshot,

		RenderSpec::Sprite2D* sprite,
		float frameTime
	);
};

struct ProcessClickInput
{
	void operator()
	(
		World& world,
		PlayerComponent& player,
		AnimationComponent& animation,
		const InputSnapshot& snapshot,

		RenderSpec::Sprite2D* sprite,
		float frameTime
	);
};

class PlayerSystem : public SystemBase
{
	ProcessMoveInput _processMove;
	ProcessJumpInput _processJump;
	ProcessClickInput _processClick;
	ChangeAnimation _changeAnimation;

private:
	void ProcessWeaponChangeInput
	(
		PlayerComponent& player,
		const InputSnapshot& snapshot
	);
public:
	void Update(
		World& world,
		double ft,
		std::optional<InputSnapshot>& snapshot
	);

	void OnEvent(
		World& world,
		Event& event
	);

	void PostUpdate
	(
		World& world
	);
};
