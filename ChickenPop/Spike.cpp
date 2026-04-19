#include "pch.h"
#include "Spike.h"
#include "CollisionData.h"


Spike::Spike(SpikeRotationType rotationType)
{

	currentTime = 0.f;
	coolTime = 0.f;
	m_collider = AddComponent<BoxCollider>();
	m_Animator = AddComponent<Animator>();
	m_Texture = {};
	if (rotationType == SpikeRotationType::Down)
		m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"SpikeDown");
	else if (rotationType == SpikeRotationType::Right)
		m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"SpikeRight");
	else if (rotationType == SpikeRotationType::Left)
		m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"SpikeLeft");
	else if (rotationType == SpikeRotationType::Up)
		m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"SpikeUp");
	m_collider->SetName(L"Spike");
	m_collider->SetTrigger(false);
	m_Animator->SetSizeOffset(32);
	m_Animator->CreateAnimation(L"SpikeIdle", m_Texture, { 0.f,0.f }, { 16.f,16.f }, { 16.f,0.f }, 1, 1.f);
	m_Animator->Play(L"SpikeIdle");
}
Spike::~Spike()
{
}

void Spike::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}


void Spike::Effect()
{
	cout << "Äô";
	Ball* ball = dynamic_cast<Ball*>(targetObject);
	ball->DeathTrigger();
}