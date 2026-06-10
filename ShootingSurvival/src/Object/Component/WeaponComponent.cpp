#include "pch.h"
#include "Object/Component/WeaponComponent.h"

void WeaponComponent::ApplyData(ObjectData::Weapon&& data)
{
	if (data._type)
	{
		type = *data._type;
	}

	if (data._fireMode)
	{
		fireMode = *data._fireMode;
	}
	if (data._damageType)
	{
		damageType = *data._damageType;
	}

	if (data._damage)
	{
		damage = *data._damage;
	}
	if (data._mobility)
	{
		mobility = *data._mobility;
	}
	if (data._cooldown)
	{
		cooldown = *data._cooldown;
	}
	if (data._cameraKick)
	{
		cameraKick = *data._cameraKick;
	}
	if (data._range)
	{
		range = *data._range;
	}

	if (data._maxAmmo)
	{
		maxAmmo = *data._maxAmmo;
	}
	if (data._maxSpareAmmo)
	{
		maxSpareAmmo = *data._maxSpareAmmo;
	}
}
