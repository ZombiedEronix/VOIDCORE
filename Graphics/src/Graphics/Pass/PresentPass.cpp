#include "PresentPass.hpp"
#include "Device/RHI.hpp"
#include "Assets/Shader.hpp"
#include "Assets/ResourceManager.hpp"
#include "GeometryPass.hpp"

using namespace VoidCore;
namespace VoidCore::Rendering::Deferred
{
    using namespace VoidCore::RHI;

    PresentPass::PresentPass()
    {
        executionEvent = RenderPassEvent::AfterUI;
        SamplerDesc sDesc;
        sDesc.minFilter = Filter::Nearest;
        sDesc.magFilter = Filter::Nearest;
        sDesc.addressU = AddressMode::ClampToEdge;
        sDesc.addressV = AddressMode::ClampToEdge;
        presentSampler = GetDevice().CreateSampler(sDesc);

        shader = ResourceManager::Load<Shader>("shaders/FullScreen/screen.vcsp");
        CreateScreenPipeline();
    }

    void PresentPass::OnResize(int width, int height)
    {
        (void)width;
        (void)height;
    }

    void PresentPass::CreateScreenPipeline()
    {
        if (!shader || !shader->IsValid())
        {
            return;
        }

        GraphicsPipelineDesc desc;
        desc.vertexShader = shader->GetVS();
        desc.fragmentShader = shader->GetFS();

        desc.vertexAttributes.clear();
        desc.vertexBuffers.clear();

        desc.depth.testEnable = false;
        desc.depth.writeEnable = false;

        desc.rasterizer.cullMode = CullMode::None;

        desc.colorTargetCount = 1;
        desc.colorFormats[0] = Format::RGBA8_UNORM;
        desc.depthFormat = Format::Unknown;

        desc.debugName = "ScreenQuadPipeline";
        screenPipeline = GetDevice().CreatePipeline(desc);
    }

    void PresentPass::Execute(RenderContext &context)
    {
        auto *cmd = context.cmd;
        if (!cmd)
            return;

        RenderPassDesc presentPass;

        presentPass.debugName = "Present to Screen";
        presentPass.colorCount = 1;
        presentPass.colors[0].texture = nullptr;
        presentPass.colors[0].loadOp = LoadOp::Clear;
        presentPass.colors[0].clearColor[0] = 1.0f;
        presentPass.colors[0].clearColor[1] = 0.15f;
        presentPass.colors[0].clearColor[2] = 0.25f;
        presentPass.colors[0].clearColor[3] = 1.0f;

        presentPass.hasDepth = false;

        cmd->BeginRenderPass(presentPass);

        if (screenPipeline && shader && shader->IsValid())
        {
            cmd->SetPipeline(screenPipeline.get());
            if (context.cameraBuffer)
            {
                cmd->SetUniformBuffer(0, context.cameraBuffer.get());
                cmd->SetTexture(0, context.cameraData->gAlbedo, presentSampler.get());
            }
            cmd->Draw(3, 1, 0, 0);
        }

        cmd->EndRenderPass();
    }
}
