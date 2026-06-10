#pragma once
#include <ranges>
#include <string>
#include <sstream>
#include <string_view>

#include "Utils/Types.h"
#include "ParserUtil.h"

enum class ParseType
{
	Config,
	Scene,
	ResourceTable,
	Define,
	Animation
};

template <ParseType type>
constexpr inline bool is_non_specialized_parse_type_v = false;
template <ParseType type>
class Parser
{
	static_assert(is_non_specialized_parse_type_v<type>, "Each ParseType requires specialized Parser!");
	Parser() = delete;
};
