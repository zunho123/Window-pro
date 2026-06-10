#pragma once
#include "Base/ComponentBase.h"

struct CollisionComponent : public ComponentBase
{
	Bounding::Payload payload;

	CollisionLayer layer{};
	CollisionLayer mask{};

	CollisionMode mode{};
public:
	CollisionComponent() = default;
	~CollisionComponent() = default;

	void ApplyData(ObjectData::Collision&& data);

	CollisionLayer GetDefaultCollisionMask(CollisionLayer layer);
};
