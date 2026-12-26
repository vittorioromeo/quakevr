// vr_findradius.cpp -- QuakeC's findradius(): the edicts whose middles (origin + (mins + maxs) / 2) lie within a
// radius, not SOLID_NOT, listed in edict order (the last edict first: RadiusList). Quake walks every edict for it; an
// edict is ~15 KB of fields on a big AD map, so each is a page of its own, and 2259 of them cost ~10 us a call, ~230
// calls a frame in AD's fights (armed humanoids: three each a frame). Here, on a map with many edicts, the area grid
// finds them instead: docs/vr-port/archive/ROUND24.md, "findradius through the area grid".
//
// Exact, by construction: the grid (world.c's nodes, each keeping its edicts' boxes as they were linked) holds every
// edict that is not SOLID_NOT and has been linked since its origin, size and solid last changed, in a box holding its
// middle. Every other edict is "dirty", listed, and tested by itself at each search:
// - QuakeC's stores of .origin, .mins, .maxs (any component) and .solid: the edict index's field watch
//   (vr_edictindex.cpp: QCPP_ADDRESS, then the QCPP_STOREP or QCPP_STOREPV after the write) marks the edict (markDirty);
// - the engine's: an edict unlinked (SV_UnlinkEdict), freed, taken, cleared or parsed (VR_EdictIndex_Touch), a .solid
//   set back in C (sv_phys.c's pusher, vr_propthink.cpp): VR_FindRadius_Dirty;
// - SV_LinkEdict makes it clean again (VR_FindRadius_Linked), unless its middle is outside its box (NaN, mins > maxs);
// - SV_ClearWorld (a map, a load): every edict dirty until it is linked.
// A search: the dirty list (dropping the clean, the free and the SOLID_NOT: an edict made solid again is marked), then
// the grid's candidates in a box round the sphere that are not dirty; each tested exactly as the walk tests it, then
// sorted into edict order: the walk's list.
// Small maps walk (gridMinEdicts): there the walk is as quick.

#include "vr_findradius.hpp"
#include "q_types.h"
#include "sys.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "pr_bicore.h"
#include "server.h"
#include "console.h"
#include "Zancle/Base/IsFiniteBits.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_engine_server.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "vr_mem.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_api_progs.h"

#include <stddef.h>

#if defined(_MSC_VER) && !defined(__clang__)
    #include <intrin.h>
#elif !defined(__x86_64__) && !defined(__i386__) && !defined(__aarch64__)
    #include <time.h>
#endif

using namespace qvr;

