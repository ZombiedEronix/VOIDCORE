#include "Engine.h"
#include "GarbageCollector/GC.hpp"
#include <memory>
#include <iostream>
#include "SceneManagement/SceneManager.hpp"
#include "EngineTime.h"
#include "Debug.h"

#include "Loop.hpp"

namespace VoidCore::Core
{
    using namespace VoidCore::SceneManagement;

    void Engine::Initialize()
    {
        if (!isInitialized)
        {
            PrintLogo();
            Debug::Log("Initializing VoidCore (C++20)");
            Loop::Execute(Stage::Initialization);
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
        Loop::Execute(Stage::BeginFrame);
        Loop::Execute(Stage::FixedUpdate);
        Loop::Execute(Stage::Update);
        SceneManager::Update();
        Loop::Execute(Stage::EndFrame);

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
        Loop::Execute(Stage::Shutdown);
        // ResourceManager::Clear();
        Debug::Log("GoodBye!");
    }
}
