#include "pch.h"
#include "Core/Event/EventDataImpl/World/WorldEventData.h"
#include "Object/Component/TransformComponent.h"

TransformComponent::TransformComponent()
	:
	pos{},
	size{}
{
}

TransformComponent::~TransformComponent()
{
}

void TransformComponent::ApplyData(ObjectData::Transform&& data)
{
	if (data._pos)
		pos = *data._pos;

	if (data._size)
		size = *data._size;
}
