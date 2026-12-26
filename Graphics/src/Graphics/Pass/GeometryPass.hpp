#pragma once

#include "RenderPass.hpp"
#include "Graphics/CameraData.hpp"
namespace VoidCore::RHI
{
    class ICommandList;
}

namespace VoidCore::Rendering
{
    class Renderer;
}

namespace VoidCore::Rendering::Deferred
{
    class GeometryPass : public RenderPass
    {
        private:
        VoidCore::RHI::VRef<VoidCore::RHI::ITexture> gAlbedoTexture;
        VoidCore::RHI::VRef<VoidCore::RHI::ITexture> gDepthTexture;
        VoidCore::RHI::VRef<VoidCore::RHI::ITexture> gNormalTexture;

        public:
        GeometryPass();

        VoidCore::RHI::ITexture* GetAlbedoTexture() const { return gAlbedoTexture.get(); }
        
        void OnResize(int width, int height) override;
        void Execute(RenderContext& context) override;
    };
}