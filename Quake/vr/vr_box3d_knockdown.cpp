#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_box3d.hpp"
#include "vr_progs.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragdoll_server.hpp"
#include "vr_ragpose.hpp"
#include "vr_trace_server.hpp"
#include "vr_geom.hpp"
// vr_box3d_knockdown.cpp -- knockdowns: recoveries and getting up (the pose fit, the stand spot) and the stagger,
// topple, shove and get-up API.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in
// vr_box3d_internal.hpp.

#include "vr_box3d_internal.hpp"
#include "vr_mgroups.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_flatkick.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "tunables/vr_tunables_foegrab.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_core.h"

namespace box3d::detail
{
namespace
{
// ----------------------------------------------------------------------------
// Knockdowns (vr_knockdown; QC vr_knockdown.qc; Combat > Knockdowns). A shove can knock a living monster with a rig down:
// the QC makes it touchable and not solid, .vr_knockdown 1, and its ragdoll is made at once (ragdollKnockdown) from the
// frame it is drawn in, its gun welded in its hand. It is a ragdoll as a dead one is (hit on its
// limbs, grabbed, pushed, thrown; killed there, it simply stays one: its gun goes, the QC drops it). To get up
// (ragdollGetUp) the QC names the frame its get-up starts from (its own fall-and-rise frames' lowest, or a death's last
// to play backwards; two to choose from): the frame is fitted to how the body lies (its turn about the vertical and
// where, by its joints; the pelvis's tilt picks between two), room to stand is looked for there and around it
// (vr_knockdown_search: never through a wall, a floor or a ceiling), the hands holding it let go, and its parts go. Its
// last pose is then blended into the animation as it plays (vr_knockdown_blend: a Recovery, published as a ragdoll is
// until the blend is done).

// Bone `b` of `rig` animated in frame pose `pose`, for an entity at `origin` turned by `turn`: p_world = rot * (scale *
// p_rest) + pos, as the ragdolls' bodies.
void animatedBone(const ragdoll::Rig& rig,
                  int                 pose,
                  int                 b,
                  const glm::quat&    turn,
                  const glm::vec3&    origin,
                  float               scale,
                  glm::quat&          rot,
                  glm::vec3&          pos)
{
    glm::quat r;
    glm::vec3 t;
    ragdoll::bonePose(rig, pose, b, r, t);
    rot = glm::normalize(turn * r);
    pos = origin + turn * (t * scale);
}
} // namespace

// The getting-up monsters' poses, after each step: their ragdolls' last blended into their animation (its frames lerped
// as the client lerps them), published as ragdolls; done, the animated model is drawn again.
void updateRecoveries()
{
    for (za::SizeT i = 0; i < world->recoveries.size();)
    {
        Recovery&   rec = world->recoveries[i];
        edict_t*    ent = rec.num < qcvm->num_edicts ? EDICT_NUM(rec.num) : nullptr;
        const float t = static_cast<float>((qcvm->time - rec.start) / za::max(static_cast<double>(rec.duration), 1e-3));
        const bool  knocked = ent && !ent->free && knockedDown(ent);
        if (!ent || ent->free || modelOf(ent) != rec.rig->model || ent->v.health <= 0.f || knocked || t >= 1.f)
        {
            if (!knocked && !isRagdollSlot(rec.num))
            {
                ragdoll::server::unpublish(rec.num);
            }
            world->recoveries.eraseAt(i);
            continue;
        }
        // Its frames lerped as the client lerps them once it is drawn animated again, by the server's times: from the
        // think that set the frame (due at the last step: the step's thinks run between its time and the next step's) to
        // the next, and to the time of the message it is drawn at. (The lerp from this step's time over the get-up's
        // interval lagged by a step: each frame's end was skipped, and in bullet time, the thinks slowed, it held still.)
        const int    frame = static_cast<int>(ent->v.frame);
        const double now   = qcvm->time + host_frametime;
        if (frame != rec.frame)
        {
            rec.prevFrame = rec.frame < 0 ? frame : rec.frame;
            rec.frame     = frame;
            rec.changed   = rec.due > qcvm->time && rec.due <= now ? rec.due : qcvm->time;
        }
        rec.due                  = ent->v.nextthink;
        const double    interval = rec.due > rec.changed
                                       ? rec.due - rec.changed
                                       : 0.1 / za::clamp(static_cast<double>(vr_knockdown_getup_speed.value) *
                                                             za::max(mgroups::value(ent, mgroups::Param::GetUp), 0.1f),
                                                         0.1,
                                                         10.0); // (its monster group's Get-Up Speed)
        const float     lerp     = za::clamp(static_cast<float>((now - rec.changed) / interval), 0.f, 1.f);
        const int       pose1    = ragdoll::poseOfFrame(rec.rig->model, rec.prevFrame),
                        pose2    = ragdoll::poseOfFrame(rec.rig->model, rec.frame);
        const glm::quat turn     = glm::angleAxis(glm::radians(ent->v.angles[1]), glm::vec3{0.f, 0.f, 1.f});
        const glm::vec3 origin   = vec(ent->v.origin);
        // Blend from the last published pose. As the animated target moves past a half-turn from
        // the initial pose, restarting a shortest-arc slerp there would flip the weapon in one tick.
        // Consume this tick's share of the remaining blend, preserving smooth01 for a static target.
        const float progress = smooth01(t);
        const float w = rec.blended < 1.f ? za::clamp((progress - rec.blended) / (1.f - rec.blended), 0.f, 1.f) : 1.f;
        rec.blended   = progress;
        auto& rot     = rec.rot;
        auto& pos     = rec.pos;
        for (int b = 0; b < rec.count; b++)
        {
            const za::SizeT k = static_cast<za::SizeT>(b);
            glm::quat       r1, r2;
            glm::vec3       p1, p2;
            animatedBone(*rec.rig, pose1, b, turn, origin, rec.scale, r1, p1);
            animatedBone(*rec.rig, pose2, b, turn, origin, rec.scale, r2, p2);
            const glm::quat ar        = glm::slerp(r1, r2, lerp);
            const glm::vec3 pivot     = rec.rig->bones[b].pivot * rec.scale;
            const glm::vec3 fromPivot = rec.rot[k] * pivot + rec.pos[k];
            const glm::vec3 toPivot   = glm::mix(r1 * pivot + p1, r2 * pivot + p2, lerp);
            rot[k]                    = glm::normalize(glm::slerp(rec.rot[k], ar, w));
            pos[k]                    = glm::mix(fromPivot, toPivot, w) - rot[k] * pivot;
#ifndef QVR_NO_TESTS
            if (vr_knockdown_debug.value >= 4.f)
                ragactive::traceRiseBone(rec.num, now, "blend", rec.rig->bones[b], rec.scale, rot[k], pos[k]);
#endif
        }
        ragdoll::server::publish(rec.num,
                                 rec.rig,
                                 rec.count,
                                 rot.data(),
                                 pos.data(),
                                 rec.scale,
                                 qcvm->time + host_frametime,
                                 0,
                                 0,
                                 limbsBleed(ent, rec.since),
                                 false);
        i++;
    }
}

namespace
{
// Lying the other way up from frame `pose`, `r` rolls over about its spine first (ragactive::beginRise): its joints
// `at` (their middle `middle`) turned to where the roll will leave them. Fitted as it lay, its left where the frame has
// its right, the frame's turn came out up to 90 degrees off its spine, and it was spun round as it rose.
void rolledOver(const RagdollBodies&                     r,
                int                                      pose,
                ragactive::RollOver                      rolls,
                const glm::vec3&                         middle,
                za::Array<glm::vec3, ragdoll::maxBones>& at,
                int                                      count)
{
    int chest = 0;
    for (int b = 0; b < r.count; b++)
    {
        chest = r.rig->bones[b].role == modelmeta::BoneRole::Chest ? b : chest;
    }
    glm::quat q;
    glm::vec3 t;
    ragdoll::bonePose(*r.rig, pose, chest, q, t);
    const b3BodyId  body   = r.body[static_cast<za::SizeT>(chest)];
    const glm::vec3 front  = fromB3(b3Body_GetTransform(body).q) * glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 spine  = glmv(b3Body_GetWorldCenter(body)) - glmv(b3Body_GetWorldCenter(r.body[0]));
    const float     wanted = (q * glm::vec3{1.f, 0.f, 0.f}).z;
    const float     angle  = ragactive::rollOverAngle(front, spine, wanted, rolls);
    if (angle == 0.f)
    {
        return;
    }
    const glm::quat turn = glm::angleAxis(angle, ragactive::rollOverAxis(spine, rolls));
    for (int i = 0; i < count; i++)
    {
        glm::vec3& p = at[static_cast<za::SizeT>(i)];
        p            = middle + turn * (p - middle);
    }
}

// How well frame `frame` of `rig`, turned by `yaw` (out) about the vertical and put at `origin` (out), fits ragdoll `r`
// as it lies: its joints' places (a 2D fit of the turn, their middles matched) and the pelvis's turn. Lower is better.
[[nodiscard]] float fitFrame(const RagdollBodies& r, int frame, float& yaw, glm::vec3& origin)
{
    const ragdoll::Rig&                     rig  = *r.rig;
    const int                               pose = ragdoll::poseOfFrame(rig.model, frame);
    za::Array<glm::vec3, ragdoll::maxBones> model{}, worldP{};
    int                                     n = 0;
    glm::vec3                               cm{0.f}, cw{0.f};
    for (int b = 0; b < r.count; b++)
    {
        if (rig.bones[b].joint == ragdoll::Joint::Loose || partCut(r, b))
        {
            continue;
        }
        glm::quat ar;
        glm::vec3 at;
        ragdoll::bonePose(rig, pose, b, ar, at);
        const b3WorldTransform xf         = b3Body_GetTransform(r.body[static_cast<za::SizeT>(b)]);
        const glm::vec3        pivot      = rig.bones[b].pivot * r.scale;
        model[static_cast<za::SizeT>(n)]  = ar * pivot + at * r.scale;
        worldP[static_cast<za::SizeT>(n)] = fromB3(xf.q) * pivot + world->toU(xf.p);
        cm += model[static_cast<za::SizeT>(n)];
        cw += worldP[static_cast<za::SizeT>(n)];
        n++;
    }
    if (n == 0)
    {
        return 1e30f;
    }
    cm /= static_cast<float>(n);
    cw /= static_cast<float>(n);
    if (const ActiveClass* c = activeClassOf(EDICT_NUM(r.num)); c && c->rolls != ragactive::RollOver::Farthest)
    {
        rolledOver(r, pose, c->rolls, cw, worldP, n);
    }
    float sc = 0.f, cc = 0.f;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 m = model[static_cast<za::SizeT>(i)] - cm, w = worldP[static_cast<za::SizeT>(i)] - cw;
        cc += m.x * w.x + m.y * w.y;
        sc += m.x * w.y - m.y * w.x;
    }
    yaw                  = za::atan2(sc, cc);
    const glm::quat turn = glm::angleAxis(yaw, glm::vec3{0.f, 0.f, 1.f});
    float           err  = 0.f;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 d = turn * (model[static_cast<za::SizeT>(i)] - cm) - (worldP[static_cast<za::SizeT>(i)] - cw);
        err += glm::dot(d, d);
    }
    err /= static_cast<float>(n);
    origin = cw - turn * cm;
    // The pelvis's turn as drawn against the frame's (a body on its back or on its front).
    glm::quat pr;
    glm::vec3 pt;
    ragdoll::bonePose(rig, pose, 0, pr, pt);
    const glm::quat drawn          = fromB3(b3Body_GetTransform(r.body[0]).q);
    const float     c              = za::clamp(za::abs(glm::dot(glm::normalize(turn * pr), drawn)), 0.f, 1.f);
    const float     angle          = 2.f * za::acos(c);
    constexpr float unitsPerRadian = 12.f;
    return err + (angle * unitsPerRadian) * (angle * unitsPerRadian);
}
} // namespace

