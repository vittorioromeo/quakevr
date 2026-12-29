// vr_geomodwater_test.cpp -- the carved world's floods' self-test (geomodwater: vr_geomod_water.cpp;
// Misc/quakevr/geomodwater_test.sh). vr_geomodwater_test <phase> [kind], each phase ending on
// "geomodwater_<phase>: N passed, M failed" (a waiting phase runs again each frame until its condition):
//   liquids        -- the map's liquid leaves by kind (water, slime, lava), said on the console.
//   blast <kind>   -- a wall under a liquid's surface (kind: water, slime, lava) found, blasted (a real crater,
//                     blastcarve, twice a rocket's) so that its crater crosses the surface.
//   busy [seconds] -- (questbugs) every worker of the job pool kept busy that long (30 s; settle lets them go): the
//                     next flood must come anyway (its working out run on the main thread once none took it).
//   settle         -- once the flood has risen: the crater's carved points below the surface are the liquid's, those
//                     over it empty; the surface's polygons made; the hash kept (loadcheck's).
//   swim           -- the player put in the crater under the surface; swimcheck: he is in it (waterlevel 2 or more,
//                     its watertype).
//   hurt           -- (slime, lava) the player in it without god mode; hurtcheck: his health went down.
//   loadcheck      -- after a save's load: the same flood (its hash), settled, a point under the surface still liquid.
//   dry            -- a wall far from any liquid blasted; drycheck: the floods are as they were (cells, hash).
//   view           -- the player before the crater, looking into it (screenshots).

#include "vr_carve_observations.hpp"
#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "strl_fn.h"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_blastcarve.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_progs.hpp"
#include "vr_physics.hpp"
#include "vr_testkit.hpp"
#include "sys.h"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_trace_server.hpp"
#include "vr_water.hpp"

