#include "Graphics/Queue/GeometryRenderQueue.hpp"
#include "GeometryPass.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/Mesh.hpp"
#include "Graphics/Material.hpp"
#include "Device/RHI.hpp"

namespace VoidCore::Rendering::Deferred
{
    using namespace VoidCore::RHI;
    using namespace VoidCore::Rendering;

    void GeometryPass::OnResize(int width, int height)
    {
    }

    void GeometryPass::Execute(RenderContext &context)
    {
        if (!context.cmd || !context.opaqueQueue || !context.cameraData)
            return;

        ITexture *albedoTex = context.cameraData->gAlbedo;
        ITexture *normalTex = context.cameraData->gNormal;
        ITexture *depthTex = context.cameraData->gDepth;

        if (!albedoTex || !normalTex || !depthTex)
            return;

        RenderPassDesc geomPass;
        geomPass.debugName = "G-Buffer Geometry Pass";
        geomPass.colorCount = 2;

        geomPass.colors[0].texture = albedoTex;
        geomPass.colors[0].loadOp = LoadOp::Clear;
        geomPass.colors[0].clearColor[0] = 0.1f;
        geomPass.colors[0].clearColor[1] = 0.25f;
        geomPass.colors[0].clearColor[2] = 0.35f;
        geomPass.colors[0].clearColor[3] = 1.0f;

        geomPass.colors[1].texture = normalTex;
        geomPass.colors[1].loadOp = LoadOp::Clear;
        geomPass.colors[1].clearColor[0] = 0.5f;
        geomPass.colors[1].clearColor[1] = 0.5f;
        geomPass.colors[1].clearColor[2] = 1.0f;
        geomPass.colors[1].clearColor[3] = 1.0f;

        geomPass.hasDepth = true;
        geomPass.depth.texture = depthTex;
        geomPass.depth.loadOp = LoadOp::Clear;
        geomPass.depth.clearDepth = 1.0f;

        context.cmd->BeginRenderPass(geomPass);

        context.cmd->SetUniformBuffer(0, context.cameraBuffer.get());
        context.cmd->SetVertexBuffer(1, context.instanceBuffer.get());

        context.opaqueQueue->Sort();
        if (context.renderer)
        {
            context.opaqueQueue->Execute(context.renderer);
        }

        context.cmd->EndRenderPass();
    }
};