// Where a monster of box mins..maxs can stand near `at` (its middle there), its ragdoll lying from `from` (its pelvis):
// `at`, else around it, out to `range` units in rings; each place reached from `from` without crossing a wall, on a
// floor within a step of the one under the body (never one above or below it), its box clear (of the world, monsters
// and players). False if none.
// Lying in water, slime or lava (NOTES.md vrstart_2026-10-09_17-55-49: a knockdown floating in deep water never got up;
// one over the bottom stood on it, under water, and drowned): a floor anywhere under the place, with its eyes out of
// the liquid there, reached over the body (from up to 96 units over it: out over a pool's edge or onto a quay), out to
// `range` (a get-up's: where it stands up, near the body; archive/ROUND22.md, "Carried into water: no snap back") or, `range` 0
// (a swimmer's goal: livingSwim), vr_knockdown_water_search: shallow water's bottom or the bank (a get-up searching that
// far stood up on the bank it had been carried from, 190 units off). `anywhere` (QC: no such place for a while): the box
// clear at the body or around it, floor or none (it stands up in the liquid, a walking monster again, and sinks).
[[nodiscard]] bool standSpot(
    edict_t*         ent,
    const glm::vec3& from,
    const glm::vec3& at,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    float            range,
    glm::vec3&       out,
    StandQuery       query,
    int*             cursor,
    edict_t**        floorEntity)
{
    const auto point = [](const glm::vec3& a, const glm::vec3& b, edict_t* pass)
    { return worldtrace::serverLine(a, b, pass); };
    const auto wetAt    = [](const glm::vec3& p) { return worldtrace::isLiquid(worldtrace::serverLiquidContents(p)); };
    const auto boxClear = [&](const glm::vec3& c)
    {
        vec3_t        o{c.x, c.y, c.z};
        vec3_t        lo{mins.x, mins.y, mins.z}, hi{maxs.x, maxs.y, maxs.z};
        const trace_t box = SV_Move(o, lo, hi, o, MOVE_NORMAL, ent);
        return !box.startsolid && !box.allsolid;
    };
    const glm::vec3 eye  = from + glm::vec3{0.f, 0.f, 2.f};
    constexpr float step = 8.f;
    if (query == StandQuery::Anywhere)
    {
        const glm::vec3 base{at.x, at.y, from.z - (mins.z + maxs.z) * 0.5f};
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
        for (float radius = 0.f; radius <= za::max(range, 0.f) + 0.01f; radius += step)
        {
            const int dirs = radius > 0.f ? za::clamp(static_cast<int>(glm::two_pi<float>() * radius / step), 8, 32) : 1;
            for (int d = 0; d < dirs; d++)
            {
                const float     a = glm::two_pi<float>() * static_cast<float>(d) / static_cast<float>(dirs);
                const glm::vec3 c = base + glm::vec3{za::cos(a), za::sin(a), 0.f} * radius;
                if (point(eye, glm::vec3{c.x, c.y, eye.z}, ent).fraction >= 1.f)
                {
                    // (Lying on a pool's bottom, the box about its pelvis reaches into the floor: lifted out of it.)
                    for (const float lift : {0.f, 8.f, 16.f, 24.f, 32.f})
                    {
                        const glm::vec3 o = c + glm::vec3{0.f, 0.f, lift};
                        if (boxClear(o))
                        {
                            out = o;
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }
    const int resume = cursor ? *cursor : 0;
    if (cursor)
        *cursor = 0;
    if (wetAt(eye) || wetAt(from))
    {
        // Over the body: up to 96 units (vrstart's island stands 56 over its sea), under the ceiling.
        const trace_t   up = point(eye, eye + glm::vec3{0.f, 0.f, 96.f}, ent);
        const glm::vec3 top{eye.x, eye.y, up.endpos[2] - 1.f};
        const trace_t   down   = point(eye, eye - glm::vec3{0.f, 0.f, 1024.f}, ent);
        const float     bottom = down.fraction < 1.f ? down.endpos[2] : eye.z - 1024.f;
        const float     eyes   = (maxs.z - mins.z) * 0.8f;          // (over its feet: a monster's eyes, about)
        int walls = 0, noFloor = 0, deep = 0, high = 0, noRoom = 0; // (vr_knockdown_debug 2: why each place wasn't)
        const auto tryWet = [&](const glm::vec3& c)
        {
            const glm::vec3 over{c.x, c.y, top.z};
            if (point(top, over, ent).fraction < 1.f)
            {
                ++walls;
                return false; // (a wall between, over the body)
            }
            const trace_t tr = point(over, glm::vec3{c.x, c.y, bottom - 32.f}, ent);
            if (tr.fraction >= 1.f || tr.plane.normal[2] < 0.7f)
            {
                ++noFloor;
                return false;
            }
            const glm::vec3 floor{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
            if (wetAt(floor + glm::vec3{0.f, 0.f, eyes}))
            {
                ++deep;
                return false; // (its head under: deep here)
            }
            if (query != StandQuery::Shore && floor.z > from.z + za::max(vr_knockdown_water_climb.value, 0.f))
            {
                ++high;
                return false; // (a get-up's: a bank far over its body, carried down there; it swims up to it first)
            }
            // (On a slope, the box over the point meets the slope: up to a step higher, it falls onto it.)
            for (const float lift : {0.25f, 6.f, 12.f, 18.f})
            {
                const glm::vec3 o{c.x, c.y, floor.z - mins.z + lift};
                if (boxClear(o))
                {
                    out = o;
                    return true;
                }
            }
            ++noRoom;
            return false;
        };
        const auto report = [&](bool found)
        {
            if (vr_knockdown_debug.value >= 2.f)
            {
                Con_Printf(
                    "knockdown: %d in a liquid at %.0f %.0f %.0f (over it to %.0f, its bottom %.0f): %s; places with a "
                    "wall between %d, no floor %d, too deep %d, too high %d, no room %d\n",
                    NUM_FOR_EDICT(ent),
                    from.x,
                    from.y,
                    from.z,
                    top.z,
                    bottom,
                    found ? "a floor found" : "none",
                    walls,
                    noFloor,
                    deep,
                    high,
                    noRoom);
            }
            return found;
        };
        if (!resume && tryWet(at))
        {
            return report(true);
        }
        const float wetRange  = za::max(range, 0.f);
        int         candidate = 0;
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
        for (float radius = step; radius <= wetRange + 0.01f; radius += radius < 48.f ? step : 2.f * step)
        {
            const int dirs = za::clamp(static_cast<int>(glm::two_pi<float>() * radius / step), 8, 32);
            for (int d = 0; d < dirs; d++)
            {
                if (cursor)
                {
                    if (candidate++ < resume)
                        continue;
                    if (candidate > resume + 32)
                    {
                        *cursor = candidate - 1;
                        return false;
                    }
                }
                const float a = glm::two_pi<float>() *
                                (static_cast<float>(d) + (static_cast<int>(radius / step) % 2 ? 0.5f : 0.f)) /
                                static_cast<float>(dirs);
                if (tryWet(at + glm::vec3{za::cos(a), za::sin(a), 0.f} * radius))
                {
                    return report(true);
                }
            }
        }
        return report(false);
    }
    // The floor under the body.
    trace_t     down   = point(eye, eye - glm::vec3{0.f, 0.f, 128.f}, ent);
    const float floorZ = down.fraction < 1.f ? down.endpos[2] : from.z - 24.f;
    const float height = eye.z;
    // A slope up to vr_knockdown_getup_slope is floor to stand on (archive/ROUND22.md, "Knocked down on a slope":
    // enforcers slid down a ramp and never got up: the box over the point met the slope, no room anywhere). Steeper:
    // none (it slides on; the QC's forced get-up, vr_knockdown_getup_force, stands it up anywhere at last).
    const float steepest = glm::radians(za::clamp(vr_knockdown_getup_slope.value, 0.f, 60.f));
    const float flattest = za::cos(steepest + glm::radians(1.f)); // (a degree over: a map's 30 is 30.03)
    const float corner   = glm::length(glm::vec2{za::max(-mins.x, maxs.x), za::max(-mins.y, maxs.y)});
    int         walls = 0, noFloor = 0, noRoom = 0; // (vr_knockdown_debug 2: why each place wasn't)
    const auto  tryAt = [&](const glm::vec3& c)
    {
        const glm::vec3 level{c.x, c.y, height};
        if (point(eye, level, ent).fraction < 1.f)
        {
            ++walls;
            return false; // (a wall between)
        }
        const trace_t tr = point(level, level - glm::vec3{0.f, 0.f, height - floorZ + 32.f}, ent);
        if (tr.fraction >= 1.f || tr.plane.normal[2] < flattest || za::abs(tr.endpos[2] - floorZ) > 24.f)
        {
            ++noFloor;
            return false; // (no floor near the body's: a ledge, a drop, a step too high, too steep)
        }
        // (On a slope its box over the point meets the slope uphill: lifted clear by as much as its corner rises,
        // about; it settles onto the slope.)
        const float nz   = za::clamp(tr.plane.normal[2], 0.05f, 1.f);
        const float rise = corner * za::sqrt(za::max(1.f - nz * nz, 0.f)) / nz;
        const float most = rise > 0.5f ? rise + 1.f : 0.25f; // (level: as before, at its floor)
        for (float lift = 0.25f;; lift = za::min(lift + 4.f, most))
        {
            const glm::vec3 o{c.x, c.y, tr.endpos[2] - mins.z + lift};
            if (boxClear(o))
            {
                out = o;
                if (floorEntity)
                    *floorEntity = tr.ent;
                return true;
            }
            if (lift >= most)
            {
                ++noRoom;
                return false;
            }
        }
    };
    if (tryAt(at))
    {
        return true;
    }
    if (query == StandQuery::Shore)
        return false; // surfacing during a search must not trigger the full dry-land sweep
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float radius = step; radius <= za::max(range, 0.f) + 0.01f; radius += step)
    {
        const int dirs = za::clamp(static_cast<int>(glm::two_pi<float>() * radius / step), 8, 32);
        for (int d = 0; d < dirs; d++)
        {
            const float a = glm::two_pi<float>() *
                            (static_cast<float>(d) + (static_cast<int>(radius / step) % 2 ? 0.5f : 0.f)) /
                            static_cast<float>(dirs);
            if (tryAt(at + glm::vec3{za::cos(a), za::sin(a), 0.f} * radius))
            {
                return true;
            }
        }
    }
    if (vr_knockdown_debug.value >= 2.f)
    {
        Con_Printf(
            "knockdown: %d no place to stand: its pelvis at %.0f %.0f %.0f, the floor under it %.0f%s, the fit at %.0f %.0f; "
            "places with a wall between %d, no floor near its own %d, no room %d\n",
            NUM_FOR_EDICT(ent),
            from.x,
            from.y,
            from.z,
            floorZ,
            down.fraction < 1.f ? "" : " (none: 24 under it)",
            at.x,
            at.y,
            walls,
            noFloor,
            noRoom);
    }
    return false;
}
// flatgrabhands (his note 2026-11-30: "handslot: mismatch: off hand holds monster_knight, kind 2, its kind 1"): a living
// monster's ragdoll handed back (handBack: a knight held down past vr_knockdown's longest, risen in the hands; a stagger
// recovered) lets go of the hands holding it (destroyBody: their grabs), but the players' hand slots (QC vr_carry.qc: the
// thing and its kind, VR_HOLD_RAGDOLL) still held it until the next W_Frame's VR_Ragdoll_HandFrame let go; the
// PlayerPreThink before it checked the slot (VR_Hand_Check) and found the monster no ragdoll (VR_HOLD_PROP): the mismatch
// line, every time, both hands, in VR as in flat play. Now the slot lets go with the grab, as VR_Hand_Release writes it (the
// thing world, its kind VR_HOLD_NONE); the hold's other state (flat Grab's hand bits) follows the empty slot.
void releaseHandSlots(edict_t* ent)
{
    const FieldOffsets& f    = fields();
    const int           prog = EDICT_TO_PROG(ent);
    const int           slots[2][2]{{f.mainhand_held, f.vr_hold_kind_main}, {f.offhand_held, f.vr_hold_kind_off}};
    for (int i = 1; i <= svs.maxclients && i < qcvm->num_edicts; i++)
    {
        edict_t* player = EDICT_NUM(i);
        if (player->free)
        {
            continue;
        }
        for (const auto& s : slots)
        {
            if (s[0] >= 0 && fieldInt(player, s[0]) == prog)
            {
                fieldInt(player, s[0]) = 0;
                if (s[1] >= 0)
                {
                    fieldFloat(player, s[1]) = 0.f;
                }
            }
        }
    }
}
// The support can move between a physics step and the game's final get-up
// poll. Read its actual translation at both points so a blocked lift, a stop
// or a reversal contributes exactly the distance travelled.
void followRiseFloor(RagdollBodies& r)
{
    r.active.rise.floorDrop = 0.f;
    edict_t* floor          = r.riseFloor.get();
    if (!floor || static_cast<int>(floor->v.solid) != SOLID_BSP)
        return;
    const glm::vec3 at    = geom::vec(floor->v.origin);
    const glm::vec3 delta = at - r.riseFloorOrigin;
    if (delta == glm::vec3{0.f})
        return;
    if (glm::length(delta) > 64.f)
    {
        r.riseFloor = {};
        return;
    }
    r.riseFloorOrigin = at;
    r.riseSpot += delta;
    const glm::vec3 move = glmv(world->toM(delta));
    r.active.origin += move;
    r.active.rise.floorDrop = za::max(-move.z, 0.f);
    r.active.rise.standingZ += move.z;
    r.active.rise.lay += move;
    r.active.rise.last += move;
}
} // namespace box3d::detail

namespace qvr::box3d
{
bool ragdollKnockdown(edict_t* ent)
{
    if (!canRagdoll(ent) || !knockedDown(ent))
    {
        return false;
    }
    const int num = NUM_FOR_EDICT(ent);
    Slot&     s   = slotOf(num);
    if (s.ragdoll >= 0)
    {
        return true;
    }
    if (createRagdoll(ent, num, s) != RagdollResult::Created)
    {
        return false;
    }
    for (za::SizeT i = 0; i < world->recoveries.size(); i++)
    {
        if (world->recoveries[i].num == num)
        {
            world->recoveries.eraseAt(i); // (knocked down again as it got up)
            break;
        }
    }
    writeRagdoll(ent, s); // (drawn as one at once)
    if (vr_knockdown_debug.value)
    {
        Con_Printf("knockdown: %d %s down as a ragdoll (%d ragdolls)\n", num, PR_GetString(ent->v.classname), ragdollCount());
    }
    return true;
}

namespace
{
// ---- Active staggers, falls and get-ups (vr_ragdoll_active_stagger, vr_ragdoll_active_getup; vr_ragactive.hpp;
// archive/ROUND22.md, "Active ragdolls: stagger, judo, get-up") ----
// A living monster of the active classes (activeClasses): a shove makes it stagger as a pinned ragdoll (ragdollStagger;
// QC VR_Knockdown_Try) that falls (a knockdown) or recovers (ragdollStaggered: handed back to the animated monster
// where it stands, its AI on); going down (a stagger's fall, a shove's knockdown, a throw) its arms brace (startFall);
// getting up (ragdollGetUp), its body rises through its get-up and is handed back standing.

// Whether `ent`'s kind is driven alive (vr_ragdoll_active, its class's).
// (A grab-only kind, ActiveClass::grabOnly: only as a hand takes it by a limb, ragdollLimbTaking, and on the ragdoll
// whose stagger that grab began, limbAlive.)
[[nodiscard]] bool activeLiving(edict_t* ent)
{
    if (!ent || ent->free || ent->v.health <= 0.f)
    {
        return false;
    }
    const ActiveClass* c = limbClassOf(ent);

    if (!c)
        return false;
    // Limb grabs can drive a living body even when active deaths are off.
    if (!c->grabOnly && vr_ragdoll_active.value != 0.f)
        return true;
    const int            num = NUM_FOR_EDICT(ent);
    const RagdollBodies* r   = world ? ragdollOf(num) : nullptr;
    return world && (world->limbTaking == num || (r && r->limbAlive));
}

// The drive begun on `r` (a living one's ragdoll), its clip's model where `ent` stands now.
void beginLiving(RagdollBodies& r, edict_t* ent)
{
    ragactive::begin(r.active,
                     activeParts(r),
                     modelOf(ent),
                     glmv(world->toM(vec(ent->v.origin))),
                     r.joints.data(),
                     r.jointFriction,
                     r.jointStiffness,
                     qcvm->time);
}

// The frame a get-up from `from` ends standing in (its frames named nothing in Quake VR's models: found by the pose):
// going on from it (never into a death, at most `most` frames), the first whose pelvis is up as high as it stands
// (frame 0's: its standing frame) but an eighth of the way from `from`'s; backwards for a death (`back`: to its
// first). `from` if none.
[[nodiscard]] int getupEnd(const ragdoll::Rig& rig, int from, int most, bool back)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    if (!hdr || from < 0 || from >= hdr->numframes)
    {
        return from;
    }
    const auto pelvisZ = [&rig](int f)
    {
        glm::quat q;
        glm::vec3 t;
        ragdoll::bonePose(rig, ragdoll::poseOfFrame(rig.model, f), 0, q, t);
        return (q * rig.bones[0].pivot + t).z;
    };
    const float low = pelvisZ(from), stand = pelvisZ(0);
    if (back)
    {
        for (int d = 0; d < rig.deaths; d++)
        {
            if (from >= rig.deathFirst[d] && from <= rig.deathLast[d])
            {
                return rig.deathFirst[d];
            }
        }
        return from;
    }
    for (int f = from + 1; f < hdr->numframes && f <= from + most; f++)
    {
        if (ragdoll::deathProgress(rig, f) >= 0.f)
        {
            return f - 1;
        }
        if (pelvisZ(f) >= low + 0.875f * (stand - low))
        {
            return f;
        }
    }
    return za::min(from + most, hdr->numframes - 1);
}

// Whether `p` (units) is in water, slime or lava.
[[nodiscard]] bool liquidAt(const glm::vec3& p)
{
    return worldtrace::isLiquid(worldtrace::serverLiquidContents(p));
}

// `ent` going down (its ragdoll made: a stagger gone over, a shove's knockdown, a throw) towards level `dir`: its arms
// brace (ragactive::beginFall), parts `slack` slack for `slackTime` s (a throw's held ones), `curl` a throw's.
void startFall(edict_t* ent, RagdollBodies& r, const glm::vec3& dir, za::U32 slack, float slackTime, bool curl, float legsHold = 0.f)
{
    if (vr_ragdoll_active_stagger.value == 0.f || !activeLiving(ent))
    {
        return;
    }
    if (!r.active.on)
    {
        beginLiving(r, ent);
        const int frame = static_cast<int>(ent->v.frame); // (the pose it went down in: its tone holds it)
        r.active.clip   = ragactive::Clip{frame, frame, static_cast<float>(frame), qcvm->time, 10.f};
    }
    ragactive::beginFall(r.active, activeParts(r), dir, slack, slackTime, curl, qcvm->time, legsHold);
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("fall: %d %s goes down towards %.2f %.2f, its arms bracing%s\n",
                   r.num,
                   PR_GetString(ent->v.classname),
                   dir.x,
                   dir.y,
                   curl ? ", thrown (curling, slack where held)" : "");
    }
}

// ragflail (his note: "their ragdoll is almost completely static ... it should rotate a bit based on the direction of
// the impact"): `r` sent flying along level `dir` at `speed` m/s (its parts' shared launch) given the blow's turn about
// its centre of mass, as from a push at its chest's near side, a little to one side (by its number: not every one
// alike): the angular momentum (hit - centre) x (mass speed dir) over its parts' inertia about their centre (point
// masses, a little more: a body's own), times vr_ragdoll_active_launch_spin, at most launchSpinMost; added to every
// part as one rigid turn. Its launch fall's flail (ragactive::launchFall) set to `flail`. Returns the turn (rad/s).
constexpr float launchSpinMost = 5.2f; // rad/s (300 deg/s)

float launchSpin(RagdollBodies& r, const glm::vec3& dir, float speed, float flail)
{
    ragactive::launchFall(r.active, flail);
    const float k = za::clamp(vr_ragdoll_active_launch_spin.value, 0.f, 3.f);
    if (k <= 0.f || speed <= 0.f || !r.rig)
    {
        return 0.f;
    }
    float     mass = 0.f;
    glm::vec3 com{0.f};
    int       chest = 0;
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
        const float    m    = b3Body_GetMass(body);
        mass += m;
        com += glmv(b3Body_GetWorldCenter(body)) * m;
        chest = r.rig->bones[b].role == modelmeta::BoneRole::Chest ? b : chest;
    }
    if (mass <= 0.f)
    {
        return 0.f;
    }
    com /= mass;
    glm::mat3 inertia{0.f};
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
        const glm::vec3 rel  = glmv(b3Body_GetWorldCenter(body)) - com;
        inertia += b3Body_GetMass(body) * (glm::dot(rel, rel) * glm::mat3{1.f} - glm::outerProduct(rel, rel));
    }
    inertia += glm::mat3{1.f} * (0.02f * mass);
    const glm::vec3 side = glm::cross(glm::vec3{0.f, 0.f, 1.f}, dir);
    const glm::vec3 hit  = glmv(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(chest)])) - dir * 0.1f +
                           side * ((r.num & 1) != 0 ? 0.08f : -0.08f);
    glm::vec3       w    = glm::inverse(inertia) * glm::cross(hit - com, dir * (mass * speed)) * k;
    if (glm::length(w) > launchSpinMost)
    {
        w *= launchSpinMost / glm::length(w);
    }
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
        const glm::vec3 p    = glmv(b3Body_GetWorldCenter(body));
        b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + glm::cross(w, p - com)));
        b3Body_SetAngularVelocity(body, b3v(glmv(b3Body_GetAngularVelocity(body)) + w));
        b3Body_SetAwake(body, true);
    }
    return glm::length(w);
}

