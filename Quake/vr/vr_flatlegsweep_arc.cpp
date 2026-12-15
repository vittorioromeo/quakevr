#include "vr_flatlegsweep_internal.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::flatlegsweep
{

[[nodiscard]] Times times()
{
    const float k = 1.f / za::clamp(vr_flat_legsweep_anim_speed.value, 0.25f, 4.f);
    return {za::clamp(vr_flat_legsweep_out_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_legsweep_sweep_time.value, 0.05f, 1.5f) * k,
            za::clamp(vr_flat_legsweep_hold_time.value, 0.f, 1.f) * k,
            za::clamp(vr_flat_legsweep_back_time.value, 0.02f, 1.f) * k};
}

[[nodiscard]] float easeOut(float u, float p)
{
    return 1.f - za::pow(1.f - za::clamp(u, 0.f, 1.f), za::clamp(p, 1.f, 8.f));
}

[[nodiscard]] float easeInOut(float u, float p)
{
    u = za::clamp(u, 0.f, 1.f);
    p = za::clamp(p, 1.f, 8.f);
    return u < 0.5f ? 0.5f * za::pow(2.f * u, p) : 1.f - 0.5f * za::pow(2.f * (1.f - u), p);
}

// The arc for leg `side` (0 the body's left, 1 its right): its start and end, degrees from the facing (left positive).
// A leg starts out to its own side and sweeps across to the other.
void arc(int side, float& from, float& to)
{
    const float s = za::clamp(vr_flat_legsweep_arc_start.value, -45.f, 90.f);
    const float e = za::clamp(vr_flat_legsweep_arc_end.value, -45.f, 120.f);
    from          = side == 1 ? -s : s;
    to            = side == 1 ? e : -e;
}

// How far across the arc the foot is `t` s into the sweep (0..1).
[[nodiscard]] float across(float t, const Times& w)
{
    return t <= w.out ? 0.f : easeInOut((t - w.out) / w.sweep, vr_flat_legsweep_sweep_ease.value);
}

[[nodiscard]] glm::vec3 levelDir(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}
} // namespace qvr::flatlegsweep
