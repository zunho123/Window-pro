#pragma once
#include "../EventDataBase.h"
#include "ObjectEventData.h"
#include "CollisionEventData.h"

namespace EventData
{
	struct FireWeaponRequest 
	{
		ObjectID weaponHandle{};
		Vector2<float> origin{};
		Vector2<float> direction{};
	};

}
using WorldEventDataType = std::variant<
	std::monostate,
	EventData::ObjectCreate,
	EventData::ObjectUpdate,
	EventData::ObjectDestroy,
	EventData::Collision,

	EventData::FireWeaponRequest
>;
struct WorldEventData : public TypedEventDataBase<
	WorldEventData,
	EventDataType::World,
	WorldEventDataType
>
{
	using Base = TypedEventDataBase<
		WorldEventData,
		EventDataType::World,
		WorldEventDataType
	>;

	using Base::Base;
};