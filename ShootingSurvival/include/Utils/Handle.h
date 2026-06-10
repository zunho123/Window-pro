#pragma once

class Handle
{
	friend class ObjectRegistry;
	friend class ResourceStorage;
	uint64 _value{ 0 };
	uint64 _generation{ 0 };
public:
	constexpr Handle() = default;

	Handle(uint64 value, uint64 gen)
		:
		_value{ value },
		_generation{ gen }
	{
	}
	uint64 value() const noexcept { return _value; }
	uint64 generation() const noexcept { return _generation; }

	bool valid() const noexcept {
		return _value != 0 && _generation != 0;
	}
	friend bool operator==(const Handle& lhs, const Handle& rhs) noexcept
	{
		return lhs._value == rhs._value && lhs._generation == rhs._generation;
	}

	friend bool operator!= (const Handle& lhs, const Handle& rhs) noexcept
	{
		return !(lhs == rhs);
	}

	friend bool operator> (const Handle& lhs, const Handle& rhs) noexcept
	{
		if (lhs._value != rhs._value)
			return lhs._value > rhs._value;
		return lhs._generation > rhs._generation;
	}

	friend bool operator< (const Handle& lhs, const Handle& rhs) noexcept
	{
		if (lhs._value != rhs._value)
			return lhs._value < rhs._value;
		return lhs._generation < rhs._generation;
	}

};
namespace std
{
	template<>
	struct hash<Handle>
	{
		size_t operator()(const Handle& id) const noexcept
		{
			const uint64_t idHash = std::hash<uint64_t>{}(id.value());
			const uint64_t genHash = std::hash<uint64_t>{}(id.generation());
			return
				idHash 
				^ (genHash * 0x9e3779b97f4a7c55ull)
				+ (idHash << 6)
				+ (idHash >> 2);
		}
	};
}

using ObjectID = Handle;
using ResourceHandle = Handle;