// `ent`'s ragdoll `r` handed back to the animated monster (a get-up, a stagger recovered, a rise done): its last pose
// kept for the blend over `duration` s (a Recovery), the hands holding it let go, its parts gone; `ent` standing at `spot`
// turned `yaw` (rad), in frame `frame` (-1: as it is), .vr_knockdown 2. Its pose's distance from the animated one (the
// blend's to cover: the most and the mean over its vertices, units) printed with vr_knockdown_debug, `why` its cause.
// (`frame`: the QC's get-up sets the same frame itself.)
// (`spot` by value: it may be r's own, which its parts' end clears.)
void handBack(edict_t* ent, RagdollBodies& r, int frame, float yaw, const glm::vec3 spot, float duration, const char* why)
{
    const int num = r.num;
    Recovery  rec;
    rec.num   = num;
    rec.start = qcvm->time;
    rec.rig   = r.rig;
    rec.scale = r.scale;
    rec.count = r.count;
    rec.since = r.born;
    for (int b = 0; b < r.count; b++)
    {
        const b3WorldTransform xf          = b3Body_GetTransform(r.body[static_cast<za::SizeT>(b)]);
        rec.rot[static_cast<za::SizeT>(b)] = fromB3(xf.q);
        rec.pos[static_cast<za::SizeT>(b)] = world->toU(xf.p);
    }
    // A close pelvis can mask a large hand or foot correction. Spread that
    // visual motion over up to 50% more time, without delaying game control.
    const int       pose = ragdoll::poseOfFrame(r.rig->model, frame >= 0 ? frame : static_cast<int>(ent->v.frame));
    const glm::quat turn = glm::angleAxis(yaw, glm::vec3{0.f, 0.f, 1.f});
    if (r.active.rise.on && duration > 0.f)
    {
        float gap2 = 0.f;
        for (int b = 0; b < r.count; ++b)
        {
            const auto& bone = r.rig->bones[b];
            if (partCut(r, b) || bone.joint == ragdoll::Joint::Loose)
                continue;
            const auto i = static_cast<za::SizeT>(b);
            glm::quat  rotation;
            glm::vec3  origin;
            animatedBone(*r.rig, pose, b, turn, spot, r.scale, rotation, origin);
            const auto end   = bone.end * r.scale;
            const auto delta = rec.rot[i] * end + rec.pos[i] - (rotation * end + origin);
            gap2             = za::max(gap2, glm::dot(delta, delta));
        }
        duration = za::clamp(glm::sqrt(gap2) / (100.f * r.scale), duration, duration * 1.5f);
    }
    if (vr_knockdown_debug.value)
    {
        // The gap: each vertex as the ragdoll has it, against the animated frame where it stands.
        float most = 0.f, sum = 0.f;
        int   n = 0;
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b))
                continue;
            glm::quat ar;
            glm::vec3 ap;
            animatedBone(*r.rig, pose, b, turn, spot, r.scale, ar, ap);
#ifndef QVR_NO_TESTS
            if (vr_knockdown_debug.value >= 4.f)
            {
                const auto i = static_cast<za::SizeT>(b);
                ragactive::traceRiseBone(num, rec.start, "release", r.rig->bones[b], r.scale, rec.rot[i], rec.pos[i]);
                ragactive::traceRiseBone(num, rec.start, "target", r.rig->bones[b], r.scale, ar, ap);
            }
#endif
            if (r.rig->bones[b].joint == ragdoll::Joint::Loose)
                continue;
            for (const glm::vec3& v : r.rig->bones[b].points)
            {
                const glm::vec3 a = rec.rot[static_cast<za::SizeT>(b)] * (v * r.scale) + rec.pos[static_cast<za::SizeT>(b)];
                const float d = glm::distance(a, ar * (v * r.scale) + ap);
                most          = za::max(most, d);
                sum += d;
                n++;
            }
        }
        const glm::vec3 lay = rec.pos[0];
        Con_Printf(
            "handback: %d %s %s: its pose from the animated frame %d: %.1f units at most, %.1f mean; blended over "
            "%.2f s; its pelvis at %.0f %.0f %.0f, it stands at %.0f %.0f %.0f (%.0f units across)\n",
            num,
            PR_GetString(ent->v.classname),
            why,
            frame >= 0 ? frame : static_cast<int>(ent->v.frame),
            most,
            n > 0 ? sum / static_cast<float>(n) : 0.f,
            duration,
            lay.x,
            lay.y,
            lay.z,
            spot.x,
            spot.y,
            spot.z,
            glm::length(glm::vec2{spot - lay}));
    }
    if (vr_knockdown_debug.value >= 2.f)
    {
        ragdoll::watchGetup(num, qcvm->time, qcvm->time + 2.5);
    }
    rec.duration = za::max(duration, 0.f);
    destroyBody(slotOf(num));
    releaseHandSlots(ent);
    world->recoveries.pushBack(rec);
    if (fields().vr_knockdown >= 0)
    {
        fieldFloat(ent, fields().vr_knockdown) = 2.f;
    }
    store(spot, ent->v.origin);
    ent->v.angles[0] = ent->v.angles[2] = 0.f;
    ent->v.angles[1]                    = glm::degrees(yaw);
    ent->v.velocity[0] = ent->v.velocity[1] = ent->v.velocity[2] = 0.f;
    if (frame >= 0)
    {
        ent->v.frame = static_cast<float>(frame);
    }
    // (Drawn as it lay until the step's blend: no frame of its animated model in between.)
    ragdoll::server::publish(num,
                             rec.rig,
                             rec.count,
                             rec.rot.data(),
                             rec.pos.data(),
                             rec.scale,
                             qcvm->time + host_frametime,
                             0,
                             0,
                             limbsBleed(ent, rec.since),
                             false);
}

} // namespace

bool ragdollCanStagger(edict_t* ent)
{
    // (Not wading: its body would float on as it staggers. A shove there is the knockdown's chance alone.)
    return world && vr_ragdoll_active_stagger.value != 0.f && activeLiving(ent) && !hasFlag(ent, FL_FLY) &&
           canRagdoll(ent) && !liquidAt(vec(ent->v.origin));
}

bool ragdollCanLimbGrab(edict_t* ent)
{
    if (!world || !ent || ent->free || ent->v.health <= 0.f || !canRagdoll(ent))
    {
        return false;
    }
    const ActiveClass* c = limbClassOf(ent);

    if (!c || c->flies != hasFlag(ent, FL_FLY))
        return false;
    if (c->flies)
        return true;
    // Do not catch a leaping animal. A submerged one has no floor to stand on.
    return vr_ragdoll_active_stagger.value != 0.f &&
           (!c->grabOnly || hasFlag(ent, FL_ONGROUND) || liquidAt(vec(ent->v.origin)));
}

bool ragdollLimbThrashes(edict_t* ent)
{
    const ActiveClass* c = ent && !ent->free ? limbClassOf(ent) : nullptr;
    return c && c->thrashes;
}

void ragdollLimbTaking(edict_t* ent)
{
    if (world)
    {
        world->limbTaking = ent ? NUM_FOR_EDICT(ent) : 0;
    }
}

bool ragdollCanDrown(edict_t* ent)
{
    return world && vr_ragdoll_active_liquids.value != 0.f && activeLiving(ent) && canRagdoll(ent);
}

bool ragdollFlail(edict_t* ent, bool on)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !rp->rig)
    {
        return false;
    }
    RagdollBodies&     r = *rp;
    ragactive::State&  a = r.active;
    ragactive::Context c; // (what beginFlail and endFlail read)
    c.world    = world->id;
    c.now      = qcvm->time;
    c.gravity  = za::max(-b3World_GetGravity(world->id).z, 0.f);
    c.liquidAt = liquidFor(r.num);
    c.num      = r.num;
    c.born     = r.born;
    if (!on)
    {
        const bool was = ragactive::flailing(a);
        ragactive::endFlail(a, c);
        return was;
    }
    if (!activeLiving(ent) || (a.on && ragactive::swimming(a)))
    {
        return false;
    }
    const bool fresh = !a.on;
    if (fresh)
    {
        beginLiving(r, ent);
    }
    if (ragactive::beginFlail(a, activeParts(r), c))
    {
        if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
        {
            Con_Printf("flail: %d %s lifted: it flails in the hands\n", r.num, PR_GetString(ent->v.classname));
        }
        return true;
    }
    if (fresh)
    {
        ragactive::end(a);
    }
    return false;
}

bool ragdollDrowning(edict_t* ent)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        return false;
    }
    rp->drowning = true;
    if (ragactive::swimming(rp->active) && rp->active.swim.living)
    {
        rp->active.swim.panic = 1.f; // (already swimming: frantic from now)
        rp->drowning          = false;
    }
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("drown: %d %s out of breath: it struggles as a ragdoll\n", rp->num, PR_GetString(ent->v.classname));
    }
    return true;
}

// (archive/ROUND22.md, "A snapped neck flops")
bool ragdollNeckSnapped(edict_t* ent)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !loosenNeck(*rp, ent))
    {
        return false;
    }
    // (Kept on the entity: a saved game's ragdoll, made again, is loosened so too: vr_box3d_ragdoll.cpp.)
    if (fields().vr_necksnapped >= 0)
    {
        fieldFloat(ent, fields().vr_necksnapped) = 1.f;
    }
    return true;
}

