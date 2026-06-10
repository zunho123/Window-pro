#include "pch.h"
#include "Core/Event/EventDataImpl/World/WorldEventData.h"
#include "Object/Component/CameraComponent.h"


void CameraComponent::ApplyData(ObjectData::Camera&& data)
{
	if (data._followTarget && data._followTarget->valid())
	{
		followTarget = *data._followTarget;
	}

	if (data._offset)
	{
		offset = *data._offset;
	}

	if (data._viewportSize)
	{
		viewport = *data._viewportSize;
	}

	if (data._zoom)
	{
		zoom = *data._zoom;
	}

	if (data._rotation)
	{
		rotation = *data._rotation;
	}

	if (data._isMain)
	{
		isMain = *data._isMain;
	}
}
