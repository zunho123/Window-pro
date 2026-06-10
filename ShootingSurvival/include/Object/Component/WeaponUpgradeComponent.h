#pragma once
#include "Base/ComponentBase.h"

struct WeaponUpgradeComponent : public ComponentBase
{
	// Base stat bonuses
	float damageBonus{ 0.f };
	float mobilityBonus{ 0.f };
	float rangeBonus{ 0.f };

	float maxAmmoBonus{};
	float maxSpareAmmoBonus{};
	// Final Cooldown (Firerate)
	// = cooldown / (1.f + bonus) 
	float fireRateBonus{ 0.f };
};

