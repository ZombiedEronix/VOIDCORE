#pragma once
#include "Vector2.hpp"

#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>
namespace VoidCore
{
    struct Vector2Int
    {
        int x = 0;
        int y = 0;

        constexpr Vector2Int() = default;
        constexpr Vector2Int(int x, int y) : x(x), y(y) {}
        constexpr Vector2Int(int s) : x(s), y(s) {}

        constexpr Vector2Int(const glm::ivec2 &v) : x(v.x), y(v.y) {}
        constexpr operator glm::ivec2() const { return {x, y}; }
        constexpr operator Vector2() const { return {static_cast<float>(x), static_cast<float>(y)}; }

        static constexpr Vector2Int Zero() { return {0, 0}; }
        static constexpr Vector2Int One() { return {1, 1}; }
        static constexpr Vector2Int Up() { return {0, 1}; }
        static constexpr Vector2Int Down() { return {0, -1}; }
        static constexpr Vector2Int Right() { return {1, 0}; }
        static constexpr Vector2Int Left() { return {-1, 0}; }

        static Vector2Int Min(const Vector2Int &a, const Vector2Int &b)
        {
            return {std::min(a.x, b.x), std::min(a.y, b.y)};
        }

        static Vector2Int Max(const Vector2Int &a, const Vector2Int &b)
        {
            return {std::max(a.x, b.x), std::max(a.y, b.y)};
        }

        constexpr Vector2Int operator+(const Vector2Int &r) const { return {x + r.x, y + r.y}; }
        constexpr Vector2Int operator-(const Vector2Int &r) const { return {x - r.x, y - r.y}; }
        constexpr Vector2Int operator*(int s) const { return {x * s, y * s}; }
        constexpr Vector2Int operator/(int s) const { return {x / s, y / s}; }
        constexpr Vector2Int operator-() const { return {-x, -y}; }

        Vector2Int &operator+=(const Vector2Int &r)
        {
            x += r.x;
            y += r.y;
            return *this;
        }
        Vector2Int &operator-=(const Vector2Int &r)
        {
            x -= r.x;
            y -= r.y;
            return *this;
        }
        constexpr bool operator==(const Vector2Int &r) const { return x == r.x && y == r.y; }
        constexpr bool operator!=(const Vector2Int &r) const { return !(*this == r); }
    };
}