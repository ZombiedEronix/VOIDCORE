#pragma once
#include "Graphics/Renderer.hpp"
#include "Graphics/Pass/RenderPassEvent.hpp"
#include "Graphics/Pass/RenderPass.hpp"
#include "Graphics/CameraData.hpp"
#include "Graphics/RenderContext.hpp"

namespace VoidCore::Rendering
{
    class IRenderPipeline
    {
    public:
        virtual ~IRenderPipeline() = default;
        virtual void AddPass(std::unique_ptr<RenderPass> pass, RenderPassEvent renderEvent) = 0;
        virtual void Execute(RenderContext &context) = 0;
        virtual void OnResize(int width, int height) = 0;
    };
}