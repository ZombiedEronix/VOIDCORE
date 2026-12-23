#pragma once
#include "RigidBody.hpp"

namespace VoidCore
{
    class BoxCollider : public RigidBody
    {
    public:
        BoxCollider()
        {
            shapeType = ShapeType::Box;
        }
    };
}
