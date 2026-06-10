#pragma once
#include <concepts>
#include <variant>
#include "EventDataType.h"
template <typename T>
concept EventDataFamily = std::derived_from<T, struct EventDataBase>&&
	requires
{
	{T::requiredType} -> std::convertible_to<EventDataType>;
};
struct EventDataBase
{
protected:
	using VariantType = std::variant<std::monostate>;
	EventDataType type;
public:
	EventDataBase()
		:
		EventDataBase(EventDataType::None)
	{
	}
	EventDataBase(EventDataType type)
		:
		type{ type }
	{
	}
	virtual ~EventDataBase() = default;

	const bool isSameType(EventDataType Type) const
	{
		return type == Type;
	}

	template <EventDataFamily T>
	T* As() noexcept
	{
		if (type != T::requiredType)
			return nullptr;
		return static_cast<T*>(this);
	}
	template<EventDataFamily T>
	const T* As() const noexcept
	{
		if (type != T::requiredType)
			return nullptr;
		return static_cast<const T*>(this);
	}
};

template <typename Derived,
	EventDataType RequiredType,
	typename Variant>
struct TypedEventDataBase : public EventDataBase
{
public:
	using VariantType = Variant;
	inline static constexpr EventDataType requiredType{ RequiredType };
	Variant param{};
	Derived& Self()
	{
		return static_cast<Derived&>(*this);
	}
	const Derived& Self() const
	{
		return static_cast<const Derived&>(*this);
	}
public:
	TypedEventDataBase()
		:
		EventDataBase(requiredType)
	{
	}

	template <typename T>
		requires is_variant_alternative_v <std::remove_cvref_t<T>, Variant >
	explicit TypedEventDataBase(T&& value)
		:
		EventDataBase(requiredType),
		param{ std::forward<T>(value) }
	{
	}

	template <typename T, typename... Args>
		requires is_variant_alternative_v<T, Variant>
	explicit TypedEventDataBase(std::in_place_type_t<T>, Args&&... args)
		:
		EventDataBase(requiredType),
		param{ std::in_place_type<T>, std::forward<Args>(args)... }
	{
	}

	template <typename T>
	T* PayloadAs() noexcept
	{
		return std::get_if<T>(&param);
	}

	template <typename T>
	const T* PayloadAs() const noexcept
	{
		return std::get_if<T>(&param);
	}
};
