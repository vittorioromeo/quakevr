// vr_geomoddoors.cpp -- doors blown off their hinges (geomoddoors): see vr_geomoddoors.hpp.

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_blastcarve.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_geomoddoors.hpp"

namespace qvr::geomoddoors
{

using progs::fieldFloat;
using progs::fieldFloatOr;
using progs::fieldInt;
using progs::FieldOffsets;
using progs::fields;
using progs::fieldVec;
using progs::setFieldVec;

namespace
{

constexpr const char* bodyClass  = "vr_door_body";
constexpr float       frameNear  = 4.f;  // the frame's points this far beside the door's edges ...
constexpr float       frameFar   = 12.f; // ... and this far
constexpr float       frameStep  = 8.f;  // ... every this many units along them
constexpr int         frameLeast = 4;    // a group with fewer points solid as compiled has no frame to lose
constexpr float       fallSpeed  = 60.f; // a group falling out: pushed off its frame at this speed (units/s) ...
constexpr float       fallSpin   = 1.f;  // ... and tipped over at this many radians a second
constexpr float       boxReach   = 16.f; // a carved box this near a group's box: its frame is checked

// The game's functions a door's state is read and left with (looked up once per progs: findFunction scans them all).
struct Funcs
{
    const void* progs{nullptr};
    func_t      subNull{0};
    func_t      secretUse{0}; // id1's func_door_secret (its classname is "door" too)
    func_t      secretTouch{0};
};

struct Hurt
{
    int   num{0};
    float damage{0.f};
};

struct Pending
{
    int       master{0};
    glm::vec3 from{0.f};
    float     strength{1.f};
    Why       why{Why::Blast};
    int       activator{0};
};

struct WayOut
{
    int       body{0};
    float     made{0.f}; // the server's time
    glm::vec3 lo{0.f}, hi{0.f};
};

struct State
{
    const qmodel_t*     world{nullptr}; // the map these are for
    double              time{0.0};      // the server's time last seen (a load goes back: reset)
    za::Vector<Hurt>    hurt;           // each piece's blast damage so far
    za::Vector<Pending> pending;        // groups to come off at the frame's end
    unsigned            version{~0u};   // the carved boxes' version and the craters cut at the last frame check
    int                 carved{-1};
    za::Vector<Group>   scratch; // groups(): reused
    Stats               stats;
    Funcs               funcs;
    bool                watching{false}; // watch(): the bodies made since, said once all are at rest
    za::Vector<int>     watched;
    za::Vector<WayOut>  ways; // the bodies made in the last wayOutTime: their ways out (wayOut)
};
State state; // seat-shared: the server's doors

const Funcs& funcs()
{
    Funcs& f = state.funcs;
    if (f.progs != sv.qcvm.progs)
    {
        f.progs       = sv.qcvm.progs;
        f.subNull     = progs::findFunction("SUB_Null");
        f.secretUse   = progs::findFunction("fd_secret_use");
        f.secretTouch = progs::findFunction("secret_touch");
    }
    return f;
}

// A new map or a loaded game: nothing carried over.
void syncMap()
{
    if (state.world != sv.worldmodel || qcvm->time < state.time)
    {
        state.world = sv.worldmodel;
        state.hurt.clear();
        state.pending.clear();
        state.version = ~0u;
        state.carved  = -1;
        state.stats   = Stats{};
        state.ways.clear();
    }
    state.time = qcvm->time;
}

[[nodiscard]] qmodel_t* brushModelOf(const edict_t* e)
{
    const int index = static_cast<int>(e->v.modelindex);
    qmodel_t* m     = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    return m && m->type == mod_brush ? m : nullptr;
}

// A door's piece standing: id1's func_door and func_door_secret (classname "door"), AD's func_door; solid, a brush.
[[nodiscard]] bool isPiece(const edict_t* e)
{
    if (e->free || static_cast<int>(e->v.solid) != SOLID_BSP || !brushModelOf(e))
    {
        return false;
    }
    const char* cn = PR_GetString(e->v.classname);
    return !strcmp(cn, "door") || !strcmp(cn, "func_door");
}

[[nodiscard]] glm::vec3 restOf(edict_t* e)
{
    const int ofs = fields().pos1;
    return ofs >= 0 ? fieldVec(e, ofs) : geom::vec(e->v.origin);
}

[[nodiscard]] bool keyed(edict_t* e)
{
    const FieldOffsets& f = fields();
    return e->v.items != 0.f || fieldFloatOr(e, f.vr_itemId, 0.f) != 0.f || fieldFloatOr(e, f.ad_moditems, 0.f) != 0.f;
}

[[nodiscard]] bool secret(const edict_t* e)
{
    const Funcs& f = funcs();
    return (f.secretUse && e->v.use == f.secretUse) || (f.secretTouch && e->v.touch == f.secretTouch);
}

// The blast damage a piece comes off at: vr_geomod_door_damage for a 64x64 face, times the square root of its face's
// area over that (0.5x .. 2x: a 128x128 door takes twice as much).
[[nodiscard]] float threshold(const edict_t* e)
{
    float d[3] = {e->v.size[0], e->v.size[1], e->v.size[2]};
    // (the two biggest sides: its face)
    const float small = za::min(d[0], za::min(d[1], d[2]));
    const float area  = (d[0] * d[1] * d[2]) / za::max(small, 1.f);
    return static_cast<float>(vr_geomod_door_damage.value) * za::clamp(za::sqrt(area / 4096.f), 0.5f, 2.f);
}

[[nodiscard]] bool inGroup(const Group& g, const edict_t* e)
{
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(e));
    for (int i = 0; i < g.count; i++)
    {
        if (g.pieces[i] == num)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] float& hurtOf(int num)
{
    for (Hurt& h : state.hurt)
    {
        if (h.num == num)
        {
            return h.damage;
        }
    }
    state.hurt.pushBack(Hurt{num, 0.f});
    return state.hurt.back().damage;
}

[[nodiscard]] bool queued(int master)
{
    for (const Pending& p : state.pending)
    {
        if (p.master == master)
        {
            return true;
        }
    }
    return false;
}

void runUse(edict_t* e, edict_t* activator)
{
    const int self = pr_global_struct->self, other = pr_global_struct->other;
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(e);
    pr_global_struct->other = EDICT_TO_PROG(activator);
    (void)progs::setGlobalEnt("activator", activator);
    PR_ExecuteProgram(e->v.use);
    pr_global_struct->self  = self;
    pr_global_struct->other = other;
}

// A piece left inert where it stood: not solid, not drawn, never moving or answering again.
void leaveInert(edict_t* e, func_t subNull)
{
    e->v.solid      = SOLID_NOT;
    e->v.movetype   = MOVETYPE_NONE;
    e->v.modelindex = 0.f;
    e->v.model      = 0;
    e->v.takedamage = 0.f;
    e->v.nextthink  = -1.f;
    e->v.think = e->v.touch = e->v.use = e->v.blocked = subNull;
    VectorCopy(vec3_origin, e->v.velocity);
    VectorCopy(vec3_origin, e->v.avelocity);
    SV_LinkEdict(e, false);
}

// The touch field a door group's master spawned (id1's trigger_field, AD's ad_trigger_field): left touching nothing.
void quietField(edict_t* master, int ofs, func_t subNull)
{
    if (ofs < 0)
    {
        return;
    }
    const int prog = fieldInt(master, ofs);
    if (prog <= 0)
    {
        return;
    }
    edict_t* t = PROG_TO_EDICT(prog);
    if (t == qcvm->edicts || t->free)
    {
        return;
    }
    t->v.solid = SOLID_NOT;
    t->v.touch = subNull;
    SV_LinkEdict(t, false);
}

// The body of piece `p`: its model on a new prop thrown at `velocity`, turning at `spin` (rad/s).
edict_t* makeBody(edict_t* p, const glm::vec3& velocity, const glm::vec3& spin)
{
    edict_t* b      = ED_Alloc();
    b->v.classname  = PR_SetEngineString(bodyClass);
    b->v.model      = p->v.model;
    b->v.modelindex = p->v.modelindex;
    VectorCopy(p->v.origin, b->v.origin);
    VectorCopy(p->v.angles, b->v.angles);
    VectorCopy(p->v.mins, b->v.mins);
    VectorCopy(p->v.maxs, b->v.maxs);
    VectorCopy(p->v.size, b->v.size);
    b->v.movetype = MOVETYPE_BOUNCE;
    b->v.solid    = SOLID_NOT;
    b->v.flags    = 0.f;
    geom::store(velocity, b->v.velocity);
    const FieldOffsets& f = fields();
    if (f.vr_rigid >= 0)
    {
        fieldFloat(b, f.vr_rigid) = 1.f;
    }
    if (f.vr_spin >= 0)
    {
        setFieldVec(b, f.vr_spin, spin);
    }
    SV_LinkEdict(b, false);
    return b;
}

[[nodiscard]] glm::vec3 axis(int i)
{
    glm::vec3 a{0.f};
    a[i] = 1.f;
    return a;
}

// The frame's points of `g` (frameNear and frameFar beside its sides and over its top, every frameStep along them, in
// its middle across): `fn(p, top)`.
template <typename F>
void forFramePoints(const Group& g, F&& fn)
{
    const int   t = g.thin, w = 1 - t;
    const float mid = (g.lo[t] + g.hi[t]) * 0.5f;
    const auto  at  = [&](float along, float z)
    {
        glm::vec3 p{0.f};
        p[t] = mid;
        p[w] = along;
        p.z  = z;
        return p;
    };
    for (const float d : {frameNear, frameFar})
    {
        for (float z = g.lo.z + frameStep * 0.5f; z < g.hi.z; z += frameStep)
        {
            fn(at(g.lo[w] - d, z), false);
            fn(at(g.hi[w] + d, z), false);
        }
        for (float x = g.lo[w] - d; x <= g.hi[w] + d + 0.01f; x += frameStep)
        {
            fn(at(x, g.hi.z + d), true);
        }
    }
}

// The shares of `g`'s top and sides points solid in the world as compiled.
void doorway(const Group& g, float& top, float& sides)
{
    int n[2] = {0, 0}, solid[2] = {0, 0};
    forFramePoints(g,
                   [&](const glm::vec3& p, bool over)
    {
        n[over]++;
        solid[over] += worldtrace::contentsOf(sv.worldmodel, p) == CONTENTS_SOLID ? 1 : 0;
    });
    sides = n[0] ? static_cast<float>(solid[0]) / static_cast<float>(n[0]) : 0.f;
    top   = n[1] ? static_cast<float>(solid[1]) / static_cast<float>(n[1]) : 0.f;
}

// The share of `g`'s face, moved `d` units off it towards `side` (+1: past hi, -1: past lo, along its thin axis), in
// the world solid (as it is now: carved): a door stop, a narrower passage, a wall it would be thrown into.
[[nodiscard]] float blocked(const Group& g, float side, float d)
{
    const int t = g.thin, w = 1 - t;
    int       n = 0, solid = 0;
    for (float a = g.lo[w] + 2.f; a <= g.hi[w] - 2.f + 0.01f; a += frameStep)
    {
        for (float z = g.lo.z + 2.f; z <= g.hi.z - 2.f + 0.01f; z += frameStep)
        {
            glm::vec3 p{0.f};
            p[t] = side > 0.f ? g.hi[t] + d : g.lo[t] - d;
            p[w] = a;
            p.z  = z;
            n++;
            solid += worldtrace::contents(p) == CONTENTS_SOLID ? 1 : 0;
        }
    }
    return n ? static_cast<float>(solid) / static_cast<float>(n) : 1.f;
}

void frameCheck()
{
    if (geomod::boxCount() == 0 || vr_geomod_door_frame.value <= 0.f || blastcarve::pending() > 0)
    {
        return;
    }
    const unsigned version = geomod::version();
    const int      carved  = blastcarve::stats().carved;
    if (version == state.version && carved == state.carved)
    {
        return;
    }
    state.version = version;
    state.carved  = carved;
    za::Vector<Group> gs;
    groups(gs);
    for (const Group& g : gs)
    {
        if (g.stay != Stay::No || queued(g.master))
        {
            continue;
        }
        const glm::vec3 lo = g.lo - glm::vec3{boxReach}, hi = g.hi + glm::vec3{boxReach};
        glm::vec3       nearest{0.f};
        float           best = -1.f;
        for (int i = 0; i < geomod::boxCount(); i++)
        {
            glm::vec3 blo, bhi;
            geomod::box(i, blo, bhi);
            if (glm::any(glm::greaterThan(blo, hi)) || glm::any(glm::lessThan(bhi, lo)))
            {
                continue;
            }
            const glm::vec3 c = (blo + bhi) * 0.5f;
            const float     d = glm::distance(c, (g.lo + g.hi) * 0.5f);
            if (best < 0.f || d < best)
            {
                best    = d;
                nearest = c;
            }
        }
        if (best < 0.f)
        {
            continue;
        }
        int         samples       = 0;
        const float gone          = frameGone(g, &samples);
        state.stats.lastFrameGone = gone;
        if (samples >= frameLeast && gone >= vr_geomod_door_frame.value)
        {
            Con_DPrintf("geomoddoors: door %d's frame %.0f%% carved away (%d points): falls out\n",
                        g.master,
                        gone * 100.f,
                        samples);
            state.pending.pushBack(Pending{g.master, nearest, 1.f, Why::Frame, 0});
        }
    }
}

} // namespace

const char* stayName(Stay s)
{
    switch (s)
    {
        case Stay::No:
            return "can come off";
        case Stay::Key:
            return "needs a key";
        case Stay::Secret:
            return "secret door";
        case Stay::Flat:
            return "no upright panel (a lift, a trapdoor, a bridge, a block)";
        case Stay::Small:
            return "too small";
        case Stay::Big:
            return "too big";
        case Stay::Count:
            break;
    }
    return "?";
}

void groups(za::Vector<Group>& out)
{
    out.clear();
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!isPiece(e))
        {
            return;
        }
        const int num    = NUM_FOR_EDICT(e);
        edict_t*  owner  = PROG_TO_EDICT(e->v.owner);
        const int master = owner != qcvm->edicts && isPiece(owner) ? NUM_FOR_EDICT(owner) : num;
        Group*    g      = nullptr;
        for (Group& h : out)
        {
            g = h.master == master ? &h : g;
        }
        if (!g)
        {
            out.pushBack(Group{});
            g         = &out.back();
            g->master = master;
        }
        if (g->count < maxPieces)
        {
            g->pieces[g->count++] = num;
        }
    });
    for (Group& g : out)
    {
        bool key = false, hidden = false, slab = true, small = false;
        for (int i = 0; i < g.count; i++)
        {
            edict_t*        e   = EDICT_NUM(g.pieces[i]);
            const glm::vec3 at  = restOf(e);
            const glm::vec3 plo = at + geom::vec(e->v.mins), phi = at + geom::vec(e->v.maxs);
            g.lo   = i == 0 ? plo : glm::min(g.lo, plo);
            g.hi   = i == 0 ? phi : glm::max(g.hi, phi);
            key    = key || keyed(e);
            hidden = hidden || secret(e);
            // A door's panel: thin across (x or y), at most 64 units and 0.4 of its face's longer side (e1m1's first
            // doors: 48 by 64 by 128); not a lift, a trapdoor or a block (e1m1's rising pillar is a func_door too).
            const glm::vec3 s    = phi - plo;
            const float     thin = za::min(s.x, s.y), face = za::max(za::max(s.x, s.y), s.z);
            slab  = slab && s.z > thin && thin <= 64.f && thin <= 0.4f * face;
            small = small || za::min(za::max(s.x, s.y), s.z) < 32.f;
        }
        key                  = key || keyed(EDICT_NUM(g.master));
        const glm::vec3 size = g.hi - g.lo;
        g.thin               = size.x < size.y ? 0 : 1;
        g.stay = key      ? Stay::Key
                 : hidden ? Stay::Secret
                 : small  ? Stay::Small
                 : !slab  ? Stay::Flat
                 : za::max(size.x, za::max(size.y, size.z)) > static_cast<float>(vr_geomod_door_size_max.value)
                     ? Stay::Big
                     : Stay::No;
        // ... in a doorway, as compiled: the world solid over most of its top (its lintel), or a thin panel (32 units
        // at most) with the world beside most of its sides (a door into a taller room). e1m1's slime bridge (64 thick)
        // and the lifts have open air over them.
        if (g.stay == Stay::No)
        {
            float top = 0.f, sides = 0.f;
            doorway(g, top, sides);
            const float thin = za::min(size.x, size.y);
            g.stay           = top >= 0.5f || (thin <= 32.f && sides >= 0.5f) ? Stay::No : Stay::Flat;
        }
    }
}

