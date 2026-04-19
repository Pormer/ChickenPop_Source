#pragma once
#include "Component.h"
struct CollisionData;
class CircleCollider;
class BoxCollider;

class Collider : public Component
{
public:
    Collider();
    virtual ~Collider();
public:
    // Component을(를) 통해 상속됨
    void Init() override;
    void LateUpdate() override;
    virtual void Render(HDC _hDC) abstract;
public:
    void EnterCollision(const CollisionData& const _other); //충돌진입
    void StayCollision(const CollisionData& const _other); // 충돌중
    void ExitCollision(const CollisionData& const _other); // 충돌해제
public:
    virtual bool IsCollidingWith(Collider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const abstract;
    virtual bool CheckCollision(const CircleCollider*  _other, CollisionData* const _selfData, CollisionData* const _otherData) const abstract;
    virtual bool CheckCollision(const BoxCollider* _other, CollisionData* const _withLeftData, CollisionData* const _otherData) const abstract;

public:
    UINT GetID() const { return m_ID; }
    void SetOffSetPos(Vec2 _OffsetPos)
    {
        m_offsetPos = _OffsetPos;
    }
    const Vec2& GetOffSetPos() const { return m_offsetPos; }
    const Vec2& GetUpdatedPos() const
    {
        return m_updatedPos;
    }
    void SetName(const wstring& n) { m_name = n; }
    const wstring& GetName() const { return m_name; }

    void SetTrigger(bool t) { m_isTrigger = t; }
    bool IsTrigger() const { return m_isTrigger; }
    bool IsShowDebug() const {return m_showDebug;}

    void SetCollisoinCount(int count) { m_collisionCount = std::clamp(count, 0, INT_MAX); }
    int GetCollisionCount() { return m_collisionCount; }
private:
    wstring m_name;   // 콜라이더 식별용 이름
    bool m_isTrigger = false;

    // Object로부터 상대적인 위치
    Vec2 m_offsetPos;
    // LateUpdate에서 매 프레임마다 오브젝트로부터 계산되는 위치
    Vec2 m_updatedPos;
    UINT m_ID; // 충돌체 고유 id 값
    static UINT m_nextID;
    bool m_showDebug;
    int m_collisionCount;
};

