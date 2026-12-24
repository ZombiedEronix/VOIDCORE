#pragma once
#include <Physics/IPhysicsWorld.hpp>
#include "JoltLayerFilters.hpp"
#include <memory>

namespace JPH {
    class PhysicsSystem;
    class JobSystemThreadPool;
    class TempAllocatorImpl;
}

namespace VoidCore::Physics::JoltBackend
{
    class JoltPhysicsWorld : public IPhysicsWorld
    {
    public:
        JoltPhysicsWorld() = default;
        ~JoltPhysicsWorld() override;

        void Initialize() override;
        void Update(float deltaTime) override;

        std::shared_ptr<IPhysicsBody> CreateRigidBody(
            ShapeType shapeType,
            const VoidCore::Vector3& sizeOrRadius,
            const VoidCore::Vector3& position,
            const VoidCore::Quaternion& rotation,
            BodyType bodyType,
            float mass = 1.0f) override;

        void RemoveRigidBody(std::shared_ptr<IPhysicsBody> body) override;

    private:
        BPLayerInterfaceImpl m_broadPhaseLayerInterface;
        ObjectVsBroadPhaseLayerFilterImpl m_objectVsBroadPhaseLayerFilter;
        ObjectLayerPairFilterImpl m_objectVsObjectLayerFilter;

        std::unique_ptr<JPH::PhysicsSystem> m_physicsSystem;
        std::unique_ptr<JPH::JobSystemThreadPool> m_jobSystem;
        std::unique_ptr<JPH::TempAllocatorImpl> m_tempAllocator;
    };
}
