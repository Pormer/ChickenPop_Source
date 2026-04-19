#include "pch.h"
#include "TileObject.h"
#include "Ball.h"
#include "Stage.h"
#include "CollisionManager.h"
#include "UserInterface.h"
#include "UIFadeInOut.h"
#include "UIEggStateChanger.h"
#include "SceneManager.h"
#include "Obstacle.h"
#include "MissionManager.h"
#include "StageSaveManager.h"
#include "MoveBackground.h"
#include "StageManager.h"
#include "GimmickProvider.h"
#include "ClearPanelDrawer.h"

Stage::Stage()
{

}

Stage::~Stage()
{
	GET_SINGLE(MissionManager)->Release();
}

#if _DEBUG
#include "InputManager.h"


void Stage::Update()
{
	Scene::Update();
	if (GET_KEYDOWN(KEY_TYPE::ENTER))
	{
		GET_SINGLE(StageManager)->StageClear();
	}
}
#endif

void Stage::Init()
{
	GET_SINGLE(MissionManager)->Init();

	GET_SINGLE(StageManager)->ApplyGimmicks(stageData.id,shared_from_this());
	GET_SINGLE(StageManager)->SetCurrentStage(shared_from_this());

	assert(&stageData != nullptr && "스테이지 데이터가 존재하지 않습니다!");
	GET_SINGLE(CollisionManager)->CheckLayer(Layer::PLAYER, Layer::TILE);
	GET_SINGLE(CollisionManager)->CheckLayer(Layer::PLAYER, Layer::ENEMY);
	RegenStage();

	GET_SINGLE(MissionManager)->SetMissionInfo(stageData.missionType, stageData.missionLimitCount);

	Ball* ball = SpawnPlayer();
#pragma region UI section

	m_fadeObject = Spawn<UIFadeInOut>(Layer::UI, { 0, 0 }, { WINDOW_WIDTH, WINDOW_HEIGHT });
	m_fadeObject->FadeOut();

	UIObject* stageTitleObj = Spawn<UIObject>(Layer::UI, { 10, 10 }, { 300.f, 50.f });
	UIText* stageTitleText = stageTitleObj->AddComponent<UIText>();
	stageTitleText->SetColor(Color(100, 100, 100));
	stageTitleText->SetPriotiry(1);
	stageTitleText->SetText(GetSceneName(), FontType::UI_MIDDLE);
	stageTitleText->SetAutoPosition(false);

	UIObject* stageMissionObj = Spawn<UIObject>(Layer::UI, { 10, 55 }, { 300.f, 50.f });
	stageTitleObj->SetPriority(3);

	UIText* stageMissionText = stageMissionObj->AddComponent<UIText>();
	stageMissionText->SetColor(Color(255, 189, 32));
	stageMissionText->SetPriotiry(1);
	stageMissionText->SetText(GET_SINGLE(MissionManager)->GetMissionText(), FontType::UI_MIDDLE);
	stageMissionText->SetAutoPosition(false);

	UIObject* returnToSelectBtnObj = Spawn<UIObject>(Layer::UI, { 180, 25 }, { 50.f, 50.f });

	UIImage* returnBtn = returnToSelectBtnObj->AddComponent<UIImage>();
	returnBtn->SetTexture(L"BackBtn", { 0.f, 0.f }, { 16.f, 16.f });
	returnBtn->SetTransparent(true);

	UIButton* returnToSelectBtn = returnToSelectBtnObj->AddComponent<UIButton>();
	returnToSelectBtn->SetCallback([this]() {
		GET_SINGLE(ResourceManager)->Play(L"DefaultButton");
		m_fadeObject->FadeIn(L"StageSelectScene");
		});
	returnToSelectBtn->SetRender(false);

	UIObject* restartBtnObj = Spawn<UIObject>(Layer::UI, { WINDOW_WIDTH - 60, 30 }, { 50.f, 50.f });

	UIButton* restartBtn = restartBtnObj->AddComponent<UIButton>();
	restartBtn->SetCallback([=]() {
		if (ball) ball->DeathTrigger();
		});
	restartBtn->SetCallback([this]() {
		GET_SINGLE(ResourceManager)->Play(L"DefaultButton");
		});
	restartBtn->SetRender(false);

	UIImage* restartBtnImg = restartBtnObj->AddComponent<UIImage>();
	restartBtnImg->SetTexture(L"RestartBtn", { 0.f, 0.f }, { 16.f, 16.f });
	restartBtnImg->SetTransparent(true);

	UIObject* bounceCounterObj = Spawn<UIObject>(Layer::UI, { (WINDOW_WIDTH / 2),WINDOW_HEIGHT - 55 }, { 80.f, 100.f });

	UIImage* bounceImg = bounceCounterObj->AddComponent<UIImage>();
	bounceImg->SetTexture(L"Egg", { 0.f, 48.f * ((int)stageData.missionType) }, { 32.f, 48.f });
	bounceImg->SetTransparent(true);

	UIText* bounceText = bounceCounterObj->AddComponent<UIText>();
	bounceText->SetColor(Color(140, 187, 73));
	bounceText->SetPriotiry(1);
	bounceText->SetText(L"0", FontType::UI_LARGE);
	bounceText->SetFontType(FontType::UI_LARGE);
	bounceText->SetPosition({ 1.f, 0.f });
	bounceText->SetAutoPosition(true);

	if (stageData.missionType == StageMissionType::BounceCount)
	{
		UIEggStateChanger* eggStateChanger = bounceCounterObj->AddComponent<UIEggStateChanger>();
		eggStateChanger->SetMissionCount(stageData.missionType, stageData.missionLimitCount);
		if (ball) {
			ball->GetBounceCountEvent()->AddListener([this](int count) {
				GET_SINGLE(MissionManager)->SetCount(count);
				});
		
			ball->GetBounceCountEvent()->AddListener(eggStateChanger, &UIEggStateChanger::StateChange);
			ball->GetBounceCountEvent()->AddListener([ball](int count) {
					if (!GET_SINGLE(MissionManager)->IsMissionComplete()) {
						ball->DeathTrigger();
					}
				});
			
		}
	}

	if (ball)
		ball->GetSpawnCompleteEvent()->AddListener([this]() {
			GET_SINGLE(MissionManager)->SetCount(0);
		});

	GET_SINGLE(MissionManager)->GetUpdateMissionCountEvent()->AddListener([=](int count) {
		bounceText->SetText(std::to_wstring(count), FontType::UI_LARGE);

			bounceText->SetColor(GET_SINGLE(MissionManager)->IsMissionComplete() 
				? Color(140, 187, 73)
				: Color(240, 97, 97));
		});

	GET_SINGLE(MissionManager)->SetCount(0);

	UIObject* clearObj = Spawn<UIObject>(Layer::UI, { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT + 250.f }, { 350.f, 200.f });
	m_clearDrawer = clearObj->AddComponent<ClearPanelDrawer>();
	m_clearDrawer->SetDuration(1.f);
	m_clearDrawer->SetStartYPos(WINDOW_HEIGHT + 250.f);
	m_clearDrawer->SetTargetYPos(WINDOW_HEIGHT / 2.f - 100.f);

	UIImage* clearImg = clearObj->AddComponent<UIImage>();
	clearImg->SetTexture(L"Clear", { 0.f, 0.f }, { 350.f, 200.f });
	clearImg->SetTransparent(true);

#pragma endregion

	Vec2 pos = { 0,0 };
	Vec2 size = { WINDOW_WIDTH,WINDOW_HEIGHT };

	MoveBackground* background = Spawn<MoveBackground>(Layer::BACKGROUND, pos, size, Color(255, 255, 255));

	Texture* bg1t{};
	ResourceManager* rM = GET_SINGLE(ResourceManager);
	
	if (stageData.id < 10)
		bg1t = rM->GetTexture(L"Sky1");
	else if(stageData.id < 15)
		bg1t = rM->GetTexture(L"Sky2");
	else if(stageData.id <= 20)
		bg1t = rM->GetTexture(L"Sky4");

	BackgroundLayer layer1 = {
		0,
		bg1t,
		2.f,
		-10,
		BltType::Normal
	};
	background->AddLayer(layer1);
	background->SetPriority(-10);
}

