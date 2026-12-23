#pragma once
#include "../IPhysicsBody.hpp"
#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyID.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace VoidCore::Physics::JoltBackend
{
    class JoltPhysicsBody : public IPhysicsBody
    {
    public:
        JoltPhysicsBody(JPH::PhysicsSystem *physicsSystem, JPH::BodyID bodyID)
            : m_physicsSystem(physicsSystem), m_bodyID(bodyID) {}

        glm::vec3 GetPosition() const override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            JPH::RVec3 pos = bi.GetPosition(m_bodyID);
            return glm::vec3(pos.GetX(), pos.GetY(), pos.GetZ());
        }

        void SetPosition(const glm::vec3 &position) override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            bi.SetPosition(m_bodyID, JPH::RVec3(position.x, position.y, position.z), JPH::EActivation::Activate);
        }

        glm::quat GetRotation() const override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            JPH::Quat rot = bi.GetRotation(m_bodyID);
            return glm::quat(rot.GetW(), rot.GetX(), rot.GetY(), rot.GetZ());
        }

        void SetRotation(const glm::quat &rotation) override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            JPH::Quat rot(rotation.w, rotation.x, rotation.y, rotation.z);
            bi.SetRotation(m_bodyID, rot, JPH::EActivation::Activate);
        }

        void SetLinearVelocity(const glm::vec3 &velocity) override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            bi.SetLinearVelocity(m_bodyID, JPH::Vec3(velocity.x, velocity.y, velocity.z));
        }

        glm::vec3 GetLinearVelocity() const override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            JPH::Vec3 vel = bi.GetLinearVelocity(m_bodyID);
            return glm::vec3(vel.GetX(), vel.GetY(), vel.GetZ());
        }

        BodyType GetBodyType() const override
        {
            JPH::BodyInterface &bi = m_physicsSystem->GetBodyInterface();
            JPH::EMotionType motion = bi.GetMotionType(m_bodyID);
            if (motion == JPH::EMotionType::Static) return BodyType::Static;
            if (motion == JPH::EMotionType::Kinematic) return BodyType::Kinematic;
            return BodyType::Dynamic;
        }

        JPH::BodyID GetBodyID() const { return m_bodyID; }

    private:
        JPH::PhysicsSystem *m_physicsSystem;
        JPH::BodyID m_bodyID;
    };
}
