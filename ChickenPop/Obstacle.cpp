#include "pch.h"
#include "Obstacle.h"
#include "BoxCollider.h"


Obstacle::Obstacle()
{
	currentTime = 0.f;
	coolTime = 0.1f;
	isActive = false;
	targetObject = nullptr;

	isOnCooldown = false;
	cooldownTimer = 0.f;
	cooldownDuration = 2.0f;
}

Obstacle::~Obstacle()
{
}

void Obstacle::Update()
{
//	cout << "오브젝트 업데이트\n";
	if (isOnCooldown)
	{
		float dt = GET_SINGLE(TimeManager)->GetDT();
		cooldownTimer -= dt;
		if (cooldownTimer <= 0.f)
		{
			isOnCooldown = false;
			cooldownTimer = 0.f;
		}
	}

	if (isActive && !isOnCooldown)
	{
		currentTime += GET_SINGLE(TimeManager)->GetDT();

		if (currentTime >= coolTime)
		{
		//	cout << "진입 Effect";
			Effect();

			isActive = false;
			currentTime = 0.f;

			isOnCooldown = true;
			cooldownTimer = cooldownDuration;
		}
	}
}
void Obstacle::SetColliderSize(Vec2 _size)
{
	BoxCollider* col = GetComponent<BoxCollider>();
	if (col)
	{
		col->SetSize(_size);
	}
}

void Obstacle::Render(HDC _hdc)
{
	//cout << "오브젝트 렌더\n";
	ComponentRender(_hdc);
}

void Obstacle::EnterCollision(const CollisionData& const _other)
{
	if (_other.target->GetName() == L"Ball")
	{
		cout << "진입";
		OnObstacleEnter(_other);
	}
	else
	{
		cout << "없으";
	}
}

void Obstacle::StayCollision(const CollisionData& const _other)
{
}

void Obstacle::ExitCollision(const CollisionData& const _other)
{
}

void Obstacle::OnObstacleEnter(const CollisionData& const _other)
{
	
	if (isOnCooldown)
		return;

	if (targetObject == nullptr)
	{
		targetObject = _other.target->GetOwner();
	}
	cout << "오브젝트 설정 완료";
	isActive = true;
}

void Obstacle::Effect()
{
}