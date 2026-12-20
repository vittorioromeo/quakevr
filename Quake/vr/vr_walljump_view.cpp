// vr_walljump.cpp -- wall jumps (vr_walljump.hpp): the numbers, the bounce, the server's side of one (stamina, sounds,
// his client told), the drawn foot's kick, and vr_walljump_test.

#include "vr_seat_observations.hpp"
#include "vr_walljump_effects.hpp"
#include "vr_walljump.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "q_defs.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_walljump.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "world.h"
#include "progs.h"
#include "vr_bodyaction_view.hpp"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include <Zancle/Base/Strcmp.hpp>
#include "vr_tunables_api.hpp"
#include "vr_climb.hpp"
#include "vr_hull.hpp"
#include "vr_particles.hpp"
#include "vr_physsound.hpp"
#include "render.h"
#include "vr_seat.hpp"
#include "vr_protocol.hpp"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::walljump
{
namespace
{

// (walljumpdust) A puff of dust come from the server, waiting for its kicker's drawn foot to meet the wall (footPosed)
// or, none drawn, for the time the foot would (dustFrame): then made there (makeDust).
struct Dust
{
    int       ent{-1};  // the kicker (-1: a free slot)
    double    at{0.0};  // cl.time it came
    glm::vec3 org{0.f}; // the server's point (on the wall's face at his foot's height, about)
    glm::vec3 n{0.f};   // the wall's facing
    int       motes{0};
    bool      drawn{false};   // a drawn foot seen kicking for it
    bool      planted{false}; // ... at the wall now: make it there
    glm::vec3 foot{0.f};      // ... the drawn foot (the sole's joint) as it met the wall
};
constexpr int maxDusts = 8;
// vr_walljump_debug 3: a screenshot this long after each puff is made (its look, for the tests' pictures).
constexpr double dustShotDelay = 0.15;
// The drawn foot's kick (the client's: parseKick, leg()).
struct LegKick
{
    double    at{-1e9};    // cl.time of the kick
    glm::vec3 normal{0.f}; // the wall's facing
    int       side{-1};    // the leg (0 the body's left, 1 its right)
};

struct LocalKick : LegKick
{
    Effects effects;
    Dust    waiting[maxDusts];
    double  screenshotAt{-1.0};
};
// The seat's own (QVR_SVC_WALLKICK to its player; flatanimsync: it was one for every seat, the last seat's kick drawn
// on every seat's body).
[[nodiscard]] LocalKick& seatKick()
{
    return seat::part<LocalKick>(seat::current(), seat::Part::WallKick);
}

// flatanimsync: another player's wall kick as posed now (avatar::poseOther: bodyaction::posingOther), from his action.
LegKick seenKick; // seat-shared: filled afresh from each other body's action as it is posed

// The kick of the body posed now: another player's (seenKick) or the seat's own.
[[nodiscard]] LegKick& lk()
{
    const bodyaction::Actor* o = bodyaction::posingOther();
    if (!o)
    {
        return seatKick();
    }
    const bool on   = o->action.kind == bodyaction::WallKick;
    seenKick.at     = cl.time - static_cast<double>(o->action.since);
    seenKick.normal = o->action.normal;
    seenKick.side   = on ? o->action.side() : -1;
    return seenKick;
}

[[nodiscard]] float smooth(float x)
{
    x = za::clamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

// The kick's share now (0 none), out and back over vr_walljump_leg_time.
[[nodiscard]] float legShare()
{
    const LegKick& legKick = lk();
    if (legKick.side < 0)
    {
        return 0.f;
    }
    const float total = za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f);
    const float since = static_cast<float>(cl.time - legKick.at);
    if (since < 0.f || since > total)
    {
        return 0.f;
    }
    const float out = za::clamp(vr_walljump_leg_out.value, 0.05f, 0.95f);
    const float u   = since / total;
    return u < out ? smooth(u / out) : 1.f - smooth((u - out) / (1.f - out));
}


} // namespace
namespace
{
FootProbe probeFoot(const glm::vec3& hip, const glm::vec3& normal)
{
    constexpr float thigh = 18.f, shin = 18.f;
    for (int side = 0; side < 2; ++side)
    {
        glm::vec3 target  = hip - glm::vec3{0.f, 0.f, thigh + shin};
        glm::vec3 knee    = -normal;
        float     stretch = 1.f;
        if (!leg(side, hip, thigh, shin, target, knee, stretch))
            continue;
        const trace_t tr = worldtrace::world(hip, hip - normal * 64.f);
        if (tr.fraction >= 1.f)
            return {true, false, 0.f};
        return {true, true, glm::dot(target - worldtrace::endPos(tr), worldtrace::normal(tr))};
    }
    return {};
}
bool drawnHeight(int entity, float& z)
{
    if (entity <= 0 || entity >= cl.num_entities)
        return false;
    const auto& drawn = cl_entities[entity];
    if (!drawn.model)
        return false;
    z = drawn.origin[2];
    return true;
}
} // namespace

void init()
{
    Cmd_AddCommand("vr_walljump_test", []() { qvr::seatobs::fixture().jump.startWallTest(CL_SeatIndex()); }); // Debug > Tests
    Cmd_AddCommand("vr_walljump_ent_test", []() { qvr::seatobs::fixture().jump.startEntityTest(CL_SeatIndex()); }); // Debug > Tests
    Cmd_AddCommand("vr_walljump_rest_test",
                   []() { qvr::seatobs::fixture().jump.startRestTest(CL_SeatIndex()); }); // Debug > Tests
    Cmd_AddCommand("vr_walljump_react_test",
                   []() { qvr::seatobs::fixture().jump.reactTestStart(CL_SeatIndex(), false); }); // Debug > Tests
    Cmd_AddCommand("vr_walljump_prop_test",
                   []() { qvr::seatobs::fixture().jump.reactTestStart(CL_SeatIndex(), true); }); // Debug > Tests
}


void parseKick()
{
    const float     x = static_cast<float>(MSG_ReadChar()) / 127.f;
    const float     y = static_cast<float>(MSG_ReadChar()) / 127.f;
    const glm::vec3 n{x, y, 0.f};
    if (glm::length(n) < 0.1f)
    {
        return;
    }
    LegKick& legKick = seatKick();
    legKick.at       = cl.time;
    legKick.normal   = glm::normalize(n);
    // The leg nearer the wall: the body's left is the view's yaw's left.
    const float     yaw = glm::radians(cl.viewangles[YAW]);
    const glm::vec3 left{-za::sin(yaw), za::cos(yaw), 0.f};
    legKick.side = glm::dot(-legKick.normal, left) >= 0.f ? 0 : 1;
    seatKick().effects.clientKicks++;
}

bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch)
{
    const LegKick& legKick = lk();
    if (side != legKick.side)
    {
        return false;
    }
    const float w = legShare();
    if (w <= 1e-3f)
    {
        return false;
    }
    // The foot out at the wall: below the hip by vr_walljump_leg_height of the leg, out to it as far as the leg reaches.
    const float len   = thigh + shin;
    const float down  = za::clamp(vr_walljump_leg_height.value, 0.f, 1.f) * len;
    const float reach = za::clamp(vr_walljump_leg_reach.value, 0.5f, 1.5f) * len;
    const float out   = za::sqrt(za::max(0.f, reach * reach - down * down));
    glm::vec3   foot  = hip - legKick.normal * out - glm::vec3{0.f, 0.f, down};
    // (walljump3, his words 2026-12-02: "The animated leg often penetrates the wall") A line from the hip out past the
    // foot finds the wall's face: the foot plants on it, vr_walljump_leg_gap off it, never through it (a wall short of
    // the foot, or just past it, alike).
    // (walljumpdust) A wall past the reach (a kick pressed just after leaving it, or he is already flying off it) is
    // still met: the line goes on to vr_walljump_leg_stretch of the way, the leg lengthening to plant the foot there.
    const float     gap      = za::clamp(vr_walljump_leg_gap.value, 0.f, 16.f);
    const float     most     = za::clamp(vr_walljump_leg_stretch.value, 1.f, 2.f);
    const glm::vec3 way      = foot - hip;
    const float     wayLen   = glm::length(way);
    float           lengthen = 1.f;
    if (wayLen > 1e-3f)
    {
        // Past full stretch the foot used to snap back a whole stride on the first missed trace.
        // Follow the same ray a little farther and ease off the last reachable point as the hip retreats.
        const float   limit   = wayLen * most + gap + 2.f;
        const float   release = wayLen * 0.6f;
        const trace_t tr      = worldtrace::world(hip, hip + way * ((limit + release) / wayLen));
        if (!tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
        {
            const float     beyond = za::max(0.f, tr.fraction * (limit + release) - limit);
            const glm::vec3 wall   = worldtrace::endPos(tr) - way * (beyond / wayLen) + worldtrace::normal(tr) * gap;
            foot                   = glm::mix(wall, foot, smooth(beyond / release));
            lengthen               = za::clamp(glm::length(foot - hip) / za::max(len, 1e-3f), 1.f, most);
        }
    }
    target                = target + (foot - target) * w;
    const glm::vec3 knee  = glm::normalize(-legKick.normal * 0.6f + glm::vec3{0.f, 0.f, 0.8f});
    const glm::vec3 mixed = kneeDir + (knee - kneeDir) * w;
    kneeDir               = glm::length(mixed) > 1e-4f ? glm::normalize(mixed) : knee;
    stretch               = za::max(stretch, 1.f + (lengthen - 1.f) * w);
    return true;
}

float footToes(int side, glm::vec3& toes)
{
    if (side != lk().side)
    {
        return 0.f;
    }
    toes = glm::vec3{0.f, 0.f, 1.f}; // (the sole flat on the wall, the toes up)
    return legShare();
}

namespace
{
// (walljumpdust) The kick's moment the drawn foot is out at the wall (leg(): its share at its peak), in s after the kick.
[[nodiscard]] float footMeetsWall()
{
    return za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f) * za::clamp(vr_walljump_leg_out.value, 0.05f, 0.95f);
}

// The puff made: at the drawn foot's sole on the wall's face (a short line from the foot into the wall; else the foot
// put on the server's plane), or at the server's point.
void makeDust(Dust& d)
{
    glm::vec3 org = d.org;
    if (d.planted)
    {
        const float   gap = za::clamp(vr_walljump_leg_gap.value, 0.f, 16.f);
        const trace_t tr  = worldtrace::world(d.foot + d.n * 4.f, d.foot - d.n * (gap + 12.f));
        const bool    hit = !tr.startsolid && !tr.allsolid && tr.fraction < 1.f &&
                            za::fabs(glm::dot(worldtrace::endPos(tr) - d.org, d.n)) < 8.f;
        org               = hit ? worldtrace::endPos(tr) : d.foot - d.n * glm::dot(d.foot - d.org, d.n);
    }
    const trace_t face              = worldtrace::world(org + d.n * 4.f, org - d.n * 8.f);
    seatKick().effects.dustWall     = !face.startsolid && face.fraction < 1.f
                                          ? za::fabs(glm::dot(org - worldtrace::endPos(face), d.n))
                                          : -1.f;
    seatKick().effects.dustAt       = org;
    seatKick().effects.dustFoot     = d.foot;
    seatKick().effects.dustFromFoot = d.planted;
    seatKick().effects.dustN        = d.n;
    seatKick().effects.dusts++;
    if (!particles::spawn(org, d.n, particles::Preset::WallDust, d.motes))
    {
        vec3_t o{org.x, org.y, org.z}, dir{d.n.x, d.n.y, d.n.z};
        R_RunParticleEffect(o, dir, 16 + (seatKick().effects.dusts & 3), d.motes); // (Quake's dots: the palette's browns)
    }
    if (vr_walljump_debug.value != 0.f)
    {
        Con_Printf("walljump: dust (%d motes) at %.1f %.1f %.1f, %.2f off the wall; %s %.1f %.1f %.1f, %.1f u from it\n",
                   d.motes,
                   org.x,
                   org.y,
                   org.z,
                   seatKick().effects.dustWall,
                   d.planted ? "the drawn foot planted at" : "no drawn foot: the server's point, the foot's guess",
                   d.planted ? d.foot.x : d.org.x,
                   d.planted ? d.foot.y : d.org.y,
                   d.planted ? d.foot.z : d.org.z,
                   glm::length(org - (d.planted ? d.foot : d.org)));
    }
    d = Dust{};
}

// Once a frame (the client's): the puffs whose foot met the wall made; one drawn foot never planting by the kick's end,
// or none drawn by the moment it would meet the wall, made at the server's point.
void dustFrame()
{
    const float meet  = footMeetsWall();
    const float total = za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f);
    for (Dust& d : seatKick().waiting)
    {
        if (d.ent < 0)
        {
            continue;
        }
        const float since = static_cast<float>(cl.time - d.at);
        if (since < 0.f) // (a new map's clock)
        {
            d = Dust{};
            continue;
        }
        if (d.planted || since > (d.drawn ? total : meet + 2.f / 72.f))
        {
            makeDust(d);
            seatKick().screenshotAt = vr_walljump_debug.value >= 3.f ? cl.time + dustShotDelay : -1.0;
        }
    }
    if (seatKick().screenshotAt >= 0.0 &&
        cl.time >= seatKick().screenshotAt) // (vr_walljump_debug 3: the puff's look, a screenshot)
    {
        seatKick().screenshotAt = -1.0;
        Cbuf_AddText("screenshot\n");
    }
}
} // namespace

