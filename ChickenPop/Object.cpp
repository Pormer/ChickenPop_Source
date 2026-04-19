#include "pch.h"
#include "Object.h"
#include "Component.h"
#include "SceneManager.h"


Object::Object()
	: m_pos{}
	, m_size{}
	, m_isDie(false)
	, m_renderPriority(0)
	, m_isActive(true)
{
	
}

Object::~Object()
{
	// 컴포넌트 삭제
	for (Component* com : m_vecComponents)
		SAFE_DELETE(com);
	m_vecComponents.clear();
}

void Object::FixedUpdate(float _fixedDT)
{

}

void Object::LateUpdate()
{
	for (Component* com : m_vecComponents)
	{
		if (com != nullptr)
			com->LateUpdate();
	}
}

void Object::ComponentRender(HDC _hdc)
{
	std::vector<Component*> comps = m_vecComponents;

	std::sort(comps.begin(), comps.end(),
		[](Component* a, Component* b) {
			return a->GetRenderOrder() < b->GetRenderOrder();
		});

	for (Component* c : comps)
		c->Render(_hdc);
}

//void Object::Update()
//{    
//	if (GET_KEY(KEY_TYPE::UP))
//		m_pos.y -= 200.f * fDT;
//	if (GET_KEY(KEY_TYPE::DOWN))
//		m_pos.y += 200.f * fDT;
//	if (GET_KEY(KEY_TYPE::LEFT))
//		m_pos.x -= 200.f * fDT;
//	if (GET_KEY(KEY_TYPE::RIGHT))
//		m_pos.x += 200.f * fDT;
//}
//
//void Object::Render(HDC _hdc)
//{
//	RECT_RENDER(_hdc, m_pos.x, m_pos.y, m_size.x, m_size.y);
//}