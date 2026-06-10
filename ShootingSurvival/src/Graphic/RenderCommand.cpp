#include "pch.h"
#include "Graphic/RenderCommand.h"

RenderCommand& RenderCommand::Layer(RenderLayer Layer)&
{
	_layer = Layer;
	return *this;
}
RenderCommand&& RenderCommand::Layer(RenderLayer Layer)&&
{
	_layer = Layer;
	return std::move(*this);
}