// vr_cratergrip_test.cpp -- walking out of a blasted hole (slopegrip: vr_geomod_grip, geomodnet::carvedGround; his
// players' words 2026-12-20: "slanted surfaces generated when carving holes in the ground don't have enough friction ...
// the player slips back in the hole as they try to get out"). On a map you host, vr_geomod 1, flat or with the mock:
//   vr_cratergrip_test holes <holes> <grips>   holes dug in open floors (found: the map's own, level, room all round), one
//       after the other, each by its blasts (letters: r a rocket straight down, g a grenade lying there, d a stick of
//       dynamite's blast; a capital the same 40 units aside), from each the player walks out 8 ways from a standstill at
//       the bottom, forward held, 3 seconds at most, with each of vr_geomod_grip's values `grips` (commas; 0: Quake's). A
//       line a way: out or not and when, the most it slid back down, the most its height changed in a frame, the times it
//       turned from up to down, the steepest face stood on. Checked at a grip over 0: at least 7 of the 8
//       ways out of a hole of one blast (the 8th may end in a corner of near-upright faces higher than a step: walls stay
//       walls) and no fewer than with Quake's grip (0 first in `grips`), nothing lost of his health, no landing that sounds, no bouncing.
//   vr_cratergrip_test slopes   the map's own slopes too steep to walk (normals 0.45 to 0.7), made pieces where he stands
//       as a hole beside them would (geomod::promote, nothing cut): he slides off them along the very same way with the
//       grip as with Quake's.
//   vr_cratergrip_test scene <holes> <apart>   (the checklist's scene) the holes dug in the open ground nearest him, `apart`
//       units from each other at least; nothing walked. (`holes <holes> <grips> <apart>` walks out of holes there.)
//   vr_cratergrip_test seams <holes> <apart>   the same scene, checking predicted floor contacts against the server's.
// Each ends on "cratergrip_<phase>: N passed, M failed".

#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_phys.h"
#include "vr_blastcarve.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_tunables_api.hpp"
#include "vr_cratergrip_test.hpp"

namespace qvr::cratergrip
{
namespace
{

constexpr int   ways        = 8;
constexpr int   walkFrames  = 216;   // 3 seconds
constexpr int   slopeFrames = 72;    // 1 second
constexpr float aside       = 40.f;  // a capital letter's blast, from the hole's middle
constexpr float dynamite    = 180.f; // a stick's blast (QC dynamite::carveDamage's)
constexpr float steepest    = 0.45f;

enum class Step
{
    Idle,
    Dig,     // the next blast of the hole
    Carving, // ... until it is carved
    Put,     // the player at the bottom (or on the slope)
    Settle,  // ... until he stands (a slope: at once)
    Walk
};

struct Walk
{
    int   out     = -1;    // the frame he was out (-1: not)
    float top     = -1e9f; // the highest he was
    float slip    = 0.f;   // the most he came down again from it
    float jump    = 0.f;   // the most his height changed in a frame
    int   turns   = 0;     // up, then down again (over half a unit a frame)
    int   rising  = 0;
    float stood   = 1.f; // the steepest face he stood on
    float falling = 0.f; // the fastest he fell
};

struct Test
{
    Step                  step = Step::Idle;
    bool                  slopes{false};
    bool                  checkSeams{false};
    za::Vector<glm::vec3> spots; // floors (holes), or where he stands on a slope
    za::Vector<glm::vec3> uphill;
    char                  holes[128]{};
    za::Vector<float>     grips;
    const char*           hole  = nullptr; // the hole's letters (in holes)
    int                   blast = 0, spot = 0, grip = 0, way = 0, frame = 0, carved = 0;
    float                 reach = 0.f; // the hole's rim from its middle
    float                 lastZ = 0.f;
    Walk                  w;
    int                   outs = 0, outsQuake = 0; // the ways out of this hole; with Quake's grip
    float                 slipMost = 0.f, slipSum = 0.f, outSum = 0.f;
    za::Vector<glm::vec3> path; // a slope's way with the first grip
    testkit::Tally        tally;
};
Test test; // seat-shared: the self-test's (the host's player)

void again(const char* before = "")
{
    Cbuf_InsertText(va("%swait\nvr_cratergrip_test step\n", before));
}

[[nodiscard]] trace_t boxMove(edict_t* pl, const glm::vec3& a, const glm::vec3& b)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z};
    return SV_Move(s, pl->v.mins, pl->v.maxs, e, MOVE_NOMONSTERS, pl);
}

