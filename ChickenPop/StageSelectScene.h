#pragma once
#include "Scene.h"
class UIFadeInOut;

class StageSelectScene :
    public Scene
{
    void Init() override;
private:
    Vec2 m_buttonSize{ 80, 80 };
    UIFadeInOut* m_fadeObject;
};

