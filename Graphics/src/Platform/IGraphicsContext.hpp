#pragma once
#include "memory"
#include "IWindow.hpp"

namespace VoidCore::Platform {

    struct ContextDesc {
        int majorVersion = 4;
        int minorVersion = 5;
        bool debug = false;
        bool vsync = true;
    };

    class IGraphicsContext {
    public:
        virtual ~IGraphicsContext() = default;

        virtual void MakeCurrent() = 0;

        virtual void SwapBuffers() = 0;

        virtual void SetVSync(bool enabled) = 0;

        virtual void* GetProcAddress(const char* name) const = 0;
    };

    std::unique_ptr<IGraphicsContext> CreateGraphicsContext(IWindow* window, const ContextDesc& desc);
}
