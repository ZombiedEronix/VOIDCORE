#include "Renderer.hpp"
#include "Graphics/Mesh.hpp"
#include "Graphics/Material.hpp"
#include "Graphics/Components/Camera.hpp"
#include "EngineTime.h"
#include "Graphics/Queue/GeometryRenderQueue.hpp"
#include "Graphics/Pipeline/IRenderPipeline.hpp"
#include "Graphics/Pipeline/DefferedRenderPipeline.hpp"

using namespace VoidCore::RHI;
using namespace VoidCore::Rendering::Deferred;
using namespace VoidCore;

namespace VoidCore::Rendering
{
    Renderer::Renderer()
    {
        renderContext = RenderContext();
        renderContext.opaqueQueue = new GeometryRenderQueue();
        renderPipeline = new DeferredRenderPipeline();
        lightBlock = new LightsBlock();

        BufferDesc cb;
        cb.size = sizeof(ShaderBlock);
        cb.usage = BufferUsage::Uniform;
        cb.memory = MemoryType::Dynamic;
        cb.debugName = "FrameUBO";
        renderContext.cameraBuffer = GetDevice().CreateBuffer(cb);

        BufferDesc lightB;
        lightB.size = sizeof(LightsBlock);
        lightB.usage = BufferUsage::Uniform;
        lightB.memory = MemoryType::Dynamic;
        lightB.debugName = "GlobalLightUBO";
        renderContext.lightBuffer = GetDevice().CreateBuffer(lightB);

        CreateInstanceBuffer(currentBufferCapacity);
    }

    Renderer::~Renderer()
    {
        delete renderPipeline;
        delete lightBlock;
        delete renderContext.opaqueQueue;
    }

    void Renderer::CreateInstanceBuffer(size_t capacity)
    {
        BufferDesc ib;
        ib.size = capacity * sizeof(Matrix4x4);
        ib.usage = BufferUsage::Vertex;
        ib.memory = MemoryType::Dynamic;
        ib.debugName = "InstanceBuffer";
        renderContext.instanceBuffer = GetDevice().CreateBuffer(ib);
        currentBufferCapacity = capacity;
    }

    void Renderer::BeginFrame(ICommandList* commandList)
    {
        renderContext.cmd = commandList;
    }

    void Renderer::Submit(const Mesh* mesh, const Material* mat, const Matrix4x4& model)
    {
        renderContext.opaqueQueue->AddCommand({RenderMode::Opaque, mesh, mat, model});
    }

    void Renderer::UploadFrameData()
    {
        CameraData* camData = renderContext.cameraData;
        Camera* cam = camData ? camData->camera : nullptr;

        if (cam)
        {
            block.U_Projection = cam->GetProjectionMatrix();
            block.U_View = cam->GetViewMatrix();
            block.U_InvProj = cam->GetProjectionMatrix().Inversed();
            block.U_InvView = cam->GetViewMatrix().Inversed();
            block.U_OrthoProjection = cam->GetOrthoProjection();
        }
        else
        {
            float w = camData ? static_cast<float>(camData->width) : 1280.0f;
            float h = camData ? static_cast<float>(camData->height) : 720.0f;
            block.U_InvProj = Matrix4x4::Identity();
            block.U_InvView = Matrix4x4::Identity();
            block.U_View = Matrix4x4::Identity();
            block.U_Projection = Matrix4x4::Identity();
            block.U_OrthoProjection = Matrix4x4::Ortho(0.0f, w, h, 0.0f, -1.0f, 1.0f);
        }

        block.U_Time = Time::GetTime();
        block.U_DeltaTime = Time::GetDeltaTime();
        block.U_ScreenWidth = camData ? static_cast<float>(camData->width) : 1280.0f;
        block.U_ScreenHeight = camData ? static_cast<float>(camData->height) : 720.0f;

        renderContext.cmd->UpdateBuffer(renderContext.cameraBuffer.get(), &block, sizeof(ShaderBlock));
    }

    void Renderer::UploadInstances(const GeometryRenderQueue& queue)
    {
        instanceMatrices.clear();
        instanceMatrices.reserve(queue.GetCount());
        for (const GeometryRenderCommand& c : queue.GetData())
            instanceMatrices.push_back(c.modelMatrix);

        if (instanceMatrices.size() > currentBufferCapacity)
            CreateInstanceBuffer(instanceMatrices.size() * 2);

        if (!instanceMatrices.empty())
            renderContext.cmd->UpdateBuffer(renderContext.instanceBuffer.get(), instanceMatrices.data(), instanceMatrices.size() * sizeof(Matrix4x4));
    }

    void Renderer::UploadLightData()
    {
        renderContext.cmd->UpdateBuffer(renderContext.lightBuffer.get(), lightBlock, sizeof(LightsBlock));
    }

    void Renderer::SubmitLight(LightCommand& info)
    {
        lightBlock->AddLight(info);
    }

    void Renderer::RenderCamera(CameraData& camData)
    {
        if (!renderContext.cmd)
            return;

        renderContext.cameraData = &camData;
        Material::UpdateAll(renderContext.cmd);
        
        UploadFrameData();
        UploadInstances(*renderContext.opaqueQueue);
        UploadLightData();

        if (renderPipeline)
        {
            renderPipeline->Execute(renderContext);
        }
    }

    void Renderer::EndFrame()
    {
        renderContext.opaqueQueue->Clear();
        lightBlock->Clear();
        renderContext.cameraData = nullptr;
        renderContext.cmd = nullptr;
    }

    void Renderer::DrawBatch(const std::vector<GeometryRenderCommand>& queue)
    {
        // for (size_t i = 0; i < queue.size();)
        // {
        //     const size_t start = i;
        //     while (i < queue.size() && queue[i].material == queue[start].material && queue[i].mesh == queue[start].mesh)
        //         i++;

        //     const uint32_t count = static_cast<uint32_t>(i - start);
        //     const Mesh* metarget_link_libraries(VOID_CORE_GRAPHICS PUBLIC VOID_CORE_DEVICE)sh = queue[start].mesh;

        //     if (!queue[start].material->Apply(renderContext.cmd))
        //         continue;

        //     renderContext.cmd->SetVertexBuffer(0, mesh->vertexBuffer.get());
        //     renderContext.cmd->SetIndexBuffer(mesh->indexBuffer.get(), IndexType::UInt32);
        //     renderContext.cmd->DrawIndexed(static_cast<uint32_t>(mesh->GetIndexCount()), count, 0, 0, static_cast<uint32_t>(start));
        // }
    }
}
