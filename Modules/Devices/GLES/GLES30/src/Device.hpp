#pragma once
#include <glad/gles2.h>
#include <memory>
#include <string>

#include "Device/IRenderDevice.hpp"
#include "CommandList.hpp"
#include "Platform/IGraphicsContext.hpp"
#include "Platform/IWindow.hpp"

namespace VoidCore::RHI::GLES30
{
    class Device : public IRenderDevice
    {
    public:
        Device() = default;
        ~Device() override;

        bool Initialize(VoidCore::Platform::IWindow *window, const DeviceDesc &desc) override;

        GraphicsAPI GetAPI() const override { return GraphicsAPI::OpenGL; }
        const DeviceCaps &GetCaps() const override { return m_caps; }

        VRef<IBuffer> CreateBuffer(const BufferDesc &desc) override;
        VRef<ITexture> CreateTexture(const TextureDesc &desc) override;
        VRef<ISampler> CreateSampler(const SamplerDesc &desc) override;
        VRef<IShader> CreateShader(const ShaderDesc &desc) override;
        VRef<IPipeline> CreatePipeline(const GraphicsPipelineDesc &desc) override;

        ICommandList *BeginFrame() override;
        void EndFrame() override;

        void GetBackBufferSize(uint32_t &width, uint32_t &height) const override;
        void SetVerticalSync(bool enabled) override;
        void WaitIdle() override;

    private:
        VoidCore::Platform::IWindow *m_window = nullptr;
        std::unique_ptr<VoidCore::Platform::IGraphicsContext> m_context;
        DeviceCaps m_caps;
        std::string m_deviceName;
        std::unique_ptr<CommandList> m_cmd;
    };
}
