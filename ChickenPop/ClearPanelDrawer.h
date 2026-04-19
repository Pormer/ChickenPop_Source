#pragma once
#include "Component.h"
class UIFadeInOut;

class ClearPanelDrawer : public Component
{
public:
	ClearPanelDrawer();
	~ClearPanelDrawer();

public:
	// Component을(를) 통해 상속됨
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

public:
	void StartDrawing(const wstring& _nextStageName, UIFadeInOut* _fade)
	{
		m_isComplete = false;
		m_timer = 0.f;
		m_currentYPos = m_startYPos;
		m_fadeObject = _fade;
		m_nextStageName = std::move(_nextStageName);
	}
	void SetDuration(float duration) { m_duration = duration; }
	void SetStartYPos(float yPos) { m_startYPos = yPos; }
	void SetTargetYPos(float yPos) { m_targetYPos = yPos; }
private:
	UIFadeInOut* m_fadeObject;
	float m_timer;
	float m_duration;
	float m_currentYPos;
	float m_startYPos;
	float m_targetYPos;
	bool m_isComplete;
	wstring m_nextStageName;
};

