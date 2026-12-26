#pragma once

#include "RenderPass.hpp"
#include "Graphics/CameraData.hpp"
namespace VoidCore::RHI
{
    class ICommandList;
}

namespace VoidCore::Rendering
{
    class Renderer;
}

namespace VoidCore::Rendering::Deferred
{
    class GeometryPass : public RenderPass
    {
    public:
        void OnResize(int width, int height) override;
        void Execute(RenderContext &context) override;
    };
}