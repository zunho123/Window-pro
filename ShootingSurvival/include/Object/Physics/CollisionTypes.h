#pragma once

enum class CollisionLayer : uint64
{
	None				=	0ULL,
	Background			=	1ULL,
	Terrain				=	1ULL << 1,

	Player				=	1ULL << 2,
	PlayerProjectile	=	1ULL << 3,

	Interactable		=	1ULL << 4,
	Pickup				=	1ULL << 5,
	Destructible		=	1ULL << 6,
	NeutralProjectile	=	1ULL << 7,

	Enemy				=	1ULL << 8,
	HostileProjectile	=	1ULL << 9,

	UI					=	1ULL << 10
};

enum class CollisionMode
{
	None,
	Solid,
	Trigger,
};

constexpr CollisionLayer operator| (CollisionLayer lhs, CollisionLayer rhs)
{
	return static_cast<CollisionLayer> (
		std::to_underlying(lhs) | std::to_underlying(rhs)
		);
}

constexpr CollisionLayer operator& (CollisionLayer lhs, CollisionLayer rhs)
{
	return static_cast<CollisionLayer> (
		std::to_underlying(lhs) & std::to_underlying(rhs)
		);
}

constexpr bool Contains(CollisionLayer mask, CollisionLayer layer)
{
	return (mask & layer) != CollisionLayer::None;
}


namespace CollisionMaskPreset
{
	constexpr CollisionLayer Terrain =
		CollisionLayer::Player |
		CollisionLayer::PlayerProjectile |
		CollisionLayer::Interactable |
		CollisionLayer::Pickup |
		CollisionLayer::Destructible |
		CollisionLayer::NeutralProjectile |
		CollisionLayer::Enemy |
		CollisionLayer::HostileProjectile
	;
	constexpr CollisionLayer Player =
		CollisionLayer::Terrain | 
		CollisionLayer::Interactable |
		CollisionLayer::Pickup |
		CollisionLayer::Destructible |
		CollisionLayer::NeutralProjectile |
		CollisionLayer::Enemy |
		CollisionLayer::HostileProjectile
	;

	constexpr CollisionLayer PlayerProjectile =
		CollisionLayer::Terrain |
		CollisionLayer::Destructible |
		CollisionLayer::Enemy
		;

	constexpr CollisionLayer Interactable =
		CollisionLayer::Terrain |
		CollisionLayer::Player
		;

	constexpr CollisionLayer Pickup =
		CollisionLayer::Terrain |
		CollisionLayer::Player
		;

	constexpr CollisionLayer Destructible =
		CollisionLayer::Terrain |
		CollisionLayer::Player |
		CollisionLayer::Enemy |
		CollisionLayer::PlayerProjectile |
		CollisionLayer::HostileProjectile
		;

	constexpr CollisionLayer NeutralProjectile =
		CollisionLayer::Terrain |
		CollisionLayer::Player |
		CollisionLayer::Enemy
		;

	constexpr CollisionLayer Enemy =
		CollisionLayer::Terrain |
		CollisionLayer::Destructible |
		CollisionLayer::PlayerProjectile |
		CollisionLayer::NeutralProjectile
		;

	constexpr CollisionLayer EnemyHitbox =
		CollisionLayer::Player
		;

	constexpr CollisionLayer HostileProjectile =
		CollisionLayer::Terrain |
		CollisionLayer::Player |
		CollisionLayer::Destructible
		;
}

namespace Bounding
{
	struct AABB
	{
		std::optional<Rect2<float>> localOverride{};
	};

	struct Segment2D
	{
		Vector2<float> start{};
		Vector2<float> end{};
	};
	using Payload = std::variant<std::monostate, AABB, Segment2D>;
}