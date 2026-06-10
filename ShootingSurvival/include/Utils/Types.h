#pragma once

using int8 = std::int8_t;
using int16 = std::int16_t;
using int32 = std::int32_t;
using int64 = std::int64_t;

using uint8 = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;


using Bytes = std::vector<std::byte>;
using ConfigData = std::wstring;

using IWorldModule = class IEngineModule;

template <typename T, typename Variant>
struct is_variant_alternative : std::false_type {};

template <typename T, typename... Types>
struct is_variant_alternative<T, std::variant<Types...>> :
	std::bool_constant<
	(std::is_same_v<std::remove_cvref_t<T>, std::remove_cvref_t<Types>> || ...)
	>
{
};

template <typename T, typename Variant>
inline constexpr bool is_variant_alternative_v =
is_variant_alternative<
	std::remove_cvref_t<T>,
	std::remove_cvref_t<Variant>
>::value;
template <typename T, typename Variant>
concept VariantAlternative = is_variant_alternative_v<
	std::remove_cvref_t<T>, std::remove_cvref_t<Variant>>;
