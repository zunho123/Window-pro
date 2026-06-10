#pragma once
#include "Core/Event/Event.h"

class IEngineModule
{
protected:
	std::vector<std::wstring> _desiredFilePath;
	std::vector<Event> _generatedEvents;
public:
	IEngineModule() = default;
	virtual ~IEngineModule() = default;

	IEngineModule(const IEngineModule&) = delete;
	IEngineModule& operator=(const IEngineModule&) = delete;

	IEngineModule(IEngineModule&&) noexcept = default;
	IEngineModule& operator=(IEngineModule&&) noexcept = default;
	// event resolver
	virtual void OnEvent(Event&) {}
	virtual void Update(double deltaTime) {}

	// Export Event
	std::vector<Event> TakeSystemEvents() noexcept
	{
		std::vector<Event> tmp;
		tmp.swap(_generatedEvents);
		return tmp;
	}
protected:
	void PublishSystemEvent(Event&& event)
	{
		_generatedEvents.push_back(std::move(event));
	}
};