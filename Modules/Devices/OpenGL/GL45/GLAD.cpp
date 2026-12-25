#define GLAD_GL_IMPLEMENTATION
#include "OpenGLDevice.hpp"
#include "Device/RenderDevice.hpp"

REGISTER_RHI_DEVICE(VoidCore::RHI::GraphicsAPI::OpenGL, VoidCore::RHI::OpenGL::OpenGLDevice);