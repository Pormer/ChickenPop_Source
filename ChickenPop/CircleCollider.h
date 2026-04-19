#pragma once
#include "Collider.h"

class CircleCollider : public Collider {
public:
	CircleCollider();
	virtual ~CircleCollider();
public:
	void Render(HDC _hDC) override;
	bool IsCollidingWith(Collider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const override;
	bool CheckCollision(const CircleCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const override;
	bool CheckCollision(const BoxCollider* _other, CollisionData* const _selfData, CollisionData* const _otherData) const override;
public:
	void SetRadius(float _radius) { m_radius = _radius; }
	float GetRadius() const { return m_radius; }
private:
	float m_radius;
};