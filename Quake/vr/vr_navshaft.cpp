// vr_navshaft.cpp -- lift shafts kept clear (vr_navshaft.hpp; docs/vr-port/NAVMESH.md, section 24).

#include "vr_navshaft.hpp"
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include "cmd.h"
#include "common.h"

#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_api_progs.h"
#include "tunables/vr_tunables_misc_s.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::navshaft
{
namespace
{

constexpr float stepSize   = 18.f; // Quake's step (sv_move.c STEPSIZE)
constexpr float exitPast   = 8.f;  // an escape or a cleared point goes this far past the margin
constexpr int   maxCorners = 64;   // a train's path corners looked at

// The map's shafts (afterLoad).
za::Vector<Shaft> mapShafts; // seat-shared: the one map loaded

float margin()
{
    return za::max(vr_shaft_margin.value, 0.f);
}

edict_t* findByTargetname(const char* name)
{
    edict_t* found = nullptr;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!found && e->v.targetname && !ZA_STRCMP(PR_GetString(e->v.targetname), name))
        {
            found = e;
        }
    });
    return found;
}

// A mover's shaft from its stops' absmin z (lowest, highest) when it moves straight up and down farther than its own
// height and a step: there is room under it at its top.
// `lo`: its footprint's low corner (x, y) at its stops.
void addIf(edict_t* e, const glm::vec2& lo, float zlo, float ztop, float spread)
{
    const float height = e->v.maxs[2] - e->v.mins[2];
    if (spread > 1.f || ztop - zlo <= height + stepSize)
    {
        if (spread <= 1.f && ztop - zlo > stepSize)
        {
            Con_DPrintf("navshaft: mover %d (%s) at %.0f %.0f not a shaft: travel %.0f, %.0f high\n",
                        NUM_FOR_EDICT(e),
                        e->v.classname ? PR_GetString(e->v.classname) : "?",
                        lo.x,
                        lo.y,
                        ztop - zlo,
                        height);
        }
        return;
    }
    Shaft s;
    s.mover = NUM_FOR_EDICT(e);
    s.lo    = lo;
    s.hi    = lo + glm::vec2{e->v.maxs[0] - e->v.mins[0], e->v.maxs[1] - e->v.mins[1]};
    s.zlo   = zlo;
    s.ztop  = ztop;
    Con_DPrintf("navshaft: shaft %d: mover %d (%s) at %.0f %.0f, travel %.0f, %.0f high\n",
                static_cast<int>(mapShafts.size()),
                s.mover,
                e->v.classname ? PR_GetString(e->v.classname) : "?",
                lo.x,
                lo.y,
                ztop - zlo,
                height);
    mapShafts.pushBack(s);
}

// The box's shortest way out of the shaft's widened footprint across (how deep it is in it).
float depthIn(const Shaft& s, const glm::vec3& lo, const glm::vec3& hi, float m)
{
    const float px = za::min(hi.x - (s.lo.x - m), (s.hi.x + m) - lo.x);
    const float py = za::min(hi.y - (s.lo.y - m), (s.hi.y + m) - lo.y);
    return za::min(px, py);
}

const edict_t* moverOf(const Shaft& s)
{
    const edict_t* m = progs::edictAt(s.mover);
    return m && !m->free && static_cast<int>(m->v.solid) == SOLID_BSP ? m : nullptr;
}

bool entityIn(const Shaft& s, const edict_t* e, float m)
{
    return e && !e->free && boxIn(s, geom::vec(e->v.absmin), geom::vec(e->v.absmax), m);
}

// A reason for the monster to be in the shaft: its enemy there (fighting it), or its goal entity (an item it goes to
// pick up, a path corner of its own; not a bare point such as the stealth AI's marker).
// `goal`: a bot's own goal (its QC's target1, waypoints left out by the QC); nullptr: the monster's goalentity.
bool hasReason(const edict_t* ent, const Shaft& s, const edict_t* goal = nullptr)
{
    const float    m     = margin();
    const edict_t* world = PROG_TO_EDICT(0); // (progs::edictAt(0) is null: the world as a goal is no goal)
    const edict_t* enemy = PROG_TO_EDICT(ent->v.enemy);
    if (enemy != world && enemy != ent && enemy->v.health > 0.f && entityIn(s, enemy, m))
    {
        return true;
    }
    // (a thing: an item, a path corner; a bare point the AI walks to, as the stealth AI's marker, is never a reason)
    if (!goal)
    {
        goal = PROG_TO_EDICT(ent->v.goalentity);
    }
    return goal != world && goal != ent && goal != enemy && static_cast<int>(goal->v.solid) != SOLID_NOT &&
           entityIn(s, goal, m);
}

// (anyone alive: the monsters' callers check FL_MONSTER, the bots' builtin is the bots' QC's)
bool appliesTo(const edict_t* ent)
{
    return vr_shaft.value != 0.f && ent && !ent->free && ent->v.health > 0.f && !mapShafts.empty();
}

bool applies(const edict_t* ent)
{
    return appliesTo(ent) && (static_cast<int>(ent->v.flags) & FL_MONSTER);
}

