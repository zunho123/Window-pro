#pragma once
#include "Object/Component/Base/ComponentBase.h"
#include "Object/Physics/BodyTypes.h"

struct RigidBodyComponent : public ComponentBase
{
	float density{ 1.f };

	bool dirtyMass{ true };

	float mass{1.f};
	float invMass{ 1.f };

	BodyType type{ BodyType::None };

	Vector2<float> velocity{};
	float gravityScale{ 1.f };

	int sleepFrameCount{};

	void ApplyData(ObjectData::RigidBody&& data);

};
