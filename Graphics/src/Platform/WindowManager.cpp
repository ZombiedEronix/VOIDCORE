#include "WindowManager.hpp"

#include <Loop.hpp>
#include <Engine.h>

namespace VoidCore::Platform
{
    static void OnWindowBeginFrame()
    {
        auto &windows = WindowManager::GetAllWindows();
        if (windows.empty())
            return;

        WindowManager::PollAllEvents();

        if (IWindow *mainWin = WindowManager::GetMainWindow())
        {
            if (mainWin->ShouldClose())
            {
                VoidCore::Core::Engine::ShutDown();
                return;
            }
        }

        std::erase_if(windows, [](const auto &w)
                      { return w && w->ShouldClose(); });
    }

    static void OnWindowShutdown()
    {
        WindowManager::DestroyAll();
    }
    
    VOID_HOOK_STAGE(VoidCore::Stage::BeginFrame, 10, VoidCore::Platform::OnWindowBeginFrame);
    VOID_HOOK_STAGE(VoidCore::Stage::Shutdown, 100, VoidCore::Platform::OnWindowShutdown);
}
