#pragma once

#include "Graphic/RenderCommand.h"
#include "Graphic/RenderSpec.h"
#include "Object/Physics/CollisionTypes.h"
#include "Object/Physics/BodyTypes.h"

#include "Object/Items/WeaponType.h"

#include <optional>
#include <string>
#include <variant>
#include <vector>


namespace ObjectData
{
	struct Transform
	{
		std::optional<Vector2<float>> _pos{};
		std::optional<Vector2<float>> _size{};

		Transform() = default;
		~Transform() = default;

		static Transform Create();

		Transform& Pos(std::optional<Vector2<float>> pos)&;
		Transform&& Pos(std::optional<Vector2<float>> pos)&&;

		Transform& Size(std::optional<Vector2<float>> size)&;
		Transform&& Size(std::optional<Vector2<float>> size)&&;
	};

	struct Render
	{
		std::optional<RenderLayer> _layer{};
		std::optional<RenderSpace> _space{};

		using RenderPayloadPatch = std::variant<
			RenderSpec::Payload,
			RenderSpec::Update::Payload
		>;
		std::optional<RenderPayloadPatch> _payload{};

		Render() = default;
		~Render() = default;

		static Render Create();

		Render& Layer(std::optional<RenderLayer> layer)&;
		Render&& Layer(std::optional<RenderLayer> layer)&&;

		Render& Space(std::optional<RenderSpace> space)&;
		Render&& Space(std::optional<RenderSpace> space)&&;

		Render& Payload(std::optional<RenderPayloadPatch> payload)&;
		Render&& Payload(std::optional<RenderPayloadPatch> payload)&&;

	};
	struct Camera
	{
		std::optional<ObjectID> _followTarget{};
		std::optional<Vector2<float>> _offset{};
		std::optional<Vector2<LONG>> _viewportSize{};
		std::optional<float> _zoom{};
		std::optional<float> _rotation{};
		std::optional<bool> _isMain{};

		Camera() = default;
		~Camera() = default;

		static Camera Create();

		Camera& FollowTarget(std::optional<ObjectID> followTarget)&;
		Camera&& FollowTarget(std::optional<ObjectID> followTarget)&&;

		Camera& Offset(std::optional<Vector2<float>> offset)&;
		Camera&& Offset(std::optional<Vector2<float>> offset)&&;

		Camera& ViewportSize(std::optional<Vector2<LONG>> viewportSize)&;
		Camera&& ViewportSize(std::optional<Vector2<LONG>> viewportSize)&&;

		Camera& Zoom(std::optional<float> zoom)&;
		Camera&& Zoom(std::optional<float> zoom)&&;

		Camera& Rotation(std::optional<float> rotation)&;
		Camera&& Rotation(std::optional<float> rotation)&&;

		Camera& IsMain(std::optional<bool> isMain)&;
		Camera&& IsMain(std::optional<bool> isMain)&&;
	};

	struct Animation
	{
		std::optional<std::wstring> _currentClip{};

		std::optional<bool> _playing{};
		std::optional<bool> _loop{};
		std::optional<std::unordered_map<std::wstring, ResourceHandle>> _clips{};

		Animation() = default;
		~Animation() = default;

		static Animation Create();

		Animation& CurrentClip(std::optional<std::wstring> currentClip)&;
		Animation&& CurrentClip(std::optional<std::wstring> currentClip)&&;

		Animation& Playing(std::optional<bool> playing)&;
		Animation&& Playing(std::optional<bool> playing)&&;

		Animation& Loop(std::optional<bool> loop)&;
		Animation&& Loop(std::optional<bool> loop)&&;

		Animation& Clips(std::optional<std::unordered_map<std::wstring, ResourceHandle>> clips)&;
		Animation&& Clips(std::optional<std::unordered_map<std::wstring, ResourceHandle>> clips)&&;
	};

	struct Collision
	{
		std::optional<Bounding::Payload> _payload{};
		std::optional<CollisionLayer> _layer{};
		std::optional<CollisionLayer> _mask{};

		std::optional<CollisionMode> _mode{};

		Collision() = default;
		~Collision() = default;

		static Collision Create();

		Collision& Payload(std::optional<Bounding::Payload> payload)&;
		Collision&& Payload(std::optional<Bounding::Payload> payload)&&;

		Collision& Layer(std::optional<CollisionLayer> layer)&;
		Collision&& Layer(std::optional<CollisionLayer> layer)&&;

