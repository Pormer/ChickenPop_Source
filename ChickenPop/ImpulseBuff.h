#pragma once
#include "Object.h"
#include "Obstacle.h"

class ImpulseBuff : public Obstacle
{
	ImpulseBuff();
	virtual ~ImpulseBuff();

public:
	void Render(HDC _hdc) override;


public:
	void OnObstacleEnter(const CollisionData& const _other) override;

	public
};

