#include "pch.h"
#include "Spring.h"
#include "BoxCollider.h"
#include "Ball.h"
#include "Rigidbody.h"
#include "Animator.h"'
#include "Animation.h"
#include "ResourceManager.h"

Spring::Spring()
{
	currentTime = 0.0f;
	coolTime = 0.1f;
	m_collider = AddComponent<BoxCollider>();
	m_Animator = AddComponent<Animator>();


	m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"Spring");
	m_Animator->CreateAnimation(L"SpringIdle", m_Texture, { 0.f,0.f }, { 16.f,16.f }, { 16.f,0.f }, 1, 1.f);
	m_Animator->CreateAnimation(L"SpringPress", m_Texture, { 0.f,0.f }, { 16.f,16.f }, { 16.f,0.f },3, 0.1f);
	m_Animator->CreateAnimation(L"SpringUp", m_Texture, { 32.f,0.f }, { 16.f,16.f }, { -16.f,0.f }, 3, 0.1f);
	m_collider->SetName(L"Spring");
	m_collider->SetTrigger(false);

	m_Animator->SetSizeOffset(32);

	m_Animator->FindAnimation(L"SpringPress")->GetAnimationEndTriggerEvent()->AddListener([this]() {
		m_Animator->Play(L"SpringUp", PlayMode::Once);
		});

	m_Animator->FindAnimation(L"SpringUp")->GetAnimationEndTriggerEvent()->AddListener([this]() {
		m_Animator->Play(L"SpringIdle", PlayMode::Once);
		});

	m_Animator->Play(L"SpringIdle");
	boundingDir = Vec2{ 0.f, -1.f };
	boundingPower = 800;
}

Spring::~Spring()
{
}

void Spring::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}

void Spring::Effect()
{
	if (targetObject == nullptr)
		return;
	m_Animator->Play(L"SpringPress");

	Rigidbody* rb = targetObject->GetComponent<Rigidbody>();
	Ball* ball = dynamic_cast<Ball*>(targetObject);

	rb->SetGrounded(false);
	Vec2 impulseForce = boundingDir * boundingPower;
	rb->SetVelocity(Vec2(rb->GetVelocity().x, 0.f));
	rb->AddImpulse(impulseForce);

	GET_SINGLE(ResourceManager)->Play(L"SpringBounce", 0.5f);


	return;
}
