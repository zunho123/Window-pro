#pragma once
#include "Base/SystemBase.h"

using CurrentRenderCommand = class GDIRenderCommand;


class World;
class Camera2;
struct RenderComponent;
struct TransformComponent;

namespace RenderSpec
{
	struct Segment2D;
}

class BuildWorldSegmentRenderCommand
{
	friend class BuildWorldRenderCommand;
	std::optional<CurrentRenderCommand> operator()
	(
		const RenderComponent&,
		const RenderSpec::Segment2D&,
		const TransformComponent&,
		const Camera2&
	);
};

class BuildScreenSegmentRenderCommand
{
	friend class BuildScreenRenderCommand;
	CurrentRenderCommand operator()
	(
		const RenderComponent&,
		const RenderSpec::Segment2D&,
		const TransformComponent&
	);
};

class BuildWorldRenderCommand
{
	BuildWorldSegmentRenderCommand _buildSegment;

	friend class CreateGDIRenderCommand;
	std::optional<CurrentRenderCommand> operator()
	(
		const RenderComponent&,
		const TransformComponent&,
		const Camera2&
	);
};

class BuildScreenRenderCommand
{
	BuildScreenSegmentRenderCommand _buildSegment;

	friend class CreateGDIRenderCommand;
	std::optional<CurrentRenderCommand> operator()
	(
		const RenderComponent&,
		const TransformComponent&
	);
};

class CreateGDIRenderCommand
{
	BuildWorldRenderCommand _buildWorld;
	BuildScreenRenderCommand _buildScreen;

private:
	friend class RenderSystem;
	std::optional<CurrentRenderCommand> operator()(
		[[maybe_unused]]
		ObjectID id,
		const RenderComponent&,
		const TransformComponent&,
		const Camera2&
	);
};

class RenderSystem : public SystemBase
{
	CreateGDIRenderCommand _createCommand;
public:
	std::vector<CurrentRenderCommand> Update
	(
		World& world,
		const Camera2& camera
	);
};
