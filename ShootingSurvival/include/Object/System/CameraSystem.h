#pragma once
#include "Base/SystemBase.h"

using CurrentCamera = Camera2;

struct CameraComponent;
struct TransformComponent;

class MoveCamera
{
    friend class CameraSystem;
    CurrentCamera operator()
    (
        [[maybe_unused]] ObjectID id,
        CameraComponent& camera,
        TransformComponent& cameraTransform,
        const World& world
    );
};

class CameraSystem : public SystemBase
{
    MoveCamera _moveCamera;
public:
    CurrentCamera Update(World& world);
};