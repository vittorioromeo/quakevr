// vr_geom.hpp -- small shared geometry helpers (header only): scalars, angles and Quake <-> glm vec3.
// The closest-point helpers that need glm's geometric functions are vr_geom_closest.hpp (depaudit: they
// were most of this header's parse cost in each of its ~230 files).

#pragma once

#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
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

// How many frames at 72 Hz (the rate the game's feel was tuned at) `dt` seconds are.
[[nodiscard]] inline float framesAt72(float dt)
{
    return dt * 72.f;
}

// A smoothing that goes `share` of the way to its target each frame at 72 Hz: its share for a frame of `dt` seconds, so
// that it settles as fast at every frame rate.
[[nodiscard]] inline float shareAt72(float share, float dt)
{
    return 1.f - za::pow(1.f - share, framesAt72(dt));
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

// Sine and cosine the same to the bit on every machine (xplatmath; DEFORMATION.md "Cross-platform math"): the C
// library's differ in the last bit between the PC's (UCRT) and the Quest's (bionic), so a shape's planes made from them
// (a carve's facets, a protected zone's way) would not be the same numbers on both. Only + - * and floor (exact
// everywhere; the build has no FMA contraction: Android/android.cmake), fdlibm's kernels on [-pi/4, pi/4] after a
// Cody-Waite reduction by pi/2: within an ulp or so of the true value for |x| < 1e5 (angles, not big numbers).
inline void portableSinCos(double x, double& s, double& c)
{
    constexpr double invPio2 = 6.36619772367581382433e-01; // 2/pi
    constexpr double pio2Hi  = 1.57079632673412561417e+00; // pi/2's first 33 bits (n * pio2Hi exact)
    constexpr double pio2Lo  = 6.07710050650619224932e-11; // pi/2 - pio2Hi
    const double     n       = za::floor(x * invPio2 + 0.5);
    const double     r       = (x - n * pio2Hi) - n * pio2Lo;
    const double     z       = r * r;
    const double sr = r + (z * r) * (-1.66666666666666324348e-01 +
                                     z * (8.33333333332248946124e-03 +
                                          z * (-1.98412698298579493134e-04 +
                                               z * (2.75573137070700676789e-06 +
                                                    z * (-2.50507602534068634195e-08 + z * 1.58969099521155010221e-10)))));
    const double    cp = z * (4.16666666666666019037e-02 +
                              z * (-1.38888888888741095749e-03 +
                                   z * (2.48015872894767294178e-05 +
                                        z * (-2.75573143513906633035e-07 +
                                             z * (2.08757232129817482790e-09 + z * -1.13596475577881948265e-11)))));
    const double    hz = 0.5 * z;
    const double    w  = 1.0 - hz;
    const double    cr = w + (((1.0 - w) - hz) + z * cp);
    const long long q  = static_cast<long long>(n) & 3;
    s                  = q == 0 ? sr : q == 1 ? cr : q == 2 ? -sr : -cr;
    c                  = q == 0 ? cr : q == 1 ? -sr : q == 2 ? -cr : sr;
}

[[nodiscard]] inline double portableSin(double x)
{
    double s = 0.0, c = 0.0;
    portableSinCos(x, s, c);
    return s;
}

[[nodiscard]] inline double portableCos(double x)
{
    double s = 0.0, c = 0.0;
    portableSinCos(x, s, c);
    return c;
}

} // namespace qvr::geom
