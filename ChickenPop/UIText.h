#pragma once
#include "Component.h"
#include <string>
#include <windows.h>
using std::wstring;

class UIText : public Component
{
public:
    UIText();
    virtual ~UIText();
    void SetText(const wstring& t, FontType type);
    void SetPosition(Vec2 pos);
    void SetColor(Color color);
	void SetFontType(FontType type) { m_fontType = type; }
	void SetAutoPosition(bool autoPos) { m_autoPosition = autoPos; }
public:
    virtual void Init() override;
    virtual void LateUpdate() override;
    virtual void Render(HDC hdc) override;
private:
    Vec2 m_defaultParentSize;
    wstring m_text;
    Color m_color;

	FontType m_fontType;
    bool m_autoPosition;
    Vec2 m_textPos;
};
