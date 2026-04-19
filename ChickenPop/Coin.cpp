#include "pch.h"
#include "Coin.h"
#include "MissionManager.h"
#include "StageManager.h"
#include "Ball.h"


Coin::Coin()
{
	currentTime = 0.f;
	isVisible = true;
	m_collider = AddComponent<BoxCollider>();
	m_Animator = AddComponent<Animator>();
	m_Texture = GET_SINGLE(ResourceManager)->GetTexture(L"Coin");
	m_collider->SetName(L"Coin");
	m_collider->SetTrigger(false);
	m_Animator->SetSizeOffset(32);
	m_Animator->CreateAnimation(L"CoinAnim", m_Texture, { 0.f,0.f }, { 16.f,16.f }, { 16.f,0.f }, 4, 0.1f);
	m_Animator->Play(L"CoinAnim");
	coolTime = 0.1f;


}

Coin::~Coin()
{
}

void Coin::Effect()
{
	GET_SINGLE(MissionManager)->SetCount(GET_SINGLE(MissionManager)->GetCurrentCount() + 1);

	if (GET_SINGLE(MissionManager)->IsMissionComplete())
	{
		GET_SINGLE(StageManager)->StageClear();
	}

	Ball* ball = dynamic_cast<Ball*>(targetObject);

	if (!isSubscribe) {
		ball->GetSpawnCompleteEvent()->AddListener([this]() {
			isVisible = true;
			SetActive(true);
			});
		isSubscribe = true;
	}

	GET_SINGLE(ResourceManager)->Play(L"Coin", 0.5f);

	//isVisible = false;
	SetActive(false);
}

void Coin::Update()
{

}

void Coin::Render(HDC _hdc)
{
	if(isVisible)
	ComponentRender(_hdc);
}

void Coin::EnterCollision(const CollisionData& const _other)
{
	if (_other.target->GetName() == L"Ball")
	{
		targetObject = _other.target->GetOwner();
		Effect();
	}
	
}
