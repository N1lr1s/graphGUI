
#include "Renderer.h"

Renderer::Renderer(HDC hdc, CoordinateSystem& coord)
	: m_hdc(hdc),
	m_coord(coord)
{
}

void Renderer::Draw(HWND hwnd, const Layout& m_layout, CoordinateSystem& m_coord, double a, double b, double e, int& iteration, bool& painted)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
	RECT plot = m_layout.GetPlotRect();
	RECT control = m_layout.GetControlRect();
	RECT status = m_layout.GetStatusRect();
	RECT graph = m_layout.GetGraphRect();

    m_coord.SetViewport(plot);

    DrawInterface(graph, control, status);

    DrawGrid(plot);
    DrawAxes(rc, plot);
    m_graph.Draw(*this, plot);

    std::vector<Iteration> hist = m_goldenSection.Run(m_graph.m_function, a, b, e);
    if (hist.size() < iteration) {
        painted = true;
        iteration = 0;
        InvalidateRect(hwnd, nullptr, TRUE);
    }
    DrawGoldenSection(hist, iteration, painted, plot, status);

    DrawText(rc);
	ResetPen();
}


void Renderer::DrawGoldenSection(std::vector<Iteration>& hist, int iteration, bool painted, RECT plot, RECT status) {
    
    if (painted) {
        const Iteration& iter = hist.back();
        double x = 0.5 * (iter.b + iter.a);
        POINT p1 = m_coord.WorldToScreen(x, 0);

        int krSize = 8;

        BeginClip(plot);
        SetPen(RGB(0, 255, 0), 3);
        MoveToEx(m_hdc, p1.x - krSize, p1.y - krSize, nullptr);
        LineTo(m_hdc, p1.x + krSize, p1.y + krSize);
        MoveToEx(m_hdc, p1.x - krSize, p1.y + krSize, nullptr);
        LineTo(m_hdc, p1.x + krSize, p1.y - krSize);

        EndClip();

        DrawStatus(iter, status, true);
    }
    else {
        if (iteration != 0) {
        int Color = 255;
        const Iteration& iter = hist[iteration - 1];
        POINT pa1 = m_coord.WorldToScreen(iter.a, -10);
        POINT pb1 = m_coord.WorldToScreen(iter.b, -10);
        POINT pc1 = m_coord.WorldToScreen(iter.c, -10);
        POINT pa2 = m_coord.WorldToScreen(iter.a, 10);
        POINT pb2 = m_coord.WorldToScreen(iter.b, 10);
        POINT pc2 = m_coord.WorldToScreen(iter.c, 10);

        BeginClip(plot);
        SetTextColor(m_hdc, RGB(0, 0, 255));

        SetPen(RGB(0, 0, Color), 2);
        MoveToEx(m_hdc, pa1.x, pa1.y, nullptr);
        LineTo(m_hdc, pa2.x, pa2.y);

        PrintCords(iter.a, true);

        SetPen(RGB(0, 0, Color), 2);
        MoveToEx(m_hdc, pb1.x, pb1.y, nullptr);
        LineTo(m_hdc, pb2.x, pb2.y);

        PrintCords(iter.b, false);

        SetTextColor(m_hdc, RGB(0, 255, 0));

        SetPen(RGB(0, Color, 0), 2);
        MoveToEx(m_hdc, pc1.x, pc1.y, nullptr);
        LineTo(m_hdc, pc2.x, pc2.y);

        PrintCords(iter.c, false);

        SetTextColor(m_hdc, RGB(0, 0, 0));

        EndClip();

        DrawStatus(iter, status, false);
        }
    }
}

