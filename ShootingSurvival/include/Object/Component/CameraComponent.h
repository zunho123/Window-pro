#pragma once
#include "Base/ComponentBase.h"
struct CameraComponent : public ComponentBase
{
	// TODO : Make Multiple Cameras
	bool isMain{ true };

	std::optional<ObjectID> followTarget{};

	bool bindX{ false };
	bool bindY{ false };

	Vector2<LONG> viewport{};
	Vector2<float> offset{};

	float zoom{ 1.f };
	float rotation{ 0.f };

	float shakeDuration{0.f};
	float shakeTimer{ 0.f };
	float shakeIntensity{ 0.f };
	float shakeDamping{ 0.f };

public:
	void ApplyData(ObjectData::Camera&& data);
};