namespace
{

// The stats' clock, read twice in every findradius: the TSC on x86; AArch64's virtual counter (the Quest: a register
// read, not clock_gettime's call each time); elsewhere the monotonic clock in nanoseconds. stats_f converts ticks by
// the wall clock either way.
unsigned long long ticks()
{
#if defined(_MSC_VER) && !defined(__clang__)
    return __rdtsc();
#elif defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_rdtsc(); // (__rdtsc's builtin: no <intrin.h> / <x86intrin.h>, ~280 ms to parse; bs3headers)
#elif defined(__aarch64__)
    unsigned long long v;
    __asm__ volatile("mrs %0, cntvct_el0" : "=r"(v));
    return v;
#else
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<unsigned long long>(ts.tv_sec) * 1000000000ull + static_cast<unsigned long long>(ts.tv_nsec);
#endif
}

constexpr unsigned char stateDirty  = 1;      // tested by itself (not in the grid as it is now)
constexpr unsigned char stateListed = 2;      // in Tracking::listed
constexpr float         walkRadius  = 4096.f; // a radius past this walks (the grid would hand back most of a map)
constexpr int gridMinEdicts = 100; // edicts in use from which the grid searches (quicker on every map measured, 135
                                   // edicts and up; below 100 a walk is cheap anyway)
constexpr float solidNot = static_cast<float>(SOLID_NOT); // (.solid compared as a float, as Quake's C does)

// Which server edicts are dirty (the main thread). Kept across map changes: SV_ClearWorld starts it afresh; released
// (by the memory reports' tools), it starts afresh too (every edict dirty: still exact).
struct Tracking
{
    za::Vector<unsigned char> state;  // [max_edicts] stateDirty | stateListed
    za::Vector<int>           listed; // the edicts with stateListed (a dirty one is always listed), in no order
    auto                      members()
    {
        return mem::list(state, listed);
    }
};
mem::Cache<Tracking> findradiusTracking{"findradius", mem::Never};

// One search's lists (the main thread).
struct Lists
{
    za::Vector<edict_t*> candidates; // the grid's
    za::Vector<edict_t*> found;      // the edicts the search found, in edict order
    // What every search still being read found (RadiusList: each reads its own part, the newest on top; a search made
    // while another's list is read is above it and gone before that one goes on), as the VM's edict offsets.
    za::Vector<int> stack;
    int             shared{0}; // the walks of QuakeC's own chain under way (SharedChain): searches link .chain too
    auto            members()
    {
        return mem::list(candidates, found, stack, shared);
    }
};
mem::Scratch<Lists> lists{"findradius"};

// Since the last vr_findradius_stats (the main thread).
struct Stats
{
    long long          calls{0}, gridCalls{0}, searches{0}, frames{0}, listed{0}, candidates{0}, hits{0};
    unsigned long long cycles{0}, cycles0{0};
    double             seconds0{0.}, lastTime{-1.};
};
Stats stats;

[[nodiscard]] edict_t* findradiusEdictAt(int e)
{
    return reinterpret_cast<edict_t*>(
        reinterpret_cast<byte*>(sv.qcvm.edicts) + static_cast<za::SizeT>(e) * sv.qcvm.edict_size);
}

// The server edict's number, or -1 (another VM's, or none).
[[nodiscard]] int serverEdictNumber(const edict_t* ed)
{
    if (!sv.qcvm.edicts || !ed)
    {
        return -1;
    }
    const byte* p    = reinterpret_cast<const byte*>(ed);
    const byte* base = reinterpret_cast<const byte*>(sv.qcvm.edicts);
    if (p < base || p >= base + static_cast<za::SizeT>(sv.qcvm.max_edicts) * sv.qcvm.edict_size)
    {
        return -1;
    }
    return static_cast<int>((p - base) / sv.qcvm.edict_size);
}

// Every edict dirty (and listed): nothing is known to be in the grid as it is.
void resetAll(Tracking& t)
{
    const int n = sv.qcvm.max_edicts;
    t.state.assign(static_cast<za::SizeT>(n), static_cast<unsigned char>(stateDirty | stateListed));
    t.state[0] = 0; // (the world: never chained)
    t.listed.clear();
    t.listed.reserve(static_cast<za::SizeT>(n));
    for (int e = 1; e < n; e++)
    {
        t.listed.pushBack(e);
    }
}

// The tracking, sized for the server's edicts; nullptr when there are none.
[[nodiscard]] Tracking* ready()
{
    if (!sv.qcvm.edicts || sv.qcvm.max_edicts <= 0)
    {
        return nullptr;
    }
    Tracking& t = findradiusTracking;
    if (static_cast<int>(t.state.size()) != sv.qcvm.max_edicts)
    {
        resetAll(t);
    }
    return &t;
}

void dirty(Tracking& t, int e)
{
    unsigned char& s = t.state[static_cast<za::SizeT>(e)];
    if (!(s & stateListed))
    {
        t.listed.pushBack(e);
    }
    s = stateDirty | stateListed;
}

// The movers (QC movernear, agent aglod): every edict linked, or its origin, size or solid stored, in this server frame
// or the last while it was moving (velocity not zero; never a player, a monster or a pusher: findradiusmoving's
// movers), each listed once a frame. Whatever moves is linked by its physics each frame it moves (SV_PushEntity, the
// noclip step), so this frame's list and the last's hold every mover findradiusmoving could find, read where it is now;
// one made this frame that has not moved yet stands where it was made (a shot at its shooter's gun) and is listed from
// its first move.
struct Movers
{
    za::Vector<int>    now, last; // this frame's, the last's
    za::Vector<double> at;        // [max_edicts] the server time it was listed this frame (-1: not this frame)
    auto               members()
    {
        return mem::list(now, last, at);
    }
};
mem::Cache<Movers> movers{"findradius movers", mem::Never}; // seat-shared: the server's movers (one server)
double             moversFrame = -1.;                       // seat-shared: the server's; Movers::now's server time
int moversTurns = 0; // seat-shared: the server's; frames turned since the lists began (under 2: the last's not whole)

// The movers' lists for the server's frame now (a new frame: this one's becomes the last's).
[[nodiscard]] Movers* moversNow()
{
    if (!sv.qcvm.edicts || sv.qcvm.max_edicts <= 0)
    {
        return nullptr;
    }
    Movers& m = movers;
    if (static_cast<int>(m.at.size()) != sv.qcvm.max_edicts)
    {
        m.at.assign(static_cast<za::SizeT>(sv.qcvm.max_edicts), -1.);
        m.now.clear();
        m.last.clear();
        moversFrame = sv.qcvm.time;
        moversTurns = 0;
    }
    if (moversFrame != sv.qcvm.time)
    {
        m.last.clear();
        for (int e : m.now)
        {
            m.last.pushBack(e);
        }
        m.now.clear();
        moversFrame = sv.qcvm.time;
        moversTurns = za::min(moversTurns + 1, 2);
    }
    return &m;
}

void moverNote(int e, const edict_t* ent)
{
    if (e <= 0 || ent->free || DotProduct(ent->v.velocity, ent->v.velocity) <= 0.f ||
        ((int)ent->v.flags & (FL_CLIENT | FL_MONSTER)) ||
        static_cast<int>(ent->v.movetype) == static_cast<int>(MOVETYPE_PUSH))
    {
        return;
    }
    Movers* m = moversNow();
    if (!m || e >= static_cast<int>(m->at.size()) || m->at[static_cast<za::SizeT>(e)] == sv.qcvm.time)
    {
        return;
    }
    m->at[static_cast<za::SizeT>(e)] = sv.qcvm.time;
    m->now.pushBack(e);
}

// What findradiusmoving can find (its `wanted` with any speed): in use, moving (velocity not 0), never a player, a
// monster or a pusher.
[[nodiscard]] inline bool isMover(const edict_t* ent)
{
    if (ent->free)
    {
        return false;
    }
    const float v2 = DotProduct(ent->v.velocity, ent->v.velocity);
    return !(v2 <= 0.f) && !((int)ent->v.flags & (FL_CLIENT | FL_MONSTER)) &&
           static_cast<int>(ent->v.movetype) != static_cast<int>(MOVETYPE_PUSH);
}

// The possible movers (questopt5-19): every edict findradiusmoving could find is listed, so its search reads only the
// listed ones instead of the grid's every candidate near it (on AD's maps ~50 standing monsters and props a scan, each
// a page of its own). Exact, by construction: an edict becomes a mover only by a change to its .velocity, .flags or
// .movetype, or by being taken or cleared, and each such change lists it:
// - QuakeC's stores of .velocity (each component), .flags and .movetype: the edict index's field watch (moverStored);
// - the engine's: an edict taken, cleared or parsed (VR_EdictIndex_Touch: VR_FindRadius_Dirty), linked while a mover
//   (SV_LinkEdict), and every C store that can make a velocity not 0 or clear FL_CLIENT/FL_MONSTER
//   (VR_FindRadius_MayMove: sv_phys.c's gravity, Box3D's bodies, the throws, the tools);
// - a reset (a map, a load, the edicts' count changed): every edict in use read again at the next search.
// A search drops the listed ones that are no movers now (a change lists them again). vr_findradius_movercheck 1: each
// search and proximity test checked against a full walk.
// Each listed edict's box as it was last linked is kept beside the list (nearboxes): a clean edict's middle is in it
// (what the grid stands on, above), so one whose box is outside the sphere's is passed over without its edict being
// read (ad_tears, every monster awake: 500 searches a tick of 540 listed edicts, each two or three cache misses). A
// dirty one's box is everything: tested by itself. The first search of a server frame reads them all.
struct MoverBox
{
    float lo[3], hi[3];
};
struct MayMove
{
    za::Vector<int> slot; // [max_edicts] its place in `list` + 1 (0: not listed); empty: every edict to be read again
    za::Vector<int> list; // in no order
    za::Vector<MoverBox> box;          // [list] its linked box; `everywhere` while it is dirty
    double               sweptAt{-1.}; // the server time every listed edict was last read
    auto                 members()
    {
        return mem::list(slot, list, box, sweptAt);
    }
};
constexpr float     moverFar = 3e38f;
constexpr MoverBox  everywhere{{-moverFar, -moverFar, -moverFar}, {moverFar, moverFar, moverFar}};
mem::Cache<MayMove> mayMove{"findradius movers listed", mem::Never}; // seat-shared: the server's (one server)
bool                moverCheck = false; // seat-shared: the server's check (vr_findradius_movercheck)
long long           moverDiffs = 0; // seat-shared: the server's (its differences since the last vr_findradius_stats)

// Whether the list is the server's edicts' (not: every edict to be read again).
[[nodiscard]] bool mayMoveKnown(const MayMove& m)
{
    return static_cast<int>(m.slot.size()) == sv.qcvm.max_edicts;
}

void mayMoveAdd(int e)
{
    MayMove& m = mayMove;
    if (e <= 0 || !mayMoveKnown(m) || m.slot[static_cast<za::SizeT>(e)])
    {
        return; // (none, every edict to be read again, or listed)
    }
    m.list.pushBack(e);
    m.box.pushBack(everywhere);
    m.slot[static_cast<za::SizeT>(e)] = static_cast<int>(m.list.size());
}

// A listed edict's box: `everywhere` as it is marked dirty, its linked one as it is made clean.
void mayMoveBox(int e, const MoverBox& box)
{
    MayMove& m = mayMove;
    if (mayMoveKnown(m) && m.slot[static_cast<za::SizeT>(e)])
    {
        m.box[static_cast<za::SizeT>(m.slot[static_cast<za::SizeT>(e)] - 1)] = box;
    }
}

// The edict marked dirty (Tracking), its box with it.
void dirtied(Tracking& t, int e)
{
    dirty(t, e);
    mayMoveBox(e, everywhere);
}

[[nodiscard]] MoverBox linkedBox(const edict_t* ent)
{
    return {{ent->v.absmin[0], ent->v.absmin[1], ent->v.absmin[2]}, {ent->v.absmax[0], ent->v.absmax[1], ent->v.absmax[2]}};
}

// Whether the edict's middle (the walk's, in its precision) is in its abs box.
[[nodiscard]] bool middleInBox(const edict_t* ent)
{
    for (int k = 0; k < 3; k++)
    {
        const double middle = ent->v.origin[k] + (ent->v.mins[k] + ent->v.maxs[k]) * 0.5;
        if (!(middle >= ent->v.absmin[k] && middle <= ent->v.absmax[k]))
        {
            return false;
        }
    }
    return true;
}

// The box round a sphere, with room for the roundings: a middle within it passes the box (its linked box holds it).
[[nodiscard]] MoverBox sphereBox(const float* org, float r)
{
    MoverBox b;
    for (int k = 0; k < 3; k++)
    {
        const float margin = 1.f + 1e-5f * (ZA_MATH_FABSF(org[k]) + r);
        b.lo[k]            = org[k] - r - margin;
        b.hi[k]            = org[k] + r + margin;
    }
    return b;
}

// Whether two boxes are apart (one that is not a number: no).
[[nodiscard]] inline bool apart(const MoverBox& a, const MoverBox& b)
{
    return (a.lo[0] > b.hi[0]) | (a.hi[0] < b.lo[0]) | (a.lo[1] > b.hi[1]) | (a.hi[1] < b.lo[1]) | (a.lo[2] > b.hi[2]) |
           (a.hi[2] < b.lo[2]);
}

// The list, every edict read again if it must be; nullptr without the server's edicts.
[[nodiscard]] MayMove* mayMoveReady()
{
    if (!sv.qcvm.edicts || sv.qcvm.max_edicts <= 0)
    {
        return nullptr;
    }
    MayMove& m = mayMove;
    if (!mayMoveKnown(m))
    {
        m.slot.assign(static_cast<za::SizeT>(sv.qcvm.max_edicts), 0);
        m.list.clear();
        m.box.clear();
        m.sweptAt = -1.;
        for (int e = 1; e < sv.qcvm.num_edicts; e++)
        {
            if (isMover(findradiusEdictAt(e)))
            {
                mayMoveAdd(e);
            }
        }
    }
    return &m;
}

// The walk's test of one edict (Quake's PF_findradius, as it was: the same expressions, so the same roundings).
[[nodiscard]] inline bool inRadius(const edict_t* ent, const float* org, float rad)
{
    float d, lensq;
    if (ent->free)
    {
        return false;
    }
    if (ent->v.solid == solidNot)
    {
        return false;
    }
    d     = org[0] - (ent->v.origin[0] + (ent->v.mins[0] + ent->v.maxs[0]) * 0.5);
    lensq = d * d;
    if (lensq > rad)
    {
        return false;
    }
    d = org[1] - (ent->v.origin[1] + (ent->v.mins[1] + ent->v.maxs[1]) * 0.5);
    lensq += d * d;
    if (lensq > rad)
    {
        return false;
    }
    d = org[2] - (ent->v.origin[2] + (ent->v.mins[2] + ent->v.maxs[2]) * 0.5);
    lensq += d * d;
    return !(lensq > rad);
}

// VR_FoundList_Moving's speed for the search under way (-1: every entity found; the server's frame, one call).
float moverSpeed = -1.f;

// What the search keeps: in the radius and, for VR_FoundList_Moving, moving at moverSpeed or more, never a player, a
// monster or a pusher. The mover test runs in the search, before the grid's sort (qcpu, 2026-11-23: the armed
// humanoids' scans found ~50 a call on the firing range, nearly all standing monsters and props, each sorted only to be
// dropped); the same entities in the same order as testing them after.
[[nodiscard]] inline bool wanted(const edict_t* ent, const float* org, float rad)
{
    if (moverSpeed >= 0.f && !ent->free)
    {
        const float v2 = DotProduct(ent->v.velocity, ent->v.velocity);
        if (((int)ent->v.flags & (FL_CLIENT | FL_MONSTER)) ||
            static_cast<int>(ent->v.movetype) == static_cast<int>(MOVETYPE_PUSH) || v2 <= 0.f ||
            v2 < moverSpeed * moverSpeed)
        {
            return false;
        }
    }
    return inRadius(ent, org, rad);
}

constexpr int walkAhead = 8; // edicts prefetched ahead of the walk

// Quake's walk: every edict, in order.
void walk(const float* org, float rad, za::Vector<edict_t*>& out)
{
    out.clear();
    edict_t* ent = NEXT_EDICT(qcvm->edicts);
    for (int i = 1; i < qcvm->num_edicts; i++, ent = NEXT_EDICT(ent))
    {
        // The edicts are kilobytes apart, beyond the hardware prefetchers' reach (a page): the lines this walk reads
        // asked for walkAhead edicts ahead (archive/ROUND24.md, "Tracy session 11-07").
        if (i + walkAhead < qcvm->num_edicts)
        {
            const byte* ahead = reinterpret_cast<const byte*>(ent) + walkAhead * qcvm->edict_size;
            __builtin_prefetch(ahead);
            __builtin_prefetch(ahead + offsetof(edict_t, v.solid));
            __builtin_prefetch(ahead + offsetof(edict_t, v.origin));
            __builtin_prefetch(ahead + offsetof(edict_t, v.mins));
            __builtin_prefetch(ahead + offsetof(edict_t, v.maxs) + sizeof(ent->v.maxs) - 1);
        }
        if (wanted(ent, org, rad))
        {
            out.pushBack(ent);
        }
    }
}

// The grid's search: the dirty edicts, then the grid's clean ones near the sphere; sorted into edict order.
void gridSearch(Tracking& t, const float* org, float rad, za::Vector<edict_t*>& out)
{
    out.clear();
    stats.searches++;
    const int        numEdicts = sv.qcvm.num_edicts;
    za::Vector<int>& listed    = t.listed;
    za::SizeT        kept      = 0;
    for (za::SizeT i = 0; i < listed.size(); i++)
    {
        const int      e = listed[i];
        unsigned char& s = t.state[static_cast<za::SizeT>(e)];
        if (!(s & stateDirty))
        {
            s = 0; // (linked since)
            continue;
        }
        if (e >= numEdicts)
        {
            s = 0; // (not in use: taken again through ED_Alloc, which marks it)
            continue;
        }
        const edict_t* ent = findradiusEdictAt(e);
        if (ent->free || ent->v.solid == solidNot)
        {
            s = 0; // (skipped as it is; made solid again, or taken again, it is marked)
            continue;
        }
        listed[kept++] = e;
        if (wanted(ent, org, rad))
        {
            out.pushBack(findradiusEdictAt(e));
        }
    }
    stats.listed += static_cast<long long>(kept);
    listed.resize(kept);

    const MoverBox        sphere     = sphereBox(org, ZA_MATH_SQRTF(rad));
    za::Vector<edict_t*>& candidates = lists.candidates;
    candidates.resize(static_cast<za::SizeT>(numEdicts));
    int count = 0;
    SV_AreaRadiusCandidates(sphere.lo, sphere.hi, candidates.data(), &count, numEdicts);
    stats.candidates += count;
    const byte* base = reinterpret_cast<const byte*>(sv.qcvm.edicts);
    for (int i = 0; i < count; i++)
    {
        edict_t*  ent = candidates[static_cast<za::SizeT>(i)];
        const int e   = static_cast<int>((reinterpret_cast<const byte*>(ent) - base) / sv.qcvm.edict_size);
        if (t.state[static_cast<za::SizeT>(e)] & stateDirty)
        {
            continue; // (tested above)
        }
        if (wanted(ent, org, rad))
        {
            out.pushBack(ent);
        }
    }
    if (out.size() > 1)
    {
        za::quickSort(out.data(), out.data() + out.size()); // edict order (the edicts are one array)
    }
}

// findradiusmoving's search through the possible movers (MayMove): the listed ones it wants, sorted into edict order;
// those no longer movers dropped.
void moverSearch(const Tracking& t, MayMove& m, const float* org, float rad, za::Vector<edict_t*>& out)
{
    out.clear();
    const int      numEdicts = sv.qcvm.num_edicts;
    const MoverBox sphere    = sphereBox(org, ZA_MATH_SQRTF(rad));
    const double   now       = sv.qcvm.time;
    const bool     sweep     = m.sweptAt != now;
    m.sweptAt                = now;
    za::SizeT kept           = 0;
    for (za::SizeT i = 0; i < m.list.size(); i++)
    {
        const int e = m.list[i];
        if (sweep || !apart(m.box[i], sphere))
        {
            edict_t* ent = findradiusEdictAt(e);
            if (e >= numEdicts || !isMover(ent))
            {
                m.slot[static_cast<za::SizeT>(e)] = 0; // (taken again, or made a mover: listed then)
                continue;
            }
            if (sweep)
            {
                const bool clean = !(t.state[static_cast<za::SizeT>(e)] & stateDirty) && middleInBox(ent);
                m.box[i]         = clean ? linkedBox(ent) : everywhere; // (listed without being linked since: a store)
            }
            if (wanted(ent, org, rad))
            {
                out.pushBack(ent);
            }
        }
        if (kept != i)
        {
            m.list[kept]                      = e;
            m.box[kept]                       = m.box[i];
            m.slot[static_cast<za::SizeT>(e)] = static_cast<int>(kept) + 1;
        }
        kept++;
    }
    m.list.resize(kept);
    m.box.resize(kept);
    if (out.size() > 1)
    {
        za::quickSort(out.data(), out.data() + out.size());
    }
}

[[nodiscard]] bool finite3(const float* v)
{
    return ZA_ISFINITE_BITS(v[0]) && ZA_ISFINITE_BITS(v[1]) && ZA_ISFINITE_BITS(v[2]);
}

// vr_findradius_stats: since the last time (then zeroed).
void stats_f()
{
    const double             seconds    = Sys_DoubleTime() - stats.seconds0;
    const unsigned long long cycles     = ticks() - stats.cycles0;
    const double             nsPerCycle = stats.cycles0 && cycles ? seconds * 1e9 / static_cast<double>(cycles) : 0.;
    const double             frames     = stats.frames > 0 ? static_cast<double>(stats.frames) : 1.;
    const double             calls      = stats.calls > 0 ? static_cast<double>(stats.calls) : 1.;
    const double             grids      = stats.searches > 0 ? static_cast<double>(stats.searches) : 1.;
    // (short lines: the console wraps at its width)
    Con_Printf("findradius: %lld frames, %.1f calls/frame, %lld by grid, %.3f ms/frame, %.2f us/call\n",
               stats.frames,
               static_cast<double>(stats.calls) / frames,
               stats.gridCalls,
               static_cast<double>(stats.cycles) * nsPerCycle / 1e6 / frames,
               static_cast<double>(stats.cycles) * nsPerCycle / 1e3 / calls);
    Con_Printf("findradius grid: %.1f dirty, %.1f candidates a search; %.1f found a call; %d edicts\n",
               static_cast<double>(stats.listed) / grids,
               static_cast<double>(stats.candidates) / grids,
               static_cast<double>(stats.hits) / calls,
               sv.qcvm.edicts ? sv.qcvm.num_edicts : 0);
    if (moverCheck)
    {
        Con_Printf("findradius movers: %lld differences from the walk (%d listed)\n",
                   moverDiffs,
                   static_cast<int>(static_cast<MayMove&>(mayMove).list.size()));
    }
    moverDiffs     = 0;
    stats          = Stats{};
    stats.cycles0  = ticks();
    stats.seconds0 = Sys_DoubleTime();
}

// The search: lists.found, in edict order.
void search(const float* org, float rad)
{
    rad *= rad;
    const unsigned long long start = ticks();
    if (!stats.cycles0)
    {
        stats.cycles0  = start;
        stats.seconds0 = Sys_DoubleTime();
    }
    if (qcvm == &sv.qcvm && sv.qcvm.time != stats.lastTime)
    {
        stats.lastTime = sv.qcvm.time;
        stats.frames++;
    }
    stats.calls++;

    Tracking* t = qcvm == &sv.qcvm ? ready() : nullptr;
    // The grid: the server's, a sphere it can search (a number, not most of the map); a big map (or forced).
    const bool gridUsable = t && finite3(org) && rad >= 0.f && rad <= walkRadius * walkRadius;
    const int  mode       = static_cast<int>(vr_findradius_grid.value);
    const bool grid       = gridUsable && (mode == 2 || (mode == 1 && qcvm->num_edicts >= gridMinEdicts));

    za::Vector<edict_t*>& found = lists.found;
    MayMove*              m     = moverSpeed >= 0.f && t ? mayMoveReady() : nullptr;
    if (m)
    {
        moverSearch(*t, *m, org, rad, found);
        if (moverCheck)
        {
            za::Vector<edict_t*>& other = lists.candidates; // (the grid's own scratch: gridSearch's after it is read)
            const auto&           mine  = found;
            walk(org, rad, other);
            bool same = other.size() == mine.size();
            for (za::SizeT i = 0; same && i < mine.size(); i++)
            {
                same = other[i] == mine[i];
            }
            if (!same && ++moverDiffs <= 8)
            {
                const edict_t* odd = other.size() > mine.size() ? other.back() : (mine.empty() ? nullptr : mine.back());
                for (za::SizeT i = 0; i < other.size(); i++)
                {
                    if (i >= mine.size() || other[i] != mine[i])
                    {
                        odd = other[i];
                        break;
                    }
                }
                Con_Printf("findradius movers: %d found, the walk %d (edict %d %s)\n",
                           static_cast<int>(mine.size()),
                           static_cast<int>(other.size()),
                           odd ? NUM_FOR_EDICT(const_cast<edict_t*>(odd)) : -1,
                           odd ? PR_GetString(odd->v.classname) : "-");
            }
        }
    }
    else if (grid)
    {
        stats.gridCalls++;
        gridSearch(*t, org, rad, found);
    }
    else
    {
        walk(org, rad, found);
    }

    moverSpeed = -1.f;
    stats.hits += static_cast<long long>(found.size());
    stats.cycles += ticks() - start;
}

} // namespace

