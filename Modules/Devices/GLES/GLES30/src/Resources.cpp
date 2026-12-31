#include "Resources.hpp"
#include "Convert.hpp"
#include "Debug.h"

#include <algorithm>
#include <string>

namespace VoidCore::RHI::GLES30
{
//     static void Label(GLenum type, GLuint id, const char *name)
//     {
// #if defined(GL_KHR_debug)
//         if (name && *name && GLAD_GL_KHR_debug)
//             glObjectLabelKHR(type, id, -1, name);
// #else
//         (void)type;
//         (void)id;
//         (void)name;
// #endif
//     }

    // ------------------------------------------------------------- Buffer ---
    Buffer::Buffer(const BufferDesc &desc) : m_desc(desc)
    {
        const void *initData = desc.initialData;
        m_desc.initialData = nullptr; // the pointer belongs to the caller

        glGenBuffers(1, &m_id);
        glBindBuffer(GL_COPY_WRITE_BUFFER, m_id);

        GLenum usage = (desc.memory == MemoryType::Dynamic) ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW;
        glBufferData(GL_COPY_WRITE_BUFFER, static_cast<GLsizeiptr>(desc.size), initData, usage);
        glBindBuffer(GL_COPY_WRITE_BUFFER, 0);

        // Label(GL_BUFFER, m_id, desc.debugName);
    }

    Buffer::~Buffer()
    {
        glDeleteBuffers(1, &m_id);
    }

    // ------------------------------------------------------------ Texture ---
    Texture::Texture(const TextureDesc &desc) : m_desc(desc)
    {
        const void *initData = desc.initialData;
        m_desc.initialData = nullptr;

        uint32_t levels = desc.mipLevels;
        if (levels == 0)
        {
            levels = 1;
            for (uint32_t s = std::max(desc.width, desc.height); s > 1; s >>= 1)
                ++levels;
        }
        m_desc.mipLevels = levels;

        const GLTextureFormat fmt = ToGL(desc.format);
        glGenTextures(1, &m_id);
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexStorage2D(GL_TEXTURE_2D, static_cast<GLsizei>(levels), fmt.internalFormat,
                       static_cast<GLsizei>(desc.width), static_cast<GLsizei>(desc.height));

        if (initData)
        {
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, static_cast<GLsizei>(desc.width),
                            static_cast<GLsizei>(desc.height), fmt.format, fmt.type, initData);
            if (levels > 1)
                glGenerateMipmap(GL_TEXTURE_2D);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        // Label(GL_TEXTURE, m_id, desc.debugName);
    }

    Texture::~Texture()
    {
        glDeleteTextures(1, &m_id);
    }

    // ------------------------------------------------------------ Sampler ---
    Sampler::Sampler(const SamplerDesc &desc) : m_desc(desc)
    {
        glGenSamplers(1, &m_id);
        glSamplerParameteri(m_id, GL_TEXTURE_MIN_FILTER, ToGLMinFilter(desc.minFilter, desc.mipFilter));
        glSamplerParameteri(m_id, GL_TEXTURE_MAG_FILTER, desc.magFilter == Filter::Nearest ? GL_NEAREST : GL_LINEAR);
        glSamplerParameteri(m_id, GL_TEXTURE_WRAP_S, static_cast<GLint>(ToGL(desc.addressU)));
        glSamplerParameteri(m_id, GL_TEXTURE_WRAP_T, static_cast<GLint>(ToGL(desc.addressV)));
#if defined(GL_TEXTURE_MAX_ANISOTROPY_EXT)
        if (desc.maxAnisotropy > 1.0f && GLAD_GL_EXT_texture_filter_anisotropic)
            glSamplerParameterf(m_id, GL_TEXTURE_MAX_ANISOTROPY_EXT, desc.maxAnisotropy);
#endif
        // Label(GL_SAMPLER, m_id, desc.debugName);
    }

    Sampler::~Sampler()
    {
        glDeleteSamplers(1, &m_id);
    }

