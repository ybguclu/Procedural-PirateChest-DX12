#include "Renderer.h"
#include <d3dcompiler.h>

#pragma comment(lib, "d3dcompiler.lib")

using namespace DirectX;
using namespace Microsoft::WRL;

namespace PirateEngine::Graphics
{
    static ComPtr<ID3D12Resource> CreateUploadBuffer(ID3D12Device* device, const void* data, UINT64 size)
    {
        ComPtr<ID3D12Resource> buffer;
        D3D12_HEAP_PROPERTIES heapProps = { D3D12_HEAP_TYPE_UPLOAD, D3D12_CPU_PAGE_PROPERTY_UNKNOWN, D3D12_MEMORY_POOL_UNKNOWN, 0, 0 };
        D3D12_RESOURCE_DESC desc = {};
        desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        desc.Width = size;
        desc.Height = 1;
        desc.DepthOrArraySize = 1;
        desc.MipLevels = 1;
        desc.SampleDesc.Count = 1;
        desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

        device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&buffer));

        if (data && buffer)
        {
            void* pData = nullptr;
            buffer->Map(0, nullptr, &pData);
            memcpy(pData, data, size);
            buffer->Unmap(0, nullptr);
        }

        return buffer;
    }

    void Renderer::Initialize(DeviceResources* resources, const Objects::PirateChest& chest)
    {
        ID3D12Device* device = resources->GetDevice();

        ComPtr<ID3DBlob> vsBlob, psBlob, errorBlob;
        D3DCompileFromFile(L"VertexShader.hlsl", nullptr, nullptr, "VSMain", "vs_5_0", D3DCOMPILE_DEBUG, 0, &vsBlob, &errorBlob);
        D3DCompileFromFile(L"PixelShader.hlsl", nullptr, nullptr, "PSMain", "ps_5_0", D3DCOMPILE_DEBUG, 0, &psBlob, &errorBlob);

        D3D12_ROOT_PARAMETER rootParams[2] = {};
        rootParams[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
        rootParams[0].Descriptor.ShaderRegister = 0;
        rootParams[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

        rootParams[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
        rootParams[1].Descriptor.ShaderRegister = 1;
        rootParams[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

        D3D12_ROOT_SIGNATURE_DESC rootSigDesc = {};
        rootSigDesc.NumParameters = 2;
        rootSigDesc.pParameters = rootParams;
        rootSigDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

        ComPtr<ID3DBlob> serializedRootSig;
        D3D12SerializeRootSignature(&rootSigDesc, D3D_ROOT_SIGNATURE_VERSION_1, &serializedRootSig, nullptr);
        device->CreateRootSignature(0, serializedRootSig->GetBufferPointer(), serializedRootSig->GetBufferSize(), IID_PPV_ARGS(&m_rootSignature));

        D3D12_INPUT_ELEMENT_DESC inputLayout[] = {
            { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
            { "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
            { "TANGENT",  0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 24, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
            { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 40, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
            { "MATERIAL_ID", 0, DXGI_FORMAT_R32_UINT, 0, 48, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
        };

        D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
        psoDesc.InputLayout = { inputLayout, _countof(inputLayout) };
        psoDesc.pRootSignature = m_rootSignature.Get();
        psoDesc.VS = { vsBlob->GetBufferPointer(), vsBlob->GetBufferSize() };
        psoDesc.PS = { psBlob->GetBufferPointer(), psBlob->GetBufferSize() };
        psoDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
        psoDesc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK; // Arka Yüzleri Ayıkla

        // DERİNLİK TESTİ AYARLARI (Z-Buffer)
        psoDesc.DepthStencilState.DepthEnable = TRUE;
        psoDesc.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
        psoDesc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
        psoDesc.DSVFormat = DXGI_FORMAT_D24_UNORM_S8_UINT; // Depth Formatı

        psoDesc.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
        psoDesc.SampleMask = UINT_MAX;
        psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        psoDesc.NumRenderTargets = 1;
        psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
        psoDesc.SampleDesc.Count = 1;

        device->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&m_pso));

        device->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&m_pso));

        // 1. Alt Gövde Mesh
        const auto& bodyMesh = chest.GetBodyMesh();
        m_bodyIndexCount = static_cast<UINT>(bodyMesh.Indices.size());
        m_bodyVB = CreateUploadBuffer(device, bodyMesh.Vertices.data(), bodyMesh.Vertices.size() * sizeof(Vertex));
        m_bodyIB = CreateUploadBuffer(device, bodyMesh.Indices.data(), bodyMesh.Indices.size() * sizeof(uint32_t));

        m_bodyVBView.BufferLocation = m_bodyVB->GetGPUVirtualAddress();
        m_bodyVBView.SizeInBytes = static_cast<UINT>(bodyMesh.Vertices.size() * sizeof(Vertex));
        m_bodyVBView.StrideInBytes = sizeof(Vertex);

        m_bodyIBView.BufferLocation = m_bodyIB->GetGPUVirtualAddress();
        m_bodyIBView.SizeInBytes = static_cast<UINT>(bodyMesh.Indices.size() * sizeof(uint32_t));
        m_bodyIBView.Format = DXGI_FORMAT_R32_UINT;

        // 2. Üst Kapak Mesh
        const auto& lidMesh = chest.GetLidMesh();
        m_lidIndexCount = static_cast<UINT>(lidMesh.Indices.size());
        m_lidVB = CreateUploadBuffer(device, lidMesh.Vertices.data(), lidMesh.Vertices.size() * sizeof(Vertex));
        m_lidIB = CreateUploadBuffer(device, lidMesh.Indices.data(), lidMesh.Indices.size() * sizeof(uint32_t));

        m_lidVBView.BufferLocation = m_lidVB->GetGPUVirtualAddress();
        m_lidVBView.SizeInBytes = static_cast<UINT>(lidMesh.Vertices.size() * sizeof(Vertex));
        m_lidVBView.StrideInBytes = sizeof(Vertex);

        m_lidIBView.BufferLocation = m_lidIB->GetGPUVirtualAddress();
        m_lidIBView.SizeInBytes = static_cast<UINT>(lidMesh.Indices.size() * sizeof(uint32_t));
        m_lidIBView.Format = DXGI_FORMAT_R32_UINT;

        // Constant Buffer'lar
        m_objectCB = CreateUploadBuffer(device, nullptr, sizeof(ObjectCB));
        m_objectCB->Map(0, nullptr, reinterpret_cast<void**>(&m_pObjectCBData));

        m_frameCB = CreateUploadBuffer(device, nullptr, sizeof(FrameCB));
        m_frameCB->Map(0, nullptr, reinterpret_cast<void**>(&m_pFrameCBData));
    }

    void Renderer::RenderFrame(DeviceResources* resources, const Objects::PirateChest& chest, const Camera& camera)
    {
        ID3D12GraphicsCommandList* cmdList = resources->GetCommandList();
        if (!cmdList || !m_pso) return;

        // Frame Constant Buffer (Kamera Matrisleri)
        XMStoreFloat4x4(&m_pFrameCBData->ViewMatrix, camera.GetView());
        XMStoreFloat4x4(&m_pFrameCBData->ProjMatrix, camera.GetProj());
        m_pFrameCBData->EyePosition = camera.GetPosition();

        cmdList->SetGraphicsRootSignature(m_rootSignature.Get());
        cmdList->SetPipelineState(m_pso.Get());

        cmdList->SetGraphicsRootConstantBufferView(0, m_objectCB->GetGPUVirtualAddress());
        cmdList->SetGraphicsRootConstantBufferView(1, m_frameCB->GetGPUVirtualAddress());

        cmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        // A. Alt Gövde Çizimi
        XMStoreFloat4x4(&m_pObjectCBData->WorldMatrix, XMMatrixIdentity());
        m_pObjectCBData->MaterialID = 0;

        cmdList->IASetVertexBuffers(0, 1, &m_bodyVBView);
        cmdList->IASetIndexBuffer(&m_bodyIBView);
        cmdList->DrawIndexedInstanced(m_bodyIndexCount, 1, 0, 0, 0);

        // B. Üst Kapak Çizimi (Menteşe Dönüşü İle)
        XMMATRIX lidWorld = chest.GetLidWorldMatrix();
        XMStoreFloat4x4(&m_pObjectCBData->WorldMatrix, lidWorld);

        cmdList->IASetVertexBuffers(0, 1, &m_lidVBView);
        cmdList->IASetIndexBuffer(&m_lidIBView);
        cmdList->DrawIndexedInstanced(m_lidIndexCount, 1, 0, 0, 0);
    }
}