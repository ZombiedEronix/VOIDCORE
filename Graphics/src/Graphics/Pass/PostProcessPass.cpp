#include "PostProcessPass.hpp"
#include "Graphics/Renderer.hpp"
#include "Device/RHI.hpp"

namespace VoidCore::Rendering::Deferred
{
    using namespace VoidCore::Rendering;
    using namespace VoidCore::RHI;

    PostProcessPass::PostProcessPass()
    {
        executionEvent = RenderPassEvent::BeforePostProcessing;
    }

    PostProcessPass::~PostProcessPass() = default;

    void PostProcessPass::AddEffect(std::unique_ptr<PostProcessEffect> effect)
    {
        if (effect)
        {
            effect->Init();
            m_Effects.push_back(std::move(effect));
        }
    }

    void PostProcessPass::OnResize(int width, int height)
    {
        if (width <= 0 || height <= 0)
            return;

        auto &device = GetDevice();

        TextureDesc desc;
        desc.width = width;
        desc.height = height;
        desc.format = Format::RGBA8_UNORM;
        desc.usage = TextureUsage::RenderTarget | TextureUsage::Sampled;

        for (int i = 0; i < 2; ++i)
        {
            desc.debugName = i == 0 ? "PP_PingPong_0" : "PP_PingPong_1";
            m_PingPongRT[i] = device.CreateTexture(desc);
        }
    }

    void PostProcessPass::Execute(RenderContext& context)
    {
        auto *cmd = context.cmd;
        if (!cmd || m_Effects.empty() || !context.cameraData)
            return;

        ITexture *inputTexture = context.cameraData->gAlbedo;
        if (!inputTexture)
            return;

        ITexture *currentSource = inputTexture;
        m_CurrentTargetIdx = 0;

        for (size_t i = 0; i < m_Effects.size(); ++i)
        {
            ITexture *currentDestination = m_PingPongRT[m_CurrentTargetIdx].get();
            if (!currentDestination)
                continue;

            m_Effects[i]->Apply(cmd, currentSource, currentDestination);

            currentSource = currentDestination;
            m_CurrentTargetIdx = 1 - m_CurrentTargetIdx;
        }

        context.cameraData->gAlbedo = currentSource;
    }
}