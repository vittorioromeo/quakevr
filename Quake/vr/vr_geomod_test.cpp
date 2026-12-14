// vr_geomod_test.cpp -- the carved world's self-test and dump (vr_geomod.hpp; Misc/quakevr/geomod_test.sh).
//
// vr_geomod_test <phase>, on a stock map (e1m1), each phase ending on "geomod_<phase>: N passed, M failed":
//   find    -- a real world wall between two open spaces: from the player and the map's items, along the player's
//              yaw (the way +forward walks him), a flat breakable wall 4..64 thick with the same floor on both sides
//              and room for a player before and behind it. Remembered for the later phases (and across a load).
//   carve   -- before: a player box from before the wall to behind it is stopped; then a cylinder (radius 44, its
//              flat bottom on the floor) carved through it (deform::carveWorld) and: the box goes through start to end,
//              step by step never starting in solid (SV_TestEntityPosition's test) with the player's narrowed box and
//              Quake's; a box beside the hole is still stopped; the crater's contents are empty, the wall's beside it
//              solid; a shot passes the hole and not the wall beside it; no runtime brush is left in the crater; the
//              pieces are textured as the wall.
//   overlap -- a second carve beside the first, overlapping it: the regions compose (the second promotes only its
//              new part), both holes walkable, the wall beside them solid.
//   outside -- an outer wall carved into the bedrock behind it: the wall cut, the bedrock whole, no ray to the void;
//   place   -- the player put before the hole (the script then holds +forward); walked -- he is past the wall.
//   check   -- after a save's load: the boxes back, the hole still walkable, the wall beside it still solid.
//   aim     -- vr_test_carve_world (sphere, cylinder) centres on crosshair::target within a unit, the body turned away;
//   shown   -- every world piece is on the client (sent past the PVS);
//   vis     -- the PVS through the carve (vr_geomod_vis.cpp): from the crater's middle (its compiled leaf solid) the fat
//              PVS has both rooms and not the whole map; room A sees room B's leaf (server and client), a far leaf stays
//              culled; the nearest door/lift/button A sees is sent from the crater; a leafless entity in the crater is
//              sent to A; the cost a view. placecrater: the player's eye in the crater facing that door; visclient: the
//              door on the client and in the rendered view's PVS. viewrock: before the outside crater (the screenshot);
//   survey <first> <count> -- e1m1's walls (from its items) carved twice, overlapping: every ray from a crater stops
//              on something drawn; view <i> / promote <i>: the player before wall i, its carve promoted only.
// vr_geomod_dump: the boxes, the classification's counts, the world pieces.

#include "q_types.h"
#include "Zancle/Math/Abs.hpp"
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
#include "strl_fn.h"
#include "Zancle/Container/Vector.hpp"
#include "sys.h"
#include "host.h" // (developer)
#include "gl_model.h"
#include "render.h"
#include "Zancle/Base/Memcpy.hpp"
#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_hull.hpp"
#include "vr_worldrelight.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomod.hpp"
#include "vr_nav.hpp"
#include "vr_crosshair.hpp"
#include "vr_brushlight.hpp"

extern "C" byte* SV_FatPVS(vec3_t org, qmodel_t* worldmodel); // (sv_main.c)

namespace qvr::geomod
{
namespace
{

// The hole: a 12-sided cylinder of radius 48 round a spine 32 over the floor -- a box standing on the floor (32 wide,
// 56 tall) fits inside it with 11 units to spare; its bottom dips 16 under the floor (a round hole flush with the floor
// cannot hold a box), cut where the floor is breakable.
constexpr double holeRadius = 48.0;
constexpr double holeLift   = 32.0;
constexpr double standLift  = 0.25; // the walk's box a quarter unit over the floor

// The wall the test found (the test's own: kept across a load, as the check phase reads it after one).
struct Wall
{
    bool          found = false;
    glm::dvec3    face{0.0};           // on the wall's near face, at the hole's height
    glm::dvec3    dir{1.0, 0.0, 0.0};  // into the wall (horizontal, unit)
    glm::dvec3    side{0.0, 1.0, 0.0}; // along it
    double        thick = 0.0, floorZ = 0.0;
    deform::Carve bedrock;                  // the outside phase's carve (into an outer wall, ending on bedrock)
    glm::dvec3    before{0.0}, behind{0.0}; // a player's origin 40 before the wall, 40 behind it
    int           boxes = 0;                // the carves' boxes so far (check: as many after the load)
};
Wall wall;        // seat-shared: the self-test's wall (one server)
int  rejected[8]; // seat-shared: the search's rejections by step (find's report)

[[nodiscard]] trace_t move(const glm::dvec3& a, const glm::dvec3& b, const float* mins, const float* maxs, int type, edict_t* pass)
{
    vec3_t s{float(a.x), float(a.y), float(a.z)}, e{float(b.x), float(b.y), float(b.z)};
    vec3_t mn{mins[0], mins[1], mins[2]}, mx{maxs[0], maxs[1], maxs[2]};
    return SV_Move(s, mn, mx, e, type, pass);
}

[[nodiscard]] trace_t line(const glm::dvec3& a, const glm::dvec3& b, edict_t* pass)
{
    const float zero[3]{0.f, 0.f, 0.f};
    return move(a, b, zero, zero, MOVE_NOMONSTERS, pass);
}

[[nodiscard]] int contentsAt(const glm::dvec3& p)
{
    vec3_t v{float(p.x), float(p.y), float(p.z)};
    return SV_PointContents(v);
}

[[nodiscard]] double floorUnder(const glm::dvec3& p, edict_t* pass, bool& ok)
{
    const trace_t t = line(p, p - glm::dvec3{0.0, 0.0, 256.0}, pass);
    ok              = t.fraction < 1.f && t.plane.normal[2] > 0.99f;
    if (!ok && developer.value)
    {
        Con_Printf("geomod: no floor under (%.0f %.0f %.0f): fraction %.3f normal z %.2f startsolid %d ent %d\n",
                   p.x,
                   p.y,
                   p.z,
                   t.fraction,
                   t.plane.normal[2],
                   t.startsolid,
                   t.ent ? NUM_FOR_EDICT(t.ent) : -1);
    }
    return t.endpos[2];
}

[[nodiscard]] int kindAt(const glm::dvec3& p)
{
    int c = 0;
    return kindOf(hull::worldSolidAt(p, c));
}

// A wall from `start` along `dir`, if it is one the test can use.
bool wallFrom(const glm::dvec3& start, const glm::dvec3& dir, edict_t* player, const float* mins, const float* maxs)
{
    bool         ok = false;
    const double F  = floorUnder(start + glm::dvec3{0.0, 0.0, 8.0}, player, ok);
    if (!ok)
    {
        ++rejected[0];
        return false;
    }
    const glm::dvec3 eye{start.x, start.y, F + holeLift};
    const trace_t    t = line(eye, eye + dir * 600.0, player);
    if (t.fraction >= 1.f || t.startsolid || t.ent != qcvm->edicts)
    {
        ++rejected[1];
        return false;
    }
    const glm::dvec3 n{t.plane.normal[0], t.plane.normal[1], t.plane.normal[2]};
    const glm::dvec3 H{t.endpos[0], t.endpos[1], t.endpos[2]};
    if (glm::dot(n, -dir) < 0.99 || glm::length(H - eye) < 64.0)
    {
        ++rejected[2];
        return false;
    }
    double thick = 0.0;
    for (double d = 0.5; d <= 256.0; d += 0.5)
    {
        if (contentsAt(H + dir * d) != CONTENTS_SOLID)
        {
            thick = d;
            break;
        }
    }
    if (thick < 4.0)
    {
        ++rejected[3];
        return false;
    }
    const glm::dvec3 side = glm::normalize(glm::cross(dir, glm::dvec3{0.0, 0.0, 1.0}));
    // Flat: the near face where the hole and the box beside it go, and solid through to the far face there.
    for (const double o : {-72.0, -40.0, 0.0, 40.0, 72.0})
    {
        for (const double z : {F + 8.0, F + holeLift, F + holeLift + holeRadius + 4.0})
        {
            const glm::dvec3 p{H.x + side.x * o, H.y + side.y * o, z};
            const trace_t    s = line(p - dir * 16.0, p + dir * 16.0, player);
            if (s.fraction >= 1.f || za::abs(glm::dot(glm::dvec3{s.endpos[0], s.endpos[1], s.endpos[2]} - p, dir)) > 0.5)
            {
                ++rejected[4];
                return false;
            }
            if (contentsAt(p + dir * (thick * 0.5)) != CONTENTS_SOLID || kindAt(p + dir * (thick * 0.5)) != 0)
            {
                ++rejected[5];
                return false;
            }
        }
    }
    // The far face flat where the two holes' walks go (the overlap phase's second hole 30 to the side): the same
    // thickness there.
    for (const double o : {-16.0, 0.0, 16.0, 14.0, 30.0, 46.0})
    {
        for (const double z : {F + holeLift, F + holeLift + 24.0})
        {
            const glm::dvec3 p{H.x + side.x * o, H.y + side.y * o, z};
            if (contentsAt(p + dir * (thick - 1.0)) != CONTENTS_SOLID ||
                contentsAt(p + dir * (thick + 1.0)) == CONTENTS_SOLID)
            {
                ++rejected[4];
                return false;
            }
        }
    }
    glm::dvec3   before{H.x - dir.x * 40.0, H.y - dir.y * 40.0, F + 24.0 + standLift};
    glm::dvec3   behind{H.x + dir.x * (thick + 40.0), H.y + dir.y * (thick + 40.0), F + 24.0 + standLift};
    const double F2 = floorUnder(behind, player, ok);
    if (!ok || za::abs(F2 - F) > 16.0)
    {
        ++rejected[6];
        return false;
    }
    // (a step up or down to the floor behind: both ends at the higher floor, the box floating over the lower one)
    before.z = behind.z = za::max(F, F2) + 24.0 + standLift;
    for (const glm::dvec3& p : {before, behind})
    {
        if (move(p, p, mins, maxs, MOVE_NORMAL, player).startsolid)
        {
            ++rejected[7];
            return false;
        }
    }
    // Floor all the way up to either face (no pit or ledge before the wall), at the floors found.
    for (double d = 0.0; d <= 40.0; d += 8.0)
    {
        bool         okA = false, okB = false;
        const double FA = floorUnder(glm::dvec3{H.x, H.y, F + 8.0} - dir * (40.0 - d), player, okA);
        const double FB = floorUnder(glm::dvec3{H.x, H.y, F2 + 8.0} + dir * (thick + 40.0 - d), player, okB);
        if (!okA || !okB || za::abs(FA - F) > 0.1 || za::abs(FB - F2) > 0.1)
        {
            ++rejected[6];
            return false;
        }
    }
    // The way up to either face clear (a crate or a monster there is not the wall's to answer for).
    const glm::dvec3 nearStop = glm::dvec3{H.x, H.y, before.z} - dir * 17.0;
    const glm::dvec3 farStop  = glm::dvec3{H.x, H.y, behind.z} + dir * (thick + 17.0);
    if (move(before, nearStop, mins, maxs, MOVE_NORMAL, player).fraction < 1.f ||
        move(behind, farStop, mins, maxs, MOVE_NORMAL, player).fraction < 1.f)
    {
        ++rejected[7];
        return false;
    }
    wall.found  = true;
    wall.face   = glm::dvec3{H.x, H.y, F + holeLift};
    wall.dir    = dir;
    wall.side   = side;
    wall.thick  = thick;
    wall.floorZ = F;
    wall.before = before;
    wall.behind = behind;
    return true;
}

bool findWall(edict_t* player)
{
    wall = Wall{};
    for (int& r : rejected)
    {
        r = 0;
    }
    vec3_t f{}, r{}, up{};
    vec3_t yaw{0.f, player->v.angles[1], 0.f};
    AngleVectors(yaw, f, r, up);
    const glm::dvec3       dirs[5] = {glm::normalize(glm::dvec3{f[0], f[1], 0.0}),
                                      glm::dvec3{1.0, 0.0, 0.0},
                                      glm::dvec3{0.0, 1.0, 0.0},
                                      glm::dvec3{-1.0, 0.0, 0.0},
                                      glm::dvec3{0.0, -1.0, 0.0}};
    za::Vector<glm::dvec3> starts;
    starts.pushBack(glm::dvec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]});
    for (int i = 1; i < qcvm->num_edicts; ++i)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        const char* klass  = PR_GetString(e->v.classname);
        const bool  placed = e->v.origin[0] != 0.f || e->v.origin[1] != 0.f || e->v.origin[2] != 0.f;
        if (placed && (strncmp(klass, "item_", 5) == 0 || strncmp(klass, "weapon_", 7) == 0 ||
                       strncmp(klass, "info_", 5) == 0 || strncmp(klass, "monster_", 8) == 0))
        {
            // (its spot and a grid round it, 64 apart out to 256: walls seen square from all over its room; a spot in
            // the solid finds no floor and is skipped)
            const glm::dvec3 o{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
            for (double dx = -512.0; dx <= 512.0; dx += 64.0)
            {
                for (double dy = -512.0; dy <= 512.0; dy += 64.0)
                {
                    starts.pushBack(o + glm::dvec3{dx, dy, 0.0});
                }
            }
        }
    }
    Wall best;
    for (const glm::dvec3& dir : dirs)
    {
        for (const glm::dvec3& s : starts)
        {
            // (the thinnest wall found: a hole, not a tunnel)
            if (wallFrom(s, dir, player, player->v.mins, player->v.maxs) && (!best.found || wall.thick < best.thick))
            {
                best = wall;
            }
            wall = Wall{};
        }
    }
    if (best.found)
    {
        wall = best;
        return true;
    }
    Con_Printf(
        "geomod: no wall: %d starts; rejected: no floor %d, no hit %d, slanted %d, thick %d, not flat %d, "
        "unbreakable %d, floors differ %d, no room %d\n",
        static_cast<int>(starts.size()),
        rejected[0],
        rejected[1],
        rejected[2],
        rejected[3],
        rejected[4],
        rejected[5],
        rejected[6],
        rejected[7]);
    return false;
}

