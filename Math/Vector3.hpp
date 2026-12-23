#pragma once
#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>
#include "Mathf.hpp"

namespace VoidCore
{
    struct Vector3
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        constexpr Vector3() = default;
        constexpr Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
        constexpr Vector3(float s) : x(s), y(s), z(s) {}

        constexpr Vector3(const glm::vec3 &v) : x(v.x), y(v.y), z(v.z) {}
        constexpr operator glm::vec3() const { return {x, y, z}; }

        static constexpr Vector3 Zero() { return {0.0f, 0.0f, 0.0f}; }
        static constexpr Vector3 One() { return {1.0f, 1.0f, 1.0f}; }
        static constexpr Vector3 Up() { return {0.0f, 1.0f, 0.0f}; }
        static constexpr Vector3 Down() { return {0.0f, -1.0f, 0.0f}; }
        static constexpr Vector3 Right() { return {1.0f, 0.0f, 0.0f}; }
        static constexpr Vector3 Left() { return {-1.0f, 0.0f, 0.0f}; }
        static constexpr Vector3 Forward() { return {0.0f, 0.0f, -1.0f}; }
        static constexpr Vector3 Back() { return {0.0f, 0.0f, 1.0f}; }

        static Vector3 Min(const Vector3 &a, const Vector3 &b)
        {
            return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
        }

        static Vector3 Max(const Vector3 &a, const Vector3 &b)
        {
            return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
        }

        float Magnitude() const { return glm::length(glm::vec3(*this)); }
        float SqrMagnitude() const { return glm::length2(glm::vec3(*this)); }

        Vector3 Normalized() const
        {
            float len = Magnitude();
            return len > Mathf::Epsilon ? (*this / len) : Zero();
        }
        void Normalize() { *this = Normalized(); }

        static float Dot(const Vector3 &a, const Vector3 &b) { return glm::dot(glm::vec3(a), glm::vec3(b)); }
        static Vector3 Cross(const Vector3 &a, const Vector3 &b) { return glm::cross(glm::vec3(a), glm::vec3(b)); }
        static float Distance(const Vector3 &a, const Vector3 &b) { return glm::distance(glm::vec3(a), glm::vec3(b)); }
        static Vector3 Lerp(const Vector3 &a, const Vector3 &b, float t) { return glm::mix(glm::vec3(a), glm::vec3(b), Mathf::Clamp01(t)); }

        constexpr Vector3 operator+(const Vector3 &r) const { return {x + r.x, y + r.y, z + r.z}; }
        constexpr Vector3 operator-(const Vector3 &r) const { return {x - r.x, y - r.y, z - r.z}; }
        constexpr Vector3 operator*(float s) const { return {x * s, y * s, z * s}; }
        constexpr Vector3 operator/(float s) const { return {x / s, y / s, z / s}; }
        constexpr Vector3 operator-() const { return {-x, -y, -z}; }
        constexpr Vector3 operator*(const Vector3 &r) const { return {x * r.x, y * r.y, z * r.z}; }

        Vector3 &operator+=(const Vector3 &r)
        {
            x += r.x;
            y += r.y;
            z += r.z;
            return *this;
        }
        Vector3 &operator-=(const Vector3 &r)
        {
            x -= r.x;
            y -= r.y;
            z -= r.z;
            return *this;
        }
        Vector3 &operator*=(float s)
        {
            x *= s;
            y *= s;
            z *= s;
            return *this;
        }
        constexpr bool operator==(const Vector3 &r) const { return x == r.x && y == r.y && z == r.z; }
        constexpr bool operator!=(const Vector3 &r) const { return !(*this == r); }
    };

    inline constexpr Vector3 operator*(float s, const Vector3 &v) { return v * s; }
}
