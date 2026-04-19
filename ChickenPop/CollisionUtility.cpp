#include "pch.h"
#include "CollisionUtility.h"

bool CollisionUtil::CheckCollision(const BoxCollider* _boxC, const CircleCollider* _circleC, CollisionData* const _boxData, CollisionData* const _circleData)
{
	Vec2 boxPos = _boxC->GetUpdatedPos();
	Vec2 circlePos = _circleC->GetUpdatedPos();
	Vec2 boxSize = _boxC->GetSize();
	Vec2 halfBoxSize = boxSize / 2.f;
	float circleRadius = _circleC->GetRadius();

	Vec2 minPoint = boxPos - halfBoxSize;
	Vec2 maxPoint = boxPos + halfBoxSize;
	float pointX = std::clamp(circlePos.x, minPoint.x, maxPoint.x);
	float pointY = std::clamp(circlePos.y, minPoint.y, maxPoint.y);

	Vec2 point = { pointX , pointY };
	Vec2 direction = circlePos - point;
	float distance = direction.Length();

	bool isHit = distance <= circleRadius;

	if (isHit) {
		direction.Normalize();
		_circleData->normal = -direction;
		_boxData->normal = direction;

		_circleData->hitPoint = point; 
		_boxData->hitPoint = point;
	}

	return isHit;
}
