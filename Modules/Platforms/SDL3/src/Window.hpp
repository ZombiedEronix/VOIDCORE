#pragma once
#include "Platform/IWindow.hpp"
#include <SDL3/SDL.h>

namespace VoidCore::Platform {

    class Window final : public IWindow {
    public:
        explicit Window(const WindowDesc& desc);
        ~Window() override;

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        uint32_t GetID() const override;
        void PollEvents() override;
        bool ShouldClose() const override;

        VoidCore::Vector2Int GetSize() const override;
        int GetWidth() const override;
        int GetHeight() const override;

        void Show() override;
        void Hide() override;
        void SetTitle(const std::string& title) override;
        void SetSize(int width, int height) override;
        void SetFullscreen(bool fullscreen) override;

        NativeWindowHandle GetNativeHandle() const override;

        SDL_Window* GetSDLWindow() const { return m_window; }

    private:
        SDL_Window* m_window = nullptr;
        SDL_GLContext m_glContext = nullptr;
        bool m_shouldClose = false;
    };

}
