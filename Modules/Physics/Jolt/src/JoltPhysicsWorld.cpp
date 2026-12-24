#include "JoltPhysicsWorld.hpp"
#include "JoltPhysicsBody.hpp"

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>

#include <stdexcept>
#include <thread>
#include <algorithm>

namespace VoidCore::Physics::JoltBackend
{
    JoltPhysicsWorld::~JoltPhysicsWorld()
    {
        if (m_physicsSystem)
        {
            m_physicsSystem.reset();
            JPH::UnregisterTypes();
            delete JPH::Factory::sInstance;
            JPH::Factory::sInstance = nullptr;
        }
    }

    void JoltPhysicsWorld::Initialize()
    {
        JPH::RegisterDefaultAllocator();

        JPH::Factory::sInstance = new JPH::Factory();

        JPH::RegisterTypes();

        const unsigned int numThreads = std::max(1u, std::thread::hardware_concurrency() - 1);
        m_jobSystem = std::make_unique<JPH::JobSystemThreadPool>(
            JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, numThreads
        );

        m_tempAllocator = std::make_unique<JPH::TempAllocatorImpl>(10 * 1024 * 1024); // 10 MB

        m_physicsSystem = std::make_unique<JPH::PhysicsSystem>();

        constexpr JPH::uint cMaxBodies = 65536;
        constexpr JPH::uint cNumBodyMutexes = 0;
        constexpr JPH::uint cMaxBodyPairs = 65536;
        constexpr JPH::uint cMaxContactConstraints = 10240;

        m_physicsSystem->Init(
            cMaxBodies, cNumBodyMutexes, cMaxBodyPairs, cMaxContactConstraints,
            m_broadPhaseLayerInterface, m_objectVsBroadPhaseLayerFilter, m_objectVsObjectLayerFilter
        );
    }

    void JoltPhysicsWorld::Update(float deltaTime)
    {
        if (!m_physicsSystem) return;

        constexpr int cCollisionSteps = 1;
        m_physicsSystem->Update(deltaTime, cCollisionSteps, m_tempAllocator.get(), m_jobSystem.get());
    }

    std::shared_ptr<IPhysicsBody> JoltPhysicsWorld::CreateRigidBody(
        ShapeType shapeType,
        const VoidCore::Vector3& sizeOrRadius,
        const VoidCore::Vector3& position,
        const VoidCore::Quaternion& rotation,
        BodyType bodyType,
        float mass)
    {
        JPH::ShapeRefC shape;

        switch (shapeType)
        {
        case ShapeType::Box:
        {
            JPH::BoxShapeSettings boxSettings(JPH::Vec3(sizeOrRadius.x, sizeOrRadius.y, sizeOrRadius.z));
            shape = boxSettings.Create().Get();
            break;
        }
        case ShapeType::Sphere:
        {
            JPH::SphereShapeSettings sphereSettings(sizeOrRadius.x);
            shape = sphereSettings.Create().Get();
            break;
        }
        case ShapeType::Capsule:
        {
            // sizeOrRadius.x = radius, sizeOrRadius.y = halfHeight
            JPH::CapsuleShapeSettings capsuleSettings(sizeOrRadius.y, sizeOrRadius.x);
            shape = capsuleSettings.Create().Get();
            break;
        }
        }

        JPH::EMotionType joltMotion = JPH::EMotionType::Static;
        JPH::ObjectLayer joltLayer = Layers::NON_MOVING;

        if (bodyType == BodyType::Dynamic)
        {
            joltMotion = JPH::EMotionType::Dynamic;
            joltLayer = Layers::MOVING;
        }
        else if (bodyType == BodyType::Kinematic)
        {
            joltMotion = JPH::EMotionType::Kinematic;
            joltLayer = Layers::MOVING;
        }

        JPH::RVec3 joltPos(position.x, position.y, position.z);
        JPH::Quat joltRot(rotation.x, rotation.y, rotation.z, rotation.w);

        JPH::BodyCreationSettings creationSettings(
            shape, joltPos, joltRot, joltMotion, joltLayer
        );

        if (bodyType == BodyType::Dynamic)
        {
            creationSettings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateMassAndInertia;
            creationSettings.mMassPropertiesOverride.mMass = mass;
        }

        JPH::BodyInterface& bodyInterface = m_physicsSystem->GetBodyInterface();
        JPH::BodyID bodyID = bodyInterface.CreateAndAddBody(creationSettings, JPH::EActivation::Activate);

        if (bodyID.IsInvalid())
        {
            throw std::runtime_error("Failed to create Jolt physics body!");
        }

        return std::make_shared<JoltPhysicsBody>(m_physicsSystem.get(), bodyID);
    }

    void JoltPhysicsWorld::RemoveRigidBody(std::shared_ptr<IPhysicsBody> body)
    {
        if (!body) return;
        auto joltBody = std::dynamic_pointer_cast<JoltPhysicsBody>(body);
        if (joltBody)
        {
            JPH::BodyInterface& bodyInterface = m_physicsSystem->GetBodyInterface();
            JPH::BodyID id = joltBody->GetBodyID();
            bodyInterface.RemoveBody(id);
            bodyInterface.DestroyBody(id);
        }
    }
}
