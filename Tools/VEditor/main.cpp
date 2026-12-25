#include "Engine.h"

#include "SceneManagement/SceneManager.hpp"
#include "SceneManagement/Scene.hpp"

#include "GameObject.hpp"

#include "Device/RenderDevice.hpp"
#include "Platform/WindowManager.hpp"

#include "Assets/ResourceManager.hpp"
#include <Debug.h>

using namespace VoidCore;
using namespace VoidCore::SceneManagement;

VoidCore::SceneManagement::Scene *BuildScene()
{

    Scene *editorScene = new Scene();
    editorScene->name = "EditorScene";

    Ref<GameObject> camObj = new GameObject();
    camObj->name = "EditorCamera";
    camObj->transform->SetPosition({0.0f, 3.0f, 6.0f});
    camObj->transform->SetRotation({-25.0f, -90.0f, 0.0f});

    editorScene->AddGameObject(camObj);

    return editorScene;
}

int main()
{
    VoidCore::Core::Engine::Initialize();

    if (!ResourceManager::MountPak("gamedata.vpak"))
    {
        Debug::LogError("Failed to mount VPAK!");
        return -1;
    }

    VoidCore::Platform::WindowDesc desc;
    desc.graphicsAPI = VoidCore::RHI::GraphicsAPI::OpenGL;
    auto* window = VoidCore::Platform::WindowManager::CreateWindow(desc);
    if (!window)
        return -1;

    window->Show();

    auto renderDevice = VoidCore::RHI::CreateRenderDevice(desc.graphicsAPI);
    VoidCore::RHI::DeviceDesc devDesc{};
    if (!renderDevice || !renderDevice->Initialize(window, devDesc))
    {
        Debug::LogError("Failed to initialize RHI device!");
        return -1;
    }
    VoidCore::RHI::SetDevice(renderDevice.get());

    SceneManager::LoadScene(BuildScene(), LoadSceneMode::Single);
    VoidCore::Core::Engine::Run();
    return 0;
}