#pragma once
#include "Base/ComponentBase.h"
struct CollisionStateComponent : public ComponentBase
{
	bool wasOnFloor{};
	bool collideFloor{};

	bool collideWall{};
	bool collideCeil{};

	void BeginReadState()
	{
		wasOnFloor = collideFloor;
		collideFloor = false;
		collideWall = false;
		collideCeil = false;
	}
};

