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


#include "RotateScript.hpp"

using namespace VoidCore;
using namespace VoidCore::SceneManagement;


namespace CubeRender
{

    VoidCore::SceneManagement::Scene *BuildScene()
    {
    Scene *editorScene = new Scene();

    Ref<GameObject> camObj = new GameObject();
    camObj->name = "Camera";
    camObj->transform->SetPosition({-1.0f, 1.5f, 0});
    camObj->transform->SetRotation({-15.0f, 0.0f, 0.0f});
    camObj->AddComponent<Camera>();
    
    Ref<Mesh> cubeMesh = ResourceManager::Load<Mesh>("models/Cube.obj");
    Ref<Material> cubeMat = ResourceManager::Load<Material>("materials/Lit.vcmt");
    
    auto texGrid = ResourceManager::GetFile("textures/dark_grid.png");
    
    Texture *tex = new Texture(texGrid.Get()->GetData(), texGrid.Get()->GetSize(), "sss");

    cubeMat->SetTexture(0,tex);

    Ref<GameObject> cubeObj = new GameObject();
    cubeObj->AddComponent<RotateScript>();
    cubeObj->name = "Cube";
    cubeObj->transform->SetPosition(Vector3(2.5,0,0));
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
    
    editorScene->AddGameObject(camObj);
    
    return editorScene;
}
}

int main(int argc, char *argv[])
{
    if (!ResourceManager::MountPak("gamedata.vpak"))
    {
        Debug::LogError("Failed to mount VPAK!");
        return -1;
    }
    
    VoidCore::Core::Engine::Initialize(argc, argv);
    SceneManager::LoadScene(CubeRender::BuildScene(), LoadSceneMode::Single);
    VoidCore::Core::Engine::Run();
    return 0;
}
