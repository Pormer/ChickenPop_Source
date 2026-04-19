#pragma once
#include "Object.h"
#include <wtypes.h>
#include "Texture.h"
#include "Animator.h"'
#include "Animation.h"
#include "ResourceManager.h"
#include "BoxCollider.h"
#include "Rigidbody.h"
#include "Ball.h"

class BoxCollider;
class Aniamtor;

class Obstacle : public Object
{
public:
	Obstacle();
	virtual ~Obstacle();

public:
	virtual void Update() override;
	void Render(HDC _hdc) override;
	virtual void EnterCollision(const CollisionData& const _other)override;
	void StayCollision(const CollisionData& const _other)override;
	void ExitCollision(const CollisionData& const _other)override;
	void SetColliderSize(Vec2 _size);


public:
	virtual	void OnObstacleEnter(const CollisionData& const _other);
	virtual	void Effect();


public:
	float currentTime;
	float coolTime;
	bool isActive = false;
	Texture* m_pTex;
	Object* targetObject = nullptr;


public:
	BoxCollider* m_collider;
	bool isOnCooldown = false;
	float cooldownTimer = 0.f;
	float cooldownDuration = 1.0f; 
	
};