float frameGone(const Group& g, int* samples)
{
    int solid = 0, gone = 0;
    forFramePoints(g,
                   [&](const glm::vec3& p, bool)
    {
        if (worldtrace::contentsOf(sv.worldmodel, p) == CONTENTS_SOLID)
        {
            solid++;
            gone += worldtrace::contents(p) != CONTENTS_SOLID ? 1 : 0; // (the carved world's)
        }
    });
    if (samples)
    {
        *samples = solid;
    }
    return solid > 0 ? static_cast<float>(gone) / static_cast<float>(solid) : 0.f;
}

bool detach(int master, const glm::vec3& from, float strength, Why why, edict_t* activator)
{
    if (!sv.active || master <= 0 || master >= qcvm->num_edicts)
    {
        return false;
    }
    za::Vector<Group>& gs = state.scratch;
    groups(gs);
    const Group* found = nullptr;
    for (const Group& g : gs)
    {
        found = g.master == master ? &g : found;
    }
    if (!found || found->stay != Stay::No)
    {
        return false;
    }
    const Group  g = *found;
    const Funcs& f = funcs();
    edict_t*     m = EDICT_NUM(master);
    // As if opened: a group shut (every piece at rest where it starts) runs its use once (its targets, its message).
    bool shut = true;
    for (int i = 0; i < g.count; i++)
    {
        edict_t* e = EDICT_NUM(g.pieces[i]);
        shut       = shut && glm::distance(geom::vec(e->v.origin), restOf(e)) < 0.5f;
    }
    if (shut && m->v.use && m->v.use != f.subNull)
    {
        runUse(m, activator ? activator : qcvm->edicts);
        state.stats.fired++;
    }
    const glm::vec3 n = axis(g.thin);
    const glm::vec3 up{0.f, 0.f, 1.f};
    int             made = 0;
    // How far each way it may go clear of its doorway: up to its thickness and a half (past the jambs' edges), as long
    // as at most a quarter of its face is in the world there.
    const auto clearRun = [&](float side)
    {
        const float most = za::min((g.hi[g.thin] - g.lo[g.thin]) * 1.5f, 64.f);
        float       run  = 0.f;
        for (float d = frameStep; d <= most + 0.01f && blocked(g, side, d) <= 0.25f; d += frameStep)
        {
            run = d;
        }
        return run;
    };
    const float runs[2] = {clearRun(-1.f), clearRun(1.f)};
    for (int i = 0; i < g.count; i++)
    {
        edict_t* e = EDICT_NUM(g.pieces[i]);
        if (e->free || !brushModelOf(e))
        {
            continue; // (its use removed it: a killtarget)
        }
        const glm::vec3 c    = geom::vec(e->v.origin) + (geom::vec(e->v.mins) + geom::vec(e->v.maxs)) * 0.5f;
        const float     side = c[g.thin] >= from[g.thin] ? 1.f : -1.f;
        const float     run  = runs[side > 0.f ? 1 : 0];
        glm::vec3       away = c - from;
        away.z               = 0.f;
        away                 = glm::length(away) > 1e-3f ? glm::normalize(away) : n * side;
        glm::vec3 dir        = glm::normalize(n * side + away * 0.3f);
        float     speed      = fallSpeed;
        float     turn       = fallSpin;
        if (why != Why::Frame)
        {
            const float k = za::clamp(strength, 0.5f, 2.f);
            speed         = static_cast<float>(vr_geomod_door_throw.value) * k;
            turn          = static_cast<float>(vr_geomod_door_spin.value) * k;
            dir           = glm::normalize(dir + up * 0.25f);
        }
        else
        {
            dir = n * side;
        }
        glm::vec3       flat = glm::vec3{dir.x, dir.y, 0.f};
        const glm::vec3 tip  = glm::length(flat) > 1e-3f ? glm::normalize(glm::cross(up, glm::normalize(flat)))
                                                         : axis(1 - g.thin);
        edict_t*        b    = makeBody(e, dir * speed, tip * turn);
        WayOut          way{NUM_FOR_EDICT(b),
                            static_cast<float>(qcvm->time),
                            restOf(e) + geom::vec(e->v.mins) - 4.f,
                            restOf(e) + geom::vec(e->v.maxs) + 4.f};
        way.hi.z += 4.f;
        (side > 0.f ? way.hi[g.thin] : way.lo[g.thin]) += side * run;
        state.ways.pushBack(way);
        leaveInert(e, f.subNull);
        state.stats.bodies++;
        state.stats.lastThrow = dir * speed;
        if (state.watching)
        {
            state.watched.pushBack(NUM_FOR_EDICT(b));
        }
        if (made++ == 0)
        {
            state.stats.lastBody = NUM_FOR_EDICT(b);
        }
    }
    quietField(m, fields().trigger_field, f.subNull);
    quietField(m, fields().ad_trigger_field, f.subNull);
    (why == Why::Frame ? state.stats.fell : state.stats.blown)++;
    state.stats.lastMaster = master;
    Con_DPrintf("geomoddoors: door %d off its hinges (%s): %d bodies\n",
                master,
                why == Why::Frame   ? "its frame carved away"
                : why == Why::Blast ? "a blast"
                                    : "a command",
                made);
    return made > 0;
}

