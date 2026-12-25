#include "RHI.hpp"
#include "Null/Device.hpp"
#include <unordered_map>

namespace VoidCore::RHI
{
    static IRenderDevice* s_device = nullptr;

    static std::unordered_map<GraphicsAPI, DeviceFactoryFn>& GetRegistry()
    {
        static std::unordered_map<GraphicsAPI, DeviceFactoryFn> registry;
        return registry;
    }

    void RegisterRenderDevice(GraphicsAPI api, DeviceFactoryFn factory)
    {
        GetRegistry()[api] = factory;
    }

    std::unique_ptr<IRenderDevice> CreateRenderDevice(GraphicsAPI api)
    {
        auto& reg = GetRegistry();
        if (auto it = reg.find(api); it != reg.end() && it->second)
        {
            return it->second();
        }
        return std::make_unique<Null::NullDevice>();
    }

    void SetDevice(IRenderDevice* device) { s_device = device; }
    IRenderDevice& GetDevice() { return *s_device; }
}
