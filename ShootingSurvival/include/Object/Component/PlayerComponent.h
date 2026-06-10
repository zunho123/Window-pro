#pragma once
#include "../State/PlayerState.h"
struct PlayerState
{
	MoveState move{ MoveState::Idle };
	AirState air{ AirState::DownAir };
	ActionState action{ ActionState::None };
	AimState aim{ AimState::Hip };

	float aimInterpolation{ 0.f };
};
struct PlayerComponent : public ComponentBase
{
	float moveAcceleration{ 1800.f }; // px/s^2
	float moveFriction{ 900.f };	  // px/s^2
	float maxSpeedX{ 360.f };         // px/s

	float jumpVelocity{ 1200.f };         // px/s
	float terminalVelocity{ 980.f };  // px/s

	PlayerState state{};

	ObjectID currentWeapon{};

	std::unordered_map<std::wstring, ObjectID> weapons{};
};
