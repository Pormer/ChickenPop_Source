#include "pch.h"
#include "CircleCollider.h"
#include "CollisionData.h"
#include "CollisionUtility.h"

CircleCollider::CircleCollider()
    : m_radius(15.f)
{
}

CircleCollider::~CircleCollider()
{
}

void CircleCollider::Render(HDC _hDC)
{
#ifdef _DEBUG
    PenType colorPen = PenType::GREEN;
    if (IsShowDebug())
        colorPen = PenType::RED;
    GDISelector pen(_hDC, colorPen);
    GDISelector brush(_hDC, BrushType::HOLLOW);
    ELLIPSE_RENDER(_hDC, GetUpdatedPos().x, GetUpdatedPos().y,
        GetRadius()*2, GetRadius() * 2);
#endif
}

bool CircleCollider::IsCollidingWith(Collider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const
{
    return _other->CheckCollision(this, _selfData, _otherData);
}

bool CircleCollider::CheckCollision(const CircleCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const
{
    Vec2 selfPos = GetUpdatedPos();
    Vec2 otherPos = _other->GetUpdatedPos();
    float selfRadius = GetRadius();
    float otherRadius = _other->GetRadius();

    Vec2 direction = (otherPos - selfPos);
    float distance = direction.Length();
    float wantdistance = selfRadius + otherRadius;
   
    bool isHit = distance <= wantdistance;

    if (isHit) {
        direction.Normalize();

        _selfData->normal = -direction;
        _selfData->hitPoint = selfPos + (direction * selfRadius);

        _otherData->normal = direction;
        _otherData->hitPoint = otherPos + ((-direction) * otherRadius);
    }

    return isHit;
}

bool CircleCollider::CheckCollision(const BoxCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const
{
    return CollisionUtil::CheckCollision(_other, this, _otherData, _selfData);
}
