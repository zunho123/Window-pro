#pragma once

enum class MoveState
{
	Idle,
	Run,
};
enum class AirState
{
	Ground,
	Jump,
	UpAir,
	DownAir,
	Land
};
enum class ActionState
{
	None,
	Attack,
	Hit,
	Dead
};

enum class AimState
{
	Hip,
	Aim
};