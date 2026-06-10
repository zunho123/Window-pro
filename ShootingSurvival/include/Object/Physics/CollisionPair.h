#pragma once

#include "CollisionTypes.h"

struct CollisionPair
{
	ObjectID lhs{};
	ObjectID rhs{};

	// Segment Collision Result
	Vector2<float> q{};
	float t{-1.f};

	bool canResolve{};
	bool canTrigger{};

	struct CollisionComponent* lhsCollision{};
	struct CollisionComponent* rhsCollision{};

	struct TransformComponent* lhsTransform{};
	struct TransformComponent* rhsTransform{};

	struct RigidBodyComponent* lhsRigid{};
	struct RigidBodyComponent* rhsRigid{};
};

