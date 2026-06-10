#include "pch.h"
#include "Object/System/UISystem.h"

#include "Scene/World/World.h"
void UISystem::Update(
	World& world, 
	const std::optional<InputSnapshot>& snapshot
)
{
	if (!snapshot)
		return;
	world.ForEachActive<UIComponent, TransformComponent>
	(
		[&](ObjectID id, UIComponent& ui, TransformComponent& transform)
		{
			if(ui.followMouse)
				_followMousePos(ui, transform, snapshot->mousePos);
		}
	);
}

void UISystem::UpdateResolution(World& world, const Vector2<LONG>& clientSize)
{
	if (clientSize.x <= 0 || clientSize.y <= 0) return;
	world.ForEachActive<UIComponent, TransformComponent, RenderComponent>
	(
		[&](ObjectID id, UIComponent& ui, TransformComponent& transform,
			RenderComponent& render)
		{
			_resizeObjects(ui, transform, render, clientSize);
		}
	);
}

void FollowMousePos::operator()
(
	UIComponent& ui, 
	TransformComponent& transform,
	const Vector2<LONG>& mousePos
)
{
	Vector2<float> pos{ static_cast<float>(mousePos.x),
		static_cast<float>(mousePos.y) };
	transform.pos = pos;
}

void ResizeObjects::operator()
(
	UIComponent& ui, 
	TransformComponent& transform,
	RenderComponent& render,
	const Vector2<LONG>& clientSize
)
{

	if (clientSize == ui.currentResolution)
		return;

	ui.scale = Vector2<float>
	{ 
		static_cast<float>(clientSize.x) /
	ui.currentResolution.x, 
		static_cast<float>(clientSize.y) /
	ui.currentResolution.y 
	};

	transform.pos = Vector2<float>
	{ transform.pos.x * ui.scale.x,
	transform.pos.y * ui.scale.y };

	transform.size = Vector2<float>{ transform.size.x * ui.scale.x,
	transform.size.y * ui.scale.y };

	auto payloadVisitor = [&](auto& renderPayload)
	{
		using RenderPayload = std::remove_cvref_t<decltype(renderPayload)>;
		if constexpr (std::same_as<RenderPayload, RenderSpec::Rect2D>)
		{
			renderPayload._outlineWidth = static_cast<uint32>(renderPayload._outlineWidth *std::min(ui.scale.x, ui.scale.y));
		}
		else if constexpr (std::same_as<RenderPayload, RenderSpec::Text2D>)
		{
			renderPayload._fontSize = static_cast<int>(renderPayload._fontSize *std::min(ui.scale.x, ui.scale.y));
		}
	};

	std::visit(payloadVisitor, render._payload);

	ui.currentResolution = clientSize;
}
