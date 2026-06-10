#include "pch.h"
#include "Object/Component/AnimationComponent.h"
#include "Object/Component/RenderComponent.h"
#include "Object/Component/CollisionComponent.h"
#include "Resource/ResourceStorage.h"
#include "Object/System/AnimationSystem.h"

#include "Scene/World/World.h"

void AnimationSystem::Update(World& world, double ft,
	const ResourceStorage* storage)
{
	if (!storage)
		return;

	world.ForEachActive<AnimationComponent, RenderComponent>(
		[&](ObjectID id, AnimationComponent& animation,
			RenderComponent& render)
		{
			auto* sprite = std::get_if<RenderSpec::Sprite2D>(
				&render._payload
			);
			_playAnimation(id, animation, sprite, ft, storage);
			if (sprite)
			{
				auto collision = world.TryGetComponent<CollisionComponent>(id);
				if (collision && sprite->_srcRect)
				{
					Bounding::AABB aabb{};
					float widthHalf = sprite->_srcRect->width() / 2.f;
					float heightHalf = sprite->_srcRect->height() / 2.f;
					aabb.localOverride = Rect2<float>
					{
						Vector2<float>{ -widthHalf,-heightHalf},
						Vector2<float>{widthHalf, heightHalf}
					};
					collision->payload = std::move(aabb);
				}
			}
		}
	);
}

void PlayAnimation::operator()
(
	ObjectID id, 
	AnimationComponent& animation, 
	RenderSpec::Sprite2D* sprite,
	double ft, 
	const ResourceStorage* storage
	)
{

	if (!sprite)
		return;

	if (!animation.playing)
		return;

	const auto* payload = storage->FindPayload(animation.currentClip);
	if (!payload)
		return;

	auto* clip = std::get_if<Resource::Animation>(payload);
	if (!clip)
		return;

	sprite->_srcRect = clip->frameRects[animation.currentFrame];

	sprite->_pivot = clip->pivots[animation.currentFrame];

	animation.elapsed += static_cast<float>(ft);

	const auto frameTime = clip->frameTimes[animation.currentFrame];
	if (animation.elapsed < frameTime)
	{
		return;
	}

	animation.elapsed -= frameTime;

	++animation.currentFrame;

	if (animation.loop)
	{
		if (animation.currentFrame > clip->loopEnd)
			animation.currentFrame = clip->loopStart;
	}
	else
	{
		if(animation.currentFrame > clip->endFrame)
		{
			animation.playing = false;
			animation.end = true;
		}
			
	}

	if (animation.currentFrame < clip->frameRects.size())
	{
		sprite->_srcRect = clip->frameRects[animation.currentFrame];
		sprite->_pivot = clip->pivots[animation.currentFrame];
	}
}
