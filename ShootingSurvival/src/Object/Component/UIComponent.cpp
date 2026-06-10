#include "pch.h"
#include "Object/Component/UIComponent.h"

void UIComponent::ApplyData(ObjectData::UI&& data)
{
	if (data._followMouse)
		followMouse = *data._followMouse;
}
