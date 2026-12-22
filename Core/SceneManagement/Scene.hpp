#pragma once
#include <vector>
#include "GarbageCollector/Ref.hpp"
#include "GameObject.hpp"
// #include "Graphics/Components/Camera.hpp" // TMP
// #include "Graphics/Components/MeshRenderer.hpp" // TMP

// #include "UI/Components/UICanvas.hpp"

namespace VoidCore::Rendering
{
	class Renderer;
}

namespace VoidCore::Core
{
	class Engine;
}

// namespace VoidCore::Physics
// {
// 	class IPhysicsWorld;
// }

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

		//!!
		// std::vector<UICanvas *> canvases;

		// VoidCore::Physics::IPhysicsWorld *GetPhysicsWorld();

	private:
		/// @brief Updates all active game objects (runs Update, LateUpdate, and cleans up destroyed objects).
		void Update();
		/// @brief Collects render data from all visible objects and UI canvases.
		/// @param renderer Reference to the active renderer.
		void Render(VoidCore::Rendering::Renderer &renderer);
		// VoidCore::Physics::IPhysicsWorld *physicsWorld;

		friend class Object;
		friend class SceneManager;
	};
}