bool loosenNeck(RagdollBodies& r, edict_t* ent)
{
    if (!r.rig || vr_foegrab_necksnap_loose.value == 0.f)
    {
        return false;
    }
    const za::U32 neck = neckBones(r);
    if (neck == 0u)
    {
        return false;
    }
    const float cone     = glm::radians(za::clamp(vr_foegrab_necksnap_cone.value, 0.f, 90.f));
    const float twist    = glm::radians(za::clamp(vr_foegrab_necksnap_twist.value, 0.f, 175.f));
    const float friction = r.jointFriction * za::clamp(vr_foegrab_necksnap_friction.value, 0.f, 1.f);
    // (Driven now (a death's collapse, a swim): those joints left as they are set here from now, never driven:
    // activeParts' `loose`.)
    for (int b = 0; b < r.count; b++)
    {
        const b3JointId j = r.joints[static_cast<za::SizeT>(b)];
        if ((neck & (1u << b)) == 0u || B3_IS_NULL(j) || !b3Joint_IsValid(j))
        {
            continue;
        }
        r.active.strength[static_cast<za::SizeT>(b)] = 0.f;
        float was = 0.f, wasTwist = 0.f;
        if (r.rig->bones[b].joint == ragdoll::Joint::Ball)
        {
            was      = b3SphericalJoint_GetConeLimit(j);
            wasTwist = b3SphericalJoint_GetUpperTwistLimit(j);
            b3SphericalJoint_SetConeLimit(j, za::max(cone, was));
            b3SphericalJoint_SetTwistLimits(j,
                                            za::min(-twist, b3SphericalJoint_GetLowerTwistLimit(j)),
                                            za::max(twist, wasTwist));
            b3SphericalJoint_EnableSpring(j, false);
            b3SphericalJoint_SetTargetRotation(j, b3Quat_identity);
            b3SphericalJoint_EnableMotor(j, friction > 0.f);
            b3SphericalJoint_SetMotorVelocity(j, b3Vec3_zero);
            b3SphericalJoint_SetMaxMotorTorque(j, friction);
        }
        else if (r.rig->bones[b].joint == ragdoll::Joint::Hinge)
        {
            was      = b3RevoluteJoint_GetUpperLimit(j);
            wasTwist = 0.f;
            b3RevoluteJoint_SetLimits(j, za::min(-cone, b3RevoluteJoint_GetLowerLimit(j)), za::max(cone, was));
            b3RevoluteJoint_EnableSpring(j, false);
            b3RevoluteJoint_EnableMotor(j, friction > 0.f);
            b3RevoluteJoint_SetMotorSpeed(j, 0.f);
            b3RevoluteJoint_SetMaxMotorTorque(j, friction);
        }
        b3Joint_WakeBodies(j);
        if (vr_debug_ragdoll.value || vr_knockdown_debug.value || vr_foegrab_necksnap_debug.value)
        {
            Con_Printf(
                "necksnap: %d %s's %s joint loose: swing %.0f -> %.0f deg, twist %.0f -> %.0f deg, friction %.2f "
                "(was %.2f), no spring\n",
                r.num,
                PR_GetString(ent->v.classname),
                r.rig->bones[b].name,
                glm::degrees(was),
                glm::degrees(za::max(cone, was)),
                glm::degrees(wasTwist),
                glm::degrees(za::max(twist, wasTwist)),
                friction,
                r.jointFriction);
        }
    }
    r.neckSnapped = true;
    return true;
}

bool ragdollNeckAngle(int num, float& swing, float& twist)
{
    const RagdollBodies* r = world ? ragdollOf(num) : nullptr;
    if (!r || !r->rig || r->rig->head <= 0 || r->rig->head >= r->count)
    {
        return false;
    }
    const b3JointId j = r->joints[static_cast<za::SizeT>(r->rig->head)];
    if (B3_IS_NULL(j) || !b3Joint_IsValid(j))
    {
        return false;
    }
    if (r->rig->bones[r->rig->head].joint == ragdoll::Joint::Ball)
    {
        swing = glm::degrees(b3SphericalJoint_GetConeAngle(j));
        twist = glm::degrees(b3SphericalJoint_GetTwistAngle(j));
    }
    else
    {
        swing = glm::degrees(b3RevoluteJoint_GetAngle(j));
        twist = 0.f;
    }
    return true;
}

bool ragdollGuard(edict_t* ent, const glm::vec3& at, float hold)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !rp->rig || !activeLiving(ent))
    {
        return false;
    }
    RagdollBodies&    r = *rp;
    ragactive::State& a = r.active;
    if (a.on && (a.death.on || ragactive::climbing(a) || ragactive::swimming(a)))
    {
        return false; // (its hands busy)
    }
    if (!a.on)
    {
        beginLiving(r, ent); // (lying: no clip, no strength; its arms alone, by their reaches)
    }
    ragactive::guard(a, glmv(world->toM(at)), qcvm->time, hold);
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("guard: %d %s guards its head (%s) for %.2f s\n",
                   r.num,
                   PR_GetString(ent->v.classname),
                   a.stagger.on ? "staggering"
                   : a.fall.on  ? "falling"
                   : a.rise.on  ? "getting up"
                                : "down",
                   hold);
    }
    return true;
}

bool ragdollAim(edict_t*         ent,
                const glm::vec3& at,
                const glm::vec3& grip,
                float            hold,
                float            strength,
                const glm::vec3& barrel,
                const glm::vec3& look)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !rp->rig || !activeLiving(ent))
    {
        return false;
    }
    RagdollBodies&    r = *rp;
    ragactive::State& a = r.active;
    if (a.on && (a.death.on || ragactive::climbing(a) || ragactive::swimming(a)))
    {
        return false; // (its hands busy)
    }
    if (!a.on)
    {
        beginLiving(r, ent); // (lying: its arms alone, by their reaches, as the guard's)
    }
    const bool looks = glm::length(look) > 1e-3f;
    ragactive::aim(a,
                   glmv(world->toM(at)),
                   glmv(world->toM(grip)),
                   qcvm->time,
                   hold,
                   strength,
                   barrel,
                   looks ? glmv(world->toM(look)) : glm::vec3{0.f});
    return true;
}

namespace
{
// What `ent` stood on and the world's floor below, for its stagger: a monster held on a lip by its box's edge is set
// down onto the floor its feet are over (ragactive's staggerSetDown). Where it stood: a man-sized box (Quake's hull 1:
// the grunt's, the enforcer's, the knight's) let down from a stair over its origin. (Not its own box: knocked down, it
// is its ragdoll's, wider (hull 2's floors, 16 units out) and lower; its origin has sunk with its ragdoll, the grunt's
// 2.3 units. A bigger monster's lip under its box's edge is missed: no worse than before.)
void staggerGround(ragactive::StaggerInfo& si, edict_t* ent)
{
    constexpr float stair = 18.f; // (Quake's STEPSIZE)
    vec3_t          lo{-16.f, -16.f, -24.f}, hi{16.f, 16.f, 32.f};
    vec3_t          from{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2] + stair};
    vec3_t          to{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2] - stair};
    const trace_t   down = SV_Move(from, lo, hi, to, MOVE_NOMONSTERS, ent);
    if (vr_debug_ragdoll.value >= 2.f)
    {
        Con_Printf("stagger: %s at %.1f %.1f %.1f: a man's box let down stops at %.1f (%.2f, %s)%s\n",
                   PR_GetString(ent->v.classname),
                   ent->v.origin[0],
                   ent->v.origin[1],
                   ent->v.origin[2],
                   down.endpos[2],
                   down.fraction,
                   down.ent ? PR_GetString(down.ent->v.classname) : "-",
                   down.startsolid ? ", started in something" : "");
    }
    if (down.startsolid || down.allsolid || down.fraction >= 1.f)
    {
        return; // (no room over it, or nothing under it: left as it is)
    }
    si.boxFloor   = (down.endpos[2] + lo[2]) / world->m2u;
    si.floorBelow = activeFloorBelow;
}
} // namespace

namespace
{
// (A standing one's slide is long, the shove's game: its stagger a share of it, at most a few steps; a harder shove's
// (`farther`: two hands over 1, a running shove) as much farther as its slide, at most 2.5 times.) Units.
[[nodiscard]] float staggerShare(float reach, float farther)
{
    const float mostTravel = 4.f * za::clamp(farther, 1.f, 2.5f) * world->m2u;
    return za::min(za::max(reach, 0.f) * za::clamp(vr_ragdoll_active_stagger_travel.value, 0.f, 3.f), mostTravel);
}
// The stagger's speed (StaggerInfo::speed): the flat kick's vr_flat_kick_ragdoll_speed while it lands (kickhit, his
// words 2026-12-01: "Kicking should impart more velocity on active ragdolls ... starting at 1.25x"), else 1.
[[nodiscard]] float staggerSpeed()
{
    return flatkick::gameKicking() ? za::clamp(vr_flat_kick_ragdoll_speed.value, 0.25f, 4.f) : 1.f;
}
} // namespace

namespace
{
// `r`'s stagger begun along `dir`, carried `travel` metres (before its pace and speed): ragdollStagger's and
// ragdollRestagger's.
void staggerBegin(RagdollBodies& r, edict_t* ent, const glm::vec3& dir, float push, float balance, float travel, float recoverAt, bool sure)
{
    const ActiveClass* ac = limbClassOf(ent);
    r.limbAlive           = r.limbAlive || (ac && ac->grabOnly) || (world && world->limbTaking == r.num);
    beginLiving(r, ent);
    ragactive::StaggerInfo si;
    si.dir       = dir;
    si.travel    = travel;
    si.speed     = staggerSpeed();
    si.push      = push;
    si.balance   = balance;
    si.recoverAt = recoverAt;
    si.sure      = sure;
    si.pace      = r.staggerPace;
    si.hunch     = ac ? ac->hunch : 0.f;
    // Its stance: its standing frame (the classes' first: stand1), its weight over its feet (its pain's frames may be a
    // fall: the grunt's painb); its body made in the frame it was in (its pain's first: the flinch) goes back to it.
    si.first = si.last = 0;
    staggerGround(si, ent);
    ragactive::beginStagger(r.active, activeParts(r), si, qcvm->time);
    if (flatkick::gameFlatBlow())
    {
        flatkick::gameReport().staggerCarry = r.active.stagger.travel * world->m2u; // (kickhit: the tests)
    }
    r.staggerStuck = -1.0;
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        const ragactive::Stagger& g = r.active.stagger;
        Con_Printf(
            "stagger: %d %s shoved (push %.2f, balance %.2f): frames %d-%d held, its pelvis pinned (%.2f body weights) "
            "and carried %.0f units over %.2f s, %.0f units tall at the pelvis%s, up again %s %.2f s\n",
            r.num,
            PR_GetString(ent->v.classname),
            push,
            balance,
            si.first,
            si.last,
            r.active.pin.force,
            g.travel * world->m2u,
            g.time,
            g.height * world->m2u,
            sure ? ", sure-footed" : "",
            recoverAt > 0.f ? "at" : "by its balance, from",
            recoverAt > 0.f ? recoverAt : g.time + 0.2f);
    }
}
} // namespace

bool ragdollStagger(edict_t* ent, const glm::vec3& dir, float push, float balance, float reach, float recoverAt, bool sure, float farther)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !ragdollCanStagger(ent))
    {
        return false;
    }
    staggerBegin(*rp, ent, dir, push, balance, staggerShare(reach, farther) / world->m2u, recoverAt, sure);
    return true;
}

int ragdollRestagger(edict_t* ent, const glm::vec3& dir, float push, float balance, float reach, float farther, bool topple)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !rp->rig || !activeLiving(ent))
    {
        return 0;
    }
    RagdollBodies&            r = *rp;
    const ragactive::Stagger& g = r.active.stagger;
    // (Not a tug-of-war's (its own end) nor a backpedal over a ledge (going over it already).)
    if (!r.active.on || !g.on || g.outcome != ragactive::Outcome::Going || g.tug || g.ledge)
    {
        return 0;
    }
    glm::vec3 d{dir.x, dir.y, 0.f};
    if (glm::length(d) < 1e-3f)
    {
        return 0;
    }
    d                = glm::normalize(d);
    const float more = za::clamp(vr_knockdown_restagger_push.value, 0.f, 4.f);
    if (topple)
    {
        // Over at once: a fall along the blow from where it is, the blow's push added to its parts' speed (its top more
        // than its feet: it goes over backwards, not slid along; ragdollRiseShove's back down).
        startFall(ent, r, d, 0u, 0.f, false);
        const glm::vec3 kick = d * (2.2f * za::clamp(push, 0.2f, 2.f) * za::max(more, 0.25f)) + glm::vec3{0.f, 0.f, 0.4f}; // m/s
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b))
            {
                continue;
            }
            const b3BodyId body  = r.body[static_cast<za::SizeT>(b)];
            const float    share = r.rig->bones[b].joint == ragdoll::Joint::Loose ? 0.f : (b == 0 ? 0.6f : 1.f);
            b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + kick * share));
            b3Body_SetAwake(body, true);
        }
        if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
        {
            Con_Printf("restagger: %d %s struck again staggering (push %.2f): over at once, falling\n",
                       r.num,
                       PR_GetString(ent->v.classname),
                       push);
        }
        return 1;
    }
    // Staggering on: carried on from where it is (its stagger's clock and feet going on: a stagger begun anew there
    // jumped its carry and fell within a step) along what was left of its carry and the new blow's (`more` times a
    // fresh shove's, its pace and speed as a fresh one's), summed (ragactive::restagger).
    const float fresh = staggerShare(reach, farther) / world->m2u * more * staggerSpeed() / (g.pace * g.pace);
    const float was   = g.travel;
    ragactive::restagger(r.active, activeParts(r), d, fresh, push * za::max(more, 0.25f), balance, qcvm->time);
    r.staggerStuck = -1.0;
    if (flatkick::gameFlatBlow())
    {
        flatkick::gameReport().staggerCarry = g.travel * world->m2u;
    }
    if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
    {
        Con_Printf(
            "restagger: %d %s struck again staggering (push %.2f, balance %.2f): its carry %.0f units, %.0f more: "
            "%.0f on from here over %.2f s\n",
            r.num,
            PR_GetString(ent->v.classname),
            push,
            balance,
            was * world->m2u,
            fresh * world->m2u,
            g.travel * world->m2u,
            g.time - g.from);
    }
    return 2;
}

bool ragdollPace(edict_t* ent, float stagger, float rise)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        return false;
    }
    rp->staggerPace = za::clamp(stagger, 0.25f, 4.f);
    rp->risePace    = za::clamp(rise, 0.25f, 4.f);
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("ragdoll %d paced: its staggers %.2fx, its rise %.2fx (an elite's)\n", rp->num, rp->staggerPace, rp->risePace);
    }
    return true;
}

