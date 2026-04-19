#pragma once
#include "Scene.h"
class UIFadeInOut;

class DevScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
	void Update() override;
	//void Render(HDC _hdc) override;
	//void Release() override;

private:
	UIFadeInOut* m_fade;
};