// The sides out of the shaft (+x, -x, +y, -y) for a box at `org`, nearest first: each one's direction and the way to go.
struct Exit
{
    glm::vec3 dir;
    float     dist;
};
int exitsOf(const Shaft& s, const glm::vec3& lo, const glm::vec3& hi, Exit* out)
{
    const float m = margin();
    out[0]        = {{1.f, 0.f, 0.f}, (s.hi.x + m) - lo.x};
    out[1]        = {{-1.f, 0.f, 0.f}, hi.x - (s.lo.x - m)};
    out[2]        = {{0.f, 1.f, 0.f}, (s.hi.y + m) - lo.y};
    out[3]        = {{0.f, -1.f, 0.f}, hi.y - (s.lo.y - m)};
    for (int i = 1; i < 4; ++i) // (insertion sort, 4 items)
    {
        for (int k = i; k > 0 && out[k].dist < out[k - 1].dist; --k)
        {
            const Exit t = out[k];
            out[k]       = out[k - 1];
            out[k - 1]   = t;
        }
    }
    return 4;
}

// The way from `org` to `to` clear for the box (a step's height up, as walking goes: the world and brush entities).
bool clearWay(const edict_t* ent, const glm::vec3& org, const glm::vec3& to)
{
    vec3_t a{org.x, org.y, org.z + stepSize}, b{to.x, to.y, to.z + stepSize};
    vec3_t mins, maxs;
    VectorCopy(ent->v.mins, mins);
    VectorCopy(ent->v.maxs, maxs);
    const trace_t tr = SV_Move(a, mins, maxs, b, MOVE_NOMONSTERS, const_cast<edict_t*>(ent));
    return !tr.allsolid && !tr.startsolid && tr.fraction >= 1.f;
}

} // namespace

void afterLoad()
{
    mapShafts.clear();
    if (!sv.active)
    {
        return;
    }
    const int pos1 = progs::fields().pos1, pos2 = progs::fields().pos2;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (static_cast<int>(e->v.solid) != SOLID_BSP || static_cast<int>(e->v.movetype) != MOVETYPE_PUSH ||
            !e->v.model || PR_GetString(e->v.model)[0] != '*')
        {
            return;
        }
        const char* klass = e->v.classname ? PR_GetString(e->v.classname) : "";
        if (!ZA_STRCMP(klass, "train") || !ZA_STRCMP(klass, "func_train"))
        {
            // (a train's stops: its path corners; Quake's train_next puts its absmin at each)
            float          zlo = 1e30f, ztop = -1e30f, spread = 0.f;
            glm::vec2      first{0.f};
            const edict_t* start = nullptr;
            const char*    name  = e->v.target ? PR_GetString(e->v.target) : nullptr;
            int            n     = 0;
            for (; n < maxCorners && name && name[0]; ++n)
            {
                edict_t* corner = findByTargetname(name);
                if (!corner || corner == start)
                {
                    break;
                }
                const glm::vec3 c = geom::vec(corner->v.origin);
                if (!start)
                {
                    start = corner;
                    first = {c.x, c.y};
                }
                spread = za::max(spread, glm::length(glm::vec2{c.x, c.y} - first));
                zlo    = za::min(zlo, c.z);
                ztop   = za::max(ztop, c.z);
                name   = corner->v.target ? PR_GetString(corner->v.target) : nullptr;
            }
            if (n >= 2)
            {
                addIf(e, first, zlo, ztop, spread);
            }
            return;
        }
        if (pos1 < 0 || pos2 < 0)
        {
            return;
        }
        // (a plat, a door, a mod's mover built on them: its stops are pos1 and pos2, its origin at each)
        const glm::vec3 a = progs::fieldVec(e, pos1), b = progs::fieldVec(e, pos2);
        const float     spread = glm::length(glm::vec2{a.x - b.x, a.y - b.y});
        addIf(e,
              glm::vec2{a.x + e->v.mins[0], a.y + e->v.mins[1]},
              za::min(a.z, b.z) + e->v.mins[2],
              za::max(a.z, b.z) + e->v.mins[2],
              spread);
    });
    if (!mapShafts.empty())
    {
        Con_DPrintf("navshaft: %d lift shafts\n", static_cast<int>(mapShafts.size()));
    }
}

const za::Vector<Shaft>& shafts()
{
    return mapShafts;
}

float liveTop(const Shaft& s)
{
    const edict_t* m = moverOf(s);
    return m ? m->v.absmin[2] : -1e30f;
}

bool boxIn(const Shaft& s, const glm::vec3& lo, const glm::vec3& hi, float m)
{
    return boxInPart(s, lo, hi, m, false);
}

bool boxInPart(const Shaft& s, const glm::vec3& lo, const glm::vec3& hi, float m, bool whole)
{
    const edict_t* mover = moverOf(s);
    const float top = !mover ? -1e30f : whole ? s.ztop + mover->v.maxs[2] - mover->v.mins[2] + 4.f : mover->v.absmin[2];
    if (top < s.zlo + 2.f)
    {
        return false; // (the lift down: nothing under it)
    }
    return lo.x < s.hi.x + m && hi.x > s.lo.x - m && lo.y < s.hi.y + m && hi.y > s.lo.y - m && lo.z < top - 2.f &&
           hi.z > s.zlo;
}