    // ------------------------------------------------------------- Shader ---
    Shader::Shader(const ShaderDesc &desc) : m_stage(desc.stage)
    {
        m_id = glCreateShader(desc.stage == ShaderStage::Vertex ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);

        if (desc.format == ShaderFormat::GLSL)
        {
            const std::string source(static_cast<const char *>(desc.code), desc.codeSize);
            const char *src = source.c_str();
            glShaderSource(m_id, 1, &src, nullptr);
            glCompileShader(m_id);
        }
        else
        {
            Debug::LogError("OpenGL ES supports only GLSL source");
        }

        GLint ok = 0;
        glGetShaderiv(m_id, GL_COMPILE_STATUS, &ok);
        m_valid = (ok != 0);
        if (!m_valid)
        {
            char log[2048];
            glGetShaderInfoLog(m_id, sizeof(log), nullptr, log);
            Debug::LogError("[GLES] ", desc.debugName ? desc.debugName : "shader", " compile error:\n", log);
        }
        // Label(GL_SHADER, m_id, desc.debugName);
    }

    Shader::~Shader()
    {
        glDeleteShader(m_id);
    }

    // ----------------------------------------------------------- Pipeline ---
    Pipeline::Pipeline(const GraphicsPipelineDesc &desc)
        : m_topology(ToGL(desc.topology)),
          m_raster(desc.rasterizer),
          m_depth(desc.depth),
          m_colorTargetCount(desc.colorTargetCount)
    {
        for (uint32_t i = 0; i < kMaxColorTargets; ++i)
            m_blend[i] = desc.blend[i];

        auto *vs = static_cast<Shader *>(desc.vertexShader);
        auto *fs = static_cast<Shader *>(desc.fragmentShader);
        if (!vs || !fs || !vs->IsValid() || !fs->IsValid())
        {
            Debug::LogError("[GLES] CreatePipeline: invalid shaders");
            return;
        }

        // --- program ---
        m_program = glCreateProgram();
        glAttachShader(m_program, vs->Handle());
        glAttachShader(m_program, fs->Handle());
        glLinkProgram(m_program);
        glDetachShader(m_program, vs->Handle());
        glDetachShader(m_program, fs->Handle());

        GLint ok = 0;
        glGetProgramiv(m_program, GL_LINK_STATUS, &ok);
        if (!ok)
        {
            char log[2048];
            glGetProgramInfoLog(m_program, sizeof(log), nullptr, log);
            Debug::LogError("[GLES] Program link error:\n", log);
            return;
        }

        // --- vertex input (empty VAO since attributes are not used) ---
        glGenVertexArrays(1, &m_vao);
        for (uint32_t slot = 0; slot < desc.vertexBuffers.size() && slot < kMaxVertexBuffers; ++slot)
        {
            m_strides[slot] = desc.vertexBuffers[slot].stride;
        }

        // Label(GL_PROGRAM, m_program, desc.debugName);
        m_valid = true;
    }

    Pipeline::~Pipeline()
    {
        if (m_program)
            glDeleteProgram(m_program);
        if (m_vao)
            glDeleteVertexArrays(1, &m_vao);
    }

    void Pipeline::Apply() const
    {
        glUseProgram(m_program);
        glBindVertexArray(m_vao);

        // rasterizer
        if (m_raster.cullMode == CullMode::None)
            glDisable(GL_CULL_FACE);
        else
        {
            glEnable(GL_CULL_FACE);
            glCullFace(m_raster.cullMode == CullMode::Back ? GL_BACK : GL_FRONT);
        }
        glFrontFace(m_raster.frontFace == FrontFace::CounterClockwise ? GL_CCW : GL_CW);

        // depth
        if (m_depth.testEnable)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);
        glDepthFunc(ToGL(m_depth.compareOp));
        glDepthMask(m_depth.writeEnable ? GL_TRUE : GL_FALSE);

        // blend (ES 3.0 applies blend & color mask globally across targets)
        if (m_colorTargetCount > 0)
        {
            const BlendState &b = m_blend[0];
            if (b.enable)
            {
                glEnable(GL_BLEND);
                glBlendFuncSeparate(ToGL(b.srcColor), ToGL(b.dstColor), ToGL(b.srcAlpha), ToGL(b.dstAlpha));
                glBlendEquationSeparate(ToGL(b.colorOp), ToGL(b.alphaOp));
            }
            else
            {
                glDisable(GL_BLEND);
            }

            const uint8_t m = static_cast<uint8_t>(b.writeMask);
            glColorMask((m & 1) != 0, (m & 2) != 0, (m & 4) != 0, (m & 8) != 0);
        }
    }
}
