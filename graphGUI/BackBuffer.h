#pragma once

#include <Windows.h>

class BackBuffer
{
public:
    BackBuffer();
    ~BackBuffer();

    void Resize(HDC targetDC, int width, int height);

    void Clear(COLORREF color = RGB(255, 255, 255));

    HDC GetDC() const;

    void Present(HDC targetDC);

private:

    HDC m_memoryDC = nullptr;

    HBITMAP m_bitmap = nullptr;

    HBITMAP m_oldBitmap = nullptr;

    int m_width = 0;
    int m_height = 0;
};