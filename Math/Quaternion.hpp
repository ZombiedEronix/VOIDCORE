#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Vector3.hpp"
#include "Mathf.hpp"

namespace VoidCore
{
    struct Quaternion
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float w = 1.0f;

        constexpr Quaternion() = default;
        constexpr Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

        Quaternion(const glm::quat &q) : x(q.x), y(q.y), z(q.z), w(q.w) {}
        operator glm::quat() const { return glm::quat(w, x, y, z); }

        static constexpr Quaternion Identity() { return {0.0f, 0.0f, 0.0f, 1.0f}; }

        static Quaternion Euler(float pitchDeg, float yawDeg, float rollDeg)
        {
            glm::vec3 rad(pitchDeg * Mathf::Deg2Rad, yawDeg * Mathf::Deg2Rad, rollDeg * Mathf::Deg2Rad);
            return glm::quat(rad);
        }

        static Quaternion Euler(const Vector3 &eulerDeg)
        {
            return Euler(eulerDeg.x, eulerDeg.y, eulerDeg.z);
        }

        Vector3 EulerAngles() const
        {
            glm::vec3 rad = glm::eulerAngles(glm::quat(*this));
            return {rad.x * Mathf::Rad2Deg, rad.y * Mathf::Rad2Deg, rad.z * Mathf::Rad2Deg};
        }

        static Quaternion AngleAxis(float angleDeg, const Vector3 &axis)
        {
            return glm::angleAxis(angleDeg * Mathf::Deg2Rad, glm::normalize(glm::vec3(axis)));
        }

        static Quaternion LookRotation(const Vector3 &forward, const Vector3 &up = Vector3::Up())
        {
            return glm::quatLookAt(glm::normalize(glm::vec3(forward)), glm::normalize(glm::vec3(up)));
        }

        static Quaternion Slerp(const Quaternion &a, const Quaternion &b, float t)
        {
            return glm::slerp(glm::quat(a), glm::quat(b), Mathf::Clamp01(t));
        }

        Quaternion Normalized() const
        {
            return glm::normalize(glm::quat(*this));
        }

        Quaternion operator*(const Quaternion &r) const
        {
            return glm::quat(*this) * glm::quat(r);
        }

        Vector3 operator*(const Vector3 &v) const
        {
            return glm::quat(*this) * glm::vec3(v);
        }
    };
}
