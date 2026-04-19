#include "pch.h"
#include "Ball.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "BallShooter.h"
#include "BallPowerLineDrawer.h"
#include "BallTailDrawer.h"
#include "BallPositionSaver.h"
#include "BallHitEffector.h"
#include "CollisionData.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "InputManager.h"
#include "Animator.h"
#include "Animation.h"

Ball::Ball()
	: m_maxPower(700.f)
	, m_bounceCount(0)
	, m_minYVelocity(100.f)
	, m_respawnPosition{0,0}
	, m_canRestart(true)

{
	m_enterBounceEvent = new Action<int>();
	m_deathTriggerEvent = new Action<>();
	m_spawnEvent = new Action<>();

	m_collider = AddComponent<CircleCollider>();
	m_rigidbody = AddComponent<Rigidbody>();
	m_animator = AddComponent<Animator>();
	m_animator->SetPriotiry(5);

	m_Shooter = AddComponent<BallShooter>();
	m_powerLineDrawer = AddComponent<BallPowerLineDrawer>();
	AddComponent<BallPositionSaver>();
	m_tailDrawer = AddComponent<BallTailDrawer>();
	m_tailDrawer->SetPriotiry(2);
	m_hitEffector = AddComponent<BallHitEffector>();


	m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"Chicken");
	m_animator->CreateAnimation
	(L"ChickenIdle",
		m_pTex,
		{ 0.f, 3.f },
		{ 48.f,48.f },
		{ 48.f,0.f },
		11, 0.1f, { 0.f, -9.f }
	);
	m_animator->CreateAnimation(L"ChickenDeath", m_pTex, { 0.f, 51.f }, { 48.f,48.f }, { 48.f,0.f }, 4, 0.1f, { 0.f, -9.f });
	m_animator->CreateAnimation(L"ChickenFly", m_pTex, { 0.f, 192.f }, { 48.f,48.f }, { 48.f,0.f }, 11, 0.1f, { 0.f, -9.f });
	m_animator->CreateAnimation(L"ChickenSpawn", m_pTex, { 0.f, 240.f }, { 48.f,48.f }, { 48.f,0.f }, 11, 0.1f, { 0.f, -9.f });
	m_animator->FindAnimation(L"ChickenDeath")->ConfigurePlayback(PlayMode::Once);
	m_animator->FindAnimation(L"ChickenSpawn")->ConfigurePlayback(PlayMode::Once);

	m_animator->Play(L"ChickenIdle");
	m_animator->FindAnimation(L"ChickenDeath")->GetAnimationEndTriggerEvent()->AddListener(this, &Ball::Restart);
	m_animator->FindAnimation(L"ChickenSpawn")->GetAnimationEndTriggerEvent()->AddListener([this]() {
			m_animator->Play(L"ChickenIdle");
			GetSpawnCompleteEvent()->Invoke();
			m_canRestart = true;
		});

	m_collider->SetName(L"Ball");
	m_rigidbody->SetMass(2.f);
	m_rigidbody->SetIsKinematic(true);
}

Ball::~Ball()
{
	SAFE_DELETE(m_enterBounceEvent);
	SAFE_DELETE(m_deathTriggerEvent);
	SAFE_DELETE(m_spawnEvent);
}

void Ball::Update()
{
	if (GET_KEYDOWN(KEY_TYPE::R)) {
		DeathTrigger();
	}
}


void Ball::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}

void Ball::EnterCollision(const CollisionData& const _other)
{
	if (_other.target->GetName() == L"Floor")
	{
		
		if (_other.normal.y < 0 && abs(m_rigidbody->GetVelocity().y) < m_minYVelocity)
			m_rigidbody->SetGrounded(true);
		else {
			Vec2 normal = _other.normal;

			m_bounceCount++;
			GetBounceCountEvent()->Invoke(m_bounceCount);

			Vec2 prevVelocity = m_rigidbody->GetVelocity();
			Vec2 reflectVelocity = prevVelocity - normal * (2.f * prevVelocity.Dot(normal));
			reflectVelocity.y *= FORCE_MULTIPLIER_Y;
			reflectVelocity.x *= FORCE_MULTIPLIER_X;
			SetVelocity(reflectVelocity);

			if (normal.x * 100.f != 0.f)
				m_animator->SetFlipX(normal.x * 100.f);

			GET_SINGLE(ResourceManager)->Play(L"Bounce", 0.4f);
			m_hitEffector->CreateHitEffect(_other.hitPoint);
		}
	}
}

void Ball::ExitCollision(const CollisionData& const _other)
{
	cout << m_collider->GetCollisionCount() << "\n";
	if (m_collider->GetCollisionCount() <= 0)
		m_rigidbody->SetGrounded(false);
}

void Ball::SetVelocity(const Vec2& _vel)
{
	if (m_rigidbody != nullptr)
		m_rigidbody->SetVelocity(_vel);
}

void Ball::DeathTrigger()
{
	if (!m_canRestart) return;

	GetDeathTriggerEvent()->Invoke();

	m_rigidbody->SetIsKinematic(true);
	m_animator->Play(L"ChickenDeath");
	GET_SINGLE(ResourceManager)->Play(L"ChickenDeath", 0.4f);

	SetVelocity({ 0,0 });

	m_canRestart = false;
}

void Ball::Restart()
{
	m_bounceCount = 0;
	GetBounceCountEvent()->Invoke(m_bounceCount);

	SetPos(m_respawnPosition);
	m_animator->Play(L"ChickenSpawn");
	GET_SINGLE(ResourceManager)->Play(L"ChickenSpawn", 0.5f);
}

const Vec2& Ball::GetMoveDir() const
{
	if (m_rigidbody == nullptr)
		return Vec2{};
	Vec2 dir = m_rigidbody->GetVelocity();
	dir.Normalize();
	return dir;
}
