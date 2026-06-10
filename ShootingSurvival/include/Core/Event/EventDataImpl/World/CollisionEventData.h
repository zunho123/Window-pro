#pragma once

namespace EventData
{
	struct Collision
	{
		ObjectID lhs;
		ObjectID rhs;

		Vector2<float> normal;
		bool resolved;
	};
}

	