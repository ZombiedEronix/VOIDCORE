#pragma once
#include "Components/Base/Behaviour.hpp"
#include "EngineTime.h"
#include "GameObject.hpp"
#include "Components/System/Transform.hpp"
#include "Vector3.hpp"

namespace CubeRender
{
    class RotateScript : public Behaviour
    {
    public:
        void Update() override
        {
            static float angle = 0.0f;
            angle += 50.0f * static_cast<float>(Time::GetDeltaTime());
            gameObject->transform->SetRotation(VoidCore::Vector3(0.0f, angle, 0.0f));
        }
    };
}


