#include "../WindowManager.hpp"
#include "NullWindow.hpp"

namespace VoidCore::Platform {

    __attribute__((weak))
    std::unique_ptr<IWindow> CreatePlatformWindow(uint32_t id, const WindowDesc& desc) {
        return std::make_unique<Null::Window>(id, desc);
    }

}


#include "GraphicsContext.hpp"

namespace VoidCore::Platform {

    __attribute__((weak))
    std::unique_ptr<IGraphicsContext> CreateGraphicsContext(IWindow* window, const ContextDesc& desc) {
        return std::make_unique<Null::GraphicsContext>(window, desc);
    }

}