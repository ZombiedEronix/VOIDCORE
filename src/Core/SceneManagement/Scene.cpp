#include "Scene.hpp"
#include "Entity/Components/System/Lighting/Light.hpp"
#include <Tracy/tracy/Tracy.hpp>
#include "Graphics/Renderer.hpp"
#include "Physics/IPhysicsWorld.hpp"
#include <algorithm>

class GameObject;

using namespace VoidCore::Rendering;
using namespace VoidCore::Physics;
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
			gameObjects.push_back(gameObject);
		}
	}

	/// @brief This method updates all GameObject's in scene.
	void Scene::Update()
	{
		ZoneScopedN("Update Scene");

		if (gameObjects.empty())
			return;

		{
			ZoneScopedN("Objects Update()");
			for (auto &obj : gameObjects)
			{
				ZoneTransientN(___objectZone, obj->name.c_str(), true);
				obj->Update();
			}
		}
		{
			ZoneScopedN("Objects LateUpdate()");
			for (auto &obj : gameObjects)
			{
				ZoneTransientN(___objectZone, obj->name.c_str(), true);
				obj->LateUpdate();
			}
		}
	}

	VoidCore::Physics::IPhysicsWorld * Scene::GetPhysicsWorld()
	{
			return physicsWorld;
	}

	void Scene::Render(Renderer &renderer)
	{
		ZoneScoped;

		Camera *activeCamera = nullptr;
		for (GameObject *obj : gameObjects)
		{
			auto cam = obj->GetComponent<Camera>();
			if (cam)
			{
				activeCamera = cam;
				break;
			}
		}
		if (activeCamera)
		{
			renderer.SetCamera(activeCamera);
		}

		for (GameObject *obj : gameObjects)
		{
			auto light = obj->GetComponent<Light>();
			if (light)
			{
				renderer.SubmitLight(light->info);
			}
		}

		for (GameObject *obj : gameObjects)
		{
			if (activeCamera == nullptr)
				continue;

			MeshRenderer *mr = obj->GetComponent<MeshRenderer>();
			if (!mr || !mr->mesh || !mr->material)
				continue;

			glm::vec3 scale = obj->transform->GetScale();
			float maxScale = std::max({scale.x, scale.y, scale.z});
			float worldRadius = mr->mesh->GetBoundingRadius() * maxScale;

			if (!activeCamera->IsPointInFrustum(obj->transform->GetPosition(), worldRadius))
			{
				continue;
			}

			renderer.Submit(mr->mesh, mr->material, obj->transform->WorldMatrix());
		}

		for (GameObject *obj : gameObjects)
		{
			if (auto *canvas = obj->GetComponent<UICanvas>())
				canvases.push_back(canvas);
		}

		std::stable_sort(canvases.begin(), canvases.end(),
						 [](const UICanvas *a, const UICanvas *b)
						 { return a->sortingOrder < b->sortingOrder; });

		//!!
		for (UICanvas *canvas : canvases)
			canvas->Render(renderer.GetUIContext(), Window::GetWidth(), Window::GetHeight());
		canvases.clear();
	}
}