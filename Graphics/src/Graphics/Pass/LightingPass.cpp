#include "LightingPass.hpp"
#include "GeometryPass.hpp"
// #include "Assets/ResourceManager.h"
namespace VoidCore::Rendering::Deferred
{
    using namespace VoidCore::RHI;

    LightingPass::LightingPass()
    {
        SamplerDesc sDesc;
        sDesc.minFilter = Filter::Nearest;
        sDesc.magFilter = Filter::Nearest;
        sDesc.addressU = AddressMode::ClampToEdge;
        sDesc.addressV = AddressMode::ClampToEdge;
        gBufferSampler = GetDevice().CreateSampler(sDesc);

        // lightingShader = ResourceManager::GetShader("Assets/shaders/Deferred/lighting"); //!!
        
        // OnResize(Window::GetWidth(), Window::GetHeight());
    }

    void LightingPass::OnResize(int width, int height)
    {
        TextureDesc litDesc;
        litDesc.width = width;
        litDesc.height = height;
        litDesc.format = Format::RGBA8_UNORM;
        litDesc.usage = TextureUsage::RenderTarget | TextureUsage::Sampled;
        litDesc.debugName = "G_Lit_Output_Texture";
        litTexture = GetDevice().CreateTexture(litDesc);

        CreateLightingPipeline();
    }

    void LightingPass::CreateLightingPipeline()
    {
        GraphicsPipelineDesc desc;
        // desc.vertexShader = ResourceManager::GetShader("Assets/shaders/FullScreen/screen")->GetVS(); //!!
        desc.fragmentShader = lightingShader->GetFS();

        desc.vertexAttributes.clear();
        desc.vertexBuffers.clear();
        desc.depth.testEnable = false;
        desc.depth.writeEnable = false;
        desc.rasterizer.cullMode = CullMode::None;

        desc.colorTargetCount = 1;
        desc.colorFormats[0] = Format::RGBA8_UNORM;
        desc.depthFormat = Format::Unknown;

        desc.debugName = "DeferredLightingPipeline";
        lightingPipeline = GetDevice().CreatePipeline(desc);
    }

    void LightingPass::Execute(RenderContext& context)
    {
        auto* cmd = context.cmd;
        if (!cmd) return;

        RenderPassDesc passDesc;
        passDesc.debugName = "Deferred Lighting Pass";
        passDesc.colorCount = 1;
        passDesc.colors[0].texture = litTexture.get();
        passDesc.colors[0].loadOp = LoadOp::Clear;
        passDesc.colors[0].clearColor[0] = 0.3f;
        passDesc.colors[0].clearColor[1] = 0.3f;
        passDesc.colors[0].clearColor[2] = 0.3f;
        passDesc.colors[0].clearColor[3] = 1.0f;
        passDesc.hasDepth = false;

        cmd->BeginRenderPass(passDesc);
        cmd->EndRenderPass();
    }
}
