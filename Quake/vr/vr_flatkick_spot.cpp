// vr_flatkick_spot.cpp -- Show Front Kick Spot (kickspot; his words 2026-12-01, words_1201flat3 item 6: "Can you add a
// debug option to see where the front kick would hit (like a 3D spot)? The target location feels a bit off on enemies,
// I would like to see it and be able to tweak it (also add/suggest cvars I can use to do so)"; vr_flatkick.hpp Spot,
// FLATPLAY.md "Kick tuning").
//
// spot() foretells the kick key's blow as the game makes it (vr_melee_bash.cpp VR_FlatShove's kick branch and
// VR_Bash_FindNow, mirrored here: keep the two together): the torso aim's height (torsoAim, tilted by the camera); the
// sweep (a segment across his front, VR_FLATSHOVE_APART wide plus 2 units each way along, its middle VR_FLATSHOVE_OUT
// ahead of his head (headpos, else his eyes) at that height, swept forward by the reach in 4 steps; a body met when the
// segment at a step crosses its box grown by the pad, a monster's model (hitmodel) then within the pad and the melee
// tolerance); no body met: the foot's path's contact (contact(): a wall, a brush, a prop's mesh); looking down past the
// stomp's pitch on the ground: the stomp's spot (stompAim). vr_flat_kick_debug draws it each frame (spotDraw, the flat
// overlay) and prints it at each press (spotPrint).
//
// vr_flat_kick_spot_test: vrtesthall, god, notarget, flat-screen. A grunt put ahead: 0) its middle farGap units off, in
// past the sweep's reach and so (kickaim2) the torso aim's range: the aim does not lock on it, the spot foretells no
// body, the game's kick hits none; 1) nearGap units off: the aim locks on it, the spot foretells it (at the aim's
// height, the sweep moved toward the kicking leg), the game's kick hits it at the same height.
// 2) Looking stompLook degrees down: the stomp's spot (stompAim's). 3) The marker drawn (lines queued while
// vr_flat_kick_debug is on, none while off). 4) The grunt removed: no body foretold. Each wait is a condition (the
// grunt there and still, the kick running, the game's blow counted, the kick over); a wait past giveUp frames is a FAIL
// "timed out". Ends "flat_kick_spot_test: N passed, M failed".