[[nodiscard]] deform::Carve holeAt(const glm::dvec3& centre)
{
    deform::Carve s;
    s.kind   = deform::ShapeKind::Cylinder;
    s.radius = holeRadius;
    s.a      = centre - wall.dir * 16.0;
    s.b      = centre + wall.dir * (wall.thick + 16.0);
    return s;
}

// The box goes from `a` to `b` whole, and in steps of 2 units never starting in solid nor stopping.
bool walks(const glm::dvec3& a, const glm::dvec3& b, const float* mins, const float* maxs, edict_t* pass, const char* what)
{
    const trace_t whole = move(a, b, mins, maxs, MOVE_NORMAL, pass);
    bool          ok    = whole.fraction >= 1.f && !whole.startsolid && !whole.allsolid;
    const double  len   = glm::length(b - a);
    for (double d = 0.0; ok && d < len; d += 2.0)
    {
        const glm::dvec3 p = a + (b - a) * (d / len);
        const glm::dvec3 q = a + (b - a) * (za::min(d + 2.0, len) / len);
        ok                 = !move(p, p, mins, maxs, MOVE_NORMAL, pass).startsolid;
        const trace_t s    = move(p, q, mins, maxs, MOVE_NORMAL, pass);
        ok                 = ok && s.fraction >= 1.f && !s.startsolid;
        if (!ok)
        {
            Con_Printf("geomod: %s stopped at %.1f of %.1f\n", what, d, len);
        }
    }
    if (!ok && whole.fraction < 1.f)
    {
        Con_Printf(
            "geomod: %s: the whole move stops at %.2f (startsolid %d) at (%.1f %.1f %.1f) normal (%.2f %.2f %.2f) "
            "ent %d; from (%.1f %.1f %.1f) to (%.1f %.1f %.1f)\n",
            what,
            whole.fraction,
            whole.startsolid,
            whole.endpos[0],
            whole.endpos[1],
            whole.endpos[2],
            whole.plane.normal[0],
            whole.plane.normal[1],
            whole.plane.normal[2],
            whole.ent ? NUM_FOR_EDICT(whole.ent) : -1,
            a.x,
            a.y,
            a.z,
            b.x,
            b.y,
            b.z);
        if (whole.ent && whole.ent != qcvm->edicts)
        {
            const edict_t* e = whole.ent;
            Con_Printf("geomod: ... it is a %s, (%.1f %.1f %.1f) .. (%.1f %.1f %.1f)\n",
                       PR_GetString(e->v.classname),
                       e->v.absmin[0],
                       e->v.absmin[1],
                       e->v.absmin[2],
                       e->v.absmax[0],
                       e->v.absmax[1],
                       e->v.absmax[2]);
        }
    }
    return ok;
}

bool blocked(const glm::dvec3& offset, edict_t* player)
{
    return move(wall.before + offset, wall.behind + offset, player->v.mins, player->v.maxs, MOVE_NORMAL, player).fraction <
           1.f;
}

[[nodiscard]] bool anyPieceHolds(const glm::dvec3& p)
{
    bool held = false;
    brushes::forEach([&](const brushes::Brush& b)
    {
        bool in = true;
        for (const brushes::Face& f : b.faces)
        {
            in = in && glm::dot(p, f.normal) - f.dist < -0.01;
        }
        held = held || in;
    });
    return held;
}

void printWall()
{
    Con_Printf("geomod: wall at (%.0f %.0f %.0f) dir (%.2f %.2f) thick %.1f floor %.1f\n",
               wall.face.x,
               wall.face.y,
               wall.face.z,
               wall.dir.x,
               wall.dir.y,
               wall.thick,
               wall.floorZ);
}

// The hole at `centre` (offset along the wall) is open: walkable both ways with both boxes, its middle empty, a shot
// passes; no brush in the crater.
// geomodsquares: the texture of the map's own surface (the world model's) whose polygon holds point c, on the plane
// (n, dist) facing its way; "-" when none does.
[[nodiscard]] const char* surfaceTextureAt(const glm::dvec3& c, const glm::dvec3& normal, double dist)
{
    const qmodel_t* m     = sv.worldmodel;
    const char*     under = "-";
    for (int s = m->firstmodelsurface; s < m->firstmodelsurface + m->nummodelsurfaces; ++s)
    {
        const msurface_t& sf = m->surfaces[s];
        const double      sg = (sf.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
        const glm::dvec3  n{sg * sf.plane->normal[0], sg * sf.plane->normal[1], sg * sf.plane->normal[2]};
        if (glm::dot(n, normal) < 0.999 || za::abs(sg * sf.plane->dist - dist) > 0.1)
        {
            continue;
        }
        bool in = true;
        for (int k = 0; k < sf.numedges && in; ++k)
        {
            const int        e0 = m->surfedges[sf.firstedge + k];
            const int        e1 = m->surfedges[sf.firstedge + (k + 1) % sf.numedges];
            const float*     va = m->vertexes[e0 >= 0 ? m->edges[e0].v[0] : m->edges[-e0].v[1]].position;
            const float*     vb = m->vertexes[e1 >= 0 ? m->edges[e1].v[0] : m->edges[-e1].v[1]].position;
            const glm::dvec3 a{va[0], va[1], va[2]}, bb{vb[0], vb[1], vb[2]};
            in = glm::dot(glm::cross(bb - a, c - a), n) <= 0.01; // (Quake's windings: clockwise)
        }
        if (in)
        {
            const int t = sf.texinfo->texnum;
            under       = t >= 0 && t < m->numtextures && m->textures[t] ? m->textures[t]->name : "?";
        }
    }
    return under;
}

// geomodsquares: the faces of piece b lying on the map's own surfaces with another texture than the surface's (a
// square: the wall's face of a promoted piece retextured -- bedrock's rock, the core's, a neighbour's look).
[[nodiscard]] int squareFaces(const brushes::Brush& b, bool print)
{
    int bad = 0;
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        const brushes::Face& f = b.faces[static_cast<za::SizeT>(face)];
        glm::dvec3           c{0.0};
        for (int k = 0; k < cnt; ++k)
        {
            c += pts[k];
        }
        c /= double(za::max(cnt, 1));
        const char* under = surfaceTextureAt(c, f.normal, f.dist);
        if (strcmp(under, "-") && q_strcasecmp(under, f.texture))
        {
            ++bad;
            if (print)
            {
                Con_Printf("geomod: square: piece #%d's face at (%.0f %.0f %.0f) is %s on the map's %s\n",
                           b.id,
                           c.x,
                           c.y,
                           c.z,
                           f.texture,
                           under);
            }
        }
    });
    return bad;
}

// geomodsquares (squares): the carved world's pieces' faces on the map's surfaces each the surface's own texture -- and
// the check itself sees a square (one piece's surface face given bedrock's rock is found).
void squaresPhase(testkit::Tally& t, const char* name)
{
    int            pieces = 0, onSurface = 0, bad = 0;
    brushes::Brush probe;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (b.group != worldGroup && b.group != bedrockGroup && b.group != coreGroup)
        {
            return;
        }
        ++pieces;
        bad += squareFaces(b, true);
        brushes::forEachPolygon(b,
                                [&](int face, const glm::dvec3* pts, int cnt)
        {
            const brushes::Face& f = b.faces[static_cast<za::SizeT>(face)];
            glm::dvec3           c{0.0};
            for (int k = 0; k < cnt; ++k)
            {
                c += pts[k];
            }
            c /= double(za::max(cnt, 1));
            if (strcmp(surfaceTextureAt(c, f.normal, f.dist), "-"))
            {
                ++onSurface;
                if (probe.faces.empty())
                {
                    probe = b;
                    q_strlcpy(probe.faces[static_cast<za::SizeT>(face)].texture,
                              bedrockTexture(),
                              sizeof(probe.faces[static_cast<za::SizeT>(face)].texture));
                }
            }
        });
    });
    Con_Printf("geomod: squares -- %d pieces, %d faces on the map's surfaces, %d of another texture\n", pieces, onSurface, bad);
    t.check(pieces > 0 && onSurface > 0, name, "a crater's pieces, faces of them on the map's surfaces");
    t.check(bad == 0, name, "no square: every piece's face on the map's surface has the surface's texture");
    t.check(!probe.faces.empty() && squareFaces(probe, false) > 0,
            name,
            "the check finds a square (a piece's surface face given bedrock's rock)");
}

