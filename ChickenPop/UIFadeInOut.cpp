#include "pch.h"
#include "UIFadeInOut.h"
#include "Animator.h"
#include "Animation.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "SceneManager.h"

UIFadeInOut::UIFadeInOut()
	: m_isFading(false)
{
	m_animator = AddComponent<Animator>();

	m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"FadeInOut");
	m_animator->CreateAnimation
	(L"FadeIn",
		m_texture,
		{ 0.f, 0.f },
		{ 960.f, 540.f },
		{ 960.f,0.f },
		39, 0.025f
	);

	m_animator->CreateAnimation
	(L"FadeOut",
		m_texture,
		{ 37440.f, 0.f },
		{ 960.f, 540.f },
		{ -960.f,0.f },
		39, 0.025f
	);

	m_animator->SetSizeOffset(WINDOW_WIDTH);

	SetPriority(10);
}

UIFadeInOut::~UIFadeInOut()
{
}

void UIFadeInOut::Update()
{
}

void UIFadeInOut::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}

void UIFadeInOut::FadeIn(const wstring& _sceneName)
{
	if (!m_animator || m_isFading) return;

	SetActive(true);
	m_isFading = true;

	GET_SINGLE(ResourceManager)->Play(L"Transition", 0.5f);
	m_animator->FindAnimation(L"FadeIn")->GetAnimationEndTriggerEvent()->AddListener([=]() {		
		GET_SINGLE(SceneManager)->LoadScene(_sceneName);
		});

	m_animator->Play(L"FadeIn", PlayMode::Once);
}

void UIFadeInOut::FadeOut()
{
	if (!m_animator) return;

	GET_SINGLE(ResourceManager)->Volume(SOUND_CHANNEL::EFFECT, 0.5f);
	GET_SINGLE(ResourceManager)->Play(L"Transition", 0.5f);
	m_animator->FindAnimation(L"FadeOut")->GetAnimationEndTriggerEvent()->AddListener([&]() {
		SetActive(false);
		});
	m_animator->Play(L"FadeOut", PlayMode::Once);
}
