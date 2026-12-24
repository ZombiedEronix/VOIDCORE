#include "JoltPhysicsBody.hpp"
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyInterface.h>

namespace VoidCore::Physics::JoltBackend
{
    JoltPhysicsBody::JoltPhysicsBody(JPH::PhysicsSystem* physicsSystem, JPH::BodyID bodyID)
        : m_physicsSystem(physicsSystem), m_bodyID(bodyID) {}

    VoidCore::Vector3 JoltPhysicsBody::GetPosition() const
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        JPH::RVec3 pos = bi.GetPosition(m_bodyID);
        return VoidCore::Vector3(pos.GetX(), pos.GetY(), pos.GetZ());
    }

    void JoltPhysicsBody::SetPosition(const VoidCore::Vector3& position)
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        bi.SetPosition(m_bodyID, JPH::RVec3(position.x, position.y, position.z), JPH::EActivation::Activate);
    }

    VoidCore::Quaternion JoltPhysicsBody::GetRotation() const
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        JPH::Quat rot = bi.GetRotation(m_bodyID);
        return VoidCore::Quaternion(rot.GetX(), rot.GetY(), rot.GetZ(), rot.GetW());
    }

    void JoltPhysicsBody::SetRotation(const VoidCore::Quaternion& rotation)
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        JPH::Quat rot(rotation.x, rotation.y, rotation.z, rotation.w);
        bi.SetRotation(m_bodyID, rot, JPH::EActivation::Activate);
    }

    void JoltPhysicsBody::SetLinearVelocity(const VoidCore::Vector3& velocity)
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        bi.SetLinearVelocity(m_bodyID, JPH::Vec3(velocity.x, velocity.y, velocity.z));
    }

    VoidCore::Vector3 JoltPhysicsBody::GetLinearVelocity() const
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        JPH::Vec3 vel = bi.GetLinearVelocity(m_bodyID);
        return VoidCore::Vector3(vel.GetX(), vel.GetY(), vel.GetZ());
    }

    BodyType JoltPhysicsBody::GetBodyType() const
    {
        JPH::BodyInterface& bi = m_physicsSystem->GetBodyInterface();
        JPH::EMotionType motion = bi.GetMotionType(m_bodyID);
        if (motion == JPH::EMotionType::Static) return BodyType::Static;
        if (motion == JPH::EMotionType::Kinematic) return BodyType::Kinematic;
        return BodyType::Dynamic;
    }
}
