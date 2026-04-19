#include "pch.h"
#include "DevScene.h"
#include "Object.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "ResourceManager.h"
#include "Floor.h"
#include "Ball.h"

#include "UIFadeInOut.h"
#include "UserInterface.h"
#include "Teleport.h"
#include "Spike.h"
#include "PowerUp.h"
#include "Spring.h"
#include "GoalPoint.h"
#include "Coin.h"

#include "Stage.h"
#include "StageManager.h"



void DevScene::Init()
{
	m_fade = Spawn<UIFadeInOut>(Layer::UI, { 0, 0 }, { WINDOW_WIDTH, WINDOW_HEIGHT });
	m_fade->FadeOut();

	Ball* ball = Spawn<Ball>(Layer::PLAYER, { WINDOW_WIDTH / 2, 350 }, { 100.f, 100.f });
	ball->SetRespawnPos({ WINDOW_WIDTH / 2, 350 });

	Floor* bottom = Spawn<Floor>(Layer::DEFAULT, { WINDOW_WIDTH / 2, 600 }, { 100.f,100.f });
	bottom->SetColliderSize({ 1000.f,50.f });
	Floor* Top = Spawn<Floor>(Layer::DEFAULT, { WINDOW_WIDTH / 2, 300 }, { 100.f,100.f });
	Top->SetColliderSize({ 1000.f,50.f });
	Floor* right = Spawn<Floor>(Layer::DEFAULT, { (WINDOW_WIDTH / 2) + 500, 450 }, { 100.f,100.f });
	right->SetColliderSize({ 50.f,1000.f });
	Floor* left = Spawn<Floor>(Layer::DEFAULT, { (WINDOW_WIDTH / 2) - 500, 450 }, { 100.f,100.f });
	left->SetColliderSize({ 50.f,1000.f });
	Floor* obstacle = Spawn<Floor>(Layer::DEFAULT, { (WINDOW_WIDTH / 2) - 500, 450 }, { 100.f,100.f });
	obstacle->SetColliderSize({ 500.f,50.f });





#pragma region UI section
	// Restart Button
	UIObject* restartBtnObj = Spawn<UIObject>(Layer::UI, { WINDOW_WIDTH - 60, 30 }, { 50.f, 50.f });

	UIButton* restartBtn = restartBtnObj->AddComponent<UIButton>();
	restartBtn->SetCallback([=]() {if (ball) ball->DeathTrigger(); });
	restartBtn->SetRender(false);

	UIImage* btnImg = restartBtnObj->AddComponent<UIImage>();
	btnImg->SetTexture(L"RestartBtn", { 0.f, 0.f }, { 16.f, 16.f });
	btnImg->SetTransparent(true);

	//Bounce counter
	UIObject* bounceCounterObj = Spawn<UIObject>(Layer::UI, { (WINDOW_WIDTH / 2),WINDOW_HEIGHT - 48 }, { 100.f, 100.f });

	UIImage* bounceImg = bounceCounterObj->AddComponent<UIImage>();
	bounceImg->SetTexture(L"Egg", { 0.f, 48.f }, { 32.f, 48.f });
	bounceImg->SetTransparent(true);

	UIText* bounceText = bounceCounterObj->AddComponent<UIText>();
	bounceText->SetColor(Color(0, 0, 0));
	bounceText->SetPriotiry(1);
	bounceText->SetText(L"0", FontType::UI_MIDDLE);
	if (ball)
	{
		ball->GetBounceCountEvent()->AddListener([=](int count) {
			bounceText->SetText(std::to_wstring(count), FontType::UI_MIDDLE);
			});
		ball->GetSpawnCompleteEvent()->AddListener([=]() {
			bounceText->SetText(L"0", FontType::UI_MIDDLE);
			});
	}

	//	Teleport* tpA = new Teleport(1, TeleportTex::Water);
		//Teleport* tpB = new Teleport(1, TeleportTex::Milk);

	//tpA->SetPos({ 100,400 });
	//tpB->SetPos({ 894,550 });

	//AddObject(tpA, Layer::DEFAULT);
	//AddObject(tpB, Layer::DEFAULT);
	//GoalPoint* goal = Spawn<GoalPoint>(Layer::DEFAULT, { 540, 470 }, { 50, 50 });
	//goal->SetColliderSize({ 80.f, 100.f });

	PowerUp* powerup = Spawn<PowerUp>(Layer::DEFAULT, { WINDOW_WIDTH / 2 , 550 }, { 50.f,50.f });
	powerup->SetColliderSize({ 100.f,30.f });
	Spring* spring = Spawn<Spring>(Layer::DEFAULT, { WINDOW_WIDTH / 2 + 300, 550 }, { 50.f,50.f });

	Coin* coin = Spawn<Coin>(Layer::DEFAULT, { WINDOW_WIDTH / 2 - 200, 520 }, { 50.f,50.f });

	//Spike* spikeUp = Spawn<Spike>(Layer::DEFAULT, { WINDOW_WIDTH / 2 - 300, 520 }, { 50.f,50.f });
#pragma endregion




	GET_SINGLE(CollisionManager)->CheckLayer(Layer::PROJECTILE, Layer::ENEMY);
	GET_SINGLE(CollisionManager)->CheckLayer(Layer::PLAYER, Layer::DEFAULT);
	//GET_SINGLE(ResourceManager)->Play(L"BGM");
}

void DevScene::Update()
{
	Scene::Update();
	//if (GET_KEYDOWN(KEY_TYPE::ENTER))
	//{
	//	StageData data1{
	//		1,

	//	Vec2(50,500),
	//	Vec2(50,50),
	//	Vec2(32,32),
	//	Vec2(0,0)
	//	};
	//	auto stage1 = GET_SINGLE(StageManager)->CreateStage(L"Stage1", L"Tile\\Stage1.json", data1,true);//BMP를 찾지 못하는게 현재 문제이다
	//	GET_SINGLE(SceneManager)->RegisterScene(L"Stage1", stage1);

	//	if (!stage1) return;

	//	m_fade->FadeIn(L"DevScene");
	//}
	//else if (GET_KEYDOWN(KEY_TYPE::LSHIFT))
	//{
	//	StageData data2{
	//		1,

	//	Vec2(100,440),
	//	Vec2(50,50),
	//	Vec2(32,32),
	//	Vec2(0,0)
	//	};
	//	auto stage1 = GET_SINGLE(StageManager)->CreateStage(L"Stage2", L"Tile\\Stage2.json", data2,true);//BMP를 찾지 못하는게 현재 문제이다
	//	GET_SINGLE(SceneManager)->RegisterScene(L"Stage2", stage1);
	//	GET_SINGLE(SceneManager)->LoadScene(L"Stage2");
	//}
}
