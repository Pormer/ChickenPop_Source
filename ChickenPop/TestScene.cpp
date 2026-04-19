#include "pch.h"
#include "TestScene.h"
#include "TileObject.h"
#include "UserInterface.h"

void TestScene::Init()
{
    // JSON 파일명만 넘김
    std::wstring jsonName = L"Tile\\TestMap.json";

    TileObject* tilemap = Spawn<TileObject>(
        Layer::BACKGROUND,
        jsonName,
        32, 32,
        Vec2(0, 0)
    );

    UIObject* uiObj = Spawn<UIObject>(Layer::UI, { 500,150 }, { 250,250 });
	UIText* uiCompo = uiObj->AddComponent<UIText>();
    uiCompo->SetText(L"개멋있는 프로젝트", FontType::UI_MIDDLE);

    uiObj->SetActive(true);

    UIObject* uiObj2 = Spawn<UIObject>(Layer::UI, { 510, 300 }, { 80,100 });
    UIButton* uiButton = uiObj2->AddComponent<UIButton>();
    uiButton->SetButton({100,150,100},30);

    UIObject* imgObj = Spawn<UIObject>(Layer::UI, { 710, 500 }, { 80,100 });
    UIImage* uiImg = imgObj->AddComponent<UIImage>();
    uiImg->SetTexture(L"Jiwoo", { -1,-1 }, { -1,-1 });
    uiImg->SetTransparent(true, { 255,0,255 });   // 마젠타 샤ㅐㄱ RGB

    UIObject* testObj_A = Spawn<UIObject>(Layer::UI,{100,50},{120,120});

    UIButton* btn = testObj_A->AddComponent<UIButton>();
    UIImage* img = testObj_A->AddComponent<UIImage>();
	UIText* txt = testObj_A->AddComponent<UIText>();

    btn->SetButton({200,200,255},25);
    btn->SetCallback([]() {cout << "클릭!"; });
    img->SetTransparent(true, { 255,255,255 });
    img->SetTexture(L"Plane", { -1,-1 }, { -1,-1 });
    img->SetPriotiry(1);
    txt->SetText(L"버튼",FontType::UI_MIDDLE); 
    txt->SetPriotiry(2);
}

void TestScene::Update()
{
}
