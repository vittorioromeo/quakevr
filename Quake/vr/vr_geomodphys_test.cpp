// vr_geomodphys_test.cpp -- the carved world's physics, light and grass self-test (geomodphys: vr_box3d_carve.cpp,
// vr_lighting.cpp's carved discard, vr_carvedecor.hpp; Misc/quakevr/geomodphys_test.sh). vr_geomodphys_test <phase>,
// each phase ending on "geomodphys_<phase>: N passed, M failed" (a waiting phase runs again each frame until its
// condition, then says its verdict):
//   floor      -- (e1m1) a real blast (blastcarve, twice a rocket's) on the floor before the start; floorwait: the
//                 level's Box3D shape made again for the box, a line down through the crater's middle passing the old
//                 floor, one 160 units away still meeting it; then a loose pickup dropped over the crater;
//                 floorcheck (once it rests): it lies in the crater, under the old floor.
//   wall       -- a hole carved through the thinnest wall near the start (a cylinder, deform::carveWorld); wallwait:
//                 the shape made again, a line through the hole passing, one through the wall beside it stopped; a
//                 pickup thrown at the hole; wallcheck (once it rests or passes): it went through, beyond the wall.
//   light      -- the flashlight's shadow tiles drawn with the carved world's discard since the start (a light that
//                 reaches a box: lighting::carvedShadowLights); viewfloor / viewwall place the player (screenshots).
//   grass      -- (e1m3) the player over the widest grassy floor, a blast on it; grasscheck: the blades in the crater's
//                 middle left out, those 100 units out all shown, some left out in all; grassundo, grassundoback,
//                 grassundocheck: a piece of the carved floor removed (its blades left out) and the removal undone
//                 (brushes::undo): the blades whose floor is back shown again in place; grassblast2 (mp_geomod,
//                 e1m1, its walls carved before): a crater there, each call's 60 units on (over the last's edge).
//   moss       -- a ceiling's moss strand near the player, the ceiling round its root carved (a sphere); mosscheck:
//                 the strands at the root left out, those 200 units away as they were.
//   webs       -- (e1m3, vr_amb_webs 3) a web near the player, the world round it carved (a sphere); webscheck: it is
//                 left out (its anchor's surface gone), the webs 200..400 away as they were.
//   grassclips -- before the blast, a strip of the grass there cut each time; grassclipscheck: its clippings that lay
//                 over the hole fell into it, none lies on the air (carvebits).
//   viewgrass  -- the player looking down at the grass's crater (screenshots).
//   geomodoff  -- (e1m1, vr_geomod 0) the level's Box3D shape whole, one shape.
//   seam       -- (e1m1, geomodbox3d) a flat floor near the start, the level's chunks set so that a seam crosses it
//                 (vr_box3d_level_chunk); seamwhole: the level one shape (0); seamgo: a pickup slid across it;
//                 seamcheck (once it rests): it went from one chunk's floor to the next's, and (the second time) it
//                 rests where it did with the level whole (the seams collide as the whole mesh does).
// floorwait and wallwait also check that the carve made again only the level's chunks it met.
//   deep       -- (e1m1, craterfloor) blasts at one spot of a clear floor, each where the last one's hole ended: deep <n:6>
//                 <frames apart:1>; deepdrop: the map's crates and pickups dropped in, one after
//                 the other; deepcheck (once they rest): every one lies in the crater, none under it. deepsaved: the same after a save and its load.
//   edge       -- (craterfloor) a crater, and a pickup slid over its box's side where the floor is whole;
//                 (e1m3) edgeplain: the same slide on the map loaded again without the crater (edgeslid, edgeplainslid: their ends).
//   stress     -- (any map) blasts all over it, up to four at one spot, its static brush models too: stress <n> <seed>
//   sample     -- (any map, any carve) points in and round the carved boxes, short lines from each along the axes and
//                 aslant: the game's trace and Box3D's cast end at the same place. sample <points a box> [<a name>]

#include "vr_carve_observations.hpp"
#include "glm/vec2.hpp"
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
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_geomodphys_test.hpp"

namespace qvr::geomodphys
{
namespace
{

// The test's own (one local server).
struct State
{
    glm::dvec3      floorAt{0.0};                          // the floor crater's blast point
    glm::dvec3      wallFace{0.0}, wallDir{1.0, 0.0, 0.0}; // the hole's middle on the near face, into the wall
    double          wallThick = 0.0;
    glm::dvec3      grassAt{0.0};                     // the grass crater's blast point
    int             grassBlasts = 0;                  // grassblast2's craters so far
    int             grassGone   = 0;                  // grassundo: the blades left out before it
    int             grassBack   = 0;                  // ... and those shown again so far
    glm::dvec3      webAt{0.0};                       // the web whose surface went
    int             webFarAll = 0, webFarShown = 0;   // the webs 200..400 away before
    glm::dvec3      mossRoot{0.0};                    // the strand whose ceiling went
    int             mossFarAll = 0, mossFarShown = 0; // the strands 200..400 away before
    int             prop         = 0;                 // the dropped or thrown pickup's edict
    int             frames       = 0;                 // a waiting phase's frames so far
    int             still        = 0;                 // ... the frames the prop has been still
    int             lightsBefore = 0;
    glm::dvec3      seamAt{0.0};         // the seam's floor (seam)
    glm::dvec3      slid[2]{};           // where the slid pickup rested: chunked, whole
    int             slides  = 0;         // the slides done
    bool            chunked = false;     // this slide's level in chunks
    double          lift[2]{}, tip[2]{}; // each slide's most height over the floor, most pitch or roll (degrees)
    glm::dvec3      deepAt{0.0};         // the deep crater's spot on the old floor, and its bottom's height
    double          deepZ     = 0.0;
    bool            deepFound = false;
    bool            edgeFound = false;
    glm::dvec3      edgeFrom{0.0}, edgeWay{1.0, 0.0, 0.0}; // the edge's slide: its start, its way
    glm::dvec3      edgeRest[2]{}; // where the pickup slid along the box's edge rests: before the carve, after
    double          edgeLift[2]{}; // ... its most height over the floor
    za::Vector<int> dropped;       // the crates and pickups dropped in it
    za::SizeT       dropNext = 0;  // ... the next to drop
};
State st; // seat-shared: the self-test's (one server)

[[nodiscard]] trace_t line(const glm::dvec3& a, const glm::dvec3& b, edict_t* pass)
{
    return worldtrace::serverLine(glm::vec3{a}, glm::vec3{b}, pass);
}

[[nodiscard]] bool solidAt(const glm::dvec3& p)
{
    return worldtrace::contents(glm::vec3{p}) == CONTENTS_SOLID;
}

[[nodiscard]] glm::dvec3 originOf(const edict_t* e)
{
    return glm::dvec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
}

// A blast as T_RadiusDamage's (vr_geomodx_test.cpp blastAt): an inflictor 4 out of the surface flying into it.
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

// The next entity after `after` with a model whose class begins with `kind`: its number (0: none).
[[nodiscard]] int nextOf(const char* kind, int after)
{
    for (int i = glm::max(svs.maxclients, after) + 1; i < qcvm->num_edicts; ++i)
    {
        const edict_t* e = EDICT_NUM(i);
        if (!e->free && e->v.modelindex != 0.f && !strncmp(PR_GetString(e->v.classname), kind, strlen(kind)))
        {
            return i;
        }
    }
    return 0;
}

// A pickup lying in the map (not the player's), made a loose physics object (vr_physics_loose) next frame: its number.
[[nodiscard]] int pickup(int skip)
{
    const int first = nextOf("item_", 0);
    return first > 0 && first == skip ? nextOf("item_", first) : first;
}

void put(edict_t* e, const glm::dvec3& at, const glm::dvec3& vel)
{
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i]   = static_cast<float>(at[i]);
        e->v.velocity[i] = static_cast<float>(vel[i]);
    }
    e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(e, false);
}

void look(edict_t* player, const glm::dvec3& eye, const glm::dvec3& at)
{
    const glm::dvec3 d    = at - eye;
    player->v.origin[0]   = static_cast<float>(eye.x);
    player->v.origin[1]   = static_cast<float>(eye.y);
    player->v.origin[2]   = static_cast<float>(eye.z - 22.0); // (the eye 22 over the origin)
    player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
    player->v.angles[0] = player->v.v_angle[0] = static_cast<float>(
        -glm::degrees(glm::atan(d.z, glm::length(glm::dvec2{d.x, d.y}))));
    player->v.angles[1] = player->v.v_angle[1] = static_cast<float>(glm::degrees(glm::atan(d.y, d.x)));
    player->v.angles[2] = player->v.v_angle[2] = 0.f;
    player->v.fixangle                         = 1.f;
    SV_LinkEdict(player, false);
}

