#pragma once
#include "Object.h"
#include "Obstacle.h"


class Texture;
class Animator;

class Spring :public Obstacle
{

public: float boundingPower;
	  Vec2 boundingDir;

public:
	Spring();
	virtual ~Spring();

public:
	void Render(HDC _hdc) override;

public:
	void Effect() override;

private:
	Texture* m_Texture;
	Animator* m_Animator;
};

