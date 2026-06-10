#pragma once
#include "Core/Event/Event.h"

class World;

class SystemBase
{
protected:
	std::vector<Event> _generatedWorldEvents;
public:
	~SystemBase() = default;

	std::vector<Event> TakeWorldEvents() noexcept
	{
		std::vector<Event> tmp;
		tmp.swap(_generatedWorldEvents);
		return tmp;
	}
protected:
	void PublishWorldEvent(Event&& event)
	{
		_generatedWorldEvents.push_back(std::move(event));
	}
};