[[nodiscard]] glm::vec3 wayOf(int i)
{
    const float a = static_cast<float>(i) * 45.f * geom::deg;
    return {za::cos(a), za::sin(a), 0.f};
}

// Whether `mid` (on the world's floor) is a place to dig: solid under it, a dry level floor and room for the player 125
// units all 8 ways, `apart` from the spots before.
[[nodiscard]] bool digHere(edict_t* pl, const glm::vec3& mid, float apart)
{
    for (const glm::vec3& o : test.spots)
    {
        if (glm::distance(o, mid) < apart)
        {
            return false;
        }
    }
    for (int d = 8; d <= 72; d += 16)
    {
        vec3_t p{mid.x, mid.y, mid.z - static_cast<float>(d)};
        if (SV_PointContents(p) != CONTENTS_SOLID)
        {
            return false;
        }
    }
    vec3_t over{mid.x, mid.y, mid.z + 4.f};
    if (SV_PointContents(over) != CONTENTS_EMPTY)
    {
        return false; // (a pool's bottom: he would swim, and slime hurts)
    }
    const glm::vec3 at = mid + glm::vec3{0.f, 0.f, 2.f - pl->v.mins[2]};
    for (int k = 0; k < ways; ++k)
    {
        const glm::vec3 to = at + wayOf(k) * 125.f;
        const trace_t   t  = boxMove(pl, at, to);
        const trace_t   f  = boxMove(pl, to, to - glm::vec3{0.f, 0.f, 64.f});
        if (t.startsolid || t.fraction < 1.f || f.fraction >= 1.f || za::fabs(f.endpos[2] - at.z) > 16.f ||
            f.plane.normal[2] < 0.7f)
        {
            return false;
        }
    }
    return true;
}

// Floors to dig: over the world's own level faces, every 64 units.
void findFloors(edict_t* pl)
{
    const qmodel_t* m = sv.worldmodel;
    for (int i = 0; i < m->numsurfaces && test.spots.size() < 16; ++i)
    {
        const msurface_t& s  = m->surfaces[i];
        const float       up = (s.flags & SURF_PLANEBACK) ? -s.plane->normal[2] : s.plane->normal[2];
        if (up < 0.97f || (s.flags & (SURF_DRAWTURB | SURF_DRAWSKY)))
        {
            continue;
        }
        const glm::vec3 lo = geom::vec(s.mins), hi = geom::vec(s.maxs);
        for (float x = lo.x + 8.f; x < hi.x; x += 64.f)
        {
            for (float y = lo.y + 8.f; y < hi.y; y += 64.f)
            {
                const trace_t t = boxMove(pl, {x, y, hi.z + 30.f}, {x, y, lo.z - 4.f});
                if (t.startsolid || t.fraction >= 1.f || t.plane.normal[2] < 0.97f)
                {
                    continue;
                }
                const glm::vec3 mid{x, y, t.endpos[2] + pl->v.mins[2]};
                if (digHere(pl, mid, 280.f))
                {
                    test.spots.pushBack(mid);
                }
            }
        }
    }
}

