#pragma once
#include <cstdint>
#include "Device/ICommandList.hpp"

namespace VoidCore::Platform
{
    class IWindow;
}

namespace VoidCore::RHI::Null
{
    class CommandList final : public ICommandList
    {
    public:
        explicit CommandList(VoidCore::Platform::IWindow *);
        ~CommandList() override;

        void UpdateBuffer(IBuffer *, const void *, uint64_t, uint64_t) override;

        void BeginRenderPass(const RenderPassDesc &) override;
        void EndRenderPass() override;

        void SetPipeline(IPipeline *) override;
        void SetViewport(const Viewport &) override;
        void SetScissor(const ScissorRect &) override;

        void SetVertexBuffer(uint32_t, IBuffer *, uint64_t) override;
        void SetIndexBuffer(IBuffer *, IndexType, uint64_t) override;
        void SetUniformBuffer(uint32_t, IBuffer *, uint64_t, uint64_t) override;
        void SetTexture(uint32_t, ITexture *, ISampler *) override;
        void UpdateTexture(ITexture *, const void *, uint32_t, uint32_t) override;

        void Draw(uint32_t, uint32_t, uint32_t, uint32_t) override;
        void DrawIndexed(uint32_t, uint32_t, uint32_t, int32_t, uint32_t) override;

        void PushDebugGroup(const char *) override;
        void PopDebugGroup() override;
    };
}
