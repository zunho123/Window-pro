#include "pch.h"
#include "Object/Data/ObjectData.h"
#include "Core/Event/EventDataImpl/World/ObjectEventData.h"

namespace EventData
{
    ObjectCreate ObjectCreate::Create()
    {
        return ObjectCreate();
    }

    ObjectCreate ObjectCreate::FromBlueprint(std::wstring key)
    {
        ObjectCreate ret{};
        ret.blueprintKey = std::move(key);
        return ret;
    }

    ObjectCreate& ObjectCreate::Blueprint(std::wstring key)&
    {
        blueprintKey = std::move(key);
        return *this;
    }

    ObjectCreate&& ObjectCreate::Blueprint(std::wstring key)&&
    {
        blueprintKey = std::move(key);
        return std::move(*this);
    }

    ObjectCreate& ObjectCreate::Add(ObjectData::ComponentPayload payload)&
    {
        createParam.emplace_back(std::move(payload));
        return *this;
    }
    ObjectCreate&& ObjectCreate::Add(ObjectData::ComponentPayload payload)&&
    {
        createParam.emplace_back(std::move(payload));
        return std::move(*this);
    }

}