void Renderer::DrawStatus(const Iteration& it, const RECT& status, bool paint)
{
    if (paint) {
        BeginClip(status);

        SetBkMode(m_hdc, TRANSPARENT);
        SetTextColor(m_hdc, RGB(0, 0, 0));

        int x = status.left + 10;
        int y = status.top + 10;
        const int lineHeight = 22;

        std::wstringstream ss;

        auto PrintLine = [&](const wchar_t* name, double value)
            {
                ss.str(L"");
                ss.clear();

                ss << name << L" = "
                    << std::fixed
                    << std::setprecision(6)
                    << value;

                std::wstring text = ss.str();
                text.erase(text.find_last_not_of(L'0') + 1);
                if (text.back() == L'.') text.pop_back();

                TextOutW(
                    m_hdc,
                    x,
                    y,
                    text.c_str(),
                    text.length());

                y += lineHeight;
            };
        double kr = 0.5 * (it.a + it.b);
        PrintLine(L"X", kr);
        PrintLine(L"f(X)", m_graph.m_function.Parabola(it.a));
        PrintLine(L"Итерация", it.index);

        EndClip();
    }
    else {
        BeginClip(status);

        SetBkMode(m_hdc, TRANSPARENT);
        SetTextColor(m_hdc, RGB(0, 0, 0));

        int x = status.left + 10;
        int y = status.top + 10;
        const int lineHeight = 22;

        std::wstringstream ss;

        auto PrintLine = [&](const wchar_t* name, double value)
            {
                ss.str(L"");
                ss.clear();

                ss << name << L" = "
                    << std::fixed
                    << std::setprecision(6)
                    << value;

                std::wstring text = ss.str();
                text.erase(text.find_last_not_of(L'0') + 1);
                if (text.back() == L'.') text.pop_back();

                TextOutW(
                    m_hdc,
                    x,
                    y,
                    text.c_str(),
                    text.length());

                y += lineHeight;
            };

        PrintLine(L"a", it.a);
        PrintLine(L"b", it.b);
        PrintLine(L"f(a)", m_graph.m_function.Parabola(it.a));
        PrintLine(L"f(b)", m_graph.m_function.Parabola(it.b));
        PrintLine(L"Итерация", it.index);

        EndClip();
    }
}

void Renderer::PrintCords(double a, bool left) {
    POINT textPos = m_coord.WorldToScreen(a, 0);

    std::wstring text = std::to_wstring(a);

    text.erase(text.find_last_not_of(L'0') + 1);
    if (text.back() == L'.')
        text.pop_back();
    int shift;
    if (left) shift = -1 * ((int)text.length() * 8);
    else shift = 3;

    TextOutW(m_hdc, textPos.x + shift, textPos.y - 18, text.c_str(), (int)text.length());
}

void Renderer::DrawAxes(RECT rc, RECT plot)
{
	SetPen(RGB(0, 0, 0), 2);

	POINT center = m_coord.WorldToScreen(0, 0);

	BeginClip(plot);

    MoveToEx(m_hdc, plot.left, center.y, nullptr);
    LineTo(m_hdc, plot.right, center.y);

    MoveToEx(m_hdc, center.x, plot.bottom, nullptr);
    LineTo(m_hdc, center.x, plot.top);

    SetPen(RGB(0, 0, 0), 1);
	EndClip();
}

void Renderer::DrawText(RECT rc)
{

}

void Renderer::DrawLine(double x1, double y1, double x2, double y2) {

    POINT p1 = m_coord.WorldToScreen(x1, y1);
    POINT p2 = m_coord.WorldToScreen(x2, y2);

	MoveToEx(m_hdc, p1.x, p1.y, nullptr);
	LineTo(m_hdc, p2.x, p2.y);
}

