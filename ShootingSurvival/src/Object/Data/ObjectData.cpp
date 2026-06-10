#include "pch.h"
#include "Object/Data/ObjectData.h"

namespace ObjectData
{
	Transform Transform::Create()
	{
		return Transform{};
	}

	Transform& Transform::Pos(std::optional<Vector2<float>> pos)&
	{
		_pos = std::move(pos);
		return *this;
	}
	Transform&& Transform::Pos(std::optional<Vector2<float>> pos)&&
	{
		_pos = std::move(pos);
		return std::move(*this);
	}

	Transform& Transform::Size(std::optional<Vector2<float>> size)&
	{
		_size = std::move(size);
		return *this;
	}
	Transform&& Transform::Size(std::optional<Vector2<float>> size)&&
	{
		_size = std::move(size);
		return std::move(*this);
	}



	Render Render::Create()
	{
		return Render{};
	}

	Render& Render::Layer(std::optional<RenderLayer> layer)&
	{
		_layer = std::move(layer);
		return *this;
	}
	Render&& Render::Layer(std::optional<RenderLayer> layer)&&
	{
		_layer = std::move(layer);
		return std::move(*this);
	}

	Render& Render::Space(std::optional<RenderSpace> space)&
	{
		_space = std::move(space);
		return *this;
	}
	Render&& Render::Space(std::optional<RenderSpace> space)&&
	{
		_space = std::move(space);
		return std::move(*this);
	}

	Render& Render::Payload(std::optional<RenderPayloadPatch> payload)&
	{
		_payload = std::move(payload);
		return *this;
	}
	Render&& Render::Payload(std::optional<RenderPayloadPatch> payload)&&
	{
		_payload = std::move(payload);
		return std::move(*this);
	}



	Camera Camera::Create()
	{
		return Camera{};
	}

	Camera& Camera::FollowTarget(std::optional<ObjectID> followTarget)&
	{
		_followTarget = std::move(followTarget);
		return *this;
	}
	Camera&& Camera::FollowTarget(std::optional<ObjectID> followTarget)&&
	{
		_followTarget = std::move(followTarget);
		return std::move(*this);
	}

	Camera& Camera::Offset(std::optional<Vector2<float>> offset)&
	{
		_offset = std::move(offset);
		return *this;
	}
	Camera&& Camera::Offset(std::optional<Vector2<float>> offset)&&
	{
		_offset = std::move(offset);
		return std::move(*this);
	}

	Camera& Camera::ViewportSize(std::optional<Vector2<LONG>> viewportSize)&
	{
		_viewportSize = std::move(viewportSize);
		return *this;
	}
	Camera&& Camera::ViewportSize(std::optional<Vector2<LONG>> viewportSize)&&
	{
		_viewportSize = std::move(viewportSize);
		return std::move(*this);
	}

	Camera& Camera::Zoom(std::optional<float> zoom)&
	{
		_zoom = std::move(zoom);
		return *this;
	}
	Camera&& Camera::Zoom(std::optional<float> zoom)&&
	{
		_zoom = std::move(zoom);
		return std::move(*this);
	}

	Camera& Camera::Rotation(std::optional<float> rotation)&
	{
		_rotation = std::move(rotation);
		return *this;
	}
	Camera&& Camera::Rotation(std::optional<float> rotation)&&
	{
		_rotation = std::move(rotation);
		return std::move(*this);
	}

	Camera& Camera::IsMain(std::optional<bool> isMain)&
	{
		_isMain = std::move(isMain);
		return *this;
	}
	Camera&& Camera::IsMain(std::optional<bool> isMain)&&
	{
		_isMain = std::move(isMain);
		return std::move(*this);
	}



	Animation Animation::Create()
	{
		return Animation{};
	}

	Animation& Animation::CurrentClip(std::optional<std::wstring> currentClip)&
	{
		_currentClip = std::move(currentClip);

		return *this;
	}

	Animation&& Animation::CurrentClip(std::optional<std::wstring> currentClip)&&
	{
		_currentClip = std::move(currentClip);

		return std::move(*this);
	}

	Animation& Animation::Playing(std::optional<bool> playing)&
	{
		_playing = std::move(playing);

		return *this;
	}

	Animation&& Animation::Playing(std::optional<bool> playing)&&
	{
		_playing = std::move(playing);

		return std::move(*this);
	}

	Animation& Animation::Loop(std::optional<bool> loop)&
	{
		_loop = std::move(loop);

		return *this;
	}

