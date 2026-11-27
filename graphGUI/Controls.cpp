#include "Controls.h"

void Controls::Create(HWND hwnd)
{
    m_groupParameters = CreateWindowW(L"BUTTON", L"Параметры", WS_CHILD | WS_VISIBLE | BS_GROUPBOX, 0, 0, 0, 0, hwnd, nullptr, nullptr, nullptr);

    m_labelA = CreateWindowW(L"STATIC", L"A:", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, nullptr, nullptr, nullptr);

    m_editA = CreateWindowW(L"EDIT", L"0", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 0, 0, 0, 0, hwnd, (HMENU)ID_EDIT_A, nullptr, nullptr);

    m_labelB = CreateWindowW(L"STATIC", L"B:", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, nullptr, nullptr, nullptr);

    m_editB = CreateWindowW(L"EDIT", L"3", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 0, 0, 0, 0, hwnd, (HMENU)ID_EDIT_B, nullptr, nullptr);

    m_labelEps = CreateWindowW(L"STATIC", L"Точность:", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, nullptr, nullptr, nullptr);

    m_editEps = CreateWindowW(L"EDIT", L"0.001", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 0, 0, 0, 0, hwnd, (HMENU)ID_EDIT_EPS, nullptr, nullptr);

    m_buttonRun = CreateWindowW(L"BUTTON", L"Начать", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)ID_BUTTON_RUN, nullptr, nullptr);

    m_buttonNext = CreateWindowW( L"BUTTON", L"Следующий шаг", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)ID_BUTTON_NEXT, nullptr, nullptr);

    m_buttonSkip = CreateWindowW(L"BUTTON", L"Пропустить", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)ID_BUTTON_SKIP, nullptr, nullptr);

    m_buttonCancel = CreateWindowW(L"BUTTON", L"Отмена", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)ID_BUTTON_CANCEL, nullptr, nullptr);

    SetIdleState();
}

void Controls::Resize(const RECT& panel)
{
    const int margin = 15;
    const int labelWidth = 70;
    const int editWidth = 150;
    const int buttonWidth = 180;
    const int h = 24;

    int y = panel.top + 25;

    MoveWindow(
        m_groupParameters,
        panel.left + 5,
        panel.top + 5,
        panel.right - panel.left - 10,
        285,
        TRUE);

    MoveWindow(m_labelA,
        panel.left + margin,
        y,
        labelWidth,
        h,
        TRUE);

    MoveWindow(m_editA,
        panel.left + 100,
        y,
        editWidth,
        h,
        TRUE);

    y += 35;

    MoveWindow(m_labelB,
        panel.left + margin,
        y,
        labelWidth,
        h,
        TRUE);

    MoveWindow(m_editB,
        panel.left + 100,
        y,
        editWidth,
        h,
        TRUE);

    y += 35;

    MoveWindow(m_labelEps,
        panel.left + margin,
        y,
        labelWidth,
        h,
        TRUE);

    MoveWindow(m_editEps,
        panel.left + 100,
        y,
        editWidth,
        h,
        TRUE);

    y += 40;

    MoveWindow(
        m_buttonRun,
        panel.left + 50,
        y,
        buttonWidth,
        28,
        TRUE);

    y += 38;

    MoveWindow(
        m_buttonNext,
        panel.left + 50,
        y,
        buttonWidth,
        28,
        TRUE);

    y += 38;

    MoveWindow(
        m_buttonSkip,
        panel.left + 50,
        y,
        buttonWidth,
        28,
        TRUE);

    y += 38;

    MoveWindow(
        m_buttonCancel,
        panel.left + 50,
        y,
        buttonWidth,
        28,
        TRUE);
}

double Controls::GetA() const
{
    wchar_t buffer[64];

    GetWindowTextW(
        m_editA,
        buffer,
        64);

    return std::stod(buffer);
}

double Controls::GetB() const
{
    wchar_t buffer[64];

    GetWindowTextW(
        m_editB,
        buffer,
        64);

    return std::stod(buffer);
}

double Controls::GetEpsilon() const
{
    wchar_t buffer[64];

    GetWindowTextW(
        m_editEps,
        buffer,
        64);

    return std::stod(buffer);
}

void Controls::SetIdleState()
{
    EnableWindow(m_buttonRun, TRUE);

    EnableWindow(m_buttonNext, FALSE);
    EnableWindow(m_buttonSkip, FALSE);
    EnableWindow(m_buttonCancel, FALSE);
}

void Controls::SetRunningState()
{
    EnableWindow(m_buttonRun, FALSE);

    EnableWindow(m_buttonNext, TRUE);
    EnableWindow(m_buttonSkip, TRUE);
    EnableWindow(m_buttonCancel, TRUE);
}

void Controls::SetCompleteState()
{
    EnableWindow(m_buttonRun, FALSE);

    EnableWindow(m_buttonNext, FALSE);
    EnableWindow(m_buttonSkip, FALSE);
    EnableWindow(m_buttonCancel, TRUE);
}