#include "vr_flatkick.hpp"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_flat.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "vr_flatplay.hpp"
#include "vr_geom.hpp"
#include "vr_hitmodel.hpp"
#include "vr_lines.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::flatkick
{
namespace
{

// The game's blow's numbers (vr_melee_bash.cpp, constant-folded there): the sweep's middle VR_FLATSHOVE_OUT (0.3 m)
// ahead of the head, the segment VR_FLATSHOVE_APART (0.3 m) across (half each side), 2 units each way along; the reach
// VR_BASH_REACH (0.75 m) times Sweep Reach; the pad 6 units times Sweep Width; a monster with a model has its box grown
// by VR_HITMODEL_REACH more for the broad phase (the model test decides); 4 steps (k = 0..3 of the reach).
constexpr float sweepOut       = 0.3f;
constexpr float sweepHalfApart = 0.15f;
constexpr float sweepAlong     = 2.f;
constexpr float bashReach      = 0.75f;
constexpr float bashPad        = 6.f;
constexpr float hitmodelReach  = 96.f;
constexpr int   sweepSteps     = 3;
constexpr float findMore = 64.f; // (VR_Bash_FindNow's findradius: the sweep's middle, its reach and half length plus this)

const glm::vec4 colHit{0.2f, 1.f, 0.3f, 0.95f};
const glm::vec4 colWall{1.f, 0.85f, 0.2f, 0.95f};
const glm::vec4 colMiss{1.f, 0.25f, 0.2f, 0.95f};
const glm::vec4 colStomp{0.2f, 0.9f, 1.f, 0.95f};
const glm::vec4 colHull{1.f, 1.f, 1.f, 0.45f};
const glm::vec4 colPath{0.35f, 0.55f, 1.f, 0.9f};
const glm::vec4 colAim{1.f, 1.f, 1.f, 0.9f};
// stomp2: the stomping foot's axes (its toes, its left, its sole's normal) and the drawn foot's target.
const glm::vec4 colToes{1.f, 0.35f, 0.35f, 0.95f};
const glm::vec4 colSide{0.35f, 1.f, 0.35f, 0.95f};
const glm::vec4 colTarget{0.2f, 0.9f, 1.f, 0.6f};
constexpr float axisLength   = 8.f;
constexpr float markWidth    = 0.8f;
constexpr float hullWidth    = 0.4f;
constexpr int   ballSegments = 16;

int drawnLines = 0; // seat-shared: the lines the last spotDraw queued (the test's check)

[[nodiscard]] glm::vec3 headOf(edict_t* p)
{
    const int       ofs = progs::fields().headpos;
    const glm::vec3 h   = ofs >= 0 ? progs::fieldVec(p, ofs) : glm::vec3{0.f};
    return h != glm::vec3{0.f} ? h : geom::vec(p->v.origin) + geom::vec(p->v.view_ofs);
}

// The segment a..b against the box lo..hi (VR_SegmentBox's slabs): where along it (0..1) it enters; -1 never.
[[nodiscard]] float segmentBox(const glm::vec3& a, const glm::vec3& b, const glm::vec3& lo, const glm::vec3& hi)
{
    float           t0 = 0.f, t1 = 1.f;
    const glm::vec3 d = b - a;
    for (int i = 0; i < 3; i++)
    {
        if (za::abs(d[i]) < 1e-6f)
        {
            if (a[i] < lo[i] || a[i] > hi[i])
            {
                return -1.f;
            }
            continue;
        }
        float u0 = (lo[i] - a[i]) / d[i], u1 = (hi[i] - a[i]) / d[i];
        if (u0 > u1)
        {
            const float s = u0;
            u0            = u1;
            u1            = s;
        }
        t0 = za::max(t0, u0);
        t1 = za::min(t1, u1);
        if (t0 > t1)
        {
            return -1.f;
        }
    }
    return t0;
}

[[nodiscard]] glm::vec3 levelFwd(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}

void line(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& c)
{
    lines::line(a, b, width, c, c);
    drawnLines++;
}

// A ball of radius `r` (three rings) and its cross.
void ball(const glm::vec3& p, float r, const glm::vec4& c)
{
    const glm::vec3 ax[3] = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
    for (int ring = 0; ring < 3; ring++)
    {
        const glm::vec3& u = ax[ring];
        const glm::vec3& v = ax[(ring + 1) % 3];
        for (int i = 0; i < ballSegments; i++)
        {
            const float a0 = glm::radians(360.f * static_cast<float>(i) / ballSegments);
            const float a1 = glm::radians(360.f * static_cast<float>(i + 1) / ballSegments);
            line(p + r * (za::cos(a0) * u + za::sin(a0) * v), p + r * (za::cos(a1) * u + za::sin(a1) * v), markWidth, c);
        }
        line(p - ax[ring] * (r * 1.5f), p + ax[ring] * (r * 1.5f), markWidth, c);
    }
}

// The box round `c` with half extents `h` along f, r, u: its 12 edges.
void orientedBox(const glm::vec3& c,
                 const glm::vec3& f,
                 const glm::vec3& r,
                 const glm::vec3& u,
                 const glm::vec3& h,
                 const glm::vec4& col)
{
    glm::vec3 k[8];
    for (int i = 0; i < 8; i++)
    {
        k[i] = c + f * ((i & 1) ? h.x : -h.x) + r * ((i & 2) ? h.y : -h.y) + u * ((i & 4) ? h.z : -h.z);
    }
    for (int i = 0; i < 8; i++)
    {
        for (int bit = 1; bit < 8; bit <<= 1)
        {
            if (!(i & bit))
            {
                line(k[i], k[i | bit], hullWidth, col);
            }
        }
    }
}

[[nodiscard]] const char* kindName(int kind)
{
    switch (kind)
    {
        case 1:
            return "a body";
        case 2:
            return "a wall";
        case 3:
            return "a prop";
        case 4:
            return "a stomp's body";
        default:
            return "nothing";
    }
}

// ---- vr_flat_kick_spot_test -----------------------------------------------------------------------------------------

constexpr int   giveUp      = 600;   // frames any one wait may take
constexpr int   stillFrames = 12;    // the grunt seen still this many frames before a kick
constexpr float stillMove   = 0.25f; // units a frame its box's middle may move and be still
constexpr float farGap = 76.f; // units from him to the far grunt's middle: past the sweep's reach (and the aim's, kickaim2)
constexpr float nearGap    = 36.f; // ... the near one's (the boxes 4 apart)
constexpr float stompLook  = 75.f; // degrees down for the stomp's spot
constexpr int   drawFrames = 3;    // frames the marker is watched on, then off
constexpr float slack      = 0.01f;

enum class Stage
{
    Wait,   // the map, him there
    Spawn,  // a fresh grunt asked for, waited on (its start: takedamage)
    Place,  // him moved to the case's distance; the grunt still
    Settle, // on the ground, the last kick over
    Kick,   // the kick asked until it runs
    Run,    // the kick running; the game's blow
    Draw,   // the marker on, then off
    Empty   // the grunt removed
};

struct Case
{
    Spot  idle;    // the spot foretold before the press
    Spot  atBlow;  // ... the frame before the game's blow
    int   hits{0}; // the game's blow's
    int   target{0};
    float aimZ{0.f};
    float boxLo{0.f}, boxHi{0.f}; // the grunt's box's bottom and top then
    bool  ran{false};
};

struct SpotTest
{
    bool           on{false};
    Stage          stage{Stage::Wait};
    int            kick{0}; // 0 far, 1 near
    int            frames{0};
    int            total{0};
    int            grunt{0};
    bool           spawned{false};
    int            still{0};
    glm::vec3      lastMid{0.f};
    float          yaw{0.f};
    float          debugWas{0.f};
    int            kicksWas{0};
    Spot           last;
    Case           cases[2];
    int            drawnOn{0}, drawnOff{0};
    testkit::Tally tally;
};

SpotTest spt; // seat-shared: a test's own (one at a time)

void check(bool ok, const char* what)
{
    if (spt.tally.check(ok, "flat_kick_spot_test", what))
    {
        Con_Printf("flat_kick_spot_test: PASS %s\n", what);
    }
}

[[nodiscard]] edict_t* flatkickSpotEdictAt(int n)
{
    return n > 0 && n < qcvm->num_edicts && !EDICT_NUM(n)->free ? EDICT_NUM(n) : nullptr;
}

[[nodiscard]] int nearGrunt(const edict_t* p)
{
    int   best  = 0;
    float bestD = 160.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            continue;
        }
        const float d = glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin));
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return best;
}

