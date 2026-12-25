#pragma once
#include "RenderPass.hpp"
#include "PostProcessEffect.hpp"
#include "Device/ITexture.hpp"
#include "Device/ICommandList.hpp"
#include "Graphics/CameraData.hpp"
#include <vector>
#include <memory>

namespace VoidCore::Rendering
{
    class Renderer;
}

namespace VoidCore::Rendering::Deferred
{
    class PostProcessPass : public RenderPass
    {
    private:
        std::vector<std::unique_ptr<PostProcessEffect>> m_Effects;

        VoidCore::RHI::VRef<VoidCore::RHI::ITexture> m_PingPongRT[2];
        int m_CurrentTargetIdx = 0;


    public:
        PostProcessPass();
        ~PostProcessPass();

        void AddEffect(std::unique_ptr<PostProcessEffect> effect);
        void OnResize(int width, int height) override;
        void Execute(VoidCore::RHI::ICommandList *cmd, Renderer *renderer, CameraData& cameraData) override;
    };
}
