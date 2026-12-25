#pragma once
#include <cstdint>
#include <Device/ITexture.hpp>
#include <Assets/Texture.hpp>

namespace VoidCore
{
    class Camera;
}

namespace VoidCore::Rendering
{
    struct CameraData
    {
        Camera *camera = nullptr;
        Texture *targetTexture = nullptr;

        uint32_t width = 0;
        uint32_t height = 0;
        float renderScale = 1.0f;

        VoidCore::RHI::ITexture *gAlbedo = nullptr;
        VoidCore::RHI::ITexture *gNormal = nullptr;
        VoidCore::RHI::ITexture *gDepth = nullptr;

        bool clearColor = true;
        bool clearDepth = true;
        uint32_t cullingMask = 0xFFFFFFFF;
    };
}