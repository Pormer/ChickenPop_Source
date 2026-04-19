#include "pch.h"
#include "StageSelectScene.h"
#include "StageSaveManager.h"
#include "StageManager.h"
#include "UserInterface.h"
#include "UIFadeInOut.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "MoveBackground.h"

void StageSelectScene::Init()
{
	Vec2 stageButtonSize{ 170, 170 };
	int stageCount = GET_SINGLE(StageManager)->GetStageCount();
	int clearedStageCount = GET_SINGLE(StageSaveManager)->GetStageData();
	
	//fade in out
	m_fadeObject = Spawn<UIFadeInOut>(Layer::UI, { 0, 0 }, { WINDOW_WIDTH, WINDOW_HEIGHT });
	m_fadeObject->FadeOut();

	for (int i = 0; i < stageCount; ++i)
	{
		Vec2 pos{
			(WINDOW_WIDTH * (i % 5) / 5) + stageButtonSize.x * 0.5f,
			((WINDOW_HEIGHT * (i / 5 + 1) / 5) + stageButtonSize.y * 0.5f) - 150
		};
		std::wstring sceneName = L"Stage" + std::to_wstring(i+1);
		std::shared_ptr<Stage> stage = GET_SINGLE(StageManager)->GetStage(sceneName);

		cout << "cleared:" << clearedStageCount << ", all:" << stageCount << ", current:" << i <<endl;
		stage->SetLock(clearedStageCount < i);

		bool isLock = (stage->GetLock() && i != 0);

		UIObject* buttonObj = Spawn<UIObject>(Layer::UI, pos, m_buttonSize);

		buttonObj->SetPriority(0);

		Texture* bg1t = GET_SINGLE(ResourceManager)->GetTexture(L"farmBackground");

		UIButton* buttonCompo = buttonObj->AddComponent<UIButton>();  
		buttonCompo->SetHoverScale(isLock ? 1.f : 1.5f);
		buttonCompo->SetRender(false);

		if (isLock)
			buttonCompo->SetCallback([]() {cout << "TRYING TO OPEN LOCKED SCENE"; });
		else
			buttonCompo->SetCallback([=]() { 
				GET_SINGLE(ResourceManager)->Play(L"StageButtonPress", 0.5f);
				m_fadeObject->FadeIn(sceneName); 
				cout << "load scene - " << std::to_string(i + 1) << endl; 
			});
		
		UIText* textCompo = buttonObj->AddComponent<UIText>();
		textCompo->SetColor(Color(255, 255, 255));
		textCompo->SetPosition({ -1,12});
		textCompo->SetAutoPosition(true);
		textCompo->SetText(std::to_wstring(i + 1),FontType::UI_SMALL);
		textCompo->SetPriotiry(1);

		UIImage* imageCompo = buttonObj->AddComponent<UIImage>();
		imageCompo->SetTransparent(true, { 255,255,255 });
		imageCompo->SetTexture(isLock ? L"StageIconLock" : L"StageIconUnlock", {-1, -1}, {-1,-1});

	}


	Vec2 pos = { 0,0 };
	Vec2 size = { WINDOW_WIDTH,WINDOW_HEIGHT };
	MoveBackground* background = Spawn<MoveBackground>(Layer::BACKGROUND, pos, size, Color(255, 255, 255));

	Texture* bg1t = GET_SINGLE(ResourceManager)->GetTexture(L"ForestBackground");
	BackgroundLayer layer1 = {
		0,
		bg1t,
		3.f,
		-10,
		BltType::Normal
	};
	background->AddLayer(layer1);
	background->SetPriority(-10);
}
