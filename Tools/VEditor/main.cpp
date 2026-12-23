#include "Engine.h"

#include "SceneManagement/SceneManager.hpp"
#include "SceneManagement/Scene.hpp"

#include "Assets/ResourceManager.h"
#include "GameObject.hpp"
#include "Graphics/Components/Camera.hpp" // TMP
// #include "UI/Components/UICanvas.hpp"
// #include "UI/Components/UIDocument.hpp"
// #include "Graphics/Components/Lighting/Light.hpp"

// #include "UI/Elements.hpp"
// #include "Input/Input.hpp"

#include "Viewport/Gizmo.hpp"
#include "Viewport/GizmoPass.hpp"
#include "Graphics/Pass/RenderPassEvent.hpp"
// #include "Scripts/FlyCamera.hpp"
// #include "Scripts/EditorController.hpp"
#include "Graphics/Components/MeshRenderer.hpp"
// #include "Animation/Components/Animator.hpp"
// #include "Animation/AnimationClip.hpp"
// #include "Animation/AnimationCurve.hpp"
#include "Platform/WindowManager.hpp"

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
    // camObj->AddComponent<FlyCamera>();
    camObj->AddComponent<Camera>();
    // camObj->AddComponent<EditorController>()->cam = camObj; //!!

    Ref<Mesh> mesh = ResourceManager::GetMesh("models/Cube.obj");
    Ref<Material> mat = ResourceManager::GetMaterial("materials/Lit.vcmt");
    Ref<GameObject> animatedObj = new GameObject();
    MeshRenderer *meshr = animatedObj->AddComponent<MeshRenderer>();

    // Ref<GameObject> light = new GameObject();
    // light->AddComponent<Light>()->gameObject->transform->SetRotation(glm::vec3(-35, 45, 0));

    // AnimationClip *clip = new AnimationClip();
    // clip->duration = 2.0f;
    // clip->isLooping = true;

    // clip->AddCurve<glm::vec3>("Pos", {{0.0f, {0.0f, 0.0f, 0.0f}, EaseType::EaseInOut},
    //                                   {1.0f, {0.0f, 2.0f, 0.0f}, EaseType::EaseInOut},
    //                                   {2.0f, {0.0f, 0.0f, 0.0f}, EaseType::Linear}});
    // animator->Bind<glm::vec3>("Pos", [obj = animatedObj.Get()](const glm::vec3 &p)
    //                           { obj->transform->SetPosition(p); });
    // animator->Play(clip);

    meshr->material = mat;
    meshr->SetMesh(mesh);

    editorScene->AddGameObject(camObj);
    editorScene->AddGameObject(animatedObj);
    // editorScene->AddGameObject(light);

    return editorScene;
}

using namespace VoidCore::Platform;
int main()
{
    if (!ResourceManager::MountPak("gamedata.vpak"))
    {
        Debug::LogError("Failed to mount VPAK!");
        return -1;
    }

    WindowDesc desc;
    desc.graphicsAPI = VoidCore::RHI::GraphicsAPI::None;
    auto* window = WindowManager::CreateWindow(desc);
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