void blast(edict_t* inflictor, const glm::vec3& origin, float damage)
{
    if (!vr_geomod_doors.value || vr_geomod_door_damage.value <= 0.f || !sv.active || !sv.worldmodel || damage <= 0.f)
    {
        return;
    }
    const progs::ServerVm vm;
    syncMap();
    za::Vector<Group>& gs = state.scratch;
    groups(gs);
    for (const Group& g : gs)
    {
        if (g.stay != Stay::No || queued(g.master))
        {
            continue;
        }
        for (int i = 0; i < g.count; i++)
        {
            edict_t*        e      = EDICT_NUM(g.pieces[i]);
            const glm::vec3 lo     = geom::vec(e->v.origin) + geom::vec(e->v.mins);
            const glm::vec3 hi     = geom::vec(e->v.origin) + geom::vec(e->v.maxs);
            const glm::vec3 at     = glm::clamp(origin, lo, hi);
            const float     points = damage - 0.5f * glm::distance(origin, at);
            if (points <= 0.f)
            {
                continue;
            }
            // Seen from the blast: a line to just inside its nearest point meets it (or nothing), not a wall.
            const glm::vec3 c = (lo + hi) * 0.5f;
            const glm::vec3 inside = at + (glm::distance(c, at) > 1e-3f ? glm::normalize(c - at) * 2.f : glm::vec3{0.f});
            const trace_t tr = worldtrace::serverLine(origin, inside, inflictor);
            if (tr.fraction < 1.f && !(tr.ent && inGroup(g, tr.ent)))
            {
                continue;
            }
            float& sum = hurtOf(g.pieces[i]);
            sum += points;
            const float need = threshold(e);
            if (sum >= need)
            {
                edict_t* by = PROG_TO_EDICT(inflictor->v.owner);
                state.pending.pushBack(
                    Pending{g.master, origin, sum / za::max(need, 1.f), Why::Blast, by != qcvm->edicts ? NUM_FOR_EDICT(by) : 0});
                Con_DPrintf("geomoddoors: door %d took %.0f of %.0f: comes off\n", g.pieces[i], sum, need);
                break;
            }
        }
    }
}