namespace
{

// The step from `from` to `to` takes the box into a live shaft, or deeper into one, where it has no reason to be.
bool refusedFor(const edict_t* ent, const glm::vec3& from, const glm::vec3& to, const edict_t* goal)
{
    const float     m    = margin();
    const glm::vec3 mins = geom::vec(ent->v.mins), maxs = geom::vec(ent->v.maxs);
    for (const Shaft& s : mapShafts)
    {
        if (!boxIn(s, to + mins, to + maxs, m) || hasReason(ent, s, goal))
        {
            continue;
        }
        if (!boxIn(s, from + mins, from + maxs, m))
        {
            return true; // (into it)
        }
        if (depthIn(s, to + mins, to + maxs, m) > depthIn(s, from + mins, from + maxs, m) + 0.01f)
        {
            return true; // (deeper)
        }
    }
    return false;
}

// The yaw out of the live shaft the box is in (-1: none, or a reason there unless `force`).
float escapeFor(const edict_t* ent, bool force, const edict_t* goal)
{
    const float     m   = margin();
    const glm::vec3 org = geom::vec(ent->v.origin);
    const glm::vec3 lo = geom::vec(ent->v.absmin), hi = geom::vec(ent->v.absmax);
    for (const Shaft& s : mapShafts)
    {
        // (one that blocked a lift: the whole of the way it moves, it may be on the lift's edge or over it)
        if (!boxInPart(s, lo, hi, m, force) || (!force && hasReason(ent, s, goal)))
        {
            continue;
        }
        Exit      exits[4];
        const int n = exitsOf(s, lo, hi, exits);
        for (int i = 0; i < n; ++i)
        {
            if (clearWay(ent, org, org + exits[i].dir * (exits[i].dist + exitPast)))
            {
                return geom::yawOf(exits[i].dir) < 0.f ? geom::yawOf(exits[i].dir) + 360.f : geom::yawOf(exits[i].dir);
            }
        }
        const float yaw = geom::yawOf(exits[0].dir); // (none clear all the way: the nearest; the QC tries either side)
        return yaw < 0.f ? yaw + 360.f : yaw;
    }
    return -1.f;
}

} // namespace

bool stepRefused(const edict_t* ent, const glm::vec3& from, const glm::vec3& to)
{
    return applies(ent) && refusedFor(ent, from, to, nullptr);
}

float escapeYaw(const edict_t* ent, bool force)
{
    return applies(ent) ? escapeFor(ent, force, nullptr) : -1.f;
}

float moveOutYaw(const edict_t* ent, bool force)
{
    if (!applies(ent) || !(static_cast<int>(ent->v.flags) & FL_ONGROUND))
    {
        return -1.f;
    }
    return escapeFor(ent, force, nullptr);
}

float botStep(const edict_t* bot, const edict_t* goal, const glm::vec3& wish, bool force)
{
    if (!appliesTo(bot)) // (on the ground or not: a bot wading in water is often off it)
    {
        return -1.f;
    }
    const float out = escapeFor(bot, force, goal);
    if (out >= 0.f)
    {
        return out;
    }
    const glm::vec2 w{wish.x, wish.y};
    if (glm::length(w) < 0.01f)
    {
        return -1.f;
    }
    // (a probe farther than a step: a running bot slides on a few frames once its keys are let go, and its AI may think
    // only each 0.05 s: 96 units at a run)
    const float     speed = glm::length(glm::vec2{bot->v.velocity[0], bot->v.velocity[1]});
    const glm::vec3 org   = geom::vec(bot->v.origin);
    const glm::vec3 to    = org + glm::vec3{glm::normalize(w), 0.f} * (16.f + speed * 0.25f);
    return refusedFor(bot, org, to, goal) ? -2.f : -1.f;
}

glm::vec3 clearPoint(const edict_t* ent, const glm::vec3& at)
{
    if (!applies(ent))
    {
        return at;
    }
    const float     m    = margin();
    const glm::vec3 mins = geom::vec(ent->v.mins), maxs = geom::vec(ent->v.maxs);
    glm::vec3       p = at;
    for (const Shaft& s : mapShafts)
    {
        if (!boxIn(s, p + mins, p + maxs, m))
        {
            continue;
        }
        Exit      exits[4];
        const int n = exitsOf(s, p + mins, p + maxs, exits);
        // (traced from the shaft's middle, which the lift goes through: a point by its edge may have the box in a wall)
        const glm::vec3 mid{(s.lo + s.hi) * 0.5f, p.z};
        for (int i = 0; i < n; ++i)
        {
            const glm::vec3 to = p + exits[i].dir * (exits[i].dist + exitPast);
            if (clearWay(ent, mid, to))
            {
                p = to;
                break;
            }
        }
    }
    return p;
}

int blocks(const edict_t* ent, const glm::vec3& to)
{
    if (!applies(ent))
    {
        return -1;
    }
    const float     m    = margin();
    const glm::vec3 mins = geom::vec(ent->v.mins), maxs = geom::vec(ent->v.maxs);
    for (za::SizeT i = 0; i < mapShafts.size(); ++i)
    {
        if (boxIn(mapShafts[i], to + mins, to + maxs, m) && !hasReason(ent, mapShafts[i]))
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

edict_t* monsterUnder(const edict_t* mover)
{
    if (vr_shaft.value == 0.f || !mover || mover->free)
    {
        return nullptr;
    }
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(mover));
    for (const Shaft& s : mapShafts)
    {
        if (s.mover != num)
        {
            continue;
        }
        const float underside = mover->v.origin[2] + mover->v.mins[2];
        edict_t*    found     = nullptr;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (found || e->free || e->v.health <= 0.f || !(static_cast<int>(e->v.flags) & FL_MONSTER))
            {
                return;
            }
            const glm::vec3 lo = geom::vec(e->v.origin) + geom::vec(e->v.mins),
                            hi = geom::vec(e->v.origin) + geom::vec(e->v.maxs);
            if (lo.x < s.hi.x && hi.x > s.lo.x && lo.y < s.hi.y && hi.y > s.lo.y && lo.z < underside - 1.f && hi.z > s.zlo)
            {
                found = e;
            }
        });
        return found;
    }
    return nullptr;
}

