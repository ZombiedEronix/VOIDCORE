#pragma once
#include "RenderPassEvent.hpp"
#include "Graphics/RenderContext.hpp"

namespace VoidCore::Rendering
{
    class Renderer;
}

namespace VoidCore::Rendering
{
    class RenderPass
    {
    public:
        RenderPassEvent executionEvent = RenderPassEvent::AfterGeometry;
        virtual ~RenderPass() = default;
        virtual void OnResize(int width, int height) = 0;
        virtual void Execute(RenderContext& context) = 0;
    };
}
