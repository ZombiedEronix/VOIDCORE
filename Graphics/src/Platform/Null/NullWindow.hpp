#pragma once
#include "../IWindow.hpp"

namespace VoidCore::Platform::Null
{
    class Window final : public IWindow
    {
    public:
        explicit Window(uint32_t id = 0, const WindowDesc& desc = {})
            : m_id(id), m_size(desc.width, desc.height) {}

        uint32_t GetID() const override { return m_id; }
        void PollEvents() override {}
        bool ShouldClose() const override { return false; }

        VoidCore::Vector2Int GetSize() const override { return m_size; }
        int GetWidth() const override { return m_size.x; }
        int GetHeight() const override { return m_size.y; }

        void Show() override {}
        void Hide() override {}
        void SetTitle(const std::string&) override {}
        void SetSize(int width, int height) override { m_size = { width, height }; }
        void SetFullscreen(bool) override {}

        NativeWindowHandle GetNativeHandle() const override { return {}; }

    private:
        uint32_t m_id = 0;
        VoidCore::Vector2Int m_size{ 1, 1 };
    };
}
