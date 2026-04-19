#pragma once
#include "Scene.h"
class UIFadeInOut;
class UIObject;

class TitleScene :
	public Scene
{
	void Init() override;
	virtual void Update() override;
private:
	void EnterStageSelectScene();
	void RegisterStages();
private:
	UIFadeInOut* m_fadeObject;
	UIObject* m_clickLabelObj;
	bool m_canClick;
	float m_currentTimer;
	float m_activeTimer;
	bool m_isActiveText;
};

