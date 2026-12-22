#pragma once
#include <SDL3/SDL.h>
#include <unordered_map>
#include "Vector2.hpp"
#include "KeyCode.hpp"

class Input
{
private:
    static inline std::unordered_map<uint8_t, bool> mouseButtons;
    static inline std::unordered_map<uint8_t, bool> mouseButtonsPressedThisFrame;

    static inline std::unordered_map<KeyCode, bool> keys;
    static inline std::unordered_map<KeyCode, bool> keysPressedThisFrame;

    static inline VoidCore::Vector2 mousePosition{0.0f, 0.0f};
    inline static VoidCore::Vector2 mouseScroll{0.0f};
    static inline VoidCore::Vector2 mouseDelta{0.0f, 0.0f};

public:
    static void NewFrame();

    static void ProcessEvent(const SDL_Event &event);

    static bool IsKeyHeld(KeyCode key);
    static bool IsKeyPressed(KeyCode key);
    
    static VoidCore::Vector2 GetMouseScroll() { return mouseScroll; }
    static VoidCore::Vector2 GetMousePosition() { return mousePosition; }
    static VoidCore::Vector2 GetMouseDelta() { return mouseDelta; }
    static bool IsMouseButtonHeld(int button) { return mouseButtons[button]; } // 1 - Left, 3 - Right (SDL)
};
