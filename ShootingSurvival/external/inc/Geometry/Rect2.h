#pragma once
template <Real T>
struct Rect2
{
	Vector2<T> min{};
	Vector2<T> max{};
public:
	constexpr Rect2() = default;
	~Rect2() = default;
	constexpr Rect2(const Rect2&) = default;
	constexpr Rect2& operator= (const Rect2&) = default;
	constexpr Rect2(Rect2&&) noexcept = default;
	constexpr Rect2& operator= (Rect2&&) noexcept = default;
	constexpr Rect2(const Vector2<T>& v0, const Vector2<T>& v1)
		:
		min
		{
		std::min(v0.x, v1.x),
		std::min(v0.y, v1.y)
		},
		max
		{
			std::max(v0.x, v1.x),
			std::max(v0.y, v1.y)
		}
	{
	}

	constexpr T height() const noexcept
	{
		return max.y - min.y;
	}

	constexpr T width() const noexcept
	{
		return max.x - min.x;
	}

	constexpr Vector2<T> size() const noexcept
	{
		return Vector2<T>{max.x - min.x, max.y - min.y};
	}

	constexpr T area() const noexcept
	{
		return (max.x - min.y) * (max.y - min.y);
	}
public:
	friend bool operator== (const Rect2<T>& a, const Rect2<T>& b)
	{
		return a.min == b.min && a.max == b.max;
	}
	friend bool operator!= (const Rect2<T>& a, const Rect2<T>& b)
	{
		return !(a == b);
	}

	friend bool Intersects(const Rect2<T>& a, const Rect2<T>& b)
	{
		if (a.max.x < b.min.x || a.min.x > b.max.x) return false;
		if (a.max.y < b.min.y || a.min.y > b.max.y) return false;
		return true;
	}
	// Precondition : Intersects(a,b) == true
	friend Rect2<T> Clip(const Rect2<T>& a, const Rect2<T>& b)
	{
		return Rect2<T>
		{
			Vector2<T>{
				std::max(a.min.x, b.min.x),
				std::max(a.min.y, b.min.y)
			},
				Vector2<T>{
				std::min(a.max.x, b.max.x),
				std::min(a.max.y, b.max.y)
			}
		};
	}
};

