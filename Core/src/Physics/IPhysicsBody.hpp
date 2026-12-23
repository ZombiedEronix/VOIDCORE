#pragma once
#include <Vector3.hpp>
#include <Quaternion.hpp>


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

        virtual VoidCore::Vector3 GetPosition() const = 0;
        virtual void SetPosition(const VoidCore::Vector3 &position) = 0;

        virtual VoidCore::Quaternion GetRotation() const = 0;
        virtual void SetRotation(const VoidCore::Quaternion &rotation) = 0;

        virtual void SetLinearVelocity(const VoidCore::Vector3 &velocity) = 0;
        virtual VoidCore::Vector3 GetLinearVelocity() const = 0;

        virtual BodyType GetBodyType() const = 0;
    };
}