#pragma once
#include "Graphic/RenderSpec.h"
#include "Graphic/RenderCommand.h"
class GDIRenderCommand : public RenderCommand
{
	using RenderPayload = RenderSpec::Payload;
public:
	// center pos of destination
	Vector2<float>	_destCenterPos{};
	Vector2<float>	_destSize{};

	RenderPayload	_renderPayload{};
public:
	GDIRenderCommand();
	~GDIRenderCommand() = default;

	bool operator<  (const GDIRenderCommand& rhs) const noexcept
	{
		return std::to_underlying(_layer) < 
			std::to_underlying(rhs._layer);
	}

	static GDIRenderCommand Create();

	GDIRenderCommand&	Layer(RenderLayer layer)&;
	GDIRenderCommand&& Layer(RenderLayer layer)&&;
	GDIRenderCommand&	Payload(RenderSpec::Payload spec)&;
	GDIRenderCommand&& Payload(RenderSpec::Payload spec)&&;

	GDIRenderCommand&	DestCenterPos(Vector2<float> destPos)&;
	GDIRenderCommand&& DestCenterPos(Vector2<float> destPos)&&;
	GDIRenderCommand&	DestSize(Vector2<float> destSize)&;
	GDIRenderCommand&& DestSize(Vector2<float> destSize)&&;

};