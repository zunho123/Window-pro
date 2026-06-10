#pragma once

#include "Base/SystemBase.h"

struct AnimationComponent;
struct RenderComponent;
class ResourceStorage;

class PlayAnimation
{
	friend class AnimationSystem;
	void operator()
	(
		ObjectID id,
		AnimationComponent& animation,
		RenderSpec::Sprite2D*,
		double ft,
		const ResourceStorage* storage
	);
};

class AnimationSystem : public SystemBase
{
private:
	PlayAnimation _playAnimation;
public:
	void Update(World& world, double ft, const ResourceStorage* storage);
};

