#pragma once

#include <Windows.h>
#include <windowsx.h>

#include "Layout.h"
#include "Controls.h"
#include "Renderer.h"


class Window
{
public:

    Window();

    bool Create(
        HINSTANCE hInstance,
        int nCmdShow);

    int MessageLoop();

private:

	bool m_drag = false;
	POINT m_lastMousePos;

    HWND m_hwnd{};

    Layout m_layout;

    Controls m_controls;

	CoordinateSystem m_coord;

    double a = 0;

    double b = 3;

    double e = 0.001;

    int iteration = 0;

    bool painted = false;

    static LRESULT CALLBACK WindowProc(
        HWND hwnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam);


    LRESULT HandleMessage(
        UINT msg,
        WPARAM wParam,
        LPARAM lParam);
};