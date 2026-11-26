#include "BackBuffer.h"

BackBuffer::BackBuffer()
{
}

BackBuffer::~BackBuffer()
{
    if (m_memoryDC)
    {
        SelectObject(m_memoryDC, m_oldBitmap);

        DeleteObject(m_bitmap);

        DeleteDC(m_memoryDC);
    }
}

void BackBuffer::Resize(HDC targetDC, int width, int height)
{
    if (width == m_width && height == m_height)
        return;

    m_width = width;
    m_height = height;

    if (m_memoryDC)
    {
        SelectObject(m_memoryDC, m_oldBitmap);

        DeleteObject(m_bitmap);

        DeleteDC(m_memoryDC);
    }

    m_memoryDC = CreateCompatibleDC(targetDC);

    m_bitmap = CreateCompatibleBitmap(targetDC, width, height);

    m_oldBitmap = (HBITMAP)SelectObject(m_memoryDC, m_bitmap);

    RECT rc{ 0,0,width,height };

    FillRect(m_memoryDC, &rc, (HBRUSH)(COLOR_WINDOW + 1));
}

HDC BackBuffer::GetDC() const
{
    return m_memoryDC;
}

void BackBuffer::Present(HDC targetDC)
{
    BitBlt(targetDC, 0, 0, m_width, m_height, m_memoryDC, 0, 0, SRCCOPY);
}


void BackBuffer::Clear(COLORREF color)
{
    HBRUSH brush = CreateSolidBrush(color);

    RECT rc{ 0,0,m_width,m_height };

    FillRect(
        m_memoryDC,
        &rc,
        brush);

    DeleteObject(brush);
}