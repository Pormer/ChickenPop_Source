#include "pch.h"
#include "PowerUp.h"
#include "SceneManager.h"
#include "ResourceManager.h"

PowerUp::PowerUp()
{
	currentTime = 0.0f;
	coolTime = 0.0f;
	power = 500.2f;


	m_collider = AddComponent<BoxCollider>();
	m_Animator = AddComponent<Animator>();

	m_collider->SetName(L"PowerUp");
	m_collider->SetTrigger(false);

	m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"PowerUp");
	m_Animator->CreateAnimation(L"PowerUpIdle", m_Texture, { 0.f,0.f }, { 16.f,16.f }, { 16.f,0.f }, 1, 0.1f);
	m_Animator->SetSizeOffset(32);
	m_Animator->Play(L"PowerUpIdle");
}

PowerUp::~PowerUp()
{
}

void PowerUp::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}

void PowerUp::Effect()
{
	Rigidbody* rb = targetObject->GetComponent<Rigidbody>();

	cout << rb->GetVelocity().x << endl;
	Vec2 curVel = rb->GetVelocity();

	Ball* ball = dynamic_cast<Ball*>(targetObject);
	//Vec2 currDir = ball->GetMoveDir();
	//Vec2 force = Vec2(currDir.x * power, currDir.y * power);
	//rb->SetGrounded(false);
	//rb->AddImpulse(curVel * power);
	//GET_SINGLE(SceneManager)->RequestDestroy(this);

	Vec2 currDir = ball->GetMoveDir();
	Vec2 force = curVel * 1.f;
	rb->AddImpulse(force);

	GET_SINGLE(ResourceManager)->Play(L"PowerUp", 0.5f);

}
