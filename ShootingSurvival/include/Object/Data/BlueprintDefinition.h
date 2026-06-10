#pragma once
#include "Parse/Data/ObjectDefinition.h"

#include <unordered_map>
#include <string>
struct BlueprintDefinition
{
	ObjectDefinition definition{};
	bool isDisposable{ false };

	BlueprintDefinition() = default;
	~BlueprintDefinition() = default;

	BlueprintDefinition(ObjectDefinition&&, bool);
};

using BlueprintDefinitionTable = std::unordered_map<std::wstring, BlueprintDefinition>;
