#include "pch.h"
#include "Object.h"
#include "UIEggStateChanger.h"
#include "UIImage.h"
#include "MissionManager.h"

void UIEggStateChanger::Init()
{
	m_eggImage = GetOwner()->GetComponent<UIImage>();
}

void UIEggStateChanger::LateUpdate()
{
}

void UIEggStateChanger::Render(HDC hDC)
{
}

void UIEggStateChanger::StateChange(int _count)
{
	float onePartValue = 8.f / m_currentMissionCount;

	float idxf = (_count - 1) * onePartValue;
	int idx = static_cast<int>(std::round(idxf));
	idx = std::clamp(idx, 0, 7);

	if (idx == 7 && _count <= m_currentMissionCount)
		idx = 6;

	m_eggImage->SetTexture(L"Egg", { idx * 32.f, 48.f * ((int)m_missionType) }, { 32.f, 48.f });
}
