#include "pch.h"
#include "Core/IO/InputSnapshot.h"

bool InputSnapshot::IsHoldOrDown(int vKey) const
{
	return keyStates[vKey] == KeyState::Hold ||
		keyStates[vKey] == KeyState::Down;
}

bool InputSnapshot::IsHold(int vKey) const
{
	return keyStates[vKey] == KeyState::Hold;
}

bool InputSnapshot::IsDown(int vKey) const
{
	return keyStates[vKey] == KeyState::Down;
}

bool InputSnapshot::IsUp(int vKey) const
{
	return keyStates[vKey] == KeyState::Up;
}
