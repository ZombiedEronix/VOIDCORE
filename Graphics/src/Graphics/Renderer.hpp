#pragma once
#include <vector>
#include <memory>

#include "Graphics/Queue/GeometryRenderQueue.hpp"
#include "Device/RHI.hpp"
#include "Graphics/Pipeline/IRenderPipeline.hpp"
#include "Graphics/Queue/LightCommand.hpp"
#include "Graphics/LightsBlock.hpp"
#include "Graphics/ShaderBlock.hpp"
#include "Graphics/CameraData.hpp"
#include "Graphics/RenderContext.hpp"
#include "Matrix4x4.hpp"
#include "Debug.h"

namespace VoidCore::Rendering
{
    class IRenderPipeline;
}

namespace VoidCore
{
    class Camera;
}

class Mesh;
class Material;

namespace VoidCore::Rendering
{

    class Renderer
    {
    private:
        RenderContext renderContext;
        size_t currentBufferCapacity = 1024;

        std::vector<Matrix4x4> instanceMatrices;
        IRenderPipeline *renderPipeline = nullptr;

        ShaderBlock block{};
        LightsBlock *lightBlock = nullptr;

        void CreateInstanceBuffer(size_t capacity);
        void UploadFrameData();
        void UploadInstances(const GeometryRenderQueue &queue);

    public:
        Renderer();
        ~Renderer();

        GeometryRenderQueue *GetOpaqueQueue() { return renderContext.opaqueQueue; }
        RHI::ICommandList *GetCommandList() const { return renderContext.cmd; }
        RenderContext &GetContext() { return renderContext; }
        IRenderPipeline *GetRenderPipeline() const { return renderPipeline; }

        void BeginFrame(RHI::ICommandList *commandList);
        void Submit(const Mesh *mesh, const Material *mat, const Matrix4x4 &model);
        void SubmitLight(LightCommand &info);
        void UploadLightData();

        void RenderCamera(CameraData &camData);

        void EndFrame();

        void DrawBatch(const std::vector<GeometryRenderCommand> &queue);
    };
}
