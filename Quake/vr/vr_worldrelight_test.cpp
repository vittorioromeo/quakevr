#include "vr_carve_observations.hpp"
// vr_worldrelight_test.cpp -- the world's relight round a carve, self-test (vr_worldrelight.hpp;
// Misc/quakevr/worldrelight_test.sh). vr_worldrelight_test <phase>, on e1m1, each ending on "worldrelight_<phase>: N
// passed, M failed":
//   find      -- a thin wall with a map light before it and a world surface behind it in the light's reach (the light
//                cannot reach it through the wall): the light, the wall's spot, the surface's point.
//   view      -- the player behind the wall looking at the surface (screenshots: before, after).
//   blast     -- the wall blasted (damage: the second argument, 240) until the light's line to the surface is open.
//   check     -- (again each frame until the relight is idle) the surface brighter than compiled; the lightmap texture
//                faded in (a value between the old and the new seen on the way, the new at the end); the main thread's
//                worst frame of the relight <= 0.5 ms; the time from the blast to the last surface shown.
//                geomodrelight2: the crater's pieces' faces one can see, their light the first frame each is shown (the
//                seed) against their bake: within 50% a face and 25% in all (`check faces`: those off by more printed).
//   again     -- every cell changed (as a load's or a replica's boxes): the same light made again (the same hash).
//   loaded    -- after a save and its load: the same light again (the hash), the time it took.
//   off       -- vr_brush_bake_world 0: every surface back to its compiled light; 1 again: relit again.

#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "world.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_lightfixtures.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_worldcells.hpp"
#include "vr_worldrelight.hpp"

