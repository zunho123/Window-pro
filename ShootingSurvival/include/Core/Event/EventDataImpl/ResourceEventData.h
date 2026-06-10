#pragma once
#include "../EventID.h"
#include "EventDataBase.h"
#include "Resource/ResourceTypes.h"
namespace EventData
{
	struct ResourceRequest
	{
		ResourceHandle handle{};
	};
	struct ResourceResponse
	{
		Resource::Payload payload{};
		bool success{ false };
	};
}

using ResourceEventDataType = std::variant<
	std::monostate,
	EventData::ResourceRequest,
	EventData::ResourceResponse
>;

struct ResourceEventData : public TypedEventDataBase<
	ResourceEventData,
	EventDataType::Resource,
	ResourceEventDataType
>
{
	using Base = TypedEventDataBase<
		ResourceEventData,
		EventDataType::Resource,
		ResourceEventDataType
	>;

	using Base::Base;
};