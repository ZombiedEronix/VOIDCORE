#pragma once
#include <glm/glm.hpp>
#include "Mathf.hpp"
#include "Vector3.hpp"

namespace VoidCore
{

    struct Vector4
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float w = 0.0f;

        constexpr Vector4() = default;
        constexpr Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
        constexpr Vector4(float s) : x(s), y(s), z(s), w(s) {}
        constexpr Vector4(const Vector3 &v, float w = 0.0f) : x(v.x), y(v.y), z(v.z), w(w) {}

        constexpr Vector4(const glm::vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
        constexpr operator glm::vec4() const { return {x, y, z, w}; }
        constexpr operator Vector3() const { return {x, y, z}; }

        static constexpr Vector4 Zero() { return {0.0f, 0.0f, 0.0f, 0.0f}; }
        static constexpr Vector4 One() { return {1.0f, 1.0f, 1.0f, 1.0f}; }

        static Vector4 Min(const Vector4 &a, const Vector4 &b)
        {
            return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z), std::min(a.w, b.w)};
        }

        static Vector4 Max(const Vector4 &a, const Vector4 &b)
        {
            return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z), std::min(a.w, b.w)};
        }

        float SqrMagnitude() const { return glm::dot(glm::vec4(*this), glm::vec4(*this)); }
        float Magnitude() const { return glm::length(glm::vec4(*this)); }

        Vector4 Normalized() const
        {
            float len = Magnitude();
            return len > Mathf::Epsilon ? (*this / len) : Zero();
        }
        void Normalize() { *this = Normalized(); }

        static float Dot(const Vector4 &a, const Vector4 &b)
        {
            return glm::dot(glm::vec4(a), glm::vec4(b));
        }

        static float Distance(const Vector4 &a, const Vector4 &b)
        {
            return glm::distance(glm::vec4(a), glm::vec4(b));
        }

        static Vector4 Lerp(const Vector4 &a, const Vector4 &b, float t)
        {
            return glm::mix(glm::vec4(a), glm::vec4(b), Mathf::Clamp01(t));
        }

        static Vector4 LerpUnclamped(const Vector4 &a, const Vector4 &b, float t)
        {
            return glm::mix(glm::vec4(a), glm::vec4(b), t);
        }

        static Vector4 MoveTowards(const Vector4 &current, const Vector4 &target, float maxDelta)
        {
            Vector4 diff = target - current;
            float sqrDist = diff.SqrMagnitude();
            if (sqrDist == 0.0f || (maxDelta >= 0.0f && sqrDist <= maxDelta * maxDelta))
            {
                return target;
            }
            float dist = Mathf::Sqrt(sqrDist);
            return current + diff / dist * maxDelta;
        }

        constexpr Vector4 operator+(const Vector4 &r) const { return {x + r.x, y + r.y, z + r.z, w + r.w}; }
        constexpr Vector4 operator-(const Vector4 &r) const { return {x - r.x, y - r.y, z - r.z, w - r.w}; }
        constexpr Vector4 operator*(float s) const { return {x * s, y * s, z * s, w * s}; }
        constexpr Vector4 operator/(float s) const { return {x / s, y / s, z / s, w / s}; }
        constexpr Vector4 operator-() const { return {-x, -y, -z, -w}; }

        Vector4 &operator+=(const Vector4 &r)
        {
            x += r.x;
            y += r.y;
            z += r.z;
            w += r.w;
            return *this;
        }
        Vector4 &operator-=(const Vector4 &r)
        {
            x -= r.x;
            y -= r.y;
            z -= r.z;
            w -= r.w;
            return *this;
        }
        Vector4 &operator*=(float s)
        {
            x *= s;
            y *= s;
            z *= s;
            w *= s;
            return *this;
        }
        Vector4 &operator/=(float s)
        {
            x /= s;
            y /= s;
            z /= s;
            w /= s;
            return *this;
        }

        constexpr bool operator==(const Vector4 &r) const { return x == r.x && y == r.y && z == r.z && w == r.w; }
        constexpr bool operator!=(const Vector4 &r) const { return !(*this == r); }
    };

    inline constexpr Vector4 operator*(float s, const Vector4 &v) { return v * s; }
}
