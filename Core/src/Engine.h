#pragma once

namespace VoidCore::Core
{
	class Engine
	{
	public:
		/// @brief Initializes the engine and starts the game cycle.
		static void Run();
		/// @brief Shuts down the engine and stops the cycle by unloading the scenes and clearing all resources.
		static void ShutDown();
		/// @brief Initialize Engine
		static void Initialize(int argc = 0, char* argv[] = nullptr);

		private:
		static inline bool isRunning = false;
		/// @brief Game Loop
		static void Update();

		
		/// @brief Outputs the logo of the game engine in the log outputs.
		static void PrintLogo();

		static inline bool isInitialized;
	};
}