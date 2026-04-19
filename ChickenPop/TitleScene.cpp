#include "pch.h"
#include "TitleScene.h"
#include "UserInterface.h"
#include "TileObject.h"
#include "CollisionManager.h"
#include "InputManager.h"
#include "MoveBackground.h"
#include "Ball.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "StageManager.h"
#include "UIFadeInOut.h"


void TitleScene::Init()
{
	m_currentTimer = 0.f;
	m_activeTimer = 0.7f;
	m_isActiveText = false;

	m_fadeObject = Spawn<UIFadeInOut>(Layer::UI, { 0, 0 }, { WINDOW_WIDTH, WINDOW_HEIGHT });
	m_canClick = true;

	Vec2 titleSize = { 768.f, 588.f };
	Vec2 titlePos = { WINDOW_WIDTH * 0.5f, (WINDOW_HEIGHT * 0.5f) - 150 };

	UIObject* titleLabel = Spawn<UIObject>(Layer::UI, titlePos, titleSize);
	UIImage* titleImage = titleLabel->AddComponent<UIImage>();
	titleImage->SetTexture(L"Title", { 0,0 }, {960.f, 736.f});
	titleImage->SetTransparent(true);
	titleLabel->SetPriority(5);

	m_clickLabelObj = Spawn<UIObject>(Layer::UI, { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT - 50.f }, { 300,50 });
	UIText* clickText = m_clickLabelObj->AddComponent<UIText>();
	clickText->SetColor(Color(65, 65, 65));
	clickText->SetText(L"Click to Start", FontType::UI_LARGE);
	clickText->SetAutoPosition(true);
	m_clickLabelObj->SetPriority(5);

	Vec2 pos = { 0,0 };
	Vec2 size = { WINDOW_WIDTH,WINDOW_HEIGHT };
	MoveBackground* background = Spawn<MoveBackground>(Layer::BACKGROUND, pos, size, Color(255,255,255));

	Texture* bg1t = GET_SINGLE(ResourceManager)->GetTexture(L"YellowBlueSky");
	BackgroundLayer layer1 = {
		0,
		bg1t,
		5.f,
		-10,
		BltType::Normal
	};
	background->AddLayer(layer1);
	background->SetPriority(-10);


	GET_SINGLE(ResourceManager)->Play(L"BGM", 0.6f);
}

void TitleScene::Update()
{
	if(GET_KEYUP(KEY_TYPE::LBUTTON) && m_canClick)
	{
		GET_SINGLE(ResourceManager)->Play(L"TitleButton", 0.5f);
		EnterStageSelectScene();
		m_canClick = false;
	}

	m_currentTimer += fDT;
	if (m_currentTimer >= m_activeTimer) {
		m_currentTimer = 0.f;
		m_isActiveText = !m_isActiveText;
		m_clickLabelObj->SetActive(m_isActiveText);
	}
}

void TitleScene::EnterStageSelectScene()
{
	RegisterStages();
	m_fadeObject->FadeIn(L"StageSelectScene");
}

void TitleScene::RegisterStages()
{
	GET_SINGLE(StageManager)->RegisterStages();
}