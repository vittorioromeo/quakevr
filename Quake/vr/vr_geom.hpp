// vr_geom.hpp -- small shared geometry helpers (header only): scalars, angles and Quake <-> glm vec3.
// The closest-point helpers that need glm's geometric functions are vr_geom_closest.hpp (depaudit: they
// were most of this header's parse cost in each of its ~230 files).

#pragma once

#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"

#include <glm/vec3.hpp>

namespace qvr::geom
{

// Float pi and degrees-to-radians factor (the 3.14159265f every file used to spell out).
inline constexpr float pi  = 3.14159265f;
inline constexpr float deg = pi / 180.f;

// Quake's world up (+z).
inline constexpr glm::vec3 up{0.f, 0.f, 1.f};

// A Quake vec3_t / float[3] as a glm::vec3, and back.
// NOLINTBEGIN(clang-analyzer-security.ArrayBound): a vec3_t: 3 floats (a glm .x passed as one)
[[nodiscard]] inline glm::vec3 vec(const float* v)
{
    // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): callers pass a vec3_t
    return {v[0], v[1], v[2]};
}

inline void store(const glm::vec3& g, float* out)
{
    out[0] = g.x;
    out[1] = g.y;
    out[2] = g.z;
}
// NOLINTEND(clang-analyzer-security.ArrayBound)

// An angle in degrees wrapped to [-180, 180] (rounds to the nearest turn; any finite input, no loop).
[[nodiscard]] inline float wrap180(float a)
{
    return a - za::round(a / 360.f) * 360.f;
}

// The shortest signed yaw turn from `from` to `to`, degrees.
[[nodiscard]] inline float yawDelta(float to, float from)
{
    return wrap180(to - from);
}

// The yaw (degrees) of a direction's horizontal part, 0 along +x.
[[nodiscard]] inline float yawOf(const glm::vec3& dir)
{
    return za::atan2(dir.y, dir.x) * 57.295779513082320876798154814105f; // glm::degrees' factor, as a float
}

// Tracking space (x right, y up, -z forward) to Quake space (x forward, y left, z up).
[[nodiscard]] inline glm::vec3 quakeFromTracking(const glm::vec3& v)
{
    return {-v.z, -v.x, v.y};
}

// Smoothstep of t clamped to [0, 1]: 3t^2 - 2t^3.
[[nodiscard]] inline float smooth01(float t)
{
    t = za::clamp(t, 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

// Smoothstep of x between edges e0 and e1 (clamped); the edge width is at least `minWidth` (default: as given).
[[nodiscard]] inline float smoothstep(float e0, float e1, float x, float minWidth = -3.4e38f)
{
    return smooth01((x - e0) / za::max(e1 - e0, minWidth));
}

// `now` moved towards `target` by the exponential approach 1 - exp(-dt / tau).
[[nodiscard]] inline float approachExp(float now, float target, float dt, float tau)
{
    return now + (target - now) * (1.f - za::exp(-dt / tau));
}

// `value` (with its `rate`, per second) eased toward `target` by a critically damped spring that covers 95% of a step
// in `time` seconds (no overshoot; 1 - (1 + x) e^-x = 0.95 at x = 4.74). Nothing happens for dt <= 0.
inline void easeCritical(float& value, float& rate, float target, float time, float dt)
{
    if (dt <= 0.f)
    {
        return;
    }
    const float omega = 4.74f / za::max(0.01f, time);
    const float x     = value - target;
    const float temp  = (rate + omega * x) * dt;
    const float decay = za::exp(-omega * dt);
    rate              = (rate - omega * temp) * decay;
    value             = target + (x + temp) * decay;
}

} // namespace qvr::geom
