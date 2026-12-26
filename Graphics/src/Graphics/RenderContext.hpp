#pragma once

#include "CameraData.hpp"
#include "Device/ICommandList.hpp"
#include "Device/IBuffer.hpp"
#include "Queue/GeometryRenderQueue.hpp"
namespace VoidCore::Rendering
{
    class Renderer;

    struct RenderContext
    {
        RHI::ICommandList *cmd = nullptr;
        CameraData *cameraData = nullptr;

        RHI::VRef<RHI::IBuffer> cameraBuffer = nullptr;
        RHI::VRef<RHI::IBuffer> instanceBuffer = nullptr;
        RHI::VRef<RHI::IBuffer> lightBuffer = nullptr;

        GeometryRenderQueue *opaqueQueue = nullptr;
        Renderer *renderer = nullptr;
    };
}
