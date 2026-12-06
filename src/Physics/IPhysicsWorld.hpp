#pragma once
#include <memory>
#include <glm/glm.hpp>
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
            const glm::vec3 &sizeOrRadius,
            const glm::vec3 &position,
            const glm::quat &rotation,
            BodyType bodyType,
            float mass = 1.0f) = 0;

        virtual void RemoveRigidBody(std::shared_ptr<IPhysicsBody> body) = 0;
    };
}