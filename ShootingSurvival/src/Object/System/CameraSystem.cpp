#include "pch.h"
#include "Scene/World/Camera2.h"
#include "Object/Component/ComponentPool.h"
#include "Object/Component/TransformComponent.h"
#include "Object/Component/CameraComponent.h"
#include "Object/System/CameraSystem.h"

#include "Scene/World/World.h"

CurrentCamera CameraSystem::Update(World& world)
{
    CurrentCamera ret{};

    world.ForEachActive<CameraComponent, TransformComponent>(
        [&](ObjectID id, CameraComponent& camera, TransformComponent& cameraTransform)
        {
            if (camera.isMain)
            {
                ret = _moveCamera(id, camera, cameraTransform, world);
            }
        }
    );

    return ret;
}

CurrentCamera MoveCamera::operator()
(
    ObjectID id, 
    CameraComponent& camera, 
    TransformComponent& cameraTransform, 
    const World& world
)
{
    CurrentCamera ret{};

    if (camera.viewport.x < 3.f || camera.viewport.y < 3.f) return ret;
    const TransformComponent* targetTransform{ nullptr };

    if (camera.followTarget)
        targetTransform = world.TryGetComponent<TransformComponent>(*camera.followTarget);

    if (targetTransform)
    {
        auto targetPos = targetTransform->pos;
        auto deadZoneHalfX = camera.viewport.x / camera.zoom * 0.15f;
        auto deadZoneHalfY = camera.viewport.y / camera.zoom * 0.15f;

        if (std::fabsf(targetPos.x - cameraTransform.pos.x) > deadZoneHalfX)
        {
            float negative = (targetPos.x > cameraTransform.pos.x) ? -1.f : 1.f;
            cameraTransform.pos.x = targetPos.x + (deadZoneHalfX * negative);
        }
        if (std::fabsf(targetPos.y - cameraTransform.pos.y) > deadZoneHalfY)
        {
            float negative = (targetPos.y > cameraTransform.pos.y) ? -1.f : 1.f;
            cameraTransform.pos.y = targetPos.y + (deadZoneHalfY * negative);
        }
    }

    if ((cameraTransform.pos.x - camera.viewport.x / 2.f) <= -4000.f)
    {
        cameraTransform.pos.x = -4000.f + camera.viewport.x / 2.f;
    }
    else if ((cameraTransform.pos.x + camera.viewport.x / 2.f) >= 4000.f)
    {
        cameraTransform.pos.x = 4000.f - camera.viewport.x / 2.f;
    }
    ret.PlaceAt(cameraTransform.pos + camera.offset);
    ret.ResizeViewport(camera.viewport);
    ret.ZoomTo(camera.zoom);
    ret.RotateTo(camera.rotation);

    return ret;
}
