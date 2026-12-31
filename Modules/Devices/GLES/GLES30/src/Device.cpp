#include "Device.hpp"
#include "Resources.hpp"
#include "Convert.hpp"
#include "Debug.h"
#include "Platform/IWindow.hpp"

using namespace VoidCore::Platform;

namespace VoidCore::RHI::GLES30
{
#if defined(GL_KHR_debug)
    static void GLAPIENTRY DebugCallback(GLenum, GLenum type, GLuint id, GLenum severity,
                                         GLsizei, const GLchar *message, const void *)
    {
        if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
            return;
        if (type == GL_DEBUG_TYPE_ERROR)
            Debug::LogError("[GLES ", id, "] ", message);
        else
            Debug::LogWarning("[GLES ", id, "] ", message);
    }
#endif

    bool Device::Initialize(VoidCore::Platform::IWindow *window, const DeviceDesc &desc)
    {
        m_window = window;

        VoidCore::Platform::ContextDesc ctxDesc{};
        ctxDesc.majorVersion = 3;
        ctxDesc.minorVersion = 0;
        // Если в ContextDesc есть поле профиля/ES, выставь его здесь (например, ctxDesc.es = true;)
        ctxDesc.debug = desc.enableValidation;
        ctxDesc.vsync = desc.vsync;

        m_context = VoidCore::Platform::CreateGraphicsContext(window, ctxDesc);
        if (!m_context)
        {
            Debug::LogError("Failed to create OpenGL ES graphics context");
            return false;
        }
        m_context->MakeCurrent();

        static VoidCore::Platform::IGraphicsContext *s_activeCtx = nullptr;
        s_activeCtx = m_context.get();

        const int version = gladLoadGLES2([](const char *name) -> GLADapiproc
                                          { return s_activeCtx ? reinterpret_cast<GLADapiproc>(s_activeCtx->GetProcAddress(name)) : nullptr; });

        if (version == 0)
        {
            Debug::LogError("GLAD failed to load OpenGL ES");
            return false;
        }

        const int major = GLAD_VERSION_MAJOR(version);
        const int minor = GLAD_VERSION_MINOR(version);
        if (major < 3)
        {
            Debug::LogError("OpenGL ES 3.0 required, got ", major, ".", minor);
            return false;
        }

#if defined(GL_KHR_debug)
        if (desc.enableValidation && GLAD_GL_KHR_debug)
        {
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
            glDebugMessageCallback(DebugCallback, nullptr);
        }
#endif

        m_deviceName = reinterpret_cast<const char *>(glGetString(GL_RENDERER));
        GLint maxTex = 0, uboAlign = 256;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTex);
        glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &uboAlign);

        m_caps.api = GraphicsAPI::OpenGL;
        m_caps.deviceName = m_deviceName.c_str();
        m_caps.shaderFormat = ShaderFormat::GLSL;
        m_caps.maxTextureSize = static_cast<uint32_t>(maxTex);
        m_caps.uniformBufferAlignment = static_cast<uint32_t>(uboAlign);

        m_cmd = std::make_unique<CommandList>(window);
        SetVerticalSync(desc.vsync);

        Debug::Log("OpenGL ES Device Initialized: ", reinterpret_cast<const char *>(glGetString(GL_VERSION)), " | ", m_deviceName);
        return true;
    }

    Device::~Device()
    {
        if (m_context)
        {
            if (glFinish)
            {
                glFinish();
            }
            m_cmd.reset();
            m_context.reset();
        }
    }

    // ---------------------------------------------- Resources ---
    VRef<IBuffer> Device::CreateBuffer(const BufferDesc &desc)
    {
        if (desc.size == 0)
        {
            Debug::LogError("[RHI] CreateBuffer: size == 0");
            return nullptr;
        }
        if (desc.memory == MemoryType::Static && !desc.initialData)
        {
            Debug::LogError("[RHI] CreateBuffer: Static buffer needs initialData");
            return nullptr;
        }
        return std::make_shared<Buffer>(desc);
    }

    VRef<ITexture> Device::CreateTexture(const TextureDesc &desc)
    {
        if (ToGL(desc.format).internalFormat == 0)
        {
            Debug::LogError("[RHI] CreateTexture: unsupported format");
            return nullptr;
        }
        return std::make_shared<Texture>(desc);
    }

    VRef<ISampler> Device::CreateSampler(const SamplerDesc &desc)
    {
        return std::make_shared<Sampler>(desc);
    }

    VRef<IShader> Device::CreateShader(const ShaderDesc &desc)
    {
        if (desc.format != ShaderFormat::GLSL || !desc.code || desc.codeSize == 0)
        {
            Debug::LogError("OpenGL ES backend accepts only GLSL");
            return nullptr;
        }
        auto shader = std::make_shared<Shader>(desc);
        return shader->IsValid() ? shader : nullptr;
    }

    VRef<IPipeline> Device::CreatePipeline(const GraphicsPipelineDesc &desc)
    {
        auto pipeline = std::make_shared<Pipeline>(desc);
        return pipeline->IsValid() ? pipeline : nullptr;
    }

    ICommandList *Device::BeginFrame()
    {
        return m_cmd.get();
    }

    void Device::EndFrame()
    {
        if (m_context)
            m_context->SwapBuffers();
    }

    void Device::GetBackBufferSize(uint32_t &width, uint32_t &height) const
    {
        if (m_window)
        {
            auto size = m_window->GetSize();
            width = static_cast<uint32_t>(size.x);
            height = static_cast<uint32_t>(size.y);
        }
        else
        {
            width = 0;
            height = 0;
        }
    }

    void Device::SetVerticalSync(bool enabled)
    {
        if (m_context)
            m_context->SetVSync(enabled);
    }

    void Device::WaitIdle()
    {
        glFinish();
    }
}
