#include "q_types.h"
#include "cvar_type.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "progs.h"
#include "server.h"
#include "world.h"
// vr_box3d_ragbody.cpp -- a living ragdoll's body (staggering, falling, getting up) in a player's way (flatshove): his
// moves meet its parts as they stand (vr_ragbody.hpp), and walking on into one that staggers walks it back.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in vr_box3d_internal.hpp.

#include "vr_box3d_internal.hpp"
#include "vr_box3d_ragbody.hpp"
#include "vr_api_progs.h"
#include "vr_b3glm.hpp"
#include "vr_foegrab.hpp"
#include "vr_progs.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragbody.hpp"
#include "vr_slide.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

extern "C"
{
    extern cvar_t sv_accelerate; // (sv_user.c)
    extern cvar_t sv_maxspeed;
}

namespace box3d::detail
{
namespace
{

constexpr float outRate = 6.f; // 1/s: a staggering body a player is in goes out of him this share of the depth a second
constexpr float partRate   = 15.f;  // 1/s: ... and the part he is in by itself (a leg swung into him)
constexpr float partMost   = 3.f;   // m/s: ... at most
constexpr float pushMost   = 14.f;  // m/s^2: a player's push on the whole body at most
constexpr float pressSpent = 0.25f; // s
constexpr int   ways       = 8;     // letOut's
constexpr float wayFar     = 4.f;   // units
constexpr float strideLed  = 0.2f;  // m walked back: a step taken for it is not one of its balance's
constexpr float upHeight   = 0.75f; // up again: its hips' and chest's share of their standing height
constexpr float upLean     = 30.f;  // deg: ... and its lean at most

// Mostly down (his VR note 2026-12-27: half lying, an armed grunt kept him from its gun): its feet carry it no more (a
// stagger's do, however low it is) and it leans far over or has sunk low. So until it is up again: it settles propped
// on an elbow or its gun, or sitting, no lower than some staggers.
[[nodiscard]] bool mostlyDown(const RagdollBodies& r, const ragbody::Shape& s)
{
    if (r.bodyDown)
    {
        return s.height < upHeight || s.lean > upLean;
    }
    const bool onFeet = r.active.on && r.active.mode == ragactive::Mode::Stagger;
    return !onFeet && (s.lean >= vr_ragbody_over.value || s.height <= vr_ragbody_low.value);
}

[[nodiscard]] const ragbody::Shape& shapeOf(RagdollBodies& r)
{
    if (r.bodyFit.rig != r.rig)
    {
        r.bodyFit  = ragbody::fit(*r.rig);
        r.bodyStep = -1;
    }
    if (r.bodyStep != world->steps)
    {
        za::Array<glm::quat, ragdoll::maxBones> rot{};
        za::Array<glm::vec3, ragdoll::maxBones> pos{};
        for (int b = 0; b < r.count; b++)
        {
            const b3WorldTransform xf      = b3Body_GetTransform(r.body[static_cast<za::SizeT>(b)]);
            rot[static_cast<za::SizeT>(b)] = fromB3(xf.q);
            pos[static_cast<za::SizeT>(b)] = world->toU(xf.p);
        }
        ragdoll::NetPose pose;
        pose.rig    = r.rig;
        pose.bodies = r.count;
        pose.cut    = r.cut;
        pose.scale  = r.scale;
        pose.rot    = rot.data();
        pose.pos    = pos.data();
        r.bodyShape = ragbody::place(r.bodyFit, pose);
        r.bodyStep  = world->steps;
        r.bodyDown  = mostlyDown(r, r.bodyShape);
    }
    return r.bodyShape;
}

// Its stagger, going, on its own feet; null: none.
[[nodiscard]] ragactive::Stagger* staggering(RagdollBodies& r)
{
    ragactive::Stagger& g = r.active.stagger;
    return r.active.on && r.active.mode == ragactive::Mode::Stagger && g.on && !g.tug && !g.ledge &&
                   g.outcome == ragactive::Outcome::Going
               ? &g
               : nullptr;
}

// A staggering body made to go at least `speed` m/s along `dir` (level), all of it alike (nothing tips it): its feet
// step after it. (Its pin alone would not do it: at its force's cap as it staggers, its pelvis is up to 1.3 m behind
// it.) Not into a wall that stopped it, and the steps it takes for it are not its balance's: how often a shove takes it
// down stays the shove's.
void walkBack(RagdollBodies& r, ragactive::Stagger& g, const glm::vec3& dir, float speed, float dt)
{
    if (g.stopShare >= 0.f && glm::dot(g.dir, dir) > 0.f)
    {
        return;
    }
    glm::vec3 momentum{0.f};
    float     mass = 0.f;
    for (int b = 0; b < r.count; b++)
    {
        if (!(r.cut & (1u << b)))
        {
            const float m = b3Body_GetMass(r.body[static_cast<za::SizeT>(b)]);
            momentum += glmv(b3Body_GetLinearVelocity(r.body[static_cast<za::SizeT>(b)])) * m;
            mass += m;
        }
    }
    const float more = speed - glm::dot(momentum, dir) / za::max(mass, 1e-3f);
    if (more <= 0.f)
    {
        return;
    }
    const glm::vec3 add = dir * za::min(more, pushMost * dt);
    for (int b = 0; b < r.count; b++)
    {
        const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
        if (!(r.cut & (1u << b)))
        {
            b3Body_SetLinearVelocity(body, b3v(glmv(b3Body_GetLinearVelocity(body)) + add));
        }
    }
    // (Walked past where its pin draws it: its pin comes along.)
    if (B3_IS_NON_NULL(r.active.pin.anchor) && b3Body_IsValid(r.active.pin.anchor))
    {
        const glm::vec3 lag = glmv(b3Body_GetPosition(r.active.pin.anchor)) - glmv(b3Body_GetPosition(r.body[0]));
        g.led -= dir * za::min(glm::dot(lag, dir), 0.f);
    }
    g.walked += speed * dt;
    if (g.walked >= strideLed)
    {
        g.walked -= strideLed;
        if (g.steps > g.stepsBack)
        {
            g.stepsBack++;
        }
    }
}

// Each part a player is in moved out of him by itself (a leg swung forward into him), as far as it still stands.
void partsOut(RagdollBodies& r, const ragbody::Shape& s, const ragbody::Column& c)
{
    for (int k = 0; k < s.count; k++)
    {
        const ragbody::Part& part = s.part[static_cast<za::SizeT>(k)];
        glm::vec2            out{0.f};
        const float          deep = ragbody::overlap(part, c, out) / world->m2u;
        if (deep > 0.f && part.bone < r.count)
        {
            const b3BodyId  body = r.body[static_cast<za::SizeT>(part.bone)];
            const glm::vec3 way{-out, 0.f}, v = glmv(b3Body_GetLinearVelocity(body));
            const float     more = za::min(deep * partRate, partMost) * s.upright - glm::dot(v, way);
            if (more > 0.f)
            {
                b3Body_SetLinearVelocity(body, b3v(v + way * (more * s.upright)));
            }
        }
    }
}

} // namespace

bool ragBodyBump(int num)
{
    edict_t* ent = ragdollOf(num) ? qvr::progs::edictAt(num) : nullptr;
    return ent && knockedDown(ent);
}

// Never shut in (his way out of a corner, a doorway, between two of them): with a body at him and no level way left to
// him by the bodies and the level together, those at him let him through until he is out of them. So does one that has
// stopped him pressSpent s as it falls (nothing moves it).
void letOut(int player, edict_t* p, float dt)
{
    vec3_t                m, M;
    const bool            narrow = VR_HullEntBox(p, p->v.mins, p->v.maxs, m, M) != 0;
    const ragbody::Column c      = ragbody::column(p->v.origin, narrow ? m : p->v.mins, narrow ? M : p->v.maxs);
    if (player < 1 || player > MAX_SCOREBOARD)
    {
        return;
    }
    const za::SizeT slot  = static_cast<za::SizeT>(player - 1);
    const za::U32   bit   = 1u << (player - 1);
    const float     near_ = za::max(vr_ragbody_margin.value, 0.f) + wayFar;
    glm::vec2       away{0.f};
    bool            at = false;
    for (RagdollBodies& r : world->ragdolls)
    {
        if (r.num <= 0 || !r.rig || r.count <= 0 || !ragBodyBump(r.num))
        {
            continue;
        }
        glm::vec2   out{0.f};
        const float deep = ragbody::depth(shapeOf(r), c, out);
        if (r.bodyLets & bit)
        {
            r.bodyLets          = deep < -near_ - 2.f ? r.bodyLets & ~bit : r.bodyLets;
            r.bodyPressed[slot] = 0.f;
            continue;
        }
        if (deep < -near_ || !ragBodyMeets(player, r.num))
        {
            r.bodyPressed[slot] = 0.f;
            continue;
        }
        bool mine = false;
        for (const World::Bump& b : world->bumps)
        {
            mine = mine || (b.num == r.num && b.player == player);
        }
        const bool falls    = r.active.on && r.active.mode != ragactive::Mode::Stagger;
        r.bodyPressed[slot] = mine && falls ? r.bodyPressed[slot] + dt : 0.f;
        if (r.bodyPressed[slot] > pressSpent)
        {
            r.bodyLets |= bit;
            r.bodyPressed[slot] = 0.f;
            continue;
        }
        at = true;
        away += out;
    }
    if (!at)
    {
        return;
    }
    // (Straight away from them first: mostly the one trace.)
    const float first = glm::length(away) > 1e-3f ? za::atan2(away.y, away.x) : 0.f;
    for (int k = 0; k < ways; k++)
    {
        const float turn = first + 6.2831853f * static_cast<float>(k) / static_cast<float>(ways);
        vec3_t      to;
        VectorCopy(p->v.origin, to);
        to[0] += za::cos(turn) * wayFar;
        to[1] += za::sin(turn) * wayFar;
        if (SV_Move(p->v.origin, p->v.mins, p->v.maxs, to, MOVE_NORMAL, p).fraction > 0.5f)
        {
            return;
        }
    }
    for (RagdollBodies& r : world->ragdolls)
    {
        glm::vec2 out{0.f};
        if (r.num > 0 && r.rig && r.count > 0 && ragBodyBump(r.num) && ragBodyMeets(player, r.num) &&
            ragbody::depth(shapeOf(r), c, out) >= -near_)
        {
            r.bodyLets |= bit;
            if (vr_debug_box3d.value)
            {
                Con_Printf("ragbody: %d shut player %d in: lets him through\n", r.num, player);
            }
        }
    }
}

// Before the step: the staggering ones a player walked into this frame go back at his effort (as shoveBumped's: his
// speed into it against a frame's acceleration at full stick), and one that came onto a player goes out of him slowly
// (it, never he: nothing pushes a headset's view).
void walkIntoRagdolls(float dt)
{
    for (int player = 1; player <= svs.maxclients && !world->ragdolls.empty(); player++)
    {
        edict_t* p = qvr::progs::edictAt(player);
        if (p && p->v.health > 0.f)
        {
            letOut(player, p, dt);
        }
    }
    const float pace = za::max(vr_ragbody_push.value, 0.f) / world->m2u;
    for (RagdollBodies& r : world->ragdolls)
    {
        ragactive::Stagger* g = r.num > 0 && pace > 0.f ? staggering(r) : nullptr;
        if (!g || !ragBodyBump(r.num))
        {
            continue;
        }
        const float full = za::max(0.5f * sv_accelerate.value * sv_maxspeed.value * dt, 1.f);
        for (const World::Bump& b : world->bumps)
        {
            if (b.num == r.num)
            {
                walkBack(r, *g, b.dir, pace * za::min(b.speed / full, 1.f), dt);
            }
        }
        const ragbody::Shape& s = shapeOf(r);
        for (int player = 1; player <= svs.maxclients; player++)
        {
            edict_t* p = qvr::progs::edictAt(player);
            if (!p || p->v.health <= 0.f || !ragBodyMeets(player, r.num))
            {
                continue;
            }
            glm::vec2             out{0.f};
            vec3_t                m, M;
            const bool            narrow = VR_HullEntBox(p, p->v.mins, p->v.maxs, m, M) != 0;
            const ragbody::Column c      = ragbody::column(p->v.origin, narrow ? m : p->v.mins, narrow ? M : p->v.maxs);
            const float           deep   = ragbody::depth(s, c, out) / world->m2u;
            if (deep > 0.f)
            {
                walkBack(r, *g, -glm::vec3{out, 0.f}, za::min(deep * outRate, pace), dt);
                partsOut(r, s, c);
            }
        }
    }
}

} // namespace box3d::detail

