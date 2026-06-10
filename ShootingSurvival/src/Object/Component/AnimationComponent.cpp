#include "pch.h"
#include "Core/Event/EventDataImpl/World/WorldEventData.h"
#include "Object/Component/AnimationComponent.h"

void AnimationComponent::ApplyData(ObjectData::Animation&& data)
{

	if (data._loop)
		loop = *data._loop;

	if (data._playing)
		playing = *data._playing;

	if (data._clips)
	{
		clips = std::move(*data._clips);
	}

	if (data._currentClip)
	{
		auto it = clips.find(*data._currentClip);
		if (it == clips.end())
		{
			assert(false && "failed to find matching clip in animation component.");
			return;
		}
		currentClip = it->second;
		currentFrame = 0;
		elapsed = 0.f;
	}
}
