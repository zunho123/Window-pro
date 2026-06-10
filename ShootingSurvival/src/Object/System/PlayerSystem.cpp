#include "pch.h"

#include "Utils/Handle.h"

#include "Core/IO/InputSnapshot.h"

#include "Object/Component/TransformComponent.h"
#include "Object/Component/RenderComponent.h"
#include "Object/Component/AnimationComponent.h"
#include "Object/Component/PlayerComponent.h"
#include "Object/System/PlayerSystem.h"

#include "Scene/World/World.h"

void ChangeMoveState
(
	PlayerComponent& player,
	MoveState state
)
{
	if (player.state.move == state)
		return;
	
	player.state.move = state;
}

void UpdateAirState(
	PlayerComponent& player,
	AnimationComponent& animation,
	const CollisionStateComponent& collisionState,
	RigidBodyComponent& rigidBody
)
{
	constexpr float velocityEpsilon{ 1.f };
	const bool onFloor = collisionState.collideFloor;

	if (player.state.air == AirState::Ground)
	{
		return;
	}

	if (player.state.air == AirState::Land)
	{
		if (animation.end)
		{
			player.state.air = AirState::Ground;
		}
		return;
	}

	if (player.state.air == AirState::Jump)
	{
		if (animation.end)
		{
			rigidBody.velocity.y = -player.jumpVelocity;
			player.state.air = AirState::UpAir;
		}
		return;
	}

	if (onFloor)
	{
		if (player.state.air != AirState::Ground)
		{
			player.state.air = AirState::Land;
		}
		return;
	}

	if (rigidBody.velocity.y < -velocityEpsilon)
	{
		player.state.air = AirState::UpAir;
		return;
	}

	if (rigidBody.velocity.y > velocityEpsilon ||
		player.state.air == AirState::Ground)
	{
		player.state.air = AirState::DownAir;
		return;
	}
}

void ChangeActionState
(
	PlayerComponent& player,
	ActionState state
)
{
	if (player.state.action == ActionState::Dead ||
		player.state.action == state)
		return;

	player.state.action = state;
}

void ChangeAimState
(
	PlayerComponent& player,
	AimState state
)
{
	if (player.state.aimInterpolation > 1.f)
	{

	}

}

void PlayerSystem::ProcessWeaponChangeInput
(
	PlayerComponent& player,
	const InputSnapshot& snapshot
)
{
	if (player.state.action != ActionState::None)
	{
		return;
	}
	if (snapshot.IsDown('1'))
	{
		auto it = player.weapons.find(L"knife");

		if (it != player.weapons.end())
		{
			player.currentWeapon = it->second;
		}
	}
	else if (snapshot.IsDown('2'))
	{
		auto it = player.weapons.find(L"gun");

		if (it != player.weapons.end())
		{
			player.currentWeapon = it->second;
		}
	}
}

void PlayerSystem::Update
(
	World& world,
	double ft, 
	std::optional<InputSnapshot>& snapshot
)
{
	if (!snapshot)
		return;
 
	world.ForEachActive<
		PlayerComponent,
		CollisionStateComponent,
		RigidBodyComponent,
		RenderComponent,
		AnimationComponent>
	(
		[&](ObjectID id, 
			PlayerComponent& player,
			CollisionStateComponent& state,
			RigidBodyComponent& rigidBody,
			RenderComponent& render,
			AnimationComponent& animation
		 )
		{
			auto* sprite = std::get_if<RenderSpec::Sprite2D>(&render._payload);
			float frameTime = static_cast<float>(ft);
			_processMove(player, state, rigidBody, animation, *snapshot, sprite, frameTime);
			_processJump(world,player, state, rigidBody, animation, *snapshot, sprite, frameTime);
			ProcessWeaponChangeInput(player, *snapshot);
			_processClick(world, player, animation, *snapshot, sprite, frameTime);
			_changeAnimation(world,player, animation);
		}
	);

}

void PlayerSystem::OnEvent(World& world, Event& event)
{

}

void PlayerSystem::PostUpdate(World& world)
{
	world.ForEachActive<
		PlayerComponent,
		CollisionStateComponent,
		RigidBodyComponent,
		RenderComponent,
		AnimationComponent>
		(
			[&](ObjectID id,
				PlayerComponent& player,
				CollisionStateComponent& state,
				RigidBodyComponent& rigidBody,
				RenderComponent& render,
				AnimationComponent& animation
				)
			{
				
				UpdateAirState(player, animation, state, rigidBody);
				_changeAnimation(world, player, animation);
			}
		);
}

void ProcessMoveInput::operator()
(
	PlayerComponent& player,
	CollisionStateComponent& state,
	RigidBodyComponent& rigidBody,
	AnimationComponent& animation,
	const InputSnapshot& snapshot,
	RenderSpec::Sprite2D* sprite,
	float frameTime
)
{
	float axis{ 0.f };

	if (snapshot.IsHoldOrDown('A'))
	{
		axis += -1.f;
		ChangeMoveState(player, MoveState::Run);
	}
	if (snapshot.IsHoldOrDown('D'))
	{
		axis += 1.f;
		ChangeMoveState(player, MoveState::Run);
	}

	// to do : comp with epsilon
	if (axis != 0.f)
	{
		rigidBody.velocity.x += axis * player.moveAcceleration * frameTime;
		rigidBody.velocity.x =
			std::clamp(
				rigidBody.velocity.x,
				-player.maxSpeedX,
				player.maxSpeedX
			);
	}
	else
	{
		if (rigidBody.velocity.x > 0.f)
		{
			rigidBody.velocity.x -= player.moveFriction * frameTime;
			if (rigidBody.velocity.x < 0.f)
			{
				rigidBody.velocity.x = 0.f;
				ChangeMoveState(player, MoveState::Idle);
			}
		}
		else if (rigidBody.velocity.x < 0.f)
		{
			rigidBody.velocity.x += player.moveFriction * frameTime;
			if (rigidBody.velocity.x > 0.f)
			{
				rigidBody.velocity.x = 0.f;
				ChangeMoveState(player, MoveState::Idle);
			}

		}
	}
}

