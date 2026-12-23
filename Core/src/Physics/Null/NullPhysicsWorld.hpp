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
            const VoidCore::Vector3 &sizeOrRadius,
            const VoidCore::Vector3 &position,
            const VoidCore::Quaternion &rotation,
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
