#include "pch.h"
#include "UIText.h"
#include "Object.h"
#include "ResourceManager.h"

UIText::UIText()
    : m_text(L""),
    m_color({ 0,0,0 }),
    m_autoPosition(true),
    m_textPos{ 0, 0 },
    m_fontType(FontType::UI_MIDDLE),
    m_defaultParentSize({ 0,0 })
{
}

UIText::~UIText()
{
}

void UIText::SetText(const wstring& t, FontType type)
{
    m_text = t;
    if (type != FontType::END)
        m_fontType = type;
}

void UIText::SetPosition(Vec2 pos)
{
    m_textPos = pos;
}

void UIText::SetColor(Color color)
{
    m_color = color;
}

void UIText::Init()
{
    if (GetOwner())
        m_defaultParentSize = GetOwner()->GetSize();
}

void UIText::LateUpdate()
{
}

void UIText::Render(HDC hdc)
{
    const Object* owner = GetOwner();
    Vec2 parentCenter = owner->GetPos();
    Vec2 parentSize = owner->GetSize();

    Vec2 scale = {
        parentSize.x / m_defaultParentSize.x,
        parentSize.y / m_defaultParentSize.y
    };

    GDISelector fontSelector(hdc, m_fontType);
    SetTextColor(hdc, m_color.GetColorRef());

    SIZE textSize{};
    GetTextExtentPoint32W(
        hdc,
        m_text.c_str(),
        (int)m_text.length(),
        &textSize
    );

    Vec2 scaledOffset = {
        m_textPos.x * scale.x,
        m_textPos.y * scale.y
    };

    float drawX = parentCenter.x - textSize.cx * 0.5f + scaledOffset.x;
    float drawY = parentCenter.y - textSize.cy * 0.5f + scaledOffset.y;

    if (!m_autoPosition)
    {
        drawX = parentCenter.x;
        drawY = parentCenter.y;
    }

    drawX += m_textPos.x;
    drawY += m_textPos.y;

    TextOutW(
        hdc,
        (int)drawX,
        (int)drawY,
        m_text.c_str(),
        (int)m_text.size()
    );
}

