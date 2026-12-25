#pragma once
#include "Device/RHI.hpp"
#include "Assets/Shader.hpp"
#include "Graphics/Renderer.hpp"
#include "RenderPass.hpp"
#include "Graphics/CameraData.hpp"

namespace VoidCore::Rendering::Deferred
{
    class SkyboxPass : public RenderPass
    {
    private:
        VoidCore::RHI::VRef<VoidCore::RHI::IPipeline> skyboxPipeline;
        const Shader *skyboxShader = nullptr;

        void CreatePipeline();

    public:
        SkyboxPass();
        void OnResize(int width, int height) override;
        void Execute(VoidCore::RHI::ICommandList *cmd, Renderer *renderer, CameraData& cameraData) override;
    };
}
