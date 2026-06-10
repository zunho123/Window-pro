#pragma once
#include "Resource/ResourceTypes.h"
enum class LoadResult
{
	Undefined,
	Ok,
	Fail,
	Duplicate
};

enum class LoadType
{
	ResourceTable,
	Definition,
	WeaponTable,
	EnemyTable
};

using LoadFormat = std::variant<
	std::monostate,
	LoadType,
	Resource::Type
>;