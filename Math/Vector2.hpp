#pragma once
#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>
#include "Mathf.hpp"

namespace VoidCore
{

    struct Vector2
    {
        float x = 0.0f;
        float y = 0.0f;

        constexpr Vector2() = default;
        constexpr Vector2(float x, float y) : x(x), y(y) {}
        constexpr Vector2(float s) : x(s), y(s) {}

        constexpr Vector2(const glm::vec2 &v) : x(v.x), y(v.y) {}
        constexpr operator glm::vec2() const { return {x, y}; }

        static constexpr Vector2 Zero() { return {0.0f, 0.0f}; }
        static constexpr Vector2 One() { return {1.0f, 1.0f}; }
        static constexpr Vector2 Up() { return {0.0f, 1.0f}; }
        static constexpr Vector2 Down() { return {0.0f, -1.0f}; }
        static constexpr Vector2 Right() { return {1.0f, 0.0f}; }
        static constexpr Vector2 Left() { return {-1.0f, 0.0f}; }

        static Vector2 Min(const Vector2 &a, const Vector2 &b)
        {
            return {std::min(a.x, b.x), std::min(a.y, b.y)};
        }

        static Vector2 Max(const Vector2 &a, const Vector2 &b)
        {
            return {std::max(a.x, b.x), std::max(a.y, b.y)};
        }

        float Magnitude() const { return glm::length(glm::vec2(*this)); }
        float SqrMagnitude() const { return glm::length2(glm::vec2(*this)); }

        Vector2 Normalized() const
        {
            float len = Magnitude();
            return len > Mathf::Epsilon ? (*this / len) : Zero();
        }
        void Normalize() { *this = Normalized(); }

        static float Dot(const Vector2 &a, const Vector2 &b) { return glm::dot(glm::vec2(a), glm::vec2(b)); }
        static float Distance(const Vector2 &a, const Vector2 &b) { return glm::distance(glm::vec2(a), glm::vec2(b)); }
        static Vector2 Lerp(const Vector2 &a, const Vector2 &b, float t) { return glm::mix(glm::vec2(a), glm::vec2(b), Mathf::Clamp01(t)); }

        constexpr Vector2 operator+(const Vector2 &r) const { return {x + r.x, y + r.y}; }
        constexpr Vector2 operator-(const Vector2 &r) const { return {x - r.x, y - r.y}; }
        constexpr Vector2 operator*(float s) const { return {x * s, y * s}; }
        constexpr Vector2 operator/(float s) const { return {x / s, y / s}; }
        constexpr Vector2 operator-() const { return {-x, -y}; }

        Vector2 &operator+=(const Vector2 &r)
        {
            x += r.x;
            y += r.y;
            return *this;
        }
        Vector2 &operator-=(const Vector2 &r)
        {
            x -= r.x;
            y -= r.y;
            return *this;
        }
        Vector2 &operator*=(float s)
        {
            x *= s;
            y *= s;
            return *this;
        }
        constexpr bool operator==(const Vector2 &r) const { return x == r.x && y == r.y; }
        constexpr bool operator!=(const Vector2 &r) const { return !(*this == r); }
    };

    inline constexpr Vector2 operator*(float s, const Vector2 &v) { return v * s; }

}
