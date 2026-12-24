#pragma once
#include "../IGraphicsContext.hpp"

namespace VoidCore::Platform::Null
{
    class GraphicsContext final : public IGraphicsContext
    {
    public:
        explicit GraphicsContext(IWindow *, const ContextDesc &) {}

        void MakeCurrent() override {}
        void SwapBuffers() override {}
        void SetVSync(bool) override {}
        void *GetProcAddress(const char *) const override { return nullptr; }
    };
}
