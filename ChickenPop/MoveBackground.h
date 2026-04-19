#pragma once
#include "Object.h"
#include "Texture.h"
#include <vector>

enum class BltType
{
    Normal,         
    Transparent     
};

struct BackgroundLayer
{
    int            id;
    Texture* texture;
    float          speedX;
    int            priority;
    BltType        bltType;
};

class MoveBackground : public Object
{
public:
    MoveBackground(Vec2 pos, Vec2 size, Color transparentColor);
    ~MoveBackground() override;

    void Update() override;
    void Render(HDC hdc) override;

    void AddLayer(const BackgroundLayer& layer);
    void RemoveLayer(int layerId);
    void ClearLayer();

private:
    void RenderLayer(HDC hdc, const BackgroundLayer& layer);

private:
    Vec2 m_pos;
    Vec2 m_size;
    std::vector<BackgroundLayer> m_layers;

    float m_scrollX = 0.f;
    Color m_transparentColor;
};