namespace box3d
{

using namespace detail;

const qvr::ragbody::Shape* ragBodyShape(int num)
{
    RagdollBodies* r = world ? ragdollOf(num) : nullptr;
    return r && r->rig && r->count > 0 && ragBodyBump(num) ? &shapeOf(*r) : nullptr;
}

bool ragBodyMeets(int player, int num)
{
    if (!world || !ragBodyBump(num))
    {
        return false;
    }
    // (Climbing, swimming or getting up, its way takes it where it must: walked through, as before.)
    // (Mostly down too: he gets at its gun and its limbs.)
    const RagdollBodies* r = ragdollOf(num);
    if (!r || r->bodyDown ||
        (r->active.on &&
         (r->active.mode == qvr::ragactive::Mode::Climbing || r->active.mode == qvr::ragactive::Mode::Swimming ||
          r->active.mode == qvr::ragactive::Mode::Rising)) ||
        (r->bodyLets & (1u << (player - 1))) != 0u)
    {
        return false;
    }
    edict_t* p = qvr::progs::edictAt(player);
    edict_t* m = qvr::progs::edictAt(num);
    if (!p || qvr::foegrab::holds(p, m) || dragsProp(player, num) || qvr::slide::onServer(p))
    {
        return false;
    }
    for (const World::RagdollGrab& g : world->ragdollGrabs)
    {
        if (g.player == player && g.num == num)
        {
            return false;
        }
    }
    for (const World::Grace& g : world->graces) // (those over are gone: noteThrows)
    {
        if (g.ragdoll && g.player == player && g.num == num)
        {
            return false;
        }
    }
    return true;
}

} // namespace box3d

