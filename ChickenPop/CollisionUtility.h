#pragma once
#include "BoxCollider.h"
#include "CircleCollider.h"


namespace CollisionUtil 
{
	bool CheckCollision(const BoxCollider* _boxC, const CircleCollider* _circleC, CollisionData* const _boxData, CollisionData* const _circleData);
}