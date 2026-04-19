#pragma once
#include "Component.h"
#include <string>
#include <windows.h>

class Texture;
using std::wstring;

class UIImage : public Component
{
public:
    UIImage();
    virtual ~UIImage();

    void SetTexture(const wstring& texKey, Vec2 startPos, Vec2 size);
    void SetSizeAndPosition(Vec2 size, Vec2 pos = { 0,0 });
    void SetSizeAndPosition(bool autoSize, Vec2 pos = { 0,0 });
    void SetTransparent(bool enable, Color color = { 255,0,255 });

public:
    virtual void Init() override;
    virtual void LateUpdate() override;
    virtual void Render(HDC hdc) override;

private:
    Vec2 m_Size;
    Vec2 m_offset;
    Vec2 m_defaultSize;
    Vec2 m_defaultParentSize;

    Vec2 m_slidePos;
    Vec2 m_slideSize;

    Texture* m_texture;
    wstring m_textureKey;
    bool m_useTransparent;
    bool m_autoSize;
    Color m_transColor;
};
