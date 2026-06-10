#include "pch.h"
#include "IEngineModule.h"


#include "Core/IO/InputKeys.h"
#include "Core/IO/InputMgr.h"


InputMgr::InputMgr(HWND hWnd)
	: IEngineModule(), hWnd{ hWnd }, keyStates{
	}
{
}

InputMgr::~InputMgr()
{
}

void InputMgr::Update(double deltaTime)
{
	// Update Keyboard State
	BYTE keys[256];
	if (GetKeyboardState(keys) == FALSE)
	{
		// TODO : Throw Error
	}

	for (int32 i = 0; i < 256; ++i)
	{
		if (keys[i] & 0x80)
		{
			KeyState& state = keyStates[i];
			if (state == KeyState::Down)
				state = KeyState::Hold;
			else if (state == KeyState::None || state == KeyState::Up)
				state = KeyState::Down;
		}
		else
		{
			KeyState& state = keyStates[i];
			if (state == KeyState::Down || state == KeyState::Hold)
				state = KeyState::Up;
			else if (state == KeyState::Up)
				state = KeyState::None;
		}
	}

	// Update Mouse State
	POINT cursorPos;
	GetCursorPos(&cursorPos);
	ScreenToClient(hWnd, &cursorPos);

	mousePos = Vector2<LONG>{ cursorPos.x,cursorPos.y };
}

InputSnapshot InputMgr::TakeSnapshot() const
{
	return InputSnapshot{ keyStates, mousePos };
}
void InputMgr::Clear()
{
	keyStates = std::array<KeyState, 256>{ KeyState::None };

}
bool InputMgr::isHold(KeyType key) const
{
	return keyStates[std::to_underlying(key)] == KeyState::Hold;
}

bool InputMgr::isDown(KeyType key) const
{
	return keyStates[std::to_underlying(key)] == KeyState::Down;
}

bool InputMgr::isDownOrHold(KeyType key) const
{
	return keyStates[std::to_underlying(key)] == KeyState::Hold
		|| keyStates[std::to_underlying(key)] == KeyState::Down;
}

bool InputMgr::isUp(KeyType key) const
{
	return keyStates[std::to_underlying(key)] == KeyState::Up;
}

bool InputMgr::isNone(KeyType key) const
{
	return keyStates[std::to_underlying(key)] == KeyState::None;
}

bool InputMgr::isUpOrNone(KeyType key) const
{
	return keyStates[std::to_underlying(key)] == KeyState::Up
		|| keyStates[std::to_underlying(key)] == KeyState::None;
}

Vector2<LONG> InputMgr::MousePos() const
{
	return mousePos;
}
