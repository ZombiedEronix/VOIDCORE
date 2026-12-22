#pragma once
#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>
#include "Vector3.hpp"

namespace VoidCore
{
    struct Vector3Int
    {
        int x = 0;
        int y = 0;
        int z = 0;

        constexpr Vector3Int() = default;
        constexpr Vector3Int(int x, int y, int z) : x(x), y(y), z(z) {}
        constexpr Vector3Int(int s) : x(s), y(s), z(s) {}

        constexpr Vector3Int(const glm::ivec3 &v) : x(v.x), y(v.y), z(v.z) {}
        constexpr operator glm::ivec3() const { return {x, y, z}; }
        constexpr operator Vector3() const { return {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)}; }

        static constexpr Vector3Int Zero() { return {0, 0, 0}; }
        static constexpr Vector3Int One() { return {1, 1, 1}; }

        constexpr Vector3Int operator+(const Vector3Int &r) const { return {x + r.x, y + r.y, z + r.z}; }
        constexpr Vector3Int operator-(const Vector3Int &r) const { return {x - r.x, y - r.y, z - r.z}; }
        constexpr Vector3Int operator*(int s) const { return {x * s, y * s, z * s}; }
        constexpr Vector3Int operator/(int s) const { return {x / s, y / s, z / s}; }
        constexpr Vector3Int operator-() const { return {-x, -y, -z}; }

        Vector3Int &operator+=(const Vector3Int &r)
        {
            x += r.x;
            y += r.y;
            z += r.z;
            return *this;
        }
        Vector3Int &operator-=(const Vector3Int &r)
        {
            x -= r.x;
            y -= r.y;
            z -= r.z;
            return *this;
        }
        constexpr bool operator==(const Vector3Int &r) const { return x == r.x && y == r.y && z == r.z; }
        constexpr bool operator!=(const Vector3Int &r) const { return !(*this == r); }
    };
}