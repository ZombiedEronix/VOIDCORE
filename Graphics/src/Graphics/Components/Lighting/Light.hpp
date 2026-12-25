#pragma once

#include <glm/glm.hpp>

#include "Components/Base/Component.hpp"
#include "GameObject.hpp"

enum LightType : uint32_t
{
    POINT,
    DIRECTIONAL,
    SPOT,
};

class Light : public Behaviour
{
public:
    LightCommand info;
    LightType type = LightType::DIRECTIONAL;
    float intensive = 1.0f;
    VoidCore::Vector3 color = VoidCore::Vector3(1, 1, 1);
    float radius = 50.0f;

    void Update() override
    {
        info.Position = VoidCore::Vector4(gameObject->transform->GetPosition(), radius);
        info.Color = VoidCore::Vector4(color, intensive);
        info.Rotation = VoidCore::Vector4(gameObject->transform->GetRotation(), static_cast<float>(type));
    }
};
