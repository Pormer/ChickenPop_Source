#pragma once
#include "Object.h"
class Animator;
class Texture;

class EffectItem : public Object
{
public:
	EffectItem();
	virtual ~EffectItem() override;

public:
	// Object을(를) 통해 상속됨
	void Update() override;
	void Render(HDC _hdc) override;

public:
	void CreateEffect(Texture* const _tex,
		Vec2 _lt, Vec2 _sliceSize, Vec2 _step,
		UINT _frameCount);

	void SetEffectSpeed(float _speed) { m_effectSpeed = _speed; }
	void SetEffectSize(int _size) { m_effectSize = _size; }
	void PlayEffect();
private:
	Animator* m_animator;
	float m_effectSpeed;
	int m_effectSize;
	
};

