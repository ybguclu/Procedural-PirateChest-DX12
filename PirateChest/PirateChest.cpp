#include "PirateChest.h"

using namespace DirectX;
using namespace PirateEngine::Graphics;

namespace PirateEngine::Objects
{
    PirateChest::PirateChest()
    {
        // Menteşe ekseni: Sandığın arka üst kenarı (Y = 1.0, Z = 0.6)
        m_hingePivot = XMFLOAT3(0.0f, 1.0f, 0.6f);
    }

    void PirateChest::Initialize()
    {
        m_bodyMesh.Clear();
        m_lidMesh.Clear();
        m_nailInstances.clear();

        // 1. ALT GÖVDE VE AHŞAP KUTU
        // Genişlik = 2.0 (X), Yükseklik = 1.0 (Y), Derinlik = 1.2 (Z)
        MeshData mainBox = MeshBuilder::CreateBox(2.0f, 1.0f, 1.2f, 0);
        MeshBuilder::MergeMeshes(m_bodyMesh, mainBox, XMMatrixTranslation(0.0f, 0.5f, 0.0f));

        // Metal Şeritler (Sol ve Sağ)
        MeshData bandLeft = MeshBuilder::CreateBox(0.1f, 1.02f, 1.22f, 1);
        MeshData bandRight = MeshBuilder::CreateBox(0.1f, 1.02f, 1.22f, 1);
        MeshBuilder::MergeMeshes(m_bodyMesh, bandLeft, XMMatrixTranslation(-0.8f, 0.5f, 0.0f));
        MeshBuilder::MergeMeshes(m_bodyMesh, bandRight, XMMatrixTranslation(0.8f, 0.5f, 0.0f));

        // Kilit Plakası
        MeshData lockPlate = MeshBuilder::CreateBox(0.3f, 0.3f, 0.05f, 2);
        MeshBuilder::MergeMeshes(m_bodyMesh, lockPlate, XMMatrixTranslation(0.0f, 0.7f, -0.625f));

        // 2. BOMBELİ ÜST KAPAK
        // Yarıçap = 0.6 (Z: -0.6 ile +0.6 arası), Uzunluk = 2.0 (X: -1.0 ile +1.0 arası)
        MeshData topLid = MeshBuilder::CreateHalfCylinder(0.6f, 2.0f, 16, 0);

        // Kapak doğrudan alt kutunun üst tabanına (Y = 1.0) yerleştiriliyor
        MeshBuilder::MergeMeshes(m_lidMesh, topLid, XMMatrixTranslation(0.0f, 1.0f, 0.0f));

        // 3. ÇİVİLER (Instancing)
        for (float y = 0.1f; y <= 0.9f; y += 0.2f)
        {
            NailInstanceData nailLeftFront{};
            XMStoreFloat4x4(&nailLeftFront.WorldMatrix, XMMatrixTranslation(-0.8f, y, -0.62f));
            nailLeftFront.MaterialID = 2;
            m_nailInstances.push_back(nailLeftFront);

            NailInstanceData nailRightFront{};
            XMStoreFloat4x4(&nailRightFront.WorldMatrix, XMMatrixTranslation(0.8f, y, -0.62f));
            nailRightFront.MaterialID = 2;
            m_nailInstances.push_back(nailRightFront);
        }
    }

    void PirateChest::ToggleOpen()
    {
        if (m_state == ChestState::Closed || m_state == ChestState::Closing)
            m_state = ChestState::Opening;
        else if (m_state == ChestState::Open || m_state == ChestState::Opening)
            m_state = ChestState::Closing;
    }

    void PirateChest::Update(float deltaTime)
    {
        if (m_state == ChestState::Opening)
        {
            m_currentAngle += m_animationSpeed * deltaTime;
            if (m_currentAngle >= m_maxAngle)
            {
                m_currentAngle = m_maxAngle;
                m_state = ChestState::Open;
            }
        }
        else if (m_state == ChestState::Closing)
        {
            m_currentAngle -= m_animationSpeed * deltaTime;
            if (m_currentAngle <= 0.0f)
            {
                m_currentAngle = 0.0f;
                m_state = ChestState::Closed;
            }
        }
    }

    XMMATRIX PirateChest::GetLidWorldMatrix() const
    {
        // Menteşe hattına göre dönüş (Y=1.0, Z=0.6 hattı etrafında geriye açılma)
        XMMATRIX toPivot = XMMatrixTranslation(0.0f, -m_hingePivot.y, -m_hingePivot.z);
        XMMATRIX rotate = XMMatrixRotationX(-m_currentAngle);
        XMMATRIX fromPivot = XMMatrixTranslation(0.0f, m_hingePivot.y, m_hingePivot.z);

        return toPivot * rotate * fromPivot;
    }
}