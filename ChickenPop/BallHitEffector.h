#pragma once
#include "Component.h"
class Texture;

class BallHitEffector : public Component
{
public:
	// Component을(를) 통해 상속됨
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

public:
	void CreateHitEffect(Vec2 _pos);
public:
	Texture* m_pTex;
};

