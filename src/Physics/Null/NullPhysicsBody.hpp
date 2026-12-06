#pragma once
#include "../IPhysicsBody.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace VoidCore::Physics::Null
{
    class NullPhysicsBody : public IPhysicsBody
    {
    public:
        glm::vec3 GetPosition() const override { return m_position; }
        void SetPosition(const glm::vec3 &position) override { m_position = position; }

        glm::quat GetRotation() const override { return m_rotation; }
        void SetRotation(const glm::quat &rotation) override { m_rotation = rotation; }

        void SetLinearVelocity(const glm::vec3 &velocity) override { m_velocity = velocity; }
        glm::vec3 GetLinearVelocity() const override { return m_velocity; }

        BodyType GetBodyType() const override { return m_bodyType; }
        void SetBodyType(BodyType bodyType) { m_bodyType = bodyType; }

    private:
        glm::vec3 m_position{0.0f};
        glm::quat m_rotation{1.0f, 0.0f, 0.0f, 0.0f};
        glm::vec3 m_velocity{0.0f};
        BodyType m_bodyType{BodyType::Static};
    };
}