namespace qvr::geomodwater
{
namespace
{

// (fluidflow, `flowwatch`) what the frames saw: the first frame a stream was on, how far from the breach, whether it
// lands lower on its way, its strength (most, last), the frame every stream had ended and the particles made by then,
// one on again after.
struct FlowWatch
{
    int    start = -1, end = -1, onFrames = 0, made0 = 0, madeEnd = 0;
    double dist = 0.0, most = 0.0, last = 0.0;
    bool   along = false, again = false;
};

struct TestState
{
    FlowWatch  flow;
    int        kind  = CONTENTS_WATER;
    double     level = 0.0;
    glm::dvec3 hit{0.0}, normal{1.0, 0.0, 0.0}; // the wall blasted, its face's normal (out of it)
    glm::dvec3 under{0.0};                      // a carved point under the surface (liquid once settled)
    glm::dvec3 air{0.0};                        // (lip) the map's own air behind the wall, under the surface
    double     behind = 0.0;                    // (lip) how far into the wall that air is
    double     roof   = 0.0;                    // (floor) the liquid's top under the floor (its underside)
    bool       flush  = false;                  // (floor) ... the liquid's surface (nothing under it to flood)
    int        frames = 0;
    int        cells  = 0;
    za::U32    hash   = 0;
    int        boxes  = 0;
    int        builds = 0; // the floods worked out before the blast (settle waits for another)
    float      health = 0.f;
    int        carves = 0, quiet = 0, quietBuilds = 0,
               fallsMost  = 0;   // (geoflood, `carve`/`wet`) carves made; frames with nothing new
    double     probe      = 0.0; // (fluidprop, `poolcheck level ... keep`)
    double     watchFirst = 0.0, watchLo = 0.0, watchHi = 0.0; // (fluidprop, `watch`) the surface seen
    int        reactions = 0, obsidian = 0; // (fluidreact, `look`/`react`) the reactions, obsidian before the blast
    // (questbugs, `busy <seconds>`) every worker of the pool kept busy that long (the Quest's ad_tears after a blast)
    za::Vector<qvr::jobs::Future<void>> busy;
    za::Vector<glm::dvec3>              fallTops; // (`pools`) the waterfalls seen meanwhile: `poolcheck fallat`
};
TestState        ts;              // seat-shared: the self-test's (one server); kept across a save's load (loadcheck)
za::Atomic<bool> busyStop{false}; // seat-shared: `busy`'s workers let go (settle, once the flood came)

[[nodiscard]] qmodel_t* mapModel()
{
    return sv.worldmodel;
}

[[nodiscard]] int compiled(const glm::dvec3& p)
{
    vec3_t    q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    const int c = Mod_PointInLeaf(q, mapModel())->contents;
    return worldtrace::liquidKind(c) ? worldtrace::liquidKind(c) : c;
}

[[nodiscard]] int now(const glm::dvec3& p)
{
    vec3_t q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    return SV_PointContents(q);
}

// (fluidprop) The liquid's top over the column (x, y) between z0 and z1 (z0: none), settled or as shown now.
[[nodiscard]] double surfaceOver(double x, double y, double z0, double z1, bool settled = true)
{
    for (double z = z1 - 0.125; z >= z0; z -= 0.25) // (off the quarter grid: never on a compiled surface's plane)
    {
        const float q[3]{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
        const int   c = settled ? settledContents(q, compiled(glm::dvec3{x, y, z}))
                                : contents(q, compiled(glm::dvec3{x, y, z}));
        if (worldtrace::isLiquid(c))
        {
            return z + 0.125;
        }
    }
    return z0;
}

[[nodiscard]] const char* kindName(int k)
{
    return k == CONTENTS_SLIME ? "slime" : k == CONTENTS_LAVA ? "lava" : "water";
}

[[nodiscard]] double levelOver(const glm::dvec3& p, int kind)
{
    double z = p.z;
    while (z < p.z + 4096.0 && compiled(glm::dvec3{p.x, p.y, z + 1.0}) == kind)
    {
        z += 1.0;
    }
    return z + 1.0; // (to the unit: the test's own estimate)
}

// (fluidflow) The liquid's top over p as it is now (to the unit): a finite pool that poured out stands lower than the
// map's surface (levelOver's), the oracles' reference since fluidprop.
[[nodiscard]] double levelNow(const glm::dvec3& p)
{
    double z = p.z;
    while (z < p.z + 4096.0 && worldtrace::isLiquid(now(glm::dvec3{p.x, p.y, z + 1.0})))
    {
        z += 1.0;
    }
    return z + 1.0;
}

bool waitFor(bool done, int most, const char* again)
{
    if (!done && ++ts.frames < most)
    {
        Cbuf_InsertText(va("wait\nvr_geomodwater_test %s\n", again));
        return true;
    }
    if (ts.frames)
        Con_DPrintf("geomodwater: %s waited %d frames\n", again, ts.frames);
    // Each phase has its own budget. In particular settle releases the busy workers
    // before meshcheck can see their first completed mesh.
    ts.frames = 0;
    return false;
}

// A blast as T_RadiusDamage's (vr_geomodphys_test.cpp's): an inflictor 4 out of the surface flying into it.
blastcarve::Outcome blastAt(const glm::dvec3& at, const glm::dvec3& normal, float damage)
{
    edict_t* e = ED_Alloc();
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i]   = static_cast<float>(at[i] + normal[i] * 4.0);
        e->v.velocity[i] = static_cast<float>(-normal[i] * 600.0);
    }
    SV_LinkEdict(e, false);
    const blastcarve::Outcome o = blastcarve::blast(e, damage, qcvm->edicts);
    ED_Free(e);
    blastcarve::flush();
    return o;
}

// A breakable wall at `p` along the 8 ways round (its face within 384): its hit point and normal.
bool wallFrom(const glm::dvec3& p, glm::dvec3& hit, glm::dvec3& normal, int first = 0, int* way = nullptr)
{
    for (int k = first; k < 8; ++k)
    {
        const glm::dvec3 dir{glm::cos(k * 0.785398), glm::sin(k * 0.785398), 0.0};
        const trace_t    tr = worldtrace::serverLine(glm::vec3{p}, glm::vec3{p + dir * 384.0});
        if (tr.fraction >= 1.f || tr.startsolid || tr.ent != qcvm->edicts || za::fabs(tr.plane.normal[2]) > 0.1f)
        {
            continue;
        }
        const glm::dvec3 h{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const glm::dvec3 n{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        int              c = 0;
        if (compiled(h - n * 24.0) != CONTENTS_SOLID || geomod::kindOf(hull::worldSolidAt(h - n * 4.0, c)) != 0 ||
            geomod::skyIn(h - 96.0, h + 96.0))
        {
            continue;
        }
        hit    = h;
        normal = n;
        if (way)
        {
            *way = k;
        }
        return true;
    }
    return false;
}

// A wall under a liquid of `kind`'s surface (24 under it), the wall going on over the surface. `lip`: one with the
// map's own air behind it within 128 (a lower room: the flood blasted through to it holds at its lip).
bool findLiquidWall(int kind, bool lip = false)
{
    const qmodel_t* w = sv.worldmodel;
    for (int i = 1; i <= w->numleafs; ++i)
    {
        const mleaf_t& l = w->leafs[i];
        if (worldtrace::liquidKind(l.contents) != kind)
        {
            continue;
        }
        const glm::dvec3 mid{(l.minmaxs[0] + l.minmaxs[3]) * 0.5f,
                             (l.minmaxs[1] + l.minmaxs[4]) * 0.5f,
                             (l.minmaxs[2] + l.minmaxs[5]) * 0.5f};
        if (compiled(mid) != kind)
        {
            continue;
        }
        const double level = levelOver(mid, kind);
        // (lip: the walls at 24 and 48 under the surface, each way round; else the first at 24)
        for (int depth = 24; depth <= (lip ? 48 : 24); depth += 24)
        {
            const glm::dvec3 p{mid.x, mid.y, level - depth};
            glm::dvec3       hit{0.0}, n{0.0};
            for (int way = 0; way < 8 && compiled(p) == kind && wallFrom(p, hit, n, way, &way); ++way)
            {
                if (compiled(hit + n * 4.0) != kind ||
                    compiled(hit - n * 24.0 + glm::dvec3{0.0, 0.0, 40.0}) != CONTENTS_SOLID ||
                    compiled(hit + n * 8.0 + glm::dvec3{0.0, 0.0, 40.0}) != CONTENTS_EMPTY)
                {
                    if (!lip)
                    {
                        break;
                    }
                    continue;
                }
                if (lip)
                {
                    ts.behind = 0.0;
                    for (double d = 32.0; d <= 160.0 && ts.behind == 0.0; d += 8.0)
                    {
                        if (compiled(hit - n * d) == CONTENTS_EMPTY && compiled(hit - n * (d + 8.0)) == CONTENTS_EMPTY)
                        {
                            ts.behind = d;
                            ts.air    = hit - n * (d + 8.0);
                        }
                        else if (compiled(hit - n * d) != CONTENTS_SOLID)
                        {
                            break; // (a liquid or sky behind)
                        }
                    }
                    if (ts.behind == 0.0)
                    {
                        continue;
                    }
                }
                ts.kind   = kind;
                ts.level  = level;
                ts.hit    = hit;
                ts.normal = n;
                return true;
            }
        }
    }
    return false;
}

// (geomodwater2) A pool's edge as his shot's (2026-12-10): its wall under the surface with the floor's top over the
// surface by 1 to 40, open over it on both sides. ts.hit: the wall's face at the floor's top (ts.normal out of it, into
// the liquid).
bool findLiquidEdge(int kind)
{
    const qmodel_t* w = sv.worldmodel;
    for (int i = 1; i <= w->numleafs; ++i)
    {
        const mleaf_t& l = w->leafs[i];
        if (worldtrace::liquidKind(l.contents) != kind)
        {
            continue;
        }
        const glm::dvec3 mid{(l.minmaxs[0] + l.minmaxs[3]) * 0.5f,
                             (l.minmaxs[1] + l.minmaxs[4]) * 0.5f,
                             (l.minmaxs[2] + l.minmaxs[5]) * 0.5f};
        if (compiled(mid) != kind)
        {
            continue;
        }
        const double     level = levelOver(mid, kind);
        const glm::dvec3 p{mid.x, mid.y, level - 4.0};
        glm::dvec3       hit{0.0}, n{0.0};
        for (int way = 0; way < 8 && compiled(p) == kind && wallFrom(p, hit, n, way, &way); ++way)
        {
            double top = level - 4.0;
            while (top < level + 48.0 && compiled(hit - n * 4.0 + glm::dvec3{0.0, 0.0, top - hit.z}) == CONTENTS_SOLID)
            {
                top += 1.0;
            }
            const glm::dvec3 rim{hit.x, hit.y, top};
            const glm::dvec3 back = rim - n * 16.0;
            if (top - level < 1.0 || top - level > 24.0 ||
                compiled(rim + n * 8.0 + glm::dvec3{0.0, 0.0, 8.0}) != CONTENTS_EMPTY ||
                compiled(rim - n * 32.0 + glm::dvec3{0.0, 0.0, 8.0}) != CONTENTS_EMPTY ||
                compiled(glm::dvec3{back.x, back.y, level - 4.0}) != CONTENTS_SOLID ||
                compiled(back - glm::dvec3{0.0, 0.0, 1.0}) != CONTENTS_SOLID ||
                compiled(back + glm::dvec3{0.0, 0.0, 8.0}) != CONTENTS_EMPTY)
            {
                continue;
            }
            ts.kind   = kind;
            ts.level  = level;
            ts.hit    = rim;
            ts.normal = n;
            return true;
        }
    }
    return false;
}

// (geomodwater3) His 2026-12-11 note (e2m1_00-47-30): standing at (1531 205 -8), looking pitch 51 yaw 74, he shot the
// walkway; the water under it (a pool's, its surface 8 over the walkway's underside) never showed in the hole. ts.hit:
// where that look meets the walkway (ts.normal its face's), ts.roof: the water's top under the crater, ts.level: the
// pool's surface (the test's own estimate: the nearest column of that water open to the air, out from under the floor).
// `which`: floor (his e2m1 spot), sunk or flush (vrgeomodwater's slabs, make_vrgeomodwater_map.py: one sunk 8 into
// the pool as e2m1's walkway, one whose underside is the water's top), hit from straight over their middles.
bool findRoofedFloor(const char* which)
{
    const bool his = !strcmp(which, "floor");
    if (strcmp(sv.name, his ? "e2m1" : "vrgeomodwater") != 0)
    {
        return false;
    }
    const glm::dvec3 eye   = his ? glm::dvec3{1531.0, 205.0, -8.0 + 22.0}
                                 : glm::dvec3{0.0, !strcmp(which, "sunk") ? 96.0 : -96.0, 64.0};
    const double     pitch = glm::radians(his ? 51.0 : 90.0), yaw = glm::radians(his ? 74.0 : 90.0);
    const glm::dvec3 dir{glm::cos(pitch) * glm::cos(yaw), glm::cos(pitch) * glm::sin(yaw), -glm::sin(pitch)};
    const trace_t    tr = worldtrace::serverLine(glm::vec3{eye}, glm::vec3{eye + dir * 256.0});
    if (tr.fraction >= 1.f || tr.ent != qcvm->edicts)
    {
        return false;
    }
    ts.hit    = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    ts.normal = glm::dvec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    ts.kind   = CONTENTS_WATER;
    // The water under the floor round the hit (the nearest column with water under the floor within 48).
    for (double r = 0.0; r <= 48.0; r += 8.0)
    {
        for (int k = 0; k < 8; ++k)
        {
            const glm::dvec3 c = ts.hit + glm::dvec3{glm::cos(k * 0.785398), glm::sin(k * 0.785398), 0.0} * r;
            double           z = ts.hit.z - 1.0;
            while (z > ts.hit.z - 64.0 && compiled(glm::dvec3{c.x, c.y, z}) == CONTENTS_SOLID)
            {
                z -= 1.0;
            }
            if (compiled(glm::dvec3{c.x, c.y, z}) != CONTENTS_WATER)
            {
                continue;
            }
            ts.roof = z + 1.0;
            // Out from under the floor along the 8 ways: the first column of the water open to the air.
            for (int w = 0; w < 8; ++w)
            {
                const glm::dvec3 d{glm::cos(w * 0.785398), glm::sin(w * 0.785398), 0.0};
                for (double s = 8.0; s <= 512.0; s += 4.0)
                {
                    const glm::dvec3 q = glm::dvec3{c.x, c.y, ts.roof - 4.0} + d * s;
                    if (compiled(q) != CONTENTS_WATER)
                    {
                        break;
                    }
                    const double l = levelOver(q, CONTENTS_WATER);
                    if (compiled(glm::dvec3{q.x, q.y, l + 1.0}) == CONTENTS_EMPTY)
                    {
                        ts.level = l;
                        ts.flush = za::fabs(ts.level - ts.roof) < 1.0;
                        return ts.level >= ts.roof - 0.5;
                    }
                }
            }
            return false;
        }
    }
    return false;
}

// (geomodwater3) Whether q is on the edge of the map's own open space (as compiled, within 0.5 across): the crater
// met the pool's side there, the pool's own surface (the map's face) is what covers that line.
[[nodiscard]] bool onMapEdge(const glm::dvec3& q)
{
    for (int k = 0; k < 4; ++k)
    {
        const glm::dvec3 d{k == 0 ? 0.5 : k == 1 ? -0.5 : 0.0, k == 2 ? 0.5 : k == 3 ? -0.5 : 0.0, 0.0};
        if (compiled(q + d) != CONTENTS_SOLID)
        {
            return true;
        }
    }
    return false;
}

// Whether q lies under (or over) one of the flood's mesh faces (seen from above; 0.3 of slack at their edges).
[[nodiscard]] bool underFace(const za::Vector<MeshFace>& faces, const glm::dvec3& q)
{
    for (const MeshFace& f : faces)
    {
        bool      pos = true, neg = true;
        const int n = static_cast<int>(f.poly.size());
        for (int i = 0; i < n; ++i)
        {
            const glm::dvec3 a{f.poly[static_cast<za::SizeT>(i)]}, b{f.poly[static_cast<za::SizeT>((i + 1) % n)]};
            const double     len   = glm::length(glm::dvec2{b - a});
            const double     cross = (b.x - a.x) * (q.y - a.y) - (b.y - a.y) * (q.x - a.x);
            pos &= cross >= -0.3 * len;
            neg &= cross <= 0.3 * len;
        }
        if (pos || neg)
        {
            return true;
        }
    }
    return false;
}

// geomodwater4: a point open now but solid a hair's breadth away along an axis: on a piece's face (a point on it is
// outside it), on the seam between two (no space at all) or on the crater's wall, where the flood's cells (their
// middles on the seams there: closed) need not reach. e1m1's pool wall: the protected core's pieces split by the
// layers behind its open parts meet at y 940 and its layer ends at x 1020, both on the census's grid.
[[nodiscard]] bool onFace(const glm::dvec3& q)
{
    for (int a = 0; a < 3; ++a)
    {
        glm::dvec3 e{0.0};
        e[a] = 0.05;
        if (now(q + e) == CONTENTS_SOLID || now(q - e) == CONTENTS_SOLID)
        {
            return true;
        }
    }
    return false;
}

// The crater's carved points (solid as compiled, open now) round the last blast's centre, by where they are.
struct Census
{
    int belowLiquid = 0, belowEmpty = 0, aboveLiquid = 0, aboveEmpty = 0;
};
Census census()
{
    Census           c;
    blastcarve::Plan plan;
    const bool       have = blastcarve::lastPlan(plan);
    const glm::dvec3 ctr  = have ? plan.centre : ts.hit;
    const double     r    = have ? plan.radius : 48.0;
    for (double x = -r; x <= r; x += 6.0)
    {
        for (double y = -r; y <= r; y += 6.0)
        {
            for (double z = -r; z <= r; z += 6.0)
            {
                const glm::dvec3 q = ctr + glm::dvec3{x, y, z};
                if (glm::length(q - ctr) > r || glm::dot(q - ts.hit, ts.normal) > -2.0 ||
                    za::fabs(q.z - ts.level) < 3.0 || compiled(q) != CONTENTS_SOLID)
                {
                    continue;
                }
                const int now_ = now(q);
                if (now_ == CONTENTS_SOLID || onFace(q))
                {
                    continue;
                }
                const bool liquid = now_ == ts.kind;
                if (q.z < ts.level)
                {
                    (liquid ? c.belowLiquid : c.belowEmpty)++;
                    if (!liquid && c.belowEmpty <= 12)
                    {
                        Con_Printf("geomodwater: dry carved point under the surface (%.1f %.1f %.1f)\n", q.x, q.y, q.z);
                    }
                    if (liquid && ts.under == glm::dvec3{0.0})
                    {
                        ts.under = q;
                        Con_Printf("geomodwater_sample: %.9g %.9g %.9g\n", q.x, q.y, q.z);
                    }
                }
                else
                {
                    (liquid ? c.aboveLiquid : c.aboveEmpty)++;
                }
            }
        }
    }
    return c;
}

// geoflood: the rule's own check, apart from the flood's working out. The carved points (solid as compiled, open now)
// on a 4 unit grid over the carve's boxes, joined (through their six neighbours) to a liquid the map has and more than
// `band` under its surface: each must be that liquid now. The map's own air met on the way under the surface is a
// lip (the flood may stop lower there): counted.
struct Wet
{
    int        seeds = 0, reached = 0, wet = 0, dry = 0, edge = 0, lips = 0;
    glm::dvec3 dryLo{1e30}, dryHi{-1e30};
};
Wet wetOracle(bool print)
{
    Wet                           w;
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    if (boxes.size() < 2)
    {
        return w;
    }
    constexpr double step = 4.0, off = 2.0, band = 3.0, round = 16.0;
    glm::dvec3       lo{1e30}, hi{-1e30};
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        lo = glm::min(lo, boxes[k] - round);
        hi = glm::max(hi, boxes[k + 1] + round);
    }
    const glm::ivec3 a{glm::floor(lo / step)}, b{glm::ceil(hi / step)};
    const glm::ivec3 dim = b - a + 1;
    const za::SizeT  n = static_cast<za::SizeT>(dim.x) * static_cast<za::SizeT>(dim.y) * static_cast<za::SizeT>(dim.z);
    if (n > 40000000)
    {
        Con_Printf("geomodwater: wet: the boxes' bounds too large (%d %d %d)\n", dim.x, dim.y, dim.z);
        return w;
    }
    // 0: not looked at; 1: closed; 2: carved open; 3: the map's liquid; 4: the map's air; 5: carved open and reached
    za::Vector<za::U8> kind;
    za::Vector<float>  level;
    kind.resize(n, 0);
    level.resize(n, 0.f);
    const auto idx = [&](const glm::ivec3& c)
    {
        return (static_cast<za::SizeT>(c.x - a.x) * static_cast<za::SizeT>(dim.y) + static_cast<za::SizeT>(c.y - a.y)) *
                   static_cast<za::SizeT>(dim.z) +
               static_cast<za::SizeT>(c.z - a.z);
    };
    const auto mid   = [&](const glm::ivec3& c) { return glm::dvec3{c} * step + off; };
    const auto inBox = [&](const glm::dvec3& q)
    {
        for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
        {
            if (glm::all(glm::greaterThanEqual(q, boxes[k] - round)) &&
                glm::all(glm::lessThanEqual(q, boxes[k + 1] + round)))
            {
                return true;
            }
        }
        return false;
    };
    const auto look = [&](const glm::ivec3& c) -> za::U8
    {
        if (glm::any(glm::lessThan(c, a)) || glm::any(glm::greaterThan(c, b)))
        {
            return 1;
        }
        za::U8& k = kind[idx(c)];
        if (k == 0)
        {
            const glm::dvec3 q = mid(c);
            if (!inBox(q))
            {
                k = 1;
            }
            else
            {
                const int cc = compiled(q);
                k            = worldtrace::isLiquid(cc) ? 3
                               : cc == CONTENTS_EMPTY   ? 4
                               : cc == CONTENTS_SOLID && now(q) != CONTENTS_SOLID
                                   ? 2
                                   : 1;
            }
        }
        return k;
    };
    za::Vector<glm::ivec3> queue;
    for (int x = a.x; x <= b.x; ++x)
    {
        for (int y = a.y; y <= b.y; ++y)
        {
            for (int z = a.z; z <= b.z; ++z)
            {
                const glm::ivec3 c{x, y, z};
                if (look(c) != 3)
                {
                    continue;
                }
                const glm::dvec3 q = mid(c);
                // (fluidflow) a finite pool's liquid as it is now: a cell it drained from joins nothing, and the
                // carved space it reaches is wet under its level now (lower than the map's once it poured out)
                if (!worldtrace::isLiquid(now(q)))
                {
                    continue;
                }
                float lv = -1e30f;
                for (int nb = 0; nb < 6; ++nb)
                {
                    glm::ivec3 d = c;
                    d[nb >> 1] += (nb & 1) ? -1 : 1;
                    if (look(d) != 2)
                    {
                        continue;
                    }
                    if (lv < -1e29f)
                    {
                        lv = static_cast<float>(levelNow(q));
                    }
                    if (mid(d).z >= lv - band)
                    {
                        continue;
                    }
                    kind[idx(d)]  = 5;
                    level[idx(d)] = lv;
                    queue.pushBack(d);
                    ++w.seeds;
                }
            }
        }
    }
    for (za::SizeT qi = 0; qi < queue.size(); ++qi)
    {
        const glm::ivec3 c  = queue[qi];
        const float      lv = level[idx(c)];
        const glm::dvec3 q  = mid(c);
        ++w.reached;
        if (worldtrace::isLiquid(now(q)))
        {
            ++w.wet;
        }
        else if (onFace(q))
        {
            ++w.edge;
        }
        else
        {
            ++w.dry;
            w.dryLo = glm::min(w.dryLo, q);
            w.dryHi = glm::max(w.dryHi, q);
            if (print && w.dry <= 6)
            {
                Con_Printf("geomodwater: wet: dry (%.0f %.0f %.0f) under %.1f\n", q.x, q.y, q.z, static_cast<double>(lv));
            }
        }
        for (int nb = 0; nb < 6; ++nb)
        {
            glm::ivec3 d = c;
            d[nb >> 1] += (nb & 1) ? -1 : 1;
            if (mid(d).z >= lv - band)
            {
                continue;
            }
            const za::U8 k = look(d);
            w.lips += k == 4 ? 1 : 0;
            if (k == 2)
            {
                kind[idx(d)]  = 5;
                level[idx(d)] = lv;
                queue.pushBack(d);
            }
        }
    }
    return w;
}

void placePlayer(edict_t* player, const glm::dvec3& at, const glm::dvec3& lookAt)
{
    for (int i = 0; i < 3; ++i)
    {
        player->v.origin[i]   = static_cast<float>(at[i]);
        player->v.velocity[i] = 0.f;
    }
    const glm::dvec3 d     = lookAt - (at + glm::dvec3{0.0, 0.0, 22.0});
    const double     yaw   = glm::degrees(glm::atan(d.y, d.x));
    const double     pitch = -glm::degrees(glm::atan(d.z, glm::length(glm::dvec3{d.x, d.y, 0.0})));
    player->v.angles[0] = player->v.v_angle[0] = static_cast<float>(pitch);
    player->v.angles[1] = player->v.v_angle[1] = static_cast<float>(yaw);
    player->v.fixangle                         = 1.f;
    player->v.flags                            = static_cast<float>(static_cast<int>(player->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(player, false);
}

QVR_DEBUG_CMD void test_f()
{
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "diagnostics"))
    {
        carveobs::view().water.setFloodDiagnostics(Cmd_Argc() >= 3 && Q_atoi(Cmd_Argv(2)) != 0);
        return;
    }
    if (!sv.active || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_geomodwater_test <phase> [kind] (a local game)\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    const char*           phase  = Cmd_Argv(1);
    char                  name[64];
    q_snprintf(name, sizeof(name), "geomodwater_%s", phase);
    testkit::Tally t;
    if (!player)
    {
        t.check(false, name, "a player");
        t.verdict(name);
        return;
    }
    qmodel_t* const world = sv.worldmodel;
    if (!strcmp(phase, "liquids"))
    {
        int n[3]{};
        for (int i = 1; i <= world->numleafs; ++i)
        {
            const int k = worldtrace::liquidKind(world->leafs[i].contents);
            n[0] += k == CONTENTS_WATER;
            n[1] += k == CONTENTS_SLIME;
            n[2] += k == CONTENTS_LAVA;
        }
        Con_Printf("geomodwater: %s liquids water=%d slime=%d lava=%d\n", sv.name, n[0], n[1], n[2]);
    }
    else if (!strcmp(phase, "column") && Cmd_Argc() > 5)
    {
        // `column x y z0 z1`: the compiled contents' runs up the column (debug: what lies under a floor).
        const double x = atof(Cmd_Argv(2)), y = atof(Cmd_Argv(3)), z0 = atof(Cmd_Argv(4)), z1 = atof(Cmd_Argv(5));
        char         line[512] = "";
        int          last      = 1;
        for (double z = z0; z <= z1; z += 1.0)
        {
            const int c = compiled(glm::dvec3{x, y, z});
            if (c != last)
            {
                q_strlcat(line, va(" %.0f:%d", z, c), sizeof(line));
                last = c;
            }
        }
        Con_Printf("geomodwater: column %.0f %.0f%s\n", x, y, line);
        return;
    }
    else if (!strcmp(phase, "blast"))
    {
        const char* k    = Cmd_Argc() > 2 ? Cmd_Argv(2) : "water";
        const int   kind = !strcmp(k, "slime") ? CONTENTS_SLIME : !strcmp(k, "lava") ? CONTENTS_LAVA : CONTENTS_WATER;
        ts.under         = glm::dvec3{0.0};
        ts.flush         = false;
        // (`blast <kind> lip`: through a wall with air behind it, under the surface: a lower room)
        const bool lip = Cmd_Argc() > 3 && !strcmp(Cmd_Argv(3), "lip");
        // (`blast <kind> edge`: the floor at a pool's edge hit from above, his shot's: the crater through the rim)
        const bool edge = Cmd_Argc() > 3 && !strcmp(Cmd_Argv(3), "edge");
        // (geomodwater3, `blast water floor`: his 2026-12-11 note's shot, e2m1's walkway over the pool hit from where
        // he stood; the walkway sinks 8 into the pool: the water under it ends at its underside, under the surface;
        // `sunk`, `flush`: vrgeomodwater's slabs over its pool)
        const char* which = Cmd_Argc() > 3 ? Cmd_Argv(3) : "";
        if (!strcmp(which, "floor") || !strcmp(which, "sunk") || !strcmp(which, "flush"))
        {
            ts.under = glm::dvec3{0.0};
            if (t.check(findRoofedFloor(which), name, va("a floor over a pool (%s, %s)", which, sv.name)))
            {
                Con_Printf("geomodwater: floor at (%.0f %.0f %.0f) over water roofed at %.1f, the pool's surface %.1f\n",
                           ts.hit.x,
                           ts.hit.y,
                           ts.hit.z,
                           ts.roof,
                           ts.level);
                const blastcarve::Outcome out = blastAt(ts.hit, ts.normal, 240.f);
                t.check(out == blastcarve::Outcome::Queued, name, va("the floor blasted (%s)", blastcarve::outcomeName(out)));
            }
            ts.frames = 0;
            ts.builds = stats().builds;
            t.verdict(name);
            return;
        }
        if (edge)
        {
            if (t.check(findLiquidEdge(kind), name, va("a %s pool's edge with the floor over the surface", k)))
            {
                Con_Printf("geomodwater: %s edge at (%.0f %.0f %.0f) normal (%.2f %.2f) surface %.1f\n",
                           k,
                           ts.hit.x,
                           ts.hit.y,
                           ts.hit.z,
                           ts.normal.x,
                           ts.normal.y,
                           ts.level);
                // (the floor's top where it lands, a little back from the rim)
                glm::dvec3 at = ts.hit - ts.normal * 12.0;
                at.z          = ts.level - 4.0;
                while (at.z < ts.level + 64.0 && compiled(at) == CONTENTS_SOLID)
                {
                    at.z += 1.0;
                }
                const blastcarve::Outcome out = blastAt(at, glm::dvec3{0.0, 0.0, 1.0}, 240.f);
                t.check(out == blastcarve::Outcome::Queued, name, va("the edge blasted (%s)", blastcarve::outcomeName(out)));
            }
            ts.frames = 0;
            ts.builds = stats().builds;
            t.verdict(name);
            return;
        }
        if (t.check(findLiquidWall(kind, lip), name, va("a wall under a %s surface%s", k, lip ? ", air behind it" : "")))
        {
            Con_Printf("geomodwater: %s wall at (%.0f %.0f %.0f) normal (%.2f %.2f) surface %.1f\n",
                       k,
                       ts.hit.x,
                       ts.hit.y,
                       ts.hit.z,
                       ts.normal.x,
                       ts.normal.y,
                       ts.level);
            // (a second blast, `blast <kind> 2`, deeper in the first's crater: room for the player in a narrow one)
            const int blasts = lip ? static_cast<int>(ts.behind / 24.0) + 2 : Cmd_Argc() > 3 ? atoi(Cmd_Argv(3)) : 1;
            for (int i = 0; i < blasts; ++i)
            {
                const blastcarve::Outcome out = blastAt(ts.hit - ts.normal * (24.0 * i), ts.normal, 240.f);
                t.check(out == blastcarve::Outcome::Queued, name, va("the wall blasted (%s)", blastcarve::outcomeName(out)));
            }
            int zones = 0;
            for (const geomod::ProtectZone& z : geomod::protectedZones())
            {
                zones += glm::all(glm::greaterThanEqual(ts.hit, z.lo)) && glm::all(glm::lessThanEqual(ts.hit, z.hi)) ? 1 : 0;
            }
            blastcarve::Plan plan;
            Con_Printf("geomodwater: in %d protection zones, the crater's radius %.1f\n",
                       zones,
                       blastcarve::lastPlan(plan) ? plan.radius : 0.0);
            const glm::dvec3 wall   = ts.hit - ts.normal * 8.0;
            const bool       before = !lip && Cmd_Argc() > 3 && !strcmp(Cmd_Argv(3), "0");
            t.check(compiled(wall) == CONTENTS_SOLID && (now(wall) == CONTENTS_SOLID) == before,
                    name,
                    before ? "the wall intact before the blast" : "the crater open in the wall");
        }
        ts.frames = 0;
        ts.builds = stats().builds;
    }
    else if (!strcmp(phase, "look"))
    {
        // (fluidreact) `look [pitch yaw [x y z]]`: a rocket's blast (120) where the view looks, his "a rocket where I'm
        // looking" from a save: the player's eye and v_angle (a loaded save's), else those angles (from an eye at x y z).
        glm::dvec3 eye{player->v.origin[0] + player->v.view_ofs[0],
                       player->v.origin[1] + player->v.view_ofs[1],
                       player->v.origin[2] + player->v.view_ofs[2]};
        double     pitch = player->v.v_angle[0], yaw = player->v.v_angle[1];
        if (Cmd_Argc() > 3)
        {
            pitch = atof(Cmd_Argv(2));
            yaw   = atof(Cmd_Argv(3));
        }
        if (Cmd_Argc() > 6)
        {
            eye = glm::dvec3{atof(Cmd_Argv(4)), atof(Cmd_Argv(5)), atof(Cmd_Argv(6))};
        }
        const double     p = glm::radians(pitch), y = glm::radians(yaw);
        const glm::dvec3 dir{glm::cos(p) * glm::cos(y), glm::cos(p) * glm::sin(y), -glm::sin(p)};
        const trace_t    tr = worldtrace::serverLine(glm::vec3{eye}, glm::vec3{eye + dir * 4096.0});
        if (t.check(tr.fraction < 1.f, name, "a surface where the view looks"))
        {
            ts.hit    = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
            ts.normal = glm::dvec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
            Con_Printf("geomodwater: look from (%.0f %.0f %.0f) at %.1f %.1f: hit (%.0f %.0f %.0f) normal (%.2f %.2f %.2f)\n",
                       eye.x,
                       eye.y,
                       eye.z,
                       pitch,
                       yaw,
                       ts.hit.x,
                       ts.hit.y,
                       ts.hit.z,
                       ts.normal.x,
                       ts.normal.y,
                       ts.normal.z);
            const blastcarve::Outcome out = blastAt(ts.hit, ts.normal, 120.f);
            t.check(out == blastcarve::Outcome::Queued, name, va("blasted (%s)", blastcarve::outcomeName(out)));
        }
        ts.frames    = 0;
        ts.quiet     = 0;
        ts.builds    = stats().builds;
        ts.reactions = stats().reactions;
        ts.obsidian  = stats().obsidian;
        ++ts.carves;
    }
    else if (!strcmp(phase, "react"))
    {
        // (fluidreact) `react [none]`: once the floods are quiet after a blast (`look`, `carve`), where water or slime
        // met lava: obsidian made (`none`: none) sealing them, neither liquid in the other's basin, the steam one
        // capped burst a reaction.
        const bool  none = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "none");
        const Stats s    = stats();
        ts.quiet         = s.builds == ts.quietBuilds && s.rising == 0 && blastcarve::pending() == 0 ? ts.quiet + 1 : 0;
        ts.quietBuilds   = s.builds;
        if (waitFor(s.builds > ts.builds && ts.quiet >= 60, 1200, va("%s %s", phase, Cmd_Argc() > 2 ? Cmd_Argv(2) : "")))
        {
            return;
        }
        const KindCounts k = kindCounts();
        Con_Printf(
            "geomodwater: react builds=%d cells=%d water=%d slime=%d lava=%d overrun=%d obsidian=%d reactions=%d "
            "(+%d) steam=%d in %d bursts (most a frame %d) splashes=%d\n",
            s.builds,
            s.cells,
            k.water,
            k.slime,
            k.lava,
            k.overrun,
            s.obsidian,
            s.reactions,
            s.reactions - ts.reactions,
            s.steamParticles,
            s.steamBursts,
            s.steamMaxFrame,
            s.splashes);
        if (s.reactWhy[0]) // (`vr_geomod_water trace 1`)
        {
            Con_Printf(
                "geomodwater: react last: basins lava %d cool %d, touching %d, sources %d lava %d cool, contacts %d "
                "(< 0: in the open), set %d; both %d, lava's %d, cool's %d\n",
                s.react[0],
                s.react[1],
                s.react[2],
                s.react[3] / 100000,
                s.react[3] % 100000,
                s.react[4],
                s.react[5],
                s.react[6],
                s.react[7],
                s.react[8]);
            Con_Printf("geomodwater: react basins %s\n", s.reactWhy);
        }
        if (k.overrun > 0)
        {
            Con_Printf("geomodwater: react overrun first at (%.0f %.0f %.0f)%s%s\n",
                       k.at.x,
                       k.at.y,
                       k.at.z,
                       k.from ? " pool's" : "",
                       k.air ? " air" : "");
        }
        t.check(s.builds > ts.builds, name, "the floods worked out after the blast");
        if (none)
        {
            t.check(s.reactions == ts.reactions, name, "no new reaction");
        }
        else
        {
            t.check(s.obsidian > ts.obsidian,
                    name,
                    va("obsidian made where water met lava (%d boxes)", s.obsidian - ts.obsidian));
            t.check(s.reactions > ts.reactions && s.reactions - ts.reactions <= 3,
                    name,
                    va("sealed in 1 to 3 reactions (%d)", s.reactions - ts.reactions));
        }
        t.check(k.overrun == 0, name, va("neither liquid in the other's basin (%d cells overrun)", k.overrun));
        t.check(s.steamMaxFrame <= steamCap, name, va("at most %d steam particles a frame (%d)", steamCap, s.steamMaxFrame));
        t.check(s.steamBursts <= s.reactions * steamBurstsCap,
                name,
                va("at most %d steam bursts a reaction (%d in %d)", steamBurstsCap, s.steamBursts, s.reactions));
        ts.reactions = s.reactions;
        ts.obsidian  = s.obsidian;
    }
    else if (!strcmp(phase, "teledry") && Cmd_Argc() > 4)
    {
        // (telecarve) `teledry x y z [floods]`, a point in a teleporter's brush, its surroundings blasted: once nothing
        // more is carved or worked out (40 frames), the point is no liquid to the game, the client and the floods, and
        // no flood was made (`floods`: a real pool's may be).
        const Stats s  = stats();
        ts.quiet       = s.builds == ts.quietBuilds && s.rising == 0 && blastcarve::pending() == 0 ? ts.quiet + 1 : 0;
        ts.quietBuilds = s.builds;
        const bool floods = Cmd_Argc() > 5;
        if (waitFor(ts.quiet >= 40,
                    600,
                    va("%s %s %s %s%s", phase, Cmd_Argv(2), Cmd_Argv(3), Cmd_Argv(4), floods ? " floods" : "")))
        {
            return;
        }
        const glm::dvec3 p{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
        const char*      where = va("(%.0f %.0f %.0f)", p.x, p.y, p.z);
        t.check(worldtrace::isLiquid(compiled(p)), name, va("%s is a teleporter's brush (water in the BSP)", where));
        t.check(!worldtrace::isLiquid(now(p)), name, va("%s no liquid to the game (contents %d)", where, now(p)));
        t.check(!worldtrace::compiledLiquid(mapModel(), glm::vec3{p}), name, va("%s none to the client's effects", where));
        t.check(!suppressedPoint(glm::vec3{p}), name, va("%s no pool to the floods", where));
        t.check(floods || s.cells == 0, name, va("no flood made (%d cells)", s.cells));
    }
    else if (!strcmp(phase, "kindat") && Cmd_Argc() > 5)
    {
        // (fluidreact) `kindat x y z <water|slime|lava>`: that liquid there now (a pool kept its own level and kind).
        const glm::dvec3 p{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
        const char*      k = Cmd_Argv(5);
        const int want     = !strcmp(k, "slime") ? CONTENTS_SLIME : !strcmp(k, "lava") ? CONTENTS_LAVA : CONTENTS_WATER;
        const int have     = now(p);
        t.check(have == want, name, va("%s at (%.0f %.0f %.0f) (contents %d)", k, p.x, p.y, p.z, have));
    }
    else if (!strcmp(phase, "carve") && Cmd_Argc() > 7)
    {
        // geoflood, `carve x y z nx ny nz [damage]`: a blast at a point of a face whose normal is given (a rocket's
        // 120 unless said): the many craters' steps, each followed by `wet`.
        const glm::dvec3          at{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
        const glm::dvec3          nrm{atof(Cmd_Argv(5)), atof(Cmd_Argv(6)), atof(Cmd_Argv(7))};
        const float               dmg = Cmd_Argc() > 8 ? static_cast<float>(atof(Cmd_Argv(8))) : 120.f;
        const blastcarve::Outcome out = blastAt(at, nrm, dmg);
        t.check(out == blastcarve::Outcome::Queued, name, va("blasted (%s)", blastcarve::outcomeName(out)));
        ts.frames = 0;
        ts.quiet  = 0;
        ts.builds = stats().builds;
        ++ts.carves;
        t.verdict(name);
        return;
    }
    else if (!strcmp(phase, "blastview"))
    {
        // (fluidprop) `blastview [damage] [pitch yaw]`: a blast where the player's view meets the world (a rocket's
        // 120 unless said), along the view given (a save's v_angle: the mock headset turns his own) or his own: his
        // saves' "shoot where I look".
        const float dmg = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 120.f;
        vec3_t      ang{player->v.v_angle[0], player->v.v_angle[1], 0.f};
        if (Cmd_Argc() > 4)
        {
            ang[0] = static_cast<float>(atof(Cmd_Argv(3)));
            ang[1] = static_cast<float>(atof(Cmd_Argv(4)));
        }
        vec3_t f, r, u;
        AngleVectors(ang, f, r, u);
        const glm::dvec3 dir{f[0], f[1], f[2]};
        const glm::dvec3 eye{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.view_ofs[2]};
        const trace_t    tr = worldtrace::serverLine(glm::vec3{eye}, glm::vec3{eye + dir * 4096.0}, player);
        const glm::dvec3 hit{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const glm::dvec3 nrm{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        Con_Printf("geomodwater: blastview from (%.0f %.0f %.0f) meets (%.0f %.0f %.0f) normal (%.2f %.2f %.2f)\n",
                   eye.x,
                   eye.y,
                   eye.z,
                   hit.x,
                   hit.y,
                   hit.z,
                   nrm.x,
                   nrm.y,
                   nrm.z);
        t.check(tr.fraction < 1.f, name, "the view meets the world");
        if (tr.fraction < 1.f)
        {
            const blastcarve::Outcome out = blastAt(hit, nrm, dmg);
            t.check(out == blastcarve::Outcome::Queued, name, va("blasted (%s)", blastcarve::outcomeName(out)));
        }
        ts.frames = 0;
        ts.quiet  = 0;
        ts.builds = stats().builds;
        ++ts.carves;
        t.verdict(name);
        return;
    }
    else if (!strcmp(phase, "pools"))
    {
        // (fluidprop) `pools [now]`: once the floods are worked out and settled (40 frames with nothing new; `now`: at
        // once), the flooded cells by liquid and height (poolStats), the total kept for `poolcheck`, and the most
        // waterfalls seen meanwhile for `poolcheck cascades` (a pool's fall drawn as a flow counts).
        const bool  at = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "now");
        const Stats s  = stats();
        ts.quiet       = s.builds == ts.quietBuilds && s.rising == 0 && blastcarve::pending() == 0 ? ts.quiet + 1 : 0;
        ts.quietBuilds = s.builds;
        const FlowReport falls = flowReport();
        ts.fallsMost           = za::max(ts.frames == 0 ? 0 : ts.fallsMost, falls.flows + falls.falls);
        if (ts.frames == 0)
        {
            ts.fallTops.clear();
        }
        za::Vector<glm::dvec3> tops;
        fallsNow(tops);
        for (const glm::dvec3& p : tops)
        {
            bool known = false;
            for (const glm::dvec3& q : ts.fallTops)
            {
                known |= glm::length(p - q) < 1.0;
            }
            if (!known)
            {
                ts.fallTops.pushBack(p);
            }
        }
        if (!at && waitFor(s.builds > ts.builds && ts.quiet >= 40, 900, phase))
        {
            return;
        }
        const PoolStats ps = poolStats();
        Con_Printf("geomodwater: pools %d volume %.1f promoted %d drained %d cascades %d builds %d\n",
                   static_cast<int>(ps.pools.size()),
                   ps.volume,
                   ps.promoted,
                   ps.drained,
                   ps.cascades,
                   s.builds);
        for (const PoolStat& p : ps.pools)
        {
            Con_Printf("geomodwater:   %s level %.2f cells %d fromPool %d volume %.1f z %.0f..%.0f\n",
                       kindName(p.contents),
                       p.level,
                       p.cells,
                       p.fromPool,
                       p.volume,
                       p.zLo,
                       p.zHi);
        }
        t.check(at || s.builds > ts.builds, name, "worked out again");
        ts.builds = s.builds;
    }
    else if (!strcmp(phase, "inject") && Cmd_Argc() > 6)
    {
        // (fluidprop) `inject x y z kind cells`: the Toolgun's liquid pour there (kind: water, slime, lava).
        const char* k    = Cmd_Argv(5);
        const int   kind = !strcmp(k, "lava") ? CONTENTS_LAVA : !strcmp(k, "slime") ? CONTENTS_SLIME : CONTENTS_WATER;
        inject(glm::vec3{static_cast<float>(atof(Cmd_Argv(2))),
                         static_cast<float>(atof(Cmd_Argv(3))),
                         static_cast<float>(atof(Cmd_Argv(4)))},
               kind,
               atoi(Cmd_Argv(6)));
        ts.frames = 0;
        ts.quiet  = 0;
        ts.builds = stats().builds;
        t.check(true, name, "poured");
    }
    else if (!strcmp(phase, "poolcheck") && Cmd_Argc() > 3)
    {
        // (fluidprop) once settled (`pools` first): `poolcheck volume <v> <tol>` the floods' liquid that much;
        // `wet|dry x y z` a point liquid or not; `cascades <least> <most>` the waterfalls seen during `pools`; `cells <least> <most>`;
        // `start <most>`: no surface eased from higher;
        // `level x y z0 z1 keep|below|above|same`: the surface over the column kept, or lower/higher/the same as kept.
        const PoolStats ps   = poolStats();
        const char*     what = Cmd_Argv(2);
        if (!strcmp(what, "volume") && Cmd_Argc() > 4)
        {
            const double v = atof(Cmd_Argv(3)), tol = atof(Cmd_Argv(4));
            t.check(za::fabs(ps.volume - v) <= tol, name, va("volume %.1f, %.1f +- %.1f wanted", ps.volume, v, tol));
        }
        else if ((!strcmp(what, "wet") || !strcmp(what, "dry")) && Cmd_Argc() > 5)
        {
            const glm::dvec3 p{atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(5))};
            const float      q[3]{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
            const bool       liquid = worldtrace::isLiquid(settledContents(q, compiled(p))); // (the floods' own answer)
            t.check(liquid == (what[0] == 'w'), name, va("(%.0f %.0f %.0f) %s", p.x, p.y, p.z, liquid ? "liquid" : "dry"));
        }
        else if (!strcmp(what, "cascades") && Cmd_Argc() > 4)
        {
            t.check(ts.fallsMost >= atoi(Cmd_Argv(3)) && ts.fallsMost <= atoi(Cmd_Argv(4)),
                    name,
                    va("%d waterfalls seen, %s..%s wanted", ts.fallsMost, Cmd_Argv(3), Cmd_Argv(4)));
        }
        else if (!strcmp(what, "fallat") && Cmd_Argc() > 5)
        {
            // `fallat x y yes|no`: a waterfall seen during `pools` with its top within 24 units of that column, or none
            const glm::dvec2 at{atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
            int              n = 0;
            for (const glm::dvec3& p : ts.fallTops)
            {
                n += glm::length(glm::dvec2{p} - at) <= 24.0 ? 1 : 0;
            }
            t.check((n > 0) == (Cmd_Argv(5)[0] == 'y'),
                    name,
                    va("%d waterfalls seen at (%.0f %.0f) of %d, wanted %s",
                       n,
                       at.x,
                       at.y,
                       static_cast<int>(ts.fallTops.size()),
                       Cmd_Argv(5)));
        }
        else if (!strcmp(what, "start") && Cmd_Argc() > 3)
        {
            const double top = stats().riseTop;
            t.check(top <= atof(Cmd_Argv(3)), name, va("surfaces eased from %.0f at most, %s wanted", top, Cmd_Argv(3)));
        }
        else if (!strcmp(what, "cells") && Cmd_Argc() > 4)
        {
            int cells = 0;
            for (const PoolStat& p : ps.pools)
            {
                cells += p.cells;
            }
            t.check(cells >= atoi(Cmd_Argv(3)) && cells <= atoi(Cmd_Argv(4)),
                    name,
                    va("%d cells, %s..%s wanted", cells, Cmd_Argv(3), Cmd_Argv(4)));
        }
        else if (!strcmp(what, "level") && Cmd_Argc() > 7)
        {
            const double h   = surfaceOver(atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(5)), atof(Cmd_Argv(6)));
            const char*  how = Cmd_Argv(7);
            if (!strcmp(how, "keep"))
            {
                ts.probe = h;
                t.check(true, name, va("surface %.2f kept", h));
            }
            else
            {
                const bool ok = !strcmp(how, "below")   ? h < ts.probe - 0.25
                                : !strcmp(how, "above") ? h > ts.probe + 0.25
                                                        : za::fabs(h - ts.probe) <= 0.25;
                t.check(ok, name, va("surface %.2f, %s %.2f", h, how, ts.probe));
            }
        }
        else
        {
            t.check(false, name, "usage");
        }
    }
    else if (!strcmp(phase, "flowwatch") && Cmd_Argc() > 6)
    {
        // (fluidflow) `flowwatch x y z frames flow|fall [radius]`, after a blast: the floods' flows (flowReport) every
        // frame that many. A flow out of the opening (fall: a waterfall) starts within radius (48) of (x y z), lands
        // lower and on along its way, eases (a flow's strength), ends before the frames run out and leaves nothing (no
        // sheet drawn, no particle made once every stream ended), its rush never over flowRateTotal a second.
        const FlowReport r    = flowReport();
        const bool       fall = !strcmp(Cmd_Argv(6), "fall");
        const glm::dvec3 at{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
        const double     radius = Cmd_Argc() > 7 ? atof(Cmd_Argv(7)) : 48.0;
        FlowWatch&       w      = ts.flow;
        if (ts.frames == 0)
        {
            w       = FlowWatch{};
            w.made0 = r.made;
        }
        const bool on  = fall ? r.falls > 0 : r.flows > 0;
        const bool any = r.flows > 0 || r.falls > 0 || r.sheetsDrawn > 0;
        if (on && w.start < 0)
        {
            w.start = ts.frames;
            w.dist  = glm::length((fall ? r.fallTop : r.mouth) - at);
            w.along = fall ? r.fallBot < r.fallTop.z - 8.0
                           : r.landing.z < r.mouth.z + 1.0 && glm::dot(glm::dvec2{r.landing - r.mouth}, r.dir) >= 0.0;
            Con_Printf(
                "geomodwater: flowwatch starts at frame %d: mouth (%.0f %.0f %.0f) lands (%.0f %.0f %.0f) "
                "strength %.2f kind %d\n",
                ts.frames,
                fall ? r.fallTop.x : r.mouth.x,
                fall ? r.fallTop.y : r.mouth.y,
                fall ? r.fallTop.z : r.mouth.z,
                fall ? r.fallTop.x : r.landing.x,
                fall ? r.fallTop.y : r.landing.y,
                fall ? r.fallBot : r.landing.z,
                r.strength,
                r.kind);
        }
        if (on)
        {
            w.most = za::max(w.most, r.strength);
            w.last = r.strength;
            ++w.onFrames;
        }
        if (w.start >= 0 && !any && w.end < 0)
        {
            w.end     = ts.frames;
            w.madeEnd = r.made;
        }
        if (w.end >= 0 && any)
        {
            w.again = true;
        }
        if (waitFor(false,
                    atoi(Cmd_Argv(5)),
                    va("%s %s %s %s %s %s %s",
                       phase,
                       Cmd_Argv(2),
                       Cmd_Argv(3),
                       Cmd_Argv(4),
                       Cmd_Argv(5),
                       Cmd_Argv(6),
                       Cmd_Argc() > 7 ? Cmd_Argv(7) : "48")))
        {
            return;
        }
        Con_Printf(
            "geomodwater: flowwatch %d frames on (from %d), ended at %d, strength most %.2f last %.2f, "
            "particles %d (most %d a second)\n",
            w.onFrames,
            w.start,
            w.end,
            w.most,
            w.last,
            r.made - w.made0,
            r.mostASecond);
        t.check(w.start >= 0, name, fall ? "a waterfall showed" : "a flow poured out of the opening");
        t.check(w.start >= 0 && w.dist <= radius, name, va("it starts at the breach (%.0f units off)", w.dist));
        t.check(w.along, name, "it falls on along its way");
        if (!fall)
        {
            t.check(w.most > 0.0 && w.last < w.most * 0.75, name, va("it eased (%.2f to %.2f)", w.most, w.last));
        }
        t.check(w.end >= 0 && !w.again, name, "it ended as the levels settled");
        t.check(w.end >= 0 && r.made == w.madeEnd && r.sheetsDrawn == 0, name, "nothing left after it ended");
        t.check(r.made > w.made0, name, va("a rush of particles (%d)", r.made - w.made0));
        t.check(r.mostASecond <= static_cast<int>(flowRateTotal) + 8,
                name,
                va("at most %.0f particles a second (%d)", flowRateTotal, r.mostASecond));
    }
    else if (!strcmp(phase, "watch") && Cmd_Argc() > 6)
    {
        // (fluidprop) `watch x y z0 z1 frames`: the surface over the column each frame that many (as shown, rising):
        // it only eases from where it was to where it settles, never below both or over both (his fluidbug3: the
        // pool sank to a crater's floor and rose back).
        const double h = surfaceOver(atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(5)), false);
        if (ts.frames == 0)
        {
            ts.watchFirst = ts.watchLo = ts.watchHi = h;
        }
        ts.watchLo = za::min(ts.watchLo, h);
        ts.watchHi = za::max(ts.watchHi, h);
        if (waitFor(false,
                    atoi(Cmd_Argv(6)),
                    va("%s %s %s %s %s %s", phase, Cmd_Argv(2), Cmd_Argv(3), Cmd_Argv(4), Cmd_Argv(5), Cmd_Argv(6))))
        {
            return;
        }
        const double lo = za::min(ts.watchFirst, h), hi = za::max(ts.watchFirst, h);
        Con_Printf("geomodwater: watch first %.2f last %.2f lowest %.2f highest %.2f\n", ts.watchFirst, h, ts.watchLo, ts.watchHi);
        t.check(ts.watchLo >= lo - 1.0 && ts.watchHi <= hi + 1.0, name, "the surface only eased");
    }
    else if (!strcmp(phase, "bore") && Cmd_Argc() > 8)
    {
        // geoflood, `bore x y z nx ny nz radius`: the drill's round hole there (a tunnel: one after another).
        const glm::dvec3          at{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
        const glm::dvec3          nrm{atof(Cmd_Argv(5)), atof(Cmd_Argv(6)), atof(Cmd_Argv(7))};
        const blastcarve::Outcome out = blastcarve::bore(at, nrm, atof(Cmd_Argv(8)));
        blastcarve::flush();
        t.check(out == blastcarve::Outcome::Queued, name, va("bored (%s)", blastcarve::outcomeName(out)));
        ts.frames = 0;
        ts.quiet  = 0;
        ts.builds = stats().builds;
        ++ts.carves;
        t.verdict(name);
        return;
    }
    else if (!strcmp(phase, "edgemore") && Cmd_Argc() > 3)
    {
        // geoflood, `edgemore <back> <side>`: another rocket on the floor by the pool's edge `blast <kind> edge` found,
        // that far back from the rim and along it.
        glm::dvec3 at = ts.hit - ts.normal * atof(Cmd_Argv(2)) +
                        glm::dvec3{-ts.normal.y, ts.normal.x, 0.0} * atof(Cmd_Argv(3));
        at.z          = ts.level - 4.0;
        while (at.z < ts.level + 64.0 && now(at) == CONTENTS_SOLID)
        {
            at.z += 1.0;
        }
        const blastcarve::Outcome out = blastAt(at, glm::dvec3{0.0, 0.0, 1.0}, 120.f);
        t.check(out == blastcarve::Outcome::Queued, name, va("blasted (%s)", blastcarve::outcomeName(out)));
        ts.frames = 0;
        ts.quiet  = 0;
        ts.builds = stats().builds;
        ++ts.carves;
        t.verdict(name);
        return;
    }
    else if (!strcmp(phase, "wet"))
    {
        // geoflood: once the floods are worked out and risen and nothing more is carved (40 frames the same): every
        // carved point joined to a liquid under its surface is that liquid. `wet any`: none joined yet will do (a
        // crater away from the liquid: dry until a later one joins it); `wet loaded`: after a save's load, the floods
        // the same (their hash) and no new working out waited for.
        const bool  any    = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "any");
        const bool  loaded = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "loaded");
        const Stats s      = stats();
        ts.quiet       = s.builds == ts.quietBuilds && s.rising == 0 && blastcarve::pending() == 0 ? ts.quiet + 1 : 0;
        ts.quietBuilds = s.builds;
        if (waitFor((loaded ? s.cells > 0 : s.builds > ts.builds) && ts.quiet >= 40,
                    600,
                    va("%s %s", phase, Cmd_Argc() > 2 ? Cmd_Argv(2) : "")))
        {
            return;
        }
        const Wet w = wetOracle(true);
        Con_Printf(
            "geomodwater: wet carve=%d floods=%d cells=%d polys=%d spills=%d hash=%08x job=%.2fms main=%.3fms (gather %.3f); "
            "joined %d (from %d): wet %d dry %d edge %d lips %d",
            ts.carves,
            s.floods,
            s.cells,
            s.polys,
            s.spills,
            s.hash,
            s.jobMs,
            s.ms,
            s.gatherMs,
            w.reached,
            w.seeds,
            w.wet,
            w.dry,
            w.edge,
            w.lips);
        if (w.dry > 0)
        {
            Con_Printf(" dry in (%.0f %.0f %.0f)-(%.0f %.0f %.0f)",
                       w.dryLo.x,
                       w.dryLo.y,
                       w.dryLo.z,
                       w.dryHi.x,
                       w.dryHi.y,
                       w.dryHi.z);
        }
        Con_Printf("\n");
        if (loaded)
        {
            t.check(s.hash == ts.hash, name, va("the loaded game's floods the same (%08x, %08x before)", s.hash, ts.hash));
        }
        else
        {
            t.check(s.builds > ts.builds, name, "the floods worked out after the carve");
        }
        t.check(any || w.reached > 0, name, "carved space joined to the liquid under its surface");
        // (a true lip -- the map's own air met under the surface -- may hold the flood lower: lipcheck's)
        t.check(w.dry == 0 || w.lips > 0, name, va("all of it wet (%d of %d dry, %d lips)", w.dry, w.reached, w.lips));
        t.check(any || w.wet > 0, name, "wet where it joined");
        t.check(s.ms <= 0.5, name, va("the main thread's cost %.3f ms (at most 0.5)", s.ms));
        ts.hash = s.hash;
    }
    else if (!strcmp(phase, "busy"))
    {
        // (questbugs) every worker kept busy for <seconds> (real time): a flood's working out must not wait for them
        const double until = Sys_DoubleTime() + (Cmd_Argc() > 2 ? atof(Cmd_Argv(2)) : 30.0);
        busyStop.storeSeqCst(false);
        for (int i = 0; i < za::max(jobs::workers(), 1); ++i)
        {
            ts.busy.pushBack(jobs::async([until]
            {
                while (Sys_DoubleTime() < until && !busyStop.loadSeqCst())
                {
                }
            }));
        }
        Con_Printf("geomodwater: %d workers busy\n", jobs::workers());
        t.verdict(name);
        return;
    }
    else if (!strcmp(phase, "settle"))
    {
        const Stats s = stats();
        if (waitFor(s.builds > ts.builds && s.cells > 0 && s.rising == 0, 300, phase))
        {
            return;
        }
        busyStop.storeSeqCst(true);
        ts.busy.clear(); // (a busy worker's job waited for)
        const Census c = census();
        Con_Printf(
            "geomodwater: settled floods=%d cells=%d polys=%d models=%d ms=%.2f hash=%08x; crater under the "
            "surface %d liquid %d empty, over it %d liquid %d empty\n",
            s.floods,
            s.cells,
            s.polys,
            s.models,
            s.ms,
            s.hash,
            c.belowLiquid,
            c.belowEmpty,
            c.aboveLiquid,
            c.aboveEmpty);
        t.check(s.cells > 0 && s.rising == 0, name, "a flood made and risen");
        // (a flush floor's crater has nothing under the surface: the liquid was there, its surface only drawn)
        t.check(ts.flush || c.belowLiquid >= 3, name, va("the crater under the surface is %s", kindName(ts.kind)));
        t.check(c.belowEmpty * 20 <= c.belowLiquid, name, "(almost) none of it under the surface dry");
        t.check(c.aboveEmpty >= 1 && c.aboveLiquid == 0, name, "the crater over the surface is air");
        t.check(s.polys > 0, name, "its surface's polygons made");
        ts.cells = s.cells;
        ts.hash  = s.hash;
    }
    else if (!strcmp(phase, "lipcheck"))
    {
        // Blasted through to the lower room: the flood held at the lip, nothing past it (the room, the tunnel over it).
        const Stats s = stats();
        if (waitFor(s.builds > ts.builds && s.rising == 0, 300, phase))
        {
            return;
        }
        int wetOver = 0, wetUnder = 0, dryUnder = 0, open = 0;
        // (floodsync: down to 40 under the lip, wherever the pool ran out to)
        const double lowest = za::min(-64.0, za::floor((s.lip - 40.0 - ts.hit.z) / 4.0) * 4.0);
        for (double d = 0.0; d <= ts.behind; d += 4.0)
        {
            for (double z = lowest; z <= 22.0; z += 4.0)
            {
                const glm::dvec3 q = ts.hit - ts.normal * (d + 2.0) + glm::dvec3{0.0, 0.0, z};
                if (q.z >= ts.level - 2.0 || compiled(q) != CONTENTS_SOLID || now(q) == CONTENTS_SOLID)
                {
                    continue;
                }
                ++open;
                const bool wet = now(q) == ts.kind;
                if (q.z > s.lip + 8.0)
                {
                    wetOver += wet ? 1 : 0;
                }
                else if (q.z < s.lip - 8.0)
                {
                    (wet ? wetUnder : dryUnder)++;
                }
            }
        }
        Con_Printf(
            "geomodwater: lip spills=%d level %.1f (surface %.1f) cells=%d ms=%.2f (gather %.2f) job=%.2f hash=%08x; tunnel open %d, "
            "over the lip wet %d, under it wet %d dry %d; the room's air %d\n",
            s.spills,
            s.lip,
            ts.level,
            s.cells,
            s.ms,
            s.gatherMs,
            s.jobMs,
            s.hash,
            open,
            wetOver,
            wetUnder,
            dryUnder,
            now(ts.air));
        t.check(open > 0, name, "the tunnel through to the room open");
        t.check(s.spills >= 1 && s.lip < ts.level - 4.0, name, "the flood held at a lip under the surface");
        t.check(wetOver == 0, name, "nothing over the lip filled");
        t.check(dryUnder * 10 <= wetUnder, name, "(almost) all under the lip filled");
        t.check(now(ts.air) == CONTENTS_EMPTY, name, "the room's air stays air");
        t.check(s.ms <= 0.5, name, va("the main thread's cost %.2f ms (at most 0.5)", s.ms));
    }
    else if (!strcmp(phase, "swim"))
    {
        bool placed        = false;
        player->v.movetype = MOVETYPE_WALK;
        for (double d = 4.0; d <= 64.0 && !placed; d += 4.0)
        {
            for (double z = ts.level - 8.0; z >= ts.level - 96.0 && !placed; z -= 4.0)
            {
                const glm::dvec3 at = ts.hit - ts.normal * d;
                const glm::vec3  o{static_cast<float>(at.x), static_cast<float>(at.y), static_cast<float>(z)};
                vec3_t           ov{o.x, o.y, o.z};
                const trace_t    tr = SV_Move(ov, player->v.mins, player->v.maxs, ov, MOVE_NOMONSTERS, player);
                if (!tr.startsolid && !tr.allsolid)
                {
                    placePlayer(player, glm::dvec3{o}, ts.hit + glm::dvec3{0.0, 0.0, 64.0});
                    placed = true;
                    Con_Printf("geomodwater: the player put at (%.1f %.1f %.1f)\n", o.x, o.y, o.z);
                }
            }
        }
        t.check(placed, name, "room for the player in the crater under the surface");
        ts.frames = 0;
    }
    else if (!strcmp(phase, "swimcheck"))
    {
        const bool in = player->v.waterlevel >= 2.f && static_cast<int>(player->v.watertype) == ts.kind;
        if (waitFor(in, 30, phase))
        {
            return;
        }
        Con_Printf("geomodwater: player waterlevel %.0f watertype %.0f\n",
                   static_cast<double>(player->v.waterlevel),
                   static_cast<double>(player->v.watertype));
        t.check(in, name, va("the player swims in the crater's %s", kindName(ts.kind)));
    }
    else if (!strcmp(phase, "hurt"))
    {
        player->v.flags  = static_cast<float>(static_cast<int>(player->v.flags) & ~FL_GODMODE);
        player->v.health = 100.f;
        ts.health        = 100.f;
        ts.frames        = 0;
    }
    else if (!strcmp(phase, "hurtcheck"))
    {
        const bool hurt = player->v.health < ts.health;
        if (waitFor(hurt, 288, phase))
        {
            return;
        }
        t.check(hurt,
                name,
                va("the crater's %s hurts (health %.0f)", kindName(ts.kind), static_cast<double>(player->v.health)));
        player->v.flags  = static_cast<float>(static_cast<int>(player->v.flags) | FL_GODMODE);
        player->v.health = 100.f;
    }
    else if (!strcmp(phase, "loadcheck"))
    {
        const Stats s = stats();
        if (waitFor(s.cells > 0, 60, phase))
        {
            return;
        }
        Con_Printf("geomodwater: loaded cells=%d hash=%08x rising=%d (saved %d %08x)\n",
                   s.cells,
                   s.hash,
                   s.rising,
                   ts.cells,
                   ts.hash);
        t.check(s.cells == ts.cells && s.hash == ts.hash, name, "the flood after the load is the one saved");
        t.check(s.rising == 0, name, "it comes back settled");
        t.check(ts.under != glm::dvec3{0.0} && now(ts.under) == ts.kind, name, "a point under its surface still liquid");
        const glm::vec3 sample{ts.under};
        const int       original = worldtrace::contentsOf(world, sample);
        t.check(original == CONTENTS_SOLID, name, "the compiled hull remains solid for navigation and door frames");
        t.check(VR_LiquidContents(world, &sample.x, original) == ts.kind, name, "the active world sees the restored flood");
    }
    else if (!strcmp(phase, "dry"))
    {
        const Stats s = stats();
        ts.cells      = s.cells;
        ts.hash       = s.hash;
        ts.boxes      = geomod::boxCount();
        // A wall round the map's start (info_player_start; he may be in a crater by now) with no liquid within 160 of it.
        glm::dvec3 eye{player->v.origin[0], player->v.origin[1], player->v.origin[2] + 16.f};
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; ++i)
        {
            const edict_t* e = EDICT_NUM(i);
            if (!e->free && !strcmp(PR_GetString(e->v.classname), "info_player_start"))
            {
                eye = glm::dvec3{e->v.origin[0], e->v.origin[1], e->v.origin[2] + 16.f};
                break;
            }
        }
        glm::dvec3 hit{0.0}, n{0.0};
        bool       found = false;
        for (int k = 0; k < 4 && !found; ++k)
        {
            const glm::dvec3 from = eye + glm::dvec3{k == 1 ? 64.0 : k == 2 ? -64.0 : 0.0, k == 3 ? 64.0 : 0.0, 0.0};
            found                 = wallFrom(from, hit, n);
            for (int i = 0; found && i < 1000; ++i)
            {
                const glm::dvec3 q = hit + glm::dvec3{(i % 10) * 32.0 - 144.0,
                                                      ((i / 10) % 10) * 32.0 - 144.0,
                                                      (i / 100) * 32.0 - 144.0};
                found              = !worldtrace::isLiquid(compiled(q));
            }
        }
        if (t.check(found, name, "a wall with no liquid near"))
        {
            const blastcarve::Outcome out = blastAt(hit, n, 240.f);
            t.check(out == blastcarve::Outcome::Queued, name, va("the dry wall blasted (%s)", blastcarve::outcomeName(out)));
        }
        ts.frames = 0;
    }
    else if (!strcmp(phase, "drycheck"))
    {
        const Stats s = stats();
        if (waitFor(false, 10, phase))
        {
            return;
        }
        t.check(geomod::boxCount() > ts.boxes, name, "the dry wall carved");
        t.check(s.cells == ts.cells && s.hash == ts.hash,
                name,
                va("the floods as they were (%d cells, %d before)", s.cells, ts.cells));
    }
    else if (!strcmp(phase, "meshcheck"))
    {
        // (geomodwater2) Once the liquids' wave mesh holds the settled flood: its surface the pool's own (faces of
        // the mesh, the texture's coordinates continued), one sheet over the whole carved section under the surface,
        // no shore left where the wall went, a shore at the crater's; the flood's models left out.
        za::Vector<MeshFace> faces;
        meshFaces(faces);
        const water::FloodMeshStats ms = carveobs::view().water.floodMeshStats();
        if (waitFor(ms.current && ms.faces > 0, 240, phase))
        {
            return;
        }
        bool held = !faces.empty();
        for (const MeshFace& f : faces)
        {
            if (!carveobs::view().water.meshHoldsFloodRise(f.rise))
            {
                Con_Printf("geomodwater: rise %d (%s, at %.1f) not in the mesh\n",
                           f.rise,
                           kindName(f.contents),
                           static_cast<double>(f.poly[0].z));
                held = false;
            }
        }
        // the carved points just under the surface that are the liquid's, open over it: each under a flood face
        const auto covered = [&faces](const glm::dvec3& q) { return underFace(faces, q); };
        int        wet = 0, bare = 0, seams = 0;
        int        crossings = 0, missed = 0;
        // (the flood's own level: its faces' nearest the test's estimate, which is to the unit only)
        // A standalone save has no test blast. Probe the actual flooded area instead of the map origin.
        const bool   saved      = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "saved") && !faces.empty();
        const int    liquidKind = saved ? faces[0].contents : ts.kind;
        const double estimate   = saved ? faces[0].poly[0].z : ts.level;
        double       level      = faces.empty() ? estimate : faces[0].poly[0].z;
        for (const MeshFace& f : faces)
        {
            if (za::fabs(f.poly[0].z - estimate) < za::fabs(level - estimate))
            {
                level = f.poly[0].z;
            }
        }
        Con_Printf("geomodwater: the flood's level %.2f (the test's estimate %.1f)\n", level, estimate);
        blastcarve::Plan plan;
        const bool       planned = !saved && blastcarve::lastPlan(plan);
        const glm::dvec3 ctr     = saved ? glm::dvec3{faces[0].poly[0]} : planned ? plan.centre : ts.hit;
        const double     r       = planned ? plan.radius : 48.0;
        for (double x = -r; x <= r; x += 2.0)
        {
            for (double y = -r; y <= r; y += 2.0)
            {
                const glm::dvec3 q{ctr.x + x, ctr.y + y, level - 1.5};
                if (compiled(q) != CONTENTS_SOLID || now(q) != liquidKind ||
                    now(q + glm::dvec3{0.0, 0.0, 3.0}) == CONTENTS_SOLID)
                {
                    continue;
                }
                const auto rock = [](const glm::dvec3& p) { return now(p) == CONTENTS_SOLID; };
                if ((rock(q + glm::dvec3{0.1, 0.0, 0.0}) && rock(q - glm::dvec3{0.1, 0.0, 0.0})) ||
                    (rock(q + glm::dvec3{0.0, 0.1, 0.0}) && rock(q - glm::dvec3{0.0, 0.1, 0.0})) || onMapEdge(q))
                {
                    ++seams;
                    continue;
                }
                ++wet;
                // Both hitscan shots and a projectile's one-frame move use this crossing. The original
                // BSP still has solid under the surface here. Check entry, exit and a near miss above it.
                const glm::vec3 surface{q.x, q.y, level};
                const glm::vec3 below = surface - glm::vec3{0.f, 0.f, 0.125f};
                const glm::vec3 above = surface + glm::vec3{0.f, 0.f, 0.125f};
                if (now(below) == liquidKind && now(above) == CONTENTS_EMPTY)
                {
                    ++crossings;
                    glm::vec3 at;
                    if (!physics::liquidEntry(above, below, at) || glm::distance(at, surface) > 0.01f ||
                        !physics::liquidEntry(below, above, at) || glm::distance(at, surface) > 0.01f ||
                        physics::liquidEntry(above, above + glm::vec3{0.f, 0.f, 0.5f}, at))
                    {
                        ++missed;
                    }
                }
                if (!covered(q))
                {
                    if (bare++ < 3)
                    {
                        Con_Printf("geomodwater: bare (%.0f %.0f) now %d %d compiled %d %d\n",
                                   q.x,
                                   q.y,
                                   now(glm::dvec3{q.x, q.y, ts.level - 0.05}),
                                   now(glm::dvec3{q.x, q.y, ts.level - 1.0}),
                                   compiled(glm::dvec3{q.x, q.y, ts.level - 0.05}),
                                   compiled(glm::dvec3{q.x, q.y, ts.level + 1.0}));
                    }
                }
            }
        }
        const Census c = census();
        Con_Printf(
            "geomodwater: mesh faces=%d (left out: %d no texture, %d no template) noLeaf=%d verts=%d stOff=%d "
            "shoreOnFloods=%d staleShore=%d held=%d; carved under "
            "the surface %d wet, %d bare (no surface over), %d dry\n",
            ms.faces,
            ms.noTex,
            ms.noTmpl,
            ms.noLeaf,
            ms.verts,
            ms.stOff,
            ms.shoreOnFloods,
            static_cast<int>(ms.stale.size()),
            held ? 1 : 0,
            wet,
            bare,
            c.belowEmpty);
        Con_Printf("geomodwater: splash crossings %d tested, %d missed\n", crossings, missed);
        t.check(!missed && (!wet || crossings), name, "a shot splashes on the carved surface in either direction");
        t.check(ms.current && ms.faces > 0, name, "the wave mesh holds the flood's surface");
        t.check(ms.noLeaf == 0, name, "every flood face belongs to a visibility leaf");
        t.check(ms.stOff == 0, name, "its texture's coordinates the pool's own (its template's texinfo)");
        // (a flood's face a unit past the map's shore: the wall there is gone, or a sliver of it under a unit thick
        // still stands between the pool and the crater, foam on both its sides)
        int gone = 0;
        for (const water::FloodMeshStats::Stale& f : ms.stale)
        {
            bool rock = false;
            for (int i = 1; i < 20 && !rock; ++i)
            {
                const glm::vec3 q = glm::mix(f.mid, f.past, static_cast<float>(i) / 20.f) - glm::vec3{0.f, 0.f, 0.5f};
                rock              = now(glm::dvec3{q}) == CONTENTS_SOLID;
            }
            gone += rock ? 0 : 1;
            Con_Printf("geomodwater: the map's shore at (%.2f %.2f %.1f), a flood's face past it: %s\n",
                       f.mid.x,
                       f.mid.y,
                       f.mid.z,
                       rock ? "a sliver of the wall between" : "no wall there");
        }
        t.check(gone == 0, name, "no shore (foam) left where the wall was");
        t.check(ms.shoreOnFloods > 0, name, "a shore (foam) at the crater's walls");
        t.check(held, name, "the flood's models left out (drawn as the pool's liquid)");
        t.check((wet > 0 || (!saved && ts.flush)) && bare == 0,
                name,
                va("a surface over all the crater's liquid open to the air (%d of %d bare; %d on a zero-width seam)",
                   bare,
                   wet,
                   seams));
        Con_Printf("geomodwater: mesh cost: %d faces made in %.2f ms (on the pool for a flood's), put in place in %.2f ms\n",
                   ms.meshFaces,
                   ms.buildMs,
                   ms.swapMs);
        t.check(c.belowEmpty == 0, name, "no carved point under the surface dry");
    }
    else if (!strcmp(phase, "floorcheck"))
    {
        // (geomodwater3) The floor's crater over the roofed water: its flood at the pool's surface, not at the
        // walkway's underside (the water's top under it, as compiled).
        za::Vector<MeshFace> faces;
        meshFaces(faces);
        double level = -1e9;
        for (const MeshFace& f : faces)
        {
            if (za::fabs(f.poly[0].z - ts.level) < za::fabs(level - ts.level))
            {
                level = f.poly[0].z;
            }
        }
        Con_Printf("geomodwater: floor flood's surface %.2f (the pool's %.1f, the water's top under the floor %.1f)\n",
                   level,
                   ts.level,
                   ts.roof);
        t.check(za::fabs(level - ts.level) <= 1.0, name, "the crater's surface at the pool's own");
        if (ts.flush)
        {
            t.check(za::fabs(level - ts.roof) <= 1.0, name, "at the floor's underside (the water's top there)");
        }
        else
        {
            t.check(level > ts.roof + 1.0, name, "over the walkway's underside (the roofed water's top)");
            const glm::dvec3 mid{ts.hit.x, ts.hit.y, (ts.roof + level) * 0.5};
            t.check(now(mid) != CONTENTS_EMPTY, name, va("the crater between the two not dry (%d)", now(mid)));
        }
        // What he sees: the crater's open points just over the surface with the liquid under them, each under a face.
        blastcarve::Plan plan;
        const bool       have = blastcarve::lastPlan(plan);
        const glm::dvec3 ctr  = have ? plan.centre : ts.hit;
        const double     r    = have ? plan.radius : 48.0;
        int              seen = 0, bare = 0;
        for (double x = -r; x <= r; x += 2.0)
        {
            for (double y = -r; y <= r; y += 2.0)
            {
                const glm::dvec3 q{ctr.x + x, ctr.y + y, level + 1.5};
                if (compiled(q) != CONTENTS_SOLID || now(q) != CONTENTS_EMPTY ||
                    now(q - glm::dvec3{0.0, 0.0, 3.0}) != ts.kind || onMapEdge(q) ||
                    now(glm::dvec3{q.x, q.y, level + 0.05}) != CONTENTS_EMPTY) // (a sliver of the floor left over it)
                {
                    continue;
                }
                ++seen;
                if (!underFace(faces, q) && bare++ < 3)
                {
                    Con_Printf("geomodwater: no surface under (%.0f %.0f %.1f)\n", q.x, q.y, q.z);
                }
            }
        }
        Con_Printf("geomodwater: the hole over the water: %d points, %d with no surface under them\n", seen, bare);
        t.check(seen > 0 && bare == 0, name, va("the hole shows the water's surface (%d of %d bare)", bare, seen));
    }
    else if (!strcmp(phase, "floorview"))
    {
        // (geomodwater3) Where he stood in his note's shot, his look (e2m1); vrgeomodwater: over the slab's crater.
        player->v.movetype = MOVETYPE_NOCLIP;
        if (!strcmp(sv.name, "e2m1"))
        {
            placePlayer(player, glm::dvec3{1531.0, 205.0, -8.0}, ts.hit);
        }
        else
        {
            // (the crater over the view's middle: the flat-screen hands hide the middle's bottom)
            placePlayer(player, ts.hit + glm::dvec3{0.0, -120.0, 80.0}, ts.hit + glm::dvec3{0.0, -56.0, -16.0});
        }
    }
    else if (!strcmp(phase, "edgeview"))
    {
        // (`blast <kind> edge`'s crater seen from over the pool: `edgeview <out> <up> <side>`, looking at its middle
        // at the surface)
        const double     out  = Cmd_Argc() > 2 ? atof(Cmd_Argv(2)) : 96.0;
        const double     up   = Cmd_Argc() > 3 ? atof(Cmd_Argv(3)) : 72.0;
        const double     side = Cmd_Argc() > 4 ? atof(Cmd_Argv(4)) : 0.0;
        const glm::dvec3 mid  = ts.hit - ts.normal * 12.0 + glm::dvec3{0.0, 0.0, ts.level - ts.hit.z};
        player->v.movetype    = MOVETYPE_NOCLIP;
        placePlayer(player,
                    mid + ts.normal * out + glm::dvec3{-ts.normal.y, ts.normal.x, 0.0} * side +
                        glm::dvec3{0.0, 0.0, up - 22.0},
                    mid);
    }
    else if (!strcmp(phase, "view"))
    {
        // Over the liquid before the wall (most of the free way out from it), its eye 40 over the surface, looking down
        // into the crater (`view <side>`: that far along the wall too, a look from the side).
        const double     side   = Cmd_Argc() > 2 ? atof(Cmd_Argv(2)) : 0.0;
        const glm::dvec3 across = glm::dvec3{-ts.normal.y, ts.normal.x, 0.0} * side;
        const glm::dvec3 from = ts.hit + ts.normal * 4.0 +
                                glm::dvec3{0.0, 0.0, ts.level - ts.hit.z + (Cmd_Argc() > 3 ? atof(Cmd_Argv(3)) : 18.0)};
        const trace_t    tr   = worldtrace::serverLine(glm::vec3{from}, glm::vec3{from + ts.normal * 160.0 + across});
        player->v.movetype    = MOVETYPE_NOCLIP;
        placePlayer(player,
                    from + (ts.normal * 160.0 + across) * za::max(static_cast<double>(tr.fraction) * 0.8, 0.25),
                    ts.hit - ts.normal * 16.0 + glm::dvec3{0.0, 0.0, ts.level - ts.hit.z - 40.0});
    }
    else if (!strcmp(phase, "lightcheck"))
    {
        // geoflood m2, `lightcheck [unlit]`: once the mesh holds the floods, their light against the pool's beside
        // them (water::floodLightCheck): no vertex of a flood darker than the pool 24 units in from the rim it lies
        // off, no step of light between two flood faces, the pool's own vertices on a rim whose wall is gone no
        // darker either (the thin dark line: the wall's shadow in the lightmap's last luxels); unlit: a liquid with
        // no lightmap (id's maps): nothing to read, drawn unlit as its pool.
        const char*                 mode  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const bool                  unlit = !strcmp(mode, "unlit");
        const water::FloodMeshStats ms    = carveobs::view().water.floodMeshStats();
        if (waitFor(ms.current && ms.faces > 0, 900, unlit ? "lightcheck unlit" : "lightcheck"))
        {
            return;
        }
        const water::FloodLightCheck c = carveobs::view().water.floodLightCheck();
        Con_Printf(
            "geomodwater: light verts=%d unlit=%d compared=%d narrow=%d dark=%d ratio %.2f..%.2f mean %.3f "
            "seam %.1f light %.0f..%.0f; the pool's rim where the wall went: %d vertices read %.2f of the pool "
            "at least (mean %.3f; the lightmap there %.2f)\n",
            c.verts,
            c.unlit,
            c.compared,
            c.narrow,
            c.dark,
            static_cast<double>(c.ratioMin),
            static_cast<double>(c.ratioMax),
            static_cast<double>(c.ratioMean),
            static_cast<double>(c.seamMax),
            static_cast<double>(c.lightMin),
            static_cast<double>(c.lightMax),
            c.linePoints,
            static_cast<double>(c.lineMin),
            static_cast<double>(c.lineMean),
            static_cast<double>(c.rawMin));
        Con_Printf("geomodwater: light's most over the pool at (%.0f %.0f), the rim's least at (%.0f %.0f), the seam at (%.0f %.0f); the mesh: %d faces, built in %.2f ms on the pool, swapped in %.2f ms\n",
                   static_cast<double>(c.ratioMaxAt[0]),
                   static_cast<double>(c.ratioMaxAt[1]),
                   static_cast<double>(c.lineMinAt[0]),
                   static_cast<double>(c.lineMinAt[1]),
                   static_cast<double>(c.seamAt[0]),
                   static_cast<double>(c.seamAt[1]),
                   ms.meshFaces,
                   ms.buildMs,
                   ms.swapMs);
        t.check(ms.current && c.verts > 0, name, "the floods' top faces in the mesh");
        if (unlit)
        {
            t.check(c.unlit == c.verts, name, "a liquid with no lightmap: its floods unlit as it is");
        }
        else
        {
            t.check(c.unlit == 0 && c.compared > 0, name, "the floods lit by the pool's lightmap, the pool beside them");
            t.check(c.dark == 0, name, "no flood vertex darker than the pool beside it (0.85 of it, 24 in from the rim)");
            t.check(c.seamMax < 16.f, name, "no step of light between two flood faces (under 16 of 255)");
            t.check(c.linePoints > 0 && c.lineMin > 0.85f,
                    name,
                    "the pool's own rim where the wall went reads the pool's light, not the wall's shadow (over 0.85)");
        }
    }
    else if (!strcmp(phase, "volume"))
    {
        // `volume on` before a blast, `volume` once its flood has settled: the caustics' volume, after each of its
        // updates meanwhile, held what all of it filled anew holds.
        if (Cmd_Argc() > 2)
        {
            carveobs::view().water.volumeCheckStart(!q_strcasecmp(Cmd_Argv(2), "on"));
            return;
        }
        const water::VolumeCheck c = carveobs::view().water.volumeCheck();
        Con_Printf("geomodwater: volume updates=%d passed=%d wrong=%d wet=%d; worst ms: passed %.3f, the floods' box %.3f\n",
                   c.updates,
                   c.passed,
                   c.wrong,
                   c.wet,
                   c.passedMsWorst,
                   c.boxMsWorst);
        t.check(c.updates > 0 && c.passed > 0, name, "the volume followed the rising water");
        t.check(c.wrong == 0 && c.wet > 0, name, "every texel as the whole volume filled anew");
    }
    else if (!strcmp(phase, "viewat") && Cmd_Argc() > 7)
    {
        // geoflood, `viewat ex ey ez tx ty tz`: the eye there, looking at the target (the pictures' camera).
        player->v.movetype = MOVETYPE_NOCLIP;
        placePlayer(player,
                    glm::dvec3{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))},
                    glm::dvec3{atof(Cmd_Argv(5)), atof(Cmd_Argv(6)), atof(Cmd_Argv(7))});
    }
    else
    {
        Con_Printf("vr_geomodwater_test: no phase %s\n", phase);
        return;
    }
    t.verdict(name);
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_geomodwater_test", test_f);
}

} // namespace qvr::geomodwater
