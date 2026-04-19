#include "pch.h"
#include "Teleport.h"
#include "TimeManager.h"
#include <algorithm>

Teleport::Teleport(int num, wstring waterOrMilk)
{
	currentTime = 0.f;
	coolTime = 0.0f;
	m_collider = AddComponent<BoxCollider>();
	m_Animator = AddComponent<Animator>();
	m_collider->SetName(L"Teleport");
	m_collider->SetTrigger(true);
	gateNumber = num;

	m_Texture = GET_SINGLE(ResourceManager)->GetTexture(waterOrMilk);
	m_Animator->CreateAnimation(L"TeleportIdle", m_Texture, { 0.f,0.f }, { 32.f,32.f }, { 32.f,0.f }, 1, 1.f);
	m_Animator->Play(L"TeleportIdle");
	m_Animator->SetSizeOffset(16);
	isUsed = false;
	activateTime = 0.f;
}

Teleport::~Teleport()
{

}

void Teleport::Update()
{
	if (isUsed)
	{
		float dt = GET_SINGLE(TimeManager)->GetDT();
		activateTime -= dt;
		if (activateTime <= 0.f)
		{
			isUsed = false;
			activateTime = 0.f;
		}
	}

	Obstacle::Update();
}

void Teleport::OnObstacleEnter(const CollisionData& const _other)
{
	if (_other.target == nullptr)
		return;

	Object* otherObj = _other.target->GetOwner();
	if (otherObj == nullptr)
		return;

	if (dynamic_cast<Ball*>(otherObj) == nullptr)
		return;


	if (isUsed)
		return;

	targetObject = otherObj;
	isActive = true;
	currentTime = 0.f;
}

void Teleport::Effect()
{
	if (isUsed)
		return;
	if (targetObject == nullptr)
		return;

	if (outTeleport == nullptr)
		return;

	Vec2 outPos = outTeleport->GetPos();
	Vec2 targetPos(outPos.x, outPos.y);

	targetObject->SetPos(targetPos);


	outTeleport->isUsed = true;
	outTeleport->activateTime = outTeleport->coolDownTime;

	this->isUsed = true;
	this->activateTime = this->coolDownTime;


	targetObject = nullptr;
	isActive = false;
	currentTime = 0.f;

	GET_SINGLE(ResourceManager)->Play(L"BucketTeleport", 0.5f);
}