void holeOpen(testkit::Tally& t, const char* name, const glm::dvec3& offset, edict_t* player)
{
    const float q1mins[3]{-16.f, -16.f, -24.f}, q1maxs[3]{16.f, 16.f, 32.f};
    t.check(walks(wall.before + offset, wall.behind + offset, player->v.mins, player->v.maxs, player, "the player's box"),
            name,
            "the player's box walks through the hole start to end, never starting in solid");
    t.check(walks(wall.behind + offset, wall.before + offset, player->v.mins, player->v.maxs, player, "the way back"),
            name,
            "... and back");
    t.check(walks(wall.before + offset, wall.behind + offset, q1mins, q1maxs, nullptr, "Quake's box"),
            name,
            "Quake's 32 box (no narrowing) walks through it too");
    const glm::dvec3 mid = wall.face + offset + wall.dir * (wall.thick * 0.5);
    t.check(contentsAt(mid) == CONTENTS_EMPTY, name, "the crater's middle is empty (SV_PointContents)");
    const trace_t shot = line(wall.before + offset + glm::dvec3{0.0, 0.0, 20.0},
                              wall.behind + offset + glm::dvec3{0.0, 0.0, 20.0},
                              player);
    t.check(shot.fraction >= 1.f, name, "a shot passes through the hole");
    bool clear = true;
    for (const double d : {0.1, 0.5, 0.9})
    {
        for (const glm::dvec3& o : {glm::dvec3{0.0}, wall.side * 30.0, wall.side * -30.0, glm::dvec3{0.0, 0.0, 30.0}})
        {
            clear = clear && !anyPieceHolds(wall.face + offset + wall.dir * (wall.thick * d) + o);
        }
    }
    t.check(clear, name, "no runtime brush is left in the crater");
}

