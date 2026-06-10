#include "pch.h"
#include "Parse/Data/ObjectDefinition.h"
#include "Object/Data/ObjectBlueprintBuilder.h"
#include "Resource/ResourceStorage.h"

ObjectBlueprint ObjectBlueprintBuilder::Build
(
	const ResourceStorage* storage, 
	const std::unordered_map<std::wstring, std::wstring>& fontMap, 
	BlueprintDefinition&& blueprintDefinition
)
{
	if (!storage)
	{
		assert(false && "ObjectBlueprintBuilder requires ResourceStorage");
		return ObjectBlueprint{};
	}
	ObjectBlueprint ret{};
	ret.isDisposable = blueprintDefinition.isDisposable;

	for (auto& paramDef : blueprintDefinition.definition._params)
	{
		ret.params.push_back(BuildParam(storage, fontMap, std::move(paramDef)));
	}

	return ret;
}

ObjectData::ComponentPayload ObjectBlueprintBuilder::BuildParam
(
	const ResourceStorage* storage, 
	const std::unordered_map<std::wstring, std::wstring>& fontMap,
	ObjectDefinition::ComponentParam&& payload
)
{
	const auto objectBlueprintTypeParser =
		[&](auto&& parsedParam) -> ObjectData::ComponentPayload 
	{
		using ParamType = std::remove_cvref_t<decltype(parsedParam)>;
		if constexpr (std::same_as<ParamType, std::monostate>)
		{
			return std::monostate{};
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Transform>)
		{
			return 
				ObjectData::Transform::Create()
				.Pos(parsedParam._pos)
				.Size(parsedParam._size);
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Render>)
		{
			ObjectData::Render ret{};
			ret._layer = parsedParam._layer;
			ret._space = parsedParam._space;

			auto spec = BuildRenderSpec(storage, fontMap, std::move(parsedParam._spec));
			if (spec)
			{
				ret._payload = std::move(*spec);
			}

			return ret;
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Animation>)
		{
			return ObjectData::Animation::Create()
				.CurrentClip(parsedParam._initAnimationKey)
				.Playing(parsedParam._playing)
				.Loop(parsedParam._loop)
				.Clips(BuildAnimationClip(storage, std::move(parsedParam._clipAliases)));
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Collision>)
		{
			
			return ObjectData::Collision::Create()
				.Payload(std::move(parsedParam._payload))
				.Layer(parsedParam._layer)
				.Mask(parsedParam._mask)
				.Mode(parsedParam._mode);
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::RigidBody>)
		{
			return ObjectData::RigidBody::Create()
				.Type(parsedParam._type)
				.Density(parsedParam._density)
				.InvMass(parsedParam._invMass)
				.Velocity(parsedParam._velocity)
				.GravityScale(parsedParam._gravityScale);
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Player>)
		{
			return ObjectData::Player::Create();
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Camera>)
		{
			return ObjectData::Camera::Create()
				.Zoom(parsedParam._zoom)
				.Rotation(parsedParam._rotation)
				.IsMain(parsedParam._isMain);
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::UI>)
		{
			return ObjectData::UI::Create();
		}
		else if constexpr (std::same_as<ParamType, ComponentDefinition::Weapon>)
		{
			return ObjectData::Weapon::Create()
				.Type(parsedParam._type)
				.FiringMode(parsedParam._fireMode)
				.DamageType(parsedParam._damageType)
				.Damage(parsedParam._damage)
				.Mobility(parsedParam._mobility)
				.Cooldown(parsedParam._cooldown)
				.CameraKick(parsedParam._cameraKick)
				.Range(parsedParam._range)
				.MaxAmmo(parsedParam._maxAmmo)
				.MaxSpareAmmo(parsedParam._maxSpareAmmo);
		}

		else if constexpr (std::same_as<ParamType, ComponentDefinition::WeaponRecoil>)
		{
			return ObjectData::WeaponRecoil::Create()
				.Ergonomics(parsedParam._ergonomics)
				.BaseSpread(parsedParam._baseSpread)
				.MaxSpread(parsedParam._maxSpread)
				.BaseAimSpread(parsedParam._baseAimSpread)
				.MaxAimSpread(parsedParam._maxAimSpread)
				.Recoil(parsedParam._recoil)
				.Recovery(parsedParam._recovery)
				.AimRecovery(parsedParam._aimRecovery)
				.TransitionRecovery(parsedParam._transitionRecovery)
				.BaseTransitionSpread(parsedParam._baseTransitionSpread)
				.MaxTransitionSpread(parsedParam._maxTransitionSpread)
				.MovingSpreadAmplitude(parsedParam._movingSpreadAmplitude)
				.MovingSpreadFrequency(parsedParam._movingSpreadFrequency);
		}
	};

	return std::visit(objectBlueprintTypeParser, std::move(payload));
}

