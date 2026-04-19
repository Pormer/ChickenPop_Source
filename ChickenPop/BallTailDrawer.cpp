#include "pch.h"
#include "BallTailDrawer.h"
#include "Object.h"
#include "UIElements.h"
#include "Ball.h"
#include "Rigidbody.h"


BallTailDrawer::BallTailDrawer()
	: m_tailPoints{}
	, m_pointLiveDuration(0.07f)
	, m_tailPaticleSize(3)
	, m_trailDrawRadius(7)
	, m_moveDir{}
	, m_startLinePos{}
	, m_endLinePos{}
	, m_minVelocity{ 180, 180 }
{
	srand(time(NULL));
}

BallTailDrawer::~BallTailDrawer()
{
}

void BallTailDrawer::Init()
{
	m_owner = dynamic_cast<Ball*>(GetOwner());
	m_rigidbody = m_owner->GetComponent<Rigidbody>();
}

void BallTailDrawer::LateUpdate()
{
	for (auto& data : m_tailPoints)
	{
		data.curTime += fDT;

		if (data.curTime >= data.duration * 0.9f) {
			data.curColor = { 233, 221, 195 };
		}
	}

	std::erase_if(m_tailPoints, [](TailPointData d) {
		return d.curTime >= d.duration;
	});

	Vec2 velocity = m_rigidbody->GetVelocity();
	if (abs(velocity.y) < m_minVelocity.y && abs(velocity.x) < m_minVelocity.x) return;

	//x = x * cos (90) - y * sin(90)
	//y = x * sin (90) + y * cos(90)
	Vec2 pos = m_owner->GetPos();
	Vec2 lineDir = m_owner->GetMoveDir();
	m_moveDir = m_owner->GetMoveDir();

	float radian = 90 * (PI / 180.0);
	float cosV = std::cos(radian);
	float sinV = std::sin(radian);

	float x = lineDir.x;
	float y = lineDir.y;

	lineDir.x = x * cosV - y * sinV;
	lineDir.y = x * sinV + y * cosV;

	m_startLinePos = pos + lineDir * m_trailDrawRadius;
	m_endLinePos = pos - lineDir * m_trailDrawRadius;

	m_endLinePos -= m_moveDir * 10.f;

	int skipIdx = rand() % m_trailDrawRadius;

	for (int i = 0; i <= m_trailDrawRadius; i++)
	{
		if (skipIdx == i) continue;

		float duration = m_pointLiveDuration;
		if (i == 0 || i == m_trailDrawRadius) {
			duration *= 0.5f;
		}
		m_tailPoints.push_back({ duration , 0,
			m_endLinePos + (lineDir * (i * m_tailPaticleSize)),
			{255, 254, 240 } });
	}
}

void BallTailDrawer::Render(HDC hDC)
{
	for (auto data : m_tailPoints)
	{
		HBRUSH hBrush = ::CreateSolidBrush(data.curColor.GetColorRef());
		HPEN hPen = ::CreatePen(PS_SOLID, 1, data.curColor.GetColorRef());
		HBRUSH holdBrush = (HBRUSH)SelectObject(hDC, hBrush);
		HPEN holdPen = (HPEN)SelectObject(hDC, hPen);

		float sizeup = m_tailPaticleSize * 3;

		RECT_RENDER(hDC, data.point.x, data.point.y, sizeup, sizeup);

		DeleteObject(hBrush);
		DeleteObject(hPen);
		SelectObject(hDC, holdBrush);
		SelectObject(hDC, holdPen);
	}
}
