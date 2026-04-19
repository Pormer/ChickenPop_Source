#include "pch.h"
#include "MoveBackground.h"
#include "ResourceManager.h"

MoveBackground::MoveBackground(Vec2 pos, Vec2 size, Color transparentColor)
    : m_pos(pos), m_size(size), m_transparentColor(transparentColor)
{
}

MoveBackground::~MoveBackground()
{
}

void MoveBackground::AddLayer(const BackgroundLayer& layer)
{
    m_layers.push_back(layer);
}

void MoveBackground::RemoveLayer(int layerId)
{
    auto it = std::remove_if(m_layers.begin(), m_layers.end(),
        [layerId](const BackgroundLayer& layer)
        {
            return layer.id == layerId;
        });

    if (it == m_layers.end())
    {
        return;
    }

    m_layers.erase(it, m_layers.end());
}

void MoveBackground::ClearLayer()
{
    m_layers.clear();
}

void MoveBackground::Update()
{
    for (auto& layer : m_layers)
        m_scrollX += layer.speedX * fDT;
}

void MoveBackground::Render(HDC hdc)
{
    for (auto& layer : m_layers)
        RenderLayer(hdc, layer);
}

void MoveBackground::RenderLayer(HDC hdc, const BackgroundLayer& layer)
{
    HDC memDC = layer.texture->GetTextureDC();
    if (!memDC) return; 

    int texW = layer.texture->GetWidth();
    int texH = layer.texture->GetHeight();

    float scale = m_size.y / texH;
    int scaledW = (int)(texW * scale);
    int scaledH = (int)(texH * scale);

    int offsetX = (int)fmod(m_scrollX * layer.speedX, (float)scaledW); //fmod -> 소수점 나머지연산
    if (offsetX < 0) offsetX += scaledW;

    int x1 = (int)m_pos.x - offsetX;
    int x2 = x1 + scaledW;

    switch (layer.bltType)
    {
    case BltType::Normal:
        StretchBlt(
            hdc,
            x1, (int)m_pos.y,
            scaledW, scaledH,
            memDC,
            0, 0, texW, texH,
            SRCCOPY
        );

        StretchBlt(
            hdc,
            x2, (int)m_pos.y,
            scaledW, scaledH,
            memDC,
            0, 0, texW, texH,
            SRCCOPY
        );
        break;

    case BltType::Transparent:
        TransparentBlt(
            hdc,
            x1, (int)m_pos.y,
            scaledW, scaledH,
            memDC,
            0, 0, texW, texH,
            m_transparentColor.GetColorRef()
        );

        TransparentBlt(
            hdc,
            x2, (int)m_pos.y,
            scaledW, scaledH,
            memDC,
            0, 0, texW, texH,
            m_transparentColor.GetColorRef()
        );
        break;
    }
}