// ---- vr_shaft_crushtest <name> <shaft|-1> <classname> <trials> [hold seconds] [seed] [under] (lifts2, 2026-12-01) ----
// His flat session (2026-12-01): alerted monsters still walked under a lift he stood on and were hurt as it came down.
// Each trial: the lift at its bottom, the player put on it rides it up (a plat's own trigger) and stays on it `hold`
// seconds while a monster of `classname`, placed on the floor below in sight of the shaft (seeded), is woken onto him;
// then he steps off onto the floor above, the lift comes down. Checks: the monster never under the raised lift (its box
// in the lift's footprint, below its underside), the lift never sent back by a body (a bounce) and the monster not hurt.
// under 1: as he steps off, the monster is put under the lift (the worst case: one that leapt or was knocked in); 2:
// and held there, its AI stopped: the lift waits (vr_shaft_lift_wait), then meets it and goes back without hurting it
// (only the hurt is checked). 3 (reviewfix): never woken (he is notarget), the monster is put under the raised lift
// as his hold begins, standing, its AI running: a zombie's walk begins on a frame with no step (ai_walk(0)), which
// once read as "out of the shaft" and stood it again (a stand/walk loop in the shaft; before 84dfe8b0ae a stack
// overflow). It must walk out within standLeaveWithin s and settle (at most standSwitchesOut stand/walk changes of
// its think once out, never back under), then the usual drop.
// shaft -1: every shaft of the map, `trials` each. Verdict "<name>: N passed, M failed".
namespace
{

enum class Crush
{
    off,
    board, // waits for the lift at its bottom, puts him on it
    ride,  // till it rests at its top
    wake,  // the monster placed, till its start-up is done, then woken onto him
    hold,  // he stands on the raised lift
    drop   // he stepped off: till the lift rests at its bottom
};

struct CrushTest
{
    za::String name, klass;
    Crush      stage = Crush::off;
    int        shaft = 0, lastShaft = 0, trials = 0, trial = 0;
    float      hold      = 8.f;
    int        underMode = 0; // 1: the monster put under the lift as he steps off; 2: and held there (its AI stopped);
                              // 3: put there standing as the hold begins, its AI running (it must leave)
    float     outAt  = -1.f;  // (3: seconds into the hold it was first out of the footprint; -1: not yet)
    int       family = 0, switches = 0, switchesOut = 0; // (3: its think's stand/walk family, changes, those once out)
    bool      backIn  = false;                           // (3: under the lift again after it was out)
    za::U32   rng     = 1;
    double    t0      = 0.0;
    int       monster = 0;
    float     health = 0.f, prevVz = 0.f;
    int       under = 0, bounces = 0, falling = 0; // (frames under it; ... while it came down)
    bool      died     = false;
    float     liftHurt = 0.f; // (health the lift took)
    glm::vec3 off{0.f};       // his step-off spot above
    testkit::Tally tally;
};
CrushTest crush; // seat-shared: one test, the server's

constexpr float standLeaveWithin = 15.f; // s (3): a zombie walks ~7 units a second; the footprint's middle to past its margin
constexpr int standSwitchesOut = 2; // (3): once out, its walk to its stand (and a stray one): no stand/walk loop

// A monster's think, by its function's name: 1 a stand frame, 2 a walk frame, 0 anything else (id1's monsters name
// theirs <monster>_stand<N>, <monster>_walk<N>). The server's VM current.
int thinkFamily(const edict_t* m)
{
    const int fn = static_cast<int>(m->v.think);
    if (fn <= 0 || fn >= qcvm->progs->numfunctions)
    {
        return 0;
    }
    const char* name = PR_GetString(qcvm->functions[fn].s_name);
    return ZA_STRSTR(name, "stand") ? 1 : ZA_STRSTR(name, "walk") ? 2 : 0;
}

float crushRand()
{
    crush.rng ^= crush.rng << 13;
    crush.rng ^= crush.rng >> 17;
    crush.rng ^= crush.rng << 5;
    return static_cast<float>(crush.rng & 0xffffu) / 65536.f;
}

// A box's floor spot at `xy` dropped from `ztop` by at most `fall` (MOVE_NOMONSTERS), its origin; false: none, or solid.
bool dropSpot(const glm::vec2& xy, float ztop, float fall, const glm::vec3& mins, const glm::vec3& maxs, glm::vec3& out)
{
    vec3_t a{xy.x, xy.y, ztop}, b{xy.x, xy.y, ztop - fall}, mn{mins.x, mins.y, mins.z}, mx{maxs.x, maxs.y, maxs.z};
    const trace_t tr = SV_Move(a, mn, mx, b, MOVE_NOMONSTERS, nullptr);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
    {
        return false;
    }
    out = geom::vec(tr.endpos);
    return true;
}

bool lineClear(const glm::vec3& a, const glm::vec3& b)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(s, zero, zero, e, MOVE_NOMONSTERS, nullptr).fraction >= 1.f;
}

