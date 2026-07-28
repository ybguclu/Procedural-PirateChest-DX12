#pragma once
#include "MeshBuilder.h"
#include <DirectXMath.h>
#include <vector>

namespace PirateEngine::Objects
{
    enum class ChestState
    {
        Closed,
        Opening,
        Open,
        Closing
    };

    // GPU Instancing için Çivi Veri Yapısı
    struct NailInstanceData
    {
        DirectX::XMFLOAT4X4 WorldMatrix;
        uint32_t MaterialID;
    };

    class PirateChest
    {
    public:
        PirateChest();
        void Initialize();
        void Update(float deltaTime);

        void ToggleOpen();

        [[nodiscard]] const Graphics::MeshData& GetBodyMesh() const { return m_bodyMesh; }
        [[nodiscard]] const Graphics::MeshData& GetLidMesh() const { return m_lidMesh; }
        [[nodiscard]] DirectX::XMMATRIX GetLidWorldMatrix() const;
        [[nodiscard]] const std::vector<NailInstanceData>& GetNailInstances() const { return m_nailInstances; }

    private:
        Graphics::MeshData m_bodyMesh;
        Graphics::MeshData m_lidMesh;
        std::vector<NailInstanceData> m_nailInstances;

        ChestState m_state = ChestState::Closed;
        float m_currentAngle = 0.0f;
        const float m_maxAngle = DirectX::XM_PIDIV2 * 0.75f;
        const float m_animationSpeed = 2.0f;
        DirectX::XMFLOAT3 m_hingePivot = { 0.0f, 1.0f, 0.8f };
    };
}