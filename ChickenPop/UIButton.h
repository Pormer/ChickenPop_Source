#pragma once
#include "Component.h"
#include <string>
#include <functional>
using std::function;
using std::vector;

class UIButton : public Component
{
public:
	UIButton(float hoverScale = 1.1f,bool render = true);
	~UIButton();

public:	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

public:
	void SetButton(Color buttonColor, int clickIntensity);
	void SetHoverScale(float scale, float speed = 5.f) { m_hoverScale = scale; m_scaleSpeed = speed; }
	void SetRender(bool value) { m_render = value; }
	void SetCallback(function<void()> callback) { m_vCallback.push_back(callback); }
	void RemoveCallback() { m_vCallback.clear(); }

private:
	bool IsInside(POINT pt);

private:
	vector<function<void()>> m_vCallback;
	bool m_isHover;
	bool m_isPressed;
	Color m_btnColor;
	int m_clrIntens;

	bool m_render;

	float m_hoverScale;
	float m_scaleSpeed;
	float m_currentScale;

	Vec2 m_defaultSize;
};
