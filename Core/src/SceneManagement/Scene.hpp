#pragma once
#include <vector>
#include "GarbageCollector/Ref.hpp"
#include "GameObject.hpp"

namespace VoidCore::Core
{
	class Engine;
}

namespace VoidCore::SceneManagement
{
	class Scene
	{
	public:
		void Initialize();

		std::string name = "Scene"; ///< Scene display name
		std::vector<Ref<GameObject>> gameObjects;

		std::vector<Ref<GameObject>> pendingToadd;
		std::vector<Ref<GameObject>> pendingToStart;
		std::vector<Ref<GameObject>> pendingToDestroy;

		/// @brief Adds a game object to the scene.
		/// @param gameObject Pointer to the game object to add.
		void AddGameObject(GameObject *gameObject);

	private:
		/// @brief Updates all active game objects (runs Update, LateUpdate, and cleans up destroyed objects).
		void Update();

		friend class Object;
		friend class SceneManager;
	};
}