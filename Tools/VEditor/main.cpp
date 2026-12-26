#include "Engine.h"

#include "SceneManagement/SceneManager.hpp"
#include "SceneManagement/Scene.hpp"

#include "GameObject.hpp"
#include "Assets/ResourceManager.hpp"
#include <Debug.h>

#include "Graphics/Components/MeshRenderer.hpp"
#include "Graphics/Components/Camera.hpp"
#include "Graphics/Mesh.hpp"
#include "Graphics/Material.hpp"
#include "Assets/Texture.hpp"
#include "Graphics/Vertex.hpp"

using namespace VoidCore;
using namespace VoidCore::SceneManagement;

VoidCore::SceneManagement::Scene *BuildScene()
{
    Scene *editorScene = new Scene();
    editorScene->name = "EditorScene";

    Ref<GameObject> camObj = new GameObject();
    camObj->name = "EditorCamera";
    camObj->transform->SetPosition({0.0f, 2.0f, -5.0f});
    camObj->transform->SetRotation({0.0f, 45.0f, 0.0f});
    camObj->AddComponent<Camera>();

    Ref<Mesh> cubeMesh = ResourceManager::Load<Mesh>("models/Cube.obj");
    Ref<Material> cubeMat = ResourceManager::Load<Material>("materials/Lit.vcmt");
    cubeMat->SetTexture(0, Texture::GetWhiteTexture().Get());

    Vector3 positions[] = {
        {0.0f, 0.0f, 0.0f},
        {2.0f, 0.0f, 2.0f},
        {-2.0f, 0.0f, 2.0f},
        {0.0f, 2.0f, 2.0f},
        {0.0f, -2.0f, 2.0f}};

    for (int i = 0; i < 5; ++i)
    {
        Ref<GameObject> cubeObj = new GameObject();
        cubeObj->name = "CubeObject_" + std::to_string(i);
        cubeObj->transform->SetPosition(positions[i]);
        cubeObj->transform->SetScale({1.0f, 1.0f, 1.0f});

        MeshRenderer *meshr = cubeObj->AddComponent<MeshRenderer>();
        if (cubeMesh)
        {
            meshr->SetMesh(cubeMesh.Get());
        }

        if (cubeMat)
        {
            meshr->material = cubeMat;
        }

        editorScene->AddGameObject(cubeObj);
    }

    editorScene->AddGameObject(camObj);

    return editorScene;
}

int main(int argc, char *argv[])
{
    if (!ResourceManager::MountPak("gamedata.vpak"))
    {
        Debug::LogError("Failed to mount VPAK!");
        return -1;
    }

    VoidCore::Core::Engine::Initialize(argc, argv);
    SceneManager::LoadScene(BuildScene(), LoadSceneMode::Single);
    VoidCore::Core::Engine::Run();
    return 0;
}
