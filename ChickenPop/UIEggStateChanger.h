#pragma once
#include "Component.h"
class UIImage;

class UIEggStateChanger : public Component
{
public:
	// Component을(를) 통해 상속됨
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

public:
	void StateChange(int _count);
	void SetMissionCount(StageMissionType _type ,int _count) { 
		m_currentMissionCount = _count;
		m_missionType = _type;
	}

private:
	UIImage* m_eggImage;
	int m_currentMissionCount;
	StageMissionType m_missionType;
};

