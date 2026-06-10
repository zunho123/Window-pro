#pragma once

enum class RenderLayer
{
	None,
	Background,
	Terrain,
	Object,
	Projectile,
	UI
};

enum class RenderSpace
{
	None,
	World,
	Screen,
};

enum class RenderAPITarget
{
	None,
	GDI,
};

class RenderCommand
{
public:
	RenderAPITarget		_apiTarget{ RenderAPITarget::None };
	RenderLayer			_layer{ RenderLayer::None };
public:
	RenderCommand() = default;
	virtual ~RenderCommand() = default;

	RenderCommand&		Layer(RenderLayer Layer)&;
	RenderCommand&&		Layer(RenderLayer Layer)&&;

};
