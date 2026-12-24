#include "Engine.h"
#include "GarbageCollector/GC.hpp"
#include <memory>
#include <iostream>
#include "SceneManagement/SceneManager.hpp"
#include "EngineTime.h"
#include "Debug.h"

#include "Loop.hpp"

#include "Platform/WindowManager.hpp"

namespace VoidCore::Core
{
    using namespace VoidCore::SceneManagement;
    // using namespace VoidCore::Rendering;
    void Engine::Run()
    {
        PrintLogo();
        Debug::Log("Initializing VoidCore (C++20)");
        isRunning = true;

        Loop::Execute(Stage::Initialization);

        while (isRunning)
        {
            Update();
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
