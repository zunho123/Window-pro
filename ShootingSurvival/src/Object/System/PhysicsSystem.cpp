#include "pch.h"
#include "Object/Physics/CollisionPair.h"
#include "Object/Component/TransformComponent.h"
#include "Object/Component/RigidBodyComponent.h"
#include "Object/System/PhysicsSystem.h"

#include "Object/Physics/BoundingGeometry.h"

#include "Scene/World/World.h"



void ProcessGravity::operator()
(
	RigidBodyComponent& rigidBody,
	float ft
)
{
	rigidBody.velocity.y += 980.f * rigidBody.gravityScale * ft;
}

void ProcessVelocity::operator()
(
	RigidBodyComponent& rigidBody,
	TransformComponent& transform,
	float ft
)
{
	transform.pos += rigidBody.velocity * ft;
}

void PhysicsSystem::PreUpdate
(
	World& world,
	double ft
)
{

	float frameTime = static_cast<float>(ft);
	world.ForEachActive<RigidBodyComponent>(
		[&](ObjectID id, RigidBodyComponent& rigidBody)
		{
			if(rigidBody.type == BodyType::Dynamic)
			{
				_processGravity(rigidBody,frameTime);
			}
		}
	);

	world.ForEachActive<RigidBodyComponent, TransformComponent>
	(
		[&](ObjectID id, RigidBodyComponent& rigidBody,
			TransformComponent& transform)
		{
			if(rigidBody.type == BodyType::Dynamic)
			{
				_processVelocity(rigidBody, transform, frameTime);
			}
		}
	);

}

void CollisionResolver::operator()
(
	World& world,
	const CollisionPair& pair
)
{
	auto lhsAABB = std::get_if<Bounding::AABB>(&pair.lhsCollision->payload);
	auto rhsAABB = std::get_if<Bounding::AABB>(&pair.rhsCollision->payload);

	if (!lhsAABB || !rhsAABB)
		return;

	auto worldLhs = BoundingGeometry::ComputeWorldAABB(*lhsAABB, *pair.lhsTransform);
	auto worldRhs = BoundingGeometry::ComputeWorldAABB(*rhsAABB, *pair.rhsTransform);

	Vector2<float> mtv = _computeAABBMTV(worldLhs, worldRhs);

	if (mtv.x == 0.f && mtv.y == 0.f)
		return;

	float lhsInv = 0.f;
	float rhsInv = 0.f;

	if (pair.lhsRigid && pair.lhsRigid->type == BodyType::Dynamic)
		lhsInv = pair.lhsRigid->invMass;

	if (pair.rhsRigid && pair.rhsRigid->type == BodyType::Dynamic)
		rhsInv = pair.rhsRigid->invMass;

	float invSum = lhsInv + rhsInv;

	if (invSum <= std::numeric_limits<float>::epsilon())
		return;

	pair.lhsTransform->pos += mtv * (lhsInv / invSum);
	pair.rhsTransform->pos -= mtv * (rhsInv / invSum);

	if (std::fabsf(mtv.x) > 0.f)
	{
		if (pair.lhsRigid && pair.lhsRigid->type == BodyType::Dynamic)
			pair.lhsRigid->velocity.x = 0.f;
		if (pair.rhsRigid && pair.rhsRigid->type == BodyType::Dynamic)
			pair.rhsRigid->velocity.x = 0.f;
	}
	else if(std::fabsf(mtv.y) > 0.f)
	{
		if (pair.lhsRigid && pair.lhsRigid->type == BodyType::Dynamic)
			pair.lhsRigid->velocity.y = 0.f;
		if (pair.rhsRigid && pair.rhsRigid->type == BodyType::Dynamic)
			pair.rhsRigid->velocity.y = 0.f;
	}

	auto* lhsState = world.TryGetComponent<CollisionStateComponent>(pair.lhs);
	auto* rhsState = world.TryGetComponent<CollisionStateComponent>(pair.rhs);

	if (mtv.y < 0.f)
	{
		if(lhsState)
		{
			lhsState->collideFloor = true;
		}
		if (rhsState)
		{
			rhsState->collideCeil = true;
		}
	}
	else if (mtv.y > 0.f)
	{
		if (lhsState)
		{
			lhsState->collideCeil = true;
		}
		if (rhsState)
		{
			rhsState->collideFloor = true;
		}
	}
	else if (mtv.x != 0.f)
	{
		if (lhsState)
		{
			lhsState->collideWall = true;
		}
		if (rhsState)
		{
			rhsState->collideWall = true;
		}
	}
}

void PhysicsSystem::Update
(
	World& world,
	std::span<const CollisionPair> collisionPairs
)
{
	for (const auto& collisionPair : collisionPairs)
	{
		if (collisionPair.canResolve)
		{
			_resolveCollision(world,collisionPair);
		}
		else if (collisionPair.canTrigger)
		{
			// Trigger Event 
		}
	}
}

Vector2<float> ComputeAABBMTV::operator()
(
	const Rect2<float>& lhs, 
	const Rect2<float>& rhs
)
{
	float overlapX = std::min(lhs.max.x, rhs.max.x) - std::max(lhs.min.x, rhs.min.x);
	float overlapY = std::min(lhs.max.y, rhs.max.y) - std::max(lhs.min.y, rhs.min.y);
	if (overlapX <= 0.f || overlapY <= 0.f)
		return Vector2<float>{0, 0};

	Vector2<float> lhsCenter = (lhs.min + lhs.max) * 0.5f;
	Vector2<float> rhsCenter = (rhs.min + rhs.max) * 0.5f;

	if (overlapX < overlapY)
	{
		if (lhsCenter.x < rhsCenter.x)
		{
			return Vector2<float>{-overlapX, 0.f};
		}
		else
		{
			return Vector2<float>{overlapX, 0.f};
		}
	}
	else
	{
		if (lhsCenter.y < rhsCenter.y)
		{
			return Vector2<float>{0.f, -overlapY};
		}
		else
		{
			return Vector2<float>{0.f, overlapY};
		}
	}
}