// The wall beside the holes still stands: a box and a shot stopped, solid inside it.
void wallStands(testkit::Tally& t, const char* name, double sideOffset, edict_t* player)
{
    const glm::dvec3 o = wall.side * sideOffset;
    t.check(blocked(o, player), name, "a box beside the hole is still stopped by the wall");
    const trace_t shot = line(wall.before + o + glm::dvec3{0.0, 0.0, 20.0}, wall.behind + o + glm::dvec3{0.0, 0.0, 20.0}, player);
    t.check(shot.fraction < 1.f, name, "a shot beside the hole hits the wall");
    const double inside = sideOffset > 0.0 ? sideOffset - 8.0 : sideOffset + 8.0; // (52 or 60: in the box or past it)
    for (const double s : {inside, sideOffset})
    {
        const glm::dvec3 p = wall.face + wall.side * s + wall.dir * (wall.thick * 0.5);
        t.check(contentsAt(p) == CONTENTS_SOLID, name, "the wall beside the crater is solid (SV_PointContents)");
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The crater's backing (geomodB: "carving holes ... makes the rest of the map visible through those gaps"): what a ray
// from inside a crater meets must be drawn. A runtime brush (a world piece) or a brush model is; the world only where
// one of its own faces lies there (no face: the inside of the solid, seen through to the far rooms), and not inside a
// carved box (the world shader discards its faces there), the sky's excepted.

// The world draws a face at p on the plane (n, d) (n toward the viewer).
[[nodiscard]] bool worldFaceDrawn(const glm::dvec3& p, const glm::dvec3& n, double d)
{
    const qmodel_t* m = sv.worldmodel;
    for (int i = 0; i < m->nummodelsurfaces; ++i)
    {
        const msurface_t& s = m->surfaces[m->firstmodelsurface + i];
        glm::dvec3        sn{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
        double            sd = s.plane->dist;
        if (s.flags & SURF_PLANEBACK)
        {
            sn = -sn;
            sd = -sd;
        }
        if (glm::dot(sn, n) < 0.99 || za::abs(sd - d) > 1.0 || !brushlight::surfaceHolds(m, &s, p, 1.0))
        {
            continue;
        }
        if (s.flags & SURF_DRAWSKY)
        {
            return true;
        }
        bool discarded = false;
        for (int b = 0; b < boxCount() && !discarded; ++b)
        {
            glm::vec3 lo{}, hi{};
            box(b, lo, hi);
            discarded = p.x > lo.x + 0.125 && p.y > lo.y + 0.125 && p.z > lo.z + 0.125 && p.x < hi.x - 0.125 &&
                        p.y < hi.y - 0.125 && p.z < hi.z - 0.125;
        }
        if (!discarded)
        {
            return true;
        }
    }
    return false;
}

struct Backing
{
    int        points = 0, rays = 0, gaps = 0;
    glm::dvec3 first{0.0}; // the first gap's point
};

// Rays from the crater's open points (its spine's, at fifths) in 128 directions: each must stop on something drawn.
// (`within`: only the gaps that near the ray's start counted: craterGaps)
[[nodiscard]] Backing backing(const deform::Carve& s, edict_t* pass, const double within = 1e9)
{
    Backing b;
    for (int i = 0; i <= 4; ++i)
    {
        const glm::dvec3 p = s.a + (s.b - s.a) * (double(i) / 4.0);
        if (contentsAt(p) != CONTENTS_EMPTY)
        {
            continue;
        }
        ++b.points;
        for (int k = 0; k < 128; ++k)
        {
            // (a golden spiral over the sphere)
            const double     z = 1.0 - (k + 0.5) / 64.0, r = glm::sqrt(za::max(0.0, 1.0 - z * z)), a = k * 2.39996323;
            const glm::dvec3 dir{r * glm::cos(a), r * glm::sin(a), z};
            const trace_t    t = line(p, p + dir * 4096.0, pass);
            if (t.startsolid || t.allsolid)
            {
                continue;
            }
            ++b.rays;
            const glm::dvec3 at{t.endpos[0], t.endpos[1], t.endpos[2]};
            const glm::dvec3 n{t.plane.normal[0], t.plane.normal[1], t.plane.normal[2]};
            const bool       drawn = t.fraction < 1.f && (t.ent != qcvm->edicts || worldFaceDrawn(at, n, t.plane.dist));
            if (!drawn && t.fraction * 4096.0 <= within && b.gaps++ == 0)
            {
                b.first = at;
            }
        }
    }
    return b;
}

// The survey: walls seen from the spawn and the map's items (8 ways level, 48..512 off, 160 apart), each carved as
// vr_test_carve_world carves (a cylinder of 44 along the way, from 8 before the face, 64 long) and a second carve 40
// to its side overlapping it; every crater backed. survey <first> <count>; view <i>: the player 112 before wall i,
// facing it (the screenshots).
struct Spot
{
    glm::dvec3 hit{0.0}, dir{1.0, 0.0, 0.0};
};
za::Vector<Spot> spots; // seat-shared: the survey's walls (one server)

void findSpots(edict_t* player)
{
    spots.clear();
    za::Vector<glm::dvec3> starts;
    (void)player; // (the map's own spots only: the same walls wherever the player was put)
    for (int i = 1; i < qcvm->num_edicts; ++i)
    {
        edict_t*    e     = EDICT_NUM(i);
        const char* klass = e->free ? "" : PR_GetString(e->v.classname);
        if (strncmp(klass, "item_", 5) == 0 || strncmp(klass, "weapon_", 7) == 0 || strncmp(klass, "info_player", 11) == 0)
        {
            starts.pushBack(glm::dvec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]});
        }
    }
    for (const glm::dvec3& o : starts)
    {
        const glm::dvec3 eye = o + glm::dvec3{0.0, 0.0, 32.0};
        if (contentsAt(eye) != CONTENTS_EMPTY)
        {
            continue;
        }
        for (int y = 0; y < 8; ++y)
        {
            const double     a = y * 0.25 * 3.14159265358979;
            const glm::dvec3 d{glm::cos(a), glm::sin(a), 0.0};
            const trace_t    t = line(eye, eye + d * 512.0, player);
            const glm::dvec3 hit{t.endpos[0], t.endpos[1], t.endpos[2]};
            const glm::dvec3 n{t.plane.normal[0], t.plane.normal[1], t.plane.normal[2]};
            if (t.fraction >= 1.f || t.startsolid || t.ent != qcvm->edicts || za::abs(n.z) > 0.2 ||
                glm::dot(n, -d) < 0.7 || glm::length(hit - eye) < 48.0)
            {
                continue;
            }
            bool near = false;
            for (const Spot& s : spots)
            {
                near = near || glm::length(s.hit - hit) < 160.0;
            }
            if (!near)
            {
                spots.pushBack(Spot{hit, d});
            }
        }
    }
}

[[nodiscard]] deform::Carve spotCarve(const Spot& s, double side)
{
    const glm::dvec3 across = glm::normalize(glm::cross(s.dir, glm::dvec3{0.0, 0.0, 1.0})) * side;
    deform::Carve    c;
    c.kind   = deform::ShapeKind::Cylinder;
    c.radius = 44.0;
    c.a      = s.hit + across - s.dir * 8.0;
    c.b      = s.hit + across + s.dir * 56.0;
    return c;
}

void survey(testkit::Tally& t, const char* name, edict_t* player, int first, int count)
{
    if (spots.empty() || boxCount() == 0) // (a fresh map: else the walls found before, pieces now)
    {
        findSpots(player);
    }
    Con_Printf("geomod: survey -- %d walls\n", static_cast<int>(spots.size()));
    for (int i = first; i < first + count && i < static_cast<int>(spots.size()); ++i)
    {
        const Spot&             s = spots[static_cast<za::SizeT>(i)];
        deform::WorldCarveStats st, st2;
        const deform::Carve     c1 = spotCarve(s, 0.0), c2 = spotCarve(s, 40.0);
        const int               kind = kindAt(s.hit + s.dir * 2.0);
        const bool              ok1  = deform::carveWorld(c1, 2, st);
        const Backing           b1   = backing(c1, player);
        const bool              ok2  = deform::carveWorld(c2, 2, st2);
        const Backing           b2   = backing(c2, player);
        const Backing           b1b  = backing(c1, player);
        Con_Printf(
            "geomod: survey #%d at (%.0f %.0f %.0f) way (%.2f %.2f) kind %d: carve %d (%d met, %d bedrock, %d cut "
            "into %d) %d gaps of %d rays; overlap %d (%d cut) %d+%d gaps of %d+%d\n",
            i,
            s.hit.x,
            s.hit.y,
            s.hit.z,
            s.dir.x,
            s.dir.y,
            kind,
            ok1,
            st.promoted,
            st.bedrock,
            st.cut,
            st.made,
            b1.gaps,
            b1.rays,
            ok2,
            st2.cut,
            b2.gaps,
            b1b.gaps,
            b2.rays,
            b1b.rays);
        for (const Backing* b : {&b1, &b2, &b1b})
        {
            if (b->gaps)
            {
                Con_Printf("geomod: survey #%d: a gap at (%.1f %.1f %.1f)\n", i, b->first.x, b->first.y, b->first.z);
            }
        }
        char what[96];
        q_snprintf(what, sizeof(what), "survey #%d: every crater ray stops on something drawn", i);
        t.check(b1.gaps + b2.gaps + b1b.gaps == 0, name, what);
    }
}

void view(testkit::Tally& t, const char* name, edict_t* player, int i)
{
    if (spots.empty() || boxCount() == 0)
    {
        findSpots(player);
    }
    if (!t.check(i >= 0 && i < static_cast<int>(spots.size()), name, "the wall is one of the survey's"))
    {
        return;
    }
    const Spot&      s    = spots[static_cast<za::SizeT>(i)];
    bool             ok   = false;
    const glm::dvec3 at   = s.hit - s.dir * 112.0;
    const double     F    = floorUnder(at, player, ok);
    player->v.origin[0]   = float(at.x);
    player->v.origin[1]   = float(at.y);
    player->v.origin[2]   = float((ok ? F : at.z - 46.0) + 25.0);
    player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
    player->v.angles[0] = player->v.angles[2] = player->v.v_angle[0] = player->v.v_angle[2] = 0.f;
    player->v.angles[1] = player->v.v_angle[1] = float(glm::degrees(glm::atan(s.dir.y, s.dir.x)));
    player->v.fixangle                         = 1.f;
    SV_LinkEdict(player, false);
    Con_Printf("geomod: view %d from (%.0f %.0f %.0f)\n", i, at.x, at.y, player->v.origin[2]);
}

// The world pieces the client has (a few frames after a carve): each in the last message from the server, so drawn
// wherever the player stands (a piece behind a wall, or wholly inside the compiled world's solid, is out of every PVS:
// unsent, the crater's back was missing and the far rooms showed through it).
void shown(testkit::Tally& t, const char* name)
{
    int all = 0, on = 0;
    for (int e = 1; e < qcvm->num_edicts; ++e)
    {
        const int id = brushes::ofEntity(e);
        if (const brushes::Brush* b = id ? brushes::find(id) : nullptr; b && isWorldPiece(b->group))
        {
            ++all;
            on += e < cl.num_entities && cl_entities[e].model && cl_entities[e].msgtime == cl.mtime[0] ? 1 : 0;
        }
    }
    Con_Printf("geomod: %d of %d world pieces on the client\n", on, all);
    t.check(all > 0 && on == all, name, "every world piece is on the client (drawn from anywhere)");
}

// ---------------------------------------------------------------------------------------------------------------------
// The visibility through the carve (vr_geomod_vis.cpp; geomodC: "If I stand inside carved geometry, some objects get
// culled (e.g. doors, lifts, ladders)"). The crater's eye: the hole's middle (the compiled world's solid leaf there).
// The door: the brush entity (a door, a lift, a button: a model "*N") nearest the crater that room A's eye sees.

struct VisCase
{
    glm::dvec3 eye{0.0};
    int        door = 0; // its edict (0: none)
};
VisCase visCase; // seat-shared: the self-test's (one server)

[[nodiscard]] glm::dvec3 eyeOf(const glm::dvec3& origin)
{
    return origin + glm::dvec3{0.0, 0.0, 22.0};
}

[[nodiscard]] const byte* fatAt(const glm::dvec3& p)
{
    vec3_t v{float(p.x), float(p.y), float(p.z)};
    return SV_FatPVS(v, sv.worldmodel);
}

[[nodiscard]] mleaf_t* leafAt(const glm::dvec3& p)
{
    vec3_t v{float(p.x), float(p.y), float(p.z)};
    return Mod_PointInLeaf(v, sv.worldmodel);
}

[[nodiscard]] int leafBit(const mleaf_t* l)
{
    return static_cast<int>(l - sv.worldmodel->leafs) - 1;
}

[[nodiscard]] bool hasBit(const byte* vis, int i)
{
    return i >= 0 && ((vis[i >> 3] >> (i & 7)) & 1) != 0;
}

[[nodiscard]] bool edictIn(const edict_t* e, const byte* vis)
{
    for (int i = 0; i < e->num_leafs; ++i)
    {
        if (hasBit(vis, e->leafnums[i]))
        {
            return true;
        }
    }
    return false;
}

// The open leaves `vis` has, and those it lacks.
void countLeaves(const byte* vis, int& seen, int& unseen)
{
    seen = unseen = 0;
    for (int i = 0; i < sv.worldmodel->numleafs; ++i)
    {
        if (sv.worldmodel->leafs[i + 1].contents == CONTENTS_SOLID)
        {
            continue;
        }
        (hasBit(vis, i) ? seen : unseen) += 1;
    }
}

[[nodiscard]] za::Vector<za::U8> copyVis(const byte* vis)
{
    za::Vector<za::U8> v;
    v.resize(static_cast<za::SizeT>((sv.worldmodel->numleafs + 7) >> 3), 0);
    ZA_MEMCPY(v.data(), vis, v.size());
    return v;
}

void visPhase(testkit::Tally& t, const char* name)
{
    const glm::dvec3 eye  = wall.face + wall.dir * (wall.thick * 0.5);
    visCase.eye           = eye;
    const glm::dvec3 eyeA = eyeOf(wall.before), eyeB = eyeOf(wall.behind);
    const float fEye[3]{float(eye.x), float(eye.y), float(eye.z)}, fEyeA[3]{float(eyeA.x), float(eyeA.y), float(eyeA.z)};
    mleaf_t* leafA = leafAt(eyeA);
    mleaf_t* leafB = leafAt(eyeB);
    t.check(leafAt(eye)->contents == CONTENTS_SOLID && contentsAt(eye) == CONTENTS_EMPTY,
            name,
            "the crater's eye: empty, its compiled leaf solid");
    const VisStats vs = visStats();
    Con_Printf("geomod: vis -- %d openings, %d open leaves, made in %.3f ms; the map has %d leaves\n",
               vs.openings,
               vs.leaves,
               vs.ms,
               sv.worldmodel->numleafs);
    t.check(vs.openings > 0 && vs.leaves > 0, name, "the carve's openings have open leaves");

    // In the crater: what its open leaves see (rooms A and B), not everything.
    const za::Vector<za::U8> crater = copyVis(fatAt(eye));
    int                      seen = 0, unseen = 0;
    countLeaves(crater.data(), seen, unseen);
    Con_Printf("geomod: vis -- from the crater %d open leaves seen, %d not\n", seen, unseen);
    t.check(hasBit(crater.data(), leafBit(leafA)) && hasBit(crater.data(), leafBit(leafB)),
            name,
            "from the crater (its leaf solid) the fat PVS has both rooms");
    t.check(unseen > 0, name, "... and not the whole map");

    // Room A through the hole: B's leaf; a far leaf not.
    const za::Vector<za::U8> rawA    = copyVis(Mod_LeafPVS(leafA, sv.worldmodel));
    const za::Vector<za::U8> fatA    = copyVis(fatAt(eyeA));
    int                      rawSeen = 0, rawUnseen = 0, aSeen = 0, aUnseen = 0;
    countLeaves(rawA.data(), rawSeen, rawUnseen);
    countLeaves(fatA.data(), aSeen, aUnseen);
    const bool bBefore = hasBit(rawA.data(), leafBit(leafB));
    Con_Printf("geomod: vis -- room A's leaf sees %d (the map's PVS: %d), %d not; room B's leaf %s the map's PVS of A\n",
               aSeen,
               rawSeen,
               aUnseen,
               bBefore ? "was in" : "was NOT in");
    t.check(hasBit(fatA.data(), leafBit(leafB)), name, "room A sees room B's leaf through the hole (server)");
    const byte* viewA = VR_GeomodViewVis(Mod_LeafPVS(leafA, sv.worldmodel), fEyeA, sv.worldmodel);
    t.check(viewA && hasBit(viewA, leafBit(leafB)), name, "... and the client's view (R_ChooseVis's)");
    int vSeen = 0, vUnseen = 0;
    countLeaves(viewA, vSeen, vUnseen);
    t.check(aUnseen > 0 && vUnseen > 0, name, "a far leaf seen through no hole stays culled (the PVS kept)");
    const byte* viewIn = VR_GeomodViewVis(nullptr, fEye, sv.worldmodel);
    t.check(viewIn && hasBit(viewIn, leafBit(leafA)) && hasBit(viewIn, leafBit(leafB)),
            name,
            "the client's view in the crater (its leaf solid): both rooms, not the all-visible fallback");

    // The door: the nearest brush entity room A sees, one in sight from the crater's mouth first (the screenshot's
    // placecrater 8); sent from the crater too.
    double best            = 1e30;
    visCase.door           = 0;
    edict_t*         doorE = nullptr;
    const glm::dvec3 mouth = wall.face + wall.dir * 8.0;
    for (int i = 1; i < qcvm->num_edicts; ++i)
    {
        edict_t* e = EDICT_NUM(i);
        // (the map's own: not a runtime brush, a world piece or a ladder; seen from A by the map's PVS alone)
        if (e->free || !e->v.model || PR_GetString(e->v.model)[0] != '*' || brushes::ofEntity(i) != 0 ||
            e->num_leafs == 0 || !edictIn(e, rawA.data()))
        {
            continue;
        }
        const glm::dvec3 c     = (glm::dvec3{e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]} +
                                  glm::dvec3{e->v.absmax[0], e->v.absmax[1], e->v.absmax[2]}) *
                                 0.5;
        const trace_t    sight = line(mouth, c, nullptr);
        const bool       seen  = sight.fraction >= 1.f || sight.ent == e;
        const double     d     = glm::length(c - eye) + (seen ? 0.0 : 1e6);
        if (d < best)
        {
            best         = d;
            visCase.door = i;
            doorE        = e;
        }
    }
    if (t.check(doorE != nullptr, name, "a door, lift or button room A sees"))
    {
        Con_Printf("geomod: vis -- the door: edict %d %s (%s), %.0f from the crater%s\n",
                   visCase.door,
                   PR_GetString(doorE->v.classname),
                   PR_GetString(doorE->v.model),
                   best < 1e6 ? best : best - 1e6,
                   best < 1e6 ? ", in sight from its mouth" : "");
        t.check(edictIn(doorE, crater.data()), name, "... is sent to a player whose eye is in the crater");
    }

    // An entity with no leaf (wholly in the compiled world's solid): sent when the view sees its crater.
    edict_t* probe      = ED_Alloc();
    probe->v.model      = PR_SetEngineString("progs/player.mdl");
    probe->v.modelindex = 1.f;
    probe->v.solid      = SOLID_NOT;
    for (int k = 0; k < 3; ++k)
    {
        probe->v.origin[k] = float(eye[k]);
        probe->v.mins[k]   = -2.f;
        probe->v.maxs[k]   = 2.f;
    }
    SV_LinkEdict(probe, false);
    const bool leafless = probe->num_leafs == 0;
    t.check(leafless, name, "a small entity in the crater's middle has no leaf");
    t.check(leafless && VR_GeomodSendPastPVS(probe, fatA.data()) != 0,
            name,
            "... and is sent to room A all the same (it sees the crater)");
    ED_Free(probe);

    // The cost a view: SV_FatPVS (opened) and the client's copy, timed.
    constexpr int n  = 2000;
    const double  t0 = Sys_DoubleTime();
    for (int i = 0; i < n; ++i)
    {
        (void)fatAt(i & 1 ? eye : eyeA);
    }
    const double t1 = Sys_DoubleTime();
    for (int i = 0; i < n; ++i)
    {
        (void)VR_GeomodViewVis(Mod_LeafPVS(leafA, sv.worldmodel), fEyeA, sv.worldmodel);
    }
    const double t2 = Sys_DoubleTime();
    Con_Printf("geomod: vis -- a view's cost: SV_FatPVS %.2f us, the client's %.2f us (with Mod_LeafPVS)\n",
               (t1 - t0) * 1e6 / n,
               (t2 - t1) * 1e6 / n);
}

