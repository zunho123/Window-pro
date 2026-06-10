#pragma once
#include "IEngineModule.h"

class Sound: public IEngineModule
{
	FMOD::System* _system{ nullptr };
	const class ResourceStorage* _storage{ nullptr };
public:
	Sound() = default;
	~Sound();

	void Init(const ResourceStorage* storage);
	void OnEvent(Event&);
	void Update();

	FMOD::System* InjectSystem() const { return _system; }
};
