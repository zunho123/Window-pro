#pragma once
#include "Object/Component/Base/ComponentBase.h"

struct TransformComponent : public ComponentBase
{
	Vector2<float> pos;
	Vector2<float> size;

	// TODO: add move trigger
public:
	TransformComponent();
	~TransformComponent();

	void ApplyData(ObjectData::Transform&& data);
};
