#include "pch.h"
#include "Core/Event/EventDataImpl/World/WorldEventData.h"

#include "Object/Component/Base/ComponentBase.h"
#include "Graphic/API/GDIRenderCommand.h"
#include "Object/Component/RenderComponent.h"

RenderComponent::RenderComponent()
	:
	_layer{ RenderLayer::None },
	_space{RenderSpace::None},
	_payload{}
{
}

RenderComponent::~RenderComponent()
{
}

void RenderComponent::ApplyData(ObjectData::Render&& data)
{
	if(data._layer)
		_layer = *data._layer;

	if (data._space)
	{
		_space = *data._space;
	}

	if (data._payload)
	{
		auto payloadVisitor = [&](auto&& payload) -> void
			{
				using PayloadType = std::remove_cvref_t<decltype(payload)>;
				if constexpr (std::same_as<PayloadType, RenderSpec::Payload>)
				{
					_payload = std::move(payload);
				}
				else if constexpr (std::same_as<PayloadType, RenderSpec::Update::Payload>)
				{
					ApplyPatchPayload(std::move(payload));
				}
			};

		std::visit(payloadVisitor, std::move(*data._payload));
	}
}

void RenderComponent::ApplyPatchPayload(RenderSpec::Update::Payload&& payload)
{
	auto updatePayloadVisitor = [&](auto&& updatePayload) -> void
	{
		using UpdatePayloadType = std::remove_cvref_t<decltype(updatePayload)>;
		using UpdateSpecType = typename UpdatePayloadType::Type;

		auto specVisitor = [&](auto& specPayload) ->void
		{
			using SpecType = std::remove_cvref_t<decltype(specPayload)>;
			if constexpr (std::same_as<UpdateSpecType, SpecType>)
			{
				specPayload.Update(std::move(updatePayload));
			}
			else
			{
				assert(false && "patch spec type mismatch");
				return;
			}
		};
		std::visit(specVisitor, _payload);
	};
	std::visit(updatePayloadVisitor, std::move(payload));
}

