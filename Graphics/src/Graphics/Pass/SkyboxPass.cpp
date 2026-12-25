#include "SkyboxPass.hpp"
// #include "Assets/ResourceManager.h"
#include "GeometryPass.hpp"

namespace VoidCore::Rendering::Deferred
{
    using namespace VoidCore::RHI;

    SkyboxPass::SkyboxPass()
    {
        // skyboxShader = ResourceManager::GetShader("Assets/shaders/Deferred/Skybox/Procedural"); //!!
        CreatePipeline();
    }

    void SkyboxPass::OnResize(int width, int height)
    {
        ///!!!!
    }

    void SkyboxPass::CreatePipeline()
    {
        if (!skyboxShader)
            return;

        GraphicsPipelineDesc desc;
        desc.vertexShader = skyboxShader->GetVS();
        desc.fragmentShader = skyboxShader->GetFS();

        desc.vertexAttributes.clear();
        desc.vertexBuffers.clear();

        desc.depth.testEnable = true;
        desc.depth.writeEnable = false;
        desc.depth.compareOp = CompareOp::LessEqual;
        desc.rasterizer.cullMode = CullMode::None;

        desc.colorTargetCount = 2;
        desc.colorFormats[0] = Format::RGBA8_UNORM;
        desc.colorFormats[1] = Format::RGBA8_UNORM;
        desc.depthFormat = Format::D24_UNORM_S8_UINT;

        desc.debugName = "DeferredSkyboxPipeline";
        skyboxPipeline = GetDevice().CreatePipeline(desc);
    }

    void SkyboxPass::Execute(ICommandList *cmd, Renderer *renderer, CameraData& cameraData)
    {
        // ITexture *albedoTex = renderer->GetRenderTargetTexture("GBuffer_Lit");
        // ITexture *depthTex = renderer->GetRenderTargetTexture("GBuffer_Depth");

        // if (!albedoTex || !depthTex || !skyboxPipeline)
        //     return;

        // RenderPassDesc passDesc;
        // passDesc.debugName = "Deferred Skybox Pass";
        // passDesc.colorCount = 1;
        // passDesc.colors[0].texture = albedoTex;
        // passDesc.colors[0].loadOp = LoadOp::Load;

        // passDesc.hasDepth = true;
        // passDesc.depth.texture = depthTex;
        // passDesc.depth.loadOp = LoadOp::Load;

        // cmd->BeginRenderPass(passDesc);
        // cmd->SetPipeline(skyboxPipeline.get());
        // cmd->SetUniformBuffer(0, renderer->GetCameraBuffer());

        // cmd->Draw(3, 1, 0, 0);

        // cmd->EndRenderPass();
    }
}