// A spot `d` units out from the shaft's footprint along `yaw` degrees, on a floor from `floorZ` to `rise` above it
// (a lift resting in a pit, flush with the floor round it); `sight`: in sight of the shaft's middle at that floor.
bool spotBy(const Shaft&     s,
            float            yaw,
            float            d,
            float            floorZ,
            float            rise,
            const glm::vec3& mins,
            const glm::vec3& maxs,
            bool             sight,
            glm::vec3&       out)
{
    const glm::vec2 c = (s.lo + s.hi) * 0.5f, half = (s.hi - s.lo) * 0.5f;
    const glm::vec2 dir{glm::cos(glm::radians(yaw)), glm::sin(glm::radians(yaw))};
    const float     edge = za::min(glm::abs(dir.x) > 0.01f ? half.x / glm::abs(dir.x) : 1e9f,
                                   glm::abs(dir.y) > 0.01f ? half.y / glm::abs(dir.y) : 1e9f);
    const glm::vec2 xy   = c + dir * (edge + d);
    if (!dropSpot(xy, floorZ + rise + 4.f - mins.z, rise + 40.f, mins, maxs, out) || out.z + mins.z < floorZ - 24.f)
    {
        return false;
    }
    floorZ = out.z + mins.z;
    return !sight || lineClear(out + glm::vec3{0.f, 0.f, 16.f}, glm::vec3{c, floorZ + 16.f});
}

bool liftAt(const edict_t* lift, float z)
{
    return glm::abs(lift->v.absmin[2] + 1.f - z) < 1.f && lift->v.velocity[2] == 0.f; // (absmin: 1 unit out, SV_LinkEdict)
}

void crushNextTrial()
{
    edict_t* m = crush.monster ? progs::edictAt(crush.monster) : nullptr;
    if (m && !m->free)
    {
        ED_Free(m);
    }
    crush.monster  = 0;
    crush.died     = false;
    crush.liftHurt = 0.f;
    crush.outAt    = -1.f;
    crush.family = crush.switches = crush.switchesOut = 0;
    crush.backIn                                      = false;
    crush.stage                                       = Crush::board;
    crush.t0                                          = sv.qcvm.time;
    if (++crush.trial < crush.trials)
    {
        return;
    }
    crush.trial = 0;
    if (++crush.shaft <= crush.lastShaft)
    {
        return;
    }
    crush.stage = Crush::off;
    crush.tally.verdict(crush.name.cStr());
}

void crushFail(const char* why)
{
    crush.tally.check(false, crush.name.cStr(), va("shaft %d trial %d: %s", crush.shaft, crush.trial, why));
    crushNextTrial();
}

void setOrigin(edict_t* e, const glm::vec3& at)
{
    geom::store(at, e->v.origin);
    geom::store(glm::vec3{0.f}, e->v.velocity);
    SV_LinkEdict(e, false);
}

void crushtest_f()
{
    if (Cmd_Argc() < 5 || !sv.active)
    {
        Con_Printf("vr_shaft_crushtest <name> <shaft|-1> <classname> <trials> [hold seconds] [seed] [under]\n");
        return;
    }
    const int which = Q_atoi(Cmd_Argv(2));
    if (mapShafts.empty() || which >= static_cast<int>(mapShafts.size()))
    {
        Con_Printf("%s: FAIL no shaft %d (the map has %d)\n", Cmd_Argv(1), which, static_cast<int>(mapShafts.size()));
        testkit::verdict(Cmd_Argv(1), 0, 1);
        return;
    }
    crush           = CrushTest{};
    crush.name      = Cmd_Argv(1);
    crush.klass     = Cmd_Argv(3);
    crush.shaft     = which < 0 ? 0 : which;
    crush.lastShaft = which < 0 ? static_cast<int>(mapShafts.size()) - 1 : which;
    crush.trials    = za::max(Q_atoi(Cmd_Argv(4)), 1);
    crush.hold      = Cmd_Argc() > 5 ? static_cast<float>(Q_atof(Cmd_Argv(5))) : 8.f;
    crush.rng       = Cmd_Argc() > 6 ? static_cast<za::U32>(Q_atoi(Cmd_Argv(6))) * 2654435761u + 1u : 1u;
    crush.underMode = Cmd_Argc() > 7 ? Q_atoi(Cmd_Argv(7)) : 0;
    crush.stage     = Crush::board;
    crush.t0        = sv.qcvm.time;
}

} // namespace

void testInit()
{
    Cmd_AddCommand("vr_shaft_crushtest", crushtest_f);
}

