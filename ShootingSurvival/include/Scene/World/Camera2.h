#pragma once
class Camera2
{
	bool isMain{ false };
	// Camera Center in world
	Vector2<float> _worldPos{};
	// client size
	Vector2<LONG> _viewport{};

	float _zoom{ 1.f };
	float _rotation{ 0.f };
public:
	void PlaceAt(const Vector2<float>& worldPos)
	{
		_worldPos = worldPos;
	}
	void ResizeViewport(const Vector2<LONG>& viewPort)
	{
		_viewport = viewPort;
	}
	void ZoomTo(float zoomScale)
	{
		_zoom = std::max(zoomScale, 0.005f);
	}
	void RotateTo(float angle)
	{
		_rotation = angle;
	}

	Vector2<float> ProjectPosToScreen(const Vector2<float>& worldPos) const
	{
		const Vector2<float> screenCenter{
			static_cast<float>(_viewport.x) * 0.5f,
			static_cast<float>(_viewport.y) * 0.5f
		};

		return Vector2<float>{
			(worldPos.x - _worldPos.x) * _zoom + screenCenter.x,
			(worldPos.y - _worldPos.y) * _zoom + screenCenter.y
		};
	}

	Vector2<float> ProjectSizeToScreen(const Vector2<float>& worldSize) const
	{
		return Vector2<float>{
			worldSize.x* _zoom,
				worldSize.y* _zoom
		};
	}
	Vector2<float> ProjectPosToWorld(const Vector2<float>& screenPos) const
	{
		const Vector2<float> screenCenter{
			static_cast<float>(_viewport.x) * 0.5f,
			static_cast<float>(_viewport.y) * 0.5f
		};

		return Vector2<float> {
			(screenPos.x - screenCenter.x) / _zoom + _worldPos.x,
			(screenPos.y - screenCenter.y) / _zoom + _worldPos.y
		};
	}

	Vector2<float> ProjectSizeToWorld(const Vector2<float>& screenSize) const
	{
		return Vector2<float>{
			screenSize.x / _zoom,
			screenSize.y / _zoom
		};
	}
	bool IsCulledByViewportProjection(const Vector2<float>& worldCenter, const Vector2<float>& worldSize) const
	{
		const auto screenCenter = ProjectPosToScreen(worldCenter);
		const auto screenSize = ProjectSizeToScreen(worldSize);

		const float halfWidth{ screenSize.x * 0.5f };
		const float halfHeight{ screenSize.y * 0.5f };

		return screenCenter.x + halfWidth < 0.f
			|| screenCenter.x - halfWidth > static_cast<float>(_viewport.x)
			|| screenCenter.y + halfHeight < 0.f
			|| screenCenter.y - halfHeight > static_cast<float>(_viewport.y);
	}

	bool IsSegmentCulledByViewportProjection(
		const Vector2<float>&worldStart, 
		const Vector2<float>& worldEnd,
		float width
		) const
	{
		const auto s0 = ProjectPosToScreen(worldStart);
		const auto s1 = ProjectPosToScreen(worldEnd);

		const float margin{ std::max(1.0f, width * 0.5f) };
		
		const float minX = std::min(s0.x, s1.x) - margin;
		const float maxX = std::max(s0.x, s1.x) + margin;
		const float minY = std::min(s0.y, s1.y) - margin;
		const float maxY = std::max(s0.y, s1.y) + margin;

		return maxX < 0.f
			|| minX > static_cast<float>(_viewport.x)
			|| maxY < 0.f
			|| minY > static_cast<float>(_viewport.y);
	}
};
