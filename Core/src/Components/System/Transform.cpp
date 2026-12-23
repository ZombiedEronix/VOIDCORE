#include "Transform.hpp"
#include "Mathf.hpp"

using namespace VoidCore;

Transform::Transform()
    : Position(0.0f), Rotation(0.0f), Scale(1.0f)
{
}

void Transform::SetDirty()
{
    isDirty = true;
    for (Transform* child : children)
    {
        child->SetDirty();
    }
}

void Transform::SetPosition(const VoidCore::Vector3& pos)
{
    Position = pos;
    SetDirty();
}

void Transform::SetRotation(const VoidCore::Vector3& rot)
{
    Rotation = rot;
    SetDirty();
}

void Transform::SetScale(const VoidCore::Vector3& scl)
{
    Scale = scl;
    SetDirty();
}

void Transform::SetParent(Transform* prnt)
{
    if (parent)
    {
        auto& siblings = parent->children;
        siblings.erase(std::remove(siblings.begin(), siblings.end(), this), siblings.end());
    }

    parent = prnt;

    if (parent)
    {
        parent->children.push_back(this);
    }

    SetDirty();
}

const Transform* Transform::GetParent()
{
    return parent;
}

const std::vector<Transform*>& Transform::GetChildren()
{
    return children;
}

const VoidCore::Vector3& Transform::GetPosition()
{
    return Position;
}

const VoidCore::Vector3& Transform::GetRotation()
{
    return Rotation;
}

const VoidCore::Vector3& Transform::GetScale()
{
    return Scale;
}

VoidCore::Matrix4x4 Transform::WorldMatrix() const
{
    if (isDirty)
    {
        VoidCore::Matrix4x4 local = LocalMatrix();
        if (parent)
        {
            cachedWorldMatrix = parent->WorldMatrix() * local;
        }
        else
        {
            cachedWorldMatrix = local;
        }
        isDirty = false;
    }
    return cachedWorldMatrix;
}

VoidCore::Matrix4x4 Transform::LocalMatrix() const
{
    glm::mat4 model(1.0f);

    model = glm::translate(model, glm::vec3(Position));
    model = glm::rotate(model, Rotation.y * Mathf::Deg2Rad, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, Rotation.x * Mathf::Deg2Rad, glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, Rotation.z * Mathf::Deg2Rad, glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(Scale));

    return VoidCore::Matrix4x4(model);
}

VoidCore::Vector3 Transform::GetForward() const
{
    float pitch = Rotation.x * Mathf::Deg2Rad;
    float yaw   = Rotation.y * Mathf::Deg2Rad;

    VoidCore::Vector3 forward;
    forward.x = Mathf::Cos(yaw) * Mathf::Cos(pitch);
    forward.y = Mathf::Sin(pitch);
    forward.z = Mathf::Sin(yaw) * Mathf::Cos(pitch);

    return forward.Normalized();
}

VoidCore::Vector3 Transform::GetRight() const
{
    return Vector3::Cross(GetForward(), Vector3::Up()).Normalized();
}

VoidCore::Vector3 Transform::GetUp() const
{
    return Vector3::Cross(GetRight(), GetForward()).Normalized();
}
