#pragma once
#include "Object.h"
class Collider;
class Rigidbody;
class BallShooter;
class BallPowerLineDrawer;
class BallTailDrawer;
class BallHitEffector;
struct CollisionData;
struct Animator;
struct Texture;

#define FORCE_MULTIPLIER_X 1.f
#define FORCE_MULTIPLIER_Y 0.85f

class Ball : public Object
{
public:
	Ball();
	virtual ~Ball();

public:
	void Update() override;
	void Render(HDC _hdc) override;
	void EnterCollision(const CollisionData& const _other)override;
	void ExitCollision(const CollisionData& const _other)override;

public:
	void SetRespawnPos(const Vec2& _pos) { m_respawnPosition = _pos; }
	void SetVelocity(const Vec2& _vel);
	void DeathTrigger();
	void Restart();
public:
	float GetMaxPower() const { return m_maxPower; }
	int GetBounceCount() const { return m_bounceCount; }
	const Vec2& GetMoveDir() const;
	Action<int>* const GetBounceCountEvent() { return m_enterBounceEvent; }
	Action<>* const GetDeathTriggerEvent() { return m_deathTriggerEvent; }
	Action<>* const GetSpawnCompleteEvent() { return m_spawnEvent; }
	
private:
	Collider* m_collider;
	Rigidbody* m_rigidbody;
	BallShooter* m_Shooter;
	BallPowerLineDrawer* m_powerLineDrawer;
	BallTailDrawer* m_tailDrawer;
	BallHitEffector* m_hitEffector;
	Animator* m_animator;
	Texture* m_pTex;
private:
	Action<int>* m_enterBounceEvent;
	Action<>* m_deathTriggerEvent;
	Action<>* m_spawnEvent;
private:
	float m_minYVelocity;
	float m_maxPower;
	int m_bounceCount;
	Vec2 m_respawnPosition;

	bool m_canRestart;
};

