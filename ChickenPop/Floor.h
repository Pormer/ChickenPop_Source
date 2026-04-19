#pragma once
#include "Object.h"
class Floor :
    public Object
{
public:
    Floor();
    ~Floor();
    
    void Update() override;
    void Render(HDC _hdc) override;

    void SetColliderSize(Vec2 _size);
};

