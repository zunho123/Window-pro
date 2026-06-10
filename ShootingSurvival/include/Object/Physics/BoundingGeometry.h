#pragma once
#include "CollisionTypes.h"
struct TransformComponent;

namespace BoundingGeometry
{
	Rect2<float> ComputeWorldAABB
	(
		const Bounding::AABB& aabb,
		const TransformComponent& transform
	);
	Bounding::Segment2D ComputeWorldSegment2D
	(
		const Bounding::Segment2D& segment,
		const TransformComponent& transform
	);
}