void serverFrame()
{
    if (!sv.active || !sv.worldmodel)
    {
        state.pending.clear();
        return;
    }
    if (!vr_geomod_doors.value && state.pending.empty())
    {
        return;
    }
    const progs::ServerVm vm;
    syncMap();
    if (vr_geomod_doors.value && geomod::enabled())
    {
        frameCheck();
    }
    while (!state.pending.empty())
    {
        const Pending p = state.pending[0];
        state.pending.erase(state.pending.begin());
        edict_t* by = p.activator > 0 && p.activator < qcvm->num_edicts ? EDICT_NUM(p.activator) : nullptr;
        (void)detach(p.master, p.from, p.strength, p.why, by && !by->free ? by : nullptr);
    }
    za::SizeT kept = 0;
    for (za::SizeT i = 0; i < state.ways.size(); i++)
    {
        if (static_cast<float>(qcvm->time) - state.ways[i].made <= wayOutTime)
        {
            state.ways[kept++] = state.ways[i];
        }
    }
    state.ways.resize(kept);
    if (!state.watched.empty())
    {
        bool resting = true;
        for (const int num : state.watched)
        {
            const edict_t* b = num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
            resting          = resting && (!b || b->free || (static_cast<int>(b->v.flags) & FL_ONGROUND) != 0);
        }
        if (resting)
        {
            Con_Printf("geomoddoors: bodies at rest (%d)\n", static_cast<int>(state.watched.size()));
            state.watched.clear();
        }
    }
}

