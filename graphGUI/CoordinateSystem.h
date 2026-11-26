#pragma once
#include <Windows.h>

struct PointD
{
    double x;
    double y;
};

class CoordinateSystem
{
public:

    CoordinateSystem();

    void SetViewport(const RECT& rect);
	void SetOrigins(const RECT& rect);

    void Zoom(double factor);
	void Move(int dxPixels, int dyPixels);

    POINT WorldToScreen(double x, double y) const;

    PointD ScreenToWorld(int x, int y) const;

	RECT GetWorldRect() const
	{
		PointD topLeft = ScreenToWorld(20, 20);
		PointD bottomRight = ScreenToWorld(m_width + 20, m_height + 20);
		RECT worldRect;
		worldRect.left = static_cast<LONG>(topLeft.x);
		worldRect.top = static_cast<LONG>(topLeft.y);
		worldRect.right = static_cast<LONG>(bottomRight.x);
		worldRect.bottom = static_cast<LONG>(bottomRight.y);
		return worldRect;
	}
	int GetScale() const { return static_cast<int>(m_scale); }

private:

    double m_scale = 40.0;

    double m_originX = 0.0;
    double m_originY = 0.0;

    double m_centerX;
    double m_centerY;

    int m_width = 0;
    int m_height = 0;
};