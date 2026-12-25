#include "Platform/IGraphicsContext.hpp"
#include "Window.hpp"
#include <SDL3/SDL.h>

namespace VoidCore::Platform
{
    class SDL3GraphicsContext final : public IGraphicsContext
    {
    public:
        SDL3GraphicsContext(SDL_Window* window, const ContextDesc& desc)
            : m_window(window)
        {
            m_context = SDL_GL_CreateContext(m_window);
            if (m_context)
            {
                SDL_GL_MakeCurrent(m_window, m_context);
                SDL_GL_SetSwapInterval(desc.vsync ? 1 : 0);
            }
        }

        ~SDL3GraphicsContext() override
        {
            if (m_context && SDL_WasInit(SDL_INIT_VIDEO))
            {
                SDL_GL_DestroyContext(m_context);
                m_context = nullptr;
            }
        }

        bool IsValid() const { return m_context != nullptr; }

        void MakeCurrent() override
        {
            if (m_window && m_context)
                SDL_GL_MakeCurrent(m_window, m_context);
        }

        void SwapBuffers() override
        {
            if (m_window)
                SDL_GL_SwapWindow(m_window);
        }

        void SetVSync(bool enabled) override
        {
            SDL_GL_SetSwapInterval(enabled ? 1 : 0);
        }

        void* GetProcAddress(const char* name) const override
        {
            return reinterpret_cast<void*>(SDL_GL_GetProcAddress(name));
        }

    private:
        SDL_Window* m_window = nullptr;
        SDL_GLContext m_context = nullptr;
    };

    // Если в ядре уже есть weak/default реализация CreateGraphicsContext, убери её или переименуй
    std::unique_ptr<IGraphicsContext> CreateGraphicsContext(IWindow* window, const ContextDesc& desc)
    {
        auto* sdlWin = static_cast<Window*>(window);
        if (!sdlWin || !sdlWin->GetSDLWindow())
            return nullptr;

        auto ctx = std::make_unique<SDL3GraphicsContext>(sdlWin->GetSDLWindow(), desc);
        return ctx->IsValid() ? std::move(ctx) : nullptr;
    }
}