// The thinnest wall (a world solid 16..96 thick with open floor on both sides) from the start and the pickups, along
// the axes: its near face at 40 over the floor.
// Where to look from: the player, the map's items, lights and starts, and a grid 64 apart round each out to `grid`.
[[nodiscard]] za::Vector<glm::dvec3> startsOf(edict_t* player, double grid)
{
    za::Vector<glm::dvec3> starts;
    za::Vector<glm::dvec3> seeds;
    seeds.pushBack(originOf(player));
    for (int i = 1; i < qcvm->num_edicts; ++i)
    {
        edict_t*    e = EDICT_NUM(i);
        const char* k = e->free ? "" : PR_GetString(e->v.classname);
        if (!strncmp(k, "item_", 5) || !strncmp(k, "info_player", 11) || !strncmp(k, "light", 5) ||
            !strncmp(k, "weapon_", 7))
        {
            seeds.pushBack(originOf(e));
        }
    }
    for (const glm::dvec3& o : seeds)
    {
        for (double dx = -grid; dx <= grid; dx += 64.0)
        {
            for (double dy = -grid; dy <= grid; dy += 64.0)
            {
                starts.pushBack(o + glm::dvec3{dx, dy, 0.0});
            }
        }
    }
    return starts;
}

bool findWall(edict_t* player)
{
    const za::Vector<glm::dvec3> starts  = startsOf(player, 256.0);
    const glm::dvec3             dirs[4] = {{1.0, 0.0, 0.0}, {-1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, -1.0, 0.0}};
    bool                         found   = false;
    for (const glm::dvec3& s0 : starts)
    {
        const trace_t down = line(s0, s0 - glm::dvec3{0.0, 0.0, 256.0}, player);
        if (down.fraction >= 1.f || down.plane.normal[2] < 0.99f || down.startsolid || down.allsolid)
        {
            continue;
        }
        const double floorZ = down.endpos[2];
        for (const glm::dvec3& dir : dirs)
        {
            const glm::dvec3 s{s0.x, s0.y, floorZ + 40.0};
            const trace_t    t = line(s, s + dir * 512.0, player);
            if (t.fraction >= 1.f || t.startsolid || t.ent != qcvm->edicts || glm::abs(t.plane.normal[2]) > 0.01f ||
                t.fraction * 512.f < 64.f)
            {
                continue;
            }
            const glm::dvec3 face{t.endpos[0], t.endpos[1], t.endpos[2]};
            double           thick = 0.0;
            while (thick < 100.0 && solidAt(face + dir * (thick + 1.0)))
            {
                thick += 1.0;
            }
            if (thick < 16.0 || thick > 96.0)
            {
                continue;
            }
            // (open on the far side: room for a box 64 on, a floor under it, and the wall solid round the hole)
            const glm::dvec3 behind = face + dir * (thick + 64.0);
            const trace_t    fl     = line(behind, behind - glm::dvec3{0.0, 0.0, 128.0}, player);
            const glm::dvec3 side   = glm::dvec3{-dir.y, dir.x, 0.0};
            bool             ok     = !solidAt(behind) && fl.fraction < 1.f && glm::abs(fl.endpos[2] - floorZ) < 24.0 &&
                                      solidAt(face + dir * (thick * 0.5) + side * 56.0) &&
                                      solidAt(face + dir * (thick * 0.5) - side * 56.0) &&
                                      solidAt(face + dir * (thick * 0.5) + glm::dvec3{0.0, 0.0, 56.0});
            ok                      = ok && !geomod::skyIn(face - 120.0, face + 120.0);
            if (ok && (!found || thick < st.wallThick))
            {
                found        = true;
                st.wallFace  = face;
                st.wallDir   = dir;
                st.wallThick = thick;
            }
        }
    }
    return found;
}

// The boxes' sides against the game's traces (sample): from points in and round the carved boxes, 14 short lines each.
// `through`: the game stops, Box3D goes on (a prop falls out of the world); `early`: Box3D stops, the game goes on (a
// wall nobody sees).
struct Sampled
{
    int lines = 0, through = 0, early = 0;
    int bare = 0, ghost = 0;  // ... the map's own, carved or not: a solid without a drawn face (the sky, a bare brush),
                              // a face without a solid
    int side = 0, models = 0; // of `through`: on a carved box's own side, on a brush model
    int shownThrough = 0, shownEarly = 0;
};

// How far p is from the nearest carved box's side it lies on (within the side's rectangle); 1e9: from all.
[[nodiscard]] double offSide(const glm::dvec3& p)
{
    double best = 1e9;
    for (int b = 0; b < geomod::boxCount(); ++b)
    {
        glm::vec3 lo{0.f}, hi{0.f};
        geomod::box(b, lo, hi);
        bool within = true;
        for (int k = 0; k < 3; ++k)
        {
            within = within && p[k] > lo[k] - 0.1 && p[k] < hi[k] + 0.1;
        }
        for (int k = 0; k < 3 && within; ++k)
        {
            best = glm::min(best, glm::min(glm::abs(p[k] - lo[k]), glm::abs(p[k] - hi[k])));
        }
    }
    return best;
}

// Whether the world has no drawn face at p, but the sky's or none: Box3D's level (made of the faces) never had one there.
[[nodiscard]] bool bareAt(const glm::dvec3& p)
{
    const qmodel_t* w = hull::carvedWorldModel();
    for (int i = 0; w && i < w->nummodelsurfaces; ++i)
    {
        const msurface_t& f = w->surfaces[w->firstmodelsurface + i];
        const glm::dvec3  n{f.plane->normal[0], f.plane->normal[1], f.plane->normal[2]};
        if ((f.flags & SURF_DRAWSKY) || glm::abs(glm::dot(n, p) - f.plane->dist) > 0.5)
        {
            continue;
        }
        const auto corner = [&](int k)
        {
            const int    e = w->surfedges[f.firstedge + k % f.numedges];
            const float* v = e > 0 ? w->vertexes[w->edges[e].v[0]].position : w->vertexes[w->edges[-e].v[1]].position;
            return glm::dvec3{v[0], v[1], v[2]};
        };
        bool left = true, right = true; // (of each edge, within half a unit)
        for (int k = 0; k < f.numedges; ++k)
        {
            const glm::dvec3 c = corner(k), along = corner(k + 1) - c;
            const double     d = glm::dot(glm::cross(n, along), p - c) / glm::max(glm::length(along), 1e-6);
            left               = left && d > -0.5;
            right              = right && d < 0.5;
        }
        if (left || right)
        {
            return false;
        }
    }
    return w != nullptr;
}

// Whether the map as compiled is open on both sides of p along dir: a drawn face with nothing solid behind it (the map
// maker's illusionary brushes), which Box3D's level has had as a wall all along.
[[nodiscard]] bool ghostAt(const glm::dvec3& p, const glm::dvec3& dir)
{
    int before = 0, behind = 0;
    (void)hull::worldSolidAt(p - dir * 0.5, before);
    (void)hull::worldSolidAt(p + dir * 0.5, behind);
    return before != CONTENTS_SOLID && behind != CONTENTS_SOLID;
}

