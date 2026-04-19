#include "pch.h"
#include "MissionManager.h"

void MissionManager::Init()
{
	m_updateMissionCountEvent = new Action<int>();

	m_currentCount = 0;
	m_missionType = StageMissionType::END;
	m_limitCount = 0;
}

void MissionManager::Release()
{
	SAFE_DELETE(m_updateMissionCountEvent);
}