		Collision& Mask(std::optional<CollisionLayer> mask)&;
		Collision&& Mask(std::optional<CollisionLayer> mask)&&;

		Collision& Mode(std::optional<CollisionMode> mode)&;
		Collision&& Mode(std::optional<CollisionMode> mode)&&;
	};

	struct RigidBody
	{
		std::optional<BodyType> _type{};

		std::optional<float> _density{};
		std::optional<float> _invMass{};

		std::optional<Vector2<float>> _velocity{};
		std::optional<float> _gravityScale{};

		RigidBody() = default;
		~RigidBody() = default;

		static RigidBody Create();

		RigidBody& Type(std::optional<BodyType> type)&;
		RigidBody&& Type(std::optional<BodyType> type)&&;

		RigidBody& Density(std::optional<float> density)&;
		RigidBody&& Density(std::optional<float> density)&&;

		RigidBody& InvMass(std::optional<float> invMass)&;
		RigidBody&& InvMass(std::optional<float> invMass)&&;

		RigidBody& Velocity(std::optional<Vector2<float>> velocity)&;
		RigidBody&& Velocity(std::optional<Vector2<float>> velocity)&&;

		RigidBody& GravityScale(std::optional<float> gravityScale)&;
		RigidBody&& GravityScale(std::optional<float> gravityScale)&&;
	};

	struct Player
	{
		Player() = default;
		~Player() = default;

		static Player Create();
	};

	struct UI
	{
		std::optional<bool> _followMouse{};

		UI() = default;
		~UI() = default;

		static UI Create();

		UI& FollowMouse(std::optional<bool> followMouse)&;
		UI&& FollowMouse(std::optional<bool> followMouse)&&;
	};

	struct Weapon
	{
		std::optional<WeaponType>	_type{ };
		std::optional<FireMode>		_fireMode{ };
		std::optional<DamageType>	_damageType{ };

		// Base stats
		std::optional<float> _damage{};
		std::optional<float> _mobility{};
		std::optional<float> _cooldown{};
		std::optional<float> _cameraKick{};
		std::optional<float> _range{};

		std::optional<uint32> _maxAmmo{};
		std::optional<uint32> _maxSpareAmmo{};

		Weapon() = default;
		~Weapon() = default;

		static Weapon Create();

		Weapon& Type(std::optional<WeaponType> type)&;
		Weapon&& Type(std::optional<WeaponType> type)&&;

		Weapon& FiringMode(std::optional<FireMode> fireMode)&;
		Weapon&& FiringMode(std::optional<FireMode> fireMode)&&;

		Weapon& DamageType(std::optional<::DamageType> damageType)&;
		Weapon&& DamageType(std::optional<::DamageType> damageType)&&;

		Weapon& Damage(std::optional<float> damage)&;
		Weapon&& Damage(std::optional<float> damage)&&;

		Weapon& Mobility(std::optional<float> mobility)&;
		Weapon&& Mobility(std::optional<float> mobility)&&;

		Weapon& Cooldown(std::optional<float> cooldown)&;
		Weapon&& Cooldown(std::optional<float> cooldown)&&;

		Weapon& CameraKick(std::optional<float> cameraKick)&;
		Weapon&& CameraKick(std::optional<float> cameraKick)&&;

		Weapon& Range(std::optional<float> range)&;
		Weapon&& Range(std::optional<float> range)&&;

		Weapon& MaxAmmo(std::optional<uint32> maxAmmo)&;
		Weapon&& MaxAmmo(std::optional<uint32> maxAmmo)&&;

		Weapon& MaxSpareAmmo(std::optional<uint32> maxSpareAmmo)&;
		Weapon&& MaxSpareAmmo(std::optional<uint32> maxSpareAmmo)&&;
	};

	struct WeaponRecoil
	{
		std::optional<float> _ergonomics{};
							 
		std::optional<float> _baseSpread{};
		std::optional<float> _maxSpread{};
							 
		std::optional<float> _baseAimSpread{};
		std::optional<float> _maxAimSpread{};
							 
		std::optional<float> _recoil{};
							 
		std::optional<float> _recovery{};
		std::optional<float> _aimRecovery{};
		std::optional<float> _transitionRecovery{};
							 
		std::optional<float> _baseTransitionSpread{};
		std::optional<float> _maxTransitionSpread{};
							 
		std::optional<float> _movingSpreadAmplitude{};
		std::optional<float> _movingSpreadFrequency{};
		
		WeaponRecoil() = default;
		~WeaponRecoil() = default;


		static WeaponRecoil Create();