[[nodiscard]] glm::vec3 boxMid(const edict_t* e)
{
    return 0.5f * (geom::vec(e->v.absmin) + geom::vec(e->v.absmax));
}

// Him moved so that `g`'s box middle is `ahead` units in front of him (level), facing it.
void placeBy(edict_t* p, const edict_t* g, float ahead, SpotTest& t)
{
    const glm::vec3 mid = boxMid(g);
    glm::vec2       d   = glm::vec2{mid.x, mid.y} - glm::vec2{p->v.origin[0], p->v.origin[1]};
    d                   = glm::length(d) > 1.f ? glm::normalize(d) : glm::vec2{1.f, 0.f};
    p->v.origin[0]      = mid.x - d.x * ahead;
    p->v.origin[1]      = mid.y - d.y * ahead;
    p->v.velocity[0] = p->v.velocity[1] = 0.f;
    SV_LinkEdict(p, false);
    t.yaw = glm::degrees(za::atan2(d.y, d.x));
}

void printSpot(const char* what, const Spot& s)
{
    Con_Printf(
        "flat_kick_spot_test: %s: %s %d (step %d, %s) at %.1f %.1f %.1f, bodies %d; aim %s %d z %.1f; head %.1f %.1f %.1f, "
        "grip %.1f %.1f %.1f, reach %.1f, pad %.1f; to his right: grip %.1f, foot %.1f\n",
        what,
        kindName(s.kind),
        s.target,
        s.step,
        s.precise ? "model" : "box",
        s.point.x,
        s.point.y,
        s.point.z,
        s.bodies,
        s.aim.found ? "at" : "none",
        s.aim.target,
        s.aim.z,
        s.head.x,
        s.head.y,
        s.head.z,
        s.grip.x,
        s.grip.y,
        s.grip.z,
        s.reach,
        s.pad,
        glm::dot(s.grip - s.head, glm::vec3{s.fwd.y, -s.fwd.x, 0.f}),
        glm::dot(s.pathTo - s.head, glm::vec3{s.fwd.y, -s.fwd.x, 0.f}));
}

