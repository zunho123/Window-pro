#pragma once
#include "Object/System/Base/SystemBase.h"

struct TransformComponent;
struct RigidBodyComponent;
struct CollisionComponent;
struct CollisionStateComponent;
struct CollisionPair;

struct ProcessGravity
{
	void operator()
	(
		RigidBodyComponent& rigidBody,
		float ft
	);
};

struct ProcessVelocity
{
	void operator()
	(
	RigidBodyComponent& rigidBody,
	TransformComponent& transform,
	float ft
	);
};

struct ComputeAABBMTV
{
	Vector2<float> operator()
	(
		const Rect2<float>& lhsWorldAABB,
		const Rect2<float>& rhsWorldAABB
	);
};

struct CollisionResolver
{
	ComputeAABBMTV _computeAABBMTV;
	void operator()
	(
		World& world,
		const CollisionPair& pair
	);
};

class PhysicsSystem : public SystemBase
{
	ProcessGravity _processGravity;
	ProcessVelocity _processVelocity;
	CollisionResolver _resolveCollision;
public:
	void PreUpdate
	(
		World&, 
		double ft
	);

	void Update(World&,std::span<const CollisionPair> collisionPairs);
};
