#include "pch.h"
#include "UIButton.h"
#include "InputManager.h"
#include "Object.h"

static float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

UIButton::UIButton(float hoverScale, bool render)
    : m_btnColor({ 100,100,100 }),
    m_clrIntens(5),
    m_isHover(false),
    m_isPressed(false),
    m_hoverScale(hoverScale),
    m_scaleSpeed(5.f),
    m_currentScale(1.f),
    m_render(render)
{
}

UIButton::~UIButton()
{
}

void UIButton::Init()
{
    if (GetOwner())
        m_defaultSize = GetOwner()->GetSize();
}

void UIButton::LateUpdate()
{
    POINT mouse = GET_SINGLE(InputManager)->GetMousePos();
    m_isHover = IsInside(mouse);

    float targetScale = m_isHover ? m_hoverScale : 1.f;
    m_currentScale = Lerp(m_currentScale, targetScale, m_scaleSpeed * fDT);

    if (GetOwner())
        GetOwner()->SetSize(m_defaultSize * m_currentScale);

    if (m_isHover)
    {
        if (GET_KEYDOWN(KEY_TYPE::LBUTTON))
            m_isPressed = true;

        if (GET_KEYUP(KEY_TYPE::LBUTTON) && m_isPressed)
        {
            m_isPressed = false;
            for (auto& cb : m_vCallback)
                cb();
        }
    }
    else
    {
        if (GET_KEYUP(KEY_TYPE::LBUTTON))
            m_isPressed = false;
    }
}

void UIButton::Render(HDC hDC)
{
    if (!m_render)
        return;

    Object* owner = GetOwner();
    Vec2 center = owner->GetPos();   
    Vec2 size = owner->GetSize();    

    RECT rc;
    rc.left = (int)(center.x - size.x * 0.5f);
    rc.top = (int)(center.y - size.y * 0.5f);
    rc.right = (int)(center.x + size.x * 0.5f);
    rc.bottom = (int)(center.y + size.y * 0.5f);

    COLORREF bg = m_isPressed ?
        (m_btnColor - m_clrIntens).GetColorRef() :
        m_btnColor.GetColorRef();

    HBRUSH brush = CreateSolidBrush(bg);
    FillRect(hDC, &rc, brush);
    DeleteObject(brush);
}

bool UIButton::IsInside(POINT pt)
{
    Object* owner = GetOwner();
    Vec2 center = owner->GetPos();
    Vec2 size = owner->GetSize();

    float halfW = size.x * 0.5f;
    float halfH = size.y * 0.5f;

    return (pt.x >= center.x - halfW &&
        pt.x <= center.x + halfW &&
        pt.y >= center.y - halfH &&
        pt.y <= center.y + halfH);
}

void UIButton::SetButton(Color buttonColor, int clickIntensity)
{
    m_btnColor = buttonColor;
    m_clrIntens = clickIntensity;
}
