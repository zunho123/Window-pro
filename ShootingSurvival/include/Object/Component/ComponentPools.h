#pragma once
#include "Object/Component/Base/ComponentTraits.h"
#include "Object/Component/ComponentPool.h"

using ComponentPools = std::tuple<
	ComponentPool<TransformComponent>,
	ComponentPool<RenderComponent>,
	ComponentPool<PlayerComponent>,
	ComponentPool<CameraComponent>,
	ComponentPool<AnimationComponent>,
	ComponentPool<CollisionComponent>,
	ComponentPool<CollisionStateComponent>,
	ComponentPool<RigidBodyComponent>,
	ComponentPool<UIComponent>,
	ComponentPool<WeaponComponent>,
	ComponentPool<WeaponRecoilComponent>,
	ComponentPool<WeaponRuntimeComponent>,
	ComponentPool<WeaponUpgradeComponent>
>;