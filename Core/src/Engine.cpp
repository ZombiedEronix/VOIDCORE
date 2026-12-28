#include "Engine.h"
#include "GarbageCollector/GC.hpp"
#include <memory>
#include <iostream>
#include "SceneManagement/SceneManager.hpp"
#include "EngineTime.h"
#include "Debug.h"

#include "IModule.hpp"
#include "Assets/ResourceManager.hpp"

namespace VoidCore::Core
{
    using namespace VoidCore::SceneManagement;

    void Engine::Initialize(int argc, char *argv[])
    {
        if (!isInitialized)
        {
            PrintLogo();
            Debug::Log("Initializing VoidCore (C++20)");

            if (!ResourceManager::MountPak("gamedata.vpak"))
            {
                Debug::LogWarning("Failed to mount default 'gamedata.vpak'.");
            }

            ModuleManager::Get().InitializeAll(argc, argv);

            isInitialized = true;
        }
        else
        {
            Debug::LogWarning("Engine is already initialized.");
        }
    }

    void Engine::Run()
    {
        if (isInitialized)
        {
            isRunning = true;

            while (isRunning)
            {
                Update();
            }
        }
    }

    void Engine::Update()
    {
        // ZoneScopedN("Full Frame");
        // Resetting all input values
        // Input::NewFrame();
        Time::Update();

        float dt = static_cast<float>(Time::GetDeltaTime());
        ModuleManager::Get().UpdateAll(dt);

        SceneManager::Update();

        GC::Collect();
    }

    void Engine::PrintLogo()
    {
        std::cout << R"(
+=============================================================+
|                                                             |
|                                                             |
|      _    ______  ________     __________  ____  ______     |
|     | |  / / __ \/  _/ __ \   / ____/ __ \/ __ \/ ____/     |
|     | | / / / / // // / / /  / /   / / / / /_/ / __/        |
|     | |/ / /_/ // // /_/ /  / /___/ /_/ / _, _/ /___        |
|     |___/\____/___/_____/   \____/\____/_/ |_/_____/        |
|                                                             |
|                                                             |
+=============================================================+)"
                  << std::endl;
    }

    void Engine::ShutDown()
    {
        Debug::Log("Engine is shutting down.");
        isRunning = false;
        SceneManager::UnloadScene();

        ModuleManager::Get().ShutdownAll();

        // ResourceManager::Clear();
        Debug::Log("GoodBye!");
    }
}
