#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <cstdint>

namespace PirateEngine::Graphics
{
    class DeviceResources
    {
    public:
        DeviceResources(HWND hwnd, uint32_t width, uint32_t height);
        ~DeviceResources();

        void PrepareFrame();
        void Present();
        void FlushCommandQueue();

        [[nodiscard]] ID3D12Device* GetDevice() const { return m_device.Get(); }
        [[nodiscard]] ID3D12GraphicsCommandList* GetCommandList() const { return m_commandList.Get(); }

    private:
        static const UINT FrameCount = 3;

        Microsoft::WRL::ComPtr<ID3D12Device> m_device;
        Microsoft::WRL::ComPtr<IDXGISwapChain3> m_swapChain;
        Microsoft::WRL::ComPtr<ID3D12CommandQueue> m_commandQueue;
        Microsoft::WRL::ComPtr<ID3D12CommandAllocator> m_commandAllocator[FrameCount];
        Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> m_commandList;

        // Render Target & Depth Stencil Buffer'ları
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_dsvHeap;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_renderTargets[FrameCount];
        Microsoft::WRL::ComPtr<ID3D12Resource> m_depthBuffer;

        UINT m_rtvDescriptorSize = 0;

        Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;
        UINT64 m_fenceValues[FrameCount] = { 0 };
        HANDLE m_fenceEvent = nullptr;

        UINT m_frameIndex = 0;
        uint32_t m_width;
        uint32_t m_height;
    };
}