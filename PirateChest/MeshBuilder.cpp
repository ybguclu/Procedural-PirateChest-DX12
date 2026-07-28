#include "MeshBuilder.h"

using namespace DirectX;

namespace PirateEngine::Graphics
{
    MeshData MeshBuilder::CreateBox(float width, float height, float depth, uint32_t materialID)
    {
        MeshData mesh;
        float w2 = width * 0.5f;
        float h2 = height * 0.5f;
        float d2 = depth * 0.5f;

        Vertex v[24] = {
            // Ön Yüz
            { XMFLOAT3(-w2, -h2, -d2), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 1.0f), materialID },
            { XMFLOAT3(-w2,  h2, -d2), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 0.0f), materialID },
            { XMFLOAT3(w2,  h2, -d2), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 0.0f), materialID },
            { XMFLOAT3(w2, -h2, -d2), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 1.0f), materialID },

            // Arka Yüz
            { XMFLOAT3(w2, -h2,  d2), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT4(-1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 1.0f), materialID },
            { XMFLOAT3(w2,  h2,  d2), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT4(-1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 0.0f), materialID },
            { XMFLOAT3(-w2,  h2,  d2), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT4(-1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 0.0f), materialID },
            { XMFLOAT3(-w2, -h2,  d2), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT4(-1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 1.0f), materialID },

            // Üst Yüz
            { XMFLOAT3(-w2,  h2, -d2), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 1.0f), materialID },
            { XMFLOAT3(-w2,  h2,  d2), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 0.0f), materialID },
            { XMFLOAT3(w2,  h2,  d2), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 0.0f), materialID },
            { XMFLOAT3(w2,  h2, -d2), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 1.0f), materialID },

            // Alt Yüz
            { XMFLOAT3(-w2, -h2,  d2), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 1.0f), materialID },
            { XMFLOAT3(-w2, -h2, -d2), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 0.0f), materialID },
            { XMFLOAT3(w2, -h2, -d2), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 0.0f), materialID },
            { XMFLOAT3(w2, -h2,  d2), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 1.0f), materialID },

            // Sol Yüz
            { XMFLOAT3(-w2, -h2,  d2), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, -1.0f, 1.0f), XMFLOAT2(0.0f, 1.0f), materialID },
            { XMFLOAT3(-w2,  h2,  d2), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, -1.0f, 1.0f), XMFLOAT2(0.0f, 0.0f), materialID },
            { XMFLOAT3(-w2,  h2, -d2), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, -1.0f, 1.0f), XMFLOAT2(1.0f, 0.0f), materialID },
            { XMFLOAT3(-w2, -h2, -d2), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, -1.0f, 1.0f), XMFLOAT2(1.0f, 1.0f), materialID },

            // Sağ Yüz
            { XMFLOAT3(w2, -h2, -d2), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f), XMFLOAT2(0.0f, 1.0f), materialID },
            { XMFLOAT3(w2,  h2, -d2), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f), XMFLOAT2(0.0f, 0.0f), materialID },
            { XMFLOAT3(w2,  h2,  d2), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f), XMFLOAT2(1.0f, 0.0f), materialID },
            { XMFLOAT3(w2, -h2,  d2), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f), XMFLOAT2(1.0f, 1.0f), materialID }
        };

        mesh.Vertices.assign(v, v + 24);

        uint32_t indices[36] = {
            0, 1, 2, 0, 2, 3,
            4, 5, 6, 4, 6, 7,
            8, 9, 10, 8, 10, 11,
            12, 13, 14, 12, 14, 15,
            16, 17, 18, 16, 18, 19,
            20, 21, 22, 20, 22, 23
        };

        mesh.Indices.assign(indices, indices + 36);
        return mesh;
    }

    MeshData MeshBuilder::CreateHalfCylinder(float radius, float length, uint32_t sliceCount, uint32_t materialID)
    {
        MeshData mesh;
        float halfLength = length * 0.5f;
        float thetaStep = XM_PI / sliceCount; // [0, PI] arası yarım daire

        // ==========================================
        // 1. DIŞ BOMBELİ KABUK YÜZEYİ
        // ==========================================
        for (uint32_t i = 0; i <= sliceCount; ++i)
        {
            float theta = i * thetaStep;
            float z = radius * cosf(theta);
            float y = radius * sinf(theta);
            float u = static_cast<float>(i) / sliceCount;

            XMFLOAT3 normal(0.0f, sinf(theta), cosf(theta));
            XMFLOAT4 tangent(1.0f, 0.0f, 0.0f, 1.0f);

            // Sol kenar (-X)
            mesh.Vertices.push_back({ XMFLOAT3(-halfLength, y, z), normal, tangent, XMFLOAT2(u, 1.0f), materialID });
            // Sağ kenar (+X)
            mesh.Vertices.push_back({ XMFLOAT3(halfLength, y, z), normal, tangent, XMFLOAT2(u, 0.0f), materialID });
        }

        // Dış Kabuk İndeksleri
        for (uint32_t i = 0; i < sliceCount; ++i)
        {
            uint32_t idx = i * 2;
            mesh.Indices.push_back(idx);
            mesh.Indices.push_back(idx + 1);
            mesh.Indices.push_back(idx + 3);

            mesh.Indices.push_back(idx);
            mesh.Indices.push_back(idx + 3);
            mesh.Indices.push_back(idx + 2);
        }

        // ==========================================
        // 2. SOL YAN KAPAK (-X Yüzü)
        // ==========================================
        uint32_t leftCenterIdx = static_cast<uint32_t>(mesh.Vertices.size());
        mesh.Vertices.push_back({ XMFLOAT3(-halfLength, 0.0f, 0.0f), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, -1.0f, 1.0f), XMFLOAT2(0.5f, 0.5f), materialID });

        uint32_t leftRimStartIdx = static_cast<uint32_t>(mesh.Vertices.size());
        for (uint32_t i = 0; i <= sliceCount; ++i)
        {
            float theta = i * thetaStep;
            float z = radius * cosf(theta);
            float y = radius * sinf(theta);
            float u = (cosf(theta) + 1.0f) * 0.5f;
            float v = sinf(theta);

            mesh.Vertices.push_back({ XMFLOAT3(-halfLength, y, z), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, -1.0f, 1.0f), XMFLOAT2(u, v), materialID });
        }

        // DÜZELTME: Saat Yönü (CW) dizilimi
        for (uint32_t i = 0; i < sliceCount; ++i)
        {
            mesh.Indices.push_back(leftCenterIdx);
            mesh.Indices.push_back(leftRimStartIdx + i);
            mesh.Indices.push_back(leftRimStartIdx + i + 1);
        }

        // ==========================================
        // 3. SAĞ YAN KAPAK (+X Yüzü)
        // ==========================================
        uint32_t rightCenterIdx = static_cast<uint32_t>(mesh.Vertices.size());
        mesh.Vertices.push_back({ XMFLOAT3(halfLength, 0.0f, 0.0f), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f), XMFLOAT2(0.5f, 0.5f), materialID });

        uint32_t rightRimStartIdx = static_cast<uint32_t>(mesh.Vertices.size());
        for (uint32_t i = 0; i <= sliceCount; ++i)
        {
            float theta = i * thetaStep;
            float z = radius * cosf(theta);
            float y = radius * sinf(theta);
            float u = (cosf(theta) + 1.0f) * 0.5f;
            float v = sinf(theta);

            mesh.Vertices.push_back({ XMFLOAT3(halfLength, y, z), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f), XMFLOAT2(u, v), materialID });
        }

        // DÜZELTME: Saat Yönü (CW) dizilimi
        for (uint32_t i = 0; i < sliceCount; ++i)
        {
            mesh.Indices.push_back(rightCenterIdx);
            mesh.Indices.push_back(rightRimStartIdx + i + 1);
            mesh.Indices.push_back(rightRimStartIdx + i);
        }

        CalculateTangents(mesh);
        return mesh;
    }

    void MeshBuilder::MergeMeshes(MeshData& target, const MeshData& source, const XMMATRIX& transform)
    {
        uint32_t baseIndex = static_cast<uint32_t>(target.Vertices.size());
        XMMATRIX normalMatrix = XMMatrixTranspose(XMMatrixInverse(nullptr, transform));

        for (const auto& v : source.Vertices)
        {
            Vertex transformedV = v;

            // Position Transform
            XMVECTOR pos = XMLoadFloat3(&v.Position);
            pos = XMVector3TransformCoord(pos, transform);
            XMStoreFloat3(&transformedV.Position, pos);

            // Normal Transform
            XMVECTOR norm = XMLoadFloat3(&v.Normal);
            norm = XMVector3TransformNormal(norm, normalMatrix);
            norm = XMVector3Normalize(norm);
            XMStoreFloat3(&transformedV.Normal, norm);

            // Tangent Transform (DÜZELTME: Doğrudan atama)
            XMVECTOR tang = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&v.Tangent));
            tang = XMVector3TransformNormal(tang, transform);
            tang = XMVector3Normalize(tang);
            transformedV.Tangent = XMFLOAT4(XMVectorGetX(tang), XMVectorGetY(tang), XMVectorGetZ(tang), v.Tangent.w);

            target.Vertices.push_back(transformedV);
        }

        for (auto idx : source.Indices)
        {
            target.Indices.push_back(baseIndex + idx);
        }
    }

    void MeshBuilder::CalculateTangents(MeshData& mesh)
    {
        std::vector<XMFLOAT3> tangents(mesh.Vertices.size(), XMFLOAT3(0, 0, 0));

        for (size_t i = 0; i < mesh.Indices.size(); i += 3)
        {
            uint32_t i0 = mesh.Indices[i];
            uint32_t i1 = mesh.Indices[i + 1];
            uint32_t i2 = mesh.Indices[i + 2];

            const Vertex& v0 = mesh.Vertices[i0];
            const Vertex& v1 = mesh.Vertices[i1];
            const Vertex& v2 = mesh.Vertices[i2];

            XMVECTOR p0 = XMLoadFloat3(&v0.Position);
            XMVECTOR p1 = XMLoadFloat3(&v1.Position);
            XMVECTOR p2 = XMLoadFloat3(&v2.Position);

            XMVECTOR e1 = XMVectorSubtract(p1, p0);
            XMVECTOR e2 = XMVectorSubtract(p2, p0);

            float du1 = v1.TexCoord.x - v0.TexCoord.x;
            float dv1 = v1.TexCoord.y - v0.TexCoord.y;
            float du2 = v2.TexCoord.x - v0.TexCoord.x;
            float dv2 = v2.TexCoord.y - v0.TexCoord.y;

            float r = 1.0f / (du1 * dv2 - dv1 * du2 + 0.00001f);

            XMVECTOR t = XMVectorScale(XMVectorSubtract(XMVectorScale(e1, dv2), XMVectorScale(e2, dv1)), r);

            XMFLOAT3 t3;
            XMStoreFloat3(&t3, t);

            tangents[i0].x += t3.x; tangents[i0].y += t3.y; tangents[i0].z += t3.z;
            tangents[i1].x += t3.x; tangents[i1].y += t3.y; tangents[i1].z += t3.z;
            tangents[i2].x += t3.x; tangents[i2].y += t3.y; tangents[i2].z += t3.z;
        }

        for (size_t i = 0; i < mesh.Vertices.size(); ++i)
        {
            XMVECTOR n = XMLoadFloat3(&mesh.Vertices[i].Normal);
            XMVECTOR t = XMLoadFloat3(&tangents[i]);

            XMVECTOR proj = XMVectorMultiply(n, XMVector3Dot(n, t));
            XMVECTOR tFinal = XMVector3Normalize(XMVectorSubtract(t, proj));

            // DÜZELTME: Doğrudan atama
            mesh.Vertices[i].Tangent = XMFLOAT4(XMVectorGetX(tFinal), XMVectorGetY(tFinal), XMVectorGetZ(tFinal), 1.0f);
        }
    }
}