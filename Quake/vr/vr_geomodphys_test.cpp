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

#include "vr_carve_observations.hpp"
#include "glm/vec2.hpp"
#include "q_types.h"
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
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_grass.hpp"
#include "vr_grasscut.hpp"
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
    glm::dvec3 floorAt{0.0};                          // the floor crater's blast point
    glm::dvec3 wallFace{0.0}, wallDir{1.0, 0.0, 0.0}; // the hole's middle on the near face, into the wall
    double     wallThick = 0.0;
    glm::dvec3 grassAt{0.0};                     // the grass crater's blast point
    int        grassBlasts = 0;                  // grassblast2's craters so far
    int        grassGone   = 0;                  // grassundo: the blades left out before it
    int        grassBack   = 0;                  // ... and those shown again so far
    glm::dvec3 webAt{0.0};                       // the web whose surface went
    int        webFarAll = 0, webFarShown = 0;   // the webs 200..400 away before
    glm::dvec3 mossRoot{0.0};                    // the strand whose ceiling went
    int        mossFarAll = 0, mossFarShown = 0; // the strands 200..400 away before
    int        prop         = 0;                 // the dropped or thrown pickup's edict
    int        frames       = 0;                 // a waiting phase's frames so far
    int        still        = 0;                 // ... the frames the prop has been still
    int        lightsBefore = 0;
    glm::dvec3 seamAt{0.0};         // the seam's floor (seam)
    glm::dvec3 slid[2]{};           // where the slid pickup rested: chunked, whole
    int        slides  = 0;         // the slides done
    bool       chunked = false;     // this slide's level in chunks
    double     lift[2]{}, tip[2]{}; // each slide's most height over the floor, most pitch or roll (degrees)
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

// A pickup lying in the map (not the player's), made a loose physics object (vr_physics_loose) next frame: its number.
[[nodiscard]] int pickup(int skip)
{
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; ++i)
    {
        edict_t* e = EDICT_NUM(i);
        if (!e->free && i != skip && e->v.modelindex != 0.f && !strncmp(PR_GetString(e->v.classname), "item_", 5))
        {
            return i;
        }
    }
    return 0;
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
        if (t.check(grass::landSpot(spot), name, "a grassy floor"))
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
        (void)grass::cut::sweep(a, b, a + step, b + step, glm::vec3{0.f, 60.f, 0.f});
        ++st.frames;
        return;
    }
    else if (!strcmp(phase, "grassclipscheck"))
    {
        int near = 0, lying = 0, over = 0;
        grass::cut::hovering(glm::vec3{st.grassAt}, 60.f, near, lying, over);
        const int sunk = static_cast<int>(grass::cut::stats().refloored);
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
        grass::cut::hovering(glm::vec3{st.grassAt}, 60.f, near, lying, over);
        t.check(lying > 4 && over == 0, name, va("clippings lie on the grass before the blast (%d)", lying));
        int all = 0, shown = 0;
        grass::carvedBlades(glm::vec3{st.grassAt}, 0.f, 400.f, all, shown);
        t.check(all == 0, name, "no chunk carved before the blast");
        t.check(grass::chunkLive(glm::vec3{st.grassAt}), name, "the grass there grown");
        const blastcarve::Outcome out = blastAt(st.grassAt, up, 120.f);
        t.check(out == blastcarve::Outcome::Queued, name, va("the grassy floor blasted (%s)", blastcarve::outcomeName(out)));
        Con_Printf("geomodphys: grass crater at (%.0f %.0f %.0f)\n", st.grassAt.x, st.grassAt.y, st.grassAt.z);
    }
    else if (!strcmp(phase, "grasscheck"))
    {
        int inAll = 0, inShown = 0, nearAll = 0, nearShown = 0, outAll = 0, outShown = 0;
        grass::carvedBlades(glm::vec3{st.grassAt}, 0.f, 20.f, inAll, inShown);
        grass::carvedBlades(glm::vec3{st.grassAt}, 0.f, 40.f, nearAll, nearShown);
        grass::carvedBlades(glm::vec3{st.grassAt}, 100.f, 200.f, outAll, outShown);
        Con_Printf(
            "geomodphys: grass -- crater middle %d of %d shown, within 40 %d of %d, 100..200 out %d of %d, %llu "
            "left out in all\n",
            inShown,
            inAll,
            nearShown,
            nearAll,
            outShown,
            outAll,
            grass::carvedDroppedBlades());
        t.check(inShown == 0, name, "no blade in the crater's middle (20 units) shown");
        t.check(nearAll > nearShown, name, "the blades round the crater left out");
        t.check(outAll > 0 && outShown == outAll, name, "the blades 100 units out all there");
        t.check(grass::carvedDroppedBlades() > 0, name, "blades left out");
        int chunks = 0, blades = 0, gone = 0, differ = 0;
        grass::carveCheck(chunks, blades, gone, differ);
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
        grass::carveCheck(chunks, blades, st.grassGone, differ);
        int best = 0, bestShown = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            glm::dvec3 lo{}, hi{};
            if (!geomod::isWorldPiece(b.group) || !brushes::bounds(b, lo, hi) || hi.x - lo.x < 48.0 || hi.y - lo.y < 48.0)
            {
                return;
            }
            int all = 0, shown = 0;
            grass::carvedBlades(glm::vec3{(lo.x + hi.x) * 0.5, (lo.y + hi.y) * 0.5, hi.z}, 0.f, 20.f, all, shown);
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
        grass::carveCheck(chunks, blades, gone, differ);
        Con_Printf("geomodphys: grass with the piece removed -- %d left out (%d before it), %d differ\n",
                   gone,
                   st.grassGone,
                   differ);
        t.check(gone > st.grassGone && differ == 0, name, "the blades on the removed piece left out");
        st.grassBack = static_cast<int>(grass::carvedBackBlades());
        st.frames    = gone - st.grassGone; // (the blades that went with the piece)
        t.check(brushes::undo(), name, "the removal undone (vr_brush_undo)");
    }
    else if (!strcmp(phase, "grassundocheck"))
    {
        int chunks = 0, blades = 0, gone = 0, differ = 0;
        grass::carveCheck(chunks, blades, gone, differ);
        const int back = static_cast<int>(grass::carvedBackBlades()) - st.grassBack;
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
