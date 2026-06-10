#include "pch.h"
#include "Object/Physics/BoundingGeometry.h"
#include "Object/Component/TransformComponent.h"

Rect2<float> BoundingGeometry::ComputeWorldAABB
(
    const Bounding::AABB& aabb, 
    const TransformComponent& transform
)
{
    if (aabb.localOverride)
    {
        Vector2<float> min{ aabb.localOverride->min.x * transform.size.x,
        aabb.localOverride->min.y * transform.size.y};
        Vector2<float> max{ aabb.localOverride->max.x * transform.size.x,
        aabb.localOverride->max.y * transform.size.y };
        return Rect2<float>{
            transform.pos + min,
            transform.pos + max
        };
    }
    else
    {
        Vector2<float> halfSize{ transform.size * 0.5f };
        return Rect2<float>{
            transform.pos - halfSize,
            transform.pos + halfSize
        };
    }
}

Bounding::Segment2D BoundingGeometry::ComputeWorldSegment2D
(
    const Bounding::Segment2D& segment, 
    const TransformComponent& transform
)
{
    Bounding::Segment2D ret{};
    ret.start = transform.pos + segment.start;
    ret.end = transform.pos + segment.end;
    
    return ret;
}


