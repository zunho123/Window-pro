#pragma once

#include "ObjectDefinition.h"

struct SceneData
{
	using FileTable = std::unordered_map<std::wstring, std::wstring>;
	FileTable _resourceTables{};
	FileTable _fontTable{};
	ComponentDefinition::Camera _mainCamera{};
	FileTable _definitions{};
public:
	SceneData() = default;
	~SceneData() = default;
};