// The map's own slopes between steepest and Quake's 0.7, where the player's box stands on their face.
void findSlopes(edict_t* pl)
{
    const qmodel_t* m = sv.worldmodel;
    for (int i = 0; i < m->numsurfaces && test.spots.size() < 12; ++i)
    {
        const msurface_t& s    = m->surfaces[i];
        const float       side = (s.flags & SURF_PLANEBACK) ? -1.f : 1.f;
        const glm::vec3   n    = geom::vec(s.plane->normal) * side;
        if (n.z < steepest || n.z > 0.69f || (s.flags & (SURF_DRAWTURB | SURF_DRAWSKY)))
        {
            continue;
        }
        glm::vec3 mid{0.f};
        for (int e = 0; e < s.numedges; ++e)
        {
            const int   se = m->surfedges[s.firstedge + e];
            const auto& v  = m->vertexes[se >= 0 ? m->edges[se].v[0] : m->edges[-se].v[1]];
            mid += geom::vec(v.position);
        }
        mid /= static_cast<float>(za::max(static_cast<int>(s.numedges), 1));
        const trace_t t = boxMove(pl, mid + glm::vec3{0.f, 0.f, 80.f}, mid);
        if (t.startsolid || t.fraction >= 1.f || za::fabs(t.plane.normal[2] - n.z) > 0.001f)
        {
            continue;
        }
        const glm::vec3 at  = geom::vec(t.endpos);
        bool            far = true;
        for (const glm::vec3& o : test.spots)
        {
            far = far && glm::distance(o, at) > 64.f;
        }
        if (far)
        {
            test.spots.pushBack(at);
            test.uphill.pushBack(glm::normalize(glm::vec3{-n.x, -n.y, 0.f}));
        }
    }
}

// The open ground nearest him (digHere), up to 8 places `apart` units from each other at least, 150 from him: the scene's.
void spotsNear(edict_t* pl, float apart)
{
    const glm::vec3 from = geom::vec(pl->v.origin);
    for (int ring = 3; ring <= 20 && test.spots.size() < 8; ++ring) // (rings of 50 units)
    {
        for (int k = 0; k < 24 && test.spots.size() < 8; ++k)
        {
            const float turn = (pl->v.angles[1] + static_cast<float>(k) * 15.f) * geom::deg;
            const glm::vec3 at = from + glm::vec3{za::cos(turn), za::sin(turn), 0.f} * (50.f * static_cast<float>(ring));
            const trace_t t = boxMove(pl, at, at - glm::vec3{0.f, 0.f, 80.f});
            if (t.startsolid || t.fraction >= 1.f || t.plane.normal[2] < 0.97f)
            {
                continue;
            }
            const glm::vec3 mid = geom::vec(t.endpos) + glm::vec3{0.f, 0.f, pl->v.mins[2]};
            if (digHere(pl, mid, apart))
            {
                test.spots.pushBack(mid);
                Con_Printf("cratergrip: hole at %.1f %.1f %.1f\n", mid.x, mid.y, mid.z);
            }
        }
    }
}

// The hole's next blast: where it goes off (the hole as dug so far), by the game's own rocket or grenade.
[[nodiscard]] bool blastNext(edict_t* pl)
{
    const char      c     = test.hole[test.blast];
    const bool      off   = c >= 'A' && c <= 'Z';
    const glm::vec3 floor = test.spots[static_cast<za::SizeT>(test.spot)];
    const glm::vec3 at    = floor + (off ? wayOf(test.blast * 3) * aside : glm::vec3{0.f});
    vec3_t          a{at.x, at.y, at.z + 48.f}, b{at.x, at.y, at.z - 400.f};
    const trace_t   t = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, pl);
    test.carved       = blastcarve::stats().carved;
    pl->v.flags       = static_cast<float>(static_cast<int>(pl->v.flags) | FL_GODMODE);
    if (c == 'r' || c == 'R')
    {
        edict_t* e = geomodx::fireMissile(pl, "W_FireRocket");
        if (!e)
        {
            return false;
        }
        e->v.velocity[0] = e->v.velocity[1] = 0.f;
        e->v.velocity[2]                    = -1000.f;
        VectorCopy(a, e->v.origin);
        SV_LinkEdict(e, false);
        return true;
    }
    if (c == 'g' || c == 'G')
    {
        edict_t* e = geomodx::fireMissile(pl, "W_FireGrenade");
        if (!e)
        {
            return false;
        }
        VectorCopy(vec3_origin, e->v.velocity);
        VectorCopy(t.endpos, e->v.origin);
        e->v.origin[2] += 4.f;
        e->v.nextthink = static_cast<float>(qcvm->time) + 0.05f;
        SV_LinkEdict(e, false);
        return true;
    }
    blastcarve::Source from;
    from.kind      = blastcarve::Kind::Grenade;
    from.hasOrigin = true;
    from.origin    = geom::vec(t.endpos) + glm::vec3{0.f, 0.f, 3.f};
    return blastcarve::blast(pl, dynamite, qcvm->edicts, from) == blastcarve::Outcome::Queued;
}

