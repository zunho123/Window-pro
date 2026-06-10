#pragma once
#include "Base/ComponentBase.h"

namespace EventData
{
	struct AnimationComponent;
}
struct AnimationComponent : public ComponentBase
{
	ResourceHandle currentClip{};
	std::unordered_map<std::wstring, ResourceHandle> clips;
	float elapsed{0.f};
	uint32 currentFrame{0};

	bool playing{true};
	bool loop{ true };
	bool end{ false };

	void ApplyData(ObjectData::Animation&& data);
};