void sampleBox(const glm::dvec3& lo, const glm::dvec3& hi, int points, za::U32& seed, edict_t* pass, Sampled& s)
{
    constexpr double reach = 48.0, apart = 2.0; // (a Box3D hull's faces, its corners joined, lie up to 2 off)
    const auto       next = [&seed]
    {
        seed = seed * 1664525u + 1013904223u;
        return static_cast<double>(seed >> 8) / 16777216.0;
    };
    for (int i = 0; i < points; ++i)
    {
        glm::dvec3 p{};
        for (int k = 0; k < 3; ++k)
        {
            p[k] = lo[k] - 6.0 + (hi[k] - lo[k] + 12.0) * next();
        }
        if (worldtrace::contents(glm::vec3{p}) == CONTENTS_SOLID || worldtrace::contents(glm::vec3{p}) == CONTENTS_SKY)
        {
            continue;
        }
        for (int d = 0; d < 14; ++d)
        {
            glm::dvec3 dir{0.0};
            if (d < 6)
            {
                dir[d / 2] = d & 1 ? 1.0 : -1.0;
            }
            else
            {
                const int c = d - 6;
                dir         = glm::dvec3{c & 1 ? 0.61 : -0.57, c & 2 ? 0.53 : -0.59, c & 4 ? 0.58 : -0.56};
            }
            const glm::dvec3 q = p + dir * reach;
            const trace_t    t = line(p, q, pass);
            if (t.startsolid || t.allsolid)
            {
                continue;
            }
            const glm::dvec3 end{t.endpos[0], t.endpos[1], t.endpos[2]};
            if (t.fraction < 1.f && worldtrace::contents(glm::vec3{end + dir * 0.5}) == CONTENTS_SKY)
            {
                continue; // (the sky's walls: no faces in Box3D's level)
            }
            glm::vec3    hit{0.f};
            int          who  = 0;
            const bool   met  = box3d::solidLine(glm::vec3{p}, glm::vec3{q}, hit, &who);
            const double game = t.fraction < 1.f ? glm::length(end - p) : reach * 2.0;
            const double box  = met ? glm::length(glm::dvec3{hit} - p) : reach * 2.0;
            // (the line's end near a surface: one finds it, the other just not)
            if ((t.fraction >= 1.f && box > reach - 2.0) || (!met && game > reach - 2.0))
            {
                continue;
            }
            ++s.lines;
            if (glm::abs(game - box) <= apart)
            {
                continue;
            }
            // (a line along a face, or through an edge: the next lines 0.3 units beside it must say the same; 1.2 at a
            // box's own side, which ends 1 unit under the rock's surface: a gap no prop gets into, sidesOf)
            const double beside = game < box && offSide(end) < 0.2 ? 1.2 : 0.3;
            int          same   = 0;
            for (int k = 0; k < 4; ++k)
            {
                const glm::dvec3 w = glm::normalize(glm::cross(dir, glm::dvec3{0.31, 0.47, 0.82})) *
                                     (k & 1 ? beside : -beside);
                const glm::dvec3 o = k & 2 ? glm::cross(dir, w) : w;
                const trace_t    u = line(p + o, q + o, pass);
                glm::vec3        h{0.f};
                const bool       m = box3d::solidLine(glm::vec3{p + o}, glm::vec3{q + o}, h);
                const double     a = u.fraction < 1.f ? u.fraction * glm::length(q - p) : reach * 2.0;
                const double     b = m ? glm::length(glm::dvec3{h} - p - o) : reach * 2.0;
                same += !u.startsolid && glm::abs(a - b) > apart && (a < b) == (game < box) ? 1 : 0;
            }
            if (same < 4)
            {
                continue;
            }
            const bool   through = game < box;
            const int    num     = through && t.ent ? NUM_FOR_EDICT(t.ent) : 0;
            const double off     = through ? offSide(end) : 0.0;
            if (through ? num == 0 && off >= 0.2 && bareAt(end) : who == 0 && ghostAt(glm::dvec3{hit}, glm::normalize(dir)))
            {
                ++(through ? s.bare : s.ghost); // (the same before any carve)
                continue;
            }
            ++(through ? s.through : s.early);
            s.side += through && off < 0.2 ? 1 : 0;
            s.models += num > 0 ? 1 : 0;
            int& shown = through ? s.shownThrough : s.shownEarly;
            if (++shown <= 8)
            {
                Con_Printf(
                    "geomodphys: sample -- %s from (%.1f %.1f %.1f) to (%.1f %.1f %.1f): the game %.1f, box3d %.1f (%s %d %s); "
                    "the game stops on %s, %.2f from a box's side, normal (%.2f %.2f %.2f)\n",
                    through ? "THROUGH" : "EARLY",
                    p.x,
                    p.y,
                    p.z,
                    q.x,
                    q.y,
                    q.z,
                    game,
                    box,
                    met ? PR_GetString(EDICT_NUM(who)->v.classname) : "nothing",
                    who,
                    met ? PR_GetString(EDICT_NUM(who)->v.model) : "",
                    t.fraction < 1.f && t.ent ? PR_GetString(t.ent->v.classname) : "nothing",
                    off,
                    t.plane.normal[0],
                    t.plane.normal[1],
                    t.plane.normal[2]);
            }
        }
    }
}

// The line a pickup slides on over the side of the carve's box lo..hi round `at` (edge), the crater out of its reach:
// its start and its way; false: none of the four sides has level floor with room over it all the way.
[[nodiscard]] bool besideFloor(const glm::dvec3& at,
                               const glm::dvec3& lo,
                               const glm::dvec3& hi,
                               edict_t*          pass,
                               glm::dvec3&       from,
                               glm::dvec3&       way)
{
    for (int k = 0; k < 4; ++k)
    {
        const int    along = k & 1, beside = along ^ 1;
        const double out = k & 2 ? 1.0 : -1.0;
        glm::dvec3   w{0.0}, o{0.0}, p = at;
        w[along]  = 1.0;
        o[beside] = out;
        p[along]  = lo[along] - 24.0; // (starts outside the box, slides in over its corner)
        p[beside] = (k & 2 ? hi : lo)[beside] + out * 6.0;
        bool ok   = true;
        for (double d = -18.0; d <= 200.0 && ok; d += 8.0)
        {
            for (int j = 0; j < 2 && ok; ++j)
            {
                const glm::dvec3 q = p + w * d + o * (18.0 * j);
                const trace_t    t = line(q + glm::dvec3{0.0, 0.0, 56.0}, q - glm::dvec3{0.0, 0.0, 8.0}, pass);
                ok                 = !t.startsolid && t.fraction < 1.f && glm::abs(t.endpos[2] - at.z) < 0.5;
            }
        }
        if (ok)
        {
            from = p + glm::dvec3{0.0, 0.0, 2.0};
            way  = w;
            return true;
        }
    }
    return false;
}

// A waiting phase: again next frame (its own verdict then), until `done` or `most` frames.
bool waitFor(bool done, int most, const char* again)
{
    if (!done && ++st.frames < most)
    {
        Cbuf_InsertText(va("wait\nvr_geomodphys_test %s\n", again));
        return true;
    }
    return false;
}

// A world floor near the start with room round it (no wall within 80 of it at 40 up, no sky near); `slide`: also the
// floor at its height 96 either side along x, and 256 or more from x 0 (a seam can be put there: seam).
[[nodiscard]] bool clearFloor(edict_t* player, bool slide, glm::dvec3& at)
{
    const za::Vector<glm::dvec3> starts = startsOf(player, 128.0);
    for (const glm::dvec3& p : starts)
    {
        const trace_t down  = line(p, p - glm::dvec3{0.0, 0.0, 256.0}, player);
        bool          clear = down.fraction < 1.f && down.plane.normal[2] > 0.99f && down.ent == qcvm->edicts &&
                              !down.startsolid && !down.allsolid;
        for (int k = 0; k < 8 && clear; ++k)
        {
            const glm::dvec3 q{down.endpos[0], down.endpos[1], down.endpos[2] + 40.0};
            const glm::dvec3 w{glm::cos(k * 0.785398), glm::sin(k * 0.785398), 0.0};
            clear = line(q, q + w * 80.0, player).fraction >= 1.f;
        }
        const glm::dvec3 f{down.endpos[0], down.endpos[1], down.endpos[2]};
        for (int side = -1; side <= 1 && clear && slide; side += 2)
        {
            const glm::dvec3 q = f + glm::dvec3{96.0 * side, 0.0, 0.0};
            const trace_t    d = line(q + glm::dvec3{0.0, 0.0, 32.0}, q - glm::dvec3{0.0, 0.0, 8.0}, player);
            clear = clear && d.fraction < 1.f && !d.startsolid && glm::abs(d.endpos[2] - f.z) < 0.25f &&
                    line(f + glm::dvec3{0.0, 0.0, 8.0}, q + glm::dvec3{0.0, 0.0, 8.0}, player).fraction >= 1.f;
        }
        if (clear && slide)
        {
            clear = glm::abs(f.x) >= 256.0;
        }
        if (clear && !geomod::skyIn(f - 96.0, f + 96.0))
        {
            at = f;
            return true;
        }
    }
    return false;
}

