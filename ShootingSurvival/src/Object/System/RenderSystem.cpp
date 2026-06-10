#include "pch.h"
#include "Graphic/API/GDIRenderCommand.h"
#include "Scene/World/Camera2.h"
#include "Object/Component/TransformComponent.h"
#include "Object/Component/RenderComponent.h"
#include "Object/System/RenderSystem.h"

#include "Scene/World/World.h"
using CurrentRenderCommand = GDIRenderCommand;

std::vector<CurrentRenderCommand> RenderSystem::Update
(
    World& world,
    const Camera2& camera
)
{
    std::vector<CurrentRenderCommand> ret{};
    ret.reserve(world.GetActiveComponentCount<RenderComponent>());

    world.ForEachActive<RenderComponent, TransformComponent>(
        [&](ObjectID id, RenderComponent& render, TransformComponent& transform)
        {
            auto command = _createCommand(id,render, transform, camera);
            if (command)
                ret.emplace_back(std::move(*command));
        }
    );
    return ret;
}

std::optional<CurrentRenderCommand>
CreateGDIRenderCommand::operator()
(
    ObjectID id,
    const RenderComponent& render,
    const TransformComponent& transform,
    const Camera2& camera
    )
{
    if (render._space == RenderSpace::World)
    {
        return _buildWorld(render, transform, camera);
    }
    else
    {
        return _buildScreen(render, transform);
    }
}

std::optional<CurrentRenderCommand> BuildWorldRenderCommand::operator()
(
    const RenderComponent& render,
    const TransformComponent& transform,
    const Camera2& camera)
{
    const auto worldBuilder = [&](const auto& payload)
        -> std::optional<CurrentRenderCommand>
        {
            using PayloadType = std::remove_cvref_t<decltype(payload)>;
            if constexpr (std::same_as<PayloadType, RenderSpec::Segment2D>)
            {
                return _buildSegment(render, payload, transform, camera);
            }
            else if constexpr (std::same_as<PayloadType, RenderSpec::Sprite2D>)
            {
                if (!payload._srcRect)
                    return std::nullopt;
                Vector2<float> dstSize{ 
                    static_cast<float>(payload._srcRect->width()),
                static_cast<float>(payload._srcRect->height())
                };
                dstSize.x *= transform.size.x;
                dstSize.y *= transform.size.y;

                if (camera.IsCulledByViewportProjection(
                    transform.pos,
                    dstSize
                 ))
                    return std::nullopt;
                return CurrentRenderCommand::Create()
                    .Layer(render._layer)
                    .DestCenterPos(camera.ProjectPosToScreen(transform.pos))
                    .DestSize(camera.ProjectSizeToScreen(dstSize))
                    .Payload(payload);
            }
            else
            {
                if (camera.IsCulledByViewportProjection(
                    transform.pos,
                    transform.size
                ))
                    return std::nullopt;

                return CurrentRenderCommand::Create()
                    .Layer(render._layer)
                    .DestCenterPos(camera.ProjectPosToScreen(transform.pos))
                    .DestSize(camera.ProjectSizeToScreen(transform.size))
                    .Payload(payload);
            }
        };

    return std::visit(worldBuilder, render._payload);
}

std::optional<CurrentRenderCommand> BuildScreenRenderCommand::operator()
(
    const RenderComponent& render,
    const TransformComponent& transform
)
{
    const auto screenBuilder = [&](const auto& payload)
        -> std::optional<CurrentRenderCommand>
        {
            using PayloadType = std::remove_cvref_t<decltype(payload)>;
            if constexpr (std::same_as<PayloadType, RenderSpec::Segment2D>)
            {
                return _buildSegment(render, payload, transform);
            }
            else if constexpr (std::same_as<PayloadType, RenderSpec::Sprite2D>)
            {
                if (!payload._srcRect)
                    return std::nullopt;
                Vector2<float> dstSize{
                    static_cast<float>(payload._srcRect->width()),
                static_cast<float>(payload._srcRect->height())
                };
                dstSize.x *= transform.size.x;
                dstSize.y *= transform.size.y;

                return CurrentRenderCommand::Create()
                    .Layer(render._layer)
                    .DestCenterPos(transform.pos)
                    .DestSize(dstSize)
                    .Payload(payload);
            }
            else
            {
                return CurrentRenderCommand::Create()
                    .Layer(render._layer)
                    .DestCenterPos(transform.pos)
                    .DestSize(transform.size)
                    .Payload(payload);
            }
        };

    return std::visit(screenBuilder, render._payload);
}

std::optional<CurrentRenderCommand>
BuildWorldSegmentRenderCommand::operator()
(
    const RenderComponent& render,
    const RenderSpec::Segment2D& segment,
    const TransformComponent& transform,
    const Camera2& camera
    )
{
    Vector2<float> worldStart = transform.pos + segment._start;
    Vector2<float> worldEnd = transform.pos + segment._end;

    if (camera.IsSegmentCulledByViewportProjection(
        worldStart,
        worldEnd, 
        static_cast<float>(segment._width)
    ))
    {
        return std::nullopt;
    }

    RenderSpec::Segment2D finalPayload = segment;
    finalPayload._start = camera.ProjectPosToScreen(transform.pos + segment._start);
    finalPayload._end = camera.ProjectPosToScreen(transform.pos + segment._end);

    return CurrentRenderCommand::Create()
        .Layer(render._layer)
        .DestCenterPos(camera.ProjectPosToScreen(transform.pos))
        .DestSize(camera.ProjectSizeToScreen(transform.size))
        .Payload(finalPayload);
}

CurrentRenderCommand
BuildScreenSegmentRenderCommand::operator()
(
    const RenderComponent& render, 
    const RenderSpec::Segment2D& segment, 
    const TransformComponent& transform
)
{
    RenderSpec::Segment2D finalPayload = segment;
    finalPayload._start = transform.pos + segment._start;
    finalPayload._end = transform.pos + segment._end;
    return CurrentRenderCommand::Create()
        .Layer(render._layer)
        .DestCenterPos(transform.pos)
        .DestSize(transform.size)
        .Payload(finalPayload);
}

