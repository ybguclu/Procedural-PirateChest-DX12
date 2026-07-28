#include "Window.h"

namespace PirateEngine::Core
{
    Window::Window(uint32_t width, uint32_t height, const wchar_t* title)
        : m_width(width), m_height(height)
    {
        HINSTANCE hInstance = GetModuleHandle(nullptr);

        WNDCLASSEX wc = { 0 };
        wc.cbSize = sizeof(WNDCLASSEX);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = HandleMsgSetup;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = L"PirateEngineWindowClass";

        RegisterClassEx(&wc);

        RECT wr = { 0, 0, static_cast<LONG>(width), static_cast<LONG>(height) };
        AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);

        m_hwnd = CreateWindowEx(
            0, wc.lpszClassName, title,
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT,
            wr.right - wr.left, wr.bottom - wr.top,
            nullptr, nullptr, hInstance, this
        );

        ShowWindow(m_hwnd, SW_SHOW);
    }

    Window::~Window()
    {
        if (m_hwnd) DestroyWindow(m_hwnd);
    }

    bool Window::ProcessMessages()
    {
        s_mouseDeltaX = 0;
        s_mouseDeltaY = 0;

        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT) return false;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        return true;
    }

    bool Window::IsKeyPressed(int key) { return s_keys[key]; }
    bool Window::IsRightMouseButtonDown() { return s_rightMouseDown; }
    void Window::GetMouseDelta(int& dx, int& dy) { dx = s_mouseDeltaX; dy = s_mouseDeltaY; }

    LRESULT CALLBACK Window::HandleMsgSetup(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        if (msg == WM_NCCREATE)
        {
            const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
            Window* const pWnd = static_cast<Window*>(pCreate->lpCreateParams);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));
            SetWindowLongPtr(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::HandleMsgThunk));
            return pWnd->HandleMsg(hwnd, msg, wParam, lParam);
        }
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    LRESULT CALLBACK Window::HandleMsgThunk(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        Window* const pWnd = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        return pWnd->HandleMsg(hwnd, msg, wParam, lParam);
    }

    LRESULT Window::HandleMsg(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        switch (msg)
        {
        case WM_CLOSE:
            PostQuitMessage(0);
            return 0;
        case WM_KEYDOWN:
            s_keys[wParam] = true;
            return 0;
        case WM_KEYUP:
            s_keys[wParam] = false;
            return 0;
        case WM_RBUTTONDOWN:
            s_rightMouseDown = true;
            s_lastMouseX = LOWORD(lParam);
            s_lastMouseY = HIWORD(lParam);
            return 0;
        case WM_RBUTTONUP:
            s_rightMouseDown = false;
            return 0;
        case WM_MOUSEMOVE:
            if (s_rightMouseDown)
            {
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                s_mouseDeltaX = x - s_lastMouseX;
                s_mouseDeltaY = y - s_lastMouseY;
                s_lastMouseX = x;
                s_lastMouseY = y;
            }
            return 0;
        }
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}