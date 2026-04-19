#pragma once
class MissionManager
{
	DECLARE_SINGLE(MissionManager);

public:
	void Init();
	void Release();
	void SetMissionInfo(StageMissionType _type, int _limitCount) {
		m_currentCount = 0;
		m_missionType = _type;
		m_limitCount = std::clamp(_limitCount, 1, INT_MAX);

		m_updateMissionCountEvent->Invoke(m_currentCount);
	}
	bool IsMissionComplete() const
	{
		if (m_missionType == StageMissionType::BounceCount)
			return m_currentCount <= m_limitCount;
		else
			return m_currentCount >= m_limitCount;
	}

	int GetCurrentCount() { return m_currentCount; }
	int GetLimitCount() { return m_limitCount; }
	void SetCount(int _count) { 
		m_currentCount = _count;

		if(m_updateMissionCountEvent)
			m_updateMissionCountEvent->Invoke(m_currentCount);
	}
	const wstring GetMissionText() const
	{
		switch (m_missionType)
		{
		case StageMissionType::BounceCount:
			return std::move(std::format(L"닭을 공룡에게 {}번 바운스 안에 먹이세요.", m_limitCount));
		case StageMissionType::CoinCollect:
			return std::move(std::format(L"{}개의 코인을 얻으세요.", m_limitCount));
		default:
			return L"미션은 없어요";
		}
	}

	Action<int>* const GetUpdateMissionCountEvent() { return m_updateMissionCountEvent; }
private:
	StageMissionType m_missionType;
	int m_limitCount;
	int m_currentCount;

	Action<int>* m_updateMissionCountEvent;
};

