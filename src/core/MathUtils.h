#pragma once
// =====================================================================
//  MathUtils.h  -  small helpers shared by every module.
//  Owner: WP1 (Player, Camera & Core). Header-only: add helpers freely.
//
//  Angle convention (same as the LearnOpenGL camera from the labs):
//    yaw = -90 looks down -Z, yaw = 0 looks down +X, pitch > 0 looks up.
// =====================================================================
#include <glm/glm.hpp>
#include <cmath>

namespace MathUtils
{
    inline float Clamp01(float x) { return x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x); }

    inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }

    // Ease-in-out curve for t in [0,1]: smooth camera flights and fades.
    inline float SmoothStep(float t)
    {
        t = Clamp01(t);
        return t * t * (3.0f - 2.0f * t);
    }

    // Moves `current` toward `target` by at most `maxDelta` (frame-rate independent fades).
    inline float MoveTowards(float current, float target, float maxDelta)
    {
        if (std::fabs(target - current) <= maxDelta) return target;
        return current + (target > current ? maxDelta : -maxDelta);
    }

    // Unit look direction from yaw/pitch in degrees (LearnOpenGL convention, see top).
    inline glm::vec3 DirectionFromYawPitch(float yawDeg, float pitchDeg)
    {
        const float y = glm::radians(yawDeg);
        const float p = glm::radians(pitchDeg);
        return glm::normalize(glm::vec3(std::cos(y) * std::cos(p),
                                        std::sin(p),
                                        std::sin(y) * std::cos(p)));
    }

    // Angle in degrees between two directions (any length). Returns 180 for zero vectors.
    inline float AngleBetweenDeg(const glm::vec3& a, const glm::vec3& b)
    {
        const float la = glm::length(a);
        const float lb = glm::length(b);
        if (la < 1e-6f || lb < 1e-6f) return 180.0f;
        const float c = glm::clamp(glm::dot(a, b) / (la * lb), -1.0f, 1.0f);
        return glm::degrees(std::acos(c));
    }

    // Distance on the floor plane only (ignores height).
    inline float DistanceXZ(const glm::vec3& a, const glm::vec3& b)
    {
        const float dx = a.x - b.x;
        const float dz = a.z - b.z;
        return std::sqrt(dx * dx + dz * dz);
    }

    // Pseudo-random value in [0,1) for any float (deterministic).
    inline float Hash(float n)
    {
        const float s = std::sin(n) * 43758.5453f;
        return s - std::floor(s);
    }

    // Smooth 1D value noise in [-1,1]. Feed it time * speed: camera shake, flicker, sway.
    inline float Noise1D(float x)
    {
        const float i = std::floor(x);
        const float f = x - i;
        const float u = f * f * (3.0f - 2.0f * f);
        return Lerp(Hash(i), Hash(i + 1.0f), u) * 2.0f - 1.0f;
    }
}
