// vr_geomodwater_test.cpp -- the carved world's floods' self-test (geomodwater: vr_geomod_water.cpp;
// Misc/quakevr/geomodwater_test.sh). vr_geomodwater_test <phase> [kind], each phase ending on
// "geomodwater_<phase>: N passed, M failed" (a waiting phase runs again each frame until its condition):
//   liquids        -- the map's liquid leaves by kind (water, slime, lava), said on the console.
//   blast <kind>   -- a wall under a liquid's surface (kind: water, slime, lava) found, blasted (a real crater,
//                     blastcarve, twice a rocket's) so that its crater crosses the surface.
//   settle         -- once the flood has risen: the crater's carved points below the surface are the liquid's, those
//                     over it empty; the surface's polygons made; the hash kept (loadcheck's).
//   swim           -- the player put in the crater under the surface; swimcheck: he is in it (waterlevel 2 or more,
//                     its watertype).
//   hurt           -- (slime, lava) the player in it without god mode; hurtcheck: his health went down.
//   loadcheck      -- after a save's load: the same flood (its hash), settled, a point under the surface still liquid.
//   dry            -- a wall far from any liquid blasted; drycheck: the floods are as they were (cells, hash).
//   view           -- the player before the crater, looking into it (screenshots).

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
#include "Zancle/Math/MinMax.hpp"
#include "vr_blastcarve.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "vr_hull.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_water.hpp"

