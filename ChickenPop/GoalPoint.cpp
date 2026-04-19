#include "pch.h"
#include "GoalPoint.h"
#include "BoxCollider.h"
#include "TimeManager.h"
#include "MissionManager.h"
#include "StageManager.h"
#include "SceneManager.h"
#include "Ball.h"
#include <cmath>

GoalPoint::GoalPoint(Vec2 _mouthPos)
{
	currentTime = 0.f;
	m_collider = AddComponent<BoxCollider>();
	m_Animator = AddComponent<Animator>();
	m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"GoalPoint");
	m_collider->SetName(L"GoalPoint");
	m_collider->SetTrigger(false);
	m_Animator->SetSizeOffset(32);
	m_Animator->CreateAnimation(L"GoalPointIdle", m_Texture, { 0.f,0.f }, { 32.f,32.f }, { 32.f,0.f }, 11, 0.1f);
	m_Animator->CreateAnimation(L"GoalPointEat", m_Texture, { 0.f,32.f }, { 32.f,32.f }, { 32.f,0.f }, 5, 0.1f);
	m_Animator->FindAnimation(L"GoalPointEat")->GetAnimationEndTriggerEvent()->AddListener([this]() {
		m_Animator->Play(L"GoalPointIdle", PlayMode::Loop);
		});


	m_Animator->Play(L"GoalPointIdle");
	coolTime = 0.0f;
	isActivated = false;
	mouthPos = _mouthPos;
	m_Animator->SetSizeOffset(64);
	pullSpeed = 100.f;
}

void GoalPoint::Update()
{
	Obstacle::Update();

	if (isActivated)
	{
		Vec2 currentPos = targetObject->GetPos();
		float dt = GET_SINGLE(TimeManager)->GetDT();

		Vec2 dir = mouthPos - currentPos;
		float dist = dir.Length();

		if (dist != 0.f)
			dir = dir / dist;

		float speed = pullSpeed;
		Vec2 newPos = currentPos + dir * speed * dt;
		targetObject->SetPos(newPos);
	

		if (dist < 0.5f)
		{
			targetObject->SetPos(mouthPos);
			targetObject->GetComponent<Rigidbody>()->SetVelocity({ 0,0 });
			targetObject->GetComponent<Rigidbody>()->SetIsKinematic(true);
			isActivated = false;

			m_Animator->Play(L"GoalPointEat");
			bool isComplete = GET_SINGLE(MissionManager)->IsMissionComplete();

			if (isComplete)
			{

				GET_SINGLE(StageManager)->StageClear();

			}
			else {
				Ball* ball = dynamic_cast<Ball*>(targetObject);
				ball->DeathTrigger();
			}

		}
	}
}

GoalPoint::~GoalPoint()
{
}

void GoalPoint::Effect()
{
	isActivated = true;
	targetObject->GetComponent<Animator>()->Play(L"ChickenFly");
	targetObject->GetComponent<Rigidbody>()->SetVelocity({ 0,0 });
	targetObject->GetComponent<Rigidbody>()->SetIsKinematic(true);
}