void finish(const char* phase)
{
    test.tally.verdict(va("cratergrip_%s", phase));
    test.step = Step::Idle;
    if (!test.grips.empty())
    {
        tunableSet(tunableIndex("vr_geomod_grip"), va("%g", static_cast<double>(test.grips.back())));
    }
}

void setGrip()
{
    tunableSet(tunableIndex("vr_geomod_grip"),
               va("%g", static_cast<double>(test.grips[static_cast<za::SizeT>(test.grip)])));
}

void put(edict_t* pl)
{
    const glm::vec3 s   = test.spots[static_cast<za::SizeT>(test.spot)];
    glm::vec3       at  = s;
    float           yaw = static_cast<float>(test.way) * 45.f;
    if (test.slopes)
    {
        yaw = geom::yawOf(test.uphill[static_cast<za::SizeT>(test.spot)]);
    }
    else
    {
        at = geom::vec(boxMove(pl, s + glm::vec3{0.f, 0.f, 28.f}, s - glm::vec3{0.f, 0.f, 400.f}).endpos);
    }
    pl->v.flags  = static_cast<float>((static_cast<int>(pl->v.flags) & ~FL_GODMODE) | FL_NOTARGET);
    pl->v.health = 100.f;
    test.w       = Walk{};
    test.frame   = 0;
    test.step    = Step::Settle;
    again(va("-forward\nsetpos %.3f %.3f %.3f 0 %.1f 0\nnoclip\n%s", at.x, at.y, at.z, yaw, test.slopes ? "+forward\n" : ""));
}

void nextHole()
{
    test.hole += strcspn(test.hole, ",");
    test.hole += *test.hole ? 1 : 0;
    ++test.spot;
    test.blast     = 0;
    test.reach     = 0.f;
    test.outsQuake = 0;
    test.step      = Step::Dig;
}

void holeDone()
{
    const float grip = test.grips[static_cast<za::SizeT>(test.grip)];
    const int   len  = static_cast<int>(strcspn(test.hole, ","));
    Con_Printf(
        "cratergrip: HOLE %.*s at %.0f %.0f %.0f radius %.0f grip %.2f: out %d of %d, mean %.2f s, slid back %.1f at most, "
        "%.1f mean\n",
        len,
        test.hole,
        test.spots[static_cast<za::SizeT>(test.spot)].x,
        test.spots[static_cast<za::SizeT>(test.spot)].y,
        test.spots[static_cast<za::SizeT>(test.spot)].z,
        test.reach,
        grip,
        test.outs,
        ways,
        test.outs ? test.outSum / static_cast<float>(test.outs) : 0.f,
        test.slipMost,
        test.slipSum / static_cast<float>(ways));
    if (grip > 0.f && len == 1)
    {
        test.tally.check(test.outs >= ways - 1 && test.outs >= test.outsQuake,
                         "cratergrip",
                         va("out of hole %.1s %d ways of %d (Quake's grip: %d)", test.hole, test.outs, ways, test.outsQuake));
    }
    if (grip <= 0.f)
    {
        test.outsQuake = test.outs;
    }
    test.outs     = 0;
    test.slipMost = test.slipSum = test.outSum = 0.f;
}

// A way walked: its line, its checks; the next way, grip, hole or the end.
void wayDone(edict_t* pl)
{
    const Walk& w    = test.w;
    const float grip = test.grips[static_cast<za::SizeT>(test.grip)];
    const float secs = static_cast<float>(w.out) / 72.f;
    Con_Printf(
        "cratergrip: way %d grip %.2f: %s %.2f s, slid back %.1f, most in a frame %.2f, turns %d, stood on %.2f, fell %.0f, "
        "health %.0f\n",
        test.way * 45,
        grip,
        w.out >= 0 ? "out" : "NOT OUT",
        w.out >= 0 ? secs : 3.f,
        w.slip,
        w.jump,
        w.turns,
        w.stood,
        w.falling,
        pl->v.health);
    test.outs += w.out >= 0 ? 1 : 0;
    test.outSum += w.out >= 0 ? secs : 0.f;
    test.slipMost = za::max(test.slipMost, w.slip);
    test.slipSum += w.slip;
    if (grip > 0.f)
    {
        test.tally.check(pl->v.health >= 100.f && w.falling > -300.f, "cratergrip", "not hurt, no landing heard on the way");
        test.tally.check(w.jump <= 18.6f, "cratergrip", va("a step at most in a frame (way %d: %.1f)", test.way * 45, w.jump));
        test.tally.check(w.turns <= 2, "cratergrip", va("no bouncing (way %d: %d turns)", test.way * 45, w.turns));
    }
    test.step = Step::Put;
    if (++test.way < ways)
    {
        return;
    }
    holeDone();
    test.way = 0;
    if (++test.grip < static_cast<int>(test.grips.size()))
    {
        setGrip();
        return;
    }
    test.grip = 0;
    setGrip();
    nextHole();
}

