#pragma once
#include "Component.h"
class Rigidbody;
class Animator;
class Ball;

class BallShooter : public Component
{
public:
	BallShooter();
	virtual ~BallShooter();
public:
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

public:
	float GetCurrentDistance() const
	{
		return min(m_lineDistance, m_maxPower);
	}

	float GetMinDistance() const { return m_maxPower/6; }

	float GetMaxDistance() const { return m_maxPower; }
	const Vec2& GetChargingDir() const { return m_chargingForceDir; }
	bool IsShooting() const { return m_isShooting; }
	bool IsCharged() const { return m_isCharged; }

private:
	Ball* m_owner;
	Rigidbody* m_rigidbody;
	Animator* m_animator;

private:
	Vec2 m_startChargingPos;
	Vec2 m_chargingForceDir;

	float m_minPower;
	float m_maxPower;

	float m_lineDistance;

	bool m_isCharged;
	bool m_isShooting;
};

