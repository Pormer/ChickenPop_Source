#include "pch.h"
#include "BallPowerLineDrawer.h"
#include "Object.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "BallShooter.h"
#include "UIElements.h"

BallPowerLineDrawer::BallPowerLineDrawer()
	: m_shooter{}
{
	m_lowColor = new Color(53, 182, 100);
	m_highColor = new Color(221, 112, 80);
	m_colorPartSize = new Color(
		(m_highColor->R - m_lowColor->R) / 6,
		(m_highColor->G - m_lowColor->G) / 6,
		(m_highColor->B - m_lowColor->B) / 6);
}

BallPowerLineDrawer::~BallPowerLineDrawer()
{
	SAFE_DELETE(m_lowColor);
	SAFE_DELETE(m_highColor);
	SAFE_DELETE(m_colorPartSize);
}

void BallPowerLineDrawer::Init()
{
	m_shooter = GetOwner()->GetComponent<BallShooter>();
}

void BallPowerLineDrawer::LateUpdate()
{

}

void BallPowerLineDrawer::Render(HDC hDC)
{
	if (!m_shooter->IsCharged()) return;

	if (m_shooter->GetMinDistance() > m_shooter->GetCurrentDistance()) {
		return;
	}

	int maxCount = m_shooter->GetMaxDistance() / m_shooter->GetMinDistance();
	int pieceValue = m_shooter->GetCurrentDistance() / maxCount;
	int count = pieceValue / (maxCount + 1);

	Color curColor = (*m_lowColor) + ((*m_colorPartSize) * count);

	HBRUSH hBrush = ::CreateSolidBrush(curColor.GetColorRef());
	HPEN hPen = ::CreatePen(PS_SOLID, 1, curColor.GetColorRef());
	HBRUSH holdBrush = (HBRUSH)SelectObject(hDC, hBrush);
	HPEN holdPen = (HPEN)SelectObject(hDC, hPen);

	for (int i = 1; i <= maxCount; i++)
	{
		Vec2 ownerPos = GetOwner()->GetPos();
		float zoomSize = (pieceValue * i) / maxCount;

		Vec2 dir = m_shooter->GetChargingDir();
		Vec2 pos = ownerPos + ((dir * (pieceValue * i)));
		Vec2 size = { 5.f, 5.f };
		ELLIPSE_RENDER(hDC, pos.x, pos.y
			, zoomSize, zoomSize);
	}

	DeleteObject(hBrush);
	DeleteObject(hPen);
	SelectObject(hDC, holdBrush);
	SelectObject(hDC, holdPen);
}
