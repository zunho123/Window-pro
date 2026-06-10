#pragma once
#include "Parser.h"

#include "Parse/Data/ObjectDefinition.h"

#include <unordered_map>
#include <variant>
#include <vector>
#include <optional>

template<>
class Parser<ParseType::Define>
{
	enum class DefineParserMode
	{
		None,
		Default,
		Weapon,
		Enemy
	};

	enum class ComponentMode
	{
		None,
		// common object
		Transform,
		Render,
		Animation,
		Collision,
		RigidBody,

		// Weapon
		Weapon,
		WeaponRecoil,

		Camera,
		Player,
		UI,

		Lifeform,
		EnemyAI,
		Sensor,
	};

	struct ParseState
	{
		DefineParserMode parserMode{ DefineParserMode::None };
		ComponentMode componentMode{ComponentMode::None};
		
		std::optional<std::wstring> currentDefineKey{ std::nullopt };
		std::optional<size_t> currentComponentIdx{ std::nullopt };
	};

public:
	static ParsedDefine Parse(Bytes&& bytes)
	{
		ParseState state{};
		ParsedDefine definitions{};
		std::string parsedText{ ParserUtil::Convert::ByteToString(std::move(bytes)) };
		// Read line
		size_t lineIdx{ 0 };
		size_t textSize{ parsedText.size() };
		while (lineIdx < textSize)
		{
			size_t newlineIdx = parsedText.find('\n', lineIdx);
			std::string_view line;

			if (newlineIdx == std::string::npos)
			{
				line = std::string_view{ parsedText }.substr(lineIdx);
				lineIdx = textSize;
			}
			else
			{
				line = std::string_view{ parsedText }.substr(lineIdx, newlineIdx - lineIdx);
				lineIdx = newlineIdx + 1;
			}

			line = ParserUtil::Line::CleanLine(line);
			if (line.empty())
				continue;

			ParseLine(line, definitions, state);
		}

		return definitions;
	}
private:
	static void ParseLine(
		std::string_view line,
		ParsedDefine& definitions,
		ParseState& parseState)
	{

		if (ParseDefinitionSection(line, definitions, parseState))
			return;

		if (parseState.parserMode != DefineParserMode::None
			&& ParseDefinitionMarker(line, definitions, parseState))
			return;
		ParserUtil::KeyValueView keyVal = ParserUtil::Line::SplitKeyValue(line);
		if (!keyVal.valid)
			return;

		ParseComponentData(keyVal, definitions, parseState);
	}

	static bool ParseDefinitionSection(
		std::string_view line,
		ParsedDefine& ret,
		ParseState& parseState
	)
	{
		if (line == "[[Default]]")
		{
			parseState.parserMode = DefineParserMode::Default;
			parseState.componentMode = ComponentMode::None;
			ret.type = DefineType::Default;
			return true;
		}
		else if (line == "[[Weapon]]")
		{
			parseState.parserMode = DefineParserMode::Weapon;
			parseState.componentMode = ComponentMode::None;
			ret.type = DefineType::Weapon;
			return true;
		}
		else if (line == "[[Enemy]]")
		{
			parseState.parserMode = DefineParserMode::Enemy;
			parseState.componentMode = ComponentMode::None;
			ret.type = DefineType::Enemy;
			return true;
		}
		return false;
	}

