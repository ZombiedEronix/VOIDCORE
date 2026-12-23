#include "Scene.hpp"
// #include "Graphics/Components/Lighting/Light.hpp"
// #include <tracy/Tracy.hpp>
// #include "Graphics/Renderer.hpp"
// #include "Physics/IPhysicsWorld.hpp"
#include <algorithm>
#include "EngineTime.h"

// #include "Physics/Jolt/JoltPhysicsWorld.hpp"

class GameObject;

using namespace VoidCore::Rendering;
// using namespace VoidCore::Physics;
namespace VoidCore
{
	class Camera;
}

namespace VoidCore::SceneManagement
{
	void Scene::AddGameObject(GameObject *gameObject)
	{
		if (gameObject != nullptr)
		{
			pendingToadd.push_back(gameObject); //!!
		}
	}

	void Scene::Initialize()
	{
		// physicsWorld = new VoidCore::Physics::JoltBackend::JoltPhysicsWorld();
		// physicsWorld->Initialize();
	}

	/// @brief This method updates all GameObject's in scene.
	void Scene::Update()
	{
		//ZoneScopedN("Update Scene");

		if (!pendingToadd.empty())
		{
			//ZoneScopedN("Instantiate Objects");
			auto toAdd = std::move(pendingToadd);
			pendingToadd.clear();

			for (auto &obj : toAdd)
			{
				gameObjects.push_back(obj);
				obj->Awake();
				pendingToStart.push_back(obj);
			}
		}

		if (!pendingToStart.empty())
		{
			//ZoneScopedN("Objects Start()");
			auto toStart = std::move(pendingToStart);
			pendingToStart.clear();

			for (auto &obj : toStart)
			{
				if (!obj->isDestroyed)
				{
					obj->Start();
				}
			}
		}

		if (!gameObjects.empty())
		{
			{
				//ZoneScopedN("Objects Update()");
				for (auto &obj : gameObjects)
				{
					if (!obj->isDestroyed)
					{
						//ZoneTransientN(___objectZone, obj->name.c_str(), true);
						obj->Update();
					}
				}
			}
			{
				//ZoneScopedN("Objects LateUpdate()");
				for (auto &obj : gameObjects)
				{
					if (!obj->isDestroyed)
					{
						//ZoneTransientN(___objectZone, obj->name.c_str(), true);
						obj->LateUpdate();
					}
				}
			}
		}

		if (!pendingToDestroy.empty())
		{
			//ZoneScopedN("Objects Destroy()");
			auto toDestroy = std::move(pendingToDestroy);
			pendingToDestroy.clear();

			for (auto &obj : toDestroy)
			{
				obj->OnDestroy();
			}

			std::erase_if(gameObjects, [](const auto &obj)
						  { return obj->isDestroyed; });
		}


		// physicsWorld->Update(Time::GetDeltaTime());
	}

	// VoidCore::Physics::IPhysicsWorld *Scene::GetPhysicsWorld()
	// {
	// // 	return physicsWorld;
	// }

	void Scene::Render(Renderer &renderer)
	{
		//ZoneScoped;

		// Camera *activeCamera = nullptr;
		// for (GameObject *obj : gameObjects)
		// {
		// 	auto cam = obj->GetComponent<Camera>();
		// 	if (cam)
		// 	{
		// 		activeCamera = cam;
		// 		break;
		// 	}
		// }
		// if (activeCamera)
		// {
		// 	renderer.SetCamera(activeCamera);
		// }

		// for (GameObject *obj : gameObjects)
		// {
		// 	auto light = obj->GetComponent<Light>();
		// 	if (light)
		// 	{
		// 		renderer.SubmitLight(light->info);
		// 	}
		// }

		// for (GameObject *obj : gameObjects)
		// {
		// 	if (activeCamera == nullptr)
		// 		continue;

		// 	MeshRenderer *mr = obj->GetComponent<MeshRenderer>();
		// 	if (!mr || !mr->mesh || !mr->material)
		// 		continue;

		// 	glm::vec3 scale = obj->transform->GetScale();
		// 	float maxScale = std::max({scale.x, scale.y, scale.z});
		// 	float worldRadius = mr->mesh->GetBoundingRadius() * maxScale;

		// 	if (!activeCamera->IsPointInFrustum(obj->transform->GetPosition(), worldRadius))
		// 	{
		// 		continue;
		// 	}

		// 	renderer.Submit(mr->mesh, mr->material, obj->transform->WorldMatrix());
		// }

		// for (GameObject *obj : gameObjects)
		// {
		// 	if (auto *canvas = obj->GetComponent<UICanvas>())
		// 		canvases.push_back(canvas);
		// }

		// std::stable_sort(canvases.begin(), canvases.end(),
		// 				 [](const UICanvas *a, const UICanvas *b)
		// 				 { return a->sortingOrder < b->sortingOrder; });

		// //!!
		// for (UICanvas *canvas : canvases)
		// 	canvas->Render(renderer.GetUIContext(), Window::GetWidth(), Window::GetHeight());
		// canvases.clear();
	}
}