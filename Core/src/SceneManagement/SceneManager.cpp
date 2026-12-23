// #include <tracy/Tracy.hpp>
#include "SceneManager.hpp"
#include "Debug.h"
namespace VoidCore::SceneManagement
{
	using namespace VoidCore::Rendering;
	void SceneManager::LoadScene(Scene *scene, LoadSceneMode loadMode = LoadSceneMode::Single)
	{
		// ZoneScopedN("Load Scene: " <- scene->name);
		Debug::Log("Loading Scene : ", scene->name);

		if (loadMode == LoadSceneMode::Additive)
		{
			Debug::LogError("Loading scene in additing mode is not implemented");
			return;
		}

		if (currentScene != nullptr)
		{
			UnloadScene();
		}

		scene->Initialize();
		currentScene = scene;
	}

	void SceneManager::Update()
	{
		// ZoneScopedN("SceneManager Update Scene");
		if (currentScene != nullptr)
		{
			currentScene->Update();
		}
	}

	void SceneManager::Render(Renderer &renderer)
	{
		// ZoneScopedN("SceneManager Render Scene");
		if (currentScene != nullptr)
		{
			currentScene->Render(renderer);
		}
	}

	void SceneManager::UnloadScene()
	{
		// ZoneScopedN("Unload Scene:" <- currentScene->name);
		if (currentScene != nullptr)
		{
			Debug::Log("Unloading Scene : ", currentScene->name);
			delete currentScene;
			currentScene = nullptr;
		}
	}
}