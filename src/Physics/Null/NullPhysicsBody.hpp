#pragma once
#include "../IPhysicsBody.hpp"

namespace VoidCore::Physics::Null
{
    class NullPhysicsBody : public IPhysicsBody
    {
    public:
        VoidCore::Vector3 GetPosition() const override { return m_position; }
        void SetPosition(const VoidCore::Vector3 &position) override { m_position = position; }

        VoidCore::Quaternion GetRotation() const override { return m_rotation; }
        void SetRotation(const VoidCore::Quaternion &rotation) override { m_rotation = rotation; }

        void SetLinearVelocity(const VoidCore::Vector3 &velocity) override { m_velocity = velocity; }
        VoidCore::Vector3 GetLinearVelocity() const override { return m_velocity; }

        BodyType GetBodyType() const override { return m_bodyType; }
        void SetBodyType(BodyType bodyType) { m_bodyType = bodyType; }

    private:
        VoidCore::Vector3 m_position{0.0f};
        VoidCore::Quaternion m_rotation{1.0f, 0.0f, 0.0f, 0.0f};
        VoidCore::Vector3 m_velocity{0.0f};
        BodyType m_bodyType{BodyType::Static};
    };
}
