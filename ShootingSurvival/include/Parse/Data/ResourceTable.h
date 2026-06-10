#pragma once
#include "Core/Load/LoadTypes.h"

struct ResourceTable
{
	using FileTable = std::unordered_map<std::wstring, std::wstring>;
	FileTable _bitmaps{};
	FileTable _sounds{};
	// need to parse Animation File
	FileTable _animations{};
	FileTable _fonts{};
};