int qvr::findradius::pushList(edict_t* const* found, za::SizeT count)
{
    const int begin = static_cast<int>(lists.stack.size());
    for (za::SizeT i = 0; i < count; i++)
    {
        lists.stack.pushBack(EDICT_TO_PROG(found[i]));
    }
    if (lists.shared > 0)
    {
        edict_t* chain = qcvm->edicts;
        for (za::SizeT i = 0; i < count; i++)
        {
            found[i]->v.chain = EDICT_TO_PROG(chain);
            chain             = found[i];
        }
    }
    return begin;
}

extern "C" int VR_FoundList_Near(const float* org, float rad)
{
    search(org, rad);
    return findradius::pushList(lists.found.data(), lists.found.size());
}

// The same entities in the same order with only those moving at `minSpeed` units/s or more (any speed for 0), never a
// player, a monster or a pusher: what flies (shots, thrown things, gibs). The armed grunts' scans for what comes at
// their weapons (VR_AGS_Projectiles, VR_AG_WeaponStruck): their loops see nothing on a quiet frame.
extern "C" int VR_FoundList_Moving(const float* org, float rad, float minSpeed)
{
    moverSpeed = za::max(0.f, minSpeed);
    return VR_FoundList_Near(org, rad);
}

extern "C" int VR_FoundList_End()
{
    return static_cast<int>(lists.stack.size());
}

