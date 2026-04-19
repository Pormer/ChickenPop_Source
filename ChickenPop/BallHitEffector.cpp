#include "pch.h"
#include "BallHitEffector.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "EffectItem.h"
#include "Ball.h"

void BallHitEffector::Init()
{
	m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"HitParticle");
}

void BallHitEffector::LateUpdate()
{
}

void BallHitEffector::Render(HDC hDC)
{
}

void BallHitEffector::CreateHitEffect(Vec2 _pos)
{
	EffectItem* effect = GET_SINGLE(SceneManager)->GetCurScene()->Spawn<EffectItem>(Layer::PROJECTILE, _pos, {16, 16});
	effect->SetEffectSpeed(0.07f);
	effect->SetEffectSize(20);
	effect->CreateEffect(m_pTex, { 0.f, 0.f }, { 16.f, 16.f }, { 16.f, 0.f }, 12);
	effect->PlayEffect();
}
