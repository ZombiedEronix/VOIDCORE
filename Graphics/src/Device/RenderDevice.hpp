#pragma once
#include <memory>
#include "IRenderDevice.hpp"

namespace VoidCore::RHI
{
    using DeviceFactoryFn = std::unique_ptr<IRenderDevice>(*)();
    
    std::unique_ptr<IRenderDevice> CreateRenderDevice(GraphicsAPI api);
    void RegisterRenderDevice(GraphicsAPI api, DeviceFactoryFn factory);

    void SetDevice(IRenderDevice* device);
    IRenderDevice& GetDevice();

    struct DeviceRegistrar {
        DeviceRegistrar(GraphicsAPI api, DeviceFactoryFn factory) {
            RegisterRenderDevice(api, factory);
        }
    };
}

#define VOID_CONCAT_IMPL(x, y) x##y
#define VOID_CONCAT(x, y) VOID_CONCAT_IMPL(x, y)

#define REGISTER_RHI_DEVICE(api, DeviceClass) \
    namespace { \
        std::unique_ptr<VoidCore::RHI::IRenderDevice> VOID_CONCAT(CreateRhiDevice_, __LINE__)() { \
            return std::make_unique<DeviceClass>(); \
        } \
        static VoidCore::RHI::DeviceRegistrar VOID_CONCAT(s_regRhiDevice_, __LINE__)(api, &VOID_CONCAT(CreateRhiDevice_, __LINE__)); \
    }