	Animation&& Animation::Loop(std::optional<bool> loop)&&
	{
		_loop = std::move(loop);

		return std::move(*this);
	}

	Animation& Animation::Clips(std::optional<std::unordered_map<std::wstring, ResourceHandle>> clips)&
	{
		_clips = std::move(clips);

		return *this;
	}

	Animation&& Animation::Clips(std::optional<std::unordered_map<std::wstring, ResourceHandle>> clips)&&
	{
		_clips = std::move(clips);

		return std::move(*this);
	}



	Collision Collision::Create()
	{
		return Collision{};
	}

	Collision& Collision::Payload(std::optional<Bounding::Payload> payload)&
	{
		_payload = std::move(payload);
		return *this;
	}
	Collision&& Collision::Payload(std::optional<Bounding::Payload> payload)&&
	{
		_payload = std::move(payload);
		return std::move(*this);
	}
	Collision& Collision::Layer(std::optional<CollisionLayer> layer)&
	{
		_layer = std::move(layer);
		return *this;
	}
	Collision&& Collision::Layer(std::optional<CollisionLayer> layer)&&
	{
		_layer = std::move(layer);
		return std::move(*this);
	}
	Collision& Collision::Mask(std::optional<CollisionLayer> mask)&
	{
		_mask = std::move(mask);
		return *this;
	}
	Collision&& Collision::Mask(std::optional<CollisionLayer> mask)&&
	{
		_mask = std::move(mask);
		return std::move(*this);
	}
	Collision& Collision::Mode(std::optional<CollisionMode> mode)&
	{
		_mode = std::move(mode);
		return *this;
	}
	Collision&& Collision::Mode(std::optional<CollisionMode> mode)&&
	{
		_mode = std::move(mode);
		return std::move(*this);
	}

	RigidBody RigidBody::Create()
	{
		return RigidBody{};
	}

	RigidBody& RigidBody::Type(std::optional<BodyType> type)&
	{
		_type = std::move(type);

		return *this;
	}
	RigidBody&& RigidBody::Type(std::optional<BodyType> type)&&
	{
		_type = std::move(type);

		return std::move(*this);
	}

	RigidBody& RigidBody::Density(std::optional<float> density)&
	{
		_density = std::move(density);

		return *this;
	}
	RigidBody&& RigidBody::Density(std::optional<float> density)&&
	{
		_density = std::move(density);

		return std::move(*this);
	}

	RigidBody& RigidBody::InvMass(std::optional<float> invMass)&
	{
		_invMass = std::move(invMass);

		return *this;
	}
	RigidBody&& RigidBody::InvMass(std::optional<float> invMass)&&
	{
		_invMass = std::move(invMass);

		return std::move(*this);
	}

	RigidBody& RigidBody::Velocity(std::optional<Vector2<float>> velocity)&
	{
		_velocity = std::move(velocity);

		return *this;
	}
	RigidBody&& RigidBody::Velocity(std::optional<Vector2<float>> velocity)&&
	{
		_velocity = std::move(velocity);

		return std::move(*this);
	}

	RigidBody& RigidBody::GravityScale(std::optional<float> gravityScale)&
	{
		_gravityScale = std::move(gravityScale);

		return *this;
	}
	RigidBody&& RigidBody::GravityScale(std::optional<float> gravityScale)&&
	{
		_gravityScale = std::move(gravityScale);

		return std::move(*this);
	}




	Player Player::Create()
	{
		return Player{};
	}




	UI UI::Create()
	{
		return UI{};
	}

	UI& UI::FollowMouse(std::optional<bool> followMouse)&
	{
		_followMouse = std::move(followMouse);

		return *this;
	}
	UI&& UI::FollowMouse(std::optional<bool> followMouse)&&
	{
		_followMouse = std::move(followMouse);

		return std::move(*this);
	}




	Weapon Weapon::Create()
	{
		return Weapon{};
	}

	Weapon& Weapon::Type(std::optional<WeaponType> type)&
	{
		_type = std::move(type);
		return *this;
	}
	Weapon&& Weapon::Type(std::optional<WeaponType> type)&&
	{
		_type = std::move(type);
		return std::move(*this);
	}

	Weapon& Weapon::FiringMode(std::optional<FireMode> mode)&
	{
		_fireMode = std::move(mode);
		return *this;
	}
	Weapon&& Weapon::FiringMode(std::optional<FireMode> mode)&&
	{
		_fireMode = std::move(mode);
		return std::move(*this);
	}

