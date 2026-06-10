#pragma once
#include "InputSnapshot.h"

class InputMgr : public IEngineModule
{
	HWND hWnd;
	std::array<KeyState, 256> keyStates;
	Vector2<LONG> mousePos;
public:
	InputMgr(HWND hWnd);
	~InputMgr();

	virtual void Update(double) override;
	InputSnapshot TakeSnapshot() const;

	void Clear();

	bool isHold(KeyType key)		const;
	bool isDown(KeyType key)		const;
	bool isDownOrHold(KeyType key)	const;
	bool isUp(KeyType key)			const;
	bool isNone(KeyType key)		const;
	bool isUpOrNone(KeyType key)	const;

	Vector2<LONG> MousePos()		const;
};