void dustMessage(const glm::vec3& org, const glm::vec3& dir, int packed)
{
    const int motes = packed & dustMotesMask;
    if (motes <= 0 || glm::length(dir) < 0.1f)
    {
        return;
    }
    // A slot: the kicker's own (a kick before not made yet: made now), else a free one, else the oldest.
    const int ent  = packed >> dustEntShift;
    Dust*     slot = nullptr;
    for (Dust& d : seatKick().waiting)
    {
        if (d.ent == ent)
        {
            makeDust(d);
            slot = &d;
            break;
        }
    }
    for (Dust& d : seatKick().waiting)
    {
        slot = slot ? slot : (d.ent < 0 ? &d : nullptr);
    }
    if (!slot)
    {
        slot = &seatKick().waiting[0];
        for (Dust& d : seatKick().waiting)
        {
            slot = d.at < slot->at ? &d : slot;
        }
        makeDust(*slot);
    }
    slot->ent   = ent;
    slot->at    = cl.time;
    slot->org   = org;
    slot->n     = glm::normalize(glm::vec3{dir.x, dir.y, dir.z});
    slot->motes = motes;
}

void footPosed(int side, const glm::vec3& foot)
{
    const LegKick& legKick = lk();
    if (side != legKick.side)
    {
        return;
    }
    const bodyaction::Actor* o   = bodyaction::posingOther();
    const int                ent = o ? o->player : cl.viewentity;
    for (Dust& d : seatKick().waiting)
    {
        // (this puff's kick: begun at most a moment before the puff came, or after it)
        if (d.ent != ent || d.planted || legKick.at < d.at - 0.25)
        {
            continue;
        }
        d.drawn = true;
        if (static_cast<float>(cl.time - legKick.at) >= footMeetsWall() - 0.5f / 72.f)
        {
            d.planted = true;
            d.foot    = foot;
        }
    }
}

bool action(bodyaction::State& out)
{
    const LegKick& k = seatKick();
    if (k.side < 0)
    {
        return false;
    }
    const float since = static_cast<float>(cl.time - k.at);
    if (since < 0.f || since > za::clamp(vr_walljump_leg_time.value, 0.05f, 2.f))
    {
        return false;
    }
    out.kind   = bodyaction::WallKick;
    out.flags  = k.side ? bodyaction::flagRight : 0;
    out.since  = since;
    out.normal = k.normal;
    return true;
}

void testFrame()
{
    dustFrame(); // (walljumpdust: the puffs waiting for their foot; not a test's, but the frame's hook here)

    const auto& kick = seatKick();
    qvr::seatobs::fixture().jump.hostedTests(
        {CL_SeatIndex(), cls.signon == SIGNONS, cl.time - kick.at, kick.effects, legShare, probeFoot, drawnHeight});
}
} // namespace qvr::walljump