	Weapon& Weapon::DamageType(std::optional<::DamageType> damageType)&
	{
		_damageType = std::move(damageType);
		return *this;
	}
	Weapon&& Weapon::DamageType(std::optional<::DamageType> damageType)&&
	{
		_damageType = std::move(damageType);
		return std::move(*this);
	}

	Weapon& Weapon::Damage(std::optional<float> damage)&
	{
		_damage = std::move(damage);
		return *this;
	}
	Weapon&& Weapon::Damage(std::optional<float> damage)&&
	{
		_damage = std::move(damage);
		return std::move(*this);
	}

	Weapon& Weapon::Mobility(std::optional<float> mobility)&
	{
		_mobility = std::move(mobility);
		return *this;
	}
	Weapon&& Weapon::Mobility(std::optional<float> mobility)&&
	{
		_mobility = std::move(mobility);
		return std::move(*this);
	}

	Weapon& Weapon::Cooldown(std::optional<float> cooldown)&
	{
		_cooldown = std::move(cooldown);
		return *this;
	}
	Weapon&& Weapon::Cooldown(std::optional<float> cooldown)&&
	{
		_cooldown = std::move(cooldown);
		return std::move(*this);
	}

	Weapon& Weapon::CameraKick(std::optional<float> cameraKick)&
	{
		_cameraKick = std::move(cameraKick);
		return *this;
	}
	Weapon&& Weapon::CameraKick(std::optional<float> cameraKick)&&
	{
		_cameraKick = std::move(cameraKick);
		return std::move(*this);
	}

	Weapon& Weapon::Range(std::optional<float> range)&
	{
		_range = std::move(range);
		return *this;
	}
	Weapon&& Weapon::Range(std::optional<float> range)&&
	{
		_range = std::move(range);
		return std::move(*this);
	}

	Weapon& Weapon::MaxAmmo(std::optional<uint32> maxAmmo)&
	{
		_maxAmmo = std::move(maxAmmo);
		return *this;
	}
	Weapon&& Weapon::MaxAmmo(std::optional<uint32> maxAmmo)&&
	{
		_maxAmmo = std::move(maxAmmo);
		return std::move(*this);
	}

	Weapon& Weapon::MaxSpareAmmo(std::optional<uint32> maxSpareAmmo)&
	{
		_maxSpareAmmo = std::move(maxSpareAmmo);
		return *this;
	}
	Weapon&& Weapon::MaxSpareAmmo(std::optional<uint32> maxSpareAmmo)&&
	{
		_maxSpareAmmo = std::move(maxSpareAmmo);
		return std::move(*this);
	}



	WeaponRecoil WeaponRecoil::Create()
	{
		return WeaponRecoil{};
	}

