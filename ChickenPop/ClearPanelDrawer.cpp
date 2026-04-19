#include "pch.h"
#include "ClearPanelDrawer.h"
#include "Object.h"
#include "UIFadeInOut.h"

ClearPanelDrawer::ClearPanelDrawer()
	: m_timer(0.f)
	, m_duration(2.f)
	, m_currentYPos(0.f)
	, m_startYPos(WINDOW_HEIGHT + 100.f)
	, m_targetYPos(WINDOW_HEIGHT / 2.f)
	, m_isComplete(true)
	, m_nextStageName(L"")
{
}

ClearPanelDrawer::~ClearPanelDrawer()
{
}

void ClearPanelDrawer::Init()
{
}

void ClearPanelDrawer::LateUpdate()
{
	if(m_isComplete)
		return;

	m_timer += fDT;

	const float c1 = 1.70158;
	const float c3 = c1 + 1;

	float t = min((m_timer / m_duration), 1.f);

	if (m_timer < m_duration) {

		float easingT = 1 + c3 * std::pow(t - 1, 3) + c1 * std::pow(t - 1, 2);
		m_currentYPos = std::lerp(m_startYPos, m_targetYPos, easingT);
	}
	else {
		m_isComplete = true;
		m_fadeObject->FadeIn(m_nextStageName);
	}

	GetOwner()->SetPos({ WINDOW_WIDTH / 2.f, m_currentYPos });
}

void ClearPanelDrawer::Render(HDC hDC)
{
}
