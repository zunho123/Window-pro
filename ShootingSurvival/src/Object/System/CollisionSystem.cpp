#include "pch.h"
#include "Object/System/CollisionSystem.h"

#include "Object/Physics/CollisionTypes.h"

#include "Object/Physics/BoundingGeometry.h"

#include "Object/Component/CollisionComponent.h"
#include "Object/Component/TransformComponent.h"
#include "Object/Component/RigidBodyComponent.h"

#include "Scene/World/World.h"

bool CanCollide::operator()
(
	const CollisionComponent& lhs,
	const CollisionComponent& rhs
	)
{
	return Contains(lhs.mask, rhs.layer) &&
		Contains(rhs.mask, lhs.layer);
}

IntersectionResult QueryIntersection::operator()(const CollidableObject& lhs, const CollidableObject& rhs)
{
	return std::visit(
		[&](const auto& lhsPayload, const auto& rhsPayload)
		-> IntersectionResult
		{
			return this->Intersects(lhsPayload, *lhs.transform, rhsPayload, *rhs.transform);
		}
		,
		lhs.collision->payload, rhs.collision->payload);
}

IntersectionResult
QueryIntersection::Intersects
(
	const Bounding::Segment2D& lhs,
	const TransformComponent& lhsTransform,
	const Bounding::AABB& rhs,
	const TransformComponent& rhsTransform
) const
{
	Bounding::Segment2D worldLhs{ BoundingGeometry::ComputeWorldSegment2D(lhs, lhsTransform)};
	Rect2<float> worldRhs{ BoundingGeometry::ComputeWorldAABB(rhs, rhsTransform) };
	
	// Testing Segment AABB
	// From : Real-Time Collision Detection (Christer Ericson, 2004)
	
	float tMin = 0.f;
	float tMax = 1.f;

	Vector2<float> p = worldLhs.start;
	Vector2<float> d = worldLhs.end - worldLhs.start;
	const Rect2<float>& a = worldRhs;
	for (int i = 0; i < 2; ++i)
	{
		if (std::fabsf(d[i]) < std::numeric_limits<float>::epsilon())
		{
			if (p[i] < a.min[i]
				|| p[i] > a.max[i])
				return IntersectionResult{};
		}
		else
		{
			float ood = 1.f / d[i];
			float t1 = (a.min[i] - p[i]) * ood;
			float t2 = (a.max[i] - p[i]) * ood;

			if (t1 > t2) std::swap(t1, t2);

			tMin = std::max(tMin, t1);
			tMax = std::min(tMax, t2);

			if (tMin > tMax) return IntersectionResult{};
		}
	}

	Vector2<float> q = p + d * tMin;

	return IntersectionResult{ true, q, tMin };
}

IntersectionResult
QueryIntersection::Intersects
(
	const Bounding::AABB& lhs,
	const TransformComponent& lhsTransform,
	const Bounding::Segment2D& rhs,
	const TransformComponent& rhsTransform
) const
{
	return Intersects(rhs, rhsTransform, lhs, lhsTransform);
}

IntersectionResult
QueryIntersection::Intersects
(
	const Bounding::AABB& lhs,
	const TransformComponent& lhsTransform,
	const Bounding::AABB& rhs,
	const TransformComponent& rhsTransform
) const
{
	Rect2<float> worldLhs = BoundingGeometry::ComputeWorldAABB(lhs, lhsTransform);
	Rect2<float> worldRhs = BoundingGeometry::ComputeWorldAABB(rhs, rhsTransform);

	IntersectionResult ret{};
	ret.hit = worldLhs.max[0] > worldRhs.min[0]
		&& worldLhs.min[0] < worldRhs.max[0]
		&& worldLhs.max[1] > worldRhs.min[1]
		&& worldLhs.min[1] < worldRhs.max[1];
	return ret;
}