	static bool ParseDefinitionMarker(
		std::string_view line,
		ParsedDefine& ret,
		ParseState& state
	)
	{
		if (line.front() == '@')
		{
			line.remove_prefix(1);
			if (line.empty())
			{
				return true;
			}
			line = ParserUtil::Line::Trim(line);
			std::wstring objectKey{ ParserUtil::Convert::Utf8ToWide(line) };
			ObjectDefinition object{};

			auto [key, inserted] = ret.definitions.try_emplace(objectKey, object);
			if (!inserted)
			{
				// duplicated object key or error
				state.currentDefineKey = std::nullopt;
				state.currentComponentIdx = std::nullopt;
				state.componentMode = ComponentMode::None;
				return true;
			}
			state.currentDefineKey = objectKey;
			state.currentComponentIdx = std::nullopt;
			state.componentMode = ComponentMode::None;
			return true;
		}

		if (!state.currentDefineKey)
		{
			// Index did not registered
			return true;
		}

		auto it = ret.definitions.find(*state.currentDefineKey);
		if (it == ret.definitions.end())
			return true;

		ObjectDefinition& object = it->second;
		size_t componentIdx = object._params.size();
		if (line == "+Transform")
		{
			state.componentMode = ComponentMode::Transform;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Transform{});
			return true;
		}
		else if (line == "+Render")
		{
			state.componentMode = ComponentMode::Render;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Render{});
			return true;
		}
		else if (line == "+Animation")
		{
			state.componentMode = ComponentMode::Animation;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Animation{});
			return true;
		}
		else if (line == "+Collision")
		{
			state.componentMode = ComponentMode::Collision;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Collision{});
			return true;
		}
		else if (line == "+RigidBody")
		{
			state.componentMode = ComponentMode::RigidBody;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::RigidBody{});
			return true;
		}
		else if (line == "+Weapon")
		{
			state.componentMode = ComponentMode::Weapon;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Weapon{});
			return true;
		}
		else if (line == "+WeaponRecoil")
		{
			state.componentMode = ComponentMode::WeaponRecoil;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::WeaponRecoil{});
			return true;
		}

		else if (line == "+Camera")
		{
			state.componentMode = ComponentMode::Camera;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Camera{});
			return true;
		}
		else if (line == "+Player")
		{
			state.componentMode = ComponentMode::Player;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::Player{});
			return true;
		}
		else if (line == "+UI")
		{
			state.componentMode = ComponentMode::UI;
			state.currentComponentIdx = componentIdx;
			object._params.push_back(ComponentDefinition::UI{});
			return true;
		}
		return false;
	}

	static void ParseComponentData(
		ParserUtil::KeyValueView& keyValView,
		ParsedDefine& ret,
		ParseState& state
	)
	{
		// TODO
		if (!state.currentDefineKey
			|| !keyValView.valid
			|| !state.currentComponentIdx.has_value())
			return;

		auto it = ret.definitions.find(*state.currentDefineKey);
		if (it == ret.definitions.end())
			return;

		ObjectDefinition& object = it->second;

		if (*state.currentComponentIdx >= object._params.size())
			return;

		auto& param = object._params[*state.currentComponentIdx];

		const auto key = keyValView.key;
		const auto val = keyValView.val;

		if (state.componentMode == ComponentMode::Transform)
		{
			auto* transform = std::get_if<ComponentDefinition::Transform>(&param);
			if (!transform)
				return;
			if (key == "pos")
			{
				auto parsedPos = ParserUtil::Value::ParseTuple<float, 2>(val);
				if (!parsedPos)
				{
					return;
				}
				transform->_pos = *parsedPos;
			}
			else if (key == "size")
			{
				auto parsedSize = ParserUtil::Value::ParseTuple<float, 2>(val);
				if (!parsedSize)
				{
					return;
				}
				transform->_size = *parsedSize;
			}
		}
		else if (state.componentMode == ComponentMode::Render)
		{
			auto* render = std::get_if<ComponentDefinition::Render>(&param);
			if (!render)
				return;
			if (key == "layer")
			{
				if (val == "background")
				{
					render->_layer = RenderLayer::Background;
				}
				else if (val == "terrain")
				{
					render->_layer = RenderLayer::Terrain;
				}
				else if (val == "object")
				{
					render->_layer = RenderLayer::Object;
				}
				else if (val == "projectile")
				{
					render->_layer = RenderLayer::Projectile;
				}
				else if (val == "ui")
				{
					render->_layer = RenderLayer::UI;
				}
			}

			else if (key == "space")
			{
				if (val == "world")
				{
					render->_space = RenderSpace::World;
				}
				else if (val == "screen")
				{
					render->_space = RenderSpace::Screen;
				}
			}

			else if (key == "spec")
			{
				if (val == "segment2d")
				{
					render->_spec = ComponentDefinition::Render::Segment2D{};
				}
				else if (val == "rect2d")
				{
					render->_spec = ComponentDefinition::Render::Rect2D{};
				}
				else if (val == "ellipse2d")
				{
					render->_spec = ComponentDefinition::Render::Ellipse2D{};
				}
				else if (val == "text2d")
				{
					render->_spec = ComponentDefinition::Render::Text2D{};
				}
				else if (val == "sprite2d")
				{
					render->_spec = ComponentDefinition::Render::Sprite2D{};
				}
			}
			else if (auto specKey = ParserUtil::Hierarchy::StripPrefix(key, "segment2d."))
			{
				auto* segment2d = std::get_if<ComponentDefinition::Render::Segment2D>(&render->_spec);
				if (!segment2d)
				{
					return;
				}
				if (*specKey == "start")
				{
					auto parsedStartPos = ParserUtil::Value::ParseTuple<float, 2>(val);
					if (!parsedStartPos)
					{
						return;
					}
					segment2d->_start = *parsedStartPos;
				}
				else if (*specKey == "end")
				{
					auto parsedEndPos = ParserUtil::Value::ParseTuple<float, 2>(val);
					if (!parsedEndPos)
					{
						return;
					}
					segment2d->_end = *parsedEndPos;
				}
				else if (*specKey == "color")
				{
					auto parsedColor = ParserUtil::Value::ParseTuple<uint32, 4>(val);
					if (!parsedColor)
					{
						return;
					}
					segment2d->_color = ParserUtil::Value::ParseColor4I(*parsedColor);
				}
				else if (*specKey == "width")
				{
					auto parsedWidth = ParserUtil::Value::Parse<uint32>(val);
					if (!parsedWidth)
					{
						return;
					}
					segment2d->_width = *parsedWidth;
				}
			}
			else if (auto specKey = ParserUtil::Hierarchy::StripPrefix(key, "rect2d."))
			{
				auto* rect2d = std::get_if<ComponentDefinition::Render::Rect2D>(&render->_spec);
				if (!rect2d)
				{
					return;
				}

				if (*specKey == "fill")
				{
					auto parsedFillColor = ParserUtil::Value::ParseTuple<uint32, 4>(val);
					if (!parsedFillColor)
					{
						return;
					}
					rect2d->_fillColor = ParserUtil::Value::ParseColor4I(*parsedFillColor);
				}
				else if (auto outlineKey = ParserUtil::Hierarchy::StripPrefix(*specKey, "outline."))
				{
					if (*outlineKey == "color")
					{
						auto parsedOutlineColor = ParserUtil::Value::ParseTuple<uint32, 4>(val);
						if (!parsedOutlineColor)
						{
							return;
						}
						rect2d->_outlineColor = ParserUtil::Value::ParseColor4I(*parsedOutlineColor);
					}
					else if (*outlineKey == "width")
					{
						auto parsedOutlineWidth = ParserUtil::Value::Parse<uint32>(val);
						if (!parsedOutlineWidth)
						{
							return;
						}
						rect2d->_outlineWidth = *parsedOutlineWidth;
					}
				}
			}
			else if (auto specKey = ParserUtil::Hierarchy::StripPrefix(key, "ellipse2d."))
			{
				auto* ellipse2d = std::get_if<ComponentDefinition::Render::Ellipse2D>(&render->_spec);
				if (!ellipse2d)
				{
					return;
				}

				if (*specKey == "fill")
				{
					auto parsedFillColor = ParserUtil::Value::ParseTuple<uint32, 4>(val);
					if (!parsedFillColor)
					{
						return;
					}
					ellipse2d->_fillColor = ParserUtil::Value::ParseColor4I(*parsedFillColor);
				}
				else if (auto outlineKey = ParserUtil::Hierarchy::StripPrefix(*specKey, "outline."))
				{
					if (*outlineKey == "color")
					{
						auto parsedOutlineColor = ParserUtil::Value::ParseTuple<uint32, 4>(val);
						if (!parsedOutlineColor)
						{
							return;
						}
						ellipse2d->_outlineColor = ParserUtil::Value::ParseColor4I(*parsedOutlineColor);
					}
					else if (*outlineKey == "width")
					{
						auto parsedOutlineWidth = ParserUtil::Value::Parse<uint32>(val);
						if (!parsedOutlineWidth)
						{
							return;
						}
						ellipse2d->_outlineWidth = *parsedOutlineWidth;
					}
				}
			}
			else if (auto specKey = ParserUtil::Hierarchy::StripPrefix(key, "text2d."))
			{
				auto* text2d = std::get_if<ComponentDefinition::Render::Text2D>(&render->_spec);
				if (!text2d)
				{
					return;
				}

				if (*specKey == "font")
				{
					text2d->_fontKey = ParserUtil::Convert::Utf8ToWide(val);
				}
				else if (*specKey == "fontSize")
				{
					auto parsedFontSize = ParserUtil::Value::Parse<int>(val);
					if (!parsedFontSize)
					{
						return;
					}
					text2d->_fontSize = *parsedFontSize;
				}
				else if (*specKey == "label")
				{
					auto unespacedLabel = UnescapeString(val);
					text2d->_label = ParserUtil::Convert::Utf8ToWide(unespacedLabel);
				}
				else if (*specKey == "color")
				{
					auto parsedColor = ParserUtil::Value::ParseTuple<uint32, 4>(val);
					if (!parsedColor)
					{
						return;
					}
					text2d->_textColor = ParserUtil::Value::ParseColor4I(*parsedColor);
				}
			}
			else if (auto specKey = ParserUtil::Hierarchy::StripPrefix(key, "sprite2d."))
			{
				auto* sprite2d = std::get_if<ComponentDefinition::Render::Sprite2D>(&render->_spec);
				if (!sprite2d)
				{
					return;
				}

				if (*specKey == "resource")
				{
					sprite2d->_spriteKey = ParserUtil::Convert::Utf8ToWide(val);
				}
				else if (*specKey == "anchor")
				{
					if (val == "topLeft")
					{
						sprite2d->_anchor = BitmapAnchor::TopLeft;
					}
					else if (val == "topCenter")
					{
						sprite2d->_anchor = BitmapAnchor::TopCenter;
					}
					else if (val == "topRight")
					{
						sprite2d->_anchor = BitmapAnchor::TopRight;
					}
					else if (val == "centerLeft")
					{
						sprite2d->_anchor = BitmapAnchor::CenterLeft;
					}
					else if (val == "centerRight")
					{
						sprite2d->_anchor = BitmapAnchor::CenterRight;
					}
					else if (val == "bottomLeft")
					{
						sprite2d->_anchor = BitmapAnchor::BottomLeft;
					}
					else if (val == "bottomCenter")
					{
						sprite2d->_anchor = BitmapAnchor::BottomCenter;
					}
					else if (val == "bottomRight")
					{
						sprite2d->_anchor = BitmapAnchor::BottomRight;
					}
				}
				else if (*specKey == "flipX")
				{
					if (val == "true")
					{
						sprite2d->_flipX = true;
					}
				}
				else if (*specKey == "flipY")
				{
					if (val == "true")
					{
						sprite2d->_flipY = true;
					}
				}
			}
		}
		else if (state.componentMode == ComponentMode::Player)
		{
			auto* player = std::get_if<ComponentDefinition::Player>(&param);
			if (!player)
			{
				return;
			}
		}
		else if (state.componentMode == ComponentMode::Camera)
		{
			auto* camera = std::get_if<ComponentDefinition::Camera>(&param);
			if (!camera)
			{
				return;
			}

			if (auto cameraKey = ParserUtil::Hierarchy::StripPrefix(key, "camera."))
			{
				if (*cameraKey == "pos")
				{
					auto parsedPos = ParserUtil::Value::ParseTuple<float, 2>(val);
					if (!parsedPos)
					{
						return;
					}
					camera->_pos = *parsedPos;
				}
				else if (*cameraKey == "zoom")
				{
					auto parsedZoom = ParserUtil::Value::Parse<float>(val);
					if (!parsedZoom)
					{
						return;
					}
					camera->_zoom = *parsedZoom;
				}
				else if (*cameraKey == "rotation")
				{
					auto parsedRotation = ParserUtil::Value::Parse<float>(val);
					if (!parsedRotation)
					{
						return;
					}
					camera->_rotation = *parsedRotation;
				}
			}
		}
		else if (state.componentMode == ComponentMode::Animation)
		{
			auto* animation = std::get_if<ComponentDefinition::Animation>(&param);
			if (!animation)
			{
				return;
			}
			if (key == "init")
			{
				animation->_initAnimationKey = ParserUtil::Convert::Utf8ToWide(val);
			}
			else if (key == "playing")
			{
				if (val == "true")
				{
					animation->_playing = true;
				}
				else if (val == "false")
				{
					animation->_playing = false;
				}
			}
			else if (key == "loop")
			{
				if (val == "true")
				{
					animation->_loop = true;
				}
				else if (val == "false")
				{
					animation->_loop = false;
				}
			}
			else if (auto clipKey = ParserUtil::Hierarchy::StripPrefix(key, "clips."))
			{
				if (clipKey->empty() || val.empty())
				{
					return;
				}

				auto [it, inserted] = animation->_clipAliases.try_emplace(
					ParserUtil::Convert::Utf8ToWide(*clipKey), ParserUtil::Convert::Utf8ToWide(val));
				if (!inserted)
				{
					// Duplicated Error
					return;
				}
			}
		}
		else if (state.componentMode == ComponentMode::Collision)
		{
			auto* collision = std::get_if<ComponentDefinition::Collision>(&param);
			if (!collision)
			{
				assert(collision);
				return;
			}
			if (key == "type")
			{
				if (val == "aabb")
				{
					collision->_payload = Bounding::AABB{};
				}
				else if (val == "segment2d")
				{
					collision->_payload = Bounding::Segment2D{};
				}
			}
			else if (key == "layer")
			{
				if (val == "background")
				{
					collision->_layer = CollisionLayer::Background;
				}
				else if (val == "terrain")
				{
					collision->_layer = CollisionLayer::Terrain;
				}
				else if (val == "player")
				{
					collision->_layer = CollisionLayer::Player;
				}
				else if (val == "playerProjectile")
				{
					collision->_layer = CollisionLayer::PlayerProjectile;
				}
				else if (val == "interactable")
				{
					collision->_layer = CollisionLayer::Interactable;
				}
				else if (val == "pickup")
				{
					collision->_layer = CollisionLayer::Pickup;
				}
				else if (val == "destructible")
				{
					collision->_layer = CollisionLayer::Destructible;
				}
				else if (val == "neutralProjectile")
				{
					collision->_layer = CollisionLayer::NeutralProjectile;
				}
				else if (val == "enemy")
				{
					collision->_layer = CollisionLayer::Enemy;
				}
				else if (val == "hostileProjectile")
				{
					collision->_layer = CollisionLayer::HostileProjectile;
				}
				else if (val == "ui")
				{
					collision->_layer = CollisionLayer::UI;
				}
			}
			else if (key == "mask")
			{
				if (val == "terrain")
				{
					collision->_mask = CollisionMaskPreset::Terrain;
				}
				else if (val == "player")
				{
					collision->_mask = CollisionMaskPreset::Player;
				}
				else if (val == "playerProjectile")
				{
					collision->_mask = CollisionMaskPreset::PlayerProjectile;
				}
				else if (val == "interactable")
				{
					collision->_mask = CollisionMaskPreset::Interactable;
				}
				else if (val == "pickup")
				{
					collision->_mask = CollisionMaskPreset::Pickup;
				}
				else if (val == "destructible")
				{
					collision->_mask = CollisionMaskPreset::Destructible;
				}
				else if (val == "neutralProjectile")
				{
					collision->_mask = CollisionMaskPreset::NeutralProjectile;
				}
				else if (val == "enemy")
				{
					collision->_mask = CollisionMaskPreset::Enemy;
				}
				else if (val == "hostileProjectile")
				{
					collision->_mask = CollisionMaskPreset::HostileProjectile;
				}
			}
			else if (key == "mode")
			{
				if (val == "solid")
				{
					collision->_mode = CollisionMode::Solid;
				}
				else if (val == "trigger")
				{
					collision->_mode = CollisionMode::Trigger;
				}
			}

			else if (auto aabbKey = ParserUtil::Hierarchy::StripPrefix(key, "aabb."))
			{
				if (*aabbKey == "rect")
				{
					auto* aabb = std::get_if<Bounding::AABB>(&collision->_payload);
					if (!aabb)
					{
						assert(aabb);
						return;
					}
					auto parsedRect = ParserUtil::Value::ParseTuple<float, 4>(val);
					if (!parsedRect)
						return;

					Vector2<float> u{ (*parsedRect)[0], (*parsedRect)[1] };
					Vector2<float> v{ (*parsedRect)[2], (*parsedRect)[3] };

					aabb->localOverride = Rect2<float>{ u,v };
				}
			}
		}
		else if (state.componentMode == ComponentMode::RigidBody)
		{
			auto* rigidBody = std::get_if<ComponentDefinition::RigidBody>(&param);
			if (!rigidBody)
			{
				assert(rigidBody);
				return;
			}
			if (key == "type")
			{
				if (val == "static")
				{
					rigidBody->_invMass = 0.f;
					rigidBody->_density = 0.f;
					rigidBody->_type = BodyType::Static;
				}
				else if (val == "dynamic")
				{
					rigidBody->_type = BodyType::Dynamic;
				}
			}
			else if (key == "velocity")
			{
				auto parsedVelocity = ParserUtil::Value::ParseTuple<float, 2>(val);
				if (!parsedVelocity)
				{
					return;
				}
				rigidBody->_velocity = *parsedVelocity;
			}
			else if (key == "gravityScale")
			{
				auto parsedGravityScale = ParserUtil::Value::Parse<float>(val);
				if (!parsedGravityScale)
				{
					return;
				}
				rigidBody->_gravityScale = *parsedGravityScale;
			}
			else if (key == "density")
			{
				if (rigidBody->_type == BodyType::Static)
					return;
				auto parsedDensity = ParserUtil::Value::Parse<float>(val);
				if (!parsedDensity)
					return;
				rigidBody->_density = *parsedDensity;
			}
		}
		else if (state.componentMode == ComponentMode::UI)
		{

		}
		else if (state.componentMode == ComponentMode::Weapon)
		{
			auto weapon = std::get_if<ComponentDefinition::Weapon>(&param);
			if (!weapon)
				return;

			if (key == "type")
			{
				if (val == "gun")
				{
					weapon->_type = WeaponType::Gun;
				}
				else if (val == "knife")
				{
					weapon->_type = WeaponType::Knife;
				}
			}
			else if (key == "fireMode")
			{
				if (val == "semi")
				{
					weapon->_fireMode = FireMode::Semi;
				}
				else if (val == "auto")
				{
					weapon->_fireMode = FireMode::Auto;
				}
				else if (val == "burst")
				{
					weapon->_fireMode = FireMode::Burst;
				}
			}
			else if (key == "damageType")
			{
				if (val == "fire")
				{
					weapon->_damageType = DamageType::Fire;
				}
				else if (val == "ice")
				{
					weapon->_damageType = DamageType::Ice;
				}
				else if (val == "shock")
				{
					weapon->_damageType = DamageType::Shock;
				}
			}
			else if (key == "damage")
			{
				auto parsedDamage = ParserUtil::Value::Parse<float>(val);
				if (!parsedDamage)
					return;

				weapon->_damage = *parsedDamage;
			}
			else if (key == "mobility")
			{
				auto parsedMobility = ParserUtil::Value::Parse<float>(val);
				if (!parsedMobility)
					return;

				weapon->_mobility = *parsedMobility;
			}
			else if (key == "cooldown")
			{
				auto parsedCooldown = ParserUtil::Value::Parse<float>(val);
				if (!parsedCooldown)
					return;

				weapon->_cooldown = *parsedCooldown;
			}
			else if (key == "cameraKick")
			{
				auto parsedCameraKick = ParserUtil::Value::Parse<float>(val);
				if (!parsedCameraKick)
					return;

				weapon->_cameraKick = *parsedCameraKick;
			}
			else if (key == "range")
			{
				auto parsedRange = ParserUtil::Value::Parse<float>(val);
				if (!parsedRange)
					return;

				weapon->_range = *parsedRange;
			}
			else if (key == "maxAmmo")
			{
				auto parsedMaxAmmo = ParserUtil::Value::Parse<uint32>(val);
				if (!parsedMaxAmmo)
					return;

				weapon->_maxAmmo = *parsedMaxAmmo;
			}
			else if (key == "maxSpareAmmo")
			{
				auto parsedMaxSpareAmmo = ParserUtil::Value::Parse<uint32>(val);
				if (!parsedMaxSpareAmmo)
					return;

				weapon->_maxSpareAmmo = *parsedMaxSpareAmmo;
			}
		}
	}

	static std::string UnescapeString(std::string_view line)
	{
		std::string out;

		size_t lineSize{ line.size() };
		out.reserve(lineSize);

		for (size_t i = 0; i < lineSize; ++i)
		{
			if (line[i] == '\\' && i + 1 < lineSize)
			{
				const char next{ line[i + 1] };

				if (next == 'n')
				{
					out.push_back('\n');
					++i;
					continue;
				}
				else if (next == 't')
				{
					out.push_back('\t');
					++i;
					continue;
				}
				else if (next == '\\')
				{
					out.push_back('\\');
					++i;
					continue;
				}
			}
			out.push_back(line[i]);
		}
		return out;
	}
};

using DefinitionParser = Parser<ParseType::Define>;