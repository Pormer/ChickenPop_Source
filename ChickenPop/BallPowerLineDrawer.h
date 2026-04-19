#pragma once
#include "Component.h"
class BallShooter;
class Texture;
struct Color;

class BallPowerLineDrawer : public Component
{
public:
	BallPowerLineDrawer() ;
	virtual ~BallPowerLineDrawer();
public:
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

private:
	BallShooter* m_shooter;
	Color* m_lowColor;
	Color* m_highColor;

	Color* m_colorPartSize;
};

