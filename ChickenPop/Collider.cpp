#include "pch.h"
#include "Collider.h"
#include "Object.h"
#include "ResourceManager.h"
UINT Collider::m_nextID = 0;
Collider::Collider()
	: m_updatedPos{0.f,0.f}
	, m_offsetPos{0.f,0.f}
	, m_ID(m_nextID++)
	, m_showDebug(false)
	, m_collisionCount(0)
{

}
void Collider::LateUpdate()
{
	// 오브젝트 따라가게
	Object* owner = GetOwner();
	Vec2 pos = owner->GetPos();
	m_updatedPos = pos + m_offsetPos;
}

void Collider::EnterCollision(const CollisionData& const _other)
{
	m_showDebug = true;
	GetOwner()->EnterCollision(_other);
}
void Collider::StayCollision(const CollisionData& const _other)
{
	GetOwner()->StayCollision(_other);

}
void Collider::ExitCollision(const CollisionData& const _other)
{
	m_showDebug = false;
	GetOwner()->ExitCollision(_other);

}
Collider::~Collider()
{

}

void Collider::Init()
{

}


