#pragma once
#include <d3d12.h> 
#include <DirectXMath.h>
#include <vector>
#include <cstdint>

namespace PirateEngine::Graphics
{
    // DirectX 12 Vertex Yapısı (16-Byte Aligned)
    struct Vertex
    {
        DirectX::XMFLOAT3 Position;
        DirectX::XMFLOAT3 Normal;
        DirectX::XMFLOAT4 Tangent;
        DirectX::XMFLOAT2 TexCoord;
        uint32_t MaterialID;
    };

    // Sub-mesh verilerini birleştirmek için yapı
    struct MeshData
    {
        std::vector<Vertex> Vertices;
        std::vector<uint32_t> Indices;

        void Clear()
        {
            Vertices.clear();
            Indices.clear();
        }
    };

    class MeshBuilder
    {
    public:
        [[nodiscard]] static MeshData CreateBox(float width, float height, float depth, uint32_t materialID = 0);
        [[nodiscard]] static MeshData CreateCylinder(float bottomRadius, float topRadius, float height, uint32_t sliceCount, uint32_t stackCount, uint32_t materialID = 0);
        [[nodiscard]] static MeshData CreateHalfCylinder(float radius, float height, uint32_t sliceCount, uint32_t materialID = 0);
        [[nodiscard]] static MeshData CreateSphere(float radius, uint32_t sliceCount, uint32_t stackCount, uint32_t materialID = 0);
        [[nodiscard]] static MeshData CreatePlane(float width, float depth, uint32_t gridX, uint32_t gridZ, uint32_t materialID = 0);

        static void MergeMeshes(MeshData& target, const MeshData& source, const DirectX::XMMATRIX& transform);
        static void CalculateTangents(MeshData& mesh);
    };
}