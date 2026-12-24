#pragma once
#include <Physics/IPhysicsBody.hpp>
#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyID.h>

namespace JPH {
    class PhysicsSystem;
}

namespace VoidCore::Physics::JoltBackend
{
    class JoltPhysicsBody : public IPhysicsBody
    {
    public:
        JoltPhysicsBody(JPH::PhysicsSystem* physicsSystem, JPH::BodyID bodyID);
        ~JoltPhysicsBody() override = default;

        VoidCore::Vector3 GetPosition() const override;
        void SetPosition(const VoidCore::Vector3& position) override;

        VoidCore::Quaternion GetRotation() const override;
        void SetRotation(const VoidCore::Quaternion& rotation) override;

        void SetLinearVelocity(const VoidCore::Vector3& velocity) override;
        VoidCore::Vector3 GetLinearVelocity() const override;

        BodyType GetBodyType() const override;

        JPH::BodyID GetBodyID() const { return m_bodyID; }

    private:
        JPH::PhysicsSystem* m_physicsSystem;
        JPH::BodyID m_bodyID;
    };
}
