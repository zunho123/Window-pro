#pragma once
#include "Base/ComponentBase.h"
#include "../Items/WeaponType.h"
struct WeaponComponent : public ComponentBase
{
	std::wstring animationPrefix{};

	WeaponType type{ WeaponType::None };
	FireMode fireMode{FireMode::Semi};
	DamageType	damageType{ DamageType::None };

	// Base stats
	float damage{ 0 };
	float mobility{1.f};
	float cooldown{};
	float cameraKick{};
	float range{};

	uint32 maxAmmo{};
	uint32 maxSpareAmmo{};

	void ApplyData(ObjectData::Weapon&& data);
};

