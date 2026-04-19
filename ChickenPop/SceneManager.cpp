#include "pch.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "TestScene.h"
#include "TitleScene.h"
#include "StageManager.h"
#include "StageSelectScene.h"
#include "Collider.h"
#include "Object.h"

void SceneManager::Init()
{
	m_curScene = nullptr;

	// 등록
	RegisterScene(L"DevScene", std::make_shared<DevScene>());
	RegisterScene(L"TestScene", std::make_shared<TestScene>());
	RegisterScene(L"TitleScene", std::make_shared<TitleScene>());
	RegisterScene(L"StageSelectScene", std::make_shared<StageSelectScene>());
	// Scene 추가

	//StageData data1{
	//	Vec2(1000,150),
	//	Vec2(50,50),
	//	Vec2(32,32),
	//	Vec2(0,0)
	//};
	//auto stage1 = GET_SINGLE(StageManager)->CreateStage(L"Stage1", L"Tile\\Stage1.json", data1);//BMP를 찾지 못하는게 현재 문제이다
	//RegisterScene(L"Stage1", stage1);
	// 로드 
	LoadScene(L"TitleScene");
	//LoadScene(L"TitleScene");

	// todo
	//dynamic_cast<> 
	//std::dynamic_pointer_cast<>
}

void SceneManager::RegisterScene(const wstring& _name, std::shared_ptr<Scene> _scene)
{
	if (_name.empty() || _scene == nullptr)
		return;
	wstring sceneName = _name;

	const wstring removeSceneName = L"Scene";
	size_t pos = sceneName.find(removeSceneName);

	if (pos != std::wstring::npos) {
		sceneName.erase(pos, removeSceneName.length());
	}

	_scene->SetSceneName(sceneName);
	m_mapScene.insert(m_mapScene.end(), { _name, _scene });
}

void SceneManager::Update()
{
	if (!m_pendingScene.empty())
	{
		if (m_curScene != nullptr)
		{
			m_curScene->Release();
			m_curScene = nullptr;
		}
		auto iter = m_mapScene.find(m_pendingScene);
		if (iter != m_mapScene.end())
		{
			m_curScene = iter->second;
			m_curScene->Init();
		}
		m_pendingScene.clear();
	}
	if (m_curScene == nullptr)
		return;
	/*
	* 계속 LateUpdate가 끝나지 않았는데 씬이 전환되서
	* LateUpdate에 있던 컴포넌트가 터지는 현상이 발생.
	* 이를 해결하기 위에 아예 호출하기 전에 씬을 바꿔버리기
	*/
	m_curScene->Update();
	m_curScene->LateUpdate();
}

void SceneManager::FixedUpdate(float _fixedDT)
{
	// 여기부터
	if (m_curScene == nullptr)
		return;
	m_curScene->FixedUpdate(_fixedDT);
	PhysicsSyncColliders();
}
void SceneManager::PhysicsSyncColliders()
{
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		const auto& objects = m_curScene->GetLayerObjects((Layer)i);
		for (Object* obj : objects)
		{
			if (!obj)
				continue;

			if (auto* col = obj->GetComponent<Collider>())
				col->LateUpdate(); // sync  
		}
	}
}
void SceneManager::Render(HDC _hdc)
{
	if (m_curScene == nullptr)
		return;
	m_curScene->Render(_hdc);
}

void SceneManager::LoadScene(const wstring& _name)
{
	m_pendingScene = _name;
}