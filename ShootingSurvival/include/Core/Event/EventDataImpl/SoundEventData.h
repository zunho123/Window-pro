#pragma once

#include "EventDataBase.h"

namespace EventData
{
	struct SoundEffectRequest
	{
		ResourceHandle sound{};
	};

	struct MusicRequest
	{
		ResourceHandle music{};
		bool loop{ true };
	};
}

using SoundEventDataType = std::variant
	<
	std::monostate,
	EventData::SoundEffectRequest,
	EventData::MusicRequest
>;

struct SoundEventData : public TypedEventDataBase
	<SoundEventData,
	EventDataType::Sound,
	SoundEventDataType>
{
	using Base = TypedEventDataBase<
		SoundEventData,
		EventDataType::Sound,
		SoundEventDataType
	>;

	using Base::Base;
};