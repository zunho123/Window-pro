#pragma once
#include "Core/Load/LoadTypes.h"
#include "../EventID.h"
#include "EventDataBase.h"
#include "Object/Data/BlueprintDefinition.h"
#include "Parse/Data/ResourceTable.h"

namespace EventData
{

	struct LoadEventRequest
	{

		std::wstring key{};
		std::wstring path{};
		LoadFormat type{};
		EventSubscriber root{EventSubscriber::None};
		uint64 requestID{};

		LoadEventRequest
		(
			std::wstring_view key,
			std::wstring_view path,
			LoadFormat type,
			EventSubscriber root,

			uint64 requestID = 0
		)
			:
			key{ key },
			path{ path },
			type{ type },
			root{root},

			requestID{ requestID }
		{
		}
	};

	struct LoadEventResponse
	{
		using LoadPayload = std::variant<
			std::monostate,
			Bytes, 
			Resource::Payload
		>;

		std::wstring key{};
		LoadPayload payload{};
		LoadResult result{LoadResult::Undefined};
		EventSubscriber root{ EventSubscriber::None };
		bool hasMoreInBatch{ false };

		uint64 requestID{};

		LoadEventResponse
		(
			std::wstring_view key,
			LoadPayload&& payload,
			LoadResult result,
			EventSubscriber root,
			bool hasMoreInBatch,
			uint64 requestID = 0
		)
			:
			key{key},
			payload{std::move(payload)},
			result{result},
			root{root},
			hasMoreInBatch{hasMoreInBatch},
			requestID{ requestID }
		{
		}
	};

	struct LoadEventNotify
	{
		using LoadResultPayload = std::variant <
			std::monostate,
			ResourceTable,
			BlueprintDefinitionTable,
			ResourceHandle
		>;
		std::wstring key{};
		LoadResultPayload payload{};
		LoadResult result{LoadResult::Undefined};
		bool hasMoreInBatch{};

		uint64 requestID{};
		LoadEventNotify
		(
			std::wstring_view key,
			LoadResultPayload&& payload,
			LoadResult result,
			bool hasMoreInBatch,

			uint64 requestID
		)
			:
			key{ key },
			payload{ std::move(payload) },
			result{ result },
			hasMoreInBatch{ hasMoreInBatch },

			requestID {requestID}
		{
		}
	};

}

using LoadEventDataType = std::variant<
	std::monostate,
	EventData::LoadEventRequest,
	EventData::LoadEventResponse,
	EventData::LoadEventNotify
>;

struct LoadEventData : public TypedEventDataBase<
	LoadEventData,
	EventDataType::Load,
	LoadEventDataType
>
{
	using Base = TypedEventDataBase<
		LoadEventData,
		EventDataType::Load,
		LoadEventDataType
	>;

	using Base::Base;
};

