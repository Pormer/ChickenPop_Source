#include "pch.h"
#include "Scene.h"
#include "Object.h"
#include "CollisionManager.h"
#include "Rigidbody.h"
Scene::Scene()
{

}

Scene::~Scene()
{
	Release();
}
void Scene::Release()
{
	FlushEvent();
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			SAFE_DELETE(obj);
		vec.clear();
	}
	GET_SINGLE(CollisionManager)->CheckReset();

	cout << "Scene Release Complete" << endl;
}

void Scene::RequestDestroy(Object* obj)
{
	if (obj == nullptr)
		return;

	// 죽지 않으면 넣어라
	if (!obj->GetIsDead())
	{
		obj->SetDead();
		// 실제 delete는 FlushObject에서
		m_killObject.push_back(obj);
	}
}
void Scene::FlushEvent()
{
	// 삭제
	for (Object* d : m_killObject)
	{
		RemoveObject(d);
		SAFE_DELETE(d);
	}
	m_killObject.clear();

	// 생성

	// 씬 변경
}

void Scene::RequestSpawn(Object* obj, Layer _type)
{

}


void Scene::RemoveObject(Object* _obj)
{
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& v = m_vecObj[i];
		v.erase(std::remove(v.begin(), v.end(), _obj), v.end());
	}

}

void Scene::Update()
{
	//Scene* pScene = new DevScene;
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			if (obj->GetActive() == true)
				if(!obj->GetIsDead())
					obj->Update();
	}
}

void Scene::FixedUpdate(float _fixedDT)
{
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
		{
			obj->FixedUpdate(_fixedDT);

			if (auto rb = obj->GetComponent<Rigidbody>())
			{
				if (obj->GetActive() == true)
					if (rb != nullptr)
						rb->FixedUpdate(_fixedDT);
			}
		}
	}
}

void Scene::LateUpdate()
{
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			if (obj->GetActive() == true)
				if (!obj->GetIsDead())
					obj->LateUpdate();
	}
}
bool SetPriority(Object* a, Object* b)
{
	return a->GetRenderPriority() < b->GetRenderPriority();
}
void Scene::Render(HDC _hdc)
{
	//계속하면 좀 그러니까 벡터 바꼇는지 확인해서 정렬하게 할까
	//글고 나중에 람다로 바꿈
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];

		std::sort(vec.begin(), vec.end(), SetPriority);
		for (auto obj : vec)
			if (obj->GetActive() == true)
				if (!obj->GetIsDead())
					obj->Render(_hdc);
	}
}

