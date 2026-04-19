#pragma once
#include "Object.h"
#include "pch.h"

class TileColliderObject : public Object
{
public:
    void Update() override {}
    void Render(HDC hdc) override { ComponentRender(hdc); }
};
