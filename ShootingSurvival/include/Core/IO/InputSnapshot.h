#pragma once
#include "InputKeys.h"

struct InputSnapshot
{
	std::array<KeyState, 256> keyStates{};
	Vector2<LONG> mousePos{};
public:
	explicit InputSnapshot(const std::array<KeyState, 256>& keyStates,
		const Vector2<LONG>& mousePos)
		:
		keyStates{ keyStates },
		mousePos{ mousePos }
	{
	}

	bool IsHoldOrDown(int vKey) const;
	bool IsHold(int vKey) const;
	bool IsDown(int vKey) const;
	bool IsUp(int vKey) const;
};
