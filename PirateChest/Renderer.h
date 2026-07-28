#pragma once
#include <d3d12.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include "DeviceResources.h"
#include "PirateChest.h"
#include "Camera.h"

namespace PirateEngine::Graphics
{
    // Constant Buffer Yapıları (16-Byte Aligned)
    struct alignas(16) ObjectCB
    {
        DirectX::XMFLOAT4X4 WorldMatrix;
        DirectX::XMFLOAT4X4 NormalMatrix;
        uint32_t MaterialID;
        float Padding[3];
    };

    struct alignas(16) FrameCB
    {
        DirectX::XMFLOAT4X4 ViewMatrix;
        DirectX::XMFLOAT4X4 ProjMatrix;
        DirectX::XMFLOAT3 EyePosition;
        float Time;
    };

    class Renderer
    {
    public:
        Renderer() = default;
        ~Renderer() = default;

        void Initialize(DeviceResources* resources, const Objects::PirateChest& chest);
        void RenderFrame(DeviceResources* resources, const Objects::PirateChest& chest, const Camera& camera);

    private:
        Microsoft::WRL::ComPtr<ID3D12RootSignature> m_rootSignature;
        Microsoft::WRL::ComPtr<ID3D12PipelineState> m_pso;

        // RTV ve DSV Descriptor Heap'leri
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_dsvHeap;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_renderTargets[3];
        Microsoft::WRL::ComPtr<ID3D12Resource> m_depthBuffer;

        // Mesh Buffer'ları
        Microsoft::WRL::ComPtr<ID3D12Resource> m_bodyVB;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_bodyIB;
        D3D12_VERTEX_BUFFER_VIEW m_bodyVBView{};
        D3D12_INDEX_BUFFER_VIEW  m_bodyIBView{};
        UINT m_bodyIndexCount = 0;

        Microsoft::WRL::ComPtr<ID3D12Resource> m_lidVB;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_lidIB;
        D3D12_VERTEX_BUFFER_VIEW m_lidVBView{};
        D3D12_INDEX_BUFFER_VIEW  m_lidIBView{};
        UINT m_lidIndexCount = 0;

        // Constant Buffer'lar
        Microsoft::WRL::ComPtr<ID3D12Resource> m_objectCB;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_frameCB;
        ObjectCB* m_pObjectCBData = nullptr;
        FrameCB* m_pFrameCBData = nullptr;

        UINT m_rtvDescriptorSize = 0;
    };
}