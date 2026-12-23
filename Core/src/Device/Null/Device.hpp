#pragma once
#include <cstdint>
#include <memory>
#include <string>

#include "Device/IRenderDevice.hpp"
#include "CommandList.hpp"
#include "Platform/IWindow.hpp"

namespace VoidCore::RHI::Null
{
    class Buffer final : public IBuffer
    {
    public:
        explicit Buffer(const BufferDesc& desc) : m_desc(desc) {}
        const BufferDesc& GetDesc() const override { return m_desc; }
        uint64_t GetNativeHandle() const override { return 0; }

    private:
        BufferDesc m_desc;
    };

    class Texture final : public ITexture
    {
    public:
        explicit Texture(const TextureDesc& desc) : m_desc(desc) {}
        const TextureDesc& GetDesc() const override { return m_desc; }
        uint64_t GetNativeHandle() const override { return 0; }

    private:
        TextureDesc m_desc;
    };

    class Sampler final : public ISampler
    {
    public:
        explicit Sampler(const SamplerDesc& desc) : m_desc(desc) {}
        const SamplerDesc& GetDesc() const override { return m_desc; }
        uint64_t GetNativeHandle() const override { return 0; }

    private:
        SamplerDesc m_desc;
    };

    class Shader final : public IShader
    {
    public:
        explicit Shader(const ShaderDesc& desc) : m_stage(desc.stage) {}
        ShaderStage GetStage() const override { return m_stage; }
        uint64_t GetNativeHandle() const override { return 0; }

    private:
        ShaderStage m_stage;
    };

    class Pipeline final : public IPipeline
    {
    public:
        uint64_t GetNativeHandle() const override { return 0; }
    };

    class NullDevice final : public IRenderDevice
    {
    public:
        NullDevice() = default;
        ~NullDevice() override = default;

        bool Initialize(VoidCore::Platform::IWindow* window, const DeviceDesc&) override
        {
            m_window = window;
            m_caps.api = GraphicsAPI::None;
            m_caps.deviceName = "VoidCore Null Device";
            m_caps.maxTextureSize = 4096;
            m_caps.uniformBufferAlignment = 256;
            m_cmd = std::make_unique<CommandList>(window);
            return true;
        }

        GraphicsAPI GetAPI() const override { return m_caps.api; }
        const DeviceCaps& GetCaps() const override { return m_caps; }

        VRef<IBuffer> CreateBuffer(const BufferDesc& desc) override { return std::make_shared<Buffer>(desc); }
        VRef<ITexture> CreateTexture(const TextureDesc& desc) override { return std::make_shared<Texture>(desc); }
        VRef<ISampler> CreateSampler(const SamplerDesc& desc) override { return std::make_shared<Sampler>(desc); }
        VRef<IShader> CreateShader(const ShaderDesc& desc) override { return std::make_shared<Shader>(desc); }
        VRef<IPipeline> CreatePipeline(const GraphicsPipelineDesc&) override { return std::make_shared<Pipeline>(); }

        ICommandList* BeginFrame() override { return m_cmd.get(); }
        void EndFrame() override {}

        void GetBackBufferSize(uint32_t& width, uint32_t& height) const override
        {
            if (m_window)
            {
                auto size = m_window->GetSize();
                width = static_cast<uint32_t>(size.x);
                height = static_cast<uint32_t>(size.y);
            }
            else
            {
                width = 1;
                height = 1;
            }
        }

        void SetVerticalSync(bool) override {}
        void WaitIdle() override {}

    private:
        VoidCore::Platform::IWindow* m_window = nullptr;
        DeviceCaps m_caps;
        std::unique_ptr<CommandList> m_cmd;
    };
}
