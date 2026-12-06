#pragma once
#include "Entity/Components/Base/Behaviour.hpp"
#include "Entity/Components/System/Transform.hpp"
#include "Physics/IPhysicsWorld.hpp"
#include "Physics/IPhysicsBody.hpp"
#include <memory>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>

#include "Core/SceneManagement/SceneManager.hpp"
namespace VoidCore
{
    class RigidBody : public Behaviour
    {
    public:
        Physics::BodyType bodyType = Physics::BodyType::Dynamic;
        Physics::ShapeType shapeType = Physics::ShapeType::Box;
        glm::vec3 size{1.0f, 1.0f, 1.0f};
        float mass = 1.0f;

        std::shared_ptr<Physics::IPhysicsBody> physicsBody;

        void Awake() override
        {
            VoidCore::Physics::IPhysicsWorld* world = SceneManagement::SceneManager::currentScene->GetPhysicsWorld();

            if (!world || physicsBody) return;

            Transform* transform = gameObject ? gameObject->GetComponent<Transform>() : nullptr;
            glm::vec3 pos = transform ? transform->GetPosition() : glm::vec3(0.0f);
            
            glm::vec3 scale = transform ? transform->GetScale() : glm::vec3(1.0f);
            glm::vec3 actualSize = size * scale;
            glm::vec3 halfExtents = actualSize * 0.5f;

            glm::quat rot = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
            if (transform)
            {
                glm::vec3 eulerRad = glm::radians(transform->GetRotation());
                rot = glm::quat(eulerRad);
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
                        glm::vec3 p = physicsBody->GetPosition();
                        transform->SetPosition(p);

                        glm::quat q = physicsBody->GetRotation();
                        glm::vec3 eulerDeg = glm::degrees(glm::eulerAngles(q));
                        transform->SetRotation(eulerDeg);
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
