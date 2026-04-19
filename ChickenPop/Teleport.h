#pragma once
#include "Obstacle.h"
#include <unordered_map>
#include <vector>

class Texture;
class Animator;

class Teleport : public Obstacle
{
private:
	Teleport* outTeleport = nullptr;
	int gateNumber;
	bool isActivating = false;
	bool isUsed = false;
	float  activateTime = 0.f;
	float coolDownTime = 0.5f;
	Animator* m_Animator;
	Texture* m_Texture;


public:
	Teleport(int num, wstring waterOrMilk);
	virtual ~Teleport();

public:
	void Update() override;
	void OnObstacleEnter(const CollisionData& const _other) override;

public:
	void Effect() override;
	void SetGate(Teleport* _gate) {
		outTeleport = _gate;
	}
};