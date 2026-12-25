#include <Loop.hpp>
#include <SceneManagement/SceneManager.hpp>
#include <SceneManagement/Scene.hpp>
#include <Platform/WindowManager.hpp>
#include "Graphics/Renderer.hpp"
#include "Graphics/Components/Camera.hpp"
#include "Graphics/Components/MeshRenderer.hpp"

namespace VoidCore::Rendering
{
    static std::unique_ptr<Renderer> s_renderer;

    static void InitGraphics()
    {
        s_renderer = std::make_unique<Renderer>();
    }

    static void RenderFrame()
    {
        // Platform::IWindow* mainWin = Platform::WindowManager::GetMainWindow();
        // if (!mainWin || !s_renderer) return;

        // auto* scene = SceneManagement::SceneManager::GetActiveScene();
        // if (!scene) return;

        // auto* device = mainWin->GetRenderDevice(); // или твой RHI::GetDevice()
        // if (!device) return;

        // s_renderer->BeginFrame(device->BeginFrame());

        // // 1. Находим активную камеру
        // Camera* activeCam = nullptr;
        // for (auto* obj : scene->GetGameObjects()) {
        //     if (!obj->IsActive()) continue;
        //     if (auto* cam = obj->GetComponent<Camera>()) {
        //         activeCam = cam;
        //         break;
        //     }
        // }

        // // 2. Собираем свет и меши со сцены
        // if (activeCam) {
        //     s_renderer->SetCamera(activeCam);

        //     for (auto* obj : scene->GetGameObjects()) {
        //         if (!obj->IsActive()) continue;

        //         if (auto* light = obj->GetComponent<Light>())
        //             s_renderer->SubmitLight(light->info);

        //         if (auto* mr = obj->GetComponent<MeshRenderer>()) {
        //             if (mr->mesh && mr->material)
        //                 s_renderer->Submit(mr->mesh, mr->material, obj->transform->WorldMatrix());
        //         }
        //     }
        // }

        // s_renderer->Flush();
        // device->EndFrame();
    }

    static void ShutdownGraphics()
    {
        s_renderer.reset();
    }

    VOID_HOOK_STAGE(VoidCore::Stage::Initialization, 10, InitGraphics);
    VOID_HOOK_STAGE(VoidCore::Stage::EndFrame,       10, RenderFrame);
    VOID_HOOK_STAGE(VoidCore::Stage::Shutdown,       10, ShutdownGraphics);
}