QVR_DEBUG_CMD void test_f()
{
    if (!sv.active || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_geomodphys_test <phase> (a local game)\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
        return;
    const char* phase = Cmd_Argv(1);
    char        name[64];
    q_snprintf(name, sizeof(name), "geomodphys_%s", phase);
    testkit::Tally t;
    if (!player)
    {
        t.check(false, name, "a player");
        t.verdict(name);
        return;
    }
    const glm::dvec3 up{0.0, 0.0, 1.0};
    if (!strcmp(phase, "floor"))
    {
        const bool found = clearFloor(player, false, st.floorAt);
        if (t.check(found, name, "a clear floor near the start"))
        {
            const blastcarve::Outcome out = blastAt(st.floorAt, up, 240.f);
            t.check(out == blastcarve::Outcome::Queued, name, va("the floor blasted (%s)", blastcarve::outcomeName(out)));
            t.check(!solidAt(st.floorAt - up * 8.0), name, "the crater open under the old floor");
            Con_Printf("geomodphys: floor crater at (%.0f %.0f %.0f), %d boxes\n",
                       st.floorAt.x,
                       st.floorAt.y,
                       st.floorAt.z,
                       geomod::boxCount());
        }
        st.frames = 0;
    }
    else if (!strcmp(phase, "floorwait") || !strcmp(phase, "wallwait"))
    {
        const bool wall = !strcmp(phase, "wallwait");
        if (waitFor(box3d::levelCarveVersion() == geomod::version(), 60, phase))
        {
            return;
        }
        t.check(box3d::levelCarveVersion() == geomod::version(), name, "the level's shape made again for the boxes");
        int parts = 0, remade = 0;
        box3d::levelParts(parts, remade);
        Con_Printf("geomodphys: %s -- the carve made again %d of the level's %d chunks\n", phase, remade, parts);
        t.check(parts > 8 && remade >= 1 && remade <= 8,
                name,
                va("the carve made again only the chunks it met (%d of %d, 1 to 8)", remade, parts));
        glm::vec3 hit{0.f};
        if (!wall)
        {
            const glm::dvec3 a = st.floorAt + up * 32.0, b = st.floorAt - up * 12.0;
            const bool       h = box3d::levelLine(glm::vec3{a}, glm::vec3{b}, hit);
            t.check(!h, name, va("a line down the crater passes the old floor (met at z %.1f)", h ? hit.z : 0.f));
            // (just outside the crater's box on each side where the map's floor goes on at its height: Box3D's too)
            glm::vec3 lo{0.f}, hi{0.f};
            if (geomod::boxCount() > 0) // (a blast that carved nothing: no box)
            {
                geomod::box(geomod::boxCount() - 1, lo, hi);
            }
            int              sides = 0, met = 0;
            const glm::dvec3 outs[4] = {{hi.x + 6.0, st.floorAt.y, st.floorAt.z},
                                        {lo.x - 6.0, st.floorAt.y, st.floorAt.z},
                                        {st.floorAt.x, hi.y + 6.0, st.floorAt.z},
                                        {st.floorAt.x, lo.y - 6.0, st.floorAt.z}};
            for (const glm::dvec3& q : outs)
            {
                const trace_t d = line(q + up * 32.0, q - up * 4.0, player);
                if (d.fraction < 1.f && !d.startsolid && glm::abs(d.endpos[2] - st.floorAt.z) < 0.5f)
                {
                    sides++;
                    met += box3d::levelLine(glm::vec3{q + up * 32.0}, glm::vec3{q - up * 4.0}, hit) &&
                                   glm::abs(hit.z - st.floorAt.z) < 1.0
                               ? 1
                               : 0;
                }
            }
            t.check(sides > 0 && met == sides, name, va("lines just outside the box meet the floor (%d of %d)", met, sides));
            st.prop = pickup(0);
            if (t.check(st.prop > 0, name, "a pickup to drop"))
            {
                Cbuf_InsertText(va("vr_physics_loose %d\n", st.prop));
                put(EDICT_NUM(st.prop), st.floorAt + up * 48.0, glm::dvec3{0.0});
            }
        }
        else
        {
            const glm::dvec3 a = st.wallFace - st.wallDir * 8.0, b = st.wallFace + st.wallDir * (st.wallThick + 8.0);
            t.check(!box3d::levelLine(glm::vec3{a}, glm::vec3{b}, hit), name, "a line through the hole passes");
            const glm::dvec3 side{-st.wallDir.y, st.wallDir.x, 0.0};
            t.check(box3d::levelLine(glm::vec3{a + side * 96.0}, glm::vec3{b + side * 96.0}, hit),
                    name,
                    "a line through the wall 96 beside it is stopped");
            st.prop = pickup(st.prop);
            if (t.check(st.prop > 0, name, "a pickup to throw"))
            {
                Cbuf_InsertText(va("vr_physics_loose %d\n", st.prop));
                put(EDICT_NUM(st.prop), st.wallFace - st.wallDir * 48.0, st.wallDir * 500.0 + up * 60.0);
            }
        }
        st.frames = 0;
        st.still  = 0;
    }
    else if (!strcmp(phase, "floorcheck") || !strcmp(phase, "wallcheck"))
    {
        const bool wall   = !strcmp(phase, "wallcheck");
        edict_t*   e      = st.prop > 0 ? EDICT_NUM(st.prop) : nullptr;
        const bool moving = e && !e->free &&
                            glm::length(glm::vec3{e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]}) > 1.f;
        st.still          = moving ? 0 : st.still + 1;
        const bool past   = e && wall && glm::dot(originOf(e) - st.wallFace, st.wallDir) > st.wallThick + 16.0;
        if (waitFor(!e || e->free || (wall && past) || st.still > 20, 600, phase))
        {
            return;
        }
        if (t.check(e && !e->free, name, "the pickup still there"))
        {
            const glm::dvec3 p = originOf(e);
            Con_Printf("geomodphys: %s -- the pickup at (%.1f %.1f %.1f), box3d prop %d, %d frames\n",
                       phase,
                       p.x,
                       p.y,
                       p.z,
                       box3d::isBox3DProp(st.prop) ? 1 : 0,
                       st.frames);
            t.check(box3d::isBox3DProp(st.prop), name, "a Box3D prop");
            if (wall)
            {
                t.check(past, name, "thrown at the hole, it went through the wall");
            }
            else
            {
                t.check(glm::length(glm::dvec2{p.x - st.floorAt.x, p.y - st.floorAt.y}) < 48.0 && p.z < st.floorAt.z - 4.0,
                        name,
                        "dropped over the crater, it lies in it, under the old floor");
            }
        }
    }
    else if (!strcmp(phase, "sample"))
    {
        const int points = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 200;
        if (Cmd_Argc() > 3)
        {
            q_snprintf(name, sizeof(name), "geomodphys_sample_%s", Cmd_Argv(3));
        }
        char again[96];
        q_snprintf(again, sizeof(again), "sample %d %s", points, Cmd_Argc() > 3 ? Cmd_Argv(3) : "");
        if (waitFor(box3d::levelCarveVersion() == geomod::version(), 200, again))
        {
            return;
        }
        t.check(geomod::boxCount() > 0 && box3d::levelCarveVersion() == geomod::version(), name, "carved, and Box3D has it");
        Sampled s;
        za::U32 seed = 20261218u;
        for (int b = 0; b < geomod::boxCount(); ++b)
        {
            glm::vec3 lo{0.f}, hi{0.f};
            geomod::box(b, lo, hi);
            sampleBox(glm::dvec3{lo}, glm::dvec3{hi}, points, seed, player, s);
        }
        Con_Printf("geomodphys: sample -- %d boxes, %d lines, %d go through in box3d (%d on a box's side, %d on a brush model), %d stop early in box3d; %d on a bare solid, %d on a ghost face\n",
                   geomod::boxCount(),
                   s.lines,
                   s.through,
                   s.side,
                   s.models,
                   s.early,
                   s.bare,
                   s.ghost);
        t.check(s.lines > 100, name, va("lines that meet something (%d)", s.lines));
        t.check(s.through == 0, name, va("nothing goes through what stops the game's traces (%d of %d)", s.through, s.lines));
        t.check(s.early == 0, name, va("nothing stops where the game's traces go on (%d of %d)", s.early, s.lines));
        st.frames = 0;
    }
    else if (!strcmp(phase, "stress"))
    {
        const int                    blasts = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 40;
        za::U32                      seed   = Cmd_Argc() > 3 ? static_cast<za::U32>(atoi(Cmd_Argv(3))) : 1u;
        const za::Vector<glm::dvec3> from   = startsOf(player, 0.0);
        const auto                   next   = [&seed]
        {
            seed = seed * 1664525u + 1013904223u;
            return static_cast<double>(seed >> 8) / 16777216.0;
        };
        const auto anyWay = [&next]
        {
            const glm::dvec3 d{next() * 2.0 - 1.0, next() * 2.0 - 1.0, next() * 2.0 - 1.0};
            return glm::length(d) > 0.05 ? glm::normalize(d) : glm::dvec3{0.0, 0.0, -1.0};
        };
        int        carved = 0, models = 0;
        const auto shoot = [&](const glm::dvec3& a, const glm::dvec3& dir, int times)
        {
            // (more than once: each where the last one's hole ends, so the crater goes deep)
            for (int i = 0; i < times; ++i)
            {
                const trace_t t = line(a, a + dir * 1024.0, player);
                if (t.startsolid || t.fraction >= 1.f)
                {
                    return;
                }
                const glm::dvec3 n{t.plane.normal[0], t.plane.normal[1], t.plane.normal[2]};
                const glm::dvec3 at{t.endpos[0], t.endpos[1], t.endpos[2]};
                const int        num = t.ent ? NUM_FOR_EDICT(t.ent) : 0;
                if (blastAt(at, n, static_cast<float>(100.0 + 140.0 * next())) == blastcarve::Outcome::Queued)
                {
                    ++carved;
                    models += num > 0 && geomod::carvableEntity(num) ? 1 : 0;
                }
            }
        };
        // (the static brush models first: a func_wall carves as the world does)
        for (int i = nextOf("func_", 0); i > 0; i = nextOf("func_", i))
        {
            const edict_t* e = EDICT_NUM(i);
            if (geomod::carvableEntity(i) && static_cast<int>(e->v.solid) == SOLID_BSP && models < 12)
            {
                const glm::dvec3 lo{e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]};
                const glm::dvec3 hi{e->v.absmax[0], e->v.absmax[1], e->v.absmax[2]};
                for (int k = 0; k < 6; ++k)
                {
                    const glm::dvec3 dir = anyWay();
                    const glm::dvec3 mid = lo + (hi - lo) * glm::dvec3{next(), next(), next()};
                    shoot(mid - dir * (glm::length(hi - lo) * 0.5 + 32.0), dir, 1 + static_cast<int>(next() * 2.0));
                }
            }
        }
        for (int i = 0; i < blasts && !from.empty(); ++i)
        {
            const za::SizeT k = static_cast<za::SizeT>(next() * static_cast<double>(from.size()));
            shoot(from[k], anyWay(), 1 + static_cast<int>(next() * 4.0));
        }
        Con_Printf("geomodphys: stress -- %d blasts carved (%d on brush models), %d boxes\n",
                   carved,
                   models,
                   geomod::boxCount());
        t.check(carved > 0, name, va("blasts all over the map (%d carved)", carved));
        st.frames = 0;
    }
    else if (!strcmp(phase, "deep"))
    {
        // (a blast each `apart` frames, each where the last one's hole ended)
        const int blasts = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 6,
                  apart  = Cmd_Argc() > 3 ? glm::max(atoi(Cmd_Argv(3)), 1) : 1;
        if (st.frames == 0)
        {
            st.deepFound = clearFloor(player, false, st.deepAt);
            st.deepZ     = st.deepAt.z;
        }
        if (st.deepFound && st.frames % apart == 0)
        {
            (void)blastAt(glm::dvec3{st.deepAt.x, st.deepAt.y, st.deepZ}, up, 240.f);
            st.deepZ = line(st.deepAt + up * 8.0, st.deepAt - up * 512.0, player).endpos[2];
        }
        char again[64];
        q_snprintf(again, sizeof(again), "deep %d %d", blasts, apart);
        if (waitFor(!st.deepFound, (blasts - 1) * apart + 1, again))
        {
            return;
        }
        Con_Printf("geomodphys: deep crater at (%.0f %.0f %.0f), its bottom %.1f under the floor, %d boxes\n",
                   st.deepAt.x,
                   st.deepAt.y,
                   st.deepAt.z,
                   st.deepAt.z - st.deepZ,
                   geomod::boxCount());
        t.check(st.deepFound && st.deepAt.z - st.deepZ > 24.0, name, va("a deep crater (%.1f)", st.deepAt.z - st.deepZ));
        st.frames = 0;
    }
    else if (!strcmp(phase, "edge") || !strcmp(phase, "edgeplain"))
    {
        // (a pickup slid over the side of a crater's box, its floor whole there; then the same on the map without it)
        const int k = !strcmp(phase, "edge") ? 0 : 1;
        if (st.frames == 0)
        {
            bool ok = st.edgeFound;
            if (k == 0)
            {
                st.edgeFound = ok = false;
                if (clearFloor(player, true, st.floorAt) &&
                    blastAt(st.floorAt, up, 240.f) == blastcarve::Outcome::Queued && geomod::boxCount() > 0)
                {
                    glm::vec3 lo{0.f}, hi{0.f};
                    geomod::box(geomod::boxCount() - 1, lo, hi);
                    st.edgeFound = ok = besideFloor(st.floorAt, glm::dvec3{lo}, glm::dvec3{hi}, player, st.edgeFrom, st.edgeWay);
                }
            }
            st.prop = pickup(0);
            if (!t.check(ok && st.prop > 0, name, "level floor over the side of a crater's box, and a pickup to slide"))
            {
                t.verdict(name);
                return;
            }
            st.still = 0;
        }
        if (waitFor(box3d::levelCarveVersion() == geomod::version() && st.frames >= 30, 200, phase) && st.still == 0)
        {
            return; // (Box3D's level made again; the map's items placed)
        }
        if (st.still == 0)
        {
            edict_t* e = EDICT_NUM(st.prop);
            for (int i = 0; i < 3; ++i)
            {
                e->v.angles[i] = e->v.avelocity[i] = 0.f;
            }
            put(e, st.edgeFrom, st.edgeWay * 220.0);
            st.edgeLift[k] = 0.0;
            st.still       = 1;
            st.frames      = 0;
            q_snprintf(name, sizeof(name), "%sslid", phase);
            Cbuf_InsertText(va("vr_physics_loose %d\nwait\nvr_geomodphys_test %s\n", st.prop, name));
            return;
        }
    }
    else if (!strcmp(phase, "edgeslid") || !strcmp(phase, "edgeplainslid"))
    {
        const int      k = !strcmp(phase, "edgeslid") ? 0 : 1;
        const edict_t* e = EDICT_NUM(st.prop);
        st.still = glm::length(glm::vec3{e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]}) > 1.f ? 1 : st.still + 1;
        if (st.frames > 2)
        {
            st.edgeLift[k] = glm::max(st.edgeLift[k], double{e->v.origin[2]} - st.floorAt.z);
        }
        if (waitFor(st.still > 20 && st.frames > 30, 600, phase))
        {
            return;
        }
        st.edgeRest[k] = originOf(e);
        Con_Printf("geomodphys: %s -- from (%.1f %.1f) to (%.1f %.1f %.1f), at most %.2f over the floor, %d boxes\n",
                   phase,
                   st.edgeFrom.x,
                   st.edgeFrom.y,
                   st.edgeRest[k].x,
                   st.edgeRest[k].y,
                   st.edgeRest[k].z,
                   st.edgeLift[k],
                   geomod::boxCount());
        t.check(glm::dot(st.edgeRest[k] - st.edgeFrom, st.edgeWay) > 40.0 && glm::abs(st.edgeRest[k].z - st.floorAt.z) < 8.0,
                name,
                "it slid, and rests on the floor");
        if (k == 1)
        {
            t.check(glm::length(st.edgeRest[1] - st.edgeRest[0]) < 6.0 && glm::abs(st.edgeLift[1] - st.edgeLift[0]) < 0.5,
                    name,
                    "no bump over the box's side: it slides as on the map without the crater");
        }
        st.frames = 0;
        st.still  = 0;
    }
    else if (!strcmp(phase, "deepdrop"))
    {
        if (st.frames == 0)
        {
            st.dropped.clear();
            st.dropNext = 0;
            for (const char* kind : {"vr_crate", "item_"})
            {
                for (int i = nextOf(kind, 0); i > 0 && st.dropped.size() < (kind[0] == 'v' ? 5u : 8u); i = nextOf(kind, i))
                {
                    if (glm::length(originOf(EDICT_NUM(i)) - st.deepAt) > 160.0)
                    {
                        st.dropped.pushBack(i);
                    }
                }
            }
        }
        if (st.frames % 48 == 0 && st.dropNext < st.dropped.size()) // (one after the other: each well below the next)
        {
            const int num = st.dropped[st.dropNext++];
            put(EDICT_NUM(num), st.deepAt + up * 24.0, glm::dvec3{0.0});
            ++st.frames;
            Cbuf_InsertText(va("vr_physics_loose %d\nwait\nvr_geomodphys_test %s\n", num, phase));
            return;
        }
        if (waitFor(st.dropNext >= st.dropped.size(), 800, phase))
        {
            return;
        }
        t.check(st.dropped.size() >= 6, name, va("%d crates and pickups dropped in", static_cast<int>(st.dropped.size())));
        st.frames = 0;
        st.still  = 0;
    }
    else if (!strcmp(phase, "deepcheck") || !strcmp(phase, "deepsaved"))
    {
        int moving = 0, out = 0, crates = 0, in = 0;
        for (const int i : st.dropped)
        {
            const edict_t* e = EDICT_NUM(i);
            if (!e->free)
            {
                moving += glm::length(glm::vec3{e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]}) > 4.f ? 1 : 0;
            }
        }
        st.still = moving ? 0 : st.still + 1;
        if (waitFor(st.still > 30, 900, phase))
        {
            return;
        }
        for (const int i : st.dropped)
        {
            const edict_t* e = EDICT_NUM(i);
            if (e->free)
            {
                continue; // (a pickup touched, a crate broken by the next: not out of the world)
            }
            crates += !strncmp(PR_GetString(e->v.classname), "vr_crate", 8) ? 1 : 0;
            const glm::dvec3 p = originOf(e);
            in += p.z > st.deepZ - 24.0 && p.z < st.deepAt.z - 8.0 ? 1 : 0;
            if (p.z < st.deepZ - 24.0)
            {
                ++out;
                Con_Printf("geomodphys: deepcheck -- %s %d under the world at (%.1f %.1f %.1f)\n",
                           PR_GetString(e->v.classname),
                           i,
                           p.x,
                           p.y,
                           p.z);
            }
        }
        t.check(out == 0,
                name,
                va("all %d (%d crates) lie in the crater or on it (%d fell out of the world)",
                   static_cast<int>(st.dropped.size()),
                   crates,
                   out));
        t.check(in >= 1, name, va("%d of them down in the crater", in));
        st.frames = 0;
    }
    else if (!strcmp(phase, "geomodoff"))
    {
        // (vr_geomod 0: no carving, so the level is one shape, the whole mesh, as before chunks)
        int parts = 0, remade = 0;
        box3d::levelParts(parts, remade);
        if (waitFor(parts == 1, 30, phase))
        {
            return;
        }
        t.check(parts == 1, name, va("vr_geomod 0: the level whole, one shape (%d parts)", parts));
    }
    else if (!strcmp(phase, "seam") || !strcmp(phase, "seamwhole"))
    {
        // (the chunks' cubes from x 0: a size that puts a seam at the floor's x, about 512)
        st.chunked = !strcmp(phase, "seam");
        if (t.check(st.chunked ? clearFloor(player, true, st.seamAt) : st.slides == 1, name, "a flat floor to slide on"))
        {
            const double n    = glm::max(1.0, glm::round(glm::abs(st.seamAt.x) / 512.0));
            const double cell = glm::abs(st.seamAt.x) / n;
            Cbuf_InsertText(va("vr_box3d_level_chunk %.4f\n", st.chunked ? cell : 0.0));
            Con_Printf("geomodphys: seam at x %.1f (floor z %.1f), chunks of %.1f\n", st.seamAt.x, st.seamAt.z, cell);
        }
        st.frames = 0;
    }
    else if (!strcmp(phase, "seamgo"))
    {
        if (!st.chunked)
        {
            q_snprintf(name, sizeof(name), "geomodphys_%s_whole", phase);
        }
        int parts = 0, remade = 0;
        box3d::levelParts(parts, remade);
        // (the world made again for the chunks' size at the next frame's physics)
        if (waitFor(st.chunked ? parts > 1 : parts == 1, 30, phase))
        {
            return;
        }
        t.check(st.chunked ? parts > 1 : parts == 1, name, va("the level in %d parts", parts));
        st.prop = pickup(0);
        if (t.check(st.prop > 0, name, "a pickup to slide"))
        {
            edict_t* e = EDICT_NUM(st.prop);
            for (int i = 0; i < 3; ++i)
            {
                e->v.angles[i] = e->v.avelocity[i] = 0.f;
            }
            Cbuf_InsertText(va("vr_physics_loose %d\n", st.prop));
            put(e, st.seamAt + glm::dvec3{-72.0, 0.0, 2.0}, glm::dvec3{220.0, 0.0, 0.0});
        }
        st.frames = 0;
        st.still  = 0;
    }
    else if (!strcmp(phase, "seamcheck"))
    {
        if (!st.chunked)
        {
            q_snprintf(name, sizeof(name), "geomodphys_%s_whole", phase);
        }
        edict_t*   e      = st.prop > 0 ? EDICT_NUM(st.prop) : nullptr;
        const bool moving = e && !e->free &&
                            glm::length(glm::vec3{e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]}) > 1.f;
        st.still          = moving ? 0 : st.still + 1;
        if (e && !e->free && st.frames > 2) // (a bump at a seam: the pickup lifted off the floor, or tipped)
        {
            st.lift[st.chunked ? 0 : 1] = glm::max(st.lift[st.chunked ? 0 : 1], double{e->v.origin[2]} - st.seamAt.z);
            st.tip[st.chunked ? 0 : 1] = glm::max(st.tip[st.chunked ? 0 : 1],
                                                  double{glm::max(glm::abs(e->v.angles[0]), glm::abs(e->v.angles[2]))});
        }
        if (waitFor(!e || e->free || (st.still > 20 && st.frames > 30), 600, phase))
        {
            return;
        }
        if (t.check(e && !e->free, name, "the pickup still there"))
        {
            const glm::dvec3 p    = originOf(e);
            const glm::vec3  up32 = glm::vec3{0.f, 0.f, 32.f}, down8 = glm::vec3{0.f, 0.f, -8.f};
            const int        from = box3d::levelPartAt(glm::vec3{st.seamAt} + glm::vec3{-72.f, 0.f, 0.f} + up32,
                                                       glm::vec3{st.seamAt} + glm::vec3{-72.f, 0.f, 0.f} + down8);
            const int        to   = box3d::levelPartAt(glm::vec3{p} + up32, glm::vec3{p} + down8);
            const int        k    = st.chunked ? 0 : 1;
            Con_Printf(
                "geomodphys: seamcheck (%s) -- the pickup slid from (%.1f %.1f) to (%.1f %.1f %.1f), level "
                "parts %d to %d, %d frames, lifted at most %.2f, tipped at most %.2f degrees\n",
                st.chunked ? "chunked" : "whole",
                st.seamAt.x - 72.0,
                st.seamAt.y,
                p.x,
                p.y,
                p.z,
                from,
                to,
                st.frames,
                st.lift[k],
                st.tip[k]);
            t.check(box3d::isBox3DProp(st.prop), name, "a Box3D prop");
            t.check(glm::abs(p.z - st.seamAt.z) < 8.0, name, "it rests on the floor");
            st.slid[k] = p;
            if (st.chunked)
            {
                t.check(from >= 0 && to >= 0 && from != to, name, "it slid from one chunk's floor onto another's");
            }
            else
            {
                // (not to the bit: two manifolds while it is over the seam, one from each chunk, where the whole mesh
                // gave one of at most four points; the same within a chunk: vr_box3d_level_chunk 4096, 2048, 1024)
                const double differ = glm::length(st.slid[1] - st.slid[0]);
                t.check(differ < 4.0, name, va("it rests where it did with the level in chunks (%.2f units apart)", differ));
                t.check(glm::abs(st.lift[1] - st.lift[0]) < 0.25 && glm::abs(st.tip[1] - st.tip[0]) < 1.0,
                        name,
                        va("no bump at the seam: lifted %.2f, tipped %.2f degrees (whole %.2f, %.2f)",
                           st.lift[0],
                           st.tip[0],
                           st.lift[1],
                           st.tip[1]));
            }
            st.slides++;
        }
    }
    else if (!strcmp(phase, "wall"))
    {
        if (t.check(findWall(player), name, "a thin wall with room behind it"))
        {
            deform::Carve s;
            s.kind   = deform::ShapeKind::Cylinder;
            s.radius = 40.0;
            s.a      = st.wallFace - st.wallDir * 16.0;
            s.b      = st.wallFace + st.wallDir * (st.wallThick + 16.0);
            deform::WorldCarveStats cs;
            t.check(deform::carveWorld(s, 2, cs), name, "the hole carved");
            t.check(!solidAt(st.wallFace + st.wallDir * (st.wallThick * 0.5)), name, "the hole open");
            Con_Printf("geomodphys: wall at (%.0f %.0f %.0f), %.0f thick, %d boxes\n",
                       st.wallFace.x,
                       st.wallFace.y,
                       st.wallFace.z,
                       st.wallThick,
                       geomod::boxCount());
        }
        st.frames = 0;
    }
    else if (!strcmp(phase, "lightstart"))
    {
        st.lightsBefore = carveobs::view().shadows().lights;
    }
    else if (!strcmp(phase, "light"))
    {
        const int n = carveobs::view().shadows().lights - st.lightsBefore;
        Con_Printf("geomodphys: light -- %d shadow tiles with the carved world's discard, %d map lights redrawn\n",
                   n,
                   carveobs::view().shadows().redraws);
        t.check(n > 0, name, "the flashlight's shadow tiles drawn with the carve's discard");
    }
    else if (!strcmp(phase, "viewfloor"))
    {
        look(player, st.floorAt + glm::dvec3{-40.0, 0.0, 110.0}, st.floorAt);
    }
    else if (!strcmp(phase, "viewwall"))
    {
        look(player, st.wallFace - st.wallDir * 120.0 + up * 8.0, st.wallFace + st.wallDir * 160.0 - up * 30.0);
    }
    else if (!strcmp(phase, "grass"))
    {
        glm::vec3 spot{0.f};
        if (t.check(carveobs::view().grass.landSpot(spot), name, "a grassy floor"))
        {
            st.grassAt = glm::dvec3{spot}; // (on the face: its polygon's middle; else a clear point near it)
            for (int k = 0; k < 64; ++k)
            {
                const glm::dvec3 q  = glm::dvec3{spot} + glm::dvec3{(k % 8 - 3.5) * 24.0, (k / 8 - 3.5) * 24.0, 0.0};
                const trace_t    tr = line(q + up * 4.0, q - up * 8.0, player);
                if (!tr.startsolid && tr.fraction < 1.f && tr.ent == qcvm->edicts && tr.plane.normal[2] > 0.99f)
                {
                    st.grassAt = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
                    break;
                }
            }
            const trace_t down = line(st.grassAt + up * 4.0, st.grassAt - up * 32.0, player);
            Con_Printf("geomodphys: grass at (%.0f %.0f %.0f): down %.2f (solid %d), contents over %d under %d\n",
                       st.grassAt.x,
                       st.grassAt.y,
                       st.grassAt.z,
                       down.fraction,
                       down.startsolid ? 1 : 0,
                       worldtrace::contents(glm::vec3{st.grassAt + up * 4.0}),
                       worldtrace::contents(glm::vec3{st.grassAt - up * 4.0}));
            look(player, st.grassAt + glm::dvec3{-140.0, 0.0, 100.0}, st.grassAt);
        }
        st.frames = 0;
    }
    else if (!strcmp(phase, "grassclips"))
    {
        // (carvebits: a blade swept through the grass over the blast's place, a strip each time: its clippings)
        const glm::vec3 a = glm::vec3{st.grassAt} + glm::vec3{-28.f, static_cast<float>(st.frames % 6) * 10.f - 25.f, 4.f};
        const glm::vec3 b = a + glm::vec3{56.f, 0.f, 0.f}, step{0.f, 8.f, 0.f};
        (void)carveobs::view().grass.sweep(a, b, a + step, b + step, glm::vec3{0.f, 60.f, 0.f});
        ++st.frames;
        return;
    }
    else if (!strcmp(phase, "grassclipscheck"))
    {
        int near = 0, lying = 0, over = 0;
        carveobs::view().grass.hovering(glm::vec3{st.grassAt}, 60.f, near, lying, over);
        const int sunk = static_cast<int>(carveobs::view().grass.refloored());
        Con_Printf("geomodphys: grass clippings -- %d at the crater, %d lying, %d of them over nothing; %d fell into it\n",
                   near,
                   lying,
                   over,
                   sunk);
        t.check(near > 4 && lying == near, name, "clippings at the crater, all come down");
        t.check(sunk > 2, name, "those over the hole fell into it");
        t.check(over == 0, name, "none lies on the air");
    }
    else if (!strcmp(phase, "grassblast"))
    {
        int near = 0, lying = 0, over = 0;
        carveobs::view().grass.hovering(glm::vec3{st.grassAt}, 60.f, near, lying, over);
        t.check(lying > 4 && over == 0, name, va("clippings lie on the grass before the blast (%d)", lying));
        int all = 0, shown = 0;
        carveobs::view().grass.carvedBlades(glm::vec3{st.grassAt}, 0.f, 400.f, all, shown);
        t.check(all == 0, name, "no chunk carved before the blast");
        t.check(carveobs::view().grass.chunkLive(glm::vec3{st.grassAt}), name, "the grass there grown");
        const blastcarve::Outcome out = blastAt(st.grassAt, up, 120.f);
        t.check(out == blastcarve::Outcome::Queued, name, va("the grassy floor blasted (%s)", blastcarve::outcomeName(out)));
        Con_Printf("geomodphys: grass crater at (%.0f %.0f %.0f)\n", st.grassAt.x, st.grassAt.y, st.grassAt.z);
    }
    else if (!strcmp(phase, "grasscheck"))
    {
        int inAll = 0, inShown = 0, nearAll = 0, nearShown = 0, outAll = 0, outShown = 0;
        carveobs::view().grass.carvedBlades(glm::vec3{st.grassAt}, 0.f, 20.f, inAll, inShown);
        carveobs::view().grass.carvedBlades(glm::vec3{st.grassAt}, 0.f, 40.f, nearAll, nearShown);
        carveobs::view().grass.carvedBlades(glm::vec3{st.grassAt}, 100.f, 200.f, outAll, outShown);
        Con_Printf(
            "geomodphys: grass -- crater middle %d of %d shown, within 40 %d of %d, 100..200 out %d of %d, %llu "
            "left out in all\n",
            inShown,
            inAll,
            nearShown,
            nearAll,
            outShown,
            outAll,
            carveobs::view().grass.carvedDroppedBlades());
        t.check(inShown == 0, name, "no blade in the crater's middle (20 units) shown");
        t.check(nearAll > nearShown, name, "the blades round the crater left out");
        t.check(outAll > 0 && outShown == outAll, name, "the blades 100 units out all there");
        t.check(carveobs::view().grass.carvedDroppedBlades() > 0, name, "blades left out");
        int chunks = 0, blades = 0, gone = 0, differ = 0;
        carveobs::view().grass.carveCheck(chunks, blades, gone, differ);
        t.check(gone > 0 && differ == 0, name, "the blades left out are those a plain check of every blade leaves out");
    }
    else if (!strcmp(phase, "grassblast2"))
    {
        // (grassblast: mp_geomod's craters on the grass, the second over the first's edge with B's replay of it
        // made wrong)
        const glm::dvec3          at  = st.grassAt + glm::dvec3{60.0 * st.grassBlasts++, 0.0, 0.0};
        const blastcarve::Outcome out = blastAt(at, up, 120.f);
        t.check(out == blastcarve::Outcome::Queued, name, va("the grassy floor blasted (%s)", blastcarve::outcomeName(out)));
        Con_Printf("geomodphys: grass crater %d at (%.0f %.0f %.0f)\n", st.grassBlasts, at.x, at.y, at.z);
    }
    else if (!strcmp(phase, "grassundo"))
    {
        // (grassblast: the brush tool on the carved floor: the piece of it with the most blades on it removed --
        // their floor gone --, then (grassundoback) the removal undone: their floor back, their chunks kept)
        int chunks = 0, blades = 0, differ = 0;
        carveobs::view().grass.carveCheck(chunks, blades, st.grassGone, differ);
        int best = 0, bestShown = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            glm::dvec3 lo{}, hi{};
            if (!geomod::isWorldPiece(b.group) || !brushes::bounds(b, lo, hi) || hi.x - lo.x < 48.0 || hi.y - lo.y < 48.0)
            {
                return;
            }
            int all = 0, shown = 0;
            carveobs::view().grass.carvedBlades(glm::vec3{(lo.x + hi.x) * 0.5, (lo.y + hi.y) * 0.5, hi.z}, 0.f, 20.f, all, shown);
            if (shown > bestShown)
            {
                best      = b.id;
                bestShown = shown;
            }
        });
        t.check(best != 0,
                name,
                va("a piece of the carved floor with blades on it (piece %d, %d blades at its middle)", best, bestShown));
        t.check(best != 0 && brushes::remove(best), name, "it is removed (the brush tool)");
    }
    else if (!strcmp(phase, "grassundoback"))
    {
        int chunks = 0, blades = 0, gone = 0, differ = 0;
        carveobs::view().grass.carveCheck(chunks, blades, gone, differ);
        Con_Printf("geomodphys: grass with the piece removed -- %d left out (%d before it), %d differ\n",
                   gone,
                   st.grassGone,
                   differ);
        t.check(gone > st.grassGone && differ == 0, name, "the blades on the removed piece left out");
        st.grassBack = static_cast<int>(carveobs::view().grass.carvedBackBlades());
        st.frames    = gone - st.grassGone; // (the blades that went with the piece)
        t.check(brushes::undo(), name, "the removal undone (vr_brush_undo)");
    }
    else if (!strcmp(phase, "grassundocheck"))
    {
        int chunks = 0, blades = 0, gone = 0, differ = 0;
        carveobs::view().grass.carveCheck(chunks, blades, gone, differ);
        const int back = static_cast<int>(carveobs::view().grass.carvedBackBlades()) - st.grassBack;
        Con_Printf("geomodphys: grass after the undo -- %d left out (%d before the removal), %d shown again, %d differ\n",
                   gone,
                   st.grassGone,
                   back,
                   differ);
        t.check(back > 0 && back == st.frames && gone == st.grassGone,
                name,
                "the blades whose floor is back shown again, their chunks kept");
        t.check(differ == 0, name, "the blades left out are those a plain check of every blade leaves out");
    }
    else if (!strcmp(phase, "viewgrass"))
    {
        look(player, st.grassAt + glm::dvec3{-50.0, 0.0, 110.0}, st.grassAt);
    }
    else if (!strcmp(phase, "moss"))
    {
        int        all = 0, shown = 0;
        glm::vec3  root{0.f};
        bool       found = false;
        const auto o     = glm::vec3{originOf(player)};
        // (a strand whose ceiling is solid 2 over it, no sky near: the nearest such within 1500)
        for (float r = 200.f; r <= 1500.f && !found; r += 100.f)
        {
            carveobs::view().near(carveobs::Kind::Moss, o, r, all, shown, &root);
            found = all > 0 && solidAt(glm::dvec3{root} + up * 2.0) &&
                    !geomod::skyIn(glm::dvec3{root} - 64.0, glm::dvec3{root} + 64.0);
        }
        if (t.check(found, name, "a moss strand under a ceiling"))
        {
            st.mossRoot = glm::dvec3{root};
            carveobs::view().near(carveobs::Kind::Moss, root, 400.f, st.mossFarAll, st.mossFarShown, nullptr);
            int nearAll = 0, nearShown = 0;
            carveobs::view().near(carveobs::Kind::Moss, root, 200.f, nearAll, nearShown, nullptr);
            st.mossFarAll -= nearAll;
            st.mossFarShown -= nearShown;
            deform::Carve s;
            s.kind   = deform::ShapeKind::Sphere;
            s.radius = 28.0;
            s.a = s.b = st.mossRoot + up * 8.0;
            deform::WorldCarveStats cs;
            t.check(deform::carveWorld(s, 2, cs), name, "the ceiling round its root carved");
            Con_Printf("geomodphys: moss root at (%.0f %.0f %.0f)\n", st.mossRoot.x, st.mossRoot.y, st.mossRoot.z);
        }
    }
    else if (!strcmp(phase, "mosscheck"))
    {
        int nearAll = 0, nearShown = 0, farAll = 0, farShown = 0, midAll = 0, midShown = 0;
        carveobs::view().near(carveobs::Kind::Moss, glm::vec3{st.mossRoot}, 4.f, nearAll, nearShown, nullptr);
        carveobs::view().near(carveobs::Kind::Moss, glm::vec3{st.mossRoot}, 400.f, farAll, farShown, nullptr);
        carveobs::view().near(carveobs::Kind::Moss, glm::vec3{st.mossRoot}, 200.f, midAll, midShown, nullptr);
        farAll -= midAll;
        farShown -= midShown;
        Con_Printf("geomodphys: moss -- at the root %d of %d shown, 200..400 away %d of %d (before %d of %d), %u left out\n",
                   nearShown,
                   nearAll,
                   farShown,
                   farAll,
                   st.mossFarShown,
                   st.mossFarAll,
                   carveobs::view().dropped(carveobs::Kind::Moss));
        t.check(nearAll > 0 && nearShown == 0, name, "the strands at the root gone");
        t.check(farAll == st.mossFarAll && farShown == st.mossFarShown, name, "the strands 200 units away as they were");
    }
    else if (!strcmp(phase, "webs"))
    {
        int        all = 0, shown = 0;
        glm::vec3  at{0.f};
        bool       found = false;
        const auto o     = glm::vec3{originOf(player)};
        // (a web with solid over its middle, no sky near: the nearest such within 1500)
        for (float r = 200.f; r <= 1500.f && !found; r += 100.f)
        {
            carveobs::view().near(carveobs::Kind::Web, o, r, all, shown, &at);
            found = all > 0 && !geomod::skyIn(glm::dvec3{at} - 64.0, glm::dvec3{at} + 64.0);
        }
        if (t.check(found, name, "a web near the player"))
        {
            st.webAt = glm::dvec3{at};
            carveobs::view().near(carveobs::Kind::Web, at, 400.f, st.webFarAll, st.webFarShown, nullptr);
            int nearAll = 0, nearShown = 0;
            carveobs::view().near(carveobs::Kind::Web, at, 200.f, nearAll, nearShown, nullptr);
            st.webFarAll -= nearAll;
            st.webFarShown -= nearShown;
            deform::Carve s;
            s.kind   = deform::ShapeKind::Sphere;
            s.radius = 48.0;
            s.a = s.b = st.webAt;
            deform::WorldCarveStats cs;
            t.check(deform::carveWorld(s, 2, cs), name, "the surfaces round the web carved");
            Con_Printf("geomodphys: web at (%.0f %.0f %.0f)\n", st.webAt.x, st.webAt.y, st.webAt.z);
        }
    }
    else if (!strcmp(phase, "webscheck"))
    {
        int nearAll = 0, nearShown = 0, farAll = 0, farShown = 0, midAll = 0, midShown = 0;
        carveobs::view().near(carveobs::Kind::Web, glm::vec3{st.webAt}, 4.f, nearAll, nearShown, nullptr);
        carveobs::view().near(carveobs::Kind::Web, glm::vec3{st.webAt}, 400.f, farAll, farShown, nullptr);
        carveobs::view().near(carveobs::Kind::Web, glm::vec3{st.webAt}, 200.f, midAll, midShown, nullptr);
        farAll -= midAll;
        farShown -= midShown;
        Con_Printf("geomodphys: webs -- at the carve %d of %d shown, 200..400 away %d of %d (before %d of %d), %u left out\n",
                   nearShown,
                   nearAll,
                   farShown,
                   farAll,
                   st.webFarShown,
                   st.webFarAll,
                   carveobs::view().dropped(carveobs::Kind::Web));
        t.check(nearAll > 0 && nearShown == 0, name, "the web at the carve gone");
        t.check(farAll == st.webFarAll && farShown == st.webFarShown, name, "the webs 200 units away as they were");
    }
    else
    {
        Con_Printf("vr_geomodphys_test: no phase %s\n", phase);
        return;
    }
    t.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomodphys_test", test_f);
}

} // namespace qvr::geomodphys