int ragdollRiseShove(edict_t* ent, const glm::vec3& dir, float push, float stepBelow, float lateFrom)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !rp->rig || !rp->active.on || !rp->active.rise.on || !activeLiving(ent))
    {
        return 0;
    }
    RagdollBodies& r = *rp;
    glm::vec3      d{dir.x, dir.y, 0.f};
    if (glm::length(d) < 1e-3f)
    {
        return 0;
    }
    d = glm::normalize(d);
    // How upright it is now: its pelvis to its head (1 straight up, 0 lying).
    const glm::vec3 pelvis  = glmv(b3Body_GetWorldCenter(r.body[0]));
    const glm::vec3 head    = glmv(b3Body_GetWorldCenter(r.body[static_cast<za::SizeT>(r.rig->head)]));
    const float     upright = glm::length(head - pelvis) > 1e-4f ? glm::normalize(head - pelvis).z : 0.f;
    // How far through its get-up it is (its clip from the prep's end to its end): a grunt's chest stays low until the
    // last moments (pelvis to head 0.34 upright 1.8 s into its rise), so the step is reached by the rise's progress,
    // its balance lessened the earlier and the more bent over it is.
    const ragactive::State& a    = r.active;
    const double            from = a.clip.t0; // beginRise has already included the roll and preparation
    const float done = a.rise.done
                           ? 1.f
                           : za::clamp(static_cast<float>((qcvm->time - from) / za::max(a.rise.end - from, 0.05)), 0.f, 1.f);
    r.riseAsked      = false; // (not a lapse: the QC's down time begins anew)
    r.riseStuck      = -1.0;
    const float late = za::clamp(lateFrom, 0.f, 0.99f);
    if (stepBelow > 0.f && push < stepBelow && done >= late && ragdollCanStagger(ent))
    {
        // A balance step: a stagger along the shove (its feet stepping after its pelvis, back or aside as it was
        // turned). It may still go over.
        const float balance = 0.8f * za::clamp((done - late) / za::max(1.f - late, 0.01f), 0.25f, 1.f) *
                              (0.5f + 0.5f * za::clamp(upright, 0.f, 1.f));
        if (ragdollStagger(ent, d, push, balance, 24.f * za::max(push, 0.3f), -1.f, false, 1.f))
        {
            if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
            {
                Con_Printf("getup: %d shoved rising (push %.2f, %.0f%% up, upright %.2f): a balance step (balance %.2f)\n",
                           r.num,
                           push,
                           done * 100.f,
                           upright,
                           balance);
            }
            return 2;
        }
    }
    // Back down: a fall along the shove from here, its body pushed along it (a shove's speed at its push).
    ragactive::beginFall(r.active, activeParts(r), d, 0u, 0.f, false, qcvm->time);
    const glm::vec3 kick = d * (2.2f * za::clamp(push, 0.2f, 2.f)) + glm::vec3{0.f, 0.f, 0.4f}; // m/s
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
        // (Its top more than its feet: it goes over backwards, not slid along.)
        const float share = r.rig->bones[b].joint == ragdoll::Joint::Loose ? 0.f : (b == 0 ? 0.6f : 1.f);
        b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + kick * share));
        b3Body_SetAwake(body, true);
    }
    // (Sent flying: turned by the blow, its limbs flailing: ragflail.)
    const float spin = launchSpin(r, d, 2.2f * za::clamp(push, 0.2f, 2.f), 0.6f + 0.4f * za::clamp(push, 0.f, 1.f));
    if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
    {
        Con_Printf("getup: %d shoved rising (push %.2f, %.0f%% up, upright %.2f): back down, falling, turned %.0f deg/s\n",
                   r.num,
                   push,
                   done * 100.f,
                   upright,
                   glm::degrees(spin));
    }
    return 1;
}

// A backpedal over a ledge (ragdollBackpedal) gone over the lip, its feet on the floor behind it and its pelvis on air:
// its middle kept going at the speed it has (at least vr_knockdown_ledge_backpedal_tip) until
// vr_knockdown_ledge_backpedal_past units on or it has dropped (a slow one sat on the lip otherwise). Its turn its own.
static void carryOverLip(RagdollBodies& r, edict_t* ent)
{
    const ragactive::Stagger& g    = r.active.stagger;
    float                     mass = 0.f;
    glm::vec3                 com{0.f}, vel{0.f};
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
        const float    m    = b3Body_GetMass(body);
        mass += m;
        com += glmv(b3Body_GetWorldCenter(body)) * m;
        vel += glmv(b3Body_GetLinearVelocity(body)) * m;
    }
    if (mass <= 0.f)
    {
        return;
    }
    RagdollBodies::ShoveDrive& d = r.shove;
    d                            = RagdollBodies::ShoveDrive{};
    d.on                         = true;
    d.ledge                      = true;
    d.carryOnly                  = true;
    d.start                      = qcvm->time;
    d.dir                        = g.dir;
    d.speed   = za::max(glm::dot(vel / mass, g.dir), za::max(vr_knockdown_ledge_backpedal_tip.value, 0.f) / world->m2u);
    d.reach   = za::max(vr_knockdown_ledge_backpedal_past.value, 0.f) / world->m2u;
    d.from    = com / mass;
    d.floor   = g.pelvis0.z - g.overFloor;
    d.maxSpin = 0.1f;
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("stagger: %d %s carried over the lip at %.0f u/s for %.0f units\n",
                   r.num,
                   PR_GetString(ent->v.classname),
                   d.speed * world->m2u,
                   d.reach * world->m2u);
    }
}

bool ragdollBackpedal(edict_t* ent, const glm::vec3& dir, float push, float balance, float carry, float speed)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !ragdollCanStagger(ent) || carry <= 0.f || speed <= 0.f)
    {
        return false;
    }
    RagdollBodies& r = *rp;
    beginLiving(r, ent);
    ragactive::StaggerInfo si;
    si.dir     = dir;
    si.travel  = carry / world->m2u;
    si.time    = 2.f * carry / speed; // (slowing evenly to none: its first speed twice the mean)
    si.ledge   = true;
    si.sure    = true; // (it goes over at the edge, not before: staggerOutcome's "no floor under it")
    si.push    = push;
    si.balance = balance;
    si.first = si.last = 0;
    staggerGround(si, ent);
    ragactive::beginStagger(r.active, activeParts(r), si, qcvm->time);
    r.staggerStuck = -1.0;
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("stagger: %d %s backpedals to a ledge (push %.2f, balance %.2f): %.0f units from %.0f u/s over %.2f s\n",
                   r.num,
                   PR_GetString(ent->v.classname),
                   push,
                   balance,
                   carry,
                   speed,
                   si.time);
    }
    return true;
}

int ragdollStaggered(edict_t* ent, const glm::vec3& mins, const glm::vec3& maxs)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        // (A loaded game's, its ragdoll not made yet: asked again.)
        return ent && world && knockedDown(ent) && ragdollCanStagger(ent) ? 1 : 0;
    }
    RagdollBodies&    r = *rp;
    ragactive::State& a = r.active;
    // A loaded game's: its ragdoll made again, its stagger never begun on it (the QC begins it again).
    // (A grab-only kind's was a limb grab's: the QC asks this only of one that staggers, and nothing else begins its.)
    // Its drive may be on already, limp, for another reason than a stagger (an armed one's aim, begun in its first
    // frame, before the QC's think): an enforcer saved as it was held fell over as the game was loaded (testfails2).
    if ((!a.on || a.mode == ragactive::Mode::Limp) && !a.stagger.on && a.stagger.outcome == ragactive::Outcome::Going &&
        a.stagger.decided < 0.0)
    {
        const ActiveClass* ac = limbClassOf(ent);
        r.limbAlive           = r.limbAlive || (ac && ac->grabOnly);
        if (ragdollCanStagger(ent))
        {
            return 3;
        }
        r.limbAlive = false;
    }
    if (!a.on || !a.stagger.on || a.stagger.outcome == ragactive::Outcome::Fell)
    {
        if (a.stagger.ledge && a.stagger.outcome == ragactive::Outcome::Fell)
        {
            a.stagger.ledge = false;
            carryOverLip(r, ent);
        }
        return 0;
    }
    if (a.stagger.outcome == ragactive::Outcome::Going)
    {
        return 1;
    }
    // Recovered: standing where its body stands, in the frame its joints hold (fitted: its turn and place), if it fits.
    const int              frame = static_cast<int>(za::max(ragactive::clipFrame(a, qcvm->time), 0.f) + 0.5f);
    float                  yaw   = 0.f;
    glm::vec3              at{0.f};
    const ragdoll::Rig&    rig    = *r.rig;
    const b3WorldTransform pelvis = b3Body_GetTransform(r.body[0]);
    const glm::vec3        from   = fromB3(pelvis.q) * (rig.bones[0].pivot * r.scale) + world->toU(pelvis.p);
    glm::vec3              spot{0.f};
    if (fitFrame(r, frame, yaw, at) < 1e29f && standSpot(ent, from, at, mins, maxs, 24.f, spot))
    {
        handBack(ent, r, frame, yaw, spot, za::max(vr_ragdoll_active_stagger_blend.value, 0.f), "recovered from a stagger");
        return 2;
    }
    // (No room to stand: it holds on a moment, then goes over.)
    r.staggerStuck = r.staggerStuck < 0.0 ? qcvm->time : r.staggerStuck;
    if (qcvm->time - r.staggerStuck > 0.5)
    {
        if (vr_knockdown_debug.value)
        {
            Con_Printf("stagger: %d recovered but no room to stand: it falls\n", r.num);
        }
        ragactive::lapse(a, activeParts(r), qcvm->time);
        return 0;
    }
    return 1;
}

namespace
{
// `ent`'s limb grab's stagger (raggrab), going; null: none.
[[nodiscard]] RagdollBodies* limbGrabbed(edict_t* ent)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp || !rp->rig || !activeLiving(ent))
    {
        return nullptr;
    }
    const ragactive::State& a = rp->active;
    return a.on && a.stagger.on && a.stagger.grabbed && a.stagger.outcome == ragactive::Outcome::Going ? rp : nullptr;
}
} // namespace

bool ragdollHovering(edict_t* ent)
{
    const RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    return rp && rp->hovering;
}

bool ragdollLimbGrab(edict_t* ent, float force, float hertz, float lean)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    // Only the transition from flying AI to a live grip gives lift. Joining
    // or re-grabbing a downed flyer must never restart it.
    if (rp)
    {
        rp->limbAlive = true;
        if (hasFlag(ent, FL_FLY))
        {
            rp->hovering = true;
            rp->hoverZ   = ent->v.origin[2] / world->m2u;
        }
    }
    if (!rp || !rp->active.on || !rp->active.stagger.on || rp->active.stagger.outcome != ragactive::Outcome::Going)
    {
        return false;
    }
    ragactive::Stagger& g = rp->active.stagger;
    g.grabbed             = true;
    g.heldUntil           = qcvm->time + 0.2;
    g.grabForce           = za::max(force, 0.f);
    g.grabHertz           = za::clamp(hertz, 0.5f, 30.f);
    g.heldLean            = za::clamp(lean, 0.2f, 1.f);
    g.yanked              = false;
    g.armHeldAt           = {-1.0, -1.0};
    const int num         = NUM_FOR_EDICT(ent);
    for (auto& grab : world->ragdollGrabs)
    {
        if (grab.num == num)
        {
            grab.motion = {};
        }
    }
    return true;
}

// A firm stance's limits (ragdollLimbHeld's `firm`): the most, and its pin's rate at most (Hz; the hands' is 16).
constexpr float limbFirmMost     = 36.f;
constexpr float limbPinHertzMost = 30.f;

// (The hand holding a leg gone `yank` m from where it took it: off its feet. A torso held by both hands hangs from
// them, its pin let go: lifted, it stays in its stagger, its muscles bearing its weight, and goes as it is let go of.)
// s: the holding hand's speed is evened over this (a tremble's spikes and a to-and-fro are no yank)
constexpr float limbHandEven = 0.1f;

// Measure the arm relative to the player. Walking or being knocked back
// moves the hand in world space without the player pulling on the grip.
static void updateGripMotion(World::RagdollGrab::Motion& motion, const glm::vec3& at, const edict_t* holder)
{
    const glm::vec3 arm = holder ? at - vec(holder->v.origin) / world->m2u : at;
    const float     dt  = static_cast<float>(qcvm->time - motion.holdSeen);
    if (motion.holdSeen >= 0.0 && dt > 1e-4f && dt < 0.2f)
    {
        const float blend = 1.f - za::exp(-dt / limbHandEven);
        motion.holdVel += ((at - motion.holdAt) / dt - motion.holdVel) * blend;
        motion.armVel += ((arm - motion.armAt) / dt - motion.armVel) * blend;
    }
    else
    {
        motion.holdVel = glm::vec3{0.f};
        motion.armVel  = glm::vec3{0.f};
    }
    motion.armAt    = arm;
    motion.holdAt   = at;
    motion.holdSeen = qcvm->time;
}

// Level or downward travel in one sustained pull. Lifting and short
// reversals do not accumulate towards a yank.
static float pullDistance(World::RagdollGrab::Motion& motion, const LimbHold& hold, float& speed)
{
    speed = glm::length(glm::vec3{motion.armVel.x, motion.armVel.y, za::min(motion.armVel.z, 0.f)});
    if (hold.pull <= 0.f || speed < za::max(hold.pullSpeed, 0.1f))
    {
        motion.pulling = false;
        return 0.f;
    }
    if (!motion.pulling)
    {
        motion.pulling  = true;
        motion.pullFrom = motion.armAt;
    }
    glm::vec3 way        = motion.armAt - motion.pullFrom;
    way.z                = za::min(way.z, 0.f);
    const float distance = glm::length(way);
    return distance >= hold.pull ? distance : 0.f;
}

// The player whose hand has this grab (null: none, or a number past the edicts).
static edict_t* grabHolder(const World::RagdollGrab& h)
{
    return h.player > 0 && h.player < qcvm->num_edicts ? EDICT_NUM(h.player) : nullptr;
}

