#pragma once
#include "Object/Physics/CollisionTypes.h"
#include "Object/Physics/CollisionPair.h"
#include "Object/System/Base/SystemBase.h"

struct CollisionComponent;
struct TransformComponent;
struct RigidBodyComponent;

template <typename T>
concept BoundingType = is_variant_alternative_v<T, Bounding::Payload>;

struct CanCollide
{
	bool operator()
	(
		const CollisionComponent& lhs,
		const CollisionComponent& rhs
	);
};

struct ComputeMass
{
	void operator()
	(
		RigidBodyComponent& rigidBody,
		CollisionComponent& collision,
		TransformComponent& transform
	);
};

struct CollidableObject
{
	ObjectID id{};

	CollisionComponent* collision{};
	TransformComponent* transform{};
};

struct IntersectionResult
{
	bool hit{ false };

	// only evaluated when intersected with segment.
	// Segment-Segment Intersection is not supported.
	Vector2<float> q{};
	float t{ -1.f };
};

struct QueryIntersection
{
	IntersectionResult operator()
	(
		const CollidableObject& lhs,
		const CollidableObject& rhs
	);

private:
	template<BoundingType Lhs, BoundingType Rhs>
	IntersectionResult Intersects
	(
		const Lhs& lhs,
		const TransformComponent& lhsTransform,
		const Rhs& rhs,
		const TransformComponent& rhsTransform
	) const
	{
		return IntersectionResult{};
	}

	IntersectionResult Intersects
	(
		const Bounding::Segment2D& lhs,
		const TransformComponent& lhsTransform,
		const Bounding::AABB& rhs,
		const TransformComponent& rhsTransform
	) const;
	IntersectionResult Intersects
	(
		const Bounding::AABB& lhs,
		const TransformComponent& lhsTransform,
		const Bounding::Segment2D& rhs,
		const TransformComponent& rhsTransform
	) const;
	IntersectionResult Intersects
	(
		const Bounding::AABB& lhs,
		const TransformComponent& lhsTransform,
		const Bounding::AABB& rhs,
		const TransformComponent& rhsTransform
	) const;
};

struct CheckCollision
{
	CanCollide	 _canCollide;
	QueryIntersection _queryIntersection;
public:

	std::vector<struct CollisionPair> operator()(
		World&,
		const std::vector<CollidableObject>&
	objects);
};
class CollisionSystem : public SystemBase
{
	ComputeMass _computeMass;
	CheckCollision _checkCollision;

	std::vector<CollidableObject> _collidableObjects{};
	std::vector<CollisionPair> _collisonPairs{};
public:
	void Update(World&);
	const std::vector<CollisionPair>& TakePairs() const { return _collisonPairs; }
};
