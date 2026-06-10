#include "pch.h"
#include "include/Core/Game.h"
#include <crtdbg.h>

void MemLeakCheck()
{
	_CrtDumpMemoryLeaks();
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int)
{
	Game g{};
	if(g.Init(hInstance))
	{
		g.Run();
	}
	::atexit(MemLeakCheck);
	return 0;
}