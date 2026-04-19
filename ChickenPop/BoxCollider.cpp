#include "pch.h"
#include "BoxCollider.h"
#include "CollisionData.h"
#include "CollisionUtility.h"

BoxCollider::BoxCollider()
	: m_size{30, 30}
{
}

BoxCollider::~BoxCollider()
{
}

void BoxCollider::Render(HDC _hDC)
{
#ifdef _DEBUG
	PenType colorPen = PenType::GREEN;
	if (IsShowDebug())
		colorPen = PenType::RED;
	GDISelector pen(_hDC, colorPen);
	GDISelector brush(_hDC, BrushType::HOLLOW);
	RECT_RENDER(_hDC, GetUpdatedPos().x, GetUpdatedPos().y,
		GetSize().x, GetSize().y);
#endif
}

bool BoxCollider::IsCollidingWith(Collider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const
{
	return _other->CheckCollision(this, _selfData, _otherData);
}

bool BoxCollider::CheckCollision(const CircleCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const
{
	return CollisionUtil::CheckCollision(this, _other, _selfData, _otherData);
}

bool BoxCollider::CheckCollision(const BoxCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const
{
	Vec2 selfPos = GetUpdatedPos();
	Vec2 otherPos = _other->GetUpdatedPos();
	Vec2 selfSize = GetSize();
	Vec2 otherSize = _other->GetSize();

	float distanceX = fabsf(otherPos.x - selfPos.x);
	float distanceY = fabsf(otherPos.y - selfPos.y);
	float wantSizeX = (selfSize.x + otherSize.x) / 2.f;
	float wantSizeY = (selfSize.y + otherSize.y) / 2.f;

	bool isHit = distanceX < wantSizeX && distanceY < wantSizeY;

	if (isHit)
	{
		float collisionX = wantSizeX - distanceX;
		float collisionY = wantSizeY - distanceY;

		if (collisionX < collisionY)
		{
			float distX = otherPos.x - selfPos.x;

			if (distX > 0)
			{
				_selfData->normal = Vec2(-1.f, 0.f);
				_otherData->normal = Vec2(1.f, 0.f);
			}
			else
			{
				_selfData->normal = Vec2(1.f, 0.f);
				_otherData->normal = Vec2(1.f, 0.f);
			}
		}
		else
		{
			float distY = otherPos.y - selfPos.y;

			if (distY > 0)
			{
				_selfData->normal = Vec2(0.f, -1.f);
				_otherData->normal = Vec2(0.f, 1.f);
			}
			else
			{
				_selfData->normal = Vec2(0.f, 1.f);
				_otherData->normal = Vec2(0.f, -1.f);
			}
		}

		_selfData->hitPoint = selfPos + (_selfData->normal * (selfSize / 2));
		_otherData->hitPoint = otherPos + (_otherData->normal * (otherSize / 2));
	}

	return isHit;
}
