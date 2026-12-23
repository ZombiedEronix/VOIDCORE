#pragma once
#include <memory>
#include "Device/IRenderDevice.hpp"

// The only point where the engine "selects the API". The rest of the code is only visible
// interfaces from IRenderDevice.hpp.
namespace VoidCore::RHI
{
    // nullptr if the backend is not built or implemented.
    std::unique_ptr<IRenderDevice> CreateRenderDevice(GraphicsAPI api);

    // Global access to the active device (Mesh/Texture/Material are created
    // from places where the device cannot be transferred). Window puts it after Initialize.
    void SetDevice(IRenderDevice *device);
    IRenderDevice &GetDevice();
}
