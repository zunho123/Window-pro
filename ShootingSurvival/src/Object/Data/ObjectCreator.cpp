#include "pch.h"
#include "Scene/World/World.h"
#include "Object/Component/Base/ComponentTraits.h"
#include "Object/Data/ObjectCreator.h"

ObjectID ObjectCreator::CreateObject
(
	World& world,
    ObjectData::ComponentList&& params
)
{
	ObjectID ret{};
    if (params.empty()) return ret;

    ret = world._objectRegistry.CreateObject();

	auto visitor = [&](auto&& param)
		{
			using DataParamType = std::remove_cvref_t<decltype(param)>;
			if constexpr (std::same_as<DataParamType, std::monostate>)
			{
				return;
			}
			else
			{
				using Component = typename ComponentFromParam<DataParamType>::Type;

				auto& component = world.GetComponentPool<Component>().Create(ret);
				if constexpr (requires(Component & c, DataParamType && data)
				{
					c.ApplyData(std::move(data));
				})
				{
					component.ApplyData(std::forward<decltype(param)>(param));
				}
				if constexpr (std::same_as<Component, PlayerComponent>)
				{
					// Need to change when we have multiple player instances
					world.BindCamera(ret);
				}
				else if constexpr (std::same_as<Component, UIComponent>)
				{
					if (world._clientResolution)
					{
						component.currentResolution = *world._clientResolution;
						component.scale = { 1.f,1.f };
					}
				}
				else if constexpr (std::same_as<Component, CollisionComponent>)
				{
					world.GetComponentPool<CollisionStateComponent>().Create(ret);
				}
				else if constexpr (std::same_as<Component, CameraComponent>)
				{
					if (component.isMain)
					{
						if (auto* oldCamera = world.TryGetComponent<Component>(world._mainCamera))
							oldCamera->isMain = false;
						world._mainCamera = ret;
					}
				}
			}
		};
	for (auto& param : params)
	{
		std::visit(visitor, std::move(param));
	}

    return ret;
}