extern "C" int VR_RagBodyMet(edict_t* player)
{
    if (world && player)
    {
        for (const ::box3d::detail::World::Bump& b : world->bumps)
        {
            if (b.player == NUM_FOR_EDICT(player) && ::box3d::detail::ragBodyBump(b.num))
            {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int VR_RagBody(edict_t* mover, edict_t* touch)
{
    return world && mover && touch && qvr::progs::clientSlot(mover) >= 0 &&
           ::box3d::detail::ragBodyBump(NUM_FOR_EDICT(touch));
}

extern "C" void VR_RagBodiesClip(edict_t* mover, const float* start, const float* mins, const float* maxs, const float* end, trace_t* trace)
{
    using namespace ::box3d::detail;
    if (!world || world->ragdolls.empty() || !mover || mover->v.health <= 0.f || qvr::progs::clientSlot(mover) < 0)
    {
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        if (mins[i] != mover->v.mins[i] || maxs[i] != mover->v.maxs[i])
        {
            return; // (not his body's own box: a hand's, a probe's)
        }
    }
    const int player = NUM_FOR_EDICT(mover);
    vec3_t    m, M;
    if (!VR_HullEntBox(mover, mins, maxs, m, M))
    {
        VectorCopy(mins, m);
        VectorCopy(maxs, M);
    }
    for (const RagdollBodies& r : world->ragdolls)
    {
        const qvr::ragbody::Shape* s = r.num > 0 ? ::box3d::ragBodyShape(r.num) : nullptr;
        trace_t                    t;
        if (s && qvr::ragbody::near(*s, start, m, M, end) && ::box3d::ragBodyMeets(player, r.num) &&
            qvr::ragbody::clip(*s, start, m, M, end, t) && t.fraction < trace->fraction)
        {
            t.startsolid = trace->startsolid;
            t.ent        = qvr::progs::edictAt(r.num);
            *trace       = t;
        }
    }
}