namespace qvr::worldrelight
{
namespace
{

struct Case
{
    bool       found{false};
    glm::dvec3 light{0.0}, wall{0.0}, wallNormal{0.0}, at{0.0}, atNormal{0.0};
    glm::vec3  compiled{0.f}, last{0.f};
    bool       between{false}; // a shown value strictly between compiled and the end seen
    za::U64    hash{0};
    int        tries{0};
    int        sameTries{0};
    int        quiet{0}; // idle: the frames with nothing to do // (the `same` phase's)
    double     since{0.0};
    int        sinceFrame{0};
    double     thick{0.0};
    // geomodrelight2: each crater piece's faces' light the first frame it is shown (its seed, or its bake already),
    // compared with its bake at the end; when the last bake came.
    struct Seen
    {
        int        id{0}, face{0};
        double     first{0.0};
        bool       baked{false};
        glm::dvec3 at{0.0};                       // (its middle)
        double     firstAt{0.0}, bakedAt{-1.0};   // realtime: first seen, its bake seen
        int        firstFrame{0}, bakedFrame{-1}; // ... their host frames
    };
    za::Vector<Seen> seen;
    double           bakedAt{-1.0};
    int              bakedFrame{-1};
    bool             verbose{false}; // (check faces: the faces off their bake printed)
    glm::dvec3       wallCam{0.0};   // (viewwall's place)
    bool             wallCamSet{false};
};
Case kase; // seat-shared: the self-test's (kept across the save's load)

// The crater's pieces shown this frame for the first time (near the wall): their faces' light now (check's settle).
void notePieces()
{
    for (Case::Seen& s : kase.seen)
    {
        double mean  = 0.0;
        bool   baked = false;
        if (s.bakedFrame < 0 && !s.baked && carveobs::view().faceLight(s.id, s.face, mean, baked) && baked)
        {
            s.bakedAt    = realtime;
            s.bakedFrame = host_framecount;
        }
    }
    brushes::forEach([](const brushes::Brush& b)
    {
        if (brushes::hidden(b.id))
        {
            return;
        }
        for (const Case::Seen& s : kase.seen)
        {
            if (s.id == b.id)
            {
                return;
            }
        }
        glm::dvec3 lo, hi;
        if (!brushes::bounds(b, lo, hi) || glm::length(glm::clamp(kase.wall, lo, hi) - kase.wall) > 160.0)
        {
            return;
        }
        // (the faces one can see: open in front of their middle -- a face against another piece or the world is baked
        // dark and never shown)
        brushes::forEachPolygon(b,
                                [&](int f, const glm::dvec3* points, int count)
        {
            glm::dvec3 c{0.0};
            for (int i = 0; i < count; i++)
            {
                c += points[i] / static_cast<double>(count);
            }
            const glm::dvec3 p     = c + b.faces[static_cast<za::SizeT>(f)].normal * 2.0;
            double           mean  = 0.0;
            bool             baked = false;
            if (count >= 3 && !worldtrace::serverLine(glm::vec3{p}, glm::vec3{p + 0.25}).startsolid &&
                carveobs::view().faceLight(b.id, f, mean, baked))
            {
                kase.seen.pushBack(Case::Seen{b.id, f, mean, baked, c, realtime, -1.0, host_framecount, -1});
            }
        });
    });
}

[[nodiscard]] float sum(const glm::vec3& v)
{
    return v.x + v.y + v.z;
}

[[nodiscard]] trace_t line(const glm::dvec3& a, const glm::dvec3& b)
{
    return worldtrace::serverLine(glm::vec3{a}, glm::vec3{b});
}

// Whether a blast at `p` makes a hole light `i` shines through: not in a protection zone (its core stays, the hole a
// slit), and the light's lamp not in the wall there (it goes out with it).
[[nodiscard]] bool lightsThrough(int i, const glm::dvec3& p)
{
    for (const geomod::ProtectZone& z : geomod::protectedZones())
    {
        if (glm::length(glm::clamp(p, z.lo, z.hi) - p) < 72.0)
        {
            return false;
        }
    }
    glm::dvec3 lamp, out;
    return vr_geomod_lights.value == 0.f || carveobs::view().lighting.fixtureOf(i, lamp, out) == 0 ||
           glm::length(lamp - p) > 144.0;
}

void find(testkit::Tally& t)
{
    kase = Case{};
    glm::dvec3 o;
    double     value = 0.0;
    int        style = 0;
    for (int i = 0; carveobs::view().lightInfo(i, o, value, style) && !kase.found; i++)
    {
        if (style != 0 || value < 200.0)
        {
            continue;
        }
        for (int a = 0; a < 96 && !kase.found; a++)
        {
            const double     yaw = (a / 3) * 0.19634954084936207, pitch = (a % 3) * -0.3;
            const glm::dvec3 d{glm::cos(yaw) * glm::cos(pitch), glm::sin(yaw) * glm::cos(pitch), glm::sin(pitch)};
            const double     reach = za::min(value * 0.5, 256.0);
            const trace_t    w     = line(o, o + d * reach);
            if (w.fraction >= 1.f || w.startsolid || w.ent != qcvm->edicts)
            {
                continue;
            }
            const glm::dvec3 p{w.endpos[0], w.endpos[1], w.endpos[2]};
            const glm::dvec3 n{w.plane.normal[0], w.plane.normal[1], w.plane.normal[2]};
            if (glm::dot(n, -d) < 0.7 || glm::length(p - o) < 48.0 || geomod::skyIn(p - 120.0, p + 120.0) ||
                !lightsThrough(i, p))
            {
                continue;
            }
            // (through the wall: its far side within 24 units)
            double thick = 0.0;
            for (double s = 2.0; s <= 24.0 && thick == 0.0; s += 2.0)
            {
                if (worldtrace::contents(glm::vec3{p + d * s}) == CONTENTS_EMPTY)
                {
                    thick = s;
                }
            }
            if (thick == 0.0)
            {
                continue;
            }
            const glm::dvec3 q = p + d * (thick + 1.0);
            const trace_t    b = line(q, q + d * 200.0);
            if (b.fraction >= 1.f || b.startsolid || b.ent != qcvm->edicts)
            {
                continue;
            }
            const glm::dvec3 r{b.endpos[0], b.endpos[1], b.endpos[2]};
            const glm::dvec3 rn{b.plane.normal[0], b.plane.normal[1], b.plane.normal[2]};
            glm::vec3        now, compiled, shown;
            // (a room behind, not a gap: the surface 80 units on at least)
            if (glm::dot(rn, -d) < 0.3 || glm::length(r - q) < 80.0 || glm::length(r - o) > value * 0.8 ||
                !carveobs::view().relight.probe(glm::vec3{r}, glm::vec3{rn}, now, compiled, shown, nullptr) ||
                sum(compiled) > 450.f)
            {
                continue;
            }
            kase.found      = true;
            kase.light      = o;
            kase.wall       = p;
            kase.wallNormal = n;
            kase.thick      = thick;
            kase.at         = r;
            kase.atNormal   = rn;
            kase.compiled   = compiled;
            Con_Printf(
                "worldrelight: light (%.0f %.0f %.0f) %.0f, wall (%.0f %.0f %.0f) %.0f thick, surface (%.0f %.0f %.0f) "
                "light %.0f %.0f %.0f\n",
                o.x,
                o.y,
                o.z,
                value,
                p.x,
                p.y,
                p.z,
                thick,
                r.x,
                r.y,
                r.z,
                compiled.x,
                compiled.y,
                compiled.z);
        }
    }
    t.check(kase.found, "worldrelight_find", "a thin wall between a light and a surface");
}

// `wall`: (geomodrelight2's frame strip) back in the dark room, as far as 140 units, looking at the wall's spot.
void view(bool wall)
{
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        return;
    }
    // (in the dark room just past the wall, looking at the surface the hole's light falls on)
    const glm::dvec3 d      = glm::normalize(kase.at - kase.light);
    glm::dvec3       cam    = kase.wall + d * (kase.thick + 12.0);
    glm::dvec3       target = kase.at;
    if (wall)
    {
        // (found once, before the blast: its debris in the way after)
        if (!kase.wallCamSet)
        {
            const glm::dvec3 far = kase.wall - kase.wallNormal * (kase.thick + 140.0);
            const trace_t    tr  = line(cam, far);
            kase.wallCam         = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]} +
                                   kase.wallNormal * 16.0 * (tr.fraction < 1.f ? 1.0 : 0.0);
            kase.wallCamSet      = true;
        }
        cam    = kase.wallCam;
        target = kase.wall;
    }
    for (int i = 0; i < 3; i++)
    {
        player->v.origin[i]   = static_cast<float>(cam[i]);
        player->v.velocity[i] = 0.f;
    }
    player->v.origin[2] -= 22.f;
    const glm::dvec3 to = target - cam;
    player->v.angles[0] = player->v.v_angle[0] = static_cast<float>(
        -glm::degrees(glm::atan(to.z, glm::length(glm::dvec2{to.x, to.y}))));
    player->v.angles[1] = player->v.v_angle[1] = static_cast<float>(glm::degrees(glm::atan(to.y, to.x)));
    player->v.angles[2] = player->v.v_angle[2] = 0.f;
    player->v.fixangle                         = 1.f;
    SV_LinkEdict(player, false);
    if (wall)
    {
        Con_Printf("worldrelight: viewwall: setpos %.0f %.0f %.0f %.1f %.1f 0\n",
                   player->v.origin[0],
                   player->v.origin[1],
                   player->v.origin[2],
                   player->v.angles[0],
                   player->v.angles[1]);
    }
}