void finish()
{
    SpotTest&   t = spt;
    const Case& f = t.cases[0];
    const Case& n = t.cases[1];
    Con_Printf("flat_kick_spot_test: far: game hits %d target %d aim z %.2f; near: game hits %d target %d aim z %.2f\n",
               f.hits,
               f.target,
               f.aimZ,
               n.hits,
               n.target,
               n.aimZ);
    printSpot("far, idle", f.idle);
    printSpot("far, at the blow", f.atBlow);
    printSpot("near, idle", n.idle);
    printSpot("near, at the blow", n.atBlow);
    check(f.ran && n.ran, "both kicks ran and the game's blow came");
    // kickaim2: the aim's range is the sweep's reach (plus the margin): the far grunt is not aimed at, the near one is.
    check(!(f.idle.aim.found && f.idle.aim.target == t.grunt) || vr_flat_kick_aim_range.value > 0.f,
          "the far grunt is past the torso aim's range (the sweep's reach)");
    check(n.idle.aim.found && n.idle.aim.target == t.grunt, "the near grunt is the torso aim's target");
    {
        const glm::vec3 right{n.atBlow.fwd.y, -n.atBlow.fwd.x, 0.f};
        check(za::abs(glm::dot(n.atBlow.grip - n.atBlow.head, right) - sweepSide()) < 0.5f,
              "the sweep is moved toward the kicking leg (Sweep Side)");
    }
    check(f.atBlow.kind != 1 && f.atBlow.bodies == 0 && f.hits == 0,
          "the far grunt is past the sweep's reach: foretold no body, the game hit none");
    check(n.atBlow.kind == 1 && n.atBlow.target == t.grunt && n.hits >= 1,
          "the near grunt: foretold a body, the game hit it");
    check(n.atBlow.bodies == n.hits && f.atBlow.bodies == f.hits, "the foretold body counts are the game's");
    check(za::abs(n.atBlow.aim.z - n.aimZ) < slack && za::abs(f.atBlow.aim.z - f.aimZ) < slack,
          "the foretold aim's height is the game's");
    check(n.atBlow.point.z > n.boxLo && n.atBlow.point.z < n.boxHi &&
              za::abs(n.atBlow.point.z - n.aimZ) < n.atBlow.pad + n.atBlow.tol + 1.f,
          "the near spot is on the grunt, at the aim's height");
    check(glm::length(n.idle.grip - n.atBlow.grip) < 4.f,
          "the spot before the press is the blow's (the head moved under 4 units)");
    t.tally.verdict("flat_kick_spot_test");
    t.on = false;
}

[[nodiscard]] bool stepTest(TestView input, SpotTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(input.seat);
    t.frames++;
    if (t.stage == Stage::Settle || t.stage == Stage::Kick || t.stage == Stage::Run || t.stage == Stage::Draw)
    {
        input.pitch = 0.f;
        input.yaw   = t.yaw;
    }
    switch (t.stage)
    {
        case Stage::Wait:
            if (p && input.grounded && t.frames > 2)
            {
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        case Stage::Spawn:
            if (!t.spawned && t.frames > 2 && p && nearGrunt(p) == 0)
            {
                t.spawned   = true;
                input.pitch = 0.f;
                Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 60; impulse 241\n");
            }
            else if (t.spawned && p && (t.grunt = nearGrunt(p)) > 0 && EDICT_NUM(t.grunt)->v.takedamage != 0.f)
            {
                t.stage  = Stage::Place;
                t.frames = 0;
                t.still  = 0;
            }
            break;
        case Stage::Place:
        {
            edict_t* g = flatkickSpotEdictAt(t.grunt);
            if (!g || !p)
            {
                break;
            }
            if (t.frames == 1)
            {
                placeBy(p, g, t.kick == 0 ? farGap : nearGap, t);
                t.lastMid = boxMid(g);
            }
            const glm::vec3 mid   = boxMid(g);
            const bool      moved = glm::length(mid - t.lastMid) > stillMove;
            t.lastMid             = mid;
            t.still = !moved && g->v.health > 0.f && (static_cast<int>(g->v.flags) & FL_ONGROUND) ? t.still + 1 : 0;
            if (t.still >= stillFrames)
            {
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        }
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText("vr_stamina_set 1\n");
            }
            if (!input.grounded || busy())
            {
                t.frames = 2;
            }
            else if (t.frames >= 4 && p)
            {
                t.cases[t.kick].idle = spot(p, t.yaw, 0.f);
                t.last               = t.cases[t.kick].idle;
                t.kicksWas           = gameReport().kicks;
                t.stage              = Stage::Kick;
                t.frames             = 0;
            }
            break;
        case Stage::Kick:
            if (busy())
            {
                t.stage  = Stage::Run;
                t.frames = 0;
            }
            else
            {
                Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            }
            break;
        case Stage::Run:
        {
            Case&             c = t.cases[t.kick];
            const GameReport& r = gameReport();
            if (r.kicks != t.kicksWas && !c.ran)
            {
                c.ran    = true;
                c.atBlow = t.last; // (the frame before the blow's)
                c.hits   = r.hits;
                c.target = r.target;
                c.aimZ   = r.aimZ;
                if (const edict_t* g = flatkickSpotEdictAt(t.grunt))
                {
                    c.boxLo = g->v.absmin[2];
                    c.boxHi = g->v.absmax[2];
                }
            }
            else if (p && !c.ran)
            {
                t.last = spot(p, t.yaw, 0.f);
            }
            if (c.ran && !busy())
            {
                if (++t.kick >= 2)
                {
                    t.stage    = Stage::Draw;
                    t.debugWas = vr_flat_kick_debug.value;
                    Cvar_SetValueQuick(&vr_flat_kick_debug, 1.f);
                }
                else
                {
                    t.stage = Stage::Place;
                }
                t.frames = 0;
            }
            break;
        }
        case Stage::Draw:
            // (The view queues the marker's lines each frame: drawnLines is the last frame's.)
            if (t.frames == drawFrames)
            {
                t.drawnOn = drawnLines;
                Cvar_SetValueQuick(&vr_flat_kick_debug, 0.f);
                drawnLines = 0;
            }
            else if (t.frames == 2 * drawFrames && p)
            {
                t.drawnOff = drawnLines;
                Cvar_SetValueQuick(&vr_flat_kick_debug, t.debugWas);
                Con_Printf("flat_kick_spot_test: the marker: %d lines on, %d off\n", t.drawnOn, t.drawnOff);
                check(t.drawnOn > 0 && t.drawnOff == 0,
                      "Show Front Kick Spot draws the marker (lines queued while on, none while off)");
                // The stomp's spot: looking down past the stomp's pitch on the ground.
                const Spot  s  = spot(p, t.yaw, stompLook);
                const Stomp sa = stompAim(p, t.yaw, stompLook);
                printSpot("stomp", s);
                check(s.stomp && glm::length(s.point - sa.at) < slack && glm::length(s.pathTo - sa.spot) < slack,
                      "looking down past the stomp's pitch the spot is the stomp's (stompAim)");
                Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                t.stage  = Stage::Empty;
                t.frames = 0;
            }
            break;
        case Stage::Empty:
            if (p && !flatkickSpotEdictAt(t.grunt) && t.frames > 2)
            {
                const Spot s = spot(p, t.yaw, 0.f);
                printSpot("empty", s);
                check(s.kind != 1 && s.bodies == 0 && !s.stomp, "nothing ahead: no body foretold");
                return true;
            }
            break;
    }
    if (t.frames > giveUp)
    {
        check(false, va("timed out (kick %d, stage %d, grunt %d)", t.kick, static_cast<int>(t.stage), t.grunt));
        return true;
    }
    return false;
}

void spotTest_f()
{
    spt    = SpotTest{};
    spt.on = true;
    Con_Printf("flat_kick_spot_test: started\n");
}

} // namespace

