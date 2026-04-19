#pragma once
#include "Obstacle.h"
#include "Rigidbody.h"
#include "Animator.h"'
#include "Animation.h"
#include "ResourceManager.h"
#include "BoxCollider.h"



class GoalPoint : public Obstacle
{
public:
	GoalPoint(Vec2 _mouthPos);
	virtual ~GoalPoint();

public:
	void Effect() override;
	void Update() override;


private:
	Texture* m_Texture;
	Animator* m_Animator;
	Vec2 mouthPos;
	float pullSpeed = 0.4f;
	bool isActivated = false;
};

