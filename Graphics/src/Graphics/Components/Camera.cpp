#include "Camera.hpp"

#include "Camera.hpp"
#include "Graphics/CameraData.hpp"
#include <cmath>

namespace VoidCore
{
    void Camera::EnsureGBuffer(uint32_t width, uint32_t height)
    {
        if (width == 0 || height == 0) return;
        if (currentWidth == width && currentHeight == height && gAlbedo && gNormal && gDepth)
            return;

        currentWidth = width;
        currentHeight = height;

        auto &device = RHI::GetDevice();

        RHI::TextureDesc albedoDesc;
        albedoDesc.width = width;
        albedoDesc.height = height;
        albedoDesc.format = RHI::Format::RGBA8_UNORM;
        albedoDesc.usage = RHI::TextureUsage::RenderTarget | RHI::TextureUsage::Sampled;
        albedoDesc.debugName = "Camera_G_Albedo";
        gAlbedo = device.CreateTexture(albedoDesc);

        RHI::TextureDesc normalDesc;
        normalDesc.width = width;
        normalDesc.height = height;
        normalDesc.format = RHI::Format::RGBA16_FLOAT;
        normalDesc.usage = RHI::TextureUsage::RenderTarget | RHI::TextureUsage::Sampled;
        normalDesc.debugName = "Camera_G_Normal";
        gNormal = device.CreateTexture(normalDesc);

        RHI::TextureDesc depthDesc;
        depthDesc.width = width;
        depthDesc.height = height;
        depthDesc.format = RHI::Format::D24_UNORM_S8_UINT;
        depthDesc.usage = RHI::TextureUsage::DepthStencil | RHI::TextureUsage::Sampled;
        depthDesc.debugName = "Camera_G_Depth";
        gDepth = device.CreateTexture(depthDesc);
    }

    Rendering::CameraData Camera::GetCameraData(uint32_t width, uint32_t height)
    {
        EnsureGBuffer(width, height);

        Rendering::CameraData data{};
        data.camera = this;
        data.width = currentWidth;
        data.height = currentHeight;
        data.gAlbedo = gAlbedo.get();
        data.gNormal = gNormal.get();
        data.gDepth = gDepth.get();
        return data;
    }

    Matrix4x4 Camera::GetViewMatrix() const
    {
        return view;
    }

    Matrix4x4 Camera::GetProjectionMatrix() const
    {
        return projection;
    }

    Matrix4x4 Camera::GetOrthoProjection() const
    {
        return orthoProjection;
    }

    void Camera::Update()
    {
        if (!gameObject || !gameObject->transform)
            return;

        Vector3 pos = gameObject->transform->GetPosition();
        Vector3 rot = gameObject->transform->GetRotation();

        constexpr float Deg2Rad = 3.14159265359f / 180.0f;
        float pitch = rot.x * Deg2Rad;
        float yaw = rot.y * Deg2Rad;

        Vector3 forward;
        forward.x = std::cos(yaw) * std::cos(pitch);
        forward.y = std::sin(pitch);
        forward.z = std::sin(yaw) * std::cos(pitch);
        forward = forward.Normalized();

        view = Matrix4x4::LookAt(pos, pos + forward, Vector3(0.0f, 1.0f, 0.0f));
        projection = Matrix4x4::Perspective(fov, aspectRatio, neardist, fardist);
        orthoProjection = Matrix4x4::Ortho(0.0f, aspectRatio, aspectRatio, 0.0f, -1.0f, 1.0f);
        cameraMatrix = projection * view;

        const float *d = reinterpret_cast<const float *>(&cameraMatrix);
        auto getRow = [d](int r) -> Vector4
        {
            return Vector4(d[r], d[4 + r], d[8 + r], d[12 + r]);
        };

        Vector4 r0 = getRow(0);
        Vector4 r1 = getRow(1);
        Vector4 r2 = getRow(2);
        Vector4 r3 = getRow(3);

        planes[0] = r3 - r0; // Left
        planes[1] = r3 + r0; // Right
        planes[2] = r3 - r1; // Bottom
        planes[3] = r3 + r1; // Top
        planes[4] = r3 - r2; // Far
        planes[5] = r2;      // Near

        for (int i = 0; i < 6; ++i)
        {
            float length = std::sqrt(planes[i].x * planes[i].x + planes[i].y * planes[i].y + planes[i].z * planes[i].z);
            if (length > 0.00001f)
                planes[i] /= length;
        }
    }

    bool Camera::IsPointInFrustum(const Vector3 &point, float radius)
    {
        for (int i = 0; i < 6; ++i)
        {
            if (planes[i].x * point.x + planes[i].y * point.y + planes[i].z * point.z + planes[i].w < -radius)
            {
                return false;
            }
        }
        return true;
    }
}