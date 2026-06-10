#pragma once
#include "../Components.h"
#include "Object/Data/ObjectData.h"

template <typename ComponentParam>
struct ComponentFromParam;

template<>
struct ComponentFromParam<std::monostate>
{
	using Type = std::monostate;
};
template<>
struct ComponentFromParam<ObjectData::Transform>
{
	using Type = TransformComponent;
};

template<>
struct ComponentFromParam<ObjectData::Render>
{
	using Type = RenderComponent;
};

template<>
struct ComponentFromParam<ObjectData::Camera>
{
	using Type = CameraComponent;
};

template<>
struct ComponentFromParam<ObjectData::Player>
{
	using Type = PlayerComponent;
};

template<>
struct ComponentFromParam<ObjectData::Animation>
{
	using Type = AnimationComponent;
};

template <>
struct ComponentFromParam<ObjectData::Collision>
{
	using Type = CollisionComponent;
};

template <>
struct ComponentFromParam<ObjectData::RigidBody>
{
	using Type = RigidBodyComponent;
};
template<>
struct ComponentFromParam<ObjectData::UI>
{
	using Type = UIComponent;
};

template<>
struct ComponentFromParam<ObjectData::Weapon>
{
	using Type = WeaponComponent;
};

template<>
struct ComponentFromParam<ObjectData::WeaponRecoil>
{
	using Type = WeaponRecoilComponent;
};

template<>
struct ComponentFromParam<ObjectData::WeaponUpgrade>
{
	using Type = WeaponUpgradeComponent;
};