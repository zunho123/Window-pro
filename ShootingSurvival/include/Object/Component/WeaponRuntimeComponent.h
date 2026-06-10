#pragma once
#include "Base/ComponentBase.h"

struct WeaponRuntimeComponent : public ComponentBase
{
	// Current Values
	float cooldownTimer{};
	uint32 ammo{};
	uint32 spareAmmo{};

	float spread{ 0.f };
	float aimSpread{ 0.f };
	float movingSpread{};

	float movingSpreadPhase{};
	float transitionSpread{ 0.f };
};