void watch(bool on)
{
    state.watching = on;
    state.watched.clear();
}

bool isBody(const edict_t* ent)
{
    return ent && !strcmp(PR_GetString(ent->v.classname), bodyClass);
}

bool wayOut(int num, glm::vec3& lo, glm::vec3& hi)
{
    for (const WayOut& w : state.ways)
    {
        if (w.body == num && static_cast<float>(qcvm->time) - w.made <= wayOutTime)
        {
            lo = w.lo;
            hi = w.hi;
            return true;
        }
    }
    return false;
}

float bodyDensity()
{
    return za::max(static_cast<float>(vr_geomod_door_density.value), 1.f);
}

const Stats& stats()
{
    return state.stats;
}

namespace
{

// vr_geomoddoors [list | blow [master] | frame]: the doors and why each stays; one blown off (the one ahead of you, or
// by its master's number); the frame each has left.
QVR_DEBUG_CMD void doors_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_geomoddoors: a game you host\n");
        return;
    }
    const progs::ServerVm vm;
    syncMap();
    const char*       what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "list";
    za::Vector<Group> gs;
    groups(gs);
    if (!strcmp(what, "blow"))
    {
        edict_t* pl     = progs::localPlayer();
        int      master = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        if (!master && pl)
        {
            // the group nearest the point 64 units ahead of the player's eyes
            vec3_t fwd, right, up;
            AngleVectors(pl->v.v_angle, fwd, right, up);
            const glm::vec3 eye  = geom::vec(pl->v.origin) + geom::vec(pl->v.view_ofs);
            const glm::vec3 at   = eye + geom::vec(fwd) * 64.f;
            float           best = 1e9f;
            for (const Group& g : gs)
            {
                const float d = glm::distance(glm::clamp(at, g.lo, g.hi), at);
                if (d < best)
                {
                    best   = d;
                    master = g.master;
                }
            }
        }
        const glm::vec3 from = pl ? geom::vec(pl->v.origin) : glm::vec3{0.f};
        const bool      ok   = detach(master, from, 1.f, Why::Command, pl);
        Con_Printf("geomoddoors: blow %d: %s\n", master, ok ? "off its hinges" : "stays (no such door, or it can't come off)");
        return;
    }
    for (const Group& g : gs)
    {
        int         samples = 0;
        const float gone    = frameGone(g, &samples);
        Con_Printf(
            "geomoddoors: door %d (%d pieces, %s, target \"%s\" name \"%s\") %.0f %.0f %.0f .. %.0f %.0f %.0f thin %c: "
            "%s; frame %d points, %.0f%% gone; blocked past lo %.0f%%, past hi %.0f%% (8 off)\n",
            g.master,
            g.count,
            PR_GetString(EDICT_NUM(g.master)->v.model),
            PR_GetString(EDICT_NUM(g.master)->v.target),
            PR_GetString(EDICT_NUM(g.master)->v.targetname),
            g.lo.x,
            g.lo.y,
            g.lo.z,
            g.hi.x,
            g.hi.y,
            g.hi.z,
            g.thin == 0 ? 'x' : 'y',
            stayName(g.stay),
            samples,
            gone * 100.f,
            blocked(g, -1.f, 8.f) * 100.f,
            blocked(g, 1.f, 8.f) * 100.f);
    }
    const Stats& s = state.stats;
    Con_Printf("geomoddoors: %d groups standing; off: %d blown, %d fell, %d fired, %d bodies\n",
               static_cast<int>(gs.size()),
               s.blown,
               s.fell,
               s.fired,
               s.bodies);
}

// vr_geomod_doors_cl <model>: this client's entities drawing brush model <model> ("*5") in the last message: where
// (the multiplayer test's: a remote client sees the door's body move and the door itself gone).
QVR_DEBUG_CMD void doorsClient_f()
{
    if (Cmd_Argc() < 2 || cls.state != ca_connected || !cl_entities)
    {
        Con_Printf("vr_geomod_doors_cl <model>: connected\n");
        return;
    }
    const char* name  = Cmd_Argv(1);
    int         drawn = 0;
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (!e.model || e.msgtime != cl.mtime[0] || strcmp(e.model->name, name) != 0)
        {
            continue;
        }
        drawn++;
        Con_Printf("geomoddoors_cl: %s on entity %d at %.1f %.1f %.1f angles %.1f %.1f %.1f\n",
                   name,
                   i,
                   e.origin[0],
                   e.origin[1],
                   e.origin[2],
                   e.angles[0],
                   e.angles[1],
                   e.angles[2]);
    }
    Con_Printf("geomoddoors_cl: %s drawn by %d entities\n", name, drawn);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomoddoors", doors_f);
    Cmd_AddCommand("vr_geomod_doors_cl", doorsClient_f);
}

} // namespace qvr::geomoddoors
