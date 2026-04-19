#pragma once
#include "Collider.h"

class BoxCollider : public Collider {
public:
	BoxCollider();
	virtual ~BoxCollider();
public:
	void Render(HDC _hDC) override;
	bool IsCollidingWith(Collider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const override;
	bool CheckCollision(const CircleCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const override;
	bool CheckCollision(const BoxCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const override;
public:
	void SetSize(Vec2 _size) { m_size = _size; }
	const Vec2& GetSize() const { return m_size; }
private:
	Vec2 m_size;

};