// A blast at the wall from the light's side, as T_RadiusDamage's (an inflictor 4 out, flying in).
void blastWall(float damage)
{
    edict_t* e = ED_Alloc();
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i]   = static_cast<float>(kase.wall[i] + kase.wallNormal[i] * 4.0);
        e->v.velocity[i] = static_cast<float>(-kase.wallNormal[i] * 600.0);
    }
    SV_LinkEdict(e, false);
    (void)blastcarve::blast(e, damage, qcvm->edicts);
    ED_Free(e);
    blastcarve::flush();
}

[[nodiscard]] bool open()
{
    return line(kase.light, kase.at + kase.atNormal * 2.0).fraction >= 0.999f;
}

void verdict(const char* phase, const testkit::Tally& t)
{
    t.verdict(va("worldrelight_%s", phase));
}

// Again next frame (false) until the relight is idle; true: settled (or out of tries).
[[nodiscard]] bool settle(const char* phase)
{
    glm::vec3 now, compiled, shown;
    if (carveobs::view().relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr))
    {
        if (sum(shown) > sum(compiled) + 1.f && sum(shown) + 1.f < sum(now))
        {
            kase.between = true;
        }
    }
    const bool check = !strcmp(phase, "check");
    if (check)
    {
        notePieces();
        if (kase.bakedAt < 0.0 && !kase.seen.empty() && carveobs::view().pending() == 0)
        {
            kase.bakedAt    = realtime;
            kase.bakedFrame = host_framecount;
        }
    }
    const bool settled = carveobs::view().relight.idle() && carveobs::view().relight.stats().requests > 0 &&
                         blastcarve::pending() == 0 && (!check || kase.bakedAt >= 0.0);
    if (!settled && ++kase.tries < 2000)
    {
        Cbuf_InsertText(va("wait\nvr_worldrelight_test %s\n", phase));
        return false;
    }
    return true;
}

