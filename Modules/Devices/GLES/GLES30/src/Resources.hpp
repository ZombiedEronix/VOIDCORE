#pragma once
#include <glad/gles2.h>
#include <vector>

#include "Device/IBuffer.hpp"
#include "Device/ITexture.hpp"
#include "Device/IShader.hpp"
#include "Device/IPipeline.hpp"

namespace VoidCore::RHI::GLES30
{
    class Buffer final : public IBuffer
    {
    public:
        explicit Buffer(const BufferDesc &desc);
        ~Buffer() override;

        const BufferDesc &GetDesc() const override { return m_desc; }
        uint64_t GetNativeHandle() const override { return m_id; }
        GLuint Handle() const { return m_id; }

    private:
        BufferDesc m_desc;
        GLuint m_id = 0;
    };

    class Texture final : public ITexture
    {
    public:
        explicit Texture(const TextureDesc &desc);
        ~Texture() override;

        const TextureDesc &GetDesc() const override { return m_desc; }
        uint64_t GetNativeHandle() const override { return m_id; }
        GLuint Handle() const { return m_id; }

    private:
        TextureDesc m_desc;
        GLuint m_id = 0;
    };

    class Sampler final : public ISampler
    {
    public:
        explicit Sampler(const SamplerDesc &desc);
        ~Sampler() override;

        const SamplerDesc &GetDesc() const override { return m_desc; }
        uint64_t GetNativeHandle() const override { return m_id; }
        GLuint Handle() const { return m_id; }

    private:
        SamplerDesc m_desc;
        GLuint m_id = 0;
    };

    class Shader final : public IShader
    {
    public:
        Shader(const ShaderDesc &desc);
        ~Shader() override;

        ShaderStage GetStage() const override { return m_stage; }
        uint64_t GetNativeHandle() const override { return m_id; }
        GLuint Handle() const { return m_id; }
        bool IsValid() const { return m_valid; }

    private:
        ShaderStage m_stage;
        GLuint m_id = 0;
        bool m_valid = false;
    };

    class Pipeline final : public IPipeline
    {
    public:
        explicit Pipeline(const GraphicsPipelineDesc &desc);
        ~Pipeline() override;

        uint64_t GetNativeHandle() const override { return m_program; }
        bool IsValid() const { return m_valid; }

        // Apply fixed state (called from command list).
        void Apply() const;

        GLuint Program() const { return m_program; }
        GLuint VAO() const { return m_vao; }
        GLenum Topology() const { return m_topology; }
        uint32_t Stride(uint32_t slot) const { return slot < kMaxVertexBuffers ? m_strides[slot] : 0; }

    private:
        GLuint m_program = 0;
        GLuint m_vao = 0;
        GLenum m_topology = 0;
        uint32_t m_strides[kMaxVertexBuffers] = {};
        bool m_valid = false;

        // copy of the state - the original pointers from desc do not belong to us
        RasterizerState m_raster;
        DepthState m_depth;
        BlendState m_blend[kMaxColorTargets];
        uint32_t m_colorTargetCount = 1;
    };
}
