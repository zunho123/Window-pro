#include "pch.h"
#include "Graphic/API/GDIRenderCommand.h"


GDIRenderCommand::GDIRenderCommand()
{
	_apiTarget = RenderAPITarget::GDI;
}

GDIRenderCommand GDIRenderCommand::Create()
{
	return GDIRenderCommand{};
}

GDIRenderCommand& GDIRenderCommand::Layer(RenderLayer layer)&
{
	RenderCommand::Layer(layer);
	return *this;
}

GDIRenderCommand&& GDIRenderCommand::Layer(RenderLayer layer)&&
{
	RenderCommand::Layer(layer);
	return std::move(*this);
}

GDIRenderCommand& GDIRenderCommand::Payload(RenderSpec::Payload payload)&
{
	_renderPayload = std::move(payload);
	return *this;
}

GDIRenderCommand&& GDIRenderCommand::Payload(RenderSpec::Payload payload)&&
{
	_renderPayload = std::move(payload);
	return std::move(*this);
}

GDIRenderCommand& GDIRenderCommand::DestCenterPos(Vector2<float> destPos)&
{
	_destCenterPos = destPos;
	return *this;
}

GDIRenderCommand&& GDIRenderCommand::DestCenterPos(Vector2<float> destPos)&&
{
	_destCenterPos = destPos;
	return std::move(*this);
}

GDIRenderCommand& GDIRenderCommand::DestSize(Vector2<float> destSize)&
{
	_destSize = destSize;
	return *this;
}

GDIRenderCommand&& GDIRenderCommand::DestSize(Vector2<float> destSize)&&
{
	_destSize = destSize;
	return std::move(*this);
}