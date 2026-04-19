#include "pch.h"
#include "BallShooter.h"
#include "Object.h"
#include "Ball.h"
#include "InputManager.h"
#include "Rigidbody.h"
#include "Animator.h"

BallShooter::BallShooter()
	: m_isCharged(false)
	, m_isShooting(false)
	, m_startChargingPos{}
	, m_chargingForceDir{}
	, m_maxPower(300.f)
	, m_minPower(50.f)
	, m_lineDistance(0.f)
{
}

BallShooter::~BallShooter()
{
}

void BallShooter::Init()
{
	m_owner = dynamic_cast<Ball*>(GetOwner());
	m_owner->GetDeathTriggerEvent()->AddListener([this]() {
		m_isShooting = true;
		m_lineDistance = 0;
		m_chargingForceDir = { 0,0 };
		m_startChargingPos = { 0,0 };
	});

	m_owner->GetSpawnCompleteEvent()->AddListener([this]() { 
			m_isShooting = false; 
	});

	m_rigidbody = GetOwner()->GetComponent<Rigidbody>();
	m_animator = GetOwner()->GetComponent<Animator>();
}

void BallShooter::LateUpdate()
{
	if (m_isShooting) return;

	if (GET_KEYDOWN(KEY_TYPE::LBUTTON)) {
		m_isCharged = true;

		m_startChargingPos = GET_SINGLE(InputManager)->GetMousePos();
	}
	else if (GET_KEYUP(KEY_TYPE::LBUTTON)) {
		m_isCharged = false;
		if (GetMinDistance() > m_lineDistance) {
			return;
		}

		if (m_rigidbody != nullptr)
		{
			m_rigidbody->SetIsKinematic(false);
			Vec2 forceVec = -m_chargingForceDir * GetCurrentDistance() * 2.f;
			m_rigidbody->SetVelocity(forceVec);

			m_animator->Play(L"ChickenFly");
		}
	
		m_isShooting = true;
	}

	if (m_isCharged) {
		Vec2 currentMousePos = GET_SINGLE(InputManager)->GetMousePos();
		Vec2 dir = currentMousePos - m_startChargingPos;

		m_lineDistance = dir.Length();

		m_animator->SetFlipX(-dir.x);
		dir.Normalize();
		m_chargingForceDir = dir;
	}
}

void BallShooter::Render(HDC hDC)
{
}
