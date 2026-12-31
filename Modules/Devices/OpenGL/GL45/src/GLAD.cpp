#define GLAD_GL_IMPLEMENTATION
#include "Device.hpp"
#include "Device/RenderDevice.hpp"

REGISTER_RHI_DEVICE(VoidCore::RHI::GraphicsAPI::OpenGL, VoidCore::RHI::GL45::Device);