void testFrame()
{
    if (crush.stage == Crush::off)
    {
        return;
    }
    edict_t*       p    = progs::playerBySlot(0);
    const edict_t* lift = sv.active && crush.shaft < static_cast<int>(mapShafts.size())
                              ? moverOf(mapShafts[crush.shaft])
                              : nullptr;
    if (!p || !lift)
    {
        crush.stage = Crush::off;
        crush.tally.check(false, crush.name.cStr(), "the map or its lift gone");
        crush.tally.verdict(crush.name.cStr());
        return;
    }
    const Shaft&    s     = mapShafts[crush.shaft];
    const float     t     = static_cast<float>(sv.qcvm.time - crush.t0);
    const float     liftH = lift->v.maxs[2] - lift->v.mins[2];
    const glm::vec3 pmins{-16.f, -16.f, -24.f}, pmaxs{16.f, 16.f, 32.f};
    p->v.flags = static_cast<float>(static_cast<int>(p->v.flags) | FL_GODMODE | (crush.underMode == 3 ? FL_NOTARGET : 0));
    edict_t* m = crush.monster ? progs::edictAt(crush.monster) : nullptr;
    if (m && !m->free && !crush.died && crush.stage >= Crush::ride && m->v.health < crush.health)
    {
        // (hurt by the lift: touching it, 8 units out, when its health dropped; anything else, a map's hazard, isn't)
        const bool byLift = m->v.absmin[0] < lift->v.absmax[0] + 8.f && m->v.absmax[0] > lift->v.absmin[0] - 8.f &&
                            m->v.absmin[1] < lift->v.absmax[1] + 8.f && m->v.absmax[1] > lift->v.absmin[1] - 8.f &&
                            m->v.absmin[2] < lift->v.absmax[2] + 8.f && m->v.absmax[2] > lift->v.absmin[2] - 8.f;
        if (byLift)
        {
            crush.liftHurt += crush.health - m->v.health;
        }
        crush.health = m->v.health;
        if (m->v.health <= 0.f)
        {
            crush.died = true;
            Con_Printf("%s: shaft %d trial %d: the monster died at %.0f %.0f %.0f (%.1f s into stage %d, %s), the lift under %.0f\n",
                       crush.name.cStr(),
                       crush.shaft,
                       crush.trial,
                       m->v.origin[0],
                       m->v.origin[1],
                       m->v.origin[2],
                       t,
                       static_cast<int>(crush.stage),
                       byLift ? "by the lift" : "not by the lift",
                       lift->v.absmin[2]);
        }
    }
    if (m && (m->free || m->v.health <= 0.f))
    {
        m = nullptr;
    }
    switch (crush.stage)
    {
        case Crush::off:
            return;
        case Crush::board:
            if (!liftAt(lift, s.zlo))
            {
                if (liftAt(lift, s.ztop) && t > 1.f && lift->v.classname &&
                    !ZA_STRCMP(PR_GetString(lift->v.classname), "plat"))
                {
                    // (a plat waiting at its top for its trigger, e2m3's, e3m1's: sent down as its button would)
                    const progs::ServerVm vm;
                    const func_t          down    = progs::findFunction("plat_go_down");
                    const int             oldSelf = pr_global_struct->self;
                    pr_global_struct->self        = EDICT_TO_PROG(const_cast<edict_t*>(lift));
                    pr_global_struct->time        = sv.qcvm.time;
                    if (down)
                    {
                        PR_ExecuteProgram(down);
                    }
                    pr_global_struct->self = oldSelf;
                }
                if (t > 25.f)
                {
                    crushFail("timed out: the lift never at its bottom");
                }
                return;
            }
            {
                // (his step-off spot above: the nearest floor beside the lift's top, found once per trial)
                bool found = false;
                // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
                for (float d = 8.f; d <= 160.f && !found; d += 24.f)
                {
                    // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
                    for (float yaw = 0.f; yaw < 360.f && !found; yaw += 45.f)
                    {
                        found = spotBy(s, yaw, margin() + 24.f + d, s.ztop + liftH, 0.f, pmins, pmaxs, false, crush.off);
                    }
                }
                if (!found)
                {
                    crushFail(
                        va("no floor beside the lift's top (footprint %.0f %.0f .. %.0f %.0f, underside %.0f .. %.0f, %.0f high)",
                           s.lo.x,
                           s.lo.y,
                           s.hi.x,
                           s.hi.y,
                           s.zlo,
                           s.ztop,
                           liftH));
                    return;
                }
            }
            {
                // (the monster: a seeded spot on the floor below, from right by the lift to 240 units out, in sight of
                // the shaft's middle; it chases him as the lift takes him up)
                const glm::vec3 mmins{-16.f, -16.f, -24.f}, mmaxs{16.f, 16.f, 40.f};
                glm::vec3       at{0.f};
                bool            found = false;
                for (int i = 0; i < 256 && !found; ++i)
                {
                    found = spotBy(s, crushRand() * 360.f, 17.f + crushRand() * 224.f, s.zlo, liftH, mmins, mmaxs, true, at);
                }
                if (!found)
                {
                    crushFail("no floor below in sight of the shaft");
                    return;
                }
                const glm::vec2 c   = (s.lo + s.hi) * 0.5f;
                const float     yaw = glm::degrees(glm::atan(c.y - at.y, c.x - at.x));
                edict_t*        e   = box3d::spawnClass(crush.klass.cStr(), at, glm::vec3{0.f, yaw, 0.f});
                if (!e)
                {
                    crushFail("the monster not spawned");
                    return;
                }
                crush.monster = NUM_FOR_EDICT(e);
                Con_Printf("%s: shaft %d trial %d: %s at %.0f %.0f %.0f, the lift's footprint %.0f %.0f .. %.0f %.0f under %.0f\n",
                           crush.name.cStr(),
                           crush.shaft,
                           crush.trial,
                           crush.klass.cStr(),
                           at.x,
                           at.y,
                           at.z,
                           s.lo.x,
                           s.lo.y,
                           s.hi.x,
                           s.hi.y,
                           lift->v.absmin[2]);
            }
            crush.stage = Crush::wake;
            crush.t0    = sv.qcvm.time;
            return;
        case Crush::wake:
        {
            if (!m || !(static_cast<int>(m->v.flags) & FL_MONSTER))
            {
                if (t > 3.f)
                {
                    crushFail("the monster never started");
                }
                return;
            }
            if (crush.underMode != 3) // (3: left standing, never woken)
            {
                const progs::ServerVm vm;
                const func_t          found   = progs::findFunction("FoundTarget");
                const int             oldSelf = pr_global_struct->self;
                m->v.enemy                    = EDICT_TO_PROG(p);
                pr_global_struct->self        = EDICT_TO_PROG(m);
                pr_global_struct->time        = sv.qcvm.time;
                if (found)
                {
                    PR_ExecuteProgram(found);
                }
                pr_global_struct->self = oldSelf;
            }
            crush.health = m->v.health;
            crush.under = crush.bounces = crush.falling = 0;
            crush.prevVz                                = 0.f;
            setOrigin(p, glm::vec3{(s.lo + s.hi) * 0.5f, lift->v.absmax[2] + 25.f}); // (on the lift: it takes him up)
            crush.stage = Crush::ride;
            crush.t0    = sv.qcvm.time;
            return;
        }
        case Crush::ride:
            if (liftAt(lift, s.ztop))
            {
                crush.stage = Crush::hold;
                crush.t0    = sv.qcvm.time;
                glm::vec3 at{0.f};
                if (crush.underMode == 3) // (standing, under the raised lift, on the shaft's floor: its AI runs on)
                {
                    if (!m || !dropSpot((s.lo + s.hi) * 0.5f,
                                        s.zlo + liftH + 4.f - m->v.mins[2],
                                        liftH + 40.f,
                                        geom::vec(m->v.mins),
                                        geom::vec(m->v.maxs),
                                        at))
                    {
                        crushFail("the standing monster not put under the raised lift (gone, or no floor there)");
                        return;
                    }
                    setOrigin(m, at);
                    const progs::ServerVm vm;
                    crush.family = thinkFamily(m);
                }
            }
            else if (t > 20.f)
            {
                crushFail("timed out: the lift never rose with him on it");
                return;
            }
            break;
        case Crush::hold:
        case Crush::drop:
            break;
    }
    // (ride, hold and drop: the monster under the raised lift, the lift sent back up, the monster hurt)
    const float vz = lift->v.velocity[2];
    if (crush.prevVz * vz < 0.f) // (sent back: plat_crush, a door's or a train's blocked)
    {
        ++crush.bounces;
    }
    crush.prevVz        = vz;
    const float under   = lift->v.absmin[2];
    const bool  isUnder = m && under > s.zlo + 2.f && m->v.absmin[0] < s.hi.x && m->v.absmax[0] > s.lo.x &&
                          m->v.absmin[1] < s.hi.y && m->v.absmax[1] > s.lo.y && m->v.absmin[2] < under - 2.f &&
                          m->v.absmax[2] > s.zlo;
    if (crush.underMode == 3 && crush.stage == Crush::hold && m)
    {
        // (3: when it first leaves the footprint -- its box past it, wherever the lift is --, whether it comes back,
        // and its think's stand/walk changes)
        const bool            inFoot = m->v.absmin[0] < s.hi.x && m->v.absmax[0] > s.lo.x && m->v.absmin[1] < s.hi.y &&
                                       m->v.absmax[1] > s.lo.y;
        const progs::ServerVm vm;
        const int             fam = thinkFamily(m);
        if (fam && crush.family && fam != crush.family)
        {
            ++crush.switches;
            crush.switchesOut += crush.outAt >= 0.f ? 1 : 0;
        }
        crush.family = fam ? fam : crush.family;
        if (static_cast<int>(t * 72.f + 0.5f) % 72 == 0)
        {
            Con_Printf(
                "%s: shaft %d trial %d: %.0f s: the monster at %.0f %.0f %.0f (%s, think %d), the lift under %.0f "
                "moving %.0f, he at %.0f %.0f %.0f\n",
                crush.name.cStr(),
                crush.shaft,
                crush.trial,
                t,
                m->v.origin[0],
                m->v.origin[1],
                m->v.origin[2],
                inFoot ? "in the footprint" : "out",
                fam,
                under,
                lift->v.velocity[2],
                p->v.origin[0],
                p->v.origin[1],
                p->v.origin[2]);
        }
        if (!inFoot && crush.outAt < 0.f)
        {
            crush.outAt = t;
            Con_Printf(
                "%s: shaft %d trial %d: the standing monster out of the footprint after %.1f s, at %.0f %.0f %.0f "
                "(%d stand/walk changes)\n",
                crush.name.cStr(),
                crush.shaft,
                crush.trial,
                t,
                m->v.origin[0],
                m->v.origin[1],
                m->v.origin[2],
                crush.switches);
        }
        crush.backIn = crush.backIn || (inFoot && crush.outAt >= 0.f);
    }
    if (isUnder)
    {
        crush.falling += vz < 0.f ? 1 : 0;
        if (crush.under++ == 0)
        {
            Con_Printf("%s: shaft %d trial %d: under the raised lift at %.0f %.0f %.0f (%.1f s into the %s)\n",
                       crush.name.cStr(),
                       crush.shaft,
                       crush.trial,
                       m->v.origin[0],
                       m->v.origin[1],
                       m->v.origin[2],
                       t,
                       crush.stage == Crush::ride   ? "ride"
                       : crush.stage == Crush::hold ? "hold"
                                                    : "drop");
        }
    }
    if (crush.stage == Crush::ride)
    {
        return;
    }
    if (crush.stage == Crush::hold)
    {
        if (t >= crush.hold)
        {
            if (crush.underMode == 3)
            {
                char id[48];
                q_snprintf(id, sizeof(id), "shaft %d trial %d", crush.shaft, crush.trial);
                crush.tally.check(m && crush.outAt >= 0.f && crush.outAt <= standLeaveWithin,
                                  crush.name.cStr(),
                                  va("%s: the standing monster walked out from under the raised lift within %.0f s (%s)",
                                     id,
                                     standLeaveWithin,
                                     crush.outAt >= 0.f ? va("after %.1f s", crush.outAt) : "never"));
                crush.tally.check(m && !crush.backIn && crush.switchesOut <= standSwitchesOut,
                                  crush.name.cStr(),
                                  va("%s: settled once out (%d stand/walk changes, %d of them once out; back under: %s)",
                                     id,
                                     crush.switches,
                                     crush.switchesOut,
                                     crush.backIn ? "yes" : "no"));
            }
            setOrigin(p, crush.off);
            glm::vec3 at{0.f};
            if ((crush.underMode == 1 || crush.underMode == 2) && m &&
                dropSpot((s.lo + s.hi) * 0.5f,
                         s.zlo + liftH + 4.f - m->v.mins[2],
                         liftH + 40.f,
                         geom::vec(m->v.mins),
                         geom::vec(m->v.maxs),
                         at))
            {
                setOrigin(m, at); // (under the raised lift, on the shaft's floor)
                if (crush.underMode == 2)
                {
                    m->v.nextthink = static_cast<float>(sv.qcvm.time) + 1e6f; // (held: the lift must not hurt it)
                    VR_EdictIndex_Thinks(m);
                }
            }
            crush.stage = Crush::drop;
            crush.t0    = sv.qcvm.time;
        }
        return;
    }
    if ((!liftAt(lift, s.zlo) || t < 1.f) && !(crush.underMode == 2 && t > 20.f)) // (held: 20 s of it)
    {
        if (t > 30.f)
        {
            crushFail(va("timed out: the lift not down (%d bounces, under it %d frames)", crush.bounces, crush.under));
        }
        return;
    }
    const float hurt = crush.liftHurt;
    char        id[48];
    q_snprintf(id, sizeof(id), "shaft %d trial %d", crush.shaft, crush.trial);
    // (under mode 1: put there, so only while the lift came down; 2 held there and 3 a slow walk out of it (the leave
    // checked at the hold's end): only the hurt)
    crush.tally.check(crush.underMode >= 2 || (crush.underMode ? crush.falling == 0 : crush.under == 0),
                      crush.name.cStr(),
                      va("%s: under the raised lift %d frames (%d while it came down)", id, crush.under, crush.falling));
    crush.tally.check((crush.underMode >= 2 || crush.bounces == 0) && hurt <= 0.f,
                      crush.name.cStr(),
                      va("%s: hurt by the lift (%d bounces, %.0f health)", id, crush.bounces, hurt));
    Con_Printf("%s: %s: done (under %d frames, %d bounces, the monster at %.0f %.0f %.0f)\n",
               crush.name.cStr(),
               id,
               crush.under,
               crush.bounces,
               m ? m->v.origin[0] : 0.f,
               m ? m->v.origin[1] : 0.f,
               m ? m->v.origin[2] : 0.f);
    crushNextTrial();
}

} // namespace qvr::navshaft

// SV_movestep (sv_move.c): a monster's step into a live lift shaft where it has no reason to be is refused.
extern "C" int VR_MonsterShaftStep(edict_t* ent, const float* from, const float* to)
{
    return qvr::navshaft::stepRefused(ent, glm::vec3{from[0], from[1], from[2]}, glm::vec3{to[0], to[1], to[2]}) ? 1 : 0;
}

// SV_MoveToGoal (sv_move.c): the yaw a monster on the ground walks out of a live shaft by (no reason there, or it
// blocked the lift a moment ago: QC .vr_shaft_flee), -1: none. Every mod's monsters that walk by movetogoal (AD's,
// Copper's, the mission packs') leave a shaft as the QC's VR_Shaft_Leave makes id1's.
extern "C" float VR_MonsterShaftOut(edict_t* ent)
{
    const bool flee = qvr::progs::fieldFloatOr(ent, qvr::progs::fields().vr_shaft_flee, 0.f) >
                      static_cast<float>(qcvm->time);
    return qvr::navshaft::moveOutYaw(ent, flee);
}
