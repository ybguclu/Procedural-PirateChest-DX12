#include "Camera.h"
#include <algorithm>

using namespace DirectX;

namespace PirateEngine::Graphics
{
    Camera::Camera()
    {
        XMStoreFloat4x4(&m_viewMatrix, XMMatrixIdentity());
        XMStoreFloat4x4(&m_projMatrix, XMMatrixIdentity());
        SetLens(XM_PIDIV4, 1.777f, 0.1f, 1000.0f);
        UpdateViewMatrix();
    }

    void Camera::SetLens(float fovY, float aspect, float zn, float zf)
    {
        XMMATRIX P = XMMatrixPerspectiveFovLH(fovY, aspect, zn, zf);
        XMStoreFloat4x4(&m_projMatrix, P);
    }

    void Camera::RotateYaw(float angle)
    {
        m_yaw += angle;
    }

    void Camera::RotatePitch(float angle)
    {
        m_pitch += angle;
        // Kamera takla atmasın diye dikey açıyı kısıtlıyoruz (-80 ile +80 derece)
        m_pitch = std::clamp(m_pitch, -1.4f, 1.4f);
    }

    void Camera::Zoom(float delta)
    {
        m_radius += delta;
        m_radius = std::clamp(m_radius, 1.5f, 10.0f); // Çok fazla yaklaşma/uzaklaşmayı engelle
    }

    void Camera::UpdateViewMatrix()
    {
        // Küresel koordinatlardan Sandık etrafında 3B konum hesaplama
        float x = m_target.x + m_radius * cosf(m_pitch) * sinf(m_yaw);
        float y = m_target.y + m_radius * sinf(m_pitch);
        float z = m_target.z - m_radius * cosf(m_pitch) * cosf(m_yaw);

        m_position = XMFLOAT3(x, y, z);

        XMVECTOR pos = XMLoadFloat3(&m_position);
        XMVECTOR target = XMLoadFloat3(&m_target);
        XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

        XMMATRIX V = XMMatrixLookAtLH(pos, target, up);
        XMStoreFloat4x4(&m_viewMatrix, V);
    }

    XMMATRIX Camera::GetView() const { return XMLoadFloat4x4(&m_viewMatrix); }
    XMMATRIX Camera::GetProj() const { return XMLoadFloat4x4(&m_projMatrix); }
}