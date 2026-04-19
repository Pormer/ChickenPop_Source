#pragma once
#include "Obstacle.h"

class PowerUp :public Obstacle
{
public: float power;

public:
	PowerUp();
	virtual ~PowerUp();

public:
	void Render(HDC _hdc) override;
	void Effect() override;

private:
	Texture* m_Texture;
	Animator* m_Animator;
};