void slopeDone()
{
    test.step = Step::Put;
    if (++test.grip < static_cast<int>(test.grips.size()))
    {
        setGrip();
        return;
    }
    test.grip = 0;
    setGrip();
    test.path.clear();
    if (++test.spot >= static_cast<int>(test.spots.size()))
    {
        Cbuf_InsertText("-forward\n");
        finish("slopes");
    }
}

void walkFrame(edict_t* pl)
{
    const glm::vec3 at = geom::vec(pl->v.origin);
    if (test.slopes)
    {
        if (test.grip == 0)
        {
            test.path.pushBack(at);
        }
        else if (test.frame < static_cast<int>(test.path.size()))
        {
            test.w.slip = za::max(test.w.slip, glm::distance(at, test.path[static_cast<za::SizeT>(test.frame)]));
        }
        if (++test.frame < slopeFrames)
        {
            return;
        }
        const glm::vec3 from = test.spots[static_cast<za::SizeT>(test.spot)];
        Con_Printf("cratergrip: slope %.0f %.0f %.0f grip %.2f: after a second %.1f along, %.1f up; off Quake's way %.4f at most\n",
                   from.x,
                   from.y,
                   from.z,
                   test.grips[static_cast<za::SizeT>(test.grip)],
                   glm::length(glm::vec2{at - from}),
                   at.z - from.z,
                   test.w.slip);
        if (test.grip > 0)
        {
            test.tally.check(test.w.slip < 0.01f,
                             "cratergrip",
                             test.grips[static_cast<za::SizeT>(test.grip)] > 0.f
                                 ? "the map's own slope as Quake's, with a hole's pieces there"
                                 : "(control) Quake's grip twice: the same way");
        }
        slopeDone();
        return;
    }
    Walk&       w  = test.w;
    const float dz = test.frame > 0 ? at.z - test.lastZ : 0.f;
    test.lastZ     = at.z;
    const float in = za::min(at.z, test.spots[static_cast<za::SizeT>(test.spot)].z - pl->v.mins[2]);
    w.top     = za::max(w.top, in); // (over the floor he is out: a run up a slope throws him off its rim, as a ramp)
    w.slip    = za::max(w.slip, w.top - in);
    w.jump    = za::max(w.jump, za::fabs(dz));
    w.falling = za::min(w.falling, pl->v.velocity[2]);
    if (za::fabs(dz) > 0.5f)
    {
        w.turns += w.rising > 0 && dz < 0.f ? 1 : 0;
        w.rising = dz > 0.f ? 1 : -1;
    }
    if (static_cast<int>(pl->v.flags) & FL_ONGROUND)
    {
        const trace_t t = boxMove(pl, at, at - glm::vec3{0.f, 0.f, 2.f});
        if (t.fraction < 1.f && t.plane.normal[2] > 0.f)
        {
            w.stood = za::min(w.stood, t.plane.normal[2]);
        }
    }
    const glm::vec2 from{test.spots[static_cast<za::SizeT>(test.spot)]};
    if (w.out < 0 && glm::distance(glm::vec2{at}, from) > test.reach + 20.f)
    {
        w.out = test.frame;
    }
    if (test.frame == walkFrames - 2 && w.out < 0 && test.grips[static_cast<za::SizeT>(test.grip)] > 0.f)
    {
        Con_Printf("cratergrip: stuck %.1f under the floor, %.1f from the middle, velocity %.0f %.0f %.0f\n",
                   test.spots[static_cast<za::SizeT>(test.spot)].z - pl->v.mins[2] - at.z,
                   glm::distance(glm::vec2{at}, from),
                   pl->v.velocity[0],
                   pl->v.velocity[1],
                   pl->v.velocity[2]);
        Cvar_Set("vr_debug_walkmove", "1");
    }
    if (++test.frame >= walkFrames || w.out >= 0)
    {
        Cvar_Set("vr_debug_walkmove", "0");
        wayDone(pl);
    }
}

