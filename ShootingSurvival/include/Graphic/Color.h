#pragma once
struct Color3I
{
	uint8 r{}, g{}, b{};
public:
	constexpr Color3I() = default;
	constexpr Color3I(uint8 r, uint8 g, uint8 b)
		: 
		r{ r },
		g{ g },
		b{ b }
	{
	}

	constexpr explicit Color3I(const std::array<uint8,3>& rhs)
		:
		r{rhs[0]},
		g{rhs[1]},
		b{rhs[2]}
	{
	}

	constexpr Color3I& operator= (const std::array<uint8, 3>& rhs)
	{
		r = rhs[0];
		g = rhs[1];
		b = rhs[2];

		return *this;
	}
};

struct Color4I
{
	uint8 r{}, g{}, b{}, a{255};
public:
	constexpr Color4I() = default;
	constexpr Color4I(uint8 r, uint8 g, uint8 b, uint8 a = 255)
		:
		r{ r },
		g{ g },
		b{ b },
		a{ a }
	{
	}
	constexpr explicit Color4I(const std::array<uint8, 4>& rhs)
		:
		r{rhs[0]},
		g{rhs[1]},
		b{rhs[2]},
		a{rhs[3]}
	{
	}

	constexpr Color4I& operator= (const std::array<uint8, 4>& rhs)
	{
		r = rhs[0];
		g = rhs[1];
		b = rhs[2];
		a = rhs[3];

		return *this;
	}
	uint32 ConvertToGDIRawBGRA() const
	{
		return a << 24 | r << 16 | g << 8 | b;
	}
};

struct Color3F
{
	float r{}, g{}, b{};
public:
	constexpr Color3F() = default;
	constexpr Color3F(float r, float g, float b)
		:
		r{ r },
		g{ g },
		b{ b }
	{
	}
};

struct Color4F
{
	float r{}, g{}, b{}, a{ 1.f };
public:
	constexpr Color4F() = default;
	constexpr Color4F(float r, float g, float b, float a = 1.f)
		:
		r{ r },
		g{ g },
		b{ b },
		a{ a }
	{
	}
};

struct BGRAFormat
{
	uint8 b{}, g{}, r{}, a{ 255 };
public:
	constexpr BGRAFormat() = default;
	constexpr BGRAFormat(uint8 b, uint8 g, uint8 r, uint8 a = 255)
		:
		b{ b },
		g{ g },
		r{ r },
		a{ a }
	{
	}
	constexpr BGRAFormat(const Color3I& color)
		:
		b{color.b},
		g{color.g},
		r{color.r},
		a{255}
	{
	}

	constexpr BGRAFormat(const Color4I& color)
		:
		b{color.b},
		g{color.g},
		r{color.r},
		a{color.a}
	{
	}

	uint32 Export() const
	{
		return a << 24 | r << 16 | g << 8 | b;
	}
};

namespace Colors
{
	inline constexpr Color4I Transparent4I = Color4I{ 0,0,0,0 };
	inline constexpr Color4F Transparent4F = Color4F{ 0.f,0.f,0.f,0.f };

	inline constexpr Color3I Red3I = Color3I{ 255,0,0 };
	inline constexpr Color4I Red4I = Color4I{ 255,0,0,255 };
	inline constexpr Color3F Red3F = Color3F{ 1.f,0.f,0.f };
	inline constexpr Color4F Red4F = Color4F{ 1.f,0.f,0.f,1.f };

	inline constexpr Color3I Green3I = Color3I{ 0,255,0 };
	inline constexpr Color4I Green4I = Color4I{ 0,255,0,255 };
	inline constexpr Color3F Green3F = Color3F{ 0.f,1.f,0.f };
	inline constexpr Color4F Green4F = Color4F{ 0.f,1.f,0.f,1.f };

	inline constexpr Color3I Blue3I = Color3I{ 0,0,255 };
	inline constexpr Color4I Blue4I = Color4I{ 0,0,255,255 };
	inline constexpr Color3F Blue3F = Color3F{ 0.f,0.f,1.f };
	inline constexpr Color4F Blue4F = Color4F{ 0.f,0.f,1.f,1.f };

	inline constexpr Color3I Black3I = Color3I{ 0,0,0 };
	inline constexpr Color4I Black4I = Color4I{ 0,0,0,255 };
	inline constexpr Color3F Black3F = Color3F{ 0.f,0.f,0.f };
	inline constexpr Color4F Black4F = Color4F{ 0.f,0.f,0.f,1.f };

	inline constexpr Color3I White3I = Color3I{ 255,255,255 };
	inline constexpr Color4I White4I = Color4I{ 255,255,255,255 };
	inline constexpr Color3F White3F = Color3F{ 1.f,1.f,1.f };
	inline constexpr Color4F White4F = Color4F{ 1.f,1.f,1.f,1.f };
}