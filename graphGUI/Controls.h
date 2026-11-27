#pragma once

#include <Windows.h>
#include <string>

#include "ControlIDs.h"

class Controls
{
public:

    void Create(HWND hwnd);

    void Resize(const RECT& panel);

    double GetA() const;
    double GetB() const;
    double GetEpsilon() const;

    void SetIdleState();
    void SetRunningState();
    void SetCompleteState();

private:

    HWND m_groupParameters{};

    HWND m_labelA{};
    HWND m_labelB{};
    HWND m_labelEps{};

    HWND m_editA{};
    HWND m_editB{};
    HWND m_editEps{};

    HWND m_buttonRun{};
    HWND m_buttonNext{};
    HWND m_buttonSkip{};
    HWND m_buttonCancel{};
};