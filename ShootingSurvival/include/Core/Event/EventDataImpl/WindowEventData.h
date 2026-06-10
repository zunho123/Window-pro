#pragma once

#include "EventDataBase.h"

namespace EventData
{
	struct WindowResolution
	{
		Vector2<LONG> _logicalSize{};
		Vector2<LONG> _clientSize{};

		static WindowResolution Create()
		{
			return WindowResolution{};
		}

		WindowResolution& LogicalSize(Vector2<LONG> logicalSize)&
		{
			_logicalSize = logicalSize;
			return *this;
		}
		WindowResolution&& LogicalSize(Vector2<LONG> logicalSize)&&
		{
			_logicalSize = logicalSize;
			return std::move(*this);
		}

		WindowResolution& ClientSize(Vector2<LONG> clientSize)&
		{
			_clientSize = clientSize;
			return *this;
		}
		WindowResolution&& ClientSize(Vector2<LONG> clientSize)&&
		{
			_clientSize = clientSize;
			return std::move(*this);
		}
	};
}

using WindowEventDataType = std::variant<
	std::monostate,
	EventData::WindowResolution
>;

struct WindowEventData : public TypedEventDataBase<
	WindowEventData, 
	EventDataType::Window,
	WindowEventDataType>
{
	using Base = TypedEventDataBase<
		WindowEventData,
		EventDataType::Window,
		WindowEventDataType
	>;

	using Base::Base;
};