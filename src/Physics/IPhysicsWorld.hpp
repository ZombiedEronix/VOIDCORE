#pragma once
#include <memory>
#include <Vector3.hpp>
#include <Quaternion.hpp>
#include "IPhysicsBody.hpp"

namespace VoidCore::Physics
{
    enum class ShapeType
    {
        Box,
        Sphere,
        Capsule
    };

    class IPhysicsWorld
    {
    public:
        virtual ~IPhysicsWorld() = default;

        virtual void Initialize() = 0;
        virtual void Update(float deltaTime) = 0;

        virtual std::shared_ptr<IPhysicsBody> CreateRigidBody(
            ShapeType shapeType,
            const VoidCore::Vector3 &sizeOrRadius,
            const VoidCore::Vector3 &position,
            const VoidCore::Quaternion &rotation,
            BodyType bodyType,
            float mass = 1.0f) = 0;

        virtual void RemoveRigidBody(std::shared_ptr<IPhysicsBody> body) = 0;
    };
}