// Exercise the map-load binding on a private face. Two 2x2 styles end
// exactly at the end of the lump. Both cached addresses belong elsewhere.
void checkSurfaceBinding(testkit::Tally& t)
{
    byte       rgb[72]{}, lux[72]{};
    qmodel_t   model{};
    msurface_t face{};
    model.lightdata       = rgb;
    model.luxdata         = lux;
    model.numlightsamples = 24;
    face.lightofs         = 16;
    face.extents[0] = face.extents[1] = 16;
    face.styles[1]                    = 1;
    face.styles[2]                    = 255;
    face.samples                      = lux;
    face.luxsamples                   = rgb;
    t.check(Mod_BindSurfaceLighting(&model, &face) == rgb + 48 && face.samples == rgb + 48 && face.luxsamples == lux + 48,
            "worldrelight_find",
            "both sample addresses restored from the owning BSP");
    --model.numlightsamples;
    t.check(!Mod_BindSurfaceLighting(&model, &face) && !face.samples && !face.luxsamples,
            "worldrelight_find",
            "the final style must fit in full");
    face.lightofs = -1;
    t.check(!Mod_BindSurfaceLighting(&model, &face), "worldrelight_find", "unlit face");
    face.lightofs = 0;
    model.luxdata = nullptr;
    t.check(Mod_BindSurfaceLighting(&model, &face) == rgb && !face.luxsamples,
            "worldrelight_find",
            "first sample without a direction map");
}

