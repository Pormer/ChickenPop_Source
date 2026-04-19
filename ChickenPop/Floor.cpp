#include "pch.h"
#include "Floor.h"
#include "BoxCollider.h"
Floor::Floor()
{
	auto* col = AddComponent<BoxCollider>();
	col->SetName(L"Floor");
}

Floor::~Floor()
{
}

void Floor::Update()
{
}

void Floor::Render(HDC _hdc)
{
	ComponentRender(_hdc);
}

void Floor::SetColliderSize(Vec2 _size)
{
	BoxCollider* col = GetComponent<BoxCollider>();
	if (col)
	{
		col->SetSize(_size);
	}
}
