#pragma once
#include "Object/Component/Base/ComponentBase.h"
struct UIComponent : public ComponentBase
{
	bool followMouse{false};
	Vector2<LONG> currentResolution{};
	Vector2<float> scale{};

public:
	UIComponent() = default;
	~UIComponent() = default;

	void ApplyData(ObjectData::UI&& data);
};

