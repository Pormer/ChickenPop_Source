#include "pch.h"
#include "UIImage.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "Object.h"
using std::clamp;

UIImage::UIImage()
    : m_texture(nullptr),
    m_useTransparent(false),
    m_autoSize(false),
    m_transColor({ 255,0,255 })
{
}

UIImage::~UIImage()
{
}

void UIImage::SetTexture(const wstring& texKey, Vec2 startPos, Vec2 size)
{
    m_textureKey = texKey;
    m_texture = GET_SINGLE(ResourceManager)->GetTexture(texKey);

    int width = static_cast<int>(m_texture->GetWidth());
    int height = static_cast<int>(m_texture->GetHeight());

	if(startPos == Vec2(-1, -1)&& size == Vec2(-1, -1))
	{
		m_slidePos = { 0,0 };
		m_slideSize = { width, height };
		return;
	}

    m_slidePos.x = clamp((int)startPos.x,0,width);
    m_slidePos.y = clamp((int)startPos.y,0,height);

    int maxSizeX = width - m_slidePos.x;
    int maxSizeY = height - m_slidePos.y;

    m_slideSize.x = clamp((int)size.x,0, maxSizeX);
    m_slideSize.y = clamp((int)size.y,0, maxSizeY);
}

void UIImage::SetSizeAndPosition(Vec2 size, Vec2 offset)
{
    m_autoSize = false;
    m_Size = size;
    m_defaultSize = size;
    m_offset = offset;
}

void UIImage::SetSizeAndPosition(bool autoSize, Vec2 offset)
{
    m_autoSize = autoSize;
    m_offset = offset;

    if (autoSize)
    {
        m_defaultSize = GetOwner()->GetSize();
        m_Size = m_defaultSize;
    }
    else
    {
        m_defaultSize = Vec2(50, 50);
        m_Size = m_defaultSize;
    }
}

void UIImage::SetTransparent(bool enable, Color color)
{
    m_useTransparent = enable;
    m_transColor = color;
}

void UIImage::Init()
{
    if (!m_textureKey.empty())
        m_texture = GET_SINGLE(ResourceManager)->GetTexture(m_textureKey);

    if (GetOwner())
        m_defaultParentSize = GetOwner()->GetSize();
}


void UIImage::LateUpdate()
{
    if (GetOwner() && m_defaultSize.x > 0 && m_defaultSize.y > 0)
    {
        Vec2 ownerSize = GetOwner()->GetSize();
        m_Size = m_defaultSize * (ownerSize / m_defaultSize);
    }
}

void UIImage::Render(HDC hdc)
{
    if (!m_texture)
        return;

    Object* owner = GetOwner();
    Vec2 center = owner->GetPos();      
    Vec2 size = owner->GetSize();        

    Vec2 drawPos = center - (size * 0.5f) + m_offset;

    HDC memDC = m_texture->GetTextureDC();

    if (m_useTransparent)
    {
        TransparentBlt(
            hdc,
            (int)drawPos.x, (int)drawPos.y,
            (int)size.x, (int)size.y,
            memDC,
            m_slidePos.x, m_slidePos.y,
            m_slideSize.x, m_slideSize.y,
            m_transColor.GetColorRef()
        );
    }
    else
    {
        StretchBlt(
            hdc,
            (int)drawPos.x, (int)drawPos.y,
            (int)size.x, (int)size.y,
            memDC,
            m_slidePos.x, m_slidePos.y,
            m_slideSize.x, m_slideSize.y,
            SRCCOPY
        );
    }
}

