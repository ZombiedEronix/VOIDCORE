#pragma once

#include <vector>
#include <algorithm>

#include <Matrix4x4.hpp>
#include <Vector3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Components/Base/Component.hpp"

    class Transform : public Component
    {
    protected:
        Transform *parent = nullptr;
        std::vector<Transform *> children;
        mutable VoidCore::Matrix4x4 cachedWorldMatrix{1.0f};
        mutable bool isDirty = true;

        VoidCore::Vector3 Position{0.0f};
        VoidCore::Vector3 Rotation{0.0f};
        VoidCore::Vector3 Scale{1.0f};

    public:
        Transform();

        VoidCore::Vector3 GetForward() const;
        VoidCore::Vector3 GetRight() const;
        VoidCore::Vector3 GetUp() const;

        void SetPosition(const VoidCore::Vector3 &pos);
        void SetRotation(const VoidCore::Vector3 &rot);
        void SetScale(const VoidCore::Vector3 &scl);
        void SetParent(Transform *prnt);
        void SetDirty();

        const Transform *GetParent();
        const std::vector<Transform *> &GetChildren();
        const VoidCore::Vector3 &GetPosition();
        const VoidCore::Vector3 &GetRotation();
        const VoidCore::Vector3 &GetScale();

        VoidCore::Matrix4x4 WorldMatrix() const;
        VoidCore::Matrix4x4 LocalMatrix() const;
    };