float sweepFar(const edict_s* player, float yaw)
{
    if (!player)
    {
        return 0.f;
    }
    edict_t*        p   = const_cast<edict_t*>(player);
    const glm::vec3 fwd = levelFwd(yaw);
    const float     m2u = units::metresToUnits();
    // (The sweep's last step's front edge: the head's way ahead, the middle's VR_FLATSHOVE_OUT, the along, the reach,
    // the pad; spotPrint's far end.)
    return glm::dot(headOf(p) - geom::vec(p->v.origin), fwd) + sweepOut * m2u + sweepAlong +
           bashReach * m2u * za::max(0.1f, vr_flat_kick_sweep_reach.value) +
           bashPad * za::max(0.1f, vr_flat_kick_sweep_width.value);
}

float sweepSide()
{
    const float side = za::clamp(vr_flat_kick_sweep_side.value, -24.f, 24.f);
    return vr_flat_kick_leg.value != 0.f ? side : -side;
}

Spot spot(const edict_s* player, float yaw, float pitch)
{
    Spot s;
    if (!player || !sv.active)
    {
        return s;
    }
    edict_t* p = const_cast<edict_t*>(player);
    s.fwd      = levelFwd(yaw);
    // The stomp (press(): on the ground, looking down past the stomp's pitch).
    if ((static_cast<int>(p->v.flags) & FL_ONGROUND) && stompWanted(pitch))
    {
        const Stomp st = stompAim(p, yaw, pitch);
        s.stomp        = true;
        s.kind         = st.found ? 4 : 0;
        s.target       = st.target;
        s.point        = st.at;
        s.head         = headOf(p);
        footPathEstimate(p, yaw, st.at.z, s.pathFrom, s.pathTo);
        s.pathTo = st.spot;
        return s;
    }
    // The torso aim's height, the sweep's segment there (VR_FlatShove's kick: the grip, VR_Bash_FindNow's stance 2 segment).
    s.aim               = torsoAim(p, yaw, pitch);
    const float     m2u = units::metresToUnits();
    const glm::vec3 right{s.fwd.y, -s.fwd.x, 0.f};
    s.head                   = headOf(p);
    s.grip                   = s.head + s.fwd * (sweepOut * m2u) + right * sweepSide();
    s.grip.z                 = s.aim.z;
    s.across                 = right * (sweepHalfApart * m2u);
    s.reach                  = bashReach * m2u * za::max(0.1f, vr_flat_kick_sweep_reach.value);
    s.pad                    = bashPad * za::max(0.1f, vr_flat_kick_sweep_width.value);
    s.tol                    = hitmodel::tolerance(hitmodel::Class::Melee);
    const glm::vec3 a        = s.grip - s.fwd * sweepAlong - s.across;
    const glm::vec3 c        = s.grip + s.fwd * sweepAlong + s.across;
    const glm::vec3 centre   = 0.5f * (a + c) + s.fwd * (0.5f * s.reach);
    const float     radius   = s.reach + 0.5f * glm::length(c - a) + findMore;
    const bool      players  = pr_global_struct->coop != 0.f || pr_global_struct->deathmatch != 0.f;
    float           bestDist = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e == p || e->v.solid == static_cast<float>(SOLID_NOT) || e->v.takedamage == 0.f || e->v.health <= 0.f)
        {
            continue;
        }
        const int flags = static_cast<int>(e->v.flags);
        if (!(flags & FL_MONSTER) && !((flags & FL_CLIENT) && players))
        {
            continue;
        }
        const glm::vec3 org = geom::vec(e->v.origin);
        const glm::vec3 lo0 = org + geom::vec(e->v.mins), hi0 = org + geom::vec(e->v.maxs);
        if (glm::length(0.5f * (lo0 + hi0) - centre) > radius)
        {
            continue;
        }
        const bool      precise = hitmodel::target(e);
        const float     boxPad  = s.pad + (precise ? hitmodelReach : 0.f);
        const glm::vec3 lo = lo0 - glm::vec3{boxPad}, hi = hi0 + glm::vec3{boxPad};
        for (int k = 0; k <= sweepSteps; k++)
        {
            const glm::vec3 off = s.fwd * (s.reach * static_cast<float>(k) / static_cast<float>(sweepSteps));
            const float     tb  = segmentBox(a + off, c + off, lo, hi);
            if (tb < 0.f)
            {
                continue;
            }
            glm::vec3 at{0.f};
            if (precise)
            {
                hitmodel::Hit h;
                if (!hitmodel::segment(e, a + off, c + off, s.pad + s.tol, 1.f, hitmodel::Class::Melee, h))
                {
                    continue;
                }
                at = h.point;
            }
            else
            {
                // (Where the segment enters the grown box, within the box itself.)
                const glm::vec3 q = glm::mix(a + off, c + off, tb);
                at = {za::clamp(q.x, lo0.x, hi0.x), za::clamp(q.y, lo0.y, hi0.y), za::clamp(q.z, lo0.z, hi0.z)};
            }
            s.bodies++;
            // (The marker: the body met at the earliest step, the nearest then.)
            const float d = static_cast<float>(k) * 1e4f + glm::length(at - s.head);
            if (d < bestDist)
            {
                bestDist  = d;
                s.kind    = 1;
                s.target  = i;
                s.step    = k;
                s.precise = precise;
                s.point   = at;
            }
            break;
        }
    }
    // The foot's path (the drawn one while a kick runs, else estimated) and, no body met, its contact.
    if (busy())
    {
        footPath(p, yaw, s.aim.z, s.pathFrom, s.pathTo);
    }
    else
    {
        footPathEstimate(p, yaw, s.aim.z, s.pathFrom, s.pathTo);
    }
    if (s.kind == 0)
    {
        const float   footR = za::max(0.f, vr_flat_kick_foot_radius.value);
        const Contact ct    = contact(p, s.pathFrom, s.pathTo, footR);
        s.point             = s.pathTo;
        if (ct.hit)
        {
            s.kind   = ct.prop ? 3 : 2;
            s.target = ct.ent;
            s.point  = glm::mix(s.pathFrom, s.pathTo, ct.stop);
        }
    }
    return s;
}

