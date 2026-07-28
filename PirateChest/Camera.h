#pragma once
#include <DirectXMath.h>

namespace PirateEngine::Graphics
{
    class Camera
    {
    public:
        Camera();

        void SetLens(float fovY, float aspect, float zn, float zf);
        void UpdateViewMatrix();

        // Yön tuşları ve Zoom kontrolleri
        void RotateYaw(float angle);
        void RotatePitch(float angle);
        void Zoom(float delta);

        [[nodiscard]] DirectX::XMMATRIX GetView() const;
        [[nodiscard]] DirectX::XMMATRIX GetProj() const;
        [[nodiscard]] DirectX::XMFLOAT3 GetPosition() const { return m_position; }

    private:
        DirectX::XMFLOAT3 m_position = { 0.0f, 1.5f, -3.5f };
        DirectX::XMFLOAT3 m_target = { 0.0f, 0.5f,  0.0f }; // Sandığın tam merkezi

        float m_radius = 3.5f; // Sandığa mesafe
        float m_yaw = 0.0f;    // Yatay açı
        float m_pitch = 0.3f;  // Dikey açı

        DirectX::XMFLOAT4X4 m_viewMatrix;
        DirectX::XMFLOAT4X4 m_projMatrix;
    };
}