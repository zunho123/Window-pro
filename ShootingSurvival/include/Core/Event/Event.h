#pragma once
#include <concepts>
#include <type_traits>
#include <atomic>
#include <memory>
#include "Utils/Types.h"

#include "EventID.h"
#include "EventDataImpl/EventDataBase.h"
// EventData Wrapper

template <typename... Args>
concept EventSubscriberPack =
sizeof...(Args) >= 2 &&
(std::same_as<std::remove_cvref_t<Args>, EventSubscriber> && ...);
class Event
{
private:
	inline static std::atomic<uint64>		_nextEventID{ 1 };
	std::unique_ptr<struct EventDataBase>	_data{};
public:
	uint64									_id{ 0 };
	uint64									_delay{ 0 };
	EventSubscriber							_publisher{};
	EventSubscriber							_subscribers{};
	EventAction								_action{};
	EventCode								_code{};

public:
	Event() = default;
	~Event() = default;

	Event(const Event&) = delete;
	Event& operator= (const Event&) = delete;

	Event(Event&& rhs) noexcept = default;
	Event& operator= (Event&&) noexcept = default;


	template <EventDataFamily Family, typename Desired>
	Desired* FetchDesiredData()
	{
		if (!_data)
			return nullptr;
		Family* family = _data->As<Family>();
		if (!family)
			return nullptr;

		return family->template PayloadAs<Desired>();
	}

	template <EventDataFamily Family, typename Desired>
	const Desired* FetchDesiredData() const
	{
		if (!_data)
			return nullptr;
		const Family* family = _data->As<Family>();
		if (!family)
			return nullptr;

		return family->template PayloadAs<Desired>();
	}

	uint64			id()			const	{ return _id; }
	EventSubscriber publisher()		const	{ return _publisher; }
	EventSubscriber subscribers()	const	{ return _subscribers; }
	EventAction		action()		const	{ return _action; }
	EventCode		code()			const	{ return _code; }

	// & : lvalue qualifier
	// only lvalue can call this function
	// && : rvalue qualifier
	// only rvalue can call this function
	// Used to preserve value category during method chaining.

	// Creation Methods

	static Event Create()
	{
		return Event{};
	}

	Event& Subscribers(EventSubscriber subscribers)&
	{
		_subscribers = subscribers;
		return *this;
	}
	template <typename... Args>
		requires EventSubscriberPack<Args...>
	Event& Subscribers(Args&&... subscribers)&
	{
		_subscribers = (subscribers | ...);
		return *this;
	}

	Event&& Subscribers(EventSubscriber subscribers)&&
	{
		_subscribers = subscribers;
		return std::move(*this);
	}

	template <typename... Args>
		requires EventSubscriberPack<Args...>
	Event&& Subscribers(Args&&... subscribers)&&
	{
		_subscribers = (subscribers | ...);
		return std::move(*this);
	}

	Event& Action(EventAction action)&
	{
		_action = action;
		return *this;
	}
	Event&& Action(EventAction action)&&
	{
		_action = action;
		return std::move(*this);
	}

	Event& Code(EventCode code)&
	{
		_code = code;
		return *this;
	}
	Event&& Code(EventCode code)&&
	{
		_code = code;
		return std::move(*this);
	}

	template<typename EventData> 
		requires std::derived_from<EventData, std::remove_cvref_t<EventDataBase>>
	Event& Data(EventData&& eventData)&
	{
		using DataType = std::remove_cvref_t<EventData>;
		_data = std::make_unique<DataType>(std::forward<EventData>(eventData));
		return *this;
	}

	template <typename EventData> 
		requires std::derived_from<EventData, std::remove_cvref_t<EventDataBase>>
	Event&& Data(EventData&& eventData)&&
	{
		using DataType = std::remove_cvref_t<EventData>;
		_data = std::make_unique<DataType>(std::forward<EventData>(eventData));
		return std::move(*this);
	}

	Event& Issue(EventSubscriber publisher)&
	{
		if (std::popcount(std::to_underlying(publisher)) != 1)
			return *this;
		_id = _nextEventID.fetch_add(1, std::memory_order_acq_rel);
		_publisher = publisher;
		return *this;
	}

	Event&& Issue(EventSubscriber publisher)&&
	{
		if (std::popcount(std::to_underlying(publisher)) != 1)
			return std::move(*this);
		_id = _nextEventID.fetch_add(1, std::memory_order_acq_rel);
		_publisher = publisher;
		return std::move(*this);
	}
};
