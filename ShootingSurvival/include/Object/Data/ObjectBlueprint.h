#pragma once
#include "Object/Data/ObjectData.h"
struct ObjectBlueprint
{
	ObjectData::ComponentList params{};
	bool isDisposable{ false };
};

using BlueprintTable = std::unordered_map<std::wstring, ObjectBlueprint>;