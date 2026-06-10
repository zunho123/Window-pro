#pragma once
#include "Base/ComponentBase.h"
struct WeaponRecoilComponent : public ComponentBase
{
	// Accuracy Stats
	float ergonomics{};
	float ergonomicsBonus{ 0.f };

	float baseSpread{};
	float maxSpread{};

	float baseAimSpread{};
	float maxAimSpread{};

	// Recoil amount applied to spread or aim offset.
	float recoil{ 0.f };

	float recovery{ 0.f };
	float aimRecovery{ 0.f };
	float transitionRecovery{ 0.f };

	float baseTransitionSpread{};
	float maxTransitionSpread{};

	float movingSpreadAmplitude{};
	float movingSpreadFrequency{};

	void ApplyParam(ObjectData::WeaponRecoil&& data);
};

