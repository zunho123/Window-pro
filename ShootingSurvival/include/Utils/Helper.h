#pragma once

namespace Util
{
	template <std::floating_point Ty>
	constexpr Ty Clamp(Ty t)
	{
		return std::clamp(t, Ty{ 0 }, Ty{ 1 });
	}

	template <std::floating_point Ty>
	constexpr Ty Lerp(Ty st, Ty ed, Ty t)
	{
		return st + (ed - st) * t;
	}
	template<std::floating_point Ty>
	Ty SmoothStep(Ty st, Ty ed, Ty t)
	{

	}
}