// At the join between two slopes both can be at fraction zero, within
// Quake's 1/32 stop distance. A predicted step and an authoritative one
// must choose the same floor even if the slopes belong to different cells.
void seams(edict_t* pl)
{
    vec3_t mins, maxs;
    if (!VR_HullMoveBox(pl, pl->v.mins, pl->v.maxs, mins, maxs))
    {
        VectorCopy(pl->v.mins, mins);
        VectorCopy(pl->v.maxs, maxs);
    }
    int checked = 0, mismatches = 0;
    for (int i = 0; i < test.spot; ++i)
    {
        const glm::vec3 mid = test.spots[static_cast<za::SizeT>(i)];
        for (int x = -16; x <= 16; ++x)
        {
            for (int y = -16; y <= 16; ++y)
            {
                const glm::vec3 p = mid + glm::vec3{0.25f * static_cast<float>(x), 0.25f * static_cast<float>(y), 0.f};
                const trace_t   drop = boxMove(pl, p + glm::vec3{0.f, 0.f, 28.f}, p - glm::vec3{0.f, 0.f, 128.f});
                if (drop.startsolid || drop.fraction >= 1.f)
                    continue;
                const glm::vec3 at     = geom::vec(drop.endpos) - glm::vec3{0.f, 0.f, 0.02f};
                const glm::vec3 to     = at - glm::vec3{0.f, 0.f, 2.f};
                const trace_t   server = boxMove(pl, at, to);
                if (server.fraction != 0.f || server.startsolid)
                    continue;
                ++checked;
                trace_t predicted{};
                if (!geomodnet::worldTrace(&at.x, mins, maxs, &to.x, predicted) || predicted.startsolid ||
                    predicted.fraction != 0.f || geom::vec(server.plane.normal) != geom::vec(predicted.plane.normal))
                    ++mismatches;
            }
        }
    }
    test.tally.check(checked > 0 && mismatches == 0,
                     "cratergrip",
                     va("matching ground normals (%d differences in %d steps)", mismatches, checked));
}

void step(edict_t* pl)
{
    switch (test.step)
    {
        case Step::Idle:
            return;
        case Step::Dig:
            if (!test.hole[0] || test.spot >= static_cast<int>(test.spots.size()))
            {
                test.tally.check(!test.hole[0], "cratergrip", "a floor for every hole");
                Cbuf_InsertText("-forward\n");
                if (test.checkSeams)
                    seams(pl);
                finish(test.checkSeams ? "seams" : test.grips.empty() ? "scene" : "holes");
                return;
            }
            if (!blastNext(pl))
            {
                test.tally.check(false, "cratergrip", va("blast %c went off", test.hole[test.blast]));
                finish("holes");
                return;
            }
            test.frame = 0;
            test.step  = Step::Carving;
            break;
        case Step::Carving:
            if (blastcarve::stats().carved == test.carved || blastcarve::pending() > 0)
            {
                if (++test.frame > 600)
                {
                    test.tally.check(false, "cratergrip", va("blast %c carved", test.hole[test.blast]));
                    finish("holes");
                    return;
                }
                break;
            }
            test.reach = za::max(test.reach,
                                 static_cast<float>(blastcarve::stats().lastRadius) +
                                     (test.hole[test.blast] < 'a' ? aside : 0.f));
            ++test.blast;
            test.step = test.hole[test.blast] && test.hole[test.blast] != ',' ? Step::Dig : Step::Put;
            if (test.step == Step::Put && test.grips.empty()) // (scene)
            {
                nextHole();
            }
            break;
        case Step::Put:
            put(pl);
            return;
        case Step::Settle:
            // (a slope: from the first frame he is out of noclip; a hole: standing still, or sliding about for a second)
            if (static_cast<int>(pl->v.movetype) != MOVETYPE_WALK)
            {
                break;
            }
            if (test.slopes && ++test.frame < 30)
            {
                // (held at rest where he starts: each pass from the very same state, no speed left of the one before)
                pl->v.flags = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
                for (int k = 0; k < 3; ++k)
                {
                    pl->v.velocity[k] = 0.f;
                    pl->v.origin[k]   = test.spots[static_cast<za::SizeT>(test.spot)][k];
                }
                SV_LinkEdict(pl, false);
                break;
            }
            if (!test.slopes && (++test.frame < 72 && (test.frame < 12 || glm::length(geom::vec(pl->v.velocity)) > 1.f)))
            {
                break;
            }
            test.frame = 0;
            test.step  = Step::Walk;
            if (test.slopes)
            {
                walkFrame(pl);
                break;
            }
            again("+forward\n");
            return;
        case Step::Walk:
            walkFrame(pl);
            break;
    }
    if (test.step != Step::Idle)
    {
        again();
    }
}

