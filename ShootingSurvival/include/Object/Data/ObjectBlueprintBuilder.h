#pragma once
#include "ObjectData.h"
#include "BlueprintDefinition.h"
#include "ObjectBlueprint.h"
class ResourceStorage;
class ObjectBlueprintBuilder
{
public:
	static ObjectBlueprint Build
	(
		const ResourceStorage* storage,
		const std::unordered_map<std::wstring, std::wstring>& fontMap,
		BlueprintDefinition&& definition
	);
private:
	static ObjectData::ComponentPayload BuildParam
	(
		const ResourceStorage* storage,
		const std::unordered_map<std::wstring, std::wstring>& fontMap,
		ObjectDefinition::ComponentParam&& payload
	);
	
	static std::optional<RenderSpec::Payload> BuildRenderSpec
	(
		const ResourceStorage* storage,
		const std::unordered_map<std::wstring, std::wstring>& fontMap,
		ComponentDefinition::Render::Spec&& render
	);

	static std::unordered_map<std::wstring, ResourceHandle>
		BuildAnimationClip(const ResourceStorage* storage,
			std::unordered_map<std::wstring, std::wstring>&& clipAliases);
};

