#pragma once
#include "Component.h"
class BallShooter;

class BallPositionSaver : public Component
{
public:
	BallPositionSaver();
	virtual ~BallPositionSaver();

public:
	void Init() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;

private:
	float m_savingDistance;
	float m_currentDistance;
	Vec2 m_lastSavedPos;

	int m_startPreviewLinePoint;
	int m_endPreviewLinePoint;

	int m_prevEndPoint;

	float m_previewSize;
	float m_previewLineMoveTimer;
	float m_currentPreviewTimer;

	vector<Vec2> m_savedPositions;
};

