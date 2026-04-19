#include "pch.h"
#include "BallPositionSaver.h"
#include "Object.h"
#include "Ball.h"

BallPositionSaver::BallPositionSaver()
	: m_savingDistance(10.f)
	, m_currentDistance(0.f)
	, m_previewLineMoveTimer(0.01f)
	, m_currentPreviewTimer(0.f)
	, m_startPreviewLinePoint(0)
	, m_endPreviewLinePoint(0)
	, m_previewSize(3)
	, m_prevEndPoint(0)
	, m_savedPositions {}
	, m_lastSavedPos{}
{

}

BallPositionSaver::~BallPositionSaver()
{
	
}

void BallPositionSaver::Init()
{
	auto owner = dynamic_cast<Ball*>(GetOwner());
	m_lastSavedPos = GetOwner()->GetPos();

	owner->GetSpawnCompleteEvent()->AddListener([this]() {
		m_savedPositions.erase(m_savedPositions.begin(), m_savedPositions.begin() + m_prevEndPoint);
		m_prevEndPoint = m_savedPositions.size();
		m_startPreviewLinePoint = 0;
	});
}

void BallPositionSaver::LateUpdate()
{
	Vec2 currentPos = GetOwner()->GetPos();
	float distanec = (currentPos - m_lastSavedPos).Length();
	m_currentDistance += distanec;

	m_lastSavedPos = currentPos;

	if(m_savingDistance <= m_currentDistance)
	{
		m_savedPositions.push_back(GetOwner()->GetPos());
		m_currentDistance = 0.f;
	}

	m_currentPreviewTimer += fDT;

	if (m_currentPreviewTimer >= m_previewLineMoveTimer) {

		int maxDistance = m_savedPositions.size();

		if (maxDistance <= 0)
			maxDistance = 1;

		m_startPreviewLinePoint = std::clamp((m_startPreviewLinePoint + 1)% maxDistance, m_prevEndPoint, INT_MAX);
		m_endPreviewLinePoint = (int)(m_startPreviewLinePoint + m_previewSize);

		m_currentPreviewTimer = 0;
	}
}

void BallPositionSaver::Render(HDC hDC)
{
	HBRUSH hBrush = ::CreateSolidBrush(RGB(150, 150, 150));
	HPEN hPen = ::CreatePen(PS_SOLID, 1, RGB(150, 150, 150));
	HBRUSH holdBrush = (HBRUSH)SelectObject(hDC, hBrush);
	HPEN holdPen = (HPEN)SelectObject(hDC, hPen);

	for (int i = 0; i < m_savedPositions.size(); i++)
	{
		int value = i <= m_endPreviewLinePoint && m_startPreviewLinePoint <= i ? 220 : 50;

		if(i >= m_prevEndPoint)
		{
			DeleteObject(hBrush);
			DeleteObject(hPen);

			hBrush = ::CreateSolidBrush(RGB(value, value, value));
			hPen = ::CreatePen(PS_SOLID, 1, RGB(value, value, value));

			SelectObject(hDC, hBrush);
			SelectObject(hDC, hPen);
		}

		Vec2 pos = m_savedPositions[i];
		Vec2 size = { 4.f, 4.f };
		ELLIPSE_RENDER(hDC, pos.x, pos.y
			, size.x, size.y);
	}

	DeleteObject(hBrush);
	DeleteObject(hPen);
	SelectObject(hDC, holdBrush);
	SelectObject(hDC, holdPen);
}
