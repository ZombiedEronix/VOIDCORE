#include "OpenGLDevice.hpp"
#include "OpenGLResources.hpp"
#include "OpenGLConvert.hpp"
#include "Debug.h"
#include "Platform/IWindow.hpp"

using namespace VoidCore::Platform;

namespace VoidCore::RHI::OpenGL
{
    static void GLAPIENTRY DebugCallback(GLenum, GLenum type, GLuint id, GLenum severity,
                                         GLsizei, const GLchar *message, const void *)
    {
        if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
            return;
        if (type == GL_DEBUG_TYPE_ERROR)
            Debug::LogError("[GL ", id, "] ", message);
        else
            Debug::LogWarning("[GL ", id, "] ", message);
    }

    bool OpenGLDevice::Initialize(VoidCore::Platform::IWindow *window, const DeviceDesc &desc)
    {
        m_window = window;

        VoidCore::Platform::ContextDesc ctxDesc{};
        ctxDesc.majorVersion = 4;
        ctxDesc.minorVersion = 5;
        ctxDesc.debug = desc.enableValidation;
        ctxDesc.vsync = desc.vsync;

        m_context = VoidCore::Platform::CreateGraphicsContext(window, ctxDesc);
        if (!m_context)
        {
            Debug::LogError("Failed to create OpenGL graphics context");
            return false;
        }
        m_context->MakeCurrent();

        static VoidCore::Platform::IGraphicsContext *s_activeCtx = nullptr;
        s_activeCtx = m_context.get();

        const int version = gladLoadGL([](const char *name) -> GLADapiproc
                                       { return s_activeCtx ? reinterpret_cast<GLADapiproc>(s_activeCtx->GetProcAddress(name)) : nullptr; });

        if (version == 0)
        {
            Debug::LogError("GLAD failed to load OpenGL");
            return false;
        }

        const int major = GLAD_VERSION_MAJOR(version);
        const int minor = GLAD_VERSION_MINOR(version);
        if (major < 4 || (major == 4 && minor < 5))
        {
            Debug::LogError("OpenGL 4.5 required, got ", major, ".", minor,
                            " (regenerate glad: gl=4.5 core)");
            return false;
        }

        // Single depth convention for all APIs: NDC z ∈.
        glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);

        if (desc.enableValidation)
        {
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
            glDebugMessageCallback(DebugCallback, nullptr);
        }

        m_deviceName = reinterpret_cast<const char *>(glGetString(GL_RENDERER));
        GLint maxTex = 0, uboAlign = 256;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTex);
        glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &uboAlign);

        m_caps.api = GraphicsAPI::OpenGL;
        m_caps.deviceName = m_deviceName.c_str();
        m_caps.shaderFormat = ShaderFormat::GLSL;
        m_caps.maxTextureSize = static_cast<uint32_t>(maxTex);
        m_caps.uniformBufferAlignment = static_cast<uint32_t>(uboAlign);

        m_cmd = std::make_unique<GLCommandList>(window);
        SetVerticalSync(desc.vsync);

        Debug::Log("OpenGL Device Initialized: ", reinterpret_cast<const char *>(glGetString(GL_VERSION)), " | ", m_deviceName);
        return true;
    }

    OpenGLDevice::~OpenGLDevice()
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
    VRef<IBuffer> OpenGLDevice::CreateBuffer(const BufferDesc &desc)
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
        return std::make_shared<GLBuffer>(desc);
    }

    VRef<ITexture> OpenGLDevice::CreateTexture(const TextureDesc &desc)
    {
        if (ToGL(desc.format).internalFormat == 0)
        {
            Debug::LogError("[RHI] CreateTexture: unsupported format");
            return nullptr;
        }
        return std::make_shared<GLTexture>(desc);
    }

    VRef<ISampler> OpenGLDevice::CreateSampler(const SamplerDesc &desc)
    {
        return std::make_shared<GLSampler>(desc);
    }

    VRef<IShader> OpenGLDevice::CreateShader(const ShaderDesc &desc)
    {
        if ((desc.format != ShaderFormat::GLSL && desc.format != ShaderFormat::SPIRV) || !desc.code || desc.codeSize == 0)
        {
            Debug::LogError("OpenGL backend accepts only GLSL or SPIRV");
            return nullptr;
        }
        auto shader = std::make_shared<GLShader>(desc);
        return shader->IsValid() ? shader : nullptr;
    }

    VRef<IPipeline> OpenGLDevice::CreatePipeline(const GraphicsPipelineDesc &desc)
    {
        auto pipeline = std::make_shared<GLPipeline>(desc);
        return pipeline->IsValid() ? pipeline : nullptr;
    }

    ICommandList *OpenGLDevice::BeginFrame()
    {
        return m_cmd.get();
    }

    void OpenGLDevice::EndFrame()
    {
        if (m_context)
            m_context->SwapBuffers();
    }

    void OpenGLDevice::GetBackBufferSize(uint32_t &width, uint32_t &height) const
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

    void OpenGLDevice::SetVerticalSync(bool enabled)
    {
        if (m_context)
            m_context->SetVSync(enabled);
    }

    void OpenGLDevice::WaitIdle()
    {
        glFinish();
    }
}