namespace qvr::geomodwater
{
namespace
{

struct TestState
{
    int        kind  = CONTENTS_WATER;
    double     level = 0.0;
    glm::dvec3 hit{0.0}, normal{1.0, 0.0, 0.0}; // the wall blasted, its face's normal (out of it)
    glm::dvec3 under{0.0};                      // a carved point under the surface (liquid once settled)
    glm::dvec3 air{0.0};                        // (lip) the map's own air behind the wall, under the surface
    double     behind = 0.0;                    // (lip) how far into the wall that air is
    int        frames = 0;
    int        cells  = 0;
    za::U32    hash   = 0;
    int        boxes  = 0;
    int        builds = 0; // the floods worked out before the blast (settle waits for another)
    float      health = 0.f;
};
TestState ts; // seat-shared: the self-test's (one server); kept across a save's load (loadcheck)

[[nodiscard]] int compiled(const glm::dvec3& p)
{
    vec3_t    q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    const int c = Mod_PointInLeaf(q, sv.worldmodel)->contents;
    return worldtrace::liquidKind(c) ? worldtrace::liquidKind(c) : c;
}

[[nodiscard]] int now(const glm::dvec3& p)
{
    vec3_t q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    return SV_PointContents(q);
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

bool waitFor(bool done, int most, const char* again)
{
    if (!done && ++ts.frames < most)
    {
        Cbuf_InsertText(va("wait\nvr_geomodwater_test %s\n", again));
        return true;
    }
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
                if (now_ == CONTENTS_SOLID)
                {
                    continue;
                }
                const bool liquid = now_ == ts.kind;
                if (q.z < ts.level)
                {
                    (liquid ? c.belowLiquid : c.belowEmpty)++;
                    if (liquid && ts.under == glm::dvec3{0.0})
                    {
                        ts.under = q;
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
    if (!sv.active || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_geomodwater_test <phase> [kind] (a local game)\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::playerEdict();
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
    if (!strcmp(phase, "liquids"))
    {
        int n[3]{};
        for (int i = 1; i <= sv.worldmodel->numleafs; ++i)
        {
            const int k = worldtrace::liquidKind(sv.worldmodel->leafs[i].contents);
            n[0] += k == CONTENTS_WATER;
            n[1] += k == CONTENTS_SLIME;
            n[2] += k == CONTENTS_LAVA;
        }
        Con_Printf("geomodwater: %s liquids water=%d slime=%d lava=%d\n", sv.name, n[0], n[1], n[2]);
    }
    else if (!strcmp(phase, "blast"))
    {
        const char* k    = Cmd_Argc() > 2 ? Cmd_Argv(2) : "water";
        const int   kind = !strcmp(k, "slime") ? CONTENTS_SLIME : !strcmp(k, "lava") ? CONTENTS_LAVA : CONTENTS_WATER;
        ts.under         = glm::dvec3{0.0};
        // (`blast <kind> lip`: through a wall with air behind it, under the surface: a lower room)
        const bool lip = Cmd_Argc() > 3 && !strcmp(Cmd_Argv(3), "lip");
        // (`blast <kind> edge`: the floor at a pool's edge hit from above, his shot's: the crater through the rim)
        const bool edge = Cmd_Argc() > 3 && !strcmp(Cmd_Argv(3), "edge");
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
            t.check(compiled(ts.hit - ts.normal * 8.0) == CONTENTS_SOLID && now(ts.hit - ts.normal * 8.0) != CONTENTS_SOLID,
                    name,
                    "the crater open in the wall");
        }
        ts.frames = 0;
        ts.builds = stats().builds;
    }
    else if (!strcmp(phase, "settle"))
    {
        const Stats s = stats();
        if (waitFor(s.builds > ts.builds && s.cells > 0 && s.rising == 0, 300, phase))
        {
            return;
        }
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
        t.check(c.belowLiquid >= 3, name, va("the crater under the surface is %s", kindName(ts.kind)));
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
        for (double d = 0.0; d <= ts.behind; d += 4.0)
        {
            for (double z = -64.0; z <= 22.0; z += 4.0)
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
        const water::FloodMeshStats ms = water::floodMeshStats();
        if (waitFor(ms.current && ms.faces > 0, 240, phase))
        {
            return;
        }
        bool held = !faces.empty();
        for (const MeshFace& f : faces)
        {
            if (!water::meshHoldsFloodRise(f.rise))
            {
                Con_Printf("geomodwater: rise %d (%s, at %.1f) not in the mesh\n",
                           f.rise,
                           kindName(f.contents),
                           static_cast<double>(f.poly[0].z));
                held = false;
            }
        }
        // the carved points just under the surface that are the liquid's, open over it: each under a flood face
        const auto covered = [&faces](const glm::dvec3& q)
        {
            for (const MeshFace& f : faces)
            {
                bool      pos = true, neg = true;
                const int n = static_cast<int>(f.poly.size());
                for (int i = 0; i < n; ++i)
                {
                    const glm::dvec3 a{f.poly[static_cast<za::SizeT>(i)]}, b{f.poly[static_cast<za::SizeT>((i + 1) % n)]};
                    const double len   = glm::length(glm::dvec2{b - a});
                    const double cross = (b.x - a.x) * (q.y - a.y) - (b.y - a.y) * (q.x - a.x);
                    pos &= cross >= -0.3 * len;
                    neg &= cross <= 0.3 * len;
                }
                if (pos || neg)
                {
                    return true;
                }
            }
            return false;
        };
        int wet = 0, bare = 0;
        // (the flood's own level: its faces' nearest the test's estimate, which is to the unit only)
        double level = ts.level;
        for (const MeshFace& f : faces)
        {
            if (za::fabs(f.poly[0].z - ts.level) < za::fabs(level - ts.level) || level == ts.level)
            {
                level = f.poly[0].z;
            }
        }
        Con_Printf("geomodwater: the flood's level %.2f (the test's estimate %.1f)\n", level, ts.level);
        blastcarve::Plan plan;
        const glm::dvec3 ctr = blastcarve::lastPlan(plan) ? plan.centre : ts.hit;
        const double     r   = blastcarve::lastPlan(plan) ? plan.radius : 48.0;
        for (double x = -r; x <= r; x += 2.0)
        {
            for (double y = -r; y <= r; y += 2.0)
            {
                const glm::dvec3 q{ctr.x + x, ctr.y + y, level - 1.5};
                if (compiled(q) != CONTENTS_SOLID || now(q) != ts.kind ||
                    now(q + glm::dvec3{0.0, 0.0, 3.0}) == CONTENTS_SOLID)
                {
                    continue;
                }
                ++wet;
                if (!covered(q))
                {
                    if (bare == 0)
                    {
                        char col[160] = {};
                        for (int dz = 0; dz < 16; ++dz)
                        {
                            const int v = now(glm::dvec3{q.x, q.y, level + 1.5 - dz});
                            col[dz]     = v == CONTENTS_SOLID ? '#' : v == CONTENTS_EMPTY ? '.' : '~';
                        }
                        Con_Printf("geomodwater: column under it from the level down: %s\n", col);
                    }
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
            "geomodwater: mesh faces=%d (left out: %d no texture, %d no template) verts=%d stOff=%d "
            "shoreOnFloods=%d staleShore=%d held=%d; carved under "
            "the surface %d wet, %d bare (no surface over), %d dry\n",
            ms.faces,
            ms.noTex,
            ms.noTmpl,
            ms.verts,
            ms.stOff,
            ms.shoreOnFloods,
            ms.staleShore,
            held ? 1 : 0,
            wet,
            bare,
            c.belowEmpty);
        t.check(ms.current && ms.faces > 0, name, "the wave mesh holds the flood's surface");
        t.check(ms.stOff == 0, name, "its texture's coordinates the pool's own (its template's texinfo)");
        t.check(ms.staleShore == 0, name, "no shore (foam) left where the wall was");
        t.check(ms.shoreOnFloods > 0, name, "a shore (foam) at the crater's walls");
        t.check(held, name, "the flood's models left out (drawn as the pool's liquid)");
        t.check(wet > 0 && bare == 0,
                name,
                va("a surface over all the crater's liquid open to the air (%d of %d bare)", bare, wet));
        Con_Printf("geomodwater: mesh cost: %d faces made in %.2f ms (on the pool for a flood's), put in place in %.2f ms\n",
                   ms.meshFaces,
                   ms.buildMs,
                   ms.swapMs);
        t.check(c.belowEmpty == 0, name, "no carved point under the surface dry");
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
