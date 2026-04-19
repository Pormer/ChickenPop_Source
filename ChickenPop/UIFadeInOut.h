#pragma once
#include "Object.h"
class Texture;
class Animator;

class UIFadeInOut : public Object
{
public:
	UIFadeInOut();
	virtual ~UIFadeInOut();

public:
	// Object을(를) 통해 상속됨
	void Update() override;
	void Render(HDC _hdc) override;

public:
	void FadeIn(const wstring& _sceneName);
	void FadeOut();

private:
	Texture* m_texture;
	Animator* m_animator;
	wstring m_curLoadScene;

	bool m_isFading;
};

