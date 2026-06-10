#pragma once
#include "Object/Data/ObjectData.h"

namespace EventData
{
    struct ObjectCreate
    {
        std::optional<std::wstring> blueprintKey{};
        ObjectData::ComponentList createParam{};

        static ObjectCreate Create();

        static ObjectCreate FromBlueprint(std::wstring key);

        ObjectCreate& Blueprint(std::wstring key)&;
        ObjectCreate&& Blueprint(std::wstring key)&&;

        ObjectCreate& Add(ObjectData::ComponentPayload payload)&;
        ObjectCreate&& Add(ObjectData::ComponentPayload payload)&&;
    };

	struct ObjectUpdate
	{
		ObjectID id{};
		ObjectData::ComponentList updateList{};
	};

	struct ObjectDestroy
	{
		ObjectID id{};
	};
}