#pragma once
#include "Scene.h"
class TestScene :
    public Scene
{
public:
    void Init() override;
    void Update() override;
private:
    bool m_lerpFlag = false;
    Object* lerpObj{};
    float elTime{};
};


