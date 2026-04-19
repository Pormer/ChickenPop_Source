#pragma once
#include "Component.h"
#include "Ball.h"

class Rigidbody;
struct TailPointData {
	float duration;
	float curTime;
	Vec2 point;
	Color curColor;
};

class BallTailDrawer : public Component
{
public:
	BallTailDrawer();
	~BallTailDrawer();
public:
	// Component을(를) 통해 상속됨
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

private:
	Ball* m_owner;
	Rigidbody*  m_rigidbody;
private:
	vector<TailPointData> m_tailPoints;
	float m_pointLiveDuration;
	int m_tailPaticleSize;
	int m_trailDrawRadius;
	Vec2 m_moveDir;
	Vec2 m_startLinePos;
	Vec2 m_endLinePos;
	Vec2 m_minVelocity;

	//{255, 254, 240 }
	//{ 255, 244, 218 }
	//{ 233, 221, 195 }
}; 