std::optional<RenderSpec::Payload> ObjectBlueprintBuilder::BuildRenderSpec
(
	const ResourceStorage* storage, 
	const std::unordered_map<std::wstring, std::wstring>& fontMap, 
	ComponentDefinition::Render::Spec&& spec
)
{
	const auto parsedSpecConverter = [&](auto&& parsedSpec)
		-> std::optional<RenderSpec::Payload>
		{
			using SpecType = std::remove_cvref_t<decltype(parsedSpec)>;
			if constexpr (std::same_as<SpecType, std::monostate>)
			{
				return std::nullopt;
			}
			else if constexpr (std::same_as<SpecType, ComponentDefinition::Render::Segment2D>)
			{
				return RenderSpec::Segment2D::Create()
					.StartPos(parsedSpec._start)
					.EndPos(parsedSpec._end)
					.Color(parsedSpec._color)
					.Width(parsedSpec._width);
			}
			else if constexpr (std::same_as<SpecType, ComponentDefinition::Render::Rect2D>)
			{
				return RenderSpec::Rect2D::Create()
					.OutlineColor(parsedSpec._outlineColor)
					.OutlineWidth(parsedSpec._outlineWidth)
					.Fill(parsedSpec._fillColor);
			}
			else if constexpr (std::same_as<SpecType, ComponentDefinition::Render::Ellipse2D>)
			{
				return RenderSpec::Ellipse2D::Create()
					.OutlineColor(parsedSpec._outlineColor)
					.OutlineWidth(parsedSpec._outlineWidth)
					.Fill(parsedSpec._fillColor);
			}
			else if constexpr (std::same_as<SpecType, ComponentDefinition::Render::Text2D>)
			{
				auto fontIt = fontMap.find(parsedSpec._fontKey);
				if (fontIt == fontMap.end())
				{
					return std::nullopt;
				}
				auto handle = storage->FindHandle(fontIt->second);
				if (!handle)
					return std::nullopt;

				return RenderSpec::Text2D::Create()
					.Handle(*handle)
					.Label(parsedSpec._label)
					.FontSize(parsedSpec._fontSize)
					.Color(parsedSpec._textColor);
			}
			else if constexpr (std::same_as<SpecType, ComponentDefinition::Render::Sprite2D>)
			{
				auto handle = storage->FindHandle(parsedSpec._spriteKey);
				if (!handle)
					return std::nullopt;
				auto payload = storage->FindPayload(*handle);
				auto bitmap = std::get_if<Resource::Bitmap>(payload);
				if (!bitmap)
					return std::nullopt;

				Vector2<int> st{ 0,0 };
				Vector2<int> ed{ static_cast<int>(bitmap->width),
				static_cast<int>(bitmap->height) };
				return RenderSpec::Sprite2D::Create()
					.Handle(*handle)
					.SourceRect(Rect2<int>{st, ed})
					.SetAnchor(parsedSpec._anchor)
					.FlipX(parsedSpec._flipX)
					.FlipY(parsedSpec._flipY);
			}
		};

	return std::visit(parsedSpecConverter, std::move(spec));
}

std::unordered_map<std::wstring, ResourceHandle> ObjectBlueprintBuilder::BuildAnimationClip
(
	const ResourceStorage* storage, 
	std::unordered_map<std::wstring, std::wstring>&& clipAliases
)
{
	std::unordered_map<std::wstring, ResourceHandle> clips{};
	for (auto& [key, alias] : clipAliases)
	{
		auto handle = storage->FindHandle(alias);
		if (!handle)
		{
			// Parse Error
			continue;
		}
		clips.emplace(std::move(key), *handle);
	}
	return clips;
}
