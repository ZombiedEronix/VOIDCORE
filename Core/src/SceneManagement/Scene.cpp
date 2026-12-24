#include "Scene.hpp"
#include <algorithm>
#include "EngineTime.h"
#include "Debug.h"

#include "Physics/IPhysicsWorld.hpp"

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
	}

	/// @brief This method updates all GameObject's in scene.
	void Scene::Update()
	{
		// ZoneScopedN("Update Scene");

		if (!pendingToadd.empty())
		{
			// ZoneScopedN("Instantiate Objects");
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
			// ZoneScopedN("Objects Start()");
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
				// ZoneScopedN("Objects Update()");
				for (auto &obj : gameObjects)
				{
					if (!obj->isDestroyed)
					{
						// ZoneTransientN(___objectZone, obj->name.c_str(), true);
						obj->Update();
					}
				}
			}
			{
				// ZoneScopedN("Objects LateUpdate()");
				for (auto &obj : gameObjects)
				{
					if (!obj->isDestroyed)
					{
						// ZoneTransientN(___objectZone, obj->name.c_str(), true);
						obj->LateUpdate();
					}
				}
			}
		}

		if (!pendingToDestroy.empty())
		{
			// ZoneScopedN("Objects Destroy()");
			auto toDestroy = std::move(pendingToDestroy);
			pendingToDestroy.clear();

			for (auto &obj : toDestroy)
			{
				obj->OnDestroy();
			}

			std::erase_if(gameObjects, [](const auto &obj)
						  { return obj->isDestroyed; });
		}
	}
}