bool spotShown()
{
    return vr_flat_kick_debug.value != 0.f && sv.active && flatplay::active();
}

void spotDraw()
{
    if (!spotShown())
    {
        return;
    }
    drawnLines                  = 0;
    const auto            input = debugLook();
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(input.seat);
    if (!p)
    {
        return;
    }
    const Spot      s     = spot(p, input.yaw, input.pitch);
    const float     footR = za::max(1.f, vr_flat_kick_foot_radius.value);
    const glm::vec3 up{0.f, 0.f, 1.f};
    // stomp2: the running stomp's drawn foot target (a cross on it, its ground's normal up from it) and the foot's axes
    // at the ankle (red its toes, green its left, cyan its sole's normal).
    if (const StompFoot& f = stompFoot(); stomping() && f.drawn)
    {
        const glm::vec3 a = glm::length(glm::vec3{f.axToes.x, f.axToes.y, 0.f}) > 1e-3f
                                ? glm::normalize(glm::vec3{f.axToes.x, f.axToes.y, 0.f})
                                : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 b{-a.y, a.x, 0.f};
        line(f.target - a * 4.f, f.target + a * 4.f, markWidth, colTarget);
        line(f.target - b * 4.f, f.target + b * 4.f, markWidth, colTarget);
        line(f.target, f.target + f.ground * axisLength, hullWidth, colTarget);
        line(f.at, f.at + f.axToes * axisLength, markWidth, colToes);
        line(f.at, f.at + f.axSide * axisLength, markWidth, colSide);
        line(f.at, f.at + f.axSole * axisLength, markWidth, colStomp);
    }
    if (s.stomp)
    {
        // The stomp: its reach round the spot on his floor, the foot's way down to it.
        const float r = za::clamp(vr_flat_kick_stomp_radius.value, 0.f, 96.f);
        for (int i = 0; i < ballSegments * 2; i++)
        {
            const float a0 = glm::radians(180.f * static_cast<float>(i) / ballSegments);
            const float a1 = glm::radians(180.f * static_cast<float>(i + 1) / ballSegments);
            line(s.pathTo + r * glm::vec3{za::cos(a0), za::sin(a0), 0.f},
                 s.pathTo + r * glm::vec3{za::cos(a1), za::sin(a1), 0.f},
                 hullWidth,
                 colHull);
        }
        line(s.pathFrom, s.point, hullWidth, colPath);
        ball(s.point, footR, s.kind == 4 ? colStomp : colMiss);
        return;
    }
    // The sweep's hull: the segment's every step, and the box they and the pad fill.
    const glm::vec3 right = glm::length(s.across) > 1e-3f ? glm::normalize(s.across) : glm::vec3{s.fwd.y, -s.fwd.x, 0.f};
    for (int k = 0; k <= sweepSteps; k++)
    {
        const glm::vec3 off = s.fwd * (s.reach * static_cast<float>(k) / static_cast<float>(sweepSteps));
        line(s.grip - s.across + off, s.grip + s.across + off, hullWidth, colHull);
    }
    orientedBox(s.grip + s.fwd * (0.5f * s.reach),
                s.fwd,
                right,
                up,
                {sweepAlong + 0.5f * s.reach + s.pad, glm::length(s.across) + s.pad, s.pad},
                colHull);
    // The foot's path (the drawn leg's: the hip to full extension, aimed vr_flat_kick_aim_up over the sweep).
    line(s.pathFrom, s.pathTo, hullWidth, colPath);
    // The torso aim's height on its target (a cross at its box's middle).
    if (s.aim.found)
    {
        if (const edict_t* t = EDICT_NUM(s.aim.target); !t->free)
        {
            const glm::vec3 mid = 0.5f * (geom::vec(t->v.absmin) + geom::vec(t->v.absmax));
            const glm::vec3 at{mid.x, mid.y, s.aim.z};
            line(at - s.fwd * 6.f, at + s.fwd * 6.f, markWidth, colAim);
            line(at - right * 6.f, at + right * 6.f, markWidth, colAim);
        }
    }
    ball(s.point, footR, s.kind == 1 ? colHit : s.kind == 0 ? colMiss : colWall);
}

