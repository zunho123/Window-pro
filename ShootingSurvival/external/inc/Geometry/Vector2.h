#pragma once
template <typename Ty>
concept Real = std::is_arithmetic_v<Ty>;
template <Real T>
struct Vector2
{
	T x, y;
public:
	Vector2()
		:
		x{ static_cast<T>(0) },
		y{ static_cast<T>(0) }
	{
	}
	Vector2(T x, T y)
		: 
		x{ x }, 
		y{ y }
	{
	}

	explicit Vector2(const std::array<T, 2>& rhs)
		:
		x{rhs[0]},
		y{rhs[1]}
	{
	}
	Vector2(const Vector2&) = default;
	Vector2& operator= (const Vector2& rhs)
	{
		if (this == &rhs) return *this;
		x = rhs.x;
		y = rhs.y;
		return *this;
	}

	Vector2& operator= (const std::array<T, 2>& rhs)
	{
		x = rhs[0];
		y = rhs[1];

		return *this;
	}

	Vector2(Vector2&&) noexcept = default;
	Vector2& operator= (Vector2&& rhs) noexcept
	{
		if (this == &rhs) return *this;
		x = rhs.x;
		y = rhs.y;
		rhs.x = static_cast<T>(0);
		rhs.y = static_cast<T>(0);
		return *this;
	}

	bool operator== (const Vector2<T>& rhs) const
	{
		return (x == rhs.x && y == rhs.y);
	}

	bool operator!= (const Vector2<T>& rhs) const
	{
		return !(*this == rhs);
	}
	T& operator[](size_t idx)
	{
		assert(idx < 2 && "index out of range");
		return (idx == 0) ? x : y;
	}

	const T& operator[](size_t idx) const 
	{
		assert(idx < 2 && "index out of range");
		return (idx == 0) ? x : y;
	}

	static Vector2 Zero()
	{
		return Vector2<T>{};
	}
};

template <Real T>
Vector2<T>& operator+= (Vector2<T>& v0, const Vector2<T>& v1)
{
	v0.x += v1.x;
	v0.y += v1.y;

	return v0;
}

template<Real T>
Vector2<T>& operator-= (Vector2<T>& v0, const Vector2<T>& v1)
{
	v0.x -= v1.x;
	v0.y -= v1.y;

	return v0;
}

template<Real T>
Vector2<T>& operator*= (Vector2<T>& v0, T scalar)
{
	v0.x *= scalar;
	v0.y *= scalar;

	return v0;
}

template <Real T>
Vector2<T>& operator/= (Vector2<T>& v0, T scalar)
{
	if (scalar != static_cast<T>(0))
	{
		T reverseMult{ static_cast<T>(1) / scalar };
		v0 *= reverseMult;
	}
	else
	{
		v0.x = static_cast<T>(0);
		v0.y = static_cast<T>(0);
	}
	return v0;
}

template <Real T>
Vector2<T> operator+ (const Vector2<T>& v0, const Vector2<T>& v1)
{
	Vector2<T> tmp{ v0 };
	tmp += v1;
	return tmp;
}

template <Real T>
Vector2<T> operator- (const Vector2<T>& v0, const Vector2<T>& v1)
{
	Vector2<T> tmp{ v0 };
	tmp -= v1;
	return tmp;
}

template <Real T>
Vector2<T> operator* (const T& k, const Vector2<T>& v)
{
	Vector2<T> tmp{ v };
	tmp *= k;
	return tmp;
}

template <Real T>
Vector2<T> operator* (const Vector2<T>& v, const T& k)
{
	Vector2<T> tmp{ v };
	tmp *= k;
	return tmp;
}

//

template <Real T>
T Dot(const Vector2<T>& v0, const Vector2<T>& v1)
{
	return v0.x * v1.x + v0.y * v1.y;
}

template <Real T>
T Magnitude(const Vector2<T>& v0)
{
	// TODO : Make Vector2 robust
	return std::sqrt(v0.x * v0.x + v0.y * v0.y);
}
template <Real T>
Vector2<T> Normal(const Vector2<T>& v0)
{
	T mag{ Magnitude(v0) };
	// TODO : Make Comparision Epsilon if T is floating point.
	if (mag == 0)
		return Vector2<T>{};
	return Vector2<T>{ v0.x / mag, v0.y / mag };
}

template <Real T>
void Normalize(Vector2<T>& v0)
{
	T mag{ Magnitude(v0) };
	// TODO : Make Compare Epsilon if T is floating point.
	if (mag == 0)
		return;
	v0.x /= mag;
	v0.y /= mag;
}
