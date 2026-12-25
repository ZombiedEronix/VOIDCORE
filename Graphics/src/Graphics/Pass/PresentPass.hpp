#pragma once
#include "Graphics/Renderer.hpp"
// #include "Assets/ResourceManager.h"
#include "Device/ICommandList.hpp"
#include "RenderPass.hpp"
#include "Graphics/CameraData.hpp"
class Shader;
namespace VoidCore::Rendering::Deferred
{
    class PresentPass : public RenderPass
    {
    private:
        const Shader *shader = nullptr;
        void CreateScreenPipeline();
        VoidCore::RHI::VRef<VoidCore::RHI::ISampler> presentSampler;
        VoidCore::RHI::VRef<VoidCore::RHI::IPipeline> screenPipeline;

    public:
        PresentPass();
        void OnResize(int width, int height) override;
        void Execute(VoidCore::RHI::ICommandList *cmd, Renderer *renderer, CameraData& cameraData) override;
    };
}