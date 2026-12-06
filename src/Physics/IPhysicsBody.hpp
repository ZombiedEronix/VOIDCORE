#pragma once
#include <glm/glm.hpp>

namespace VoidCore::Physics
{
    enum class BodyType
    {
        Static,
        Dynamic,
        Kinematic
    };

    class IPhysicsBody
    {
    public:
        virtual ~IPhysicsBody() = default;

        virtual glm::vec3 GetPosition() const = 0;
        virtual void SetPosition(const glm::vec3 &position) = 0;

        virtual glm::quat GetRotation() const = 0;
        virtual void SetRotation(const glm::quat &rotation) = 0;

        virtual void SetLinearVelocity(const glm::vec3 &velocity) = 0;
        virtual glm::vec3 GetLinearVelocity() const = 0;

        virtual BodyType GetBodyType() const = 0;
    };
}