QVR_DEBUG_CMD void test_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    edict_t*    pl    = sv.active ? progs::placementPlayer(Cmd_LocalSeat()) : nullptr;
    if (!pl)
    {
        Con_Printf("vr_cratergrip_test holes <holes> <grips> [<forward> <apart>] | slopes: a game you host, vr_geomod 1\n");
        testkit::verdict(va("cratergrip_%s", phase), 0, 1);
        test.step = Step::Idle;
        return;
    }
    const progs::ServerVm vm;
    if (!strcmp(phase, "step"))
    {
        step(pl);
        return;
    }
    test        = Test{};
    test.slopes = !strcmp(phase, "slopes");
    if (test.slopes)
    {
        test.grips.pushBack(0.f);
        test.grips.pushBack(0.f); // (the control: Quake's grip again, the very same way)
        test.grips.pushBack(steepest);
        findSlopes(pl);
        for (const glm::vec3& s : test.spots)
        {
            geomod::PromoteStats st;
            const glm::dvec3     mid{s};
            test.tally.check(geomod::promote(mid - glm::dvec3{96.0, 96.0, 96.0}, mid + glm::dvec3{96.0, 96.0, 64.0}, st),
                             "cratergrip",
                             "the slope's brushes made pieces");
        }
        test.tally.check(!test.spots.empty(), "cratergrip", "a slope of the map's steeper than 0.7");
        Con_Printf("cratergrip: %d slopes on %s\n", static_cast<int>(test.spots.size()), sv.name);
        if (test.spots.empty())
        {
            finish("slopes");
            return;
        }
        test.step = Step::Put;
    }
    else if (!strcmp(phase, "holes") && Cmd_Argc() > 3)
    {
        q_strlcpy(test.holes, Cmd_Argv(2), sizeof(test.holes));
        test.hole = test.holes;
        for (const char* g = Cmd_Argv(3); *g; g += strcspn(g, ","), g += *g ? 1 : 0)
        {
            test.grips.pushBack(static_cast<float>(atof(g)));
        }
        if (Cmd_Argc() > 4)
        {
            spotsNear(pl, static_cast<float>(atof(Cmd_Argv(4))));
        }
        else
        {
            findFloors(pl);
        }
        Con_Printf("cratergrip: %d floors on %s\n", static_cast<int>(test.spots.size()), sv.name);
        test.step = Step::Dig;
    }
    else if ((!strcmp(phase, "scene") || !strcmp(phase, "seams")) && Cmd_Argc() > 3)
    {
        test.checkSeams = !strcmp(phase, "seams");
        q_strlcpy(test.holes, Cmd_Argv(2), sizeof(test.holes));
        test.hole = test.holes;
        spotsNear(pl, static_cast<float>(atof(Cmd_Argv(3))));
        test.step = Step::Dig;
        again();
        return;
    }
    else
    {
        Con_Printf("vr_cratergrip_test holes <holes> <grips> [<apart>] | slopes | scene/seams <holes> <apart>\n");
        return;
    }
    setGrip();
    again("cl_alwaysrun 1\n");
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_cratergrip_test", test_f);
}

} // namespace qvr::cratergrip
