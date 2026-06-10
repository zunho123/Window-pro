#pragma once
#include "Object/Data/ObjectData.h"
struct ComponentBase
{
	ObjectID owner{};
	bool active{false};
public:
	ComponentBase() = default;

	ComponentBase(ObjectID owner, bool active)
		:
		owner{owner},
		active{active}
	{
	}
	virtual ~ComponentBase() = default;
};