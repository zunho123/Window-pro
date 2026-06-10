#pragma once

#include "Object/System/Base/SystemBase.h"
struct InputSnapshot;

namespace EventData
{
	struct WindowResolution;
}

struct UIComponent;
struct TransformComponent;
struct RenderComponent;

struct FollowMousePos
{
	void operator()(UIComponent& ui, TransformComponent& transform,
		const Vector2<LONG>& mousePos);
};
struct ResizeObjects
{
	void operator()(
		UIComponent& ui,
		TransformComponent& transform,
		RenderComponent& render,
		const Vector2<LONG>& clientSize);
};
class UISystem : public SystemBase
{
private:
	FollowMousePos _followMousePos;
	ResizeObjects _resizeObjects;
public:
	void Update(World&, 
	const std::optional<InputSnapshot>&
	snapshot);
	void UpdateResolution(World&, const Vector2<LONG>&);

	void OnEvent(Event&);
};

