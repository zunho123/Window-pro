#include "pch.h"
#include "IEngineModule.h"
#include "Core/Event/EventDataImpl/WindowEventData.h"

#include "Core/WindowMgr.h"
#include "resource.h"

DWORD windowStyle{ WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX };
WindowMgr::WindowMgr()
	: 
	IEngineModule(),
	hWnd{ nullptr }, 
	focusOnWindow{true},
	lastWindowFocus{true},
	accumulatedFrameTime{.0}
{
}

WindowMgr::~WindowMgr()
{
}

void WindowMgr::Init(const Vector2<LONG>& config)
{
	resolution = config;
	scale = Vector2<float>{ 1.f,1.f };
}

void WindowMgr::CreateGameWindow(HINSTANCE hInstance)
{
	WNDCLASSEXW wndClass{};
	wndClass.cbSize = sizeof(WNDCLASSEXW);
	wndClass.hInstance = hInstance;
	wndClass.lpszClassName = L"MainWindow";
	wndClass.lpfnWndProc = WindowMgr::WndProcEntry;
	wndClass.lpszMenuName = MAKEINTRESOURCEW(IDR_MENU1);

	RegisterClassEx(&wndClass);
	RECT winRect{ 0,0, resolution.x, resolution.y };
	AdjustWindowRect(&winRect, windowStyle, TRUE);
	hWnd = CreateWindowExW(NULL, L"MainWindow", L"Shooting Survival",
		windowStyle, CW_USEDEFAULT, CW_USEDEFAULT,
		winRect.right - winRect.left, winRect.bottom - winRect.top,
		NULL, NULL, hInstance, this);

	ShowWindow(hWnd, SW_NORMAL);
}

void WindowMgr::AccumulateFrameTime(double frameTime)
{
	accumulatedFrameTime += frameTime;
}
void WindowMgr::Update(double frameTime, uint64 fps)
{
	if(accumulatedFrameTime >= 1.f)
	{
		auto caption = std::format(L"Shooting Survival / FPS : {}, FrameTime : {:.5f}ms", fps, frameTime * 1000.f);
		SetWindowTextW(hWnd, caption.c_str());
		accumulatedFrameTime -= 1.f;
	}
}

bool WindowMgr::ProcessWindowEvent()
{
	MSG msg;
	while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE))
	{
		if (msg.message == WM_QUIT)
			return false;

		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	return true;
}

LRESULT WindowMgr::WndProcEntry(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	if (Msg == WM_CREATE)
	{
		LONG_PTR pThis = reinterpret_cast<LONG_PTR>(reinterpret_cast<LPCREATESTRUCTW>(lParam)->lpCreateParams);
		SetWindowLongPtrW(hWnd, GWLP_USERDATA, pThis);
	}
	else if (WindowMgr* pThis = reinterpret_cast<WindowMgr*>(GetWindowLongPtr(hWnd, GWLP_USERDATA)))
	{
		return pThis->WndProc(hWnd, Msg, wParam, lParam);
	}
	return DefWindowProcW(hWnd, Msg, wParam, lParam);
}

void WindowMgr::UpdateResolution(LONG scrX, LONG scrY)
{
	if (resolution.x == scrX && resolution.y == scrY) return;
	resolution.x = scrX;
	resolution.y = scrY;
	RECT targetRect{ 0,0,scrX,scrY };
	RECT winRect;
	GetWindowRect(hWnd, &winRect);
	AdjustWindowRect(&targetRect, windowStyle, TRUE);
	Vector2<LONG> targetSize{ targetRect.right - targetRect.left,
	targetRect.bottom - targetRect.top };
	MoveWindow(hWnd, winRect.left, winRect.top,
		targetSize.x,
		targetSize.y, TRUE);

	GetClientRect(hWnd, &winRect);
	PublishSystemEvent(
		Event::Create()
		.Subscribers(
			EventSubscriber::Graphic,
			EventSubscriber::Game,
			EventSubscriber::SceneMgr,
			EventSubscriber::World
		)
		.Action(EventAction::Notify)
		.Code(EventCode::WindowResolution)
		.Data(WindowEventData{ 
			EventData::WindowResolution::Create()
			.LogicalSize(Vector2<LONG>{scrX,scrY})
			.ClientSize(Vector2<LONG>{winRect.right, winRect.bottom})
			})
		.Issue(EventSubscriber::WindowMgr)
	);
}
LRESULT WindowMgr::WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	switch (Msg)
	{
	case WM_DESTROY:
	{
		PostQuitMessage(0);
		return 0;
	}
	case WM_COMMAND:
	{
		switch (wParam)
		{
			// TODO : switch Resolution
		case ID_RESOLUTION_1280X720:
		{
			UpdateResolution(1280, 720);
			break;
		}
		case ID_RESOLUTION_1440:
		{
			UpdateResolution(1440, 810);
			break;
		}
		case ID_RESOLUTION_1600X900:
		{
			UpdateResolution(1600, 900);
			break;
		}
		}
		break;
	}
	case WM_ENTERSIZEMOVE:
	{
		focusOnWindow = false;
		break;
	}
	case WM_EXITSIZEMOVE:
	{
		focusOnWindow = true;
		break;
	}
	case WM_KILLFOCUS:
	{
		focusOnWindow = false;
		break;
	}
	case WM_ACTIVATE:
	{
		switch (LOWORD(wParam))
		{
		case WA_ACTIVE:
		case WA_CLICKACTIVE:
		{
			focusOnWindow = true;
			break;
		}
		case WA_INACTIVE:
		{
			focusOnWindow = false;
			break;
		}
		}
	}
	}
	return DefWindowProcW(hWnd, Msg, wParam, lParam);
}

void WindowMgr::OnEvent(Event& event)
{
	const EventCode code = event.code();
	const EventAction action = event.action();

	switch (code)
	{
	case EventCode::WindowResolution:
	{
		if (action == EventAction::Query)
		{
			RECT winRect;
			GetClientRect(hWnd, &winRect);
			PublishSystemEvent(
				Event::Create()
				.Subscribers(event.publisher())
				.Action(EventAction::Response)
				.Code(EventCode::WindowResolution)
				.Data(WindowEventData{
					EventData::WindowResolution::Create()
				.LogicalSize(resolution)
				.ClientSize(Vector2<LONG>{winRect.right, winRect.bottom} )}
				)
				.Issue(EventSubscriber::WindowMgr)
			);
		}
		break;
	}
	}
}
