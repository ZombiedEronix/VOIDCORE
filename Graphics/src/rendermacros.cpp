#include <IModule.hpp>
#include <SceneManagement/SceneManager.hpp>
#include <SceneManagement/Scene.hpp>
#include <Platform/WindowManager.hpp>
#include "Graphics/Renderer.hpp"
#include "Graphics/Components/Camera.hpp"
#include "Graphics/Components/MeshRenderer.hpp"
#include <memory>
#include <Engine.h>
#include <Debug.h>

#include "Device/RenderDevice.hpp"

namespace VoidCore::Rendering
{
    class RenderingModule : public IModule
    {
    public:
        void Initialize(int argc, char *argv[]) override
        {
            (void)argc;
            (void)argv;

            VoidCore::Platform::WindowDesc desc;
            desc.graphicsAPI = VoidCore::RHI::GraphicsAPI::OpenGL;
            auto *window = VoidCore::Platform::WindowManager::CreateWindow(desc);
            if (window)
            {
                window->Show();
            }

            m_renderDevice = VoidCore::RHI::CreateRenderDevice(desc.graphicsAPI);
            VoidCore::RHI::DeviceDesc devDesc{};
            if (!m_renderDevice || !m_renderDevice->Initialize(window, devDesc))
            {
                Debug::LogError("Failed to initialize RHI device!");
            }
            VoidCore::RHI::SetDevice(m_renderDevice.get());

            s_renderer = std::make_unique<Renderer>();
        }

        void Update(float deltaTime) override
        {
            (void)deltaTime;

            auto &windows = VoidCore::Platform::WindowManager::GetAllWindows();
            if (!windows.empty())
            {
                VoidCore::Platform::WindowManager::PollAllEvents();

                if (auto *mainWin = VoidCore::Platform::WindowManager::GetMainWindow())
                {
                    if (mainWin->ShouldClose())
                    {
                        s_renderer.reset();
                        m_renderDevice.reset();
                        VoidCore::RHI::SetDevice(nullptr);
                        VoidCore::Core::Engine::ShutDown();
                        return;
                    }
                }

                std::erase_if(windows, [](const auto &w)
                              { return w && w->ShouldClose(); });
            }

            RenderFrame();
        }

        void Shutdown() override
        {
        }

    private:
        void RenderFrame()
        {
            auto &device = VoidCore::RHI::GetDevice();
            if (!s_renderer)
                return;

            auto *cmdList = device.BeginFrame();
            if (!cmdList)
                return;

            s_renderer->BeginFrame(cmdList);

            Camera *activeCam = nullptr;
            auto *scene = SceneManagement::SceneManager::currentScene;
            if (scene)
            {
                for (auto &objRef : scene->gameObjects)
                {
                    GameObject *obj = objRef.Get();
                    if (!obj)
                        continue;
                    if (!activeCam)
                    {
                        if (auto *cam = obj->GetComponent<Camera>())
                        {
                            activeCam = cam;
                        }
                    }

                    if (auto *meshRenderer = obj->GetComponent<MeshRenderer>())
                    {
                        meshRenderer->Render(*s_renderer);
                    }
                }
            }

            uint32_t w = 1280;
            uint32_t h = 720;
            auto *mainWin = VoidCore::Platform::WindowManager::GetMainWindow();
            if (mainWin)
            {
                auto size = mainWin->GetSize();
                w = static_cast<uint32_t>(size.x);
                h = static_cast<uint32_t>(size.y);
            }

            if (activeCam)
            {
                CameraData camData = activeCam->GetCameraData(w, h);
                s_renderer->RenderCamera(camData);
            }

            s_renderer->EndFrame();
            device.EndFrame();
        }

        std::unique_ptr<VoidCore::RHI::IRenderDevice> m_renderDevice = nullptr;
        std::unique_ptr<Renderer> s_renderer = nullptr;
    };

    VOID_REGISTER_MODULE(RenderingModule, 10);
}
