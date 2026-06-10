#pragma once
#include "Graphic/API/GDIRenderCommand.h"

namespace EventData
{
	struct RenderComponent;
}
struct RenderComponent : public ComponentBase
{
private:
	using RenderPayload = RenderSpec::Payload;
public:
	RenderLayer		_layer;
	RenderSpace		_space;

	RenderPayload _payload;
private:
	void ApplyPatchPayload(RenderSpec::Update::Payload&& payload);
public:
	RenderComponent();
	~RenderComponent();

	void ApplyData(ObjectData::Render&& data);
};
