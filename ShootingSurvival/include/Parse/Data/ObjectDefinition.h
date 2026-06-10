#pragma once

#include "Graphic/Color.h"
#include "Graphic/RenderCommand.h"
#include "Graphic/BitmapRenderPolicy.h"
#include "Object/Physics/CollisionTypes.h"
#include "Object/Physics/BodyTypes.h"

#include "Object/Items/WeaponType.h"

namespace ComponentDefinition {
	struct Transform
	{
		Vector2<float> _pos{};
		Vector2<float> _size{};
	};

	struct Render
	{
		struct Segment2D
		{
			Vector2<float> _start{};
			Vector2<float> _end{};
			Color4I _color{ Colors::Black4I };
			uint32 _width{};

		};
		struct Rect2D
		{
			Color4I _outlineColor{ Colors::Transparent4I };
			uint32 _outlineWidth{ 1 };
			Color4I _fillColor{ Colors::Transparent4I };
		};
		struct Ellipse2D
		{
			Color4I _outlineColor{ Colors::Transparent4I };
			uint32 _outlineWidth{ 1 };
			Color4I _fillColor{};
		};
		struct Text2D
		{
			std::wstring _fontKey{};
			int _fontSize{};
			std::wstring _label{};
			Color4I _textColor{ Colors::Black4I };

		};
		struct Sprite2D
		{
			std::wstring _spriteKey{};
			BitmapAnchor _anchor{ BitmapAnchor::Center };

			bool _flipX{ false };
			bool _flipY{ false };
		};

		using Spec = std::variant<std::monostate,
			Segment2D,
			Rect2D,
			Ellipse2D,
			Text2D,
			Sprite2D
		>;

		RenderLayer _layer{};
		RenderSpace _space{};

		Spec _spec{};
	};

	struct Camera
	{
		bool _isMain{};
		Vector2<float> _pos{};
		float _zoom{};
		float _rotation{};
	};
	struct Player
	{
	};

	struct Animation
	{
		std::unordered_map<std::wstring, std::wstring> _clipAliases;
		std::wstring _initAnimationKey{};
		bool _playing{ true };
		bool _loop{ true };
	};

	struct Collision
	{
		Bounding::Payload _payload{};
		CollisionLayer _layer{};
		CollisionLayer _mask{};

		CollisionMode _mode{ CollisionMode::Solid };
	};

	struct RigidBody
	{
		BodyType _type{ BodyType::None };

		float _density{ 0.f };
		float _invMass{ 0.f };

		Vector2<float> _velocity{};
		float _gravityScale{ 1.f };
	};

	struct UI {};

	struct Weapon
	{
		WeaponType _type{ WeaponType::None };
		FireMode _fireMode{ FireMode::Semi };
		DamageType	_damageType{ DamageType::None };

		// Base stats
		float _damage{ 0 };
		float _mobility{};
		float _cooldown{};
		float _cameraKick{};
		float _range{};

		uint32 _maxAmmo{};
		uint32 _maxSpareAmmo{};
	};

	struct WeaponRecoil
	{
		float _ergonomics{};

		float _baseSpread{};
		float _maxSpread{};

		float _baseAimSpread{};
		float _maxAimSpread{};

		float _recoil{ 0.f };

		float _recovery{ 0.f };
		float _aimRecovery{ 0.f };
		float _transitionRecovery{ 0.f };

		float _baseTransitionSpread{};
		float _maxTransitionSpread{};

		float _movingSpreadAmplitude{};
		float _movingSpreadFrequency{};
	};

}

struct ObjectDefinition
{
	using ComponentParam = std::variant<std::monostate,
		ComponentDefinition::Transform,
		ComponentDefinition::Render,
		ComponentDefinition::Camera,
		ComponentDefinition::Player,
		ComponentDefinition::Animation,
		ComponentDefinition::Collision,
		ComponentDefinition::RigidBody,
		ComponentDefinition::UI,
		ComponentDefinition::Weapon,
		ComponentDefinition::WeaponRecoil
	>;
	std::vector<ComponentParam> _params{};
public:
	ObjectDefinition() = default;
	~ObjectDefinition() = default;
};

enum class DefineType
{
	Undefined,
	Default,
	Weapon,
	Enemy,
};

struct ParsedDefine
{
	DefineType type{};
	std::unordered_map<std::wstring, ObjectDefinition> definitions{};
};