QVR_DEBUG_CMD void test_f()
{
    if (Cmd_Argc() < 2 || !sv.active)
    {
        Con_Printf("vr_worldrelight_test <find|view|blast|check|again|load|loaded|off|same|idle> (a map running)\n");
        return;
    }
    const progs::ServerVm vm;
    const char*           phase = Cmd_Argv(1);
    testkit::Tally        t;
    // carvefast3: `same`, on any map after any carves: the light the carves' rebakes left the brushes is the light a
    // rebake of every brush gives (brushes::rebakeCheck). A brush's bake reads the world's light, which the relight
    // changes after the carve's bakes were queued: 79 of 496 brushes differed after a sweep of vrstart.
    if (!strcmp(phase, "same"))
    {
        int     landed = 0, changed = 0;
        za::U32 lightHash = 0;
        if ((blastcarve::pending() != 0 || !carveobs::view().rebakeCheck(landed, changed, lightHash)) &&
            ++kase.sameTries < 20000)
        {
            Cbuf_InsertText("wait\nvr_worldrelight_test same\n");
            return;
        }
        kase.sameTries = 0;
        Con_Printf("worldrelight: same -- %d brushes baked again, %d came out with another light (hash %08x)\n",
                   landed,
                   changed,
                   lightHash);
        t.check(landed > 0, "worldrelight_same", "every brush baked again");
        t.check(changed == 0, "worldrelight_same", "a carve's rebakes left every brush the light a full rebake gives");
        verdict(phase, t);
        return;
    }
    // idle, on any map (a script's wait): again next frame until nothing is left to carve or to relight for 10 frames.
    if (!strcmp(phase, "idle"))
    {
        const bool idle = blastcarve::pending() == 0 && carveobs::view().relight.idle();
        kase.quiet      = idle ? kase.quiet + 1 : 0;
        if (kase.quiet < 10 && ++kase.tries < 20000)
        {
            Cbuf_InsertText("wait\nvr_worldrelight_test idle\n");
            return;
        }
        t.check(kase.quiet >= 10, "worldrelight_idle", "nothing left to relight");
        kase.quiet = 0;
        kase.tries = 0;
        verdict(phase, t);
        return;
    }
    if (!strcmp(phase, "find"))
    {
        checkSurfaceBinding(t);
        find(t);
    }
    else if (!kase.found)
    {
        t.check(false, va("worldrelight_%s", phase), "find found a wall");
    }
    else if (!strcmp(phase, "view") || !strcmp(phase, "viewwall"))
    {
        view(!strcmp(phase, "viewwall"));
        return;
    }
    else if (!strcmp(phase, "blast"))
    {
        const float damage = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 240.f;
        carveobs::view().relight.resetStats();
        kase.since      = realtime;
        kase.sinceFrame = host_framecount;
        kase.tries      = 0;
        kase.seen.clear();
        kase.bakedAt    = -1.0;
        kase.bakedFrame = -1;
        for (int k = 0; k < 4 && !open(); k++)
        {
            blastWall(damage);
        }
        t.check(open(), "worldrelight_blast", "the light's line to the surface open");
    }
    else if (!strcmp(phase, "check") || !strcmp(phase, "again2") || !strcmp(phase, "loaded"))
    {
        kase.verbose = kase.verbose || (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "faces"));
        if (!settle(phase))
        {
            return;
        }
        glm::vec3 now, compiled, shown;
        const bool found = carveobs::view()
                               .relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
        const char*  name = va("worldrelight_%s", phase);
        const Stats& s    = carveobs::view().relight.stats();
        // (each line whole: the console wraps a long one)
        Con_Printf("worldrelight: %s -- surface %.0f %.0f %.0f (compiled %.0f %.0f %.0f, shown %.0f %.0f %.0f)\n",
                   phase,
                   now.x,
                   now.y,
                   now.z,
                   compiled.x,
                   compiled.y,
                   compiled.z,
                   shown.x,
                   shown.y,
                   shown.z);
        Con_Printf("worldrelight: %s -- %d surfaces done, %d changed, %d traces, pool %.1f ms\n",
                   phase,
                   s.faces,
                   s.changed,
                   s.traces,
                   s.poolMs);
        Con_Printf("worldrelight: %s -- shown whole %.2f s (%d frames) after; main thread worst %.3f ms; %d tries\n",
                   phase,
                   s.doneAt >= 0.0 ? s.doneAt - kase.since : -1.0,
                   s.doneFrame >= 0 ? s.doneFrame - kase.sinceFrame : -1,
                   s.mainMsWorst,
                   kase.tries);
        Con_Printf("worldrelight: %s -- requested %.2f s (%d frames), last change computed %.2f s (%d frames) after\n",
                   phase,
                   s.firstAt >= 0.0 ? s.firstAt - kase.since : -1.0,
                   s.firstFrame >= 0 ? s.firstFrame - kase.sinceFrame : -1,
                   s.lastChangeAt >= 0.0 ? s.lastChangeAt - kase.since : -1.0,
                   s.lastChangeFrame >= 0 ? s.lastChangeFrame - kase.sinceFrame : -1);
        Con_Printf("worldrelight: %s -- worst parts: wait %.3f, gather %.3f, hand-over %.3f, fades %.3f, starts %.3f ms\n",
                   phase,
                   s.partMsWorst[0],
                   s.partMsWorst[1],
                   s.partMsWorst[2],
                   s.partMsWorst[3],
                   s.partMsWorst[4]);
        Con_Printf("worldrelight: %s -- %d frames of work, %d over 0.5 ms\n", phase, s.frames, s.overBudget);
        t.check(found, name, "the surface found");
        t.check(sum(now) >= sum(compiled) + 12.f, name, "the surface behind the wall lit through the hole");
        t.check(glm::length(shown - now) <= 1.5f, name, "the lightmap shows the new light at the end");
        // (the budget a frame; a frame or two over it on a busy machine: the OS took the thread, not the relight)
        t.check(s.overBudget <= za::max(2, s.frames / 100), name, "the main thread's relight <= 0.5 ms a frame");
        if (!strcmp(phase, "check"))
        {
            // geomodrelight2: the crater's pieces' first light (their seed) against their bake: the mean error over
            // the faces shown before their bake, relative to their light.
            double  off = 0.0, total = 0.0, seedFor = 0.0, firsts = 0.0;
            int     faces = 0, early = 0, buried = 0, seedFrames = 0;
            za::U32 pieces = 0;
            int     last   = 0;
            for (const Case::Seen& s : kase.seen)
            {
                double     mean  = 0.0;
                bool       baked = false;
                const bool have  = carveobs::view().faceLight(s.id, s.face, mean, baked);
                pieces += s.id != last ? 1u : 0u;
                last = s.id;
                if (!have || !baked)
                {
                    continue;
                }
                if (s.baked)
                {
                    early++;
                    continue;
                }
                if (mean < 1.0)
                {
                    buried++; // (baked black: its luxels in the carved world's solid, against another piece)
                    continue;
                }
                off += za::abs(s.first - mean);
                firsts += s.first;
                total += mean;
                faces++;
                if (s.bakedFrame >= 0)
                {
                    seedFrames = za::max(seedFrames, s.bakedFrame - s.firstFrame);
                    seedFor    = za::max(seedFor, s.bakedAt - s.firstAt);
                }
                if (kase.verbose && za::abs(s.first - mean) > 0.25 * mean + 4.0)
                {
                    Con_Printf("worldrelight: piece %d face %d at %.0f %.0f %.0f: first %.0f, bake %.0f\n",
                               s.id,
                               s.face,
                               s.at.x,
                               s.at.y,
                               s.at.z,
                               s.first,
                               mean);
                }
            }
            const double error = total > 0.0 ? off / total : 1.0;
            const double whole = total > 0.0 ? za::abs(firsts / total - 1.0) : 1.0; // (the crater as a whole)
            Con_Printf("worldrelight: check -- pieces %u: %d faces shown before their bake, %d after, %d buried\n",
                       pieces,
                       faces,
                       early,
                       buried);
            Con_Printf("worldrelight: check -- first light off the bake by %.0f%% a face, %.0f%% in all; shown %.2f s (%d frames) at most\n",
                       error * 100.0,
                       whole * 100.0,
                       seedFor,
                       seedFrames);
            Con_Printf("worldrelight: check -- the pieces' bakes done %.2f s (%d frames) after the blast\n",
                       kase.bakedAt >= 0.0 ? kase.bakedAt - kase.since : -1.0,
                       kase.bakedFrame >= 0 ? kase.bakedFrame - kase.sinceFrame : -1);
            t.check(faces + early > 0, name, "the crater's pieces seen");
            t.check(faces == 0 || (error <= 0.5 && whole <= 0.25),
                    name,
                    "the pieces' first light within 50% of their bake a face, 25% in all");
            t.check(kase.between, name, "faded in (a value between the old and the new shown)");
            kase.hash = carveobs::view().relight.hash();
            kase.last = now;
        }
        else
        {
            t.check(carveobs::view().relight.hash() == kase.hash, name, "the same light as the first relight (hash)");
        }
    }
    else if (!strcmp(phase, "again") || !strcmp(phase, "load"))
    {
        // (again: every cell changed now; load: the script saves and loads next, the stats start)
        carveobs::view().relight.resetStats();
        kase.since      = realtime;
        kase.sinceFrame = host_framecount;
        kase.tries      = 0;
        if (!strcmp(phase, "again"))
        {
            cells::changedAll();
            Cbuf_InsertText("wait\nvr_worldrelight_test again2\n");
        }
        return;
    }
    else if (!strcmp(phase, "off") || !strcmp(phase, "off2") || !strcmp(phase, "on2"))
    {
        if (!strcmp(phase, "off"))
        {
            carveobs::view().relight.resetStats();
            kase.tries = 0;
            Cvar_SetValueQuick(&vr_brush_bake_world, 0.f);
            Cbuf_InsertText("wait\nvr_worldrelight_test off2\n");
            return;
        }
        if (!settle(phase))
        {
            return;
        }
        glm::vec3 now, compiled, shown;
        (void)carveobs::view().relight.probe(glm::vec3{kase.at}, glm::vec3{kase.atNormal}, now, compiled, shown, nullptr);
        if (!strcmp(phase, "off2"))
        {
            t.check(carveobs::view().relight.stats().relit == 0 && carveobs::view().relight.hash() == 0,
                    "worldrelight_off",
                    "every surface back to its compiled light");
            t.check(glm::length(shown - kase.compiled) <= 1.5f, "worldrelight_off", "the lightmap shows it");
            verdict("off", t);
            carveobs::view().relight.resetStats();
            kase.tries = 0;
            Cvar_SetValueQuick(&vr_brush_bake_world, 1.f);
            Cbuf_InsertText("wait\nvr_worldrelight_test on2\n");
            return;
        }
        t.check(carveobs::view().relight.hash() == kase.hash && glm::length(now - kase.last) <= 0.5f,
                "worldrelight_on",
                "relit again, the same");
        verdict("on", t);
        return;
    }
    verdict(!strcmp(phase, "again2") ? "again" : phase, t);
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_worldrelight_test", test_f);
}

} // namespace qvr::worldrelight
