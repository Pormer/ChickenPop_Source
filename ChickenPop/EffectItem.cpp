#include "pch.h"
#include "EffectItem.h"
#include "Texture.h"
#include "Animator.h"
#include "Animation.h"

EffectItem::EffectItem()
	: m_effectSpeed(0.2f)
	, m_effectSize(1)
{
	m_animator = AddComponent<Animator>();
}

EffectItem::~EffectItem()
{
}

void EffectItem::Update()
{
}

void EffectItem::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}

void EffectItem::CreateEffect(Texture* const _tex, Vec2 _lt, Vec2 _sliceSize, Vec2 _step, UINT _frameCount)
{
	m_animator->CreateAnimation(
		L"Effect", _tex,
		_lt, _sliceSize, _step,
		_frameCount, m_effectSpeed);

	m_animator->SetDefaultSize((int)_sliceSize.x);
	m_animator->SetSizeOffset(m_effectSize); 
	
	m_animator->FindAnimation(L"Effect")->GetAnimationEndTriggerEvent()->AddListener(this, &EffectItem::SetDead);
}

void EffectItem::PlayEffect()
{
	m_animator->Play(L"Effect", PlayMode::Once);
}
