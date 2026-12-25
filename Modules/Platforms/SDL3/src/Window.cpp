#include "Window.hpp"
#include <stdexcept>

namespace VoidCore::Platform
{

    Window::Window(const WindowDesc &desc)
    {
        if (!SDL_WasInit(SDL_INIT_VIDEO))
        {
            if (!SDL_Init(SDL_INIT_VIDEO))
            {
                throw std::runtime_error(std::string("Failed to initialize SDL3 video: ") + SDL_GetError());
            }
        }

        SDL_WindowFlags flags = 0;
        if (desc.resizable)
            flags |= SDL_WINDOW_RESIZABLE;
        if (desc.fullscreen)
            flags |= SDL_WINDOW_FULLSCREEN;
        if (desc.hidden)
            flags |= SDL_WINDOW_HIDDEN;

        switch (desc.graphicsAPI)
        {
        case RHI::GraphicsAPI::OpenGL:
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
            SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 1);
            flags |= SDL_WINDOW_OPENGL;
            break;

        case RHI::GraphicsAPI::Vulkan:
            flags |= SDL_WINDOW_VULKAN;
            break;

        default:
            break;
        }

        m_window = SDL_CreateWindow(desc.title.c_str(), desc.width, desc.height, flags);
        if (!m_window)
        {
            throw std::runtime_error(std::string("Failed to create SDL3 window: ") + SDL_GetError());
        }
    }

    Window::~Window()
    {
        if (m_window)
        {
            if (SDL_WasInit(SDL_INIT_VIDEO))
                SDL_DestroyWindow(m_window);
            m_window = nullptr;
        }
    }

    uint32_t Window::GetID() const
    {
        return m_window ? static_cast<uint32_t>(SDL_GetWindowID(m_window)) : 0;
    }

    void Window::PollEvents()
    {
        SDL_Event event;
        const SDL_WindowID myID = SDL_GetWindowID(m_window);

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                m_shouldClose = true;
            }
            else if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == myID)
            {
                m_shouldClose = true;
            }
        }
    }

    bool Window::ShouldClose() const
    {
        return m_shouldClose;
    }

    VoidCore::Vector2Int Window::GetSize() const
    {
        int w = 0, h = 0;
        if (m_window)
        {
            SDL_GetWindowSize(m_window, &w, &h);
        }
        return {w, h};
    }

    int Window::GetWidth() const
    {
        return GetSize().x;
    }

    int Window::GetHeight() const
    {
        return GetSize().y;
    }

    void Window::Show()
    {
        if (m_window)
            SDL_ShowWindow(m_window);
    }

    void Window::Hide()
    {
        if (m_window)
            SDL_HideWindow(m_window);
    }

    void Window::SetTitle(const std::string &title)
    {
        if (m_window)
            SDL_SetWindowTitle(m_window, title.c_str());
    }

    void Window::SetSize(int width, int height)
    {
        if (m_window)
            SDL_SetWindowSize(m_window, width, height);
    }

    void Window::SetFullscreen(bool fullscreen)
    {
        if (m_window)
            SDL_SetWindowFullscreen(m_window, fullscreen);
    }

    NativeWindowHandle Window::GetNativeHandle() const
    {
        NativeWindowHandle handle{};
        if (!m_window)
            return handle;

        SDL_PropertiesID props = SDL_GetWindowProperties(m_window);

#if defined(_WIN32)
        handle.backend = NativeWindowHandle::Backend::Windows;
        handle.window = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
        handle.extra = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HINSTANCE_POINTER, nullptr);

#elif defined(__ANDROID__)
        handle.backend = NativeWindowHandle::Backend::Android;
        handle.window = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, nullptr);
        handle.extra = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_ANDROID_SURFACE_POINTER, nullptr);

#elif defined(__linux__)
        void *waylandDisplay = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
        void *waylandSurface = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);

        if (waylandDisplay && waylandSurface)
        {
            handle.backend = NativeWindowHandle::Backend::Wayland;
            handle.display = waylandDisplay;
            handle.window = waylandSurface;
        }
        else
        {
            void *x11Display = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
            Sint64 x11Window = SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0);

            if (x11Display && x11Window != 0)
            {
                handle.backend = NativeWindowHandle::Backend::X11;
                handle.display = x11Display;
                handle.window = reinterpret_cast<void *>(static_cast<uintptr_t>(x11Window));
            }
        }
#endif

        return handle;
    }

    std::unique_ptr<IWindow> CreatePlatformWindow(uint32_t id, const WindowDesc &desc)
    {
        return std::make_unique<Window>(desc);
    }

} // namespace VoidCore::Platform
