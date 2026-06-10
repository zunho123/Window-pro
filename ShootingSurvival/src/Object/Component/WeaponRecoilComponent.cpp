#include "pch.h"
#include "Object/Component/WeaponRecoilComponent.h"

void WeaponRecoilComponent::ApplyParam(ObjectData::WeaponRecoil&& data)
{
	if (data._ergonomics)
	{
		ergonomics = *data._ergonomics;
	}

	if (data._baseSpread)
	{
		baseSpread = *data._baseSpread;
	}
	if (data._maxSpread)
	{
		maxSpread = *data._maxSpread;
	}

	if (data._baseAimSpread)
	{
		baseAimSpread = *data._baseAimSpread;
	}
	if (data._maxAimSpread)
	{
		maxAimSpread = *data._maxAimSpread;
	}

	if (data._recoil)
	{
		recoil = *data._recoil;
	}

	if (data._recovery)
	{
		recovery = *data._recovery;
	}
	if (data._aimRecovery)
	{
		aimRecovery = *data._aimRecovery;
	}
	if (data._transitionRecovery)
	{
		transitionRecovery = *data._transitionRecovery;
	}

	if (data._baseTransitionSpread)
	{
		baseTransitionSpread = *data._baseTransitionSpread;
	}
	if (data._maxTransitionSpread)
	{
		maxTransitionSpread = *data._maxTransitionSpread;
	}
	if (data._movingSpreadAmplitude)
	{
		movingSpreadAmplitude = *data._movingSpreadAmplitude;
	}
	if (data._movingSpreadFrequency)
	{
		movingSpreadFrequency = *data._movingSpreadFrequency;
	}
}
