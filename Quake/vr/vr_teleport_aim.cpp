// vr_teleport_aim.cpp -- see vr_teleport_aim.hpp.

#include "vr_teleport_aim.hpp"
#include "vr_portals_scene.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "world.h"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec2.hpp>
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::teleport
{
namespace
{
using portals::detail::Side;

constexpr float floorNormal   = 0.75f; // a floor or a gentle slope
constexpr float aimHalfHeight = 12.f; // the aimed box's feet this far under the aim's line (its height is the player's)
constexpr float snapStep      = 12.f; // the snap's search: rings this far apart
constexpr float gateClear     = 1.f;  // his box stands this clear of a teleporter's plane, either side
constexpr float gateFloor     = 8.f;  // a floor met this near the box's touch of the plane is the doorway's: through it
constexpr float gateFrame     = 24.f; // and a wall (a frame, a sill standing out) this near it is the teleporter's own
constexpr float stepUp        = 18.f; // Quake's step
constexpr float gateBelow = 20.f; // the line met this far under an opening (its sill) is aimed into it: the aim starts
                                  // that much under the hand that points it

// A floor under the player's box at `at` within `drop` units: where the box comes down on it.
[[nodiscard]] za::Optional<glm::vec3> floorUnder(
    const AimWorld&  world,
    const glm::vec3& at,
    float            drop,
    const glm::vec3& lo,
    const glm::vec3& hi)
{
    const auto tr = world.move(at, lo, hi, at - glm::vec3{0.f, 0.f, drop}, MOVE_NOMONSTERS);
    if (!tr || tr->startsolid || tr->allsolid || tr->fraction >= 1.f || tr->plane.normal[2] < floorNormal)
    {
        return za::nullOpt;
    }
    return za::makeOptional(worldtrace::endPos(*tr));
}

// The player's box from `from` towards `to`: where it gets, if all the way (a blocked sweep's nearer spots are other
// rings' of the snap's search).
[[nodiscard]] za::Optional<glm::vec3> sweptTo(
    const AimWorld&  world,
    const glm::vec3& from,
    const glm::vec3& to,
    const glm::vec3& lo,
    const glm::vec3& hi)
{
    const auto tr = world.move(from, lo, hi, to, MOVE_NOMONSTERS);
    if (!tr || tr->startsolid || tr->allsolid || tr->fraction < 1.f)
    {
        return za::nullOpt;
    }
    return za::makeOptional(worldtrace::endPos(*tr));
}

[[nodiscard]] bool roomAt(const AimWorld& world, const glm::vec3& at, const glm::vec3& lo, const glm::vec3& hi)
{
    const auto tr = world.move(at, lo, hi, at, MOVE_NOMONSTERS);
    return tr && !tr->startsolid && !tr->allsolid;
}

[[nodiscard]] glm::vec3 turnedZ(const glm::vec3& d, float degrees)
{
    const float r = glm::radians(degrees);
    const float c = za::cos(r), s = za::sin(r);
    return {d.x * c - d.y * s, d.x * s + d.y * c, 0.f};
}

// The landing in the room the sweep `tr` from `start` ended in.
void land(const AimWorld& world, Aim& aim, const glm::vec3& start, const trace_t& tr)
{
    const auto& lo = aim.mins;
    const auto& hi = aim.maxs;
    aim.hit        = worldtrace::endPos(tr) + glm::vec3{0.f, 0.f, -aimHalfHeight - lo.z}; // (his origin: feet the same)
    aim.spot       = aim.hit;
    if (tr.allsolid || tr.fraction >= 1.f)
    {
        return; // (nothing within range: no spot)
    }
    aim.struck = true;
    if (tr.plane.normal[2] >= floorNormal)
    {
        aim.landing = Landing::Valid;
        return;
    }

    // Snapped: the nearest spot he can stand on, his box swept there from the aimed spot (so never through a wall or a
    // grate), then down onto a floor; across in rings round it (eight ways), from the aimed spot's height and from as
    // high as the box rises over it (a ledge's lip aimed at from under it: its top; a pit's wall: its rim). Nearest by
    // the way across (half again away from the player: towards him first) and a quarter of the way up or down (a drop
    // to a wall's foot is near); the rings stop once no further one can be nearer.
    const float most = vr_teleport_snap.value;
    const float drop = vr_teleport_snap_drop.value;
    if (most <= 0.f || drop <= 0.f)
    {
        return;
    }
    glm::vec3 back{start.x - aim.hit.x, start.y - aim.hit.y, 0.f};
    if (glm::length(back) < 1.f)
    {
        back = {tr.plane.normal[0], tr.plane.normal[1], 0.f};
    }
    back             = glm::length(back) > 1e-3f ? glm::normalize(back) : glm::vec3{1.f, 0.f, 0.f};
    glm::vec3 raised = aim.hit;
    if (const auto up = world.move(aim.hit, lo, hi, aim.hit + glm::vec3{0.f, 0.f, most}, MOVE_NOMONSTERS);
        up && !up->startsolid && !up->allsolid)
    {
        raised = worldtrace::endPos(*up);
    }
    const bool  rises   = raised.z - aim.hit.z > snapStep;
    const float turns[] = {0.f, 45.f, -45.f, 90.f, -90.f, 135.f, -135.f, 180.f};
    float       best    = 1e30f;
    for (float r = 0.f; r <= most + 0.01f && best > r; r += snapStep)
    {
        for (int level = 0; level < (rises ? 2 : 1); level++)
        {
            const glm::vec3 from = level == 0 ? aim.hit : raised;
            const float     down = drop + (from.z - aim.hit.z);
            for (const float t : turns)
            {
                if (r == 0.f && (t != 0.f || level > 0))
                {
                    break; // (the aimed spot's own column: once)
                }
                const glm::vec3 way = turnedZ(back, t);
                const auto      at  = r == 0.f ? za::makeOptional(from) : sweptTo(world, from, from + way * r, lo, hi);
                if (!at)
                {
                    continue;
                }
                if (const auto floor = floorUnder(world, *at, down, lo, hi))
                {
                    const float across = glm::length(glm::vec2{floor->x - aim.hit.x, floor->y - aim.hit.y});
                    const float cost   = across * (glm::dot(way, back) < -0.1f ? 1.5f : 1.f) +
                                         0.25f * za::fabs(floor->z - aim.hit.z);
                    if (cost < best)
                    {
                        best        = cost;
                        aim.spot    = *floor;
                        aim.landing = Landing::Snapped;
                    }
                }
            }
        }
    }
}

// His box at `origin` (on the plane) within the opening, as bodyFitsGateAt has it.
[[nodiscard]] bool fitsOpening(const Side& sd, const glm::vec3& origin, const glm::vec3& lo, const glm::vec3& hi)
{
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 corner = origin + glm::vec3{(c & 1) ? hi.x : lo.x, (c & 2) ? hi.y : lo.y, (c & 4) ? hi.z : lo.z};
        const glm::vec3 projected = corner - sd.normal * (glm::dot(sd.normal, corner) - sd.dist);
        if (!onGate(sd, projected, 0.03125f))
        {
            return false;
        }
    }
    return true;
}

// The nearest place on the plane to `at` (his origin there) where his box fits the opening: none, too small for him.
[[nodiscard]] za::Optional<glm::vec3> nearestFit(const Side& sd, const glm::vec3& at, const glm::vec3& lo, const glm::vec3& hi)
{
    const glm::vec3 centre = (sd.mins + sd.maxs) * 0.5f - (lo + hi) * 0.5f;
    glm::vec3       best   = at;
    for (int k = 0; k < 3; k++)
    {
        const float least = sd.mins[k] - lo[k], most = sd.maxs[k] - hi[k];
        best[k] = za::fabs(sd.normal[k]) > 0.5f ? at[k]
                  : least <= most               ? za::min(za::max(at[k], least), most)
                                                : centre[k];
    }
    constexpr int steps = 8; // (a slanting opening: towards its middle till he fits)
    for (int i = 0; i <= steps; i++)
    {
        glm::vec3 p = glm::mix(best, centre, static_cast<float>(i) / steps);
        p -= sd.normal * (glm::dot(sd.normal, p) - sd.dist);
        if (fitsOpening(sd, p, lo, hi))
        {
            return za::makeOptional(p);
        }
    }
    return za::nullOpt;
}

// Whether the sweep `tr` from `s` towards `e` goes through a seamless teleporter: noted in `aim`, `s` and `e` then the
// rest of the aim, from just out of its exit.
[[nodiscard]] bool passesGate(const AimWorld& world, Aim& aim, const trace_t& tr, glm::vec3& s, glm::vec3& e)
{
    const auto&     lo    = aim.mins;
    const auto&     hi    = aim.maxs;
    const glm::vec3 d     = e - s;
    const Side*     gate  = nullptr;
    float           gateT = 2.f, d0 = 0.f;
    glm::vec3       meets{0.f};
    for (const Side& sd : world.gates->sides)
    {
        const float a = glm::dot(sd.normal, s) - sd.dist, b = glm::dot(sd.normal, e) - sd.dist;
        if (a < 0.f || b >= 0.f || a / (a - b) >= gateT)
        {
            continue;
        }
        glm::vec3 at = s + d * (a / (a - b));
        if (za::fabs(sd.normal.z) < 0.5f && at.z < sd.mins.z && at.z >= sd.mins.z - gateBelow)
        {
            at.z = sd.mins.z + 1.f;
        }
        if (!onGate(sd, at, 1.f) || !world.open(sd))
        {
            continue;
        }
        meets = at;
        gate  = &sd;
        gateT = a / (a - b);
        d0    = a;
    }
    if (!gate)
    {
        return false;
    }
    const Side&     sd      = *gate;
    const glm::vec3 size    = hi - lo;
    const float     clear   = 0.5f * glm::dot(glm::abs(sd.normal), size) + gateClear;
    const float     stopped = glm::dot(sd.normal, worldtrace::endPos(tr)) - sd.dist;
    const bool      floor   = tr.fraction < 1.f && tr.plane.normal[2] >= floorNormal;
    if (tr.startsolid || tr.allsolid || (tr.fraction < 1.f && stopped > clear + (floor ? gateFloor : gateFrame)))
    {
        return false; // (it comes down, or is stopped, in front)
    }
    // His origin on the plane: where he fits the opening; one free on all sides he may pass at its edge (crossFits).
    const glm::vec3 toOrigin{0.f, 0.f, -aimHalfHeight - lo.z};
    glm::vec3       in = meets + toOrigin;
    in -= sd.normal * (glm::dot(sd.normal, in) - sd.dist);
    if (const auto fit = nearestFit(sd, in, lo, hi))
    {
        in = *fit;
    }
    else if (!roomAt(world, in, lo, hi) || !roomAt(world, carried(sd, in), lo, hi))
    {
        return false;
    }

    // Seen from the hand's side: the line to where the aimed box is in the opening (or, that a frame's edge hides, to
    // where the aim itself meets it).
    const auto sees = [&](const glm::vec3& at)
    {
        const glm::vec3 none{0.f}, to = at + sd.normal * gateClear;
        const auto      line = world.move(s, none, none, to, MOVE_NOMONSTERS);
        return line && !line->startsolid && glm::distance(worldtrace::endPos(*line), to) <= 1.f;
    };
    if (!sees(in - toOrigin) && !sees(meets))
    {
        return false; // (the opening behind a pillar, a door)
    }

    // He gets there: from where the sweep is stopped (or comes near the plane) to straight in front of the opening,
    // then up to it; a step up where the floor before it is higher than its bottom.
    const float     before  = za::max(stopped, clear);
    const glm::vec3 near_   = tr.fraction < 1.f && stopped >= clear ? worldtrace::endPos(tr)
                              : d0 > clear                          ? s + d * (gateT * (1.f - clear / d0))
                                                                    : s;
    bool            reached = false;
    for (float up = 0.f; up <= stepUp && !reached; up += stepUp / 4.f)
    {
        const glm::vec3 raised = in + glm::vec3{0.f, 0.f, up}, front = raised + sd.normal * before;
        if (up > 0.f && !fitsOpening(sd, raised, lo, hi))
        {
            break;
        }
        if (sweptTo(world, near_ + toOrigin, front, lo, hi) && sweptTo(world, front, raised + sd.normal * clear, lo, hi))
        {
            in      = raised;
            reached = true;
        }
    }
    if (!reached)
    {
        return false;
    }

    // Out of the exit: just clear of its plane, a little on or up where its floor or rubble is in the way.
    const glm::vec3 out = carried(sd, in), ahead = sd.turn * -sd.normal;
    const float     exitClear = 0.5f * glm::dot(glm::abs(ahead), size) + gateClear;
    for (float on = 0.f; on <= 32.f; on += 4.f)
    {
        for (float up = 0.f; up <= stepUp; up += stepUp / 4.f)
        {
            const glm::vec3 at = out + ahead * (exitClear + on) + glm::vec3{0.f, 0.f, up};
            if (!roomAt(world, at, lo, hi))
            {
                continue;
            }
            Passage& p = aim.passages[aim.through++];
            p.side     = static_cast<int>(gate - world.gates->sides.data());
            p.in       = in;
            p.out      = out;
            p.lineIn   = meets;
            p.lineOut  = carried(sd, meets);
            p.turn     = sd.turn;
            s          = at - toOrigin;
            e          = carried(sd, e);
            if (glm::dot(ahead, e - s) <= 0.f)
            {
                e = s; // (the range ends in the doorway)
            }
            return true;
        }
    }
    return false;
}

// Where along `s` to `e` (0..1) the line goes into the box: none, or it begins inside: 2.
[[nodiscard]] float entersBox(const glm::vec3& s, const glm::vec3& e, const glm::vec3& mins, const glm::vec3& maxs)
{
    float first = 0.f, last = 1.f;
    for (int k = 0; k < 3; k++)
    {
        const float d = e[k] - s[k];
        if (za::fabs(d) < 1e-4f)
        {
            if (s[k] < mins[k] || s[k] > maxs[k])
            {
                return 2.f;
            }
            continue;
        }
        const float a = (mins[k] - s[k]) / d, b = (maxs[k] - s[k]) / d;
        first = za::max(first, za::min(a, b));
        last  = za::min(last, za::max(a, b));
    }
    return first <= last && first > 0.f ? first : 2.f;
}

// He comes out of a teleporter as Quake's own puts him.
void takes(const AimWorld& world, Aim& aim, const PlainTeleporter& t)
{
    const auto stands = floorUnder(world, t.dest, 64.f, aim.mins, aim.maxs);
    aim.taken         = true;
    aim.arrive        = stands ? *stands : t.dest;
    aim.arriveYaw     = t.yaw;
}

// Whether the sweep goes into a teleporter that is not seamless: he lands inside it, and Quake's teleport takes him on.
[[nodiscard]] bool takenByPlain(const AimWorld& world, Aim& aim, const trace_t& tr, const glm::vec3& s, const glm::vec3& e)
{
    const PlainTeleporter* into = nullptr;
    float                  at   = 2.f;
    for (const PlainTeleporter& t : world.plain)
    {
        if (const float first = entersBox(s, e, t.mins, t.maxs); first < at)
        {
            into = &t;
            at   = first;
        }
    }
    const float length = glm::distance(s, e);
    if (!into || length < 1.f || at * length > tr.fraction * length + gateFrame)
    {
        return false;
    }
    const glm::vec3 in = s + (e - s) * za::min(tr.fraction, at + aimHalfHeight / length) +
                         glm::vec3{0.f, 0.f, -aimHalfHeight - aim.mins.z};
    if (!roomAt(world, in, aim.mins, aim.maxs))
    {
        return false;
    }
    const auto      floor = floorUnder(world, in, vr_teleport_snap_drop.value, aim.mins, aim.maxs);
    const glm::vec3 spot  = floor ? *floor : in;
    for (int k = 0; k < 3; k++)
    {
        if (spot[k] + aim.mins[k] > into->maxs[k] || spot[k] + aim.maxs[k] < into->mins[k])
        {
            return false; // (over it, or short of it)
        }
    }
    aim.hit = aim.spot = spot;
    aim.struck         = true;
    aim.landing        = Landing::Valid;
    takes(world, aim, *into);
    return true;
}

// Whether his box where he lands is within a step of a seamless teleporter's opening.
[[nodiscard]] bool beforeGate(const portals::detail::GateSet& gates, const Aim& aim)
{
    for (const Side& sd : gates.sides)
    {
        bool near_ = true;
        for (int k = 0; k < 3; k++)
        {
            near_ &= aim.spot[k] + aim.mins[k] <= sd.maxs[k] + gateFrame &&
                     aim.spot[k] + aim.maxs[k] >= sd.mins[k] - gateFrame;
        }
        if (near_)
        {
            return true;
        }
    }
    return false;
}

} // namespace

Aim resolveIn(const AimWorld& world, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& start, const glm::vec3& end)
{
    Aim aim;
    aim.mins    = mins;
    aim.maxs    = maxs;
    glm::vec3 s = start, e = end;
    // The aimed box: the player's width (32 wide: his own narrowed box hosting, vr_hull.hpp moveBox) and height (Quake's
    // hull's, or his crouched box's, from its feet), its feet aimHalfHeight under the line: where it stops, his box fits.
    for (;;)
    {
        const auto tr = world.move(s, {mins.x, mins.y, -aimHalfHeight}, {maxs.x, maxs.y, aimHalfHeight}, e, MOVE_NORMAL);
        if (!tr)
        {
            return aim;
        }
        if (world.gates && aim.through < maxPassages && passesGate(world, aim, *tr, s, e))
        {
            continue;
        }
        if (!takenByPlain(world, aim, *tr, s, e))
        {
            land(world, aim, s, *tr);
            aim.atGate = world.gates && beforeGate(*world.gates, aim);
        }
        return aim;
    }
}

} // namespace qvr::teleport