extern "C" int VR_FoundList_At(int i)
{
    return lists.stack[static_cast<za::SizeT>(i)];
}

extern "C" void VR_FoundList_Drop(int begin)
{
    lists.stack.resize(static_cast<za::SizeT>(begin));
}

extern "C" void VR_FoundList_Share(int by)
{
    lists.shared += by;
}

extern "C" int VR_FindRadius_AnyMoving(const float* org, float rad, float minSpeed)
{
    moverSpeed = za::max(0.f, minSpeed);
    search(org, rad);
    return !lists.found.empty();
}

// QC movernear: whether findradiusmoving(org, rad, 0) could find anything, from the movers' lists alone (the same test
// on each listed edict, no search): false only when none of this frame's or the last's movers is within `rad` now.
// True whenever the lists can't tell (just begun, a map loading). The armed humanoids' think LOD (QC VR_AG_ThinkLod):
// a far, unseen one's weapon scans skipped on a frame only when nothing moves near it.
extern "C" int VR_FindRadius_MoverNear(const float* org, float rad)
{
    Movers* m = moversNow();
    if (!m || moversTurns < 2 || qcvm != &sv.qcvm)
    {
        return 1;
    }
    const int      count           = sv.qcvm.num_edicts;
    const float    r2              = rad * rad;
    const MoverBox sphere          = sphereBox(org, ZA_MATH_FABSF(rad));
    const MayMove& listed          = mayMove;
    const bool     boxes           = mayMoveKnown(listed);
    moverSpeed                     = 0.f;
    bool                   near    = false;
    const za::Vector<int>* both[2] = {&m->now, &m->last};
    for (const za::Vector<int>* list : both)
    {
        for (int e : *list)
        {
            const int slot = boxes ? listed.slot[static_cast<za::SizeT>(e)] : 0;
            if (slot && apart(listed.box[static_cast<za::SizeT>(slot - 1)], sphere))
            {
                continue; // (MayMove: its middle is not near, its edict not read)
            }
            if (e < count && wanted(findradiusEdictAt(e), org, r2))
            {
                near = true;
                break;
            }
        }
        if (near)
        {
            break;
        }
    }
    if (moverCheck)
    {
        bool reference = false;
        for (int i = 1; i < count && !reference; ++i)
            reference = wanted(findradiusEdictAt(i), org, r2);
        if (reference != near && ++moverDiffs <= 8)
            Con_Printf("findradius movers: near %d, the walk %d\n", near, reference);
    }
    moverSpeed = -1.f;
    return near ? 1 : 0;
}

