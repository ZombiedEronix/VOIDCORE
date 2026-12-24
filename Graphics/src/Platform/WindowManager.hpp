#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "IWindow.hpp"

namespace VoidCore::Platform
{

    std::unique_ptr<IWindow> CreatePlatformWindow(uint32_t id, const WindowDesc &desc);

    class WindowManager
    {
    public:
        static IWindow *CreateWindow(const WindowDesc &desc)
        {
            uint32_t id = ++s_nextId;
            auto win = CreatePlatformWindow(id, desc);

            IWindow *ptr = win.get();
            if (!s_mainWindow)
                s_mainWindow = ptr;
            s_windows.push_back(std::move(win));
            return ptr;
        }

        static void DestroyWindow(IWindow *window)
        {
            if (!window)
                return;
            if (s_mainWindow == window)
                s_mainWindow = nullptr;

            std::erase_if(s_windows, [window](const auto &w)
                          { return w.get() == window; });
            if (!s_mainWindow && !s_windows.empty())
            {
                s_mainWindow = s_windows.front().get();
            }
        }

        static void PollAllEvents()
        {
            for (auto &w : s_windows)
            {
                w->PollEvents();
            }
        }

        static void DestroyAll()
        {
            s_mainWindow = nullptr;
            s_windows.clear();
        }

        static IWindow *GetMainWindow() { return s_mainWindow; }

        static std::vector<std::unique_ptr<IWindow>> &GetAllWindows()
        {
            return s_windows;
        }

    private:
        static inline std::vector<std::unique_ptr<IWindow>> s_windows;
        static inline IWindow *s_mainWindow = nullptr;
        static inline uint32_t s_nextId = 0;
    };
}