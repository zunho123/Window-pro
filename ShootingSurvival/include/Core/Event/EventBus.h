#pragma once
#include "Event.h"
class EventBus
{
	std::vector<Event> _currentEvents;
	std::vector<Event> _pendingEvents;
public:
	EventBus() = default;
	~EventBus() = default;

	EventBus(const EventBus&) = delete;
	EventBus& operator= (const EventBus&) = delete;

	EventBus(EventBus&&) = default;
	EventBus& operator= (EventBus&&) = default;

	void Merge(std::vector<Event>&&);
	// flush current events and drain pending events.
	void FlushEvent();
private:
	friend class Game;
	std::vector<Event> Events() { return std::move(_currentEvents); }
};