extern "C" void VR_FindRadius_Dirty(edict_t* ed)
{
    const int e = serverEdictNumber(ed);
    mayMoveAdd(e); // (taken, cleared, parsed: it may be a mover now)
    Tracking* t = e > 0 ? ready() : nullptr;
    if (t)
    {
        dirtied(*t, e);
    }
}

extern "C" void VR_FindRadius_Linked(edict_t* ed)
{
    const int e = serverEdictNumber(ed);
    Tracking* t = e > 0 ? ready() : nullptr;
    if (!t)
    {
        return;
    }
    moverNote(e, ed);
    if (isMover(ed))
    {
        mayMoveAdd(e);
    }
    mayMoveBox(e, linkedBox(ed));
    unsigned char& s = t->state[static_cast<za::SizeT>(e)];
    if (ed->v.solid != solidNot)
    {
        // In the grid by its abs box: clean only when that box holds its middle.
        if (!middleInBox(ed))
        {
            dirtied(*t, e);
            return;
        }
    }
    s &= static_cast<unsigned char>(~stateDirty); // (still listed: the next search drops it)
}

extern "C" void VR_FindRadius_Reset()
{
    lists.stack.clear(); // (no search is being read here: what a Host_Error's jump left behind)
    lists.shared = 0;
    if (sv.qcvm.edicts && sv.qcvm.max_edicts > 0)
    {
        resetAll(findradiusTracking);
        Movers& m = movers;
        m.at.clear(); // (the movers' lists begin again: movernear can't tell for two frames)
        MayMove& mm = mayMove;
        mm.slot.clear(); // (every edict read again at the next search)
    }
}

extern "C" void VR_FindRadius_MayMove(edict_t* ed)
{
    mayMoveAdd(serverEdictNumber(ed));
}

namespace qvr::findradius
{

void moverStored(int e, bool velocity)
{
    if (e > 0 && e < sv.qcvm.max_edicts && (velocity || isMover(findradiusEdictAt(e))))
    {
        mayMoveAdd(e);
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_findradius_stats", stats_f);
    // vr_findradius_movercheck 0|1: findradiusmoving's every search through the listed movers compared with the walk
    // (the differences in vr_findradius_stats; questopt5-19's exactness check).
    Cmd_AddCommand("vr_findradius_movercheck",
                   []
    {
        moverCheck = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) != 0;
        Con_Printf("vr_findradius_movercheck %d\n", moverCheck ? 1 : 0);
    });
}

void markDirty(int e)
{
    Tracking* t = e > 0 ? ready() : nullptr;
    if (t && e < static_cast<int>(t->state.size()))
    {
        dirtied(*t, e);
        moverNote(e, findradiusEdictAt(e));
    }
}

} // namespace qvr::findradius
