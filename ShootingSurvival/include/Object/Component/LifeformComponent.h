#pragma once
#include "Object/Component/Base/ComponentBase.h"

namespace EventData
{
	struct LifeformComponent;
}
struct LifeformComponent : public ComponentBase
{
	int hp{};
	int maxHP{};

	float ratio{};
	bool showHPBar{ true };

public:
	LifeformComponent() = default;
	~LifeformComponent() = default;

	void ApplyData(EventData::LifeformComponent&& data);

};