// The player in the crater (his eye at its middle, or `depth` into the wall: the screenshot's, at the hole's mouth)
// facing the door (visclient: the client has it).
void placeInCrater(testkit::Tally& t, const char* name, edict_t* player, double depth)
{
    const glm::dvec3 eye  = depth > 0.0 ? wall.face + wall.dir * depth : visCase.eye;
    const glm::dvec3 at   = eye - glm::dvec3{0.0, 0.0, 22.0};
    player->v.origin[0]   = float(at.x);
    player->v.origin[1]   = float(at.y);
    player->v.origin[2]   = float(at.z);
    player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
    glm::dvec3 face                                                       = wall.dir * -1.0;
    if (visCase.door > 0)
    {
        const edict_t* d = EDICT_NUM(visCase.door);
        face             = (glm::dvec3{d->v.absmin[0], d->v.absmin[1], d->v.absmin[2]} +
                            glm::dvec3{d->v.absmax[0], d->v.absmax[1], d->v.absmax[2]}) *
                               0.5 -
                           eye;
    }
    Con_Printf("geomod: placecrater -- the eye at (%.0f %.0f %.0f) (its compiled leaf %s), facing (%.2f %.2f)\n",
               eye.x,
               eye.y,
               eye.z,
               leafAt(eye)->contents == CONTENTS_SOLID ? "solid" : "open",
               face.x,
               face.y);
    player->v.angles[0] = player->v.angles[2] = 0.f;
    player->v.angles[1]                       = float(glm::degrees(glm::atan(face.y, face.x)));
    player->v.v_angle[0] = player->v.v_angle[2] = 0.f;
    player->v.v_angle[1]                        = player->v.angles[1];
    player->v.fixangle                          = 1.f;
    SV_LinkEdict(player, false);
    t.check(!move(at, at, player->v.mins, player->v.maxs, MOVE_NORMAL, player).startsolid,
            name,
            "the player stands in the crater");
}

// The client's side, the player in the crater: the door received this frame, and the view's PVS (R_ChooseVis's, at
// the rendered eye) has its leaves and both rooms.
void visClient(testkit::Tally& t, const char* name)
{
    const int door = visCase.door;
    t.check(door > 0 && door < cl.num_entities && cl_entities[door].model && cl_entities[door].msgtime == cl.mtime[0],
            name,
            "the door is on the client (sent from the crater)");
    vec3_t      o{r_origin[0], r_origin[1], r_origin[2]};
    mleaf_t*    leaf  = Mod_PointInLeaf(o, cl.worldmodel);
    const bool  solid = leaf->contents == CONTENTS_SOLID || leaf->contents == CONTENTS_SKY;
    const byte* vis   = VR_GeomodViewVis(solid ? nullptr : Mod_LeafPVS(leaf, cl.worldmodel), o, cl.worldmodel);
    Con_Printf("geomod: visclient -- the view at (%.0f %.0f %.0f), its leaf %s; the crater's eye (%.0f %.0f %.0f)\n",
               o[0],
               o[1],
               o[2],
               solid ? "solid" : "open",
               visCase.eye.x,
               visCase.eye.y,
               visCase.eye.z);
    t.check(vis && door > 0 && edictIn(EDICT_NUM(door), vis), name, "the view's PVS has the door's leaves (drawn)");
    t.check(vis && hasBit(vis, leafBit(leafAt(eyeOf(wall.before)))) && hasBit(vis, leafBit(leafAt(eyeOf(wall.behind)))),
            name,
            "... and both rooms' (their faces drawn)");
}

// ---------------------------------------------------------------------------------------------------------------------
// The navmesh through the carve (geomodnav; vr_nav.cpp, NAVMESH.md 26). Each phase after vr_nav_settle's "nav: settled"
// (the classes' meshes up, no tile waiting for its rebuild); a grunt's size class (the map's walker) paths, by
// nav::followPath, from where a player stands before the wall:
//   navbefore -- to behind the wall: the path (if any) does not cross the wall at the hole;
//   navcarve  -- the hole carved (holeAt: carve's), the carve's counts noted;
//   navafter  -- the path is whole and crosses the wall through the hole, not much longer than the way straight; the
//                carve's tiles: some flagged, as many rebuilt as flagged and no other tile rebuilt since navcarve;
//   navfloor  -- a ramp's trough carved into the floor behind the start, sloping down away from the wall (a cylinder of
//                48, its spine down 56 over 160): before it, a path to its bottom's place ends on the floor above;
//   navdown   -- now the path ends down in the trough (under the floor), whole.

struct NavWay
{
    int       n       = -1;
    bool      partial = false, through = false;
    double    length = 0.0;
    glm::vec3 end{0.f};
};

struct NavCase
{
    glm::dvec3 rampA{0.0}, rampB{0.0}, bottom{0.0}; // the trough's spine (navfloor) and a point on its floor
    float      touched0 = 0.f, rebuilt0 = 0.f, tiles0 = 0.f;
};
NavCase navCase; // seat-shared: the self-test's case (one server)

[[nodiscard]] edict_t* navWalker()
{
    edict_t* found = nullptr;
    progs::forEachEdict(1,
                        [&found](edict_t* e)
    {
        if (!found && e->v.health > 0.f && e->v.classname && !strcmp(PR_GetString(e->v.classname), "monster_army"))
        {
            found = e;
        }
    });
    return found;
}

// The walker's class's path from a to b (feet), its straight corners: whole or not, its length, whether a leg crosses
// the wall's middle within the hole's radius of the hole.
[[nodiscard]] NavWay navWay(const edict_t* walker, const glm::dvec3& a, const glm::dvec3& b)
{
    NavWay          w;
    nav::PathCorner pts[32];
    w.n = nav::followPath(walker, glm::vec3{a}, glm::vec3{b}, pts, 32, w.partial);
    if (w.n <= 0)
    {
        return w;
    }
    w.end                = pts[w.n - 1].at;
    const glm::dvec3 mid = wall.face + wall.dir * (wall.thick * 0.5);
    for (int i = 0; i + 1 < w.n; ++i)
    {
        const glm::dvec3 p{pts[i].at}, q{pts[i + 1].at};
        w.length += glm::length(q - p);
        const double sp = glm::dot(p - mid, wall.dir), sq = glm::dot(q - mid, wall.dir);
        if (sp * sq <= 0.0 && sp != sq)
        {
            const glm::dvec3 x = p + (q - p) * (sp / (sp - sq));
            w.through          = w.through || za::abs(glm::dot(x - wall.face, wall.side)) < holeRadius;
        }
    }
    return w;
}

void printWay(const char* what, const NavWay& w)
{
    Con_Printf("geomod: nav %s -- %d corners, %s, %.0f long, %s the hole, ends at (%.0f %.0f %.0f)\n",
               what,
               w.n,
               w.partial ? "partial" : "whole",
               w.length,
               w.through ? "through" : "not through",
               w.end.x,
               w.end.y,
               w.end.z);
}

void navPhase(testkit::Tally& t, const char* name, const char* phase)
{
    const edict_t* walker = navWalker();
    if (!t.check(walker != nullptr, name, "a grunt on the map (its size class paths)"))
    {
        return;
    }
    const glm::dvec3 feet{0.0, 0.0, 24.0};
    const glm::dvec3 a = wall.before - feet, b = wall.behind - feet;
    const double     straight = glm::length(b - a);
    if (!strcmp(phase, "navbefore"))
    {
        const NavWay w = navWay(walker, a, b);
        printWay("before", w);
        t.check(w.n >= 0, name, "the grunt's class has its navmesh");
        t.check(!w.through, name, "before the carve no path goes through the wall");
    }
    else if (!strcmp(phase, "navcarve"))
    {
        navCase.touched0 = nav::obstacles(8);
        navCase.rebuilt0 = nav::obstacles(9);
        navCase.tiles0   = nav::obstacles(3);
        deform::WorldCarveStats st;
        t.check(deform::carveWorld(holeAt(wall.face), 2, st) && st.made > 0, name, "the hole carved");
    }
    else if (!strcmp(phase, "navafter"))
    {
        const NavWay w = navWay(walker, a, b);
        printWay("after", w);
        const float touched = nav::obstacles(8) - navCase.touched0, rebuilt = nav::obstacles(9) - navCase.rebuilt0,
                    tiles = nav::obstacles(3) - navCase.tiles0;
        Con_Printf(
            "geomod: nav tiles -- %.0f flagged by the carve, %.0f rebuilt for it, %.0f in all\n"
            "geomod: nav cost -- pool %.2f ms a tile (worst %.2f); main: snapshot %.2f ms, put in %.2f ms (worst)\n",
            static_cast<double>(touched),
            static_cast<double>(rebuilt),
            static_cast<double>(tiles),
            static_cast<double>(nav::obstacles(11)),
            static_cast<double>(nav::obstacles(12)),
            static_cast<double>(nav::obstacles(13)),
            static_cast<double>(nav::obstacles(14)));
        t.check(w.n > 0 && !w.partial, name, "after the carve the path is whole");
        t.check(w.through, name, "... and goes through the hole");
        t.check(w.length < straight * 1.3 + 64.0, name, "... not much longer than the way straight");
        t.check(touched > 0.f, name, "the carve flagged tiles");
        t.check(rebuilt == touched, name, "as many tiles rebuilt for it as it flagged");
        t.check(tiles == rebuilt, name, "no other tile rebuilt (no whole rebuild)");
    }
    else if (!strcmp(phase, "navfloor"))
    {
        constexpr double radius = 48.0;
        const glm::dvec3 up{0.0, 0.0, 1.0};
        const glm::dvec3 start = glm::dvec3{wall.before.x, wall.before.y, wall.floorZ} - wall.dir * 40.0;
        navCase.rampA          = start + up * (radius - 8.0);
        navCase.rampB          = navCase.rampA - wall.dir * 160.0 - up * 56.0;
        const glm::dvec3 s     = navCase.rampA + (navCase.rampB - navCase.rampA) * 0.75;
        navCase.bottom         = s - up * (radius - 1.0);
        const NavWay w         = navWay(walker, a, navCase.bottom);
        printWay("floor before", w);
        t.check(w.n > 0 && w.end.z > wall.floorZ - 4.0, name, "before: the path to the trough's place ends on the floor");
        deform::Carve c;
        c.kind   = deform::ShapeKind::Cylinder;
        c.radius = radius;
        c.a      = navCase.rampA;
        c.b      = navCase.rampB;
        deform::WorldCarveStats st;
        t.check(deform::carveWorld(c, 2, st) && st.made > 0, name, "the trough carved");
        Con_Printf(
            "geomod: nav floor -- trough from (%.0f %.0f %.0f) to (%.0f %.0f %.0f), floor %.0f, its bottom's "
            "point (%.0f %.0f %.0f) kind %d\n",
            navCase.rampA.x,
            navCase.rampA.y,
            navCase.rampA.z,
            navCase.rampB.x,
            navCase.rampB.y,
            navCase.rampB.z,
            wall.floorZ,
            navCase.bottom.x,
            navCase.bottom.y,
            navCase.bottom.z,
            kindAt(navCase.bottom - up * 4.0));
    }
    else if (!strcmp(phase, "navdown"))
    {
        const NavWay w = navWay(walker, a, navCase.bottom);
        printWay("floor after", w);
        t.check(w.n > 0 && !w.partial, name, "the path into the trough is whole");
        t.check(w.n > 0 && w.end.z < wall.floorZ - 24.0, name, "... and ends down in it (under the floor)");
    }
    else
    {
        t.check(false, name, "a nav phase (navbefore, navcarve, navafter, navfloor, navdown)");
    }
}