		WeaponRecoil& Ergonomics(std::optional<float> ergonomics)&;
		WeaponRecoil&& Ergonomics(std::optional<float> ergonomics)&&;

		WeaponRecoil& BaseSpread(std::optional<float> baseSpread)&;
		WeaponRecoil&& BaseSpread(std::optional<float> baseSpread)&&;

		WeaponRecoil& MaxSpread(std::optional<float> maxSpread)&;
		WeaponRecoil&& MaxSpread(std::optional<float> maxSpread)&&;

		WeaponRecoil& BaseAimSpread(std::optional<float> baseAimSpread)&;
		WeaponRecoil&& BaseAimSpread(std::optional<float> baseAimSpread)&&;

		WeaponRecoil& MaxAimSpread(std::optional<float> maxAimSpread)&;
		WeaponRecoil&& MaxAimSpread(std::optional<float> maxAimSpread)&&;

		WeaponRecoil& Recoil(std::optional<float> recoil)&;
		WeaponRecoil&& Recoil(std::optional<float> recoil)&&;

		WeaponRecoil& Recovery(std::optional<float> recovery)&;
		WeaponRecoil&& Recovery(std::optional<float> recovery)&&;

		WeaponRecoil& AimRecovery(std::optional<float> aimRecovery)&;
		WeaponRecoil&& AimRecovery(std::optional<float> aimRecovery)&&;

		WeaponRecoil& TransitionRecovery(std::optional<float> transitionRecovery)&;
		WeaponRecoil&& TransitionRecovery(std::optional<float> transitionRecovery)&&;

		WeaponRecoil& BaseTransitionSpread(std::optional<float> baseTransitionSpread)&;
		WeaponRecoil&& BaseTransitionSpread(std::optional<float> baseTransitionSpread)&&;

		WeaponRecoil& MaxTransitionSpread(std::optional<float> maxTransitionSpread)&;
		WeaponRecoil&& MaxTransitionSpread(std::optional<float> maxTransitionSpread)&&;

		WeaponRecoil& MovingSpreadAmplitude(std::optional<float> movingSpreadAmplitude)&;
		WeaponRecoil&& MovingSpreadAmplitude(std::optional<float> movingSpreadAmplitude)&&;

		WeaponRecoil& MovingSpreadFrequency(std::optional<float> movingSpreadFrequency)&;
		WeaponRecoil&& MovingSpreadFrequency(std::optional<float> movingSpreadFrequency)&&;
	};

	struct WeaponUpgrade
	{
		// Base stat bonuses
		std::optional<float> _damageBonus{};
		std::optional<float> _mobilityBonus{};
		std::optional<float> _rangeBonus{};

		std::optional<float> _maxAmmoBonus{};
		std::optional<float> _maxSpareAmmoBonus{};
		// Final Cooldown (Firerate)
		// = cooldown / (1.f + bonus)
		std::optional<float> _fireRateBonus{};

		static WeaponUpgrade Create();

		WeaponUpgrade& DamageBonus(std::optional<float> damageBonus)&;
		WeaponUpgrade&& DamageBonus(std::optional<float> damageBonus)&&;

		WeaponUpgrade& MobilityBonus(std::optional<float> mobilityBonus)&;
		WeaponUpgrade&& MobilityBonus(std::optional<float> mobilityBonus)&&;

		WeaponUpgrade& RangeBonus(std::optional<float> rangeBonus)&;
		WeaponUpgrade&& RangeBonus(std::optional<float> rangeBonus)&&;

		WeaponUpgrade& MaxAmmoBonus(std::optional<float> maxAmmoBonus)&;
		WeaponUpgrade&& MaxAmmoBonus(std::optional<float> maxAmmoBonus)&&;

		WeaponUpgrade& MaxSpareAmmoBonus(std::optional<float> maxSpareAmmoBonus)&;
		WeaponUpgrade&& MaxSpareAmmoBonus(std::optional<float> maxSpareAmmoBonus)&&;

		WeaponUpgrade& FireRateBonus(std::optional<float> fireRateBonus)&;
		WeaponUpgrade&& FireRateBonus(std::optional<float> fireRateBonus)&&;
	};
	using ComponentPayload = std::variant<
		std::monostate,
		Transform,
		Render,
		Camera,
		Animation,
		Collision,
		RigidBody,
		Player,
		UI,
		Weapon,
		WeaponRecoil,
		WeaponUpgrade
	>;

	using ComponentList = std::vector<ComponentPayload>;
}