void ProcessJumpInput::operator()
(
	World& world,
	PlayerComponent& player,
	CollisionStateComponent& state,
	RigidBodyComponent& rigidBody,
	AnimationComponent& animation,
	const InputSnapshot& snapshot, 
	RenderSpec::Sprite2D* sprite,
	float frameTime
)
{
	if (snapshot.IsDown('W') && state.wasOnFloor)
	{
		world.PublishSoundEffectEvent(L"game.player_jump");
		state.wasOnFloor = false;
		player.state.air = AirState::Jump;
	}
}

void ProcessClickInput::operator()
(
	World& world,
	PlayerComponent& player,
	AnimationComponent& animation,
	const InputSnapshot& snapshot,

	RenderSpec::Sprite2D* sprite,
	float frameTime
)
{
	if (snapshot.IsDown(VK_LBUTTON))
	{
		auto weaponType = world.GetComponent<WeaponComponent>(player.currentWeapon).type;
		if (weaponType == WeaponType::Knife)
		{
			world.PublishSoundEffectEvent(L"game.knife_slash");
		}
		else if (weaponType == WeaponType::Gun)
		{
			world.PublishSoundEffectEvent(L"game.pistol_fire");
		}
		ChangeActionState(player, ActionState::Attack);
	}

	if (animation.end)
	{
		ChangeActionState(player, ActionState::None);
	}
}
void ChangeAnimation::operator()
(
	World& world,
	PlayerComponent& player,
	AnimationComponent& animation
)
{
	ResourceHandle handle = _getHandleByState(world,animation, player);
	if (!handle.valid())
	{
		return;
	}

	if (handle == animation.currentClip)
		return;

	animation.currentClip = handle;
	animation.currentFrame = 0;
	animation.elapsed = 0.0f;
	animation.end = false;
	animation.playing = true;
}

struct StateClipKey
{
	std::wstring key{};
	bool shouldLoop{true};
};

StateClipKey BuildKnifeClipKey(const PlayerState& state)
{
	StateClipKey ret{};
	if (state.action == ActionState::Attack)
	{
		ret.key = L"knife.attack";
		ret.shouldLoop = false;
		return ret;
	}

	switch (state.air)
	{
		
	case AirState::Jump:
	{
		ret.key =  L"knife.jump";
		ret.shouldLoop = false;
		return ret;
	}
	case AirState::UpAir:
	{
		ret.key = L"knife.upAir";
		return ret;
	}
	case AirState::DownAir:
	{
		ret.key = L"knife.downAir";
		return ret;
	}
	case AirState::Land:
	{
		ret.key = L"knife.land";
		ret.shouldLoop = false;
		return ret;
	}
	default:
	{
		ret.key =  (state.move == MoveState::Run) ? L"knife.run" : L"knife.idle";
		return ret;
	}
	}

	return ret;
}

StateClipKey BuildGunClipKey(const PlayerState& state)
{
	StateClipKey ret{};

	const bool aiming = state.aim == AimState::Aim;
	const bool running = state.move == MoveState::Run;
	const bool attacking = state.action == ActionState::Attack;

	if (attacking)
	{
		ret.shouldLoop = false;
		ret.key = L"gun.attack";
		if (aiming && running)
		{
			ret.key = L"gun.aim.run.attack";
		}
		else if (aiming)
		{
			ret.key = L"gun.aim.attack";
		}
		else if (running)
		{
			ret.key = L"gun.run.attack";
		}

		return ret;
	}

	switch (state.air)
	{
	case AirState::Jump:
	{
		ret.key =  L"gun.jump";
		ret.shouldLoop = false;
		return ret;
	}
	case AirState::UpAir:
	{
		ret.key = L"gun.upAir";
		return ret;
	}
	case AirState::DownAir:
	{
		ret.key = L"gun.downAir";
		return ret;
	}
	case AirState::Land:
	{
		ret.key = L"gun.land";
		ret.shouldLoop = false;
		return ret;
	}
	default:
		if (aiming && running)
		{
			ret.key = L"gun.aim.run";
		}
		else if (aiming) 
		{
			ret.key =  L"gun.aim.idle"; 
		}
		else if (running)
		{
			ret.key =  L"gun.run";
		}
		else
		{
			ret.key = L"gun.idle";
		}
		return ret;
	}

	return ret;
}
ResourceHandle GetHandleByState::operator()
(
	World& world,
	AnimationComponent& animation,
	PlayerComponent& player
	)
{
	ResourceHandle ret{};
	StateClipKey clipKey{};

	const auto* weapon = world.TryGetComponent<WeaponComponent>(player.currentWeapon);
	if (!weapon)
	{
		return ret;
	}

	switch (weapon->type)
	{
	case WeaponType::Knife:
		clipKey = BuildKnifeClipKey(player.state);
		break;
	case WeaponType::Gun:
		clipKey = BuildGunClipKey(player.state);
		break;
	default:
		return ret;
	}

	auto it = animation.clips.find(clipKey.key);
	if (it == animation.clips.end())
	{
		return ret;
	}

	animation.loop = clipKey.shouldLoop;
	return it->second;
}