QVR_DEBUG_CMD void test_f()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("geomod: no local game\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::playerEdict();
    if (!player)
    {
        Con_Printf("geomod: no player\n");
        return;
    }
    const char*    phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "carve";
    char           name[64];
    testkit::Tally t;
    q_snprintf(name, sizeof(name), "geomod_%s", phase);
    if (!strcmp(phase, "squares")) // (any crater's: no wall of find's needed)
    {
        squaresPhase(t, name);
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "slotlight")) // lmcolour: [min3] the pieces' light drawn as baked (min3: maps of 3+ styles wanted)
    {
        const int                     min3 = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        const brushes::SlotLightCheck c    = brushes::checkSlotLight(true);
        Con_Printf("geomod: slotlight -- %d slots, %d maps (%d of 3+ styles), %d drawn otherwise\n",
                   c.slots,
                   c.maps,
                   c.maps3,
                   c.bad);
        t.check(c.slots > 0 && c.maps3 >= min3, name, "pieces written and settled, enough maps of 3+ styles among them");
        t.check(c.bad == 0, name, "every piece's light drawn as baked, every style (no map's styles read as colours)");
        t.verdict(name);
        return;
    }

    if (!strcmp(phase, "aim"))
    {
        // vr_test_carve_world centres on what the crosshair is on (crosshair::target: the hand's crosshair in a
        // headset, the middle of the screen flat), whatever way the player's body faces (it aimed along it before).
        glm::vec3  from{}, dir{}, at{};
        const bool aimed = crosshair::target(from, dir, at);
        t.check(aimed, name, "the crosshair has a target");
        const float yaw = player->v.angles[1];
        player->v.angles[1] += 90.f; // (the body turned away: the old aim)
        const char* shapes[2] = {"vr_test_carve_world sphere 16", "vr_test_carve_world cylinder 16 48"};
        for (int k = 0; k < 2 && aimed; ++k)
        {
            (void)crosshair::target(from, dir, at); // (again: the sphere's crater moved it)
            Cmd_ExecuteString(shapes[k], src_command);
            deform::Carve s;
            glm::dvec3    centre{0.0};
            const bool    carved = deform::lastWorldCarve(s, centre);
            // (the crosshair's point to the shape's spine)
            const glm::dvec3 p{at}, ab = s.b - s.a;
            const double u = glm::dot(ab, ab) > 0.0 ? za::clamp(glm::dot(p - s.a, ab) / glm::dot(ab, ab), 0.0, 1.0) : 0.0;
            const double spine = glm::length(s.a + ab * u - p);
            Con_Printf(
                "geomod: aim -- crosshair from (%.1f %.1f %.1f) at (%.1f %.1f %.1f); %s centred (%.1f %.1f %.1f): %.2f "
                "apart, the spine %.2f off\n",
                from.x,
                from.y,
                from.z,
                at.x,
                at.y,
                at.z,
                k ? "cylinder" : "sphere",
                centre.x,
                centre.y,
                centre.z,
                glm::length(centre - p),
                spine);
            t.check(carved && glm::length(centre - p) < 1.0,
                    name,
                    "the carve centres on the crosshair's target (within 1 unit)");
            t.check(carved && spine < 1.0, name, "the shape's spine goes through it");
        }
        player->v.angles[1] = yaw;
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "promote"))
    {
        // promote <i>: survey wall i's carve promoted only (not cut): its pieces in the world's place (screenshots: an
        // uncut promoted brush looks as the world did).
        const int i = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        if (spots.empty() || boxCount() == 0)
        {
            findSpots(player);
        }
        deform::WorldCarveStats st;
        const bool ok = i >= 0 && i < static_cast<int>(spots.size()) &&
                        deform::carveWorld(spotCarve(spots[static_cast<za::SizeT>(i)], 0.0), 2, st, true, false);
        Con_Printf("geomod: promote %d -- %d met, %d pieces\n", i, st.promoted, st.pieces);
        t.check(ok && st.pieces > 0, name, "promoted");
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "shown"))
    {
        shown(t, name);
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "survey") || !strcmp(phase, "view"))
    {
        const int a = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        if (phase[0] == 's')
        {
            survey(t, name, player, a, Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 64);
        }
        else
        {
            view(t, name, player, a);
        }
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "find") || (!wall.found && !strcmp(phase, "carve")))
    {
        if (!t.check(findWall(player), name, "a wall between two open spaces found"))
        {
            t.verdict(name);
            return;
        }
        printWall();
        // The way cleared: solid entities in the corridor through the wall (a physics crate settling into it) are
        // removed, so the walks answer for the world alone.
        const glm::dvec3 clo     = glm::min(wall.before, wall.behind) - glm::dvec3{80.0, 80.0, 48.0};
        const glm::dvec3 chi     = glm::max(wall.before, wall.behind) + glm::dvec3{80.0, 80.0, 96.0};
        int              cleared = 0;
        for (int i = 1; i < qcvm->num_edicts; ++i)
        {
            edict_t* e = EDICT_NUM(i);
            if (e->free || e == player || int(e->v.solid) == SOLID_NOT || int(e->v.solid) == SOLID_TRIGGER ||
                brushes::ofEntity(NUM_FOR_EDICT(e)) != 0)
            {
                continue;
            }
            if (e->v.absmin[0] < chi.x && e->v.absmin[1] < chi.y && e->v.absmin[2] < chi.z && e->v.absmax[0] > clo.x &&
                e->v.absmax[1] > clo.y && e->v.absmax[2] > clo.z)
            {
                ED_Free(e);
                ++cleared;
            }
        }
        Con_Printf("geomod: %d entities cleared from the way\n", cleared);
        if (!strcmp(phase, "find"))
        {
            t.verdict(name);
            return;
        }
    }
    if (!wall.found)
    {
        t.check(false, name, "no wall (run vr_geomod_test find first)");
        t.verdict(name);
        return;
    }
    if (!strncmp(phase, "nav", 3))
    {
        navPhase(t, name, phase);
        t.verdict(name);
        return;
    }

    if (!strcmp(phase, "carve"))
    {
        t.check(blocked(glm::dvec3{0.0}, player), name, "before: the wall stops a player's box");
        deform::WorldCarveStats st;
        const bool              carved = deform::carveWorld(holeAt(wall.face), 2, st);
        Con_Printf(
            "geomod: carve -- %d world brushes promoted into %d (%d unbreakable) in %.1f ms; %d cut into %d in "
            "%.1f ms\n",
            st.promoted,
            st.pieces,
            st.bedrock,
            st.promoteMs,
            st.cut,
            st.made,
            st.cutMs);
        t.check(carved && st.promoted > 0 && st.pieces > 0, name, "the wall's brushes promoted");
        t.check(st.cut > 0 && st.made > 0, name, "the promoted pieces cut");
        wall.boxes = boxCount();
        holeOpen(t, name, glm::dvec3{0.0}, player);
        wallStands(t, name, 72.0, player);
        wallStands(t, name, -72.0, player);
        // The crater's faces: the wall's texture (no "base" fallback on any world piece).
        int bare = 0, pieces = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            if (!isWorldPiece(b.group))
            {
                return;
            }
            ++pieces;
            for (const brushes::Face& f : b.faces)
            {
                bare += q_strcasecmp(f.texture, "base") == 0 ? 1 : 0;
            }
        });
        Con_Printf("geomod: %d world pieces now, %d brushes in all\n", pieces, brushes::count());
        t.check(pieces > 0 && bare == 0, name, "every world piece's face has a map texture");
    }
    else if (!strcmp(phase, "overlap"))
    {
        const glm::dvec3 shift = wall.side * 30.0;
        // The promotion alone first: its new pieces must all lie outside the first carve's box (composed: what was
        // promoted already is not promoted again).
        glm::vec3 lo1{}, hi1{};
        box(0, lo1, hi1);
        za::Vector<int> before;
        brushes::forEach([&](const brushes::Brush& b) { before.pushBack(b.id); });
        deform::WorldCarveStats st;
        const bool              promoted = deform::carveWorld(holeAt(wall.face + shift), 2, st, true, false);
        Con_Printf("geomod: overlap -- %d world brushes met, %d pieces made (%d unbreakable)\n",
                   st.promoted,
                   st.pieces,
                   st.bedrock);
        t.check(promoted && boxCount() == wall.boxes + 1 && st.pieces > 0, name, "the second carve promoted its own part");
        int again = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            for (const int id : before)
            {
                if (id == b.id)
                {
                    return;
                }
            }
            glm::dvec3 lo{}, hi{};
            if (brushes::bounds(b, lo, hi) && lo.x < hi1.x - 0.5 && lo.y < hi1.y - 0.5 && lo.z < hi1.z - 0.5 &&
                hi.x > lo1.x + 0.5 && hi.y > lo1.y + 0.5 && hi.z > lo1.z + 0.5)
            {
                ++again;
            }
        });
        t.check(again == 0, name, "the regions compose: nothing in the first box promoted again");
        const bool cut = deform::carveWorld(holeAt(wall.face + shift), 2, st, false, true);
        Con_Printf("geomod: overlap -- %d cut into %d in %.1f ms\n", st.cut, st.made, st.cutMs);
        t.check(cut && st.cut > 0, name, "the second hole cut");
        wall.boxes = boxCount();
        holeOpen(t, name, glm::dvec3{0.0}, player);
        holeOpen(t, name, shift, player);
        wallStands(t, name, -72.0, player);
        // (his screenshot: two overlapping carves, the far rooms through the gaps) every ray from either crater stops
        // on something drawn
        const Backing b1 = backing(holeAt(wall.face), player), b2 = backing(holeAt(wall.face + shift), player);
        Con_Printf("geomod: overlap -- %d+%d rays from the craters, %d+%d stopped on nothing drawn\n",
                   b1.rays,
                   b2.rays,
                   b1.gaps,
                   b2.gaps);
        t.check(b1.rays > 0 && b2.rays > 0 && b1.gaps + b2.gaps == 0,
                name,
                "no gap: every ray from both craters stops on something drawn");
    }
    else if (!strcmp(phase, "outside"))
    {
        // An outer wall: a breakable world brush's upright face with open space before it (32 out of its middle) and
        // bedrock behind it within 96, the nearest to the found wall. Carved as vr_test_carve_world does, the tunnel
        // long enough to reach the bedrock: the wall is cut, the bedrock is not (the crater ends on it), and every ray
        // from the crater stops on something drawn (never the void, never the far rooms).
        glm::dvec3 hit{0.0}, inward{0.0};
        double     best = 1e30, deep = 0.0;
        for (int i = 0; i < hull::worldSolidCount(); ++i)
        {
            if (kindOf(i) != 0)
            {
                continue;
            }
            int        c = 0;
            glm::dvec3 lo{}, hi{};
            (void)hull::worldSolid(i,
                                   c,
                                   lo,
                                   hi,
                                   [&](const glm::dvec3& n, double, const glm::dvec3* pts, int count)
            {
                if (za::abs(n.z) > 0.01 || count < 3)
                {
                    return;
                }
                glm::dvec3 m{0.0};
                for (int k = 0; k < count; ++k)
                {
                    m += pts[k];
                }
                m /= double(count);
                const double dist = glm::length(m - wall.face);
                if (dist >= best || contentsAt(m + n * 32.0) != CONTENTS_EMPTY ||
                    contentsAt(m + n * 32.0 - glm::dvec3{0.0, 0.0, 40.0}) != CONTENTS_EMPTY)
                {
                    return;
                }
                for (double d = 2.0; d <= 96.0; d += 2.0)
                {
                    if (contentsAt(m - n * d) != CONTENTS_SOLID)
                    {
                        return; // (open space behind it first: a wall between rooms)
                    }
                    if (kindAt(m - n * d) == 1)
                    {
                        best   = dist;
                        hit    = m;
                        inward = -n;
                        deep   = d;
                        return;
                    }
                }
            });
        }
        t.check(best < 1e29, name, "an outer wall with bedrock behind it found");
        if (best < 1e29)
        {
            Con_Printf("geomod: outside wall at (%.0f %.0f %.0f), %.0f from the wall, bedrock %.0f in\n",
                       hit.x,
                       hit.y,
                       hit.z,
                       best,
                       deep);
            deform::Carve s;
            s.kind   = deform::ShapeKind::Cylinder;
            s.radius = 24.0;
            s.a      = hit - inward * 8.0;
            s.b      = hit + inward * (deep + 24.0);
            deform::WorldCarveStats st;
            const bool              carved = deform::carveWorld(s, 2, st);
            Con_Printf("geomod: outside -- %d world brushes met, %d pieces (%d bedrock); %d cut into %d\n",
                       st.promoted,
                       st.pieces,
                       st.bedrock,
                       st.cut,
                       st.made);
            wall.boxes   = boxCount();
            wall.bedrock = s;
            t.check(carved && st.bedrock > 0 && st.cut > 0, name, "the outer wall cut, the bedrock behind it promoted");
            t.check(contentsAt(hit + inward * 2.0) == CONTENTS_EMPTY, name, "the outer wall is open where the tunnel was cut");
            t.check(contentsAt(hit + inward * (deep + 12.0)) == CONTENTS_SOLID,
                    name,
                    "the tunnel ends on the bedrock (solid within the shape)");
            const trace_t s1 = line(hit - inward * 32.0, hit + inward * (deep + 24.0), player);
            const double  at = glm::dot(glm::dvec3{s1.endpos[0], s1.endpos[1], s1.endpos[2]} - hit, inward);
            t.check(s1.fraction < 1.f && za::abs(at - deep) < 2.5, name, "a shot down the tunnel stops on the bedrock's face");
            const Backing k = backing(s, player);
            Con_Printf("geomod: outside -- %d rays from %d points, %d stopped on nothing drawn\n", k.rays, k.points, k.gaps);
            t.check(k.rays > 0 && k.gaps == 0, name, "no ray from the crater reaches the void or the far rooms");
            // The bedrock's look (geomodC): every face of every bedrock piece the rock, aligned to the world (a texel a
            // unit), its texture made and uploaded.
            int rockFaces = 0, otherFaces = 0;
            brushes::forEach([&](const brushes::Brush& b)
            {
                if (b.group != bedrockGroup)
                {
                    return;
                }
                for (const brushes::Face& f : b.faces)
                {
                    const bool aligned = f.scaleU == 1.0 && f.scaleV == 1.0 && za::abs(glm::dot(f.uAxis, f.vAxis)) < 1e-9;
                    (q_strcasecmp(f.texture, bedrockTexture()) == 0 && aligned ? rockFaces : otherFaces) += 1;
                }
            });
            const texture_s* rt = rockTexture(rockName);
            Con_Printf("geomod: outside -- bedrock faces: %d the rock (%s), %d not; the built-in %s\n",
                       rockFaces,
                       bedrockTexture(),
                       otherFaces,
                       rt && rt->gltexture ? "uploaded" : "MISSING");
            t.check(rockFaces > 0 && otherFaces == 0, name, "every bedrock face is the bedrock texture, world-aligned");
            t.check(rt && rt->gltexture && rt->width == 128, name, "the built-in rock texture is made and uploaded");
        }
    }
    else if (!strcmp(phase, "place") || !strcmp(phase, "placeback"))
    {
        // Before the hole facing it; placeback: behind it, 96 back, facing it from the other side (the screenshots).
        const bool       back = phase[5] == 'b';
        const glm::dvec3 at   = back ? wall.behind + wall.dir * 56.0 : wall.before;
        const glm::dvec3 face = back ? -wall.dir : wall.dir;
        player->v.origin[0]   = float(at.x);
        player->v.origin[1]   = float(at.y);
        player->v.origin[2]   = float(at.z + 1.0);
        player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
        player->v.angles[0] = player->v.angles[2] = 0.f;
        player->v.angles[1]                       = float(glm::degrees(glm::atan(face.y, face.x)));
        player->v.v_angle[0] = player->v.v_angle[2] = 0.f;
        player->v.v_angle[1]                        = player->v.angles[1];
        player->v.fixangle                          = 1.f;
        SV_LinkEdict(player, false);
        Con_Printf("geomod: place at %.1f %.1f %.1f yaw %.1f thick %.1f\n",
                   at.x,
                   at.y,
                   at.z + 1.0,
                   static_cast<double>(player->v.angles[1]),
                   wall.thick); // (a remote player put there: mp_test.py geomod)
        t.check(!move(at, at, player->v.mins, player->v.maxs, MOVE_NORMAL, player).startsolid,
                name,
                back ? "the player stands behind the hole" : "the player stands before the hole");
    }
    else if (!strcmp(phase, "light"))
    {
        // The pieces' light once baked (run it a few hundred frames after the carve): the wall's two faces and the
        // crater's inner faces lit, none black (the bake's occlusion and contents read the carved world, not the
        // compiled one the crater is inside of).
        const double nearDist = glm::dot(wall.face, -wall.dir), farDist = glm::dot(wall.face, wall.dir) + wall.thick;
        double       sum[3]{}, lo[3]{1e9, 1e9, 1e9};
        int          n[3]{}, unbaked = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            if (b.group != worldGroup)
            {
                return;
            }
            // (the faces that show: open space 2 off the middle of their polygon -- not a face between two pieces, nor
            // one against the hidden world past the box)
            za::Vector<int> shows;
            brushes::forEachPolygon(b,
                                    [&](int face, const glm::dvec3* pts, int count)
            {
                glm::dvec3 c{0.0};
                for (int i = 0; i < count; ++i)
                {
                    c += pts[i] / static_cast<double>(count);
                }
                const glm::dvec3 o = c + b.faces[static_cast<za::SizeT>(face)].normal * 2.0;
                if (contentsAt(o) == CONTENTS_EMPTY)
                {
                    shows.pushBack(face);
                }
            });
            for (za::SizeT k = 0; k < b.faces.size(); ++k)
            {
                bool seen = false;
                for (const int s : shows)
                {
                    seen = seen || s == static_cast<int>(k);
                }
                if (!seen)
                {
                    continue;
                }
                const brushes::Face& f    = b.faces[k];
                int                  kind = -1; // 0 the near face, 1 the far face, 2 the crater's
                if (glm::dot(f.normal, -wall.dir) > 0.99 && za::abs(f.dist - nearDist) < 0.5)
                {
                    kind = 0;
                }
                else if (glm::dot(f.normal, wall.dir) > 0.99 && za::abs(f.dist - farDist) < 1.0)
                {
                    kind = 1;
                }
                else if (za::abs(glm::dot(f.normal, wall.dir)) < 0.01 && za::abs(f.normal.z) < 0.99)
                {
                    kind = 2; // (a side of the 12-gon: across the wall's way, not the floor or top)
                }
                double mean  = 0.0;
                bool   baked = false;
                if (kind < 0 || !brushes::faceLight(b.id, static_cast<int>(k), mean, baked))
                {
                    continue;
                }
                unbaked += baked ? 0 : 1;
                sum[kind] += mean;
                lo[kind] = za::min(lo[kind], mean);
                ++n[kind];
            }
        });
        const char* names[3] = {"near face", "far face", "crater sides"};
        for (int k = 0; k < 3; ++k)
        {
            Con_Printf("geomod: light %s: %d faces, mean %.1f, darkest %.1f\n",
                       names[k],
                       n[k],
                       n[k] ? sum[k] / n[k] : 0.0,
                       n[k] ? lo[k] : 0.0);
        }
        // The bedrock's faces the outside phase's crater shows: lit by the same bake, darker (vr_brush_bedrock_shade).
        double rock  = 0.0;
        int    rocks = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            if (b.group != bedrockGroup)
            {
                return;
            }
            brushes::forEachPolygon(b,
                                    [&](int face, const glm::dvec3* pts, int count)
            {
                glm::dvec3 c{0.0};
                for (int i = 0; i < count; ++i)
                {
                    c += pts[i] / static_cast<double>(count);
                }
                double mean  = 0.0;
                bool   baked = false;
                if (contentsAt(c + b.faces[static_cast<za::SizeT>(face)].normal * 2.0) == CONTENTS_EMPTY &&
                    brushes::faceLight(b.id, face, mean, baked) && baked)
                {
                    rock += mean;
                    ++rocks;
                }
            });
        });
        Con_Printf("geomod: light bedrock: %d faces, mean %.1f\n", rocks, rocks ? rock / rocks : 0.0);
        t.check(rocks > 0 && rock / rocks > 1.0, name, "the bedrock the outer wall's crater shows is lit");
        t.check(rocks > 0 && n[2] > 0 && rock / rocks < sum[2] / n[2], name, "... and darker than the crater's sides");
        t.check(unbaked == 0, name, "every piece baked");
        t.check(n[0] > 0 && sum[0] / za::max(1, n[0]) >= 16.0, name, "the wall's near face lit");
        t.check(n[1] > 0 && sum[1] / za::max(1, n[1]) >= 16.0, name, "the wall's far face lit");
        t.check(n[2] > 0 && sum[2] / za::max(1, n[2]) >= 8.0 && lo[2] >= 2.0, name, "the crater's sides lit, none black");
    }
    else if (!strcmp(phase, "vis"))
    {
        visPhase(t, name);
    }
    else if (!strcmp(phase, "placecrater"))
    {
        placeInCrater(t, name, player, Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 0.0);
    }
    else if (!strcmp(phase, "visclient"))
    {
        visClient(t, name);
    }
    else if (!strcmp(phase, "viewrock"))
    {
        // Before the outer wall's crater (the outside phase's), facing into it, the eye on its axis: its end the
        // bedrock (the screenshot; noclip holds him there).
        const deform::Carve& s      = wall.bedrock;
        const glm::dvec3     inward = glm::normalize(s.b - s.a);
        glm::dvec3           at     = s.a - inward * 40.0 - glm::dvec3{0.0, 0.0, 22.0};
        const bool           ok     = contentsAt(at + glm::dvec3{0.0, 0.0, 22.0}) == CONTENTS_EMPTY;
        player->v.origin[0]         = float(at.x);
        player->v.origin[1]         = float(at.y);
        player->v.origin[2]         = float(at.z);
        player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
        player->v.angles[0] = player->v.angles[2] = 0.f;
        player->v.angles[1]                       = float(glm::degrees(glm::atan(inward.y, inward.x)));
        player->v.v_angle[0] = player->v.v_angle[2] = 0.f;
        player->v.v_angle[1]                        = player->v.angles[1];
        player->v.fixangle                          = 1.f;
        SV_LinkEdict(player, false);
        t.check(ok, name, "the eye is in the open before the outer wall's crater");
    }
    else if (!strcmp(phase, "probe"))
    {
        // (diagnostics: what holds a player up before the hole and in it)
        for (const double s : {-24.0, 0.0, 8.0, 24.0})
        {
            const glm::dvec3 p = glm::dvec3{wall.face.x, wall.face.y, wall.before.z} + wall.dir * s;
            const trace_t    a = line(p, p - glm::dvec3{0.0, 0.0, 256.0}, player);
            const trace_t b = move(p, p - glm::dvec3{0.0, 0.0, 256.0}, player->v.mins, player->v.maxs, MOVE_NORMAL, player);
            Con_Printf(
                "geomod: probe %+.0f: point down to %.1f (ent %d), box down to %.1f (ent %d, startsolid %d); "
                "contents 1 under the floor %d\n",
                s,
                a.endpos[2],
                a.ent ? NUM_FOR_EDICT(a.ent) : -1,
                b.endpos[2],
                b.ent ? NUM_FOR_EDICT(b.ent) : -1,
                b.startsolid,
                contentsAt(glm::dvec3{p.x, p.y, wall.floorZ - 1.0}));
        }
        return;
    }
    else if (!strcmp(phase, "walked"))
    {
        const glm::dvec3 o{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
        const double     along = glm::dot(o - wall.face, wall.dir);
        Con_Printf("geomod: the player is at (%.1f %.1f %.1f): %.1f past the wall's face (thick %.1f)\n",
                   o.x,
                   o.y,
                   o.z,
                   along,
                   wall.thick);
        t.check(along > wall.thick + 16.0, name, "the player walked through the hole (+forward) to the far side");
    }
    else if (!strcmp(phase, "check"))
    {
        t.check(boxCount() == wall.boxes && wall.boxes > 0, name, "the load kept the carved boxes");
        holeOpen(t, name, glm::dvec3{0.0}, player);
        wallStands(t, name, -72.0, player);
    }
    else
    {
        Con_Printf(
            "geomod: phases: find, carve, overlap, outside, vis, placecrater, visclient, viewrock, place, walked, check\n");
        return;
    }
    t.verdict(name);
}

