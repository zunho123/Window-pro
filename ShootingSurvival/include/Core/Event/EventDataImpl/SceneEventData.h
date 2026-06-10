#pragma once
#include "EventDataBase.h"

namespace EventData
{
	struct SceneLoadNotify
	{
	};
}

using SceneEventDataType = std::variant<std::monostate,
	EventData::SceneLoadNotify
>;

struct SceneEventData : public TypedEventDataBase
	<SceneEventData,
	EventDataType::Scene,
	SceneEventDataType
	>
{
	using Base = TypedEventDataBase<SceneEventData,
		EventDataType::Scene,
		SceneEventDataType
	>;

	using Base::Base;
};

