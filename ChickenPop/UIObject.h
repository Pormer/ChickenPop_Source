#pragma once
#include "Object.h"

class UIObject : public Object
{
public:
    UIObject() {}
    virtual ~UIObject() {}

    virtual void Update() override {}
    virtual void Render(HDC hdc) override {
        ComponentRender(hdc);
    }
};
