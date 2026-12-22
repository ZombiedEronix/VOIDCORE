#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Vector3.hpp"
#include "Vector4.hpp"
#include "Quaternion.hpp"
#include "Mathf.hpp"

namespace VoidCore {

    struct Matrix4x4 {
        glm::mat4 m{1.0f};

        constexpr Matrix4x4() = default;
        constexpr Matrix4x4(const glm::mat4& mat) : m(mat) {}
        constexpr operator glm::mat4() const { return m; }

        const float* ValuePtr() const { return glm::value_ptr(m); }

        static constexpr Matrix4x4 Identity() { return Matrix4x4(glm::mat4(1.0f)); }
        static constexpr Matrix4x4 Zero()     { return Matrix4x4(glm::mat4(0.0f)); }

        static Matrix4x4 TRS(const Vector3& pos, const Quaternion& rot, const Vector3& scale) {
            glm::mat4 t = glm::translate(glm::mat4(1.0f), glm::vec3(pos));
            glm::mat4 r = glm::mat4_cast(glm::quat(rot));
            glm::mat4 s = glm::scale(glm::mat4(1.0f), glm::vec3(scale));
            return t * r * s;
        }

        static Matrix4x4 Translate(const Vector3& pos) {
            return glm::translate(glm::mat4(1.0f), glm::vec3(pos));
        }

        static Matrix4x4 Rotate(const Quaternion& rot) {
            return glm::mat4_cast(glm::quat(rot));
        }

        static Matrix4x4 Scale(const Vector3& scale) {
            return glm::scale(glm::mat4(1.0f), glm::vec3(scale));
        }

        static Matrix4x4 Perspective(float fovDeg, float aspect, float zNear, float zFar) {
            return glm::perspective(fovDeg * Mathf::Deg2Rad, aspect, zNear, zFar);
        }

        static Matrix4x4 Ortho(float left, float right, float bottom, float top, float zNear, float zFar) {
            return glm::ortho(left, right, bottom, top, zNear, zFar);
        }

        static Matrix4x4 LookAt(const Vector3& eye, const Vector3& center, const Vector3& up = Vector3::Up()) {
            return glm::lookAt(glm::vec3(eye), glm::vec3(center), glm::vec3(up));
        }

        Matrix4x4 Inversed() const { return glm::inverse(m); }
        Matrix4x4 Transposed() const { return glm::transpose(m); }

        Vector3 MultiplyPoint(const Vector3& p) const {
            glm::vec4 res = m * glm::vec4(p.x, p.y, p.z, 1.0f);
            return {res.x, res.y, res.z};
        }

        Vector3 MultiplyVector(const Vector3& v) const {
            glm::vec4 res = m * glm::vec4(v.x, v.y, v.z, 0.0f);
            return {res.x, res.y, res.z};
        }

        Vector4 GetColumn(int index) const { return m[index]; }
        void SetColumn(int index, const Vector4& col) { m[index] = col; }

        Matrix4x4 operator*(const Matrix4x4& r) const { return m * r.m; }
        Vector4 operator*(const Vector4& v) const { return m * glm::vec4(v); }
    };
}