void Stage::Release()
{
	GET_SINGLE(MissionManager)->Release();
	Scene::Release();
}

void Stage::RegenStage()
{
	LoadTileMap();
}

void Stage::ClearStage()
{
	StageSaveManager* saveManager = GET_SINGLE(StageSaveManager);

	if(saveManager->GetStageData() < stageData.id + 1)
		saveManager->SaveStageData(stageData.id + 1);

	if (stageData.id + 1 >= 20)
	{
		m_clearDrawer->StartDrawing(L"StageSelectScene", m_fadeObject);
		GET_SINGLE(ResourceManager)->Play(L"Clear", 0.5f);

		return;
	}

	m_clearDrawer->StartDrawing(L"Stage" + std::to_wstring(stageData.id + 2), m_fadeObject);
	GET_SINGLE(ResourceManager)->Play(L"Clear", 0.5f);
}

void Stage::LoadTileMap()
{
	TileObject* tilemap = Spawn<TileObject>(
		Layer::TILE,
		tileJsonPath,
		stageData.tileSize.x, stageData.tileSize.y,
		stageData.offset
	);
	tilemap->SetPriority(5);
}

Ball* const Stage::SpawnPlayer()
{
	Ball* ball = Spawn<Ball>(Layer::PLAYER, stageData.playerSpawnPos, stageData.playerSize);
	ball->SetRespawnPos(stageData.playerSpawnPos);

	return ball;
}