void spotPrint(const char* from)
{
    if (vr_flat_kick_debug.value == 0.f || !sv.active)
    {
        return;
    }
    const auto            input = debugLook();
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(input.seat);
    if (!p)
    {
        return;
    }
    const Spot      s   = spot(p, input.yaw, input.pitch);
    const glm::vec3 org = geom::vec(p->v.origin);
    const glm::vec2 d{s.point.x - org.x, s.point.y - org.y};
    Con_Printf(
        "flatkick spot (%s): %s %d at %.1f u ahead, %.1f over his feet (%s, step %d of 0..3), %d bodies; aim %s %d at %.1f "
        "over his feet (tilt %.1f); sweep %.1f..%.1f u ahead, %.1f wide, pad %.1f, %.1f u to his right; foot %.1f u to "
        "his right\n",
        from,
        s.stomp ? (s.kind == 4 ? "a stomp's body" : "a stomp on nothing") : kindName(s.kind),
        s.target,
        glm::length(d),
        s.point.z - p->v.absmin[2],
        s.precise ? "model" : "box",
        s.step,
        s.bodies,
        s.aim.found ? "at" : "none",
        s.aim.target,
        s.aim.z - p->v.absmin[2],
        s.aim.tiltPitch,
        glm::dot(s.grip - org, s.fwd) - sweepAlong - s.pad,
        glm::dot(s.grip - org, s.fwd) + sweepAlong + s.reach + s.pad,
        2.f * (glm::length(s.across) + s.pad),
        s.pad,
        glm::dot(s.grip - org, glm::vec3{s.fwd.y, -s.fwd.x, 0.f}),
        glm::dot(s.pathTo - org, glm::vec3{s.fwd.y, -s.fwd.x, 0.f}));
}

