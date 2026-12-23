#pragma once
#include <cmath>
#include <algorithm>
#include <limits>
#include <glm/gtc/noise.hpp>

namespace VoidCore
{

    struct Mathf
    {
        static constexpr float PI = 3.14159265358979323846f;
        static constexpr float Deg2Rad = PI / 180.0f;
        static constexpr float Rad2Deg = 180.0f / PI;
        static constexpr float Epsilon = 1e-6f;
        static constexpr float Infinity = std::numeric_limits<float>::infinity();
        static constexpr float NegativeInfinity = -std::numeric_limits<float>::infinity();

        static float Abs(float f) { return std::abs(f); }
        static float Sin(float f) { return std::sin(f); }
        static float Cos(float f) { return std::cos(f); }

        static float Tan(float f) { return std::tan(f); }
        static float Atan2(float y, float x) { return std::atan2(y, x); }
        static float Sqrt(float f) { return std::sqrt(f); }
        static float Pow(float f, float p) { return std::pow(f, p); }
        static float Sign(float f) { return f >= 0.0f ? 1.0f : -1.0f; }

        static float Floor(float f) { return std::floor(f); }
        static float Ceil(float f) { return std::ceil(f); }
        static float Round(float f) { return std::round(f); }
        static int FloorToInt(float f) { return static_cast<int>(std::floor(f)); }
        static int CeilToInt(float f) { return static_cast<int>(std::ceil(f)); }
        static int RoundToInt(float f) { return static_cast<int>(std::round(f)); }

        static float Clamp(float value, float min, float max) { return std::max(min, std::min(value, max)); }
        static int Clamp(int value, int min, int max) { return std::max(min, std::min(value, max)); }
        static float Clamp01(float value) { return Clamp(value, 0.0f, 1.0f); }

        static float Lerp(float a, float b, float t) { return a + (b - a) * Clamp01(t); }
        static float LerpUnclamped(float a, float b, float t) { return a + (b - a) * t; }

        static float InverseLerp(float a, float b, float value)
        {
            return std::abs(b - a) > Epsilon ? Clamp01((value - a) / (b - a)) : 0.0f;
        }

        static float SmoothStep(float from, float to, float t)
        {
            t = Clamp01(t);
            t = -2.0f * t * t * t + 3.0f * t * t;
            return to * t + from * (1.0f - t);
        }

        static float Repeat(float t, float length)
        {
            return Clamp(t - std::floor(t / length) * length, 0.0f, length);
        }

        static float PingPong(float t, float length)
        {
            t = Repeat(t, length * 2.0f);
            return length - std::abs(t - length);
        }

        static float DeltaAngle(float current, float target)
        {
            float delta = Repeat((target - current), 360.0f);
            if (delta > 180.0f)
                delta -= 360.0f;
            return delta;
        }

        static float LerpAngle(float a, float b, float t)
        {
            return a + DeltaAngle(a, b) * Clamp01(t);
        }

        static float MoveTowards(float current, float target, float maxDelta)
        {
            if (std::abs(target - current) <= maxDelta)
                return target;
            return current + Sign(target - current) * maxDelta;
        }

        static float MoveTowardsAngle(float current, float target, float maxDelta)
        {
            float delta = DeltaAngle(current, target);
            if (-maxDelta < delta && delta < maxDelta)
                return target;
            return MoveTowards(current, current + delta, maxDelta);
        }

        static float SmoothDamp(float current, float target, float &currentVelocity, float smoothTime, float deltaTime, float maxSpeed = Infinity)
        {
            smoothTime = std::max(0.0001f, smoothTime);
            float omega = 2.0f / smoothTime;
            float x = omega * deltaTime;
            float exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
            float change = current - target;
            float originalTo = target;

            float maxChange = maxSpeed * smoothTime;
            change = Clamp(change, -maxChange, maxChange);
            target = current - change;

            float temp = (currentVelocity + omega * change) * deltaTime;
            currentVelocity = (currentVelocity - omega * temp) * exp;
            float output = target + (change + temp) * exp;

            if ((originalTo - current > 0.0f) == (output > originalTo))
            {
                output = originalTo;
                currentVelocity = (output - originalTo) / deltaTime;
            }
            return output;
        }

        static float PerlinNoise(float x, float y)
        {
            return glm::perlin(glm::vec2(x, y)) * 0.5f + 0.5f;
        }

        static bool Approximately(float a, float b)
        {
            return std::abs(b - a) < Epsilon;
        }
    };
}
