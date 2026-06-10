#pragma once
class WindowMgr : public IEngineModule
{
	HWND hWnd;

	Vector2<LONG> resolution;
	Vector2<float> scale;

	double accumulatedFrameTime;

	bool focusOnWindow;
	bool lastWindowFocus;

public:
	WindowMgr();
	~WindowMgr();

	void Init(const Vector2<LONG>&);
	void CreateGameWindow(HINSTANCE hInstance);

	void AccumulateFrameTime(double frameTime);
	void Update(double frameTime, uint64 fps);
	bool ProcessWindowEvent();
	bool IsWindowFocused() const { return focusOnWindow; }
	void CommitFocusChange() { lastWindowFocus = focusOnWindow; }
	bool FocusJustLost() 
	{
		return (!focusOnWindow && lastWindowFocus != focusOnWindow);
	}
	bool FocusJustGained()
	{
		return (focusOnWindow && lastWindowFocus != focusOnWindow);
	}
	static LRESULT CALLBACK WndProcEntry(HWND, UINT, WPARAM, LPARAM);
	LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

	void OnEvent(Event& event) override;
private:
	friend class Game;
	HWND InjectHwnd() const { return hWnd; }
private:
	void UpdateResolution(LONG, LONG);
};
