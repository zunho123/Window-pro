#include "pch.h"
#include "Object/Component/RigidBodyComponent.h"

void RigidBodyComponent::ApplyData(ObjectData::RigidBody&& data)
{
	if (data._type)
		type = *data._type;
	if (data._density)
		density = *data._density;

	if (data._invMass)
		invMass = *data._invMass;

	if (data._velocity)
		velocity = *data._velocity;

	if (data._gravityScale)
		gravityScale = *data._gravityScale;

}
