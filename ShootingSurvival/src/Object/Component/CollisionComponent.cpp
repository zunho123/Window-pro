#include "pch.h"
#include "Object/Physics/CollisionTypes.h"
#include "Object/Component/CollisionComponent.h"

void CollisionComponent::ApplyData(ObjectData::Collision&& data)
{
	if (data._payload)
	{
		payload = std::move(*data._payload);
	}

	if (data._layer)
	{
		layer = *data._layer;
	}

	if (data._mask)
	{
		mask = *data._mask;

		if (mask == CollisionLayer::None)
			mask = GetDefaultCollisionMask(layer);
	}

	if (data._mode)
	{
		mode = *data._mode;
	}
}

CollisionLayer CollisionComponent::GetDefaultCollisionMask(CollisionLayer layer)
{
	switch (layer)
	{
	case CollisionLayer::Terrain:
		return CollisionMaskPreset::Terrain;
	case CollisionLayer::Player:
		return CollisionMaskPreset::Player;
	case CollisionLayer::PlayerProjectile:
		return CollisionMaskPreset::PlayerProjectile;
	case CollisionLayer::Interactable:
		return CollisionMaskPreset::Interactable;
	case CollisionLayer::Pickup:
		return CollisionMaskPreset::Pickup;
	case CollisionLayer::Destructible:
		return CollisionMaskPreset::Destructible;
	case CollisionLayer::NeutralProjectile:
		return CollisionMaskPreset::NeutralProjectile;
	case CollisionLayer::Enemy:
		return CollisionMaskPreset::Enemy;
	case CollisionLayer::HostileProjectile:
		return CollisionMaskPreset::HostileProjectile;

	default:
		return CollisionLayer::None;
	}
}

