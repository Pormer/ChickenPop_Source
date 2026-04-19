#pragma once
#include "Object.h"
#include "Obstacle.h"
#include "BoxCollider.h"
class Texture;
class Animator;
class Coin : public Obstacle
{
	public :
		Coin();
		virtual ~Coin();	

public : 
	void Effect() override;
	

public:
	void Update() override;
	void Render(HDC _hdc) override;
	void EnterCollision(const CollisionData& const _other) override;

private:
	Texture* m_Texture;
	Animator* m_Animator;
	BoxCollider* m_collider;
	bool isVisible = true;
	bool isSubscribe = false;
};

