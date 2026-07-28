#include <windows.h>
#include <chrono>
#include "Window.h"
#include "DeviceResources.h"
#include "Renderer.h"
#include "PirateChest.h"
#include "Camera.h"

#pragma comment(linker, "/subsystem:windows /ENTRY:wWinMainCRTStartup")

using namespace PirateEngine::Core;
using namespace PirateEngine::Objects;
using namespace PirateEngine::Graphics;

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PWSTR pCmdLine, _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(pCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    const uint32_t width = 1280;
    const uint32_t height = 720;

    // 1. Pencere ve DX12 Cihazı
    Window window(width, height, L"DirectX 12 - Prosedürel Korsan Sandığı");
    DeviceResources deviceResources(window.GetHWND(), width, height);

    // 2. Sandık, Kamera ve Renderer
    PirateChest chest;
    chest.Initialize();

    Camera camera;
    camera.SetLens(DirectX::XM_PIDIV4, static_cast<float>(width) / height, 0.1f, 1000.0f);

    Renderer renderer;
    renderer.Initialize(&deviceResources, chest);

    auto lastTime = std::chrono::high_resolution_clock::now();
    bool spaceKeyWasPressed = false;

    // 3. Ana Döngü
    while (window.ProcessMessages())
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        float deltaTime = std::chrono::duration<float, std::milli>(currentTime - lastTime).count() / 1000.0f;
        lastTime = currentTime;

        // --- GİRDİ KONTROLLERİ ---

        // A. Space ile Kapak Açma/Kapama
        bool spaceIsDown = Window::IsKeyPressed(VK_SPACE);
        if (spaceIsDown && !spaceKeyWasPressed)
        {
            chest.ToggleOpen();
        }
        spaceKeyWasPressed = spaceIsDown;

        // B. Yön Tuşları ile Sandığın Etrafında Dönme
        const float rotateSpeed = 2.0f * deltaTime;
        if (Window::IsKeyPressed(VK_LEFT))  camera.RotateYaw(-rotateSpeed);
        if (Window::IsKeyPressed(VK_RIGHT)) camera.RotateYaw(rotateSpeed);
        if (Window::IsKeyPressed(VK_UP))    camera.RotatePitch(rotateSpeed);
        if (Window::IsKeyPressed(VK_DOWN))  camera.RotatePitch(-rotateSpeed);

        // C. W / S Tuşları ile Yakınlaşma / Uzaklaşma (Zoom)
        const float zoomSpeed = 4.0f * deltaTime;
        if (Window::IsKeyPressed('W')) camera.Zoom(-zoomSpeed);
        if (Window::IsKeyPressed('S')) camera.Zoom(zoomSpeed);

        // --- GÜNCELLEME ---
        chest.Update(deltaTime);
        camera.UpdateViewMatrix();

        // --- RENDER DÖNGÜSÜ ---
        deviceResources.PrepareFrame();
        renderer.RenderFrame(&deviceResources, chest, camera);
        deviceResources.Present();
    }

    return 0;
}