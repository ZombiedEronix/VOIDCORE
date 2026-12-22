#pragma once
#include <vector>
#include <memory>
#include <functional>
#include "IWindow.hpp"

namespace VoidCore::Platform {

    class NullWindow final : public IWindow {
    public:
        explicit NullWindow(uint32_t id, const WindowDesc& desc)
            : m_id(id), m_width(desc.width), m_height(desc.height), m_title(desc.title) {}

        uint32_t GetID() const override { return m_id; }
        void PollEvents() override {}
        bool ShouldClose() const override { return false; }

        Vector2Int GetSize() const override { return {m_width, m_height}; }
        int GetWidth() const override { return m_width; }
        int GetHeight() const override { return m_height; }

        void Show() override {}
        void Hide() override {}
        void SetTitle(const std::string& title) override { m_title = title; }
        void SetSize(int w, int h) override { m_width = w; m_height = h; }
        void SetFullscreen(bool) override {}

        NativeWindowHandle GetNativeHandle() const override { return {}; }

    private:
        uint32_t m_id;
        int m_width, m_height;
        std::string m_title;
    };

    class WindowManager {
    public:
        using WindowFactory = std::function<std::unique_ptr<IWindow>(uint32_t id, const WindowDesc&)>;

        static void SetFactory(WindowFactory factory) {
            s_factory = std::move(factory);
        }

        static IWindow* CreateWindow(const WindowDesc& desc) {
            uint32_t id = ++s_nextId;
            std::unique_ptr<IWindow> win = s_factory
                ? s_factory(id, desc)
                : std::make_unique<NullWindow>(id, desc);

            IWindow* ptr = win.get();
            if (!s_mainWindow) s_mainWindow = ptr;
            s_windows.push_back(std::move(win));
            return ptr;
        }

        static void DestroyWindow(IWindow* window) {
            if (!window) return;
            if (s_mainWindow == window) s_mainWindow = nullptr;

            std::erase_if(s_windows, [window](const auto& w) { return w.get() == window; });
            if (!s_mainWindow && !s_windows.empty()) {
                s_mainWindow = s_windows.front().get();
            }
        }

        static void PollAllEvents() {
            for (auto& w : s_windows) {
                w->PollEvents();
            }
        }

        static IWindow* GetMainWindow() { return s_mainWindow; }
        static const std::vector<std::unique_ptr<IWindow>>& GetAllWindows() { return s_windows; }

    private:
        static inline WindowFactory s_factory = nullptr;
        static inline std::vector<std::unique_ptr<IWindow>> s_windows;
        static inline IWindow* s_mainWindow = nullptr;
        static inline uint32_t s_nextId = 0;
    };
}