std::vector<CollisionPair>
CheckCollision::operator()
(
	World& world,
	const std::vector<CollidableObject>& objects
)
{
	std::vector<CollisionPair> ret{};
	size_t objectCount = objects.size();

	ret.reserve(objectCount);
	// O(N^2) loop

	for (size_t i = 0; i < objectCount; ++i)
	{
		for (size_t j = i + 1; j < objectCount; ++j)
		{

			auto& lhs = objects[i];
			auto& rhs = objects[j];

			if (!_canCollide(*lhs.collision, *rhs.collision))
				continue;
			
			// General Intersection Algorithm
			IntersectionResult result = _queryIntersection(lhs, rhs);
			if (!result.hit)
				continue;

			// TODO : Find Target ObjectID
			auto* lhsRigid = world.TryGetComponent<RigidBodyComponent>(lhs.id);
			auto* rhsRigid = world.TryGetComponent<RigidBodyComponent>(rhs.id);
			
			bool bothSolid = (lhs.collision->mode == CollisionMode::Solid
				&& rhs.collision->mode == CollisionMode::Solid);

			bool lhsDynamic = (lhsRigid && lhsRigid->type == BodyType::Dynamic);
			bool rhsDynamic = (rhsRigid && rhsRigid->type == BodyType::Dynamic);

			bool canResolve = bothSolid && (lhsDynamic || rhsDynamic);
			bool canTrigger = !bothSolid;

			if (!canResolve && !canTrigger)
				continue;
			CollisionPair pair{};

			pair.lhs = lhs.id;
			pair.rhs = rhs.id;
			pair.lhsCollision = lhs.collision;
			pair.rhsCollision = rhs.collision;
			pair.lhsTransform = lhs.transform;
			pair.rhsTransform = rhs.transform;
			pair.lhsRigid = lhsRigid;
			pair.rhsRigid = rhsRigid;
			pair.canResolve = canResolve;
			pair.canTrigger = canTrigger;

			pair.q = result.q;
			pair.t = result.t;

			ret.push_back(std::move(pair));
		}
	}

	return ret;
}

void CollisionSystem::Update(World& world)
{
	_collidableObjects.clear();
	_collisonPairs.clear();

	world.ForEachActive<RigidBodyComponent, CollisionComponent, TransformComponent>
	(
		[&](ObjectID id, RigidBodyComponent& rigidBody, CollisionComponent& collision,
			TransformComponent& transform)
		{
			if (rigidBody.type != BodyType::Dynamic)
			{
				rigidBody.invMass = 0.f;
				rigidBody.mass = 0.f;
				return;
			}
			
			if (!rigidBody.dirtyMass)
				return;

			_computeMass(rigidBody, collision, transform);
			rigidBody.dirtyMass = false;
		}
	);

	world.ForEachActive<CollisionComponent, TransformComponent>
	(
		[&](ObjectID id, CollisionComponent& collision, TransformComponent& transform)
		{
			_collidableObjects.emplace_back(id, &collision, &transform);
		}
	);

	if (_collidableObjects.empty())
		return;
	_collisonPairs = _checkCollision(world, _collidableObjects);
}

void ComputeMass::operator()
(
	RigidBodyComponent& rigidBody,
	CollisionComponent& collision,
	TransformComponent& transform
)
{
	auto massFormula = [&](const auto& bounding)
	{
		using BoundingType = std::remove_cvref_t<decltype(bounding)>;
		if constexpr (std::same_as<BoundingType, Bounding::AABB>)
		{
			if (bounding.localOverride)
			{
				rigidBody.mass = bounding.localOverride->area() *
					rigidBody.density;
			}
			else
			{
				rigidBody.mass = transform.size.x * transform.size.y *
					rigidBody.density;
			}
		}
		else
		{
			return;
		}

	};

	std::visit(massFormula, collision.payload);
	if(rigidBody.mass > std::numeric_limits<float>::epsilon())
	{
		rigidBody.invMass = 1.f / rigidBody.mass;
	}
	else
	{
		rigidBody.invMass = 0.f;
	}

}