void Renderer::DrawGrid(RECT plot)
{
	int scale = m_coord.GetScale() / 5;
	double scaleCoef = 1.0;
	for (int i = 0; scaleCoef <= scale; ++i) {
		scaleCoef *= 2.0;
	}
    double step = 8 / scaleCoef;
    double bigStep = 40 / scaleCoef;

	int left = m_coord.ScreenToWorld(plot.left, plot.top).x - 1;
	int right = m_coord.ScreenToWorld(plot.right, plot.bottom).x + 1;
    int top = m_coord.ScreenToWorld(plot.left, plot.top).y + 1;
	int bottom = m_coord.ScreenToWorld(plot.right, plot.bottom).y - 1;


    BeginClip(plot);
    SetPen(RGB(200, 200, 200), 1);
    for (double x = 0; x <= right; x += step)
    {
        POINT p1 = m_coord.WorldToScreen(x, bottom);
        POINT p2 = m_coord.WorldToScreen(x, top);

        MoveToEx(m_hdc, p1.x, p1.y, nullptr);
        if (std::fmod(x, bigStep) == 0) {
            SetPen(RGB(150, 150, 150), 2);
            if (std::fabs(std::fmod(x, bigStep)) < 1e-9)
            {
                POINT textPos = m_coord.WorldToScreen(x, 0);

                std::wstring text = std::to_wstring(x);

                text.erase(text.find_last_not_of(L'0') + 1);
                if (text.back() == L'.')
                    text.pop_back();

                TextOutW(m_hdc, textPos.x + 3, textPos.y + 3, text.c_str(), (int)text.length());
            }
        }
        LineTo(m_hdc, p2.x, p2.y);
        SetPen(RGB(200, 200, 200), 1);
    }

    for (double x = 0; x >= left; x -= step)
    {
        POINT p1 = m_coord.WorldToScreen(x, bottom);
        POINT p2 = m_coord.WorldToScreen(x, top);

        MoveToEx(m_hdc, p1.x, p1.y, nullptr);
        if (std::fmod(x, bigStep) == 0) {
            SetPen(RGB(150, 150, 150), 2);
            if ((std::fabs(std::fmod(x, bigStep)) < 1e-9) && (x != 0))
            {
                POINT textPos = m_coord.WorldToScreen(x, 0);

                std::wstring text = std::to_wstring(x);

                // убираем лишние нули
                text.erase(text.find_last_not_of(L'0') + 1);
                if (text.back() == L'.')
                    text.pop_back();

                TextOutW(m_hdc, textPos.x + 3, textPos.y + 3, text.c_str(), (int)text.length());
            }
        }
        LineTo(m_hdc, p2.x, p2.y);
        SetPen(RGB(200, 200, 200), 1);
    }

    for (double y = 0; y <= top; y += step)
    {
        POINT p1 = m_coord.WorldToScreen(left, y);
        POINT p2 = m_coord.WorldToScreen(right, y);

        MoveToEx(m_hdc, p1.x, p1.y, nullptr);
        if (std::fmod(y, bigStep) == 0) {
            SetPen(RGB(150, 150, 150), 2);
            if ((std::fabs(std::fmod(y, bigStep)) < 1e-9) && (y != 0))
            {
                POINT textPos = m_coord.WorldToScreen(0, y);

                std::wstring text = std::to_wstring(y);

                text.erase(text.find_last_not_of(L'0') + 1);
                if (text.back() == L'.')
                    text.pop_back();

                TextOutW(m_hdc, textPos.x + 5, textPos.y - 15, text.c_str(), (int)text.length());
            }
        }
        LineTo(m_hdc, p2.x, p2.y);
        SetPen(RGB(200, 200, 200), 1);
    }

    for (double y = 0; y >= bottom; y -= step)
    {
        POINT p1 = m_coord.WorldToScreen(left, y);
        POINT p2 = m_coord.WorldToScreen(right, y);

        MoveToEx(m_hdc, p1.x, p1.y, nullptr);
        if (std::fmod(y, bigStep) == 0) {
            SetPen(RGB(150, 150, 150), 2);
            if ((std::fabs(std::fmod(y, bigStep)) < 1e-9) && (y != 0))
            {
                POINT textPos = m_coord.WorldToScreen(0, y);

                std::wstring text = std::to_wstring(y);

                text.erase(text.find_last_not_of(L'0') + 1);
                if (text.back() == L'.')
                    text.pop_back();

                TextOutW(m_hdc, textPos.x + 5, textPos.y - 15, text.c_str(), (int)text.length());
            }
        }
        LineTo(m_hdc, p2.x, p2.y);
        SetPen(RGB(200, 200, 200), 1);
    }

    SetPen(RGB(0, 0, 0), 1);
    EndClip();
}

void Renderer::DrawInterface(RECT plot, RECT control, RECT status) {

    DrawFrame(plot);
	SetBrush(RGB(240, 240, 240));
    DrawFrame(control);

    DrawFrame(status);
    SetBrush(RGB(255, 255, 255));
}

void Renderer::DrawGraphInterface(RECT plot) {

    DrawFrame(plot);
}

void Renderer::DrawFrame(const RECT& rect) {
	Rectangle(m_hdc, rect.left, rect.top, rect.right, rect.bottom);
}


// Перо и кисть для рисования


void Renderer::SetPen(COLORREF color, int width)
{
    if (m_pen != nullptr)
    {
        SelectObject(m_hdc, m_oldPen);
        DeleteObject(m_pen);
    }

    m_pen = CreatePen(PS_SOLID, width, color);
    m_oldPen = (HPEN)SelectObject(m_hdc, m_pen);
}


void Renderer::ResetPen()
{
    if (m_pen != nullptr)
    {
        SelectObject(m_hdc, m_oldPen);
        DeleteObject(m_pen);
        m_pen = nullptr;
        m_oldPen = nullptr;
    }
}

void Renderer::SetBrush(COLORREF color)
{
    if (m_brush != nullptr)
    {
        SelectObject(m_hdc, m_oldBrush);
        DeleteObject(m_brush);
    }
    m_brush = CreateSolidBrush(color);
    SelectObject(m_hdc, m_brush);
}

void Renderer::ResetBrush()
{
	if (m_brush != nullptr)
	{
		SelectObject(m_hdc, m_oldBrush);
		DeleteObject(m_brush);
		m_brush = nullptr;
		m_oldBrush = nullptr;
	}
}


//Обрезка области вывода графика

void Renderer::BeginClip(const RECT& plot)
{
	SaveDC(m_hdc);

	IntersectClipRect(
		m_hdc,
		plot.left,
		plot.top,
		plot.right,
		plot.bottom);
}

void Renderer::EndClip()
{
	RestoreDC(m_hdc, -1);
}