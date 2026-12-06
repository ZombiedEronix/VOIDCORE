#pragma once
#include "../IPhysicsWorld.hpp"
#include "NullPhysicsBody.hpp"

namespace VoidCore::Physics::Null
{
    class NullPhysicsWorld : public IPhysicsWorld
    {
    public:
        void Initialize() override {}
        void Update(float deltaTime) override {}

        std::shared_ptr<IPhysicsBody> CreateRigidBody(
            ShapeType shapeType,
            const glm::vec3 &sizeOrRadius,
            const glm::vec3 &position,
            const glm::quat &rotation,
            BodyType bodyType,
            float mass = 1.0f) override
        {
            auto body = std::make_shared<NullPhysicsBody>();
            body->SetPosition(position);
            body->SetRotation(rotation);
            body->SetBodyType(bodyType);
            return body;
        }

        void RemoveRigidBody(std::shared_ptr<IPhysicsBody> body) override {}
    };
}
