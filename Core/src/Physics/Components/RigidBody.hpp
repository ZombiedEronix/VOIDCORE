#pragma once
#include "Components/Base/Behaviour.hpp"
#include "Components/System/Transform.hpp"
#include "Physics/IPhysicsWorld.hpp"
#include "Physics/IPhysicsBody.hpp"
#include "SceneManagement/SceneManager.hpp"
#include <memory>

namespace VoidCore
{
    class RigidBody : public Behaviour
    {
    public:
        Physics::BodyType bodyType = Physics::BodyType::Dynamic;
        Physics::ShapeType shapeType = Physics::ShapeType::Box;
        VoidCore::Vector3 size{1.0f, 1.0f, 1.0f};
        float mass = 1.0f;

        std::shared_ptr<Physics::IPhysicsBody> physicsBody;

        void Awake() override
        {
            VoidCore::Physics::IPhysicsWorld* world = SceneManagement::SceneManager::currentScene->GetPhysicsWorld();

            if (!world || physicsBody) return;

            Transform* transform = gameObject ? gameObject->GetComponent<Transform>() : nullptr;
            VoidCore::Vector3 pos = transform ? transform->GetPosition() : VoidCore::Vector3::Zero();
            
            VoidCore::Vector3 scale = transform ? transform->GetScale() : VoidCore::Vector3::One();
            VoidCore::Vector3 actualSize = { size.x * scale.x, size.y * scale.y, size.z * scale.z };
            VoidCore::Vector3 halfExtents = actualSize * 0.5f;

            VoidCore::Quaternion rot = VoidCore::Quaternion::Identity();
            if (transform)
            {
                rot = VoidCore::Quaternion::Euler(transform->GetRotation());
            }

            physicsBody = world->CreateRigidBody(shapeType, halfExtents, pos, rot, bodyType, mass);
        }

        void Update() override
        {
            if (physicsBody)
            {
                Transform* transform = gameObject ? gameObject->GetComponent<Transform>() : nullptr;
                if (transform)
                {
                    if (bodyType == Physics::BodyType::Dynamic)
                    {
                        transform->SetPosition(physicsBody->GetPosition());

                        VoidCore::Quaternion q = physicsBody->GetRotation();
                        transform->SetRotation(q.EulerAngles());
                    }
                    else
                    {
                        physicsBody->SetPosition(transform->GetPosition());
                    }
                }
            }
        }
    };
}
