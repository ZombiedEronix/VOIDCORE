#include "CommandList.hpp"

namespace VoidCore::RHI::Null
{
    CommandList::CommandList(VoidCore::Platform::IWindow *) {}
    CommandList::~CommandList() = default;

    void CommandList::UpdateBuffer(IBuffer *, const void *, uint64_t, uint64_t) {}

    void CommandList::BeginRenderPass(const RenderPassDesc &) {}
    void CommandList::EndRenderPass() {}

    void CommandList::SetPipeline(IPipeline *) {}
    void CommandList::SetViewport(const Viewport &) {}
    void CommandList::SetScissor(const ScissorRect &) {}

    void CommandList::SetVertexBuffer(uint32_t, IBuffer *, uint64_t) {}
    void CommandList::SetIndexBuffer(IBuffer *, IndexType, uint64_t) {}
    void CommandList::SetUniformBuffer(uint32_t, IBuffer *, uint64_t, uint64_t) {}
    void CommandList::SetTexture(uint32_t, ITexture *, ISampler *) {}
    void CommandList::UpdateTexture(ITexture *, const void *, uint32_t, uint32_t) {}

    void CommandList::Draw(uint32_t, uint32_t, uint32_t, uint32_t) {}
    void CommandList::DrawIndexed(uint32_t, uint32_t, uint32_t, int32_t, uint32_t) {}

    void CommandList::PushDebugGroup(const char *) {}
    void CommandList::PopDebugGroup() {}
}
