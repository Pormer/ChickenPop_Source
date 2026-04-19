#pragma once
#include "Object.h"
#include "Obstacle.h"

enum class SpikeRotationType
{
	Right,
	Left,
	Up,
	Down
};

class Texture;
class Animator;

class Spike : public Obstacle
{
public:
	Spike(SpikeRotationType rotationType);
	virtual ~Spike();

public:
	void Render(HDC _hdc) override;
public:
	void Effect() override;
private:
	Texture* m_Texture;
	Animator* m_Animator;
};