namespace
{

// The model's height range along the box's vertical lines (a 5 by 5 grid of probes down and up through it): its top and
// bottom, world z. False: no model to probe.
bool modelHeights(edict_t* e, float& lo, float& hi)
{
    if (!hitmodel::target(e))
    {
        return false;
    }
    constexpr int   grid = 5;
    const glm::vec3 bLo  = geom::vec(e->v.absmin);
    const glm::vec3 bHi  = geom::vec(e->v.absmax);
    lo                   = 1e9f;
    hi                   = -1e9f;
    for (int i = 0; i < grid; i++)
    {
        for (int j = 0; j < grid; j++)
        {
            const float     x = glm::mix(bLo.x, bHi.x, (static_cast<float>(i) + 0.5f) / grid);
            const float     y = glm::mix(bLo.y, bHi.y, (static_cast<float>(j) + 0.5f) / grid);
            const glm::vec3 top{x, y, bHi.z + 8.f};
            const glm::vec3 bottom{x, y, bLo.z - 8.f};
            hitmodel::Hit   h;
            if (hitmodel::segment(e, top, bottom, 0.f, 1.f, hitmodel::Class::Melee, h))
            {
                hi = za::max(hi, h.point.z);
            }
            if (hitmodel::segment(e, bottom, top, 0.f, 1.f, hitmodel::Class::Melee, h))
            {
                lo = za::min(lo, h.point.z);
            }
        }
    }
    return hi > lo;
}

// vr_flat_kick_aim_heights (kickaim2): each live monster near him: its box, its model's height range, and where the
// torso aim's height (vr_flat_kick_aim_torso of its box) sits on its model (0 its feet, 100% its top), now and at a few
// other Torso Height values.
void aimHeights_f()
{
    if (!sv.active)
    {
        return;
    }
    const auto            input = debugLook();
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(input.seat);
    if (!p)
    {
        return;
    }
    const float torso = za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
    Con_Printf("flatkick aim heights: torso %.2f, his reach %.1f u ahead (aim range %s %.1f)\n",
               torso,
               sweepFar(p, input.yaw),
               vr_flat_kick_aim_range.value > 0.f ? "fixed" : "auto",
               vr_flat_kick_aim_range.value > 0.f ? vr_flat_kick_aim_range.value
                                                  : sweepFar(p, input.yaw) + vr_flat_kick_aim_margin.value);
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f ||
            glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin)) > 400.f)
        {
            continue;
        }
        const float bLo = e->v.absmin[2], h = e->v.absmax[2] - e->v.absmin[2];
        float       mLo = bLo, mHi = bLo + h;
        const bool  model = modelHeights(e, mLo, mHi);
        const auto  share = [&](float t) { return 100.f * (bLo + h * t - mLo) / za::max(1.f, mHi - mLo); };
        Con_Printf(
            "flatkick aim heights: %s %d: box %.0f tall; model %.1f..%.1f over its box's bottom%s; aim %.1f over "
            "its bottom = %.0f%% up its model (0.55 %.0f%%, 0.60 %.0f%%, 0.65 %.0f%%, 0.70 %.0f%%, 0.75 %.0f%%)\n",
            PR_GetString(e->v.classname),
            i,
            h,
            mLo - bLo,
            mHi - bLo,
            model ? "" : " (no model: its box)",
            h * torso,
            share(torso),
            share(0.55f),
            share(0.6f),
            share(0.65f),
            share(0.7f),
            share(0.75f));
    }
}

} // namespace

void spotTestInit()
{
    Cmd_AddCommand("vr_flat_kick_spot_test", spotTest_f);     // Debug > Tests (kickspot)
    Cmd_AddCommand("vr_flat_kick_aim_heights", aimHeights_f); // Debug > Reports (kickaim2)
}

void spotTestFrame(TestView input)
{
    SpotTest& t = spt;
    if (!t.on || !sv.active || !input.signedOn)
    {
        return;
    }
    if (++t.total > giveUp * 10 || stepTest(input, t))
    {
        if (t.total > giveUp * 10)
        {
            check(false, "timed out (the whole test)");
        }
        input.pitch = 0.f;
        finish();
    }
}

} // namespace qvr::flatkick
