#pragma once
#include <cstdint>
#include <string>
#include "Vector2Int.hpp"
#include "Device/RHITypes.hpp"
namespace VoidCore::Platform {

    struct WindowDesc {
        std::string title = "VoidCore Window";
        int width = 1280;
        int height = 720;
        bool resizable = true;
        bool fullscreen = false;
        bool hidden = false;
        RHI::GraphicsAPI graphicsAPI = RHI::GraphicsAPI::OpenGL;
    };

    struct NativeWindowHandle {
        enum class Backend { None, Windows, X11, Wayland, Android };
        
        Backend backend = Backend::None;
        void* display = nullptr;
        void* window  = nullptr;
        void* extra   = nullptr;
    };

    class IWindow {
    public:
        virtual ~IWindow() = default;

        virtual uint32_t GetID() const = 0;
        virtual void PollEvents() = 0;
        virtual bool ShouldClose() const = 0;

        virtual VoidCore::Vector2Int GetSize() const = 0;
        virtual int GetWidth() const = 0;
        virtual int GetHeight() const = 0;
        virtual float GetAspectRatio() const {
            int h = GetHeight();
            return h > 0 ? static_cast<float>(GetWidth()) / static_cast<float>(h) : 1.0f;
        }

        virtual void Show() = 0;
        virtual void Hide() = 0;
        virtual void SetTitle(const std::string& title) = 0;
        virtual void SetSize(int width, int height) = 0;
        virtual void SetFullscreen(bool fullscreen) = 0;

        virtual NativeWindowHandle GetNativeHandle() const = 0;
    };
}