	WeaponRecoil& WeaponRecoil::Ergonomics(std::optional<float> ergonomics)&
	{
		_ergonomics = std::move(ergonomics);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::Ergonomics(std::optional<float> ergonomics)&&
	{
		_ergonomics = std::move(ergonomics);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::BaseSpread(std::optional<float> baseSpread)&
	{
		_baseSpread = std::move(baseSpread);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::BaseSpread(std::optional<float> baseSpread)&&
	{
		_baseSpread = std::move(baseSpread);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::MaxSpread(std::optional<float> maxSpread)&
	{
		_maxSpread = std::move(maxSpread);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::MaxSpread(std::optional<float> maxSpread)&&
	{
		_maxSpread = std::move(maxSpread);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::BaseAimSpread(std::optional<float> baseAimSpread)&
	{
		_baseAimSpread = std::move(baseAimSpread);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::BaseAimSpread(std::optional<float> baseAimSpread)&&
	{
		_baseAimSpread = std::move(baseAimSpread);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::MaxAimSpread(std::optional<float> maxAimSpread)&
	{
		_maxAimSpread = std::move(maxAimSpread);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::MaxAimSpread(std::optional<float> maxAimSpread)&&
	{
		_maxAimSpread = std::move(maxAimSpread);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::Recoil(std::optional<float> recoil)&
	{
		_recoil = std::move(recoil);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::Recoil(std::optional<float> recoil)&&
	{
		_recoil = std::move(recoil);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::Recovery(std::optional<float> recovery)&
	{
		_recovery = std::move(recovery);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::Recovery(std::optional<float> recovery)&&
	{
		_recovery = std::move(recovery);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::AimRecovery(std::optional<float> aimRecovery)&
	{
		_aimRecovery = std::move(aimRecovery);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::AimRecovery(std::optional<float> aimRecovery)&&
	{
		_aimRecovery = std::move(aimRecovery);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::TransitionRecovery(std::optional<float> transitionRecovery)&
	{
		_transitionRecovery = std::move(transitionRecovery);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::TransitionRecovery(std::optional<float> transitionRecovery)&&
	{
		_transitionRecovery = std::move(transitionRecovery);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::BaseTransitionSpread(std::optional<float> baseTransitionSpread)&
	{
		_baseTransitionSpread = std::move(baseTransitionSpread);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::BaseTransitionSpread(std::optional<float> baseTransitionSpread)&&
	{
		_baseTransitionSpread = std::move(baseTransitionSpread);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::MaxTransitionSpread(std::optional<float> maxTransitionSpread)&
	{
		_maxTransitionSpread = std::move(maxTransitionSpread);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::MaxTransitionSpread(std::optional<float> maxTransitionSpread)&&
	{
		_maxTransitionSpread = std::move(maxTransitionSpread);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::MovingSpreadAmplitude(std::optional<float> movingSpreadAmplitude)&
	{
		_movingSpreadAmplitude = std::move(movingSpreadAmplitude);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::MovingSpreadAmplitude(std::optional<float> movingSpreadAmplitude)&&
	{
		_movingSpreadAmplitude = std::move(movingSpreadAmplitude);
		return std::move(*this);
	}

	WeaponRecoil& WeaponRecoil::MovingSpreadFrequency(std::optional<float> movingSpreadFrequency)&
	{
		_movingSpreadFrequency = std::move(movingSpreadFrequency);
		return *this;
	}
	WeaponRecoil&& WeaponRecoil::MovingSpreadFrequency(std::optional<float> movingSpreadFrequency)&&
	{
		_movingSpreadFrequency = std::move(movingSpreadFrequency);
		return std::move(*this);
	}



	WeaponUpgrade WeaponUpgrade::Create()
	{
		return WeaponUpgrade{};
	}

	WeaponUpgrade& WeaponUpgrade::DamageBonus(std::optional<float> damageBonus)&
	{
		_damageBonus = std::move(damageBonus);
		return *this;
	}

	WeaponUpgrade&& WeaponUpgrade::DamageBonus(std::optional<float> damageBonus)&&
	{
		_damageBonus = std::move(damageBonus);
		return std::move(*this);
	}

	WeaponUpgrade& WeaponUpgrade::MobilityBonus(std::optional<float> mobilityBonus)&
	{
		_mobilityBonus = std::move(mobilityBonus);
		return *this;
	}

	WeaponUpgrade&& WeaponUpgrade::MobilityBonus(std::optional<float> mobilityBonus)&&
	{
		_mobilityBonus = std::move(mobilityBonus);
		return std::move(*this);
	}

	WeaponUpgrade& WeaponUpgrade::RangeBonus(std::optional<float> rangeBonus)&
	{
		_rangeBonus = std::move(rangeBonus);
		return *this;
	}

	WeaponUpgrade&& WeaponUpgrade::RangeBonus(std::optional<float> rangeBonus)&&
	{
		_rangeBonus = std::move(rangeBonus);
		return std::move(*this);
	}

	WeaponUpgrade& WeaponUpgrade::MaxAmmoBonus(std::optional<float> maxAmmoBonus)&
	{
		_maxAmmoBonus = std::move(maxAmmoBonus);
		return *this;
	}

	WeaponUpgrade&& WeaponUpgrade::MaxAmmoBonus(std::optional<float> maxAmmoBonus)&&
	{
		_maxAmmoBonus = std::move(maxAmmoBonus);
		return std::move(*this);
	}

	WeaponUpgrade& WeaponUpgrade::MaxSpareAmmoBonus(std::optional<float> maxSpareAmmoBonus)&
	{
		_maxSpareAmmoBonus = std::move(maxSpareAmmoBonus);
		return *this;
	}

	WeaponUpgrade&& WeaponUpgrade::MaxSpareAmmoBonus(std::optional<float> maxSpareAmmoBonus)&&
	{
		_maxSpareAmmoBonus = std::move(maxSpareAmmoBonus);
		return std::move(*this);
	}

	WeaponUpgrade& WeaponUpgrade::FireRateBonus(std::optional<float> fireRateBonus)&
	{
		_fireRateBonus = std::move(fireRateBonus);
		return *this;
	}

	WeaponUpgrade&& WeaponUpgrade::FireRateBonus(std::optional<float> fireRateBonus)&&
	{
		_fireRateBonus = std::move(fireRateBonus);
		return std::move(*this);
	}
}
