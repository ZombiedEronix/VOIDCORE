#include "Device/RenderDevice.hpp"
#include "Debug.h"

#ifndef VC_RHI_OPENGL
#define VC_RHI_OPENGL 1
#endif
#ifndef VC_RHI_VULKAN
#define VC_RHI_VULKAN 0
#endif
#ifndef VC_RHI_D3D11
#define VC_RHI_D3D11 0
#endif
#ifndef VC_RHI_METAL
#define VC_RHI_METAL 0
#endif

#if VC_RHI_OPENGL
#include "Device/Null/Device.hpp"
#endif

namespace VoidCore::RHI
{
    static IRenderDevice *s_device = nullptr;

    std::unique_ptr<IRenderDevice> CreateRenderDevice(GraphicsAPI api)
    {
        switch (api)
        {
// #if VC_RHI_OPENGL
//         case GraphicsAPI::OpenGL:
//             return std::make_unique<OpenGL::OpenGLDevice>();
// #endif
        case GraphicsAPI::None:
        default:
            return std::make_unique<Null::NullDevice>();
        }
    }


    void SetDevice(IRenderDevice *device) { s_device = device; }
    IRenderDevice &GetDevice() { return *s_device; }
}