static void holdFlyer(RagdollBodies& r, const LimbHold& hold)
{
    for (auto& h : world->ragdollGrabs)
    {
        edict_t* player = grabHolder(h);
        if (h.num != r.num || !player || !b3Body_IsValid(h.anchor))
            continue;
        const glm::vec3 v = vec(player->v.velocity) / world->m2u;
        updateGripMotion(h.motion, glmv(b3Body_GetPosition(h.anchor)), player);
        // A running grab or the downward part of a jump also loads the
        // grip, even if the arm stays still relative to the player.
        const bool running = glm::length(glm::vec2{v}) > 4.f;
        const bool falling = !hasFlag(player, FL_ONGROUND) && v.z < -2.5f;
        float      speed;
        if (running || falling || pullDistance(h.motion, hold, speed) > 0.f)
        {
            r.hovering = false;
            if (vr_knockdown_debug.value)
                Con_Printf("knockdown: %d pulled out of flight (%s)\n",
                           r.num,
                           running   ? "speed"
                           : falling ? "fall"
                                     : "yank");
            break;
        }
    }
}

bool ragdollLimbHeld(edict_t* ent, const LimbHold& hold)
{
    if (ent && world && hasFlag(ent, FL_FLY))
    {
        if (RagdollBodies* r = ragdollOf(NUM_FOR_EDICT(ent)); r && r->hovering)
            holdFlyer(*r, hold);
        return false;
    }
    const float    give = hold.give, pin = hold.pin, yank = hold.yank, firm = hold.firm, reach = hold.reach;
    const float    pulled = hold.pulled;
    RagdollBodies* rp     = limbGrabbed(ent);
    if (!rp)
    {
        return false;
    }
    ragactive::Stagger& g = rp->active.stagger;
    g.heldUntil           = qcvm->time + 0.2; // (a frame or two's slack: renewed each frame it is held)
    g.ledGive             = za::max(g.ledGive, za::max(give, 0.f));
    g.heldLegs            = 0;
    g.heldLegsUp          = 0;
    g.heldFirm            = za::clamp(firm, 1.f, limbFirmMost);
    g.heldReach           = g.heldPulled ? 1.f : za::clamp(reach, 0.f, 1.f);
    const int num         = NUM_FOR_EDICT(ent);
    int       torso       = 0; // hands on its pelvis, spine or chest
    g.handSpeed           = 0.f;
    g.handVel             = glm::vec3{0.f};
    int   hands           = 0;
    bool  lifting         = false;
    int   pullHand        = -1; // (foeshove4) the hand whose firm pull takes it over now
    float pullWay = 0.f, pullAt = 0.f;
    for (World::RagdollGrab& h : world->ragdollGrabs)
    {
        if (h.num != num || h.part < 0 || h.part >= rp->count || h.hand < 0 || h.hand > 1)
        {
            continue;
        }
        bool onLeg = false, onLimb = false;
        int  legs = 0;
        for (int limb = 0; limb < ragactive::limbCount; limb++)
        {
            const auto& ch = rp->active.chain[static_cast<za::SizeT>(limb)];
            const bool  on = h.part == ch[0] || h.part == ch[1];
            onLimb         = onLimb || on;
            const bool leg = on && (limb >= 2 || rp->active.quadruped);
            onLeg          = onLeg || leg;
            legs |= leg ? (1 << limb) : 0;
        }
        g.heldLegs |= legs;
        const bool onTorso = !onLimb && h.part != rp->rig->head;
        h.motion.torso     = onTorso;
        torso += onTorso ? 1 : 0;
        // (Where the hand took its leg; the hand gone on from there, dragging it: off its feet. The hand's, not the
        // leg's: a hell knight set down onto the floor as its stagger began moved its held thigh that far.)
        if (B3_IS_NULL(h.anchor) || !b3Body_IsValid(h.anchor))
        {
            continue;
        }
        auto&           motion = h.motion;
        const glm::vec3 at     = glmv(b3Body_GetPosition(h.anchor));
        const edict_t*  holder = grabHolder(h);
        if (motion.holdPart != h.part || motion.holdOn < 0) // (or just loaded: holdOn is not saved)
        {
            motion.holdOn = rp->rig->bones[h.part].joint == ragdoll::Joint::Loose ? looseHolder(*rp->rig, h.part) : h.part;
        }
        if (motion.holdPart != h.part)
        {
            motion.holdPart = h.part;
            motion.holdFrom = at;
        }
        // (foeshove3: the hand's own speed: a yank is the hand's, not its body's sway under a still one.)
        // A loose piece rides on the arm that holds it. Keep that arm out of the shove.
        for (za::SizeT side = 0; side < 2 && motion.holdOn >= 0; side++)
        {
            const auto& chain = rp->active.chain[side];
            if (motion.holdOn == chain[0] || motion.holdOn == chain[1] || rp->rig->bones[motion.holdOn].parent == chain[1])
            {
                g.armHeldAt[side] = qcvm->time;
            }
        }
        updateGripMotion(motion, at, holder);
        g.handSpeed = za::max(g.handSpeed, glm::length(motion.armVel));
        g.handVel += motion.holdVel;
        hands++;
        const glm::vec3 moved = at - motion.holdFrom;
        // (foeshove5: the hand on a leg gone up from where it took it, a sixth of its pelvis's height or more: it
        // lifts that leg (ragactive staggerOutcome's "a held foot off the floor"). A still hand on a thigh does not:
        // the foot of that leg up in its own shuffle took an enforcer held by two players over, 2 runs in 12.)
        g.heldLegsUp |= moved.z > ragactive::heldLegRaise * g.height ? legs : 0;
        // (foeshove3: led off its place by the hand: its steps after its own sway in full from here.)
        g.heldPulled = g.heldPulled || glm::length(moved) > za::max(pulled, 0.05f);
        g.yanked     = g.yanked || (onLeg && glm::length(moved) > za::max(yank, 0.05f));
        // A straight lift never counts as a horizontal pull. Let a light enemy lose
        // its stance before the pin stretches the hand past its slip distance.
        lifting = lifting || (moved.z > za::max(yank, 0.05f) && moved.z > ragactive::heldLegRaise * g.height);
        // (foeshove4: a firm pull, by any part. Before, a pull worked only through its body walking out from under
        // itself: a grunt pulled 0.7 m in 0.4 s went over 2 to 3 s later, as late as one held in a still hand
        // (measured on origin/next: 2.05 s pulled, 2.16 s still). The arm's way in one go (the hand against its
        // player's place), level or down (a lift is none), counted from where its evened speed passed the pull's
        // and only while it stays past it: a tremble, a to-and-fro and a slow lead never add up.)
        float       speed;
        const float way = pullDistance(motion, hold, speed);
        if (way > 0.f && pullHand < 0)
        {
            pullHand = h.hand;
            pullWay  = way;
            pullAt   = speed;
        }
    }
    // (Held up by both hands at its torso it hangs from them: carried about, not pulled over.)
    g.yanked = g.yanked || (lifting && torso < 2);
    if (pullHand >= 0 && torso < 2 && !g.yanked)
    {
        g.yanked = true;
        if (vr_knockdown_debug.value)
        {
            Con_Printf(
                "stagger: %d pulled off its feet by hand %d: its way %.2f m in one go at %.2f m/s (a pull of %.2f "
                "m at %.2f m/s or more takes its kind over)\n",
                num,
                pullHand,
                pullWay,
                pullAt,
                hold.pull,
                za::max(hold.pullSpeed, 0.1f));
        }
    }
    g.handVel = hands > 0 ? g.handVel / static_cast<float>(hands) : g.handVel;
    // (Its pin eased while held: a yank overpowers its stance, a pull leads it; back as it is let go of. Both hands on
    // its torso: let go of it all, it hangs from the hands.)
    g.pinFree = g.pinFree < 0.f ? rp->active.pin.force : g.pinFree;
    if (g.pinFree > 0.f)
    {
        rp->active.pin.force = torso >= 2 ? 0.f : g.pinFree * za::clamp(pin, 0.05f, 1.f);
    }
    g.heldTorso = torso >= 2;
    // (Its pin's spring by how firm it stands: a spring's stiffness goes with its rate squared.)
    g.pinHertzFree       = g.pinHertzFree < 0.f ? rp->active.pin.hertz : g.pinHertzFree;
    rp->active.pin.hertz = za::min(g.pinHertzFree * za::sqrt(g.heldFirm), limbPinHertzMost);
    return true;
}

bool ragdollLimbStance(edict_t* ent, LimbStance& out)
{
    const RagdollBodies* rp = limbGrabbed(ent);
    if (!rp)
    {
        return false;
    }
    const ragactive::Stagger& g = rp->active.stagger;
    out.lean                    = g.lean;
    out.limit = za::clamp(vr_ragdoll_active_stagger_lean.value, 5.f, 80.f) * za::clamp(g.heldLean, 0.2f, 1.f);
    out.hand  = qcvm->time < g.heldUntil ? g.handSpeed : 0.f;
    glm::vec3 momentum{0.f};
    float     mass = 0.f;
    for (int b = 0; b < rp->count; b++)
    {
        if (partCut(*rp, b))
        {
            continue;
        }
        const b3BodyId body = rp->body[static_cast<za::SizeT>(b)];
        const float    m    = b3Body_GetMass(body);
        momentum += glmv(b3Body_GetLinearVelocity(body)) * m;
        mass += m;
    }
    out.speed = mass > 0.f ? glm::length(glm::vec3{momentum.x, momentum.y, 0.f}) / mass : 0.f;
    return true;
}

bool ragdollLimbShove(edict_t* ent, const LimbShove& s)
{
    RagdollBodies* rp = limbGrabbed(ent);
    if (!rp)
    {
        return false;
    }
    ragactive::Stagger& g = rp->active.stagger;
    const float         k = s.byArm ? 1.f : 1.f / world->m2u;
    g.shoveUntil          = qcvm->time + 0.2; // (a frame or two's slack: renewed each frame of its shove)
    g.shoveAt             = s.at / world->m2u;
    g.shoveHand           = {s.hand[1] * k, s.hand[0] * k}; // (arm 0 its left)
    g.shoveByArm          = s.byArm;
    g.shoveYaw            = glm::radians(za::clamp(s.yaw, -60.f, 60.f));
    g.shovePitch          = glm::radians(za::clamp(s.pitch, -45.f, 45.f));
    g.shoveWeight         = za::clamp(s.weight, 0.f, 1.f);
    g.shoveStrength       = za::clamp(s.strength, 0.f, 3.f);
    g.shoveLunge          = za::clamp(s.lunge, -0.6f, 0.8f);
    g.shoveSink           = za::clamp(s.sink, 0.f, 0.3f);
    return true;
}

// s: a limb grab let go of this soon after a hold slipped off it is that slip's (the same server frame's, or the next's)
constexpr double slipRecent = 0.1;

int ragdollLimbRelease(edict_t* ent, LimbRelease& p, float& speed)
{
    speed             = 0.f;
    p.slipped         = false;
    RagdollBodies* rp = limbGrabbed(ent);
    if (!rp)
    {
        return 0;
    }
    RagdollBodies&    r = *rp;
    ragactive::State& a = r.active;
    // Its body's motion (level, m/s): its parts' momentum over its mass.
    glm::vec3 momentum{0.f};
    float     mass = 0.f;
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
        const float    m    = b3Body_GetMass(body);
        momentum += glmv(b3Body_GetLinearVelocity(body)) * m;
        mass += m;
    }
    const glm::vec3 vel{mass > 0.f ? momentum.x / mass : 0.f, mass > 0.f ? momentum.y / mass : 0.f, 0.f};
    speed               = glm::length(vel);
    a.stagger.heldUntil = -1.0;
    if (a.stagger.pinFree > 0.f)
    {
        a.pin.force = a.stagger.pinFree;
    }
    a.stagger.pinFree = -1.f;
    if (a.stagger.pinHertzFree > 0.f)
    {
        a.pin.hertz = a.stagger.pinHertzFree;
    }
    a.stagger.pinHertzFree = -1.f;
    a.stagger.heldFirm     = 1.f;
    if (p.shoved || (r.slipAt >= 0.0 && qcvm->time - r.slipAt <= slipRecent))
    {
        // (Slipped out of the hands: it catches itself and fights on, unless it leans too far to: over along its lean,
        // its own motion's if it has one.)
        p.slipped = !p.shoved;
        p.lean    = a.stagger.lean;
        const float limit = za::clamp(vr_ragdoll_active_stagger_lean.value, 5.f, 80.f) * za::clamp(p.slipLean, 0.1f, 1.f);
        p.leanMost = limit;
        // (foeshove3: one that shoved its holder off catches itself whatever its lean: the lean is its push's own
        // lunge, and it was not too steep as its wind-up began. An armed knight read 29 to 33 degrees of its 25 as
        // its push landed and went over on its face after pushing.)
        if (p.shoved || a.stagger.lean <= limit)
        {
            // (foeshove4: and in the moment until it is back in its animation its stagger's own rules don't take it
            // over either (only no floor does): a grunt held in a struggling hand pushed, "recovers", and fell 0.03 s
            // later leaning 32 of 30 degrees with its steps taken, 3 runs of 4; an armed knight in a still hand 1 of 4.)
            a.stagger.sure      = a.stagger.sure || p.shoved;
            a.stagger.recoverAt = static_cast<float>(qcvm->time - a.begun) + za::max(p.quick, 0.f);
            return 1;
        }
        const glm::vec3 along = speed > 0.2f ? vel / speed : a.stagger.dir;
        startFall(ent, r, glm::length(along) > 1e-3f ? along : glm::vec3{1.f, 0.f, 0.f}, 0u, 0.f, false);
        return 3;
    }
    if (speed < za::max(p.weak, 0.f))
    {
        // (Let go gently: back into its animation in a moment, however it stands: its stagger's hand-back blends it.)
        a.stagger.recoverAt = static_cast<float>(qcvm->time - a.begun) + za::max(p.quick, 0.f);
        return 1;
    }
    const glm::vec3 dir     = vel / speed;
    const bool      over    = speed >= za::max(p.topple, p.weak);
    const float     push    = za::clamp(speed * za::max(p.push, 0.f), 0.1f, 2.f);
    const float     reach   = speed * 0.25f * world->m2u; // (a quarter of a second's motion carried on: units)
    const int       outcome = ragdollRestagger(ent, dir, push, za::clamp(p.balance, 0.f, 1.f), reach, 1.f, over);
    return outcome == 1 ? 3 : outcome == 2 ? 2 : 0;
}

