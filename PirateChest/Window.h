#pragma once
#include <windows.h>
#include <cstdint>

namespace PirateEngine::Core
{
    class Window
    {
    public:
        Window(uint32_t width, uint32_t height, const wchar_t* title);
        ~Window();

        bool ProcessMessages();
        [[nodiscard]] HWND GetHWND() const { return m_hwnd; }
        [[nodiscard]] uint32_t GetWidth() const { return m_width; }
        [[nodiscard]] uint32_t GetHeight() const { return m_height; }

        // Girdi Kontrolleri
        static bool IsKeyPressed(int key);
        static bool IsRightMouseButtonDown();
        static void GetMouseDelta(int& dx, int& dy);

    private:
        static LRESULT CALLBACK HandleMsgSetup(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        static LRESULT CALLBACK HandleMsgThunk(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMsg(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

        HWND m_hwnd = nullptr;
        uint32_t m_width;
        uint32_t m_height;

        static inline bool s_keys[256] = { false };
        static inline bool s_rightMouseDown = false;
        static inline int s_lastMouseX = 0;
        static inline int s_lastMouseY = 0;
        static inline int s_mouseDeltaX = 0;
        static inline int s_mouseDeltaY = 0;
    };
}