QVR_DEBUG_CMD void dump_f()
{
    Con_Printf("geomod dump: boxes=%d world brushes=%d\n", boxCount(), hull::worldSolidCount());
    for (int i = 0; i < boxCount(); ++i)
    {
        glm::vec3 lo{}, hi{};
        box(i, lo, hi);
        Con_Printf("geomod dump: box %d = (%.0f %.0f %.0f) .. (%.0f %.0f %.0f)\n", i, lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
    }
    int n[3]{};
    for (int i = 0; i < hull::worldSolidCount(); ++i)
    {
        const int k = kindOf(i);
        if (k >= 0 && k < 3)
        {
            ++n[k];
        }
    }
    int world = 0, locked = 0, cores = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        world += b.group == worldGroup ? 1 : 0;
        locked += b.group == bedrockGroup ? 1 : 0;
        cores += b.group == coreGroup ? 1 : 0;
    });
    Con_Printf("geomod dump: breakable=%d unbreakable=%d sky=%d; pieces breakable=%d unbreakable=%d core=%d\n",
               n[0],
               n[1],
               n[2],
               world,
               locked,
               cores);
    if (Cmd_Argc() > 4 && !strcmp(Cmd_Argv(1), "brushat"))
    {
        // geomodsquares: the world brush at a point, its kind, its faces and what lies just outside each face's middle
        const glm::dvec3 p{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        int              cc = 0;
        const int        i  = hull::worldSolidAt(p, cc);
        glm::dvec3       lo{}, hi{};
        int              contents = 0;
        Con_Printf("geomod dump: brush at (%.0f %.0f %.0f): %d, contents %d, kind %d\n", p.x, p.y, p.z, i, cc, kindOf(i));
        (void)hull::worldSolid(i,
                               contents,
                               lo,
                               hi,
                               [&](const glm::dvec3& n, double d, const glm::dvec3* pts, int cnt)
        {
            glm::dvec3 ctr{0.0};
            for (int k = 0; k < cnt; ++k)
            {
                ctr += pts[k];
            }
            ctr /= static_cast<double>(cnt);
            int                    c2 = 0;
            const int              j  = hull::worldSolidAt(ctr + n * 0.25, c2);
            za::Vector<glm::dvec3> off;
            for (int k = 0; k < cnt; ++k)
            {
                off.pushBack(pts[k] + n * 0.25);
            }
            int parts = 0, open = 0;
            hull::worldLeavesOn(off.data(),
                                cnt,
                                [&](int contents, int, const glm::dvec3* q, int qc)
            {
                ++parts;
                if (contents != CONTENTS_SOLID && contents != CONTENTS_SKY)
                {
                    ++open;
                    glm::dvec3 qlo = q[0], qhi = q[0];
                    for (int k = 1; k < qc; ++k)
                    {
                        qlo = glm::min(qlo, q[k]);
                        qhi = glm::max(qhi, q[k]);
                    }
                    Con_Printf("geomod dump:     open part, contents %d, (%.1f %.1f %.1f)..(%.1f %.1f %.1f), %d points\n",
                               contents,
                               qlo.x,
                               qlo.y,
                               qlo.z,
                               qhi.x,
                               qhi.y,
                               qhi.z,
                               qc);
                }
            });
            Con_Printf("geomod dump:   walk: %d parts, %d open\n", parts, open);
            Con_Printf("geomod dump:   face (%.2f %.2f %.2f) %.1f, %d points, middle (%.0f %.0f %.0f): out %d contents %d\n",
                       n.x,
                       n.y,
                       n.z,
                       d,
                       cnt,
                       ctr.x,
                       ctr.y,
                       ctr.z,
                       j,
                       c2);
        });
        Con_Printf("geomod dump:   bounds (%.0f %.0f %.0f)..(%.0f %.0f %.0f)\n", lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
    }
    if (Cmd_Argc() > 7 && !strcmp(Cmd_Argv(1), "lightat"))
    {
        // geomodsquares: the world's lightmap at a point (now, as compiled, as shown)
        const glm::vec3 p{float(Q_atof(Cmd_Argv(2))), float(Q_atof(Cmd_Argv(3))), float(Q_atof(Cmd_Argv(4)))};
        const glm::vec3 n{float(Q_atof(Cmd_Argv(5))), float(Q_atof(Cmd_Argv(6))), float(Q_atof(Cmd_Argv(7)))};
        glm::vec3       now{}, compiled{}, shown{};
        const bool      ok = worldrelight::probe(p, n, now, compiled, shown);
        Con_Printf("geomod dump: light at (%.0f %.0f %.0f): %s now %.0f %.0f %.0f, compiled %.0f %.0f %.0f, shown %.0f %.0f %.0f\n",
                   p.x,
                   p.y,
                   p.z,
                   ok ? "found" : "none",
                   now.x,
                   now.y,
                   now.z,
                   compiled.x,
                   compiled.y,
                   compiled.z,
                   shown.x,
                   shown.y,
                   shown.z);
    }
    if (Cmd_Argc() > 5 && !strcmp(Cmd_Argv(1), "surfs") && sv.worldmodel)
    {
        // geomodsquares: the world's surfaces near a point (within r): texture, plane, box
        const glm::dvec3 p{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        const double     r = Q_atof(Cmd_Argv(5));
        const qmodel_t*  m = sv.worldmodel;
        for (int k = 0; k < m->numsurfaces; ++k)
        {
            const msurface_t& s = m->surfaces[k];
            const glm::dvec3  lo{s.mins[0], s.mins[1], s.mins[2]}, hi{s.maxs[0], s.maxs[1], s.maxs[2]};
            if (glm::length(glm::clamp(p, lo, hi) - p) > r)
            {
                continue;
            }
            const float sg = (s.flags & SURF_PLANEBACK) ? -1.f : 1.f;
            Con_Printf("geomod dump: surf %d %s n(%.0f %.0f %.0f) d %.0f (%.0f %.0f %.0f)..(%.0f %.0f %.0f) flags %x\n",
                       k,
                       (s.texinfo->texnum >= 0 && s.texinfo->texnum < m->numtextures && m->textures[s.texinfo->texnum])
                           ? m->textures[s.texinfo->texnum]->name
                           : "?",
                       sg * s.plane->normal[0],
                       sg * s.plane->normal[1],
                       sg * s.plane->normal[2],
                       sg * s.plane->dist,
                       lo.x,
                       lo.y,
                       lo.z,
                       hi.x,
                       hi.y,
                       hi.z,
                       s.flags);
        }
    }
    if (Cmd_Argc() > 1 && !strcmp(Cmd_Argv(1), "pieces"))
    {
        // geomodsquares: each world piece, its group, box and faces' textures (and normals)
        brushes::forEach([&](const brushes::Brush& b)
        {
            glm::dvec3 lo{}, hi{};
            if (b.group != worldGroup && b.group != bedrockGroup && b.group != coreGroup && !isEntityPiece(b.group))
            {
                return;
            }
            (void)brushes::bounds(b, lo, hi);
            Con_Printf("geomod dump: piece #%d %s (%.0f %.0f %.0f)..(%.0f %.0f %.0f):",
                       b.id,
                       b.group == worldGroup     ? "world"
                       : b.group == coreGroup    ? "core"
                       : b.group == bedrockGroup ? "rock"
                                                 : "entity",
                       lo.x,
                       lo.y,
                       lo.z,
                       hi.x,
                       hi.y,
                       hi.z);
            brushes::forEachPolygon(b,
                                    [&](int face, const glm::dvec3* pts, int cnt)
            {
                const brushes::Face& f = b.faces[static_cast<za::SizeT>(face)];
                glm::dvec3           c{0.0};
                for (int k = 0; k < cnt; ++k)
                {
                    c += pts[k];
                }
                c /= double(za::max(cnt, 1));
                Con_Printf(" %s/%s(%.0f %.0f %.0f)",
                           f.texture,
                           surfaceTextureAt(c, f.normal, f.dist),
                           f.normal.x,
                           f.normal.y,
                           f.normal.z);
            });
            Con_Printf("\n");
        });
    }
    for (const ProtectZone& z : protectedZones())
    {
        Con_Printf("geomod dump: protected %s *%d = (%.0f %.0f %.0f) .. (%.0f %.0f %.0f)\n",
                   protectKindName(z.kind),
                   z.model,
                   z.lo.x,
                   z.lo.y,
                   z.lo.z,
                   z.hi.x,
                   z.hi.y,
                   z.hi.z);
    }
}

} // namespace

int craterGaps(const glm::dvec3& a, const glm::dvec3& b, edict_t* pass, double within, int& rays, glm::dvec3& first)
{
    deform::Carve s;
    s.a                = a;
    s.b                = b;
    const Backing back = backing(s, pass, within);
    rays               = back.rays;
    first              = back.first;
    return back.gaps;
}

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_test", test_f);
    Cmd_AddCommand("vr_geomod_dump", dump_f);
}

} // namespace qvr::geomod
