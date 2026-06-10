#include "pch.h"
#include "Core/Event/EventBus.h"

void EventBus::Merge(std::vector<Event>&& movedEvents)
{
	_pendingEvents.reserve(_pendingEvents.size() + movedEvents.size());
	_pendingEvents.append_range(movedEvents | std::views::as_rvalue);
}

void EventBus::FlushEvent()
{
	_currentEvents = std::move(_pendingEvents);
	_pendingEvents.clear();
}