bool ragdollThrown(edict_t* ent, const glm::vec3& dir, const glm::vec3* palms, int count, float legsHold)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        return false;
    }
    za::U32 slack = 0u;
    for (int i = 0; i < count; i++)
    {
        float     distance = 0.f;
        const int part     = nearestPart(*rp, palms[i], distance);
        slack |= part >= 0 && distance < 24.f ? (1u << part) : 0u;
    }
    startFall(ent, *rp, dir, slack, 0.6f, true, legsHold);
    return true;
}

bool ragdollMarkThrown(edict_t* ent, const glm::vec3* velocity)
{
    RagdollBodies* rp = ent && world ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        return false;
    }
    rp->thrownAt   = qcvm->time;
    rp->thrownPeak = 0.f;
    if (!velocity || glm::length(*velocity) < 0.01f)
    {
        return true;
    }
    const b3Vec3 v = b3v(glmv(world->toM(*velocity)));
    for (int b = 0; b < rp->count; b++)
    {
        const b3BodyId body = rp->body[static_cast<za::SizeT>(b)];
        if (!B3_IS_NULL(body) && b3Body_IsValid(body))
        {
            b3Body_SetLinearVelocity(body, v);
            b3Body_SetAwake(body, true);
        }
    }
    return true;
}

bool ragdollGrace(edict_t* ent, int player, float seconds)
{
    const int            num = ent && world ? NUM_FOR_EDICT(ent) : 0;
    const RagdollBodies* rp  = num > 0 ? ragdollOf(num) : nullptr;
    if (!rp)
    {
        return false;
    }
    for (World::Grace& g : world->graces)
    {
        if (g.num == num && g.player == player && g.ragdoll)
        {
            g.until = g.born == rp->born ? za::max(g.until, qcvm->time + seconds) : qcvm->time + seconds;
            g.born  = rp->born;
            return true;
        }
    }
    World::Grace g;
    g.num     = num;
    g.player  = player;
    g.born    = rp->born;
    g.until   = qcvm->time + seconds;
    g.ragdoll = true;
    world->graces.pushBack(g);
    return true;
}

bool ragdollTopple(edict_t* ent, const glm::vec3& dir, float topple, float spin, float feetSpeed, float toppleHold, float launch, bool whole)
{
    RagdollBodies* rp = ent ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        return false;
    }
    RagdollBodies& r = *rp;
    // Its parts' middles and masses (metres), their shared motion (the throw's push and lift: createRagdoll's entVel),
    // how high it stands.
    float                                   lowest = 1e30f, highest = -1e30f, mass = 0.f;
    glm::vec3                               shared{0.f}, middle{0.f};
    za::Array<glm::vec3, ragdoll::maxBones> at{};
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId body           = r.body[static_cast<za::SizeT>(b)];
        at[static_cast<za::SizeT>(b)] = glmv(b3Body_GetWorldCenter(body));
        if (r.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue; // (his gun, welded in his hand: moved as the hand is, not counted)
        }
        const float m = b3Body_GetMass(body);
        mass += m;
        shared += glmv(b3Body_GetLinearVelocity(body)) * m;
        middle += at[static_cast<za::SizeT>(b)] * m;
        lowest  = za::min(lowest, at[static_cast<za::SizeT>(b)].z);
        highest = za::max(highest, at[static_cast<za::SizeT>(b)].z);
    }
    if (mass <= 0.f)
    {
        return false;
    }
    shared /= mass;
    middle /= mass;
    // Its feet: the parts in the lowest quarter of its height (their middles), standing on the floor (its box's bottom).
    const float floor  = za::min(glmv(world->toM(vec(ent->v.absmin))).z, lowest);
    const float height = za::max(highest - floor, 0.05f);
    glm::vec3   pivot{0.f};
    int         feet = 0;
    r.pinned         = 0u;
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose ||
            at[static_cast<za::SizeT>(b)].z > lowest + 0.25f * (highest - lowest))
        {
            continue;
        }
        pivot += at[static_cast<za::SizeT>(b)];
        feet++;
        r.pinned |= 1u << b;
    }
    pivot = feet > 0 ? pivot / static_cast<float>(feet) : middle;
    // The sweep: the feet go back at `sweep` m/s (held so until it has turned a quarter, at most toppleHold: then they fly
    // on as they go) while the top keeps topple * height: the whole turns at topple + sweep / height about a pivot sweep /
    // turn above the feet (at most its middle height: in place); no sweep, about the floor under them, held toppleHold.
    const float sweep    = whole ? 0.f : za::max(feetSpeed, 0.f) / world->m2u;
    const float turnRate = topple + sweep / height;
    pivot.z  = sweep > 0.f && turnRate > 0.f ? za::min(pivot.z + sweep / turnRate, floor + 0.5f * height) : floor;
    r.feet   = r.pinned;
    r.pinned = whole ? 0u : r.pinned; // (whole: nothing held, its feet go on over the edge with the rest)
    const float hold = whole                           ? 0.f
                       : sweep > 0.f && turnRate > 0.f ? za::min(toppleHold, 0.5f * 3.14159265f / turnRate)
                                                       : toppleHold;
    r.pinUntil       = qcvm->time + static_cast<double>(hold);
    r.pinVel         = -glm::vec2{dir.x, dir.y} * sweep;
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::vec3 over = glm::cross(up, dir) * turnRate; // (the top goes along dir)
    const glm::vec3 turn = up * spin;
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId  body   = r.body[static_cast<za::SizeT>(b)];
        const glm::vec3 p      = at[static_cast<za::SizeT>(b)];
        const float     share  = za::clamp((p.z - floor) / height, 0.f, 1.f);
        glm::vec3       offset = p - middle;
        offset.z               = 0.f;
        const glm::vec3 lin    = glmv(b3Body_GetLinearVelocity(body));
        const glm::vec3 kept   = whole ? lin - glm::vec3{shared.x, shared.y, 0.f} * (1.f - launch)
                                       : lin - shared * (1.f - share * launch);
        b3Body_SetLinearVelocity(body, b3v(kept + glm::cross(over, p - pivot) + glm::cross(turn, offset)));
        b3Body_SetAngularVelocity(body, b3v(glmv(b3Body_GetAngularVelocity(body)) + over + turn));
        b3Body_SetAwake(body, true);
    }
    if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
    {
        Con_Printf(
            "ragdoll: %d thrown over its feet: %.0f deg/s (topple %.0f, its feet swept back at %.0f u/s, the pivot "
            "%.1f units up) towards %.2f %.2f, spin %.0f deg/s, %d feet held %.2f s, %.0f units tall, its launch "
            "%.0f u/s %s\n",
            NUM_FOR_EDICT(ent),
            glm::degrees(turnRate),
            glm::degrees(topple),
            sweep * world->m2u,
            (pivot.z - floor) * world->m2u,
            dir.x,
            dir.y,
            glm::degrees(spin),
            whole ? 0 : feet,
            hold,
            height * world->m2u,
            glm::length(shared) * world->m2u,
            whole ? "kept whole (over a ledge)" : "shared by height");
    }
    return true;
}

bool ragdollShove(edict_t* ent, const glm::vec3& dir, const RagdollShove& p)
{
    RagdollBodies* rp = ent ? ragdollOf(NUM_FOR_EDICT(ent)) : nullptr;
    if (!rp)
    {
        return false;
    }
    RagdollBodies&             r = *rp;
    RagdollBodies::ShoveDrive& d = r.shove;
    if (p.ledge)
    {
        // (Pushed whole and turned as it goes over, its launch cut to `keep`: ragdollTopple's whole; then kept going.)
        float     speed = 0.f;
        glm::vec3 com{0.f};
        float     mass = 0.f;
        for (int b = 0; b < r.count; b++)
        {
            if (partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose)
            {
                continue;
            }
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            const float    m    = b3Body_GetMass(body);
            mass += m;
            com += glmv(b3Body_GetWorldCenter(body)) * m;
            speed += glm::dot(glmv(b3Body_GetLinearVelocity(body)), dir) * m;
        }
        if (mass <= 0.f || !ragdollTopple(ent, dir, p.topple, 0.f, 0.f, 0.f, p.keep, true))
        {
            return false;
        }
        d         = RagdollBodies::ShoveDrive{};
        d.on      = true;
        d.ledge   = true;
        d.maxSpin = za::max(p.maxSpin, 0.1f);
        d.rate    = za::max(p.topple, 0.f);
        d.angle   = za::max(p.angle, 0.f);
        d.start   = qcvm->time;
        d.dir     = dir;
        d.speed   = za::max(speed / mass * p.keep, p.minSpeed / world->m2u);
        d.reach   = p.reach / world->m2u;
        d.over    = p.over;
        d.from    = com / mass;
        d.floor   = glmv(world->toM(vec(ent->v.absmin))).z;
        if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
        {
            Con_Printf(
                "ragdoll: %d shoved over a ledge: kept at %.0f u/s along the shove until %.0f units on (then at most "
                "%.0f u/s), turning %.0f deg/s\n",
                NUM_FOR_EDICT(ent),
                d.speed * world->m2u,
                p.reach,
                d.speed * world->m2u * za::min(d.over, 1.f),
                glm::degrees(p.topple));
        }
        startFall(ent, r, dir, 0u, 0.f, false);
        // (Sent flying: turned by the blow, its limbs flailing: ragflail. Its turn over the edge is the drive's until
        // it leans its angle, then free: box3d driveShove.)
        const float spin = launchSpin(r, dir, d.speed, 1.f);
        if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll: %d shoved over a ledge: turned %.0f deg/s by the blow\n",
                       NUM_FOR_EDICT(ent),
                       glm::degrees(spin));
        }
        return true;
    }
    // Its parts' middles, masses and launch (metres), how high it stands, its feet (the lowest quarter).
    float                                   lowest = 1e30f, highest = -1e30f, mass = 0.f;
    glm::vec3                               com{0.f}, shared{0.f};
    za::Array<glm::vec3, ragdoll::maxBones> at{};
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId body           = r.body[static_cast<za::SizeT>(b)];
        at[static_cast<za::SizeT>(b)] = glmv(b3Body_GetWorldCenter(body));
        if (r.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        const float m = b3Body_GetMass(body);
        mass += m;
        com += at[static_cast<za::SizeT>(b)] * m;
        shared += glmv(b3Body_GetLinearVelocity(body)) * m;
        lowest  = za::min(lowest, at[static_cast<za::SizeT>(b)].z);
        highest = za::max(highest, at[static_cast<za::SizeT>(b)].z);
    }
    if (mass <= 0.f)
    {
        return false;
    }
    com /= mass;
    shared /= mass;
    const float floor  = za::min(glmv(world->toM(vec(ent->v.absmin))).z, lowest);
    const float height = za::max(highest - floor, 0.05f);
    d                  = RagdollBodies::ShoveDrive{};
    r.pinned           = 0u;
    r.feet             = 0u;
    float meanShare    = 0.f;
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const float share                  = za::clamp((at[static_cast<za::SizeT>(b)].z - floor) / height, 0.f, 1.f);
        d.share[static_cast<za::SizeT>(b)] = share;
        if (r.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        meanShare += share * b3Body_GetMass(r.body[static_cast<za::SizeT>(b)]);
        r.feet |= at[static_cast<za::SizeT>(b)].z <= lowest + 0.25f * (highest - lowest) ? 1u << b : 0u;
    }
    // Its travel: its pelvis `travel` units on when it lies (what is seen of where it went; the turn about its feet
    // carries it its own height on, the drive the rest), at most the shove's own speed, over at least the turn's time.
    const float launch   = za::max(glm::dot(shared, dir), 0.f);
    const float pelvisUp = (partCut(r, 0) ? com.z : at[0].z) - floor;
    const float turned   = pelvisUp * za::sin(za::clamp(p.angle, 0.f, 3.14159265f * 0.5f));
    const float drive    = launch > 0.f ? za::max(p.travel / world->m2u - turned, 0.f) : 0.f;
    const float duration = za::max(za::max(p.time, 0.05f), launch > 0.f ? 2.f * drive / launch : 0.f);
    d.on                 = true;
    d.start              = qcvm->time;
    d.dir                = dir;
    d.speed              = 2.f * drive / duration;
    d.decel              = d.speed / duration;
    d.duration           = duration;
    d.pelvis0            = partCut(r, 0) ? com : at[0];
    d.pelvisUp           = pelvisUp;
    d.from               = com;
    d.angle              = za::max(p.angle, 0.f);
    d.time               = d.angle > 0.f ? za::max(p.time, 0.05f) : 0.f;
    d.lag                = za::clamp(p.lag, 0.f, 1.f);
    d.maxSpin            = za::max(p.maxSpin, 0.1f);
    d.meanShare          = meanShare / mass;
    // Its start: the shove's launch along it replaced by the travel's (its hop kept), no turn yet.
    for (int b = 0; b < r.count; b++)
    {
        if (partCut(r, b))
        {
            continue;
        }
        const b3BodyId  body = r.body[static_cast<za::SizeT>(b)];
        const glm::vec3 lin  = glmv(b3Body_GetLinearVelocity(body));
        b3Body_SetLinearVelocity(body, b3v(glm::vec3{d.dir.x * d.speed, d.dir.y * d.speed, lin.z}));
        b3Body_SetAngularVelocity(body, b3Vec3{0.f, 0.f, 0.f});
        b3Body_SetAwake(body, true);
    }
    if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
    {
        Con_Printf(
            "ragdoll: %d shoved down: %.0f units on (%.0f of it its turn about its feet), %.0f u/s slowing to none "
            "over %.2f s (its launch %.0f u/s); turned %.0f deg over %.2f s, its feet %.2f behind, at most %.0f "
            "deg/s; %.0f units tall\n",
            NUM_FOR_EDICT(ent),
            p.travel,
            turned * world->m2u,
            d.speed * world->m2u,
            duration,
            launch * world->m2u,
            glm::degrees(d.angle),
            d.time,
            d.lag,
            glm::degrees(d.maxSpin),
            height * world->m2u);
    }
    startFall(ent, r, dir, 0u, 0.f, false);
    return true;
}

bool ragdollStance(int num, glm::vec3& pelvis, glm::vec3& head, glm::vec3& feet)
{
    RagdollBodies* r = ragdollOf(num);
    if (!r || r->count < 1)
    {
        return false;
    }
    const auto centre  = [&](int b) { return world->toU(b3Body_GetWorldCenter(r->body[static_cast<za::SizeT>(b)])); };
    const auto counted = [&](int b) { return !partCut(*r, b) && r->rig->bones[b].joint != ragdoll::Joint::Loose; };
    if (r->feet == 0u)
    {
        // (Not toppled: its feet the parts in its lowest quarter now, as ragdollTopple's, kept for the next calls.)
        float lowest = 1e30f, highest = -1e30f;
        for (int b = 0; b < r->count; b++)
        {
            lowest  = counted(b) ? za::min(lowest, centre(b).z) : lowest;
            highest = counted(b) ? za::max(highest, centre(b).z) : highest;
        }
        for (int b = 0; b < r->count; b++)
        {
            r->feet |= counted(b) && centre(b).z <= lowest + 0.25f * (highest - lowest) ? 1u << b : 0u;
        }
    }
    pelvis        = centre(0);
    int       top = r->rig->head >= 0 && r->rig->head < r->count && !partCut(*r, r->rig->head) ? r->rig->head : -1;
    glm::vec3 sum{0.f};
    int       held = 0;
    for (int b = 0; b < r->count; b++)
    {
        if (!counted(b))
        {
            continue;
        }
        const glm::vec3 c = centre(b);
        if ((r->feet & (1u << b)) != 0u)
        {
            sum += c;
            held++;
        }
        top = r->rig->head < 0 && (top < 0 || c.z > centre(top).z) ? b : top;
    }
    head = top >= 0 ? centre(top) : pelvis;
    feet = held > 0 ? sum / static_cast<float>(held) : pelvis;
    return true;
}

// A body's active get-ups lapsed (RagdollBodies::riseLapses) before it gets up the old way (blended from the floor).
constexpr int riseLapsesMost = 2;

namespace
{
// Recover vertically from the body's current position. Never search for a
// nearby floor or jump to the other side of a low ceiling.
int resumeFlight(edict_t* ent, RagdollBodies* body, const glm::vec3& mins, const glm::vec3& maxs)
{
    glm::vec3 pelvis = body ? world->toU(b3Body_GetWorldCenter(body->body[0])) : vec(ent->v.origin);
    // A hovering grip already supports the pelvis above the model origin.
    // Using that height as the origin would raise it with every release.
    if (body && body->hovering)
        pelvis.z -= b3Body_GetLocalCenter(body->body[0]).z * world->m2u;
    vec3_t lo{mins.x, mins.y, mins.z}, hi{maxs.x, maxs.y, maxs.z};
    // The scrag is taller than Quake's 56-unit BSP hull 1. Check the
    // additional height against brushes and leave the tail clear of the
    // floor when possible. A low opening can still fit a lower hover.
    const float hover = body && body->hovering ? 0.f : 16.f;
    const float extra = za::max(0.f, maxs.z - mins.z - 56.f);
    for (float lift = 0.f; lift <= -mins.z + 12.f; lift += 4.f)
    {
        vec3_t          at{pelvis.x, pelvis.y, pelvis.z + lift};
        const glm::vec3 top{at[0], at[1], at[2] + maxs.z};
        const trace_t   column = worldtrace::serverLine(pelvis, top, ent, MOVE_NORMAL);
        if (column.startsolid || column.allsolid || column.fraction < 1.f)
            break;
        vec3_t        above{at[0], at[1], at[2] + extra + hover};
        const trace_t room = SV_Move(at, lo, hi, above, MOVE_NOMONSTERS, ent);
        const float   rise = room.fraction * (extra + hover) - extra;
        if (room.startsolid || room.allsolid || rise < 0.f)
            continue;
        above[2]             = at[2] + rise;
        const trace_t flight = SV_Move(at, lo, hi, above, MOVE_NORMAL, ent);
        if (flight.startsolid || flight.allsolid)
            continue;
        const glm::vec3 spot = vec(flight.endpos);
        if (body)
            handBack(ent, *body, 0, glm::radians(ent->v.angles[1]), spot, za::max(vr_knockdown_blend.value, 0.f), "resumes flight");
        else
        {
            store(spot, ent->v.origin);
            ent->v.frame = 0.f;
        }
        return 3;
    }
    if (vr_knockdown_debug.value >= 2.f)
        Con_Printf("knockdown: %d no room to resume flight at %.0f %.0f %.0f\n",
                   NUM_FOR_EDICT(ent),
                   pelvis.x,
                   pelvis.y,
                   pelvis.z);
    return 0;
}
} // namespace

int ragdollGetUp(edict_t* ent, int frameA, int frameB, const glm::vec3& mins, const glm::vec3& maxs, float range, bool anywhere)
{
    if (!world || !ent || ent->free)
    {
        return 0;
    }
    const int      num = NUM_FOR_EDICT(ent);
    RagdollBodies* r   = ragdollOf(num);
    if (hasFlag(ent, FL_FLY))
    {
        if (ragdollHolder(num))
            return 0;
        return resumeFlight(ent, r, mins, maxs);
    }
    if (!r || !r->rig)
    {
        return 0;
    }
    const ragdoll::Rig& rig = *r->rig;
    // Hanging from a ledge or pulling itself up (vr_ragdoll_active_pullup): it stays down until it is over (asked again
    // after vr_knockdown_retry).
    if (ragactive::climbing(r->active))
    {
        return 0;
    }
    // Carried in a liquid by a player's hand (archive/ROUND22.md, "Carried into water: no snap back"): it swims in his
    // grip and stays down until let go of (then it paddles to where it can stand, as one shoved in, the QC's give-up in
    // a liquid timed from then: -1, asked again).
    if (!r->active.rise.on && liquidAt(world->toU(b3Body_GetPosition(r->body[0]))))
    {
        for (const World::RagdollGrab& g : world->ragdollGrabs)
        {
            if (g.num == num)
            {
                if (vr_knockdown_debug.value && !r->heldWet)
                {
                    Con_Printf("knockdown: %d held in a liquid: stays down until let go of\n", num);
                }
                r->heldWet = true;
                return -1;
            }
        }
    }
    r->heldWet = false;
    // Its body rising (vr_ragdoll_active_getup): on until it stands (-1), then handed back there (3 or 4: risen), if
    // its spot is still free (it was chosen 1-2.5 s ago: the player or a monster may stand there now).
    if (r->active.on && r->active.rise.on)
    {
        r->active.rise.polled = qcvm->time;
        if (!r->active.rise.done)
        {
            return -1;
        }
        followRiseFloor(*r);
        const int              frame  = static_cast<int>(ragactive::clipFrame(r->active, qcvm->time) + 0.5f);
        const int              which  = r->riseWhich;
        const b3WorldTransform pelvis = b3Body_GetTransform(r->body[0]);
        const glm::vec3        from   = fromB3(pelvis.q) * (rig.bones[0].pivot * r->scale) + world->toU(pelvis.p);
        glm::vec3              spot{0.f};
        if (standSpot(ent, from, r->riseSpot, mins, maxs, 24.f, spot))
        {
            if (vr_knockdown_debug.value && glm::distance(spot, r->riseSpot) > 0.5f)
            {
                Con_Printf("getup: %d risen, its spot taken: stands %.0f units off it\n",
                           num,
                           glm::distance(spot, r->riseSpot));
            }
            r->riseAsked = false;
            handBack(ent, *r, frame, r->riseYaw, spot, za::max(vr_ragdoll_active_getup_blend.value, 0.f), "risen");
            return which + 2;
        }
        // (No room left: it holds on a moment, standing, then slumps and tries again later.)
        r->riseStuck = r->riseStuck < 0.0 ? qcvm->time : r->riseStuck;
        if (qcvm->time - r->riseStuck <= 0.5)
        {
            return -1;
        }
        if (vr_knockdown_debug.value)
        {
            Con_Printf("getup: %d risen but its spot is taken: it slumps\n", num);
        }
        ragactive::lapse(r->active, activeParts(*r), qcvm->time);
    }
    // Its last rise lapsed (lost its pose, or its spot taken) while still asked for: it waits vr_knockdown_retry before
    // trying again (asked again at once, it was pulled in again mid-slump, for ever).
    if (r->riseAsked)
    {
        r->riseAsked = false;
        r->riseStuck = -1.0;
        r->riseLapses++;
        if (vr_knockdown_debug.value)
        {
            Con_Printf("getup: %d its get-up lapsed (%d so far): tries again later%s\n",
                       num,
                       r->riseLapses,
                       r->riseLapses >= riseLapsesMost ? " (blended from the floor)" : "");
        }
        return 0;
    }
    float       yawA = 0.f, yawB = 0.f;
    glm::vec3   atA{0.f}, atB{0.f};
    const float errA = frameA >= 0 ? fitFrame(*r, frameA, yawA, atA) : 1e30f;
    const float errB = frameB >= 0 ? fitFrame(*r, frameB, yawB, atB) : 1e30f;
    if (errA >= 1e29f && errB >= 1e29f)
    {
        return 0;
    }
    // The Hell Knight's second death is airborne for almost half a second in reverse.
    // Keep the ordinary pose fit for passive recoveries and if the first clip is missing.
    const ActiveClass*     riser  = activeClassOf(ent);
    const b3WorldTransform pelvis = b3Body_GetTransform(r->body[0]);
    const glm::vec3        from   = fromB3(pelvis.q) * (rig.bones[0].pivot * r->scale) + world->toU(pelvis.p);
    const bool  activeRise = vr_ragdoll_active_getup.value != 0.f && riser && activeLiving(ent) && !riser->blendsUp &&
                             !anywhere && !liquidAt(from) && r->riseLapses < riseLapsesMost;
    const bool  grounded   = activeRise && riser->groundedRise && errA < 1e29f;
    const int   which      = errB < errA && !grounded ? 2 : 1;
    const float yaw        = which == 2 ? yawB : yawA;
    const glm::vec3 at     = which == 2 ? atB : atA;
    glm::vec3       spot;
    edict_t*        floor = nullptr;
    if (!standSpot(ent, from, at, mins, maxs, range, spot, anywhere ? StandQuery::Anywhere : StandQuery::Nearby, nullptr, &floor))
    {
        if (vr_knockdown_debug.value)
        {
            Con_Printf("knockdown: %d no room to get up within %.0f units%s: stays down\n",
                       num,
                       range,
                       anywhere ? " (anywhere)" : "");
        }
        return 0;
    }

    // Its body rises (vr_ragdoll_active_getup, its kind's; not in a liquid, nor anywhere: those stand up as before):
    // its get-up's frames from the chosen one (its own fall-and-rise on to its end, or a death backwards to its first),
    // after a moment pulled into it (longer the more its pelvis must turn and the farther the place).
    const int chosen = which == 2 ? frameB : frameA;
    // (A grab-only kind's get-up is the blended one, as after any other knockdown of its.)
    if (activeRise)
    {
        const int last = getupEnd(rig, chosen, 12, ragdoll::deathProgress(rig, chosen) >= 0.f);
        if (last != chosen)
        {
            glm::quat pr;
            glm::vec3 pt;
            ragdoll::bonePose(rig, ragdoll::poseOfFrame(rig.model, chosen), 0, pr, pt);
            const glm::quat want = glm::angleAxis(yaw, glm::vec3{0.f, 0.f, 1.f}) * pr;
            const float turn = 2.f *
                               za::acos(za::clamp(za::abs(glm::dot(glm::normalize(want), fromB3(pelvis.q))), 0.f, 1.f));
            const float away = glm::length(glm::vec2{spot - at});
            beginLiving(*r, ent);
            ragactive::RiseInfo ri;
            ri.first = chosen;
            ri.last  = last;
            ri.rolls = riser->rolls;
            // (Times its monster group's Get-Up Speed: the Mini Bosses rise faster. An elite's pace too: QC ragdollpace.)
            ri.fps = 10.f *
                     za::clamp(vr_knockdown_getup_speed.value * za::max(mgroups::value(ent, mgroups::Param::GetUp), 0.1f),
                               0.1f,
                               10.f) *
                     za::clamp(vr_ragdoll_active_getup_pace.value, 0.1f, 3.f) * r->risePace;
            ri.prep = (0.35f + 0.4f * turn / glm::pi<float>() + 0.3f * za::min(away / 48.f, 1.f)) / r->risePace;
            // Some rises continue after the hips are up. Borrow time from the pull-in
            // to play the full clip while keeping the same handoff time.
            if (last > chosen && riser->riseSteps > last - chosen)
            {
                const int finish = getupEnd(rig, last, riser->riseSteps - (last - chosen), false);
                if (finish > last)
                {
                    const float clip  = static_cast<float>(last - chosen) / ri.fps;
                    const float start = za::min(static_cast<float>(finish - last) / ri.fps, 0.4f * ri.prep);
                    ri.prep -= start;
                    ri.fps     = static_cast<float>(finish - chosen) / (clip + start);
                    ri.last    = finish;
                    ri.compact = true;
                }
            }
            ri.origin = glmv(world->toM(spot));
            ri.yaw    = yaw;
            ragactive::beginRise(r->active, activeParts(*r), ri, qcvm->time);
            r->riseWhich = which;
            r->riseSpot  = spot;
            r->riseFloor = EntRef{floor};
            if (r->riseFloor)
                r->riseFloorOrigin = geom::vec(floor->v.origin);
            r->riseYaw   = yaw;
            r->riseAsked = true;
            r->riseStuck = -1.0;
            if (vr_knockdown_debug.value)
            {
                Con_Printf(
                    "getup: %d rises through frames %d to %d (fit %.0f), %.0f units from where it lay (at %.0f %.0f %.0f), "
                    "its pelvis to turn %.0f deg: pulled in over %.2f s, then %.2f s\n",
                    num,
                    chosen,
                    ri.last,
                    which == 2 ? errB : errA,
                    glm::length(glm::vec2{spot - at}),
                    spot.x,
                    spot.y,
                    spot.z,
                    glm::degrees(turn),
                    ri.prep,
                    static_cast<float>(za::abs(ri.last - chosen)) / ri.fps);
            }
            return -1;
        }
    }

    // Its last pose kept for the blend, the hands holding it let go, its parts gone.
    handBack(ent, *r, chosen, yaw, spot, za::max(vr_knockdown_blend.value, 0.f), "gets up (blended from the floor)");
    if (vr_knockdown_debug.value)
    {
        const float other = which == 2 ? errA : errB;
        Con_Printf("knockdown: %d gets up from frame %d (fit %.0f, the other's %.0f), %.0f units from where it lay, yaw %.0f\n",
                   num,
                   which == 2 ? frameB : frameA,
                   which == 2 ? errB : errA,
                   other < 1e29f ? other : -1.f,
                   glm::length(glm::vec2{spot - at}),
                   glm::degrees(yaw));
    }
    return which;
}
} // namespace qvr::box3d
