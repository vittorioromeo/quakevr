// vr_geomodx_test.cpp -- the carved world's explosions' self-test (vr_blastcarve.hpp, vr_rubble.hpp;
// Misc/quakevr/geomodx_test.sh). vr_geomodx_test <phase>, on e1m1, each phase ending on "geomodx_<phase>: N passed, M
// failed":
//   find       -- walls to blast: from the map's lights, items and start, flat world walls (no sky near) 160 apart.
//   det1, det2 -- the same blast on a fresh map, before and after the map is loaded again: the same pieces (the sum of
//                 their bake hashes); plan -- the same crater plan from the same blast, another from another place,
//                 each facet holding the centre inside, 14..26 facets.
//   rocket     -- a real rocket (W_FireRocket from the main hand) sent at wall 0, a real grenade (W_FireGrenade) put on
//                 the floor before wall 1; rocketcheck (once both went off) -- each carved (T_RadiusDamage's blast):
//                 brushes made, the old surface open 4 units in, rubble thrown, none refused.
//   big        -- a blast twice the size at wall 2's foot: a player's box stands 12 units into the old wall.
//   off        -- vr_geomod_explosions 0: a blast carves nothing (no brush, no box).
//   startoff, rocketoff, master -- the switch (vr_geomod 0, geomodflag; Misc/quakevr/geomodflag_test.sh): the map's
//                 brushes not classified at its start; the rocket phase's real blasts carving nothing; a blast off,
//                 on (carved), off again.
//   budget     -- 30 blasts on 30 walls: no carve refused half made, the brushes within the cap (said: how many);
//                 three overlapping at one spot, every ray from its middle stopping on something; the steps' times.
//   rubble     -- the rubble live capped (vr_geomod_rubble_max); rubblegone -- none left once its life is over.
//   view <i>   -- the player before wall i (screenshots); viewdown <i> -- above the floor before it, looking down.
//   savego, savegold, savemid, saveload -- a save during a crater's frames holds it whole (geomodsave_test.sh, saveCase).
//   classify   -- (geomodkinds, vr_blastkinds.hpp) the inflictors' kinds by classname and owner, textures' materials.
//   kinds      -- each kind's blast at a wall of its own, its strength its own: radius 40 x strength, carved; a kind
//                 at 0 carves nothing; T_RadiusDamage's own route (a vore's ball).
//   material   -- the walls' textures read; the same rocket at a metal wall and a softer one: the metal's smaller.
//   ad         -- (an AD map) Arcane Dimensions' own radius damage carves, as an AD rocket.
// vr_geomodx_dump: the explosions' stats.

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
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "render.h"
#include "console.h"
#include "world.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_box3d.hpp" // (carvefast5: body)
#include "vr_carveperf.hpp"
#include "vr_crosshair.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomodtex.hpp"
#include "vr_files.hpp"
#include "vr_hull.hpp"
#include "vr_frame_history.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_geomod_diag.hpp"

namespace qvr::geomodx
{
namespace
{

struct Spot
{
    glm::dvec3 hit{0.0};
    glm::dvec3 normal{1.0, 0.0, 0.0};
};

// The test's own (kept across a map's load: det2 and the later phases read find's).
za::Vector<Spot>       spots;            // seat-shared: the self-test's (the server's walls)
char                   spotsMap[64]{};   // seat-shared: ... the map they are on (another's: found again)
za::Vector<glm::dvec3> spotsFrom;        // seat-shared: ... the places they are looked for from (findSpots)
unsigned long long     detHash      = 0; // seat-shared: the self-test's
int                    detCount     = 0; // seat-shared: the self-test's
int                    thrownBefore = 0, brushesBefore = 0; // seat-shared: the self-test's
glm::dvec3             nadeAt{0.0};                         // seat-shared: the self-test's

// geomodsave: the craters carved over their frames on a fresh map (savegold): one blast's [0], three's [1].
struct SaveGold
{
    unsigned long long hash = 0, loaded = 0; // (loaded: savegoldload's, the round trip's -- a face's three points
                                             // read back can move a number across bakeHash's rounding)
    int  count = 0, boxes = 0;
    bool set = false;
};
SaveGold      saveGold[2];   // seat-shared: the self-test's
int           saveTries = 0; // seat-shared: the self-test's (savegold's frames waited)
constexpr int saveSpot  = 1; // the save phases' first wall (more: the next ones)

[[nodiscard]] trace_t line(const glm::dvec3& a, const glm::dvec3& b, edict_t* pass)
{
    return worldtrace::serverLine(glm::vec3{a}, glm::vec3{b}, pass);
}

[[nodiscard]] double floorUnder(const glm::dvec3& p, edict_t* pass, bool& ok)
{
    const trace_t t = line(p, p - glm::dvec3{0.0, 0.0, 256.0}, pass);
    ok              = t.fraction < 1.f && t.plane.normal[2] > 0.99f && t.ent == qcvm->edicts;
    return t.endpos[2];
}

void findSpots(edict_t* player)
{
    const bool sameMap = !strcmp(spotsMap, sv.name);
    spots.clear();
    q_strlcpy(spotsMap, sv.name, sizeof(spotsMap));
    // Where the walls are looked for from: the map's starts, lights and items where they were at the map's first find,
    // kept for the later ones (attachfall: a sweep on a map with few walls finds them again at every step, and a wall
    // torch whose wall it bored falls: looked for from where the torch is that frame, the walls, and so the pieces,
    // came out by how many frames a crater took).
    if (!sameMap || spotsFrom.empty())
    {
        spotsFrom.clear();
        // (first where the player starts, not where he stands: a worn headset's tracking moves him, and the walls must
        // be the same on every run and machine: xplat_hash_check.py)
        const edict_t* start = nullptr;
        for (int i = 1; i < qcvm->num_edicts && !start; ++i)
        {
            const edict_t* e = EDICT_NUM(i);
            start            = !e->free && !strcmp(PR_GetString(e->v.classname), "info_player_start") ? e : nullptr;
        }
        const edict_t* first = start ? start : player;
        spotsFrom.pushBack(glm::dvec3{first->v.origin[0], first->v.origin[1], first->v.origin[2]});
        for (int i = 1; i < qcvm->num_edicts; ++i)
        {
            edict_t* e = EDICT_NUM(i);
            if (e->free)
            {
                continue;
            }
            const char* k = PR_GetString(e->v.classname);
            if (!strncmp(k, "light", 5) || !strncmp(k, "item_", 5) || !strncmp(k, "weapon_", 7) ||
                !strncmp(k, "info_player", 11))
            {
                spotsFrom.pushBack(glm::dvec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]});
            }
        }
    }
    for (const glm::dvec3& o : spotsFrom)
    {
        bool         ok = false;
        const double F  = floorUnder(o, player, ok);
        if (!ok)
        {
            continue;
        }
        const glm::dvec3 from0{o.x, o.y, F + 48.0};
        for (int a = 0; a < 8; ++a)
        {
            const double yaw = a * 0.78539816339;
            double       sy = 0.0, cy = 0.0;
            geom::portableSinCos(yaw, sy, cy); // (the same walls on every machine)
            const glm::dvec3 dir{cy, sy, 0.0};
            const trace_t    t = line(from0, from0 + dir * 400.0, player);
            if (t.fraction >= 1.f || t.startsolid || t.ent != qcvm->edicts || glm::abs(t.plane.normal[2]) > 0.05f ||
                t.fraction * 400.f < 48.f)
            {
                continue;
            }
            Spot s;
            s.hit    = glm::dvec3{t.endpos[0], t.endpos[1], t.endpos[2]};
            s.normal = glm::dvec3{t.plane.normal[0], t.plane.normal[1], t.plane.normal[2]};
            bool far = true;
            for (const Spot& o2 : spots)
            {
                far = far && glm::length(o2.hit - s.hit) >= 160.0;
            }
            if (far && !geomod::skyIn(s.hit - 120.0, s.hit + 120.0))
            {
                spots.pushBack(s);
            }
        }
    }
}

// A blast as T_RadiusDamage's: an inflictor at the spot (4 out of the surface, flying into it), `damage`; carved now
// (`now` false: queued, carved over the frames that follow).
blastcarve::Outcome blastAt(const glm::dvec3& at, const glm::dvec3& normal, float damage, bool now = true)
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
    if (now)
    {
        blastcarve::flush();
    }
    return o;
}

[[nodiscard]] unsigned long long brushHash()
{
    unsigned long long h = 0;
    brushes::forEach([&](const brushes::Brush& b) { h += brushes::bakeHash(b); });
    return h;
}

[[nodiscard]] bool open(const glm::dvec3& p)
{
    return worldtrace::contents(glm::vec3{p}) == CONTENTS_EMPTY;
}

} // namespace

// A missile the player's main hand fires (`fn`: W_FireRocket, W_FireGrenade), as its trigger would; null: none made.
edict_t* fireMissile(edict_t* player, const char* fn)
{
    const func_t f = progs::findFunction(fn);
    if (!f)
    {
        return nullptr;
    }
    za::Vector<int> before;
    for (int i = 1; i < qcvm->num_edicts; ++i)
    {
        if (!EDICT_NUM(i)->free && EDICT_NUM(i)->v.owner == EDICT_TO_PROG(player))
        {
            before.pushBack(i);
        }
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM0)     = 1.f; // (HAND_MAIN)
    PR_ExecuteProgram(f);
    for (int i = qcvm->num_edicts - 1; i >= 1; --i)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e->v.owner != EDICT_TO_PROG(player) || !e->v.touch)
        {
            continue;
        }
        bool old = false;
        for (const int b : before)
        {
            old = old || b == i;
        }
        if (!old)
        {
            return e;
        }
    }
    return nullptr;
}

namespace
{

void place(edict_t* e, const glm::dvec3& at, const glm::dvec3& vel)
{
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i]   = static_cast<float>(at[i]);
        e->v.velocity[i] = static_cast<float>(vel[i]);
    }
    SV_LinkEdict(e, false);
}

glm::dvec3 viewAt{0.0}; // seat-shared: the last view's spot (viewcheck's)

// A standing player's box at p clear of the world (not in a wall: the physics' unstick would move him back).
[[nodiscard]] bool clearAt(edict_t* player, const glm::dvec3& p)
{
    vec3_t        o{float(p.x), float(p.y), float(p.z)};
    vec3_t        mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    const trace_t t = SV_Move(o, mins, maxs, o, MOVE_NOMONSTERS, player);
    return !t.startsolid && !t.allsolid;
}

void view(edict_t* player, int i, bool down)
{
    const Spot& s  = spots[static_cast<za::SizeT>(i)];
    bool        ok = false;
    // (geomodsquares: the first spot clear of the world, back from the wall then to either side -- e1m1's wall 0's
    // was half in a pillar: the physics put the player back where he started, the shots from the map's start)
    const glm::dvec3 side = glm::normalize(
        glm::abs(s.normal.z) > 0.9 ? glm::dvec3{1.0, 0.0, 0.0} : glm::cross(s.normal, glm::dvec3{0.0, 0.0, 1.0}));
    constexpr double sides[5] = {0.0, 24.0, -24.0, 48.0, -48.0};
    glm::dvec3       at       = s.hit + s.normal * (down ? 140.0 : 150.0);
    double           F        = floorUnder(at, player, ok);
    bool             clear    = false;
    for (int back = 0; back < 6 && !clear; ++back)
    {
        for (int k = 0; k < 5 && !clear; ++k)
        {
            const glm::dvec3 a   = s.hit + s.normal * ((down ? 140.0 : 150.0) + back * 16.0) + side * sides[k];
            bool             aok = false;
            const double     aF  = floorUnder(a, player, aok);
            if (clearAt(player, glm::dvec3{a.x, a.y, (aok ? aF : a.z - 46.0) + 25.0}))
            {
                at    = a;
                F     = aF;
                ok    = aok;
                clear = true;
            }
        }
    }
    viewAt                = at;
    player->v.origin[0]   = float(at.x);
    player->v.origin[1]   = float(at.y);
    player->v.origin[2]   = float((ok ? F : at.z - 46.0) + 25.0);
    player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
    player->v.angles[2] = player->v.v_angle[2] = 0.f;
    player->v.angles[0] = player->v.v_angle[0] = down ? 35.f : 8.f;
    player->v.angles[1] = player->v.v_angle[1] = float(glm::degrees(glm::atan(-s.normal.y, -s.normal.x)));
    player->v.fixangle                         = 1.f;
    SV_LinkEdict(player, false);
    Con_Printf("geomodx: view %d from (%.0f %.0f %.0f)\n", i, at.x, at.y, player->v.origin[2]);
}

// The perf check (geomodperf): real missiles at fixed walls, the frames that follow timed (vr_carveperf.hpp).
struct Perf
{
    unsigned long long since{0};       // the first frame serial of the blasts' work
    double             cpuBefore{0.0}; // the frames' median CPU time before the blasts
    int                tries{0};
    int                blasts{0};
    int                spheres{0}; // a drill sweep counts promoted boxes, not missile outcomes
};
Perf perf; // seat-shared: the self-test's

// A rocket fired from 64 units out at wall `i`, flying into it.
bool rocketAt(edict_t* player, int i)
{
    edict_t* r = fireMissile(player, "W_FireRocket");
    if (!r)
    {
        return false;
    }
    const Spot& s = spots[static_cast<za::SizeT>(i) % spots.size()];
    place(r, s.hit + s.normal * 64.0, -s.normal * 1000.0);
    return true;
}

void perfStart(edict_t* player, testkit::Tally& t, const char* name)
{
    const char*        kind = Cmd_Argc() > 2 ? Cmd_Argv(2) : "rocket";
    za::Vector<double> cpu;
    for (int k = 0; k < 64; ++k)
    {
        profile::FrameSample s;
        if (profile::frameSample(k, s))
        {
            cpu.pushBack(static_cast<double>(s.cpuMs));
        }
    }
    za::quickSort(cpu.begin(), cpu.end());
    perf           = Perf{};
    perf.since     = profile::nextFrameSerial() + 1; // (the blasts come frames later: this frame is the test's)
    perf.cpuBefore = cpu.empty() ? 0.0 : cpu[cpu.size() / 2];
    blastcarve::resetStats();
    bool ok = !spots.empty();
    if (!strcmp(kind, "sweep"))
    {
        perf.spheres = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 0;
        t.check(ok && perf.spheres > 0 && geomod::boxCount() == 0, name, "a sweep on an uncut map with walls to drill");
        return;
    }
    if (ok && !strcmp(kind, "rocket"))
    {
        ok          = rocketAt(player, 0);
        perf.blasts = 1;
    }
    else if (ok && !strcmp(kind, "ten"))
    {
        // (carvefast: ten rockets at ten walls at once; the craters carved one after the other, the queue's way)
        for (int k = 0; k < 10; ++k)
        {
            ok = rocketAt(player, k) && ok;
        }
        perf.blasts = 10;
    }
    else if (ok && !strcmp(kind, "triple"))
    {
        for (int k = 0; k < 3; ++k)
        {
            ok = rocketAt(player, 4 + 3 * k) && ok;
        }
        perf.blasts = 3;
    }
    else if (ok && !strcmp(kind, "grenade"))
    {
        edict_t* nade = fireMissile(player, "W_FireGrenade");
        ok            = false;
        for (za::SizeT i = 2; nade && i < spots.size() && !ok; ++i)
        {
            const glm::dvec3 at = spots[i].hit + spots[i].normal * 48.0;
            const double     F  = floorUnder(at, player, ok);
            if (ok)
            {
                place(nade, glm::dvec3{at.x, at.y, F + 6.0}, glm::dvec3{0.0});
                // (where it lies: in a protection zone its floor strips, never opens -- geomodprotect)
                int zones = 0;
                for (const geomod::ProtectZone& z : geomod::protectedZones())
                {
                    zones += at.x >= z.lo.x && at.y >= z.lo.y && F >= z.lo.z && at.x <= z.hi.x && at.y <= z.hi.y &&
                                     F <= z.hi.z
                                 ? 1
                                 : 0;
                }
                int thick = 1; // (the floor's solid under it, as compiled)
                for (; thick < 256; ++thick)
                {
                    vec3_t q{static_cast<float>(at.x), static_cast<float>(at.y), static_cast<float>(F - thick)};
                    if (SV_PointContents(q) != CONTENTS_SOLID)
                    {
                        break;
                    }
                }
                Con_Printf("geomodx: perf grenade on the floor at (%.0f %.0f %.0f), %d thick, in %d protection zones\n",
                           at.x,
                           at.y,
                           F,
                           thick,
                           zones);
            }
        }
        perf.blasts = 1;
    }
    t.check(ok, name, "the blasts fired at the walls");
    Con_Printf("geomodx: perf %s -- %d blasts, frames before: CPU median %.2f ms\n", kind, perf.blasts, perf.cpuBefore);
}

// carvefast: the drill's bore swept over a wall, without the drill (vr_geomodx_test sweep <wall> <count> <step>):
// `count` spheres of the drill's size (radius 12), one each 0.25 s of the server's clock and never while a crater is
// under way (the drill's own rule, vr_drill.cpp grind), `step` units apart in rows of 10 across wall `i` (each row
// back the other way, a step lower), half a radius into the wall. False: again next frame.
struct Sweep
{
    int    done{0};
    int    refused{0};
    double next{0.0};
};
Sweep sweep; // seat-shared: the self-test's

bool sweepStep(testkit::Tally& t, const char* name)
{
    constexpr double radius = 12.0, interval = 0.25;
    const int        i     = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
    const int        count = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 40;
    const double     step  = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 6.0;
    const auto       busy  = [] { return geomod::staging() || blastcarve::pending() > 0; };
    if (!spots.empty() && sweep.done < count && !busy() && qcvm->time >= sweep.next)
    {
        const Spot&      s = spots[static_cast<za::SizeT>(i) % spots.size()];
        const glm::dvec3 up{0.0, 0.0, 1.0};
        const glm::dvec3 side = glm::normalize(glm::cross(s.normal, up));
        const int        col = sweep.done % 10, row = sweep.done / 10;
        const double     dx     = ((row & 1) ? 9 - col : col) * step - 4.5 * step;
        const glm::dvec3 centre = s.hit + side * dx - up * (row * step) - s.normal * (radius * 0.5);
        geomod::prepare();
        sweep.refused += blastcarve::bore(centre, s.normal, radius) != blastcarve::Outcome::Queued ? 1 : 0;
        ++sweep.done;
        sweep.next = qcvm->time + interval;
    }
    if (!spots.empty() && (sweep.done < count || busy()))
    {
        Cbuf_InsertText(va("wait\nvr_geomodx_test sweep %d %d %g\n", i, count, step));
        return false;
    }
    Con_Printf("geomodx: sweep -- %d of %d spheres bored, %d refused (%d walls)\n",
               sweep.done,
               count,
               sweep.refused,
               static_cast<int>(spots.size()));
    t.check(sweep.done == count && sweep.refused == 0, name, "every sphere of the sweep queued");
    sweep = Sweep{};
    return true;
}

// True once the blasts' work is done (each blast's outcome in, its crater carved, 30 frames with no carve work) and
// judged; false: again next frame.
bool perfCheck(testkit::Tally& t)
{
    const char*              label  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "perf";
    const double             budget = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 2.0;
    const blastcarve::Stats& st     = blastcarve::stats();
    int                      blasts = 0;
    for (const int n : st.outcomes)
    {
        blasts += n;
    }
    carveperf::Frame last;
    const bool       idle = carveperf::frame(0, last) && last.serial + 30 < profile::nextFrameSerial();
    if ((blasts < perf.blasts || blastcarve::pending() > 0 || !idle) && ++perf.tries < 1000)
    {
        Cbuf_InsertText(va("wait\nvr_geomodx_test perfcheck %s %g\n", label, budget));
        return false;
    }
    carveperf::Frame worst;
    const double     ms       = carveperf::worstSince(perf.since, &worst);
    double           cpuWorst = 0.0, carveSum = 0.0;
    int              frames = 0;
    carveperf::Frame f;
    for (int back = 0; carveperf::frame(back, f) && f.serial >= perf.since; ++back)
    {
        cpuWorst = glm::max(cpuWorst, carveperf::frameCpu(f.serial));
        carveSum += f.totalMs;
        ++frames;
    }
    Con_Printf("geomodx: perf %s -- %d blasts: %d carved, %d refused (queued %d, no surface %d, full %d), %d tries\n",
               label,
               blasts,
               st.carved,
               st.refused,
               st.outcomes[static_cast<int>(blastcarve::Outcome::Queued)],
               st.outcomes[static_cast<int>(blastcarve::Outcome::NoSurface)],
               st.outcomes[static_cast<int>(blastcarve::Outcome::Full)],
               perf.tries);
    // (each line printed whole: the console wraps a long one, and the test's filter keeps only "geomodx" lines)
    char      steps[256] = "";
    za::SizeT at         = 0;
    for (int i = 0; i < static_cast<int>(carveperf::Step::Count) && at < sizeof(steps); ++i)
    {
        if (worst.ms[i] > 0.0)
        {
            at += static_cast<za::SizeT>(
                q_snprintf(steps + at,
                           sizeof(steps) - at,
                           " %s %.2f",
                           carveperf::stepName(static_cast<carveperf::Step>(i)),
                           worst.ms[i]));
        }
    }
    Con_Printf("geomodx: perf %s -- %d frames, %.2f ms in all; worst %.2f ms:\n", label, frames, carveSum, ms);
    Con_Printf("geomodx: perf %s -- worst frame's steps:%s\n", label, steps);
    // Each step's worst frame over the run (the steps' own hitches, whichever frame they fell in).
    double stepWorst[static_cast<int>(carveperf::Step::Count)]{};
    for (int back = 0; carveperf::frame(back, f) && f.serial >= perf.since; ++back)
    {
        for (int i = 0; i < static_cast<int>(carveperf::Step::Count); ++i)
        {
            stepWorst[i] = glm::max(stepWorst[i], f.ms[i]);
        }
    }
    // (two lines: one would pass the console's width)
    for (int half = 0; half < 2; ++half)
    {
        steps[0]       = '\0';
        at             = 0;
        const int last = half ? static_cast<int>(carveperf::Step::Count) : 4;
        for (int i = half ? 4 : 0; i < last && at < sizeof(steps); ++i)
        {
            if (stepWorst[i] > 0.0)
            {
                at += static_cast<za::SizeT>(
                    q_snprintf(steps + at,
                               sizeof(steps) - at,
                               " %s %.2f",
                               carveperf::stepName(static_cast<carveperf::Step>(i)),
                               stepWorst[i]));
            }
        }
        Con_Printf("geomodx: perf %s -- each step's worst (%d/2):%s\n", label, half + 1, steps);
    }
    Con_Printf("geomodx: perf %s -- frame CPU worst %.2f ms (before %.2f); %d brushes, hash %016llx\n",
               label,
               cpuWorst,
               perf.cpuBefore,
               brushes::count(),
               brushHash());
    // (geomodperf3: the frames from a blast to its hole, the crater's steps spread over them)
    Con_Printf("geomodx: perf %s -- hole after %d server frames at most (the last %d), %d redone on the main thread\n",
               label,
               st.holeFrames,
               st.lastHoleFrames,
               st.redone);
    // (questr29: the same on the wall clock, and the holes' means -- the commit's frame is drawn with the hole)
    Con_Printf("geomodx: perf %s -- hole after %.1f ms at most (the last %.1f); %d holes, mean %.1f frames %.1f ms\n",
               label,
               st.holeMs,
               st.lastHoleMs,
               st.holes,
               st.holes ? static_cast<double>(st.holeFramesSum) / st.holes : 0.0,
               st.holes ? st.holeMsSum / st.holes : 0.0);
    // geomodquest3: every frame since the blasts (not only those with carve work): the worst frame period (the
    // headset's: a GPU-bound frame's wait in it) and how many took over two 72 Hz budgets (27.8 ms)
    {
        const unsigned long long recorded    = profile::nextFrameSerial() - 1;
        float                    periodWorst = 0.f;
        int                      over = 0, all = 0;
        profile::FrameSample     s;
        for (int back = 0; recorded >= perf.since + static_cast<unsigned long long>(back) &&
                           back < profile::frameHistorySize && profile::frameSample(back, s);
             ++back)
        {
            periodWorst = glm::max(periodWorst, s.periodMs);
            over += s.periodMs > 27.8f ? 1 : 0;
            ++all;
        }
        Con_Printf("geomodx: perf %s -- frame period worst %.2f ms, %d of %d frames over 27.8 ms\n",
                   label,
                   static_cast<double>(periodWorst),
                   over,
                   all);
    }
    if (perf.spheres > 0)
    {
        // Each drill sphere promotes a box. Overlapping bores may have no breakable solid left
        // to cut, so only some increment st.carved. None produces a missile outcome.
        t.check(blasts == 0 && st.refused == 0 && st.carved > 0 && geomod::boxCount() == perf.spheres,
                "geomodx_perf",
                "every drill sphere promoted its box, with cuts and no refusals");
        t.check(idle && blastcarve::pending() == 0, "geomodx_perf", "the sweep finished and its bakes settled");
    }
    else
    {
        t.check(st.carved == perf.blasts && st.refused == 0, "geomodx_perf", "every blast carved");
    }
    t.check(ms <= budget, "geomodx_perf", va("no frame's carve work over %.1f ms", budget));
    // After the last measured frame, compare the installed builds against fresh double-precision windings.
    int different = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        glm::dvec3  lo{}, hi{}, cachedLo{}, cachedHi{};
        const auto* cached = brushes::findWithBounds(b.id, cachedLo, cachedHi);
        const bool  valid  = brushes::bounds(b, lo, hi);
        if (valid != (cached != nullptr) || (valid && (cached != &b || lo != cachedLo || hi != cachedHi)))
            ++different;
    });
    t.check(different == 0, "geomodx_perf", "all installed brush bounds match freshly clipped faces");
    return true;
}

// geomodperf4's soak (geomodsoak_test.sh): `soak <n> <seconds>` -- n real rockets, one every `seconds` of game time,
// each at the next wall (the walls in turn, each round moved along the wall and up, so each makes its own crater);
// then `soakcheck <label> <budget ms> <steady %>` a frame at a time keeps every frame from the first rocket on (its
// CPU and GPU ms, its carve work) until every blast is carved and 60 frames passed with no carve work, then prints the
// clean frames before (medians), the worst frame over them, the 99th percentile, how many were 1 and 2 ms over, and the
// last 60 frames (every piece there) against the clean ones. The check is on the 99th percentile (the worst frame is
// printed: on a shared machine a frame waits 100-600 ms for the GPU now and then, "frame fence wait", "swap").
struct SoakFrame
{
    float cpu{0.f};
    float gpu{-1.f};
    float carve{0.f};
    float period{0.f}; // (questnight: the frame's period, the 72 Hz budget's misses)
};
constexpr double soakCarveBudgetMs = 8.0; // a carve frame's work the soak counts over (geomodperf4: the target on vrstart)
constexpr double soakFrameBudgetMs = 13.9; // questnight: a frame at 72 Hz (the Quest's); the soak counts those over it

struct Soak
{
    int                   total{0};
    int                   fired{0};
    int                   tries{0};
    double                every{0.1};
    double                nextAt{0.0};
    unsigned long long    since{0};
    unsigned long long    harvested{0};
    double                cpuBefore{0.0};
    double                gpuBefore{0.0};
    int                   brushesBefore{0};
    za::Vector<SoakFrame> frames;
    carveperf::Frame      worstCarve;    // the frame with the most carve work
    carveperf::Frame      stepWorst;     // each step's worst frame (ms only)
    int                   overBudget{0}; // the frames whose carve work passed soakCarveBudgetMs
    carveperf::Frame      overTop;       // ... how many had each step as their biggest (in ms[])
};
Soak soakState; // seat-shared: the self-test's

// geomodfix: blastat's rocket waited out by settle (frames since nothing was left to carve, frames tried).
struct Settle
{
    int                quiet{0};
    int                tries{0};
    unsigned long long since{0}; // (geomoddraw: the frames from the rocket on: their worst carve and CPU)
};
Settle settleState; // seat-shared: the self-test's

// geomodbridge: where blastview's line from the eye met the world before the rocket (inworld: it opened there).
struct ViewHit
{
    bool       hit{false};
    glm::dvec3 at{0.0}, dir{0.0};
};
ViewHit viewHit; // seat-shared: the self-test's

[[nodiscard]] double medianOf(za::Vector<double>& v)
{
    if (v.empty())
    {
        return 0.0;
    }
    za::quickSort(v.begin(), v.end());
    return v[v.size() / 2];
}

// The next soak rocket: wall `fired` in turn, moved 48 along it and 24 up each round.
void soakFire(edict_t* player)
{
    const za::SizeT n     = spots.size();
    const Spot&     s     = spots[static_cast<za::SizeT>(soakState.fired) % n];
    const int       round = soakState.fired / static_cast<int>(n);
    const glm::dvec3 side = glm::normalize(glm::cross(s.normal, glm::dvec3{0.0, 0.0, 1.0}) + glm::dvec3{1e-6, 0.0, 0.0});
    const glm::dvec3 at = s.hit + side * (48.0 * ((round % 5) - 2)) + glm::dvec3{0.0, 0.0, 24.0 * ((round / 5) % 3)};
    if (edict_t* r = fireMissile(player, "W_FireRocket"))
    {
        place(r, at + s.normal * 64.0, -s.normal * 1000.0);
    }
    ++soakState.fired;
}

// The frames finished since the last harvest (all but the newest 8: their GPU times come a few frames later).
void soakHarvest(bool all)
{
    const unsigned long long recorded = profile::nextFrameSerial() - 1;
    const unsigned long long upTo     = all ? recorded : (recorded > 8 ? recorded - 8 : 0);
    const unsigned long long from     = za::max(soakState.harvested + 1, soakState.since);
    for (unsigned long long serial = from; serial <= upTo; ++serial)
    {
        profile::FrameSample s;
        if (recorded - serial >= static_cast<unsigned long long>(profile::frameHistorySize) ||
            !profile::frameSample(static_cast<int>(recorded - serial), s))
        {
            continue;
        }
        SoakFrame        f{s.cpuMs, s.gpuMs, 0.f, s.periodMs};
        carveperf::Frame c;
        for (int back = 0; carveperf::frame(back, c) && c.serial >= serial; ++back)
        {
            if (c.serial == serial)
            {
                f.carve = static_cast<float>(c.totalMs);
                if (c.totalMs > soakState.worstCarve.totalMs)
                {
                    soakState.worstCarve = c; // (its steps printed at the end)
                }
                // (the biggest step by its own time: the world relight runs inside the bake's scope)
                double own[static_cast<int>(carveperf::Step::Count)];
                int    top = 0;
                for (int i = 0; i < static_cast<int>(carveperf::Step::Count); ++i)
                {
                    soakState.stepWorst.ms[i] = za::max(soakState.stepWorst.ms[i], c.ms[i]);
                    own[i]                    = c.ms[i];
                }
                own[static_cast<int>(carveperf::Step::Bake)] -= own[static_cast<int>(carveperf::Step::Relight)];
                for (int i = 0; i < static_cast<int>(carveperf::Step::Count); ++i)
                {
                    top = own[i] > own[top] ? i : top;
                }
                if (c.totalMs >= soakCarveBudgetMs) // (each frame over it counted under its biggest step)
                {
                    ++soakState.overBudget;
                    soakState.overTop.ms[top] += 1.0;
                }
            }
        }
        soakState.frames.pushBack(f);
    }
    soakState.harvested = za::max(soakState.harvested, upTo);
}

void soakStart(testkit::Tally& t, const char* name)
{
    za::Vector<double> cpu, gpu, period;
    for (int k = 8; k < 128; ++k)
    {
        profile::FrameSample s;
        if (profile::frameSample(k, s))
        {
            cpu.pushBack(static_cast<double>(s.cpuMs));
            period.pushBack(static_cast<double>(s.periodMs)); // (questnight: the 72 Hz check)
            if (s.gpuMs >= 0.f)
            {
                gpu.pushBack(static_cast<double>(s.gpuMs));
            }
        }
    }
    soakState               = Soak{};
    soakState.total         = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 200, 1, 2000);
    soakState.every         = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 0.1;
    soakState.since         = profile::nextFrameSerial();
    soakState.harvested     = soakState.since - 1;
    soakState.cpuBefore     = medianOf(cpu);
    soakState.gpuBefore     = medianOf(gpu);
    soakState.brushesBefore = brushes::count();
    soakState.nextAt        = qcvm->time;
    blastcarve::resetStats();
    t.check(!spots.empty(), name, "walls to blast");
    Con_Printf(
        "geomodx: soak -- %d rockets, one every %.2f s; clean frames: CPU median %.2f ms, GPU %.2f ms, period "
        "%.2f ms\n",
        soakState.total,
        soakState.every,
        soakState.cpuBefore,
        soakState.gpuBefore,
        medianOf(period));
}

// True once the soak is done and judged; false: again next frame.
bool soakCheck(edict_t* player, testkit::Tally& t, const char* name)
{
    const char*              label  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "soak";
    const double             budget = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 1.0;
    const double             steady = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 10.0;
    const blastcarve::Stats& st     = blastcarve::stats();
    while (soakState.fired < soakState.total && qcvm->time >= soakState.nextAt && !spots.empty())
    {
        soakFire(player);
        soakState.nextAt += soakState.every;
    }
    soakHarvest(false);
    int quiet = 0; // (frames since the last with carve work)
    for (za::SizeT i = soakState.frames.size(); i > 0 && soakState.frames[i - 1].carve <= 0.f; --i)
    {
        ++quiet;
    }
    const int limit = static_cast<int>(soakState.total * soakState.every * 1000.0) + 20000;
    // questnight: [settle s] the most game time past the last rocket to wait for the carve work to go quiet (0: no
    // limit; the Quest's slow frames after a soak never went quiet in 15 minutes)
    const double settleMax = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 0.0;
    const bool late = settleMax > 0.0 && soakState.fired >= soakState.total && qcvm->time > soakState.nextAt + settleMax;
    if ((soakState.fired < soakState.total || blastcarve::pending() > 0 || quiet < 60) && !late && ++soakState.tries < limit)
    {
        Cbuf_InsertText(va("wait\nvr_geomodx_test soakcheck %s %g %g %g\n", label, budget, steady, settleMax));
        return false;
    }
    if (blastcarve::pending() > 0 || quiet < 60)
    {
        Con_Printf("geomodx: soak %s -- not settled: %d blasts pending, %d quiet frames at the end\n",
                   label,
                   blastcarve::pending(),
                   quiet);
    }
    soakHarvest(true);
    const za::Vector<SoakFrame>& fr     = soakState.frames;
    int                          blasts = 0;
    for (const int n : st.outcomes)
    {
        blasts += n;
    }
    // The steady frames: the last 60 (every piece there, no carve work).
    za::Vector<double> lastCpu, lastGpu;
    for (za::SizeT i = fr.size() > 60 ? fr.size() - 60 : 0; i < fr.size(); ++i)
    {
        lastCpu.pushBack(static_cast<double>(fr[i].cpu));
        if (fr[i].gpu >= 0.f)
        {
            lastGpu.pushBack(static_cast<double>(fr[i].gpu));
        }
    }
    const double cpuAfter = medianOf(lastCpu), gpuAfter = medianOf(lastGpu);
    // The worst frames over the clean ones (CPU and GPU apart), the frames over by 1 and 2 ms, the 99th percentile.
    double             worstCpu = 0.0, worstGpu = 0.0;
    int                over1 = 0, over2 = 0, gpuOver1 = 0, carveFrames = 0;
    za::Vector<double> cpus;
    za::SizeT          worstAt = 0;
    for (za::SizeT i = 0; i < fr.size(); ++i)
    {
        const double c = static_cast<double>(fr[i].cpu) - soakState.cpuBefore;
        const double g = fr[i].gpu >= 0.f ? static_cast<double>(fr[i].gpu) - soakState.gpuBefore : 0.0;
        cpus.pushBack(c);
        worstAt  = c > worstCpu ? i : worstAt;
        worstCpu = glm::max(worstCpu, c);
        worstGpu = glm::max(worstGpu, g);
        over1 += c > 1.0 ? 1 : 0;
        over2 += c > 2.0 ? 1 : 0;
        gpuOver1 += g > 1.0 ? 1 : 0;
        carveFrames += fr[i].carve > 0.f ? 1 : 0;
    }
    za::quickSort(cpus.begin(), cpus.end());
    const double p99 = cpus.empty() ? 0.0 : cpus[za::min(cpus.size() - 1, cpus.size() * 99 / 100)];
    // questnight: against the 72 Hz frame (the Quest's): the frames whose CPU or period passed it, the worst period,
    // and the steady period after.
    int                cpuOverFrame = 0, periodOverFrame = 0;
    double             worstPeriod = 0.0;
    za::Vector<double> lastPeriod;
    for (za::SizeT i = 0; i < fr.size(); ++i)
    {
        cpuOverFrame += static_cast<double>(fr[i].cpu) > soakFrameBudgetMs ? 1 : 0;
        periodOverFrame += static_cast<double>(fr[i].period) > soakFrameBudgetMs ? 1 : 0;
        worstPeriod = za::max(worstPeriod, static_cast<double>(fr[i].period));
        if (i + 60 >= fr.size())
        {
            lastPeriod.pushBack(static_cast<double>(fr[i].period));
        }
    }
    Con_Printf(
        "geomodx: soak %s -- over %.1f ms: CPU %d frames, period %d of %d; worst period %.1f ms, steady period "
        "%.2f ms\n",
        label,
        soakFrameBudgetMs,
        cpuOverFrame,
        periodOverFrame,
        static_cast<int>(fr.size()),
        worstPeriod,
        medianOf(lastPeriod));
    Con_Printf(
        "geomodx: soak %s -- %d rockets: %d blasts, %d carved, %d refused (full %d); brushes %d -> %d; %d frames "
        "(%d with carve work)\n",
        label,
        soakState.fired,
        blasts,
        st.carved,
        st.refused,
        st.outcomes[static_cast<int>(blastcarve::Outcome::Full)],
        soakState.brushesBefore,
        brushes::count(),
        static_cast<int>(fr.size()),
        carveFrames);
    Con_Printf(
        "geomodx: soak %s -- over the clean frames (CPU %.2f, GPU %.2f ms): worst CPU +%.2f ms (frame %d, carve "
        "%.2f ms), 99th +%.2f ms, %d frames over +1 ms, %d over +2 ms; worst GPU +%.2f ms, %d over +1 ms\n",
        label,
        soakState.cpuBefore,
        soakState.gpuBefore,
        worstCpu,
        fr.empty() ? -1 : static_cast<int>(worstAt),
        fr.empty() ? 0.0 : static_cast<double>(fr[worstAt].carve),
        p99,
        over1,
        over2,
        worstGpu,
        gpuOver1);
    Con_Printf("geomodx: soak %s -- steady after (%d brushes): CPU %.2f ms (%+.1f%%), GPU %.2f ms (%+.1f%%)\n",
               label,
               brushes::count(),
               cpuAfter,
               soakState.cpuBefore > 0.0 ? 100.0 * (cpuAfter / soakState.cpuBefore - 1.0) : 0.0,
               gpuAfter,
               soakState.gpuBefore > 0.0 ? 100.0 * (gpuAfter / soakState.gpuBefore - 1.0) : 0.0);
    const auto printSteps = [&](const char* what, const carveperf::Frame& f)
    {
        char steps[256]{};
        int  at = 0;
        for (int i = 0; i < static_cast<int>(carveperf::Step::Count) && at < static_cast<int>(sizeof(steps)); ++i)
        {
            if (f.ms[i] >= 0.05)
            {
                at += q_snprintf(steps + at,
                                 sizeof(steps) - static_cast<za::SizeT>(at),
                                 " %s %.2f",
                                 carveperf::stepName(static_cast<carveperf::Step>(i)),
                                 f.ms[i]);
            }
        }
        Con_Printf("geomodx: soak %s -- %s %.2f ms:%s\n", label, what, f.totalMs, steps);
    };
    printSteps("worst carve frame", soakState.worstCarve);
    printSteps("each step's worst frame (wait: the pool's light work stopped)", soakState.stepWorst);
    Con_Printf("geomodx: soak %s -- %d carve frames over %.0f ms (counted by their biggest step below)\n",
               label,
               soakState.overBudget,
               soakCarveBudgetMs);
    printSteps("carve frames over the budget by their biggest step (counts)", soakState.overTop);
    t.check(soakState.fired == soakState.total && blasts >= soakState.total * 9 / 10, name, "the rockets fired and blew");
    t.check(p99 <= budget, name, va("the 99th percentile frame's CPU over the clean frames' by at most %.1f ms", budget));
    t.check(soakState.cpuBefore <= 0.0 || cpuAfter <= soakState.cpuBefore * (1.0 + steady / 100.0),
            name,
            va("the steady frame within %.0f%% of the clean map's", steady));
    return true;
}

// geomodsave (geomodsave_test.sh), each on a fresh e1m1: savego <n> -- n rocket blasts queued at walls 1.. (not
// carved yet); savegold <n> -- once their frames carved them: the pieces kept (the hash, how many, the boxes);
// savegoldload <n> -- savegold's world saved and loaded: its pieces' hash read back; savemid <n> <k> -- k frames after
// savego: where the first is (its step, its hidden pieces), then the script saves; savelive <n> <k> -- after the save:
// nothing queued, the pieces savegold's (the same hash); then it loads; saveload <n> <k> -- the loaded game's pieces
// savegoldload's, every crater open. False: again next frame.
bool saveCase(const char* phase, testkit::Tally& t, const char* name)
{
    const int n    = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 1, 1, 3);
    const int k    = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 0;
    SaveGold& gold = saveGold[n > 1 ? 1 : 0];
    if (!t.check(static_cast<int>(spots.size()) >= saveSpot + n, name, "walls to blast"))
    {
        return true;
    }
    if (!strcmp(phase, "savego"))
    {
        saveTries = 0;
        blastcarve::resetStats();
        for (int i = 0; i < n; ++i)
        {
            const Spot& s = spots[saveSpot + i];
            t.check(blastAt(s.hit, s.normal, 120.f, false) == blastcarve::Outcome::Queued, name, "the blast queued");
        }
        t.check(blastcarve::pending() == n, name, "carved over the frames to come");
        return true;
    }
    if (!strcmp(phase, "savegold"))
    {
        if (blastcarve::pending() > 0 && ++saveTries < 600)
        {
            Cbuf_InsertText(va("wait\nvr_geomodx_test savegold %d\n", n));
            return false;
        }
        gold.hash  = brushHash();
        gold.count = brushes::count();
        gold.boxes = geomod::boxCount();
        gold.set   = true;
        Con_Printf("geomodx: savegold %d -- %d frames, %d brushes, %d boxes, hash %016llx\n",
                   n,
                   saveTries,
                   gold.count,
                   gold.boxes,
                   gold.hash);
        t.check(blastcarve::pending() == 0 && blastcarve::stats().carved == n, name, "every blast carved");
        return true;
    }
    if (!strcmp(phase, "savemid"))
    {
        int hidden = 0;
        for (int id = 1; id <= 4096; ++id)
        {
            hidden += brushes::hidden(id) ? 1 : 0;
        }
        Con_Printf("geomodx: savemid %d frame %d -- %d queued, step %d, %d brushes (%d hidden), %d boxes\n",
                   n,
                   k,
                   blastcarve::pending(),
                   blastcarve::pendingStep(),
                   brushes::count(),
                   hidden,
                   geomod::boxCount());
        t.check(blastcarve::pending() > 0 || k > 5, name, "the carve under way when saved");
        return true;
    }
    if (!strcmp(phase, "savelive")) // (just after the save: what it carved at once is what the frames carve)
    {
        const unsigned long long h = brushHash();
        Con_Printf("geomodx: savelive %d frame %d -- %d brushes, %d boxes, hash %016llx\n",
                   n,
                   k,
                   brushes::count(),
                   geomod::boxCount(),
                   h);
        t.check(blastcarve::pending() == 0, name, "the save carved what was queued");
        t.check(gold.set && h == gold.hash && brushes::count() == gold.count && geomod::boxCount() == gold.boxes,
                name,
                "the same pieces as the crater carved over its frames");
        return true;
    }
    if (!strcmp(phase, "savehidden")) // (a force_retouch -- a player's spawn_tdeath, a teleport -- links every entity)
    {
        int hidden = 0, solid = 0;
        for (int id = 1; id <= 4096; ++id)
        {
            if (brushes::hidden(id))
            {
                ++hidden;
                const int ent = brushes::entityOf(id);
                solid += ent > 0 && static_cast<int>(EDICT_NUM(ent)->v.solid) != SOLID_NOT ? 1 : 0;
            }
        }
        Con_Printf("geomodx: savehidden -- %d hidden pieces, %d of them solid\n", hidden, solid);
        t.check(hidden > 0, name, "a crater's pieces hidden");
        t.check(solid == 0, name, "none solid until shown (linked by a retouch: a clip's Host_Error)");
        return true;
    }
    if (!strcmp(phase, "savegoldload")) // (savegold's world saved and loaded: what a load of it reads back)
    {
        gold.loaded = brushHash();
        Con_Printf("geomodx: savegoldload %d -- %d brushes, hash %016llx\n", n, brushes::count(), gold.loaded);
        t.check(gold.set && brushes::count() == gold.count, name, "the carved pieces loaded");
        return true;
    }
    if (!strcmp(phase, "saveload"))
    {
        const unsigned long long h = brushHash();
        Con_Printf(
            "geomodx: saveload %d frame %d -- %d brushes, %d boxes, hash %016llx (carved over frames, saved and "
            "loaded: %d, %d, %016llx)\n",
            n,
            k,
            brushes::count(),
            geomod::boxCount(),
            h,
            gold.count,
            gold.boxes,
            gold.loaded);
        t.check(blastcarve::pending() == 0, name, "nothing left queued");
        int opened = 0;
        for (int i = 0; i < n; ++i)
        {
            const Spot& s = spots[saveSpot + i];
            opened += open(s.hit - s.normal * 4.0) ? 1 : 0;
        }
        t.check(opened == n, name, va("every crater there (%d of %d open 4 units in)", opened, n));
        t.check(gold.set && h == gold.loaded && brushes::count() == gold.count && geomod::boxCount() == gold.boxes,
                name,
                "the same pieces as the crater carved over its frames, saved and loaded");
        return true;
    }
    t.check(false, name, "a known save phase");
    return true;
}

// geomodvoid: the dig (`dig <dir>`, dir px nx py ny down up): one blast after another at the bottom of the same hole,
// straight along an axis, from the wall (floor, ceiling) facing that way nearest the map's bounds that way, until the
// hole stops deepening (the bedrock) or the boxes run out. Never a line through the hole out of the map's bounds (the
// world model's), nor a player's box; the dig ends on a bedrock piece (drawn: the rock texture). digview: the player at
// the hole's mouth looking down it (a screenshot's).
struct Dig
{
    glm::dvec3 from{0.0}, dir{1.0, 0.0, 0.0};
    double     depth{0.0};
    bool       set{false};
};
Dig dig; // seat-shared: the self-test's

// The dig's start: a wall (floor, ceiling) facing against `d` with room before it, nearest the map's bounds that way.
bool digStart(edict_t* player, const glm::dvec3& d, glm::dvec3& from)
{
    const dmodel_t& w    = sv.worldmodel->submodels[0];
    const int       axis = d.x != 0.0 ? 0 : d.y != 0.0 ? 1 : 2;
    const double    edge = d[axis] > 0.0 ? static_cast<double>(w.maxs[axis]) : static_cast<double>(w.mins[axis]);
    double          best = 1e30;
    bool            ok   = false;
    for (const Spot& s : spots)
    {
        // A wall's spot, or (up, down) the floor under it and the ceiling over it.
        glm::dvec3 at = s.hit, n = s.normal;
        if (axis == 2)
        {
            const glm::dvec3 o = s.hit + s.normal * 48.0;
            const trace_t    v = line(o, o + d * 4096.0, player);
            if (v.fraction >= 1.f || v.startsolid || v.ent != qcvm->edicts || glm::abs(v.plane.normal[2]) < 0.99f)
            {
                continue;
            }
            at = glm::dvec3{v.endpos[0], v.endpos[1], v.endpos[2]};
            n  = glm::dvec3{v.plane.normal[0], v.plane.normal[1], v.plane.normal[2]};
            if (geomod::skyIn(at - 120.0, at + 120.0))
            {
                continue;
            }
        }
        if (glm::dot(n, -d) < 0.99)
        {
            continue;
        }
        const double far = glm::abs(edge - at[axis]);
        if (far < best)
        {
            best = far;
            from = at - d * 48.0;
            ok   = true;
        }
    }
    return ok;
}

void digCase(edict_t* player, testkit::Tally& t, const char* name, const char* dirName, bool strict)
{
    const char* names[6] = {"px", "nx", "py", "ny", "up", "down"};
    int         k        = 0;
    while (k < 6 && strcmp(dirName, names[k]))
    {
        ++k;
    }
    const int  spot = k < 6 || !dirName[0] ? -1 : Q_atoi(dirName); // (a number: into find's wall of that index)
    glm::dvec3 d{0.0};
    glm::dvec3 from{0.0};
    if (spot >= 0 && spot < static_cast<int>(spots.size()))
    {
        d    = -spots[static_cast<za::SizeT>(spot)].normal;
        from = spots[static_cast<za::SizeT>(spot)].hit - d * 48.0;
    }
    else
    {
        if (!t.check(k < 6, name, "a direction (px nx py ny up down) or a wall's index"))
        {
            return;
        }
        d[k / 2] = k % 2 ? -1.0 : 1.0;
        if (!t.check(digStart(player, d, from), name, "a wall facing that way"))
        {
            return;
        }
    }
    const dmodel_t& w = sv.worldmodel->submodels[0];
    Con_Printf("geomodx: dig %s from (%.0f %.0f %.0f); the map (%.0f %.0f %.0f)..(%.0f %.0f %.0f)\n",
               dirName,
               from.x,
               from.y,
               from.z,
               w.mins[0],
               w.mins[1],
               w.mins[2],
               w.maxs[0],
               w.maxs[1],
               w.maxs[2]);
    bool    out = false, rock = false, through = false, room = true;
    double  depth  = 0.0;
    int     blasts = 0, still = 0;
    trace_t last{};
    for (int i = 0; i <= geomod::maxBoxes; ++i)
    {
        last                 = line(from, from + d * 8192.0, player);
        const glm::dvec3 end = glm::dvec3{last.endpos[0], last.endpos[1], last.endpos[2]};
        if (last.fraction >= 1.f || !insideMap(end))
        {
            out = true;
            Con_Printf("geomodx: dig %s -- out of the map after %d blasts at (%.0f %.0f %.0f)\n",
                       dirName,
                       blasts,
                       end.x,
                       end.y,
                       end.z);
            break;
        }
        const double now = glm::length(end - from);
        if (blasts > 0 && now > depth + 160.0)
        {
            through = true; // (into a room, the open air beyond: no more the hole's bottom)
            break;
        }
        still = now > depth + 1.0 ? 0 : still + 1;
        depth = za::max(depth, now);
        if (still >= 3)
        {
            break; // (three blasts and no deeper: its end)
        }
        if (blastAt(end, -d, 240.f) != blastcarve::Outcome::Queued)
        {
            room = false; // (the boxes, the brushes all used: as deep as it goes)
            break;
        }
        ++blasts;
    }
    // (the piece the line ends in: a unit past its end, inside what it hit -- on the face itself a neighbouring piece
    // touching the hole's bottom at its rim could be found instead: geomodsquares, e1m1's dig down to the map's floor)
    const glm::dvec3      into = glm::dvec3{last.endpos[0], last.endpos[1], last.endpos[2]} + d;
    const brushes::Brush* hit  = last.ent && last.ent != qcvm->edicts
                                     ? brushes::find(brushes::ofEntityAt(NUM_FOR_EDICT(last.ent), glm::vec3{into}))
                                     : nullptr;
    rock                       = hit && hit->group == geomod::bedrockGroup && !hit->faces.empty() &&
                                 !q_strcasecmp(hit->faces[0].texture, geomod::bedrockTexture());
    // A player's box down the hole from its mouth (a standing box's, else a crouched one's: a box started in solid goes
    // through everything), on the hole's axis or a little off it (down to its floor).
    constexpr double offs[7] = {0.0, 8.0, -8.0, 16.0, -16.0, -24.0, -32.0};
    trace_t          box{};
    bool             fits = false;
    for (int tryBox = 0; tryBox < 14 && !fits; ++tryBox)
    {
        const float      h   = tryBox < 7 ? 32.f : 8.f;
        const double     off = offs[tryBox % 7];
        const glm::dvec3 a   = from + glm::dvec3{0.0, 0.0, glm::abs(d.z) > 0.5 ? 0.0 : off};
        const glm::dvec3 far = a + d * 8192.0;
        vec3_t           s{float(a.x), float(a.y), float(a.z)}, e{float(far.x), float(far.y), float(far.z)};
        vec3_t           mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, h};
        box  = SV_Move(s, mins, maxs, e, MOVE_NOMONSTERS, player);
        fits = !box.startsolid;
    }
    const glm::dvec3 boxEnd{box.endpos[0], box.endpos[1], box.endpos[2]};
    Con_Printf("geomodx: dig %s -- %d blasts, %.0f deep, %d boxes, %d brushes; ends on %s; a box stops at (%.0f %.0f %.0f)\n",
               dirName,
               blasts,
               depth,
               geomod::boxCount(),
               brushes::count(),
               rock  ? "bedrock"
               : hit ? "a world piece"
                     : "the world",
               boxEnd.x,
               boxEnd.y,
               boxEnd.z);
    t.check(!out, name, "no line down the hole leaves the map");
    t.check((fits || !strict) && (!fits || (box.fraction < 1.f && insideMap(boxEnd))),
            name,
            "a player's box down the hole stops inside the map");
    if (still >= 3 || strict)
    {
        t.check(still >= 3 && rock, name, "the hole ends on drawn bedrock");
    }
    else
    {
        Con_Printf("geomodx: dig %s -- %s: no end to check\n",
                   dirName,
                   through ? "broke into open space"
                   : room  ? "the boxes all used"
                           : "the map's room for brushes used");
    }
    dig.from  = from;
    dig.dir   = d;
    dig.depth = depth;
    dig.set   = true;
}

// geomodkinds: a blast as blastAt's from an inflictor named `classname` owned by `owner` (null: none), through
// blastcarve::blast (or, `via`: that game function, T_RadiusDamage's or AD's own, as the game calls it); carved now.
blastcarve::Outcome blastAs(const Spot& s, const char* classname, edict_t* owner, float damage, const char* via = nullptr)
{
    edict_t* e = ED_Alloc();
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i]   = static_cast<float>(s.hit[i] + s.normal[i] * 4.0);
        e->v.velocity[i] = static_cast<float>(-s.normal[i] * 600.0);
    }
    e->v.classname = PR_SetEngineString(classname);
    e->v.owner     = owner ? EDICT_TO_PROG(owner) : 0;
    SV_LinkEdict(e, false);
    blastcarve::Outcome o = blastcarve::Outcome::Off;
    if (!via)
    {
        o = blastcarve::blast(e, damage, qcvm->edicts);
    }
    else if (const func_t f = progs::findFunction(via))
    {
        const blastcarve::Stats& st = blastcarve::stats();
        int                      before[static_cast<int>(blastcarve::Outcome::Count)];
        for (int k = 0; k < static_cast<int>(blastcarve::Outcome::Count); ++k)
        {
            before[k] = st.outcomes[k];
        }
        pr_global_struct->time = qcvm->time;
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        G_INT(OFS_PARM1)       = owner ? EDICT_TO_PROG(owner) : 0;
        G_FLOAT(OFS_PARM2)     = damage;
        G_INT(OFS_PARM3)       = 0; // (the world)
        G_FLOAT(OFS_PARM4)     = 0.f;
        PR_ExecuteProgram(f);
        for (int k = 0; k < static_cast<int>(blastcarve::Outcome::Count); ++k)
        {
            o = st.outcomes[k] > before[k] ? static_cast<blastcarve::Outcome>(k) : o;
        }
    }
    ED_Free(e);
    blastcarve::flush();
    return o;
}

// The crater's depth along the wall's normal at a spot: how far in from the old surface the first solid is.
[[nodiscard]] double depthAt(const Spot& s, edict_t* player)
{
    const trace_t tr = line(s.hit + s.normal * 8.0, s.hit - s.normal * 120.0, player);
    return static_cast<double>(tr.fraction) * 128.0 - 8.0;
}

struct ResetCvar
{
    cvar_t& c;
    float   was;
    explicit ResetCvar(cvar_t& cv, float v) : c{cv}, was{cv.value}
    {
        Cvar_SetValueQuick(&c, v);
    }
    ~ResetCvar()
    {
        Cvar_SetValueQuick(&c, was);
    }
    ResetCvar(const ResetCvar&)            = delete;
    ResetCvar& operator=(const ResetCvar&) = delete;
};

// A wall a blast reads plainly: room behind it, the same texture `tex` (read here) 6 units round it -- not by an edge
// of two looks -- and no other surface within 12 units along it (the blast's own search finds the nearest, a corner's
// other wall).
[[nodiscard]] bool plainWall(const Spot& s, edict_t* player, char (&tex)[16])
{
    if (!geomod::textureAt(s.hit, s.normal, tex))
    {
        return false;
    }
    const glm::dvec3 u        = glm::normalize(glm::cross(s.normal, glm::dvec3{0.0, 0.0, 1.0}));
    const glm::dvec3 v        = glm::cross(s.normal, u);
    bool             clear    = insideMap(s.hit - s.normal * 64.0);
    const glm::dvec3 round[4] = {u, -u, v, -v};
    for (const glm::dvec3& d : round)
    {
        char             near[16];
        const glm::dvec3 out = s.hit + s.normal * 4.0;
        clear = clear && geomod::textureAt(s.hit + d * 6.0, s.normal, near) && !q_strcasecmp(near, tex) &&
                line(out, out + d * 12.0, player).fraction >= 1.f;
    }
    return clear;
}

// geomodkinds' phases (vr_blastkinds.hpp): classify, kinds, material (e1m1), ad (an Arcane Dimensions map). False:
// not one of theirs.
bool kindsCase(const char* phase, edict_t* player, testkit::Tally& t, const char* name)
{
    using blastcarve::Kind;
    using blastcarve::Material;
    if (!strcmp(phase, "classify"))
    {
        edict_t* monster = ED_Alloc();
        monster->v.flags = FL_MONSTER;
        struct Case
        {
            const char* classname;
            edict_t*    owner;
            bool        ad;
            Kind        want;
        };
        const Case cases[] = {
            {"missile", player, false, Kind::Rocket},
            {"missile", monster, false, Kind::EnemyRocket},
            {"grenade", player, false, Kind::Grenade},
            {"grenade", monster, false, Kind::OgreGrenade},
            {"ogre_grenade", monster, false, Kind::OgreGrenade},
            {"shal_missile", monster, false, Kind::VoreBall},
            {"plasma", player, false, Kind::Plasma},
            {"explo_box", nullptr, false, Kind::Barrel},
            {"proj_rocket", monster, true, Kind::AdRocket},
            {"proj_grenade", player, true, Kind::AdGrenade},
            {"proj_plasma", player, true, Kind::AdPlasma},
            {"func_breakable", nullptr, true, Kind::AdOther},
            {"func_explode", nullptr, false, Kind::Other},
        };
        edict_t* e = ED_Alloc();
        for (const Case& c : cases)
        {
            e->v.classname = PR_SetEngineString(c.classname);
            e->v.owner     = c.owner ? EDICT_TO_PROG(c.owner) : 0;
            const Kind k   = blastcarve::kindOf(e, c.ad);
            t.check(k == c.want,
                    name,
                    va("%s (%s%s): %s",
                       c.classname,
                       c.owner == player ? "the player's"
                       : c.owner         ? "a monster's"
                                         : "no owner",
                       c.ad ? ", AD" : "",
                       blastcarve::kindName(k)));
        }
        ED_Free(e);
        ED_Free(monster);
        struct Mat
        {
            const char* texture;
            Material    want;
        };
        const Mat mats[] = {{"metal1_2", Material::Metal},
                            {"+0slip", Material::Metal},
                            {"wizmet1_1", Material::Metal},
                            {"tech04_3", Material::Metal},
                            {"ground1_6", Material::Dirt},
                            {"rock3_8", Material::Rock},
                            {"wbrick1_5", Material::Brick},
                            {"city4_6", Material::Brick},
                            {"wizwood1_2", Material::Wood},
                            {"stone1_3", Material::Stone},
                            {"wall9_8", Material::Unknown},
                            {"", Material::Unknown}};
        for (const Mat& m : mats)
        {
            const Material got = blastcarve::materialOf(m.texture);
            t.check(got == m.want, name, va("texture \"%s\": %s", m.texture, blastcarve::materialName(got)));
        }
        {
            const ResetCvar on{vr_blastmat, 0.f};
            t.check(blastcarve::materialScale(Material::Metal) == 1.f, name, "Materials Matter off: metal 1x");
        }
        t.check(blastcarve::materialScale(Material::Unknown) == 1.f, name, "an unknown texture 1x");
    }
    else if (!strcmp(phase, "kinds"))
    {
        // Each kind's blast at a wall of its own, its strength a value of its own (the materials off: the kind alone),
        // 120 damage: the crater's radius 40 times the strength, carved.
        struct Case
        {
            const char* classname;
            bool        player, monster;
            Kind        want;
            cvar_t*     strength;
        };
        const Case cases[] = {
            {"missile", true, false, Kind::Rocket, &vr_blastkind_rocket},
            {"grenade", true, false, Kind::Grenade, &vr_blastkind_grenade},
            {"plasma", true, false, Kind::Plasma, &vr_blastkind_plasma},
            {"missile", false, true, Kind::EnemyRocket, &vr_blastkind_enemy_rocket},
            {"ogre_grenade", false, true, Kind::OgreGrenade, &vr_blastkind_ogre_grenade},
            {"shal_missile", false, true, Kind::VoreBall, &vr_blastkind_vore},
            {"explo_box", false, false, Kind::Barrel, &vr_blastkind_barrel},
            {"proj_rocket", true, false, Kind::AdRocket, &vr_blastkind_ad_rocket},
            {"proj_grenade", false, true, Kind::AdGrenade, &vr_blastkind_ad_grenade},
            {"proj_plasma", true, false, Kind::AdPlasma, &vr_blastkind_ad_plasma},
            {"func_explode", false, false, Kind::Other, &vr_blastkind_other},
        };
        const ResetCvar mats{vr_blastmat, 0.f};
        edict_t*        monster = ED_Alloc();
        monster->v.flags        = FL_MONSTER;
        za::SizeT spot          = 4;
        int       i             = 0;
        for (const Case& c : cases)
        {
            if (spot >= spots.size())
            {
                t.check(false, name, "a wall for each kind");
                break;
            }
            const float               s = 0.7f + 0.08f * static_cast<float>(i++);
            const ResetCvar           strength{*c.strength, s};
            const int                 carved = blastcarve::stats().carved;
            const blastcarve::Outcome o      = blastAs(spots[spot++],
                                                       c.classname,
                                                       c.player    ? player
                                                       : c.monster ? monster
                                                                   : nullptr,
                                                       120.f);
            const blastcarve::Stats&  st     = blastcarve::stats();
            blastcarve::Plan          p;
            const bool                planned = blastcarve::lastPlan(p);
            Con_Printf("geomodx: kinds -- %s: %s, strength %.2f, radius %.1f (%s)\n",
                       c.classname,
                       blastcarve::kindName(st.lastKind),
                       static_cast<double>(s),
                       st.lastRadius,
                       blastcarve::outcomeName(o));
            t.check(o == blastcarve::Outcome::Queued && st.carved == carved + 1 && st.lastKind == c.want,
                    name,
                    va("%s carved as %s", c.classname, blastcarve::kindName(c.want)));
            t.check(glm::abs(st.lastRadius - 40.0 * static_cast<double>(s)) < 0.01 && planned &&
                        glm::abs(p.radius - st.lastRadius) < 0.01,
                    name,
                    va("%s: its crater 40 x its strength %.2f", blastcarve::kindName(c.want), static_cast<double>(s)));
        }
        // A kind at 0 carves nothing; the game's own T_RadiusDamage routes a vore's ball as one.
        if (spot + 1 < spots.size())
        {
            {
                const ResetCvar           zero{vr_blastkind_rocket, 0.f};
                const int                 b0 = brushes::count();
                const blastcarve::Outcome o  = blastAs(spots[spot++], "missile", player, 120.f);
                t.check(o == blastcarve::Outcome::Small && brushes::count() == b0,
                        name,
                        "a rocket at strength 0 carves nothing");
            }
            const ResetCvar           vore{vr_blastkind_vore, 1.5f};
            const blastcarve::Outcome o = blastAs(spots[spot++], "shal_missile", monster, 40.f, "T_RadiusDamage");
            t.check(o == blastcarve::Outcome::Queued && blastcarve::stats().lastKind == Kind::VoreBall &&
                        glm::abs(blastcarve::stats().lastRadius - 20.0) < 0.01,
                    name,
                    va("T_RadiusDamage: a vore's 40-damage ball carves a 20-unit crater (%s, %s, %.1f)",
                       blastcarve::outcomeName(o),
                       blastcarve::kindName(blastcarve::stats().lastKind),
                       blastcarve::stats().lastRadius));
        }
        ED_Free(monster);
    }
    else if (!strcmp(phase, "material"))
    {
        // The walls' materials read off their textures; the same rocket at a metal wall and at a softer one: the
        // metal's crater smaller and shallower.
        // (from wall 20 on: kinds' craters are on 4..17)
        constexpr za::SizeT first = 20;
        int                 counts[static_cast<int>(Material::Count)]{};
        int                 metal = -1, soft = -1, read = 0;
        za::Vector<int>     mats; // (each wall's material with room behind it; -1: none)
        for (za::SizeT i = 0; i < spots.size(); ++i)
        {
            mats.pushBack(-1);
        }
        for (za::SizeT i = first; i < spots.size(); ++i)
        {
            char tex[16];
            if (!geomod::textureAt(spots[i].hit, spots[i].normal, tex))
            {
                continue;
            }
            ++read;
            const Material m = blastcarve::materialOf(tex);
            ++counts[static_cast<int>(m)];
            // (a candidate: a plain wall)
            mats[i] = plainWall(spots[i], player, tex) ? static_cast<int>(m) : -1;
            Con_Printf("geomodx: material -- wall %d: \"%s\" %s\n", static_cast<int>(i), tex, blastcarve::materialName(m));
        }
        // A metal wall and a softer one far apart (one's carve promotes the world well round it): dirt first, then any
        // named material, then an unknown texture.
        const auto softRank = [](int m)
        {
            return m == static_cast<int>(Material::Dirt)      ? 3
                   : m == static_cast<int>(Material::Unknown) ? 1
                   : m > 0 && m != static_cast<int>(Material::Metal)
                       ? 2
                       : 0;
        };
        for (za::SizeT i = first; i < spots.size(); ++i)
        {
            for (za::SizeT j = first; j < spots.size(); ++j)
            {
                if (mats[i] == static_cast<int>(Material::Metal) && softRank(mats[j]) > 0 &&
                    glm::length(spots[i].hit - spots[j].hit) >= 400.0 &&
                    (soft < 0 || softRank(mats[j]) > softRank(mats[static_cast<za::SizeT>(soft)])))
                {
                    metal = static_cast<int>(i);
                    soft  = static_cast<int>(j);
                }
            }
        }
        Con_Printf("geomodx: material -- %d of %d walls read: %d metal, %d stone, %d brick, %d rock, %d wood, %d dirt, %d unknown\n",
                   read,
                   static_cast<int>(spots.size() - first),
                   counts[1],
                   counts[2],
                   counts[3],
                   counts[4],
                   counts[5],
                   counts[6],
                   counts[0]);
        t.check(spots.size() > first && read >= static_cast<int>(spots.size() - first) * 9 / 10,
                name,
                "the walls' textures read");
        if (t.check(metal >= 0 && soft >= 0, name, "a metal wall and a softer one"))
        {
            char softTex[16];
            (void)geomod::textureAt(spots[static_cast<za::SizeT>(soft)].hit, spots[static_cast<za::SizeT>(soft)].normal, softTex);
            const Material  sm = blastcarve::materialOf(softTex);
            const ResetCvar on{vr_blastmat, 1.f}, metalScale{vr_blastmat_metal, 0.5f}, rocket{vr_blastkind_rocket, 1.f};
            // (the softer wall as dirt: 1.5x; an unknown texture stays 1x)
            cvar_t*                   softCvar = sm == Material::Dirt    ? &vr_blastmat_dirt
                                                 : sm == Material::Stone ? &vr_blastmat_stone
                                                 : sm == Material::Brick ? &vr_blastmat_brick
                                                 : sm == Material::Rock  ? &vr_blastmat_rock
                                                 : sm == Material::Wood  ? &vr_blastmat_wood
                                                                         : nullptr;
            const ResetCvar           softScale{softCvar ? *softCvar : vr_blastmat_dirt, 1.5f};
            const Spot&               a  = spots[static_cast<za::SizeT>(metal)];
            const Spot&               b  = spots[static_cast<za::SizeT>(soft)];
            const blastcarve::Outcome ob = blastAs(b, "missile", player, 120.f); // (the softer first)
            const double              rb = blastcarve::stats().lastRadius;
            const Material            mb = blastcarve::stats().lastMaterial;
            char                      tb[16];
            q_strlcpy(tb, blastcarve::stats().lastTexture, sizeof(tb));
            const blastcarve::Outcome oa = blastAs(a, "missile", player, 120.f);
            const double              ra = blastcarve::stats().lastRadius;
            const Material            ma = blastcarve::stats().lastMaterial;
            const double              da = depthAt(a, player), db = depthAt(b, player);
            Con_Printf(
                "geomodx: material -- the same rocket: %s wall %d radius %.1f depth %.1f (%s); %s wall %d \"%s\" radius "
                "%.1f depth %.1f (%s)\n",
                blastcarve::materialName(ma),
                metal,
                ra,
                da,
                blastcarve::outcomeName(oa),
                blastcarve::materialName(mb),
                soft,
                tb,
                rb,
                db,
                blastcarve::outcomeName(ob));
            t.check(oa == blastcarve::Outcome::Queued && ob == blastcarve::Outcome::Queued, name, "both carved");
            t.check(ma == Material::Metal && glm::abs(ra - 20.0) < 0.01,
                    name,
                    "the metal wall's crater half a rocket's (0.5x)");
            t.check(rb > ra * 1.5, name, "the softer wall's crater bigger");
            t.check(da > 0.0 && db > da + 4.0, name, "the softer wall's crater deeper");
        }
    }
    else if (!strcmp(phase, "ad"))
    {
        // AD support: Arcane Dimensions' own radius damage (ad_T_RadiusDamage) carves, its rocket an AD rocket.
        za::SizeT spot = 0;
        while (spot < spots.size() && !insideMap(spots[spot].hit - spots[spot].normal * 48.0))
        {
            ++spot;
        }
        if (t.check(spot < spots.size(), name, "a wall on the AD map"))
        {
            const ResetCvar           mats{vr_blastmat, 0.f};
            const int                 carved = blastcarve::stats().carved;
            const blastcarve::Outcome o      = blastAs(spots[spot], "proj_rocket", player, 120.f, "ad_T_RadiusDamage");
            const blastcarve::Stats&  st     = blastcarve::stats();
            Con_Printf("geomodx: ad -- wall %d \"%s\": %s, %s, radius %.1f\n",
                       static_cast<int>(spot),
                       st.lastTexture,
                       blastcarve::outcomeName(o),
                       blastcarve::kindName(st.lastKind),
                       st.lastRadius);
            t.check(o == blastcarve::Outcome::Queued && st.carved == carved + 1, name, "AD's radius damage carved");
            t.check(st.lastKind == Kind::AdRocket, name, "as an AD rocket");
            t.check(open(spots[spot].hit - spots[spot].normal * 4.0), name, "the wall open 4 units in");
        }
    }
    else
    {
        return false;
    }
    return true;
}

// texmarksmat (vr_geomodtex.hpp): wall A's texture marked as the Texture Tweaks window marks it, wall B's from the
// console, in a test file; then carved. Its phases: texmat (A and B found), texmatrows (A marked), texmatcheck.
struct TexmatState
{
    int                  a{-1}, b{-1};
    char                 texA[16]{}, texB[16]{};
    blastcarve::Material mat{blastcarve::Material::Wood}; // (A's marked material: not its name's)
    za::String           savedFile;
};
TexmatState texmat; // seat-shared: a test's state

[[nodiscard]] bool fileHasLine(const char* want)
{
    char       path[MAX_OSPATH];
    za::String text;
    if (!files::readText(files::quakevrWritePath(geomodtex::fileName(), path, sizeof(path)), text))
    {
        return false;
    }
    bool found = false;
    files::forLines(za::StringView{text.cStr()},
                    [&](const za::StringView l) { found = found || l == za::StringView{want}; });
    return found;
}

[[nodiscard]] bool about(const double a, const double b)
{
    return glm::abs(a - b) < 0.01;
}

bool texmatCase(const char* phase, edict_t* player, testkit::Tally& t, const char* name)
{
    using blastcarve::Material;
    if (!strcmp(phase, "texmat"))
    {
        texmat.savedFile = za::String{vr_geomod_tex_file.string};
        Cvar_Set("vr_geomod_tex_file", "data/geomod_textures_test.txt");
        geomodtex::load();
        texmat.a = texmat.b = -1;
        for (za::SizeT i = 0; i < spots.size(); ++i)
        {
            char tex[16];
            if (!plainWall(spots[i], player, tex))
            {
                continue;
            }
            if (texmat.a < 0)
            {
                texmat.a = static_cast<int>(i);
                q_strlcpy(texmat.texA, tex, sizeof(texmat.texA));
            }
            else if (q_strcasecmp(tex, texmat.texA) &&
                     glm::length(spots[i].hit - spots[static_cast<za::SizeT>(texmat.a)].hit) > 320.0)
            {
                texmat.b = static_cast<int>(i);
                q_strlcpy(texmat.texB, tex, sizeof(texmat.texB));
                break;
            }
        }
        if (!t.check(texmat.a >= 0 && texmat.b >= 0, name, "two plain walls of different textures far apart"))
        {
            return true;
        }
        (void)geomodtex::set(texmat.texA, geomodtex::Marks{}); // (a last run's marks gone)
        (void)geomodtex::set(texmat.texB, geomodtex::Marks{});
        texmat.mat = blastcarve::namedMaterial(texmat.texA) == Material::Wood ? Material::Stone : Material::Wood;
        Con_Printf("geomodx: texmat -- wall A %d \"%s\" (%s), wall B %d \"%s\" (%s); A to be %s\n",
                   texmat.a,
                   texmat.texA,
                   blastcarve::materialName(blastcarve::namedMaterial(texmat.texA)),
                   texmat.b,
                   texmat.texB,
                   blastcarve::materialName(blastcarve::namedMaterial(texmat.texB)),
                   blastcarve::materialName(texmat.mat));
    }
    else if (!strcmp(phase, "texmatrows"))
    {
        geomodtex::Marks m = geomodtex::marksOf(texmat.texA);
        t.check(m.material == -1 && m.size == 1.f, name, "its marks: Auto, x1");
        m.material = static_cast<int>(texmat.mat);
        m.size     = 1.5f;
        m.debris   = 0.f;
        m.weight   = 2.f;
        t.check(geomodtex::set(texmat.texA, m), name, "marked and written");
    }
    else if (!strcmp(phase, "texmatcheck"))
    {
        if (!t.check(texmat.a >= 0 && texmat.b >= 0, name, "texmat ran"))
        {
            return true;
        }
        const ResetCvar        on{vr_blastmat, 1.f}, rocket{vr_blastkind_rocket, 1.f}, insides{vr_geomod_insides, 1.f};
        const geomodtex::Marks m = geomodtex::marksOf(texmat.texA);
        t.check(m.material == static_cast<int>(texmat.mat) && about(m.size, 1.5) && about(m.debris, 0.0) &&
                    about(m.weight, 2.0) && about(m.resist, 1.0),
                name,
                "A's texture marked");
        char want[96];
        q_snprintf(want,
                   sizeof(want),
                   "%s material %s size 1.50 debris 0.00 weight 2.00",
                   texmat.texA,
                   blastcarve::materialName(texmat.mat));
        t.check(fileHasLine(want), name, va("the test file has \"%s\"", want));
        t.check(strstr(geomodtex::statusLine(texmat.texA, 0), "marked") != nullptr,
                name,
                va("its status says it is marked (%s)", geomodtex::statusLine(texmat.texA, 0)));
        // Carved: the marked material and the size on it.
        const Spot&  a               = spots[static_cast<za::SizeT>(texmat.a)];
        const double wantA           = za::min(40.0 * static_cast<double>(blastcarve::materialScale(texmat.mat)) * 1.5,
                                               static_cast<double>(vr_geomod_blast_radius_max.value));
        const blastcarve::Outcome oa = blastAs(a, "missile", player, 120.f);
        const blastcarve::Stats&  st = blastcarve::stats();
        Con_Printf("geomodx: texmat -- A \"%s\": %s, %s, radius %.2f (want %.2f)\n",
                   st.lastTexture,
                   blastcarve::outcomeName(oa),
                   blastcarve::materialName(st.lastMaterial),
                   st.lastRadius,
                   wantA);
        t.check(oa == blastcarve::Outcome::Queued && !q_strcasecmp(st.lastTexture, texmat.texA), name, "A carved");
        t.check(st.lastMaterial == texmat.mat, name, "A breaks as its marked material");
        t.check(about(st.lastRadius, wantA), name, "A's crater its material's x1.5");
        t.check(carveobs::view().carve.countFor(texmat.texA, 40.f) == 0 &&
                    carveobs::view().carve.countFor(texmat.texB, 40.f) > 0,
                name,
                "A's craters throw no rubble, B's do");
        const char* inside = geomod::insideTexture(texmat.texA);
        t.check(inside && strstr(inside, texmat.mat == Material::Wood ? "wood" : "stone") != nullptr,
                name,
                va("A's inside its marked material's (%s)", inside ? inside : "none"));
        const float density = geomoddoors::textureDensity(texmat.texA);
        t.check(about(density, texmat.mat == Material::Wood ? 2.0 : 8.8),
                name,
                va("a door of A twice its material's weight (%.2f)", static_cast<double>(density)));
        // B from the console: resistance 2 -- a weak blast carves nothing, a strong one half its crater.
        Cmd_ExecuteString(va("vr_geomod_tex %s resist 2", texmat.texB), src_command);
        t.check(about(geomodtex::marksOf(texmat.texB).resist, 2.0), name, "vr_geomod_tex marked B's resistance");
        const Spot&  b      = spots[static_cast<za::SizeT>(texmat.b)];
        const double scaleB = static_cast<double>(blastcarve::materialScale(blastcarve::materialOf(texmat.texB)));
        const int    carved = st.carved;
        const blastcarve::Outcome weak = blastAs(b, "missile", player, 60.f);
        t.check(weak == blastcarve::Outcome::Small && st.carved == carved,
                name,
                va("a weak blast at B carves nothing (%s)", blastcarve::outcomeName(weak)));
        const blastcarve::Outcome strong = blastAs(b, "missile", player, 240.f);
        Con_Printf("geomodx: texmat -- B \"%s\": weak %s, strong %s radius %.2f (want %.2f)\n",
                   st.lastTexture,
                   blastcarve::outcomeName(weak),
                   blastcarve::outcomeName(strong),
                   st.lastRadius,
                   40.0 * scaleB);
        t.check(strong == blastcarve::Outcome::Queued && about(st.lastRadius, 40.0 * scaleB),
                name,
                "a strong blast at B half its crater");
        // The file read back; reset by its command.
        geomodtex::load();
        const geomodtex::Marks back = geomodtex::marksOf(texmat.texA);
        t.check(back.material == m.material && about(back.size, m.size) &&
                    about(geomodtex::marksOf(texmat.texB).resist, 2.0),
                name,
                "the marks read back from the file");
        Cmd_ExecuteString(va("vr_geomod_tex_reset %s", texmat.texA), src_command);
        t.check(geomodtex::marksOf(texmat.texA).material < 0 && !fileHasLine(want) && geomodtex::count() == 1,
                name,
                "Back to Its Material's: A's line gone, B's kept");
        Cvar_Set("vr_geomod_tex_file", texmat.savedFile.cStr());
        geomodtex::load();
    }
    else
    {
        return false;
    }
    return true;
}

// geomodcap: the brushes' cost so far: how many, of how many, their edicts and slots, the reserve's and the lightmap's
// megabytes, the reserve's growths.
void capReport(const char* name)
{
    brushes::ReserveStats rs;
    brushes::reserveStats(rs);
    int edicts = 0;
    for (int i = 1; i < qcvm->num_edicts; ++i)
    {
        edicts += EDICT_NUM(i)->free ? 0 : 1;
    }
    Con_Printf(
        "geomodx: cap %s -- %d brushes of %d, %d edicts, %d boxes, slots %d (%.1f MB, %d B each) of %d, "
        "lightmap %.1f MB, models' room %d, grown %d (%.0f ms)\n",
        name,
        brushes::count(),
        brushes::capacity(),
        edicts,
        geomod::boxCount(),
        rs.slots,
        static_cast<double>(rs.slots) * rs.slotBytes / 1048576.0,
        rs.slotBytes,
        rs.maxSlots,
        rs.lightmapBytes / 1048576.0,
        rs.modelRoom,
        rs.grown,
        rs.grownMs);
}

// geomodcap: `n` blasts round the walls (spot after spot, each moved along its wall by a fixed pseudo-random step: new
// craters and craters cut again), each carved at once; the outcomes, then capReport.
void capFill(testkit::Tally& t, const char* name, int from, int n)
{
    int    outcomes[static_cast<int>(blastcarve::Outcome::Count)]{};
    double worst = 0.0, total = 0.0;
    for (int k = from; k < from + n && !spots.empty(); ++k)
    {
        za::U32    seed = static_cast<za::U32>(k) * 2654435761u ^ 0x9e3779b9u; // (blast k's own: a later call goes on)
        const auto next = [&seed]()
        {
            seed = seed * 1664525u + 1013904223u;
            return static_cast<double>((seed >> 8) & 0xffffu) / 65535.0 * 2.0 - 1.0;
        };
        const Spot& s                = spots[static_cast<za::SizeT>(k) % spots.size()];
        glm::dvec3  u                = glm::cross(s.normal, glm::dvec3{0.0, 0.0, 1.0});
        u                            = glm::length(u) > 0.1 ? glm::normalize(u) : glm::dvec3{1.0, 0.0, 0.0};
        const double              du = next() * 112.0, dz = next() * 40.0;
        const glm::dvec3          at = s.hit + u * du + glm::dvec3{0.0, 0.0, dz};
        const double              t0 = Sys_DoubleTime();
        const blastcarve::Outcome o  = blastAt(at, s.normal, 120.f);
        const double              ms = (Sys_DoubleTime() - t0) * 1000.0;
        outcomes[static_cast<int>(o)]++;
        worst = za::max(worst, ms);
        total += ms;
    }
    Con_Printf("geomodx: cap %s -- %d blasts, %.0f ms (worst %.1f); outcomes:", name, n, total, worst);
    for (int i = 0; i < static_cast<int>(blastcarve::Outcome::Count); ++i)
    {
        if (outcomes[i])
        {
            Con_Printf(" %s %d", blastcarve::outcomeName(static_cast<blastcarve::Outcome>(i)), outcomes[i]);
        }
    }
    Con_Printf("\n");
    capReport(name);
    t.check(!spots.empty(), name, "walls to blast");
    t.check(outcomes[static_cast<int>(blastcarve::Outcome::Queued)] > 0, name, "blasts carved");
    t.check(brushes::count() <= brushes::capacity(), name, "the brushes within the room");
}

// geomodcap: the frames' median CPU time now (the last 64), and capReport.
void capStat(testkit::Tally& t, const char* name)
{
    za::Vector<double> cpu;
    for (int k = 0; k < 64; ++k)
    {
        profile::FrameSample s;
        if (profile::frameSample(k, s))
        {
            cpu.pushBack(static_cast<double>(s.cpuMs));
        }
    }
    za::quickSort(cpu.begin(), cpu.end());
    Con_Printf("geomodx: cap %s -- frame cpu median %.2f ms (%d frames)\n",
               name,
               cpu.empty() ? 0.0 : cpu[cpu.size() / 2],
               static_cast<int>(cpu.size()));
    capReport(name);
    t.check(!cpu.empty(), name, "frames sampled");
}

QVR_DEBUG_CMD void test_f()
{
    if (!sv.active || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_geomodx_test <phase> (a local game)\n");
        return;
    }
    const progs::ServerVm vm;
    const char*           phase = Cmd_Argv(1);
    char                  name[64];
    q_snprintf(name, sizeof(name), "geomodx_%s", phase);
    if (!strcmp(phase, "dig") && Cmd_Argc() > 2)
    {
        q_snprintf(name,
                   sizeof(name),
                   "geomodx_dig_%s%s%s",
                   Cmd_Argv(2),
                   Cmd_Argc() > 3 ? "_" : "",
                   Cmd_Argc() > 3 ? Cmd_Argv(3) : ""); // (each its own verdict)
    }
    if (!strcmp(phase, "perfcheck") && Cmd_Argc() > 2)
    {
        q_snprintf(name, sizeof(name), "geomodx_perf_%s", Cmd_Argv(2)); // (each check its own verdict)
    }
    if (!strcmp(phase, "soakcheck") && Cmd_Argc() > 2)
    {
        q_snprintf(name, sizeof(name), "geomodx_soak_%s", Cmd_Argv(2)); // (each check its own verdict)
    }
    if ((!strcmp(phase, "capfill") || !strcmp(phase, "capstat")) && Cmd_Argc() > 2)
    {
        q_snprintf(name, sizeof(name), "geomodx_%s_%s", phase, Cmd_Argv(2)); // (geomodcap: each count its own verdict)
    }
    if (!strncmp(phase, "save", 4)) // (geomodsave: savego1, savemid1_3, saveload1_3: each case its own verdict)
    {
        q_snprintf(name,
                   sizeof(name),
                   "geomodx_%s%s%s%s%s%s",
                   phase,
                   Cmd_Argc() > 2 ? Cmd_Argv(2) : "",
                   Cmd_Argc() > 3 ? "_" : "",
                   Cmd_Argc() > 3 ? Cmd_Argv(3) : "",
                   Cmd_Argc() > 4 ? "_" : "",
                   Cmd_Argc() > 4 ? Cmd_Argv(4) : ""); // (a 4th: the case's tag)
    }
    testkit::Tally t;
    if (!strcmp(phase, "perfcheck"))
    {
        if (perfCheck(t))
            t.verdict(name);
        return;
    }
    const int seat   = Cmd_LocalSeat();
    edict_t*  player = progs::placementPlayer(seat);
    // The loading-notice regression runs before the first loopback connection.
    // Only that explicit solo fixture can use the unoccupied player edict.
    if (!strcmp(phase, "perf") && !strcmp(Cmd_Argv(2), "triple") && !strcmp(Cmd_Argv(3), "prejoin"))
    {
        const bool prejoin = seat == 0 && svs.maxclients == 1 && !player && !svs.clients[0].active;
        t.check(prejoin, name, "solo map before signon");
        player = prejoin ? progs::playerBySlot(0) : nullptr;
    }
    if (!player)
    {
        t.check(false, name, "a player");
        t.verdict(name);
        return;
    }
    // (geomodperf2: also when they are another map's: geomodperf_test's second vrstart round fired at e1m1's walls)
    if (strcmp(phase, "find") && strcmp(phase, "plan") && strcmp(phase, "soakcheck") && strcmp(phase, "ahead") &&
        strcmp(phase, "late") && strcmp(phase, "body") && strcmp(phase, "settle") && strcmp(phase, "startoff") &&
        strcmp(phase, "blastview") && strcmp(phase, "inworld") && (spots.empty() || strcmp(spotsMap, sv.name)))
    {
        findSpots(player); // (a phase run alone)
    }
    if (!strcmp(phase, "startoff"))
    {
        // geomodflag: vr_geomod 0 since the map's start: its brushes never classified (no job on the
        // pool). Before any other phase: findSpots' sky test classifies them.
        t.check(!geomod::enabled(), name, "the destructible world off (vr_geomod 0)");
        t.check(!geomod::classified(), name, "off: the map's brushes not classified at its start (no job)");
        t.check(geomod::boxCount() == 0, name, "off: no carved box");
    }
    else if (!strcmp(phase, "master"))
    {
        // geomodflag: vr_geomod 0: a blast carves nothing; the switch on for one blast carves it; off again, the next
        // carves nothing.
        t.check(!geomod::enabled(), name, "the destructible world off");
        const int      b0 = brushes::count(), boxes0 = geomod::boxCount();
        const unsigned v0 = geomod::version();
        blastcarve::resetStats();
        const blastcarve::Outcome o = blastAt(spots[5].hit, spots[5].normal, 120.f);
        t.check(o == blastcarve::Outcome::Off && blastcarve::pending() == 0, name, "off: the blast says so, none queued");
        t.check(brushes::count() == b0 && geomod::boxCount() == boxes0 && geomod::version() == v0,
                name,
                "off: nothing carved (no brush, no box, the boxes' version the same)");
        t.check(open(spots[5].hit + spots[5].normal * 4.0) && !open(spots[5].hit - spots[5].normal * 4.0),
                name,
                "off: the wall still whole");
        Cvar_SetValueQuick(&vr_geomod, 1.f);
        const blastcarve::Outcome on = blastAt(spots[6].hit, spots[6].normal, 120.f);
        Cvar_SetValueQuick(&vr_geomod, 0.f);
        t.check(on == blastcarve::Outcome::Queued && geomod::boxCount() > boxes0 && brushes::count() > b0,
                name,
                "on: the same blast carves (a box, pieces)");
        const int                 b1    = brushes::count();
        const blastcarve::Outcome again = blastAt(spots[7].hit, spots[7].normal, 120.f);
        t.check(again == blastcarve::Outcome::Off && brushes::count() == b1, name, "off again: the next blast carves nothing");
        Con_Printf("geomodx: master -- off %s, on %s (boxes %d -> %d), off again %s\n",
                   blastcarve::outcomeName(o),
                   blastcarve::outcomeName(on),
                   boxes0,
                   geomod::boxCount(),
                   blastcarve::outcomeName(again));
    }
    else if (!strcmp(phase, "rocketoff"))
    {
        // geomodflag: the rocket phase's real rocket and grenade with vr_geomod 0 -- both blasts reached the carve
        // (T_RadiusDamage) and carved nothing.
        const blastcarve::Stats& st = blastcarve::stats();
        Con_Printf("geomodx: rocketoff -- %d carved, %d off, brushes %d -> %d, boxes %d\n",
                   st.carved,
                   st.outcomes[static_cast<int>(blastcarve::Outcome::Off)],
                   brushesBefore,
                   brushes::count(),
                   geomod::boxCount());
        t.check(st.outcomes[static_cast<int>(blastcarve::Outcome::Off)] >= 2, name, "both blasts went off (T_RadiusDamage)");
        t.check(st.carved == 0 && brushes::count() == brushesBefore && geomod::boxCount() == 0,
                name,
                "off: neither carved (no brush, no box)");
        t.check(!open(spots[0].hit - spots[0].normal * 4.0), name, "off: the wall whole at the rocket's hit");
    }
    else if (!strcmp(phase, "find"))
    {
        // (`find <n>`: a map with fewer walls than e1m1's 34: vrstart's 12)
        const int want = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 34;
        findSpots(player);
        Con_Printf("geomodx: %d walls to blast\n", static_cast<int>(spots.size()));
        t.check(static_cast<int>(spots.size()) >= want, name, va("%d walls 160 apart, no sky near", want));
    }
    else if (!strcmp(phase, "plan"))
    {
        const glm::dvec3       hit{100.0, 200.0, 50.0}, n{0.0, 1.0, 0.0};
        const blastcarve::Plan a = blastcarve::plan(hit, n, 40.0, 0.6), b = blastcarve::plan(hit, n, 40.0, 0.6);
        const blastcarve::Plan c      = blastcarve::plan(hit + glm::dvec3{16.0, 0.0, 0.0}, n, 40.0, 0.6);
        const blastcarve::Plan smooth = blastcarve::plan(hit, n, 40.0, 0.0);
        bool                   same   = a.facets.size() == b.facets.size() && a.seed == b.seed;
        for (za::SizeT i = 0; same && i < a.facets.size(); ++i)
        {
            same = a.facets[i].n == b.facets[i].n && a.facets[i].d == b.facets[i].d;
        }
        t.check(same, name, "the same blast, the same crater");
        bool other = c.seed != a.seed;
        t.check(other, name, "another place, another crater");
        bool inside = true, rough = false;
        for (za::SizeT i = 0; i < a.facets.size(); ++i)
        {
            inside = inside && a.facets[i].d - glm::dot(a.facets[i].n, a.centre) > 4.0;
            rough  = rough || glm::abs(a.facets[i].d - smooth.facets[i].d) > 1.0;
        }
        t.check(inside, name, "every facet holds the centre inside");
        t.check(rough, name, "roughness moves the facets");
        const blastcarve::Plan small = blastcarve::plan(hit, n, 16.0, 0.6), big = blastcarve::plan(hit, n, 72.0, 0.6);
        t.check(small.facets.size() == 12 && big.facets.size() == 24 && a.facets.size() == 16,
                name,
                "12 facets for a small blast, 16 a rocket's, 24 a big one");
        t.check(a.shape.radius >= 40.0 && a.shape.radius < 80.0, name, "its reach holds the crater");
        Con_Printf("geomodx: plan -- %d facets, reach %.1f (radius 40), seed %08x\n",
                   static_cast<int>(a.facets.size()),
                   a.shape.radius,
                   a.seed);
    }
    else if (!strcmp(phase, "det1") || !strcmp(phase, "det2"))
    {
        const bool                first = !strcmp(phase, "det1");
        const int                 b0    = brushes::count();
        const Spot&               s     = spots[1];
        const blastcarve::Outcome o     = blastAt(s.hit, s.normal, 120.f);
        t.check(o == blastcarve::Outcome::Queued, name, "the blast carves");
        const unsigned long long h = brushHash();
        Con_Printf("geomodx: %s -- %d brushes (%d before), hash %016llx\n", phase, brushes::count(), b0, h);
        t.check(brushes::count() > b0, name, "pieces made");
        if (first)
        {
            detHash  = h;
            detCount = brushes::count();
        }
        else
        {
            t.check(h == detHash && brushes::count() == detCount, name, "the same pieces as before the map's load");
        }
    }
    else if (!strcmp(phase, "rocket"))
    {
        const auto block = brushes::box(glm::dvec3{-16.0}, glm::dvec3{16.0}, "wall");
        bool       level = true;
        for (const glm::dvec3 n : {glm::dvec3{0.6, 0, 0.8}, glm::dvec3{0, -0.6, -0.8}, glm::dvec3{1, 0, 0}})
        {
            const auto cut = deform::clipKeepInside(block, n, 0.0, geomod::insideNames[3]);
            level          = level && !cut.faces.empty() && cut.faces.back().vAxis == glm::dvec3{0, 0, -1} &&
                             cut.faces.back().vOffset == 0.0;
        }
        t.check(level, name, "brick courses share world height on the sides, roof and floor of a cut");
        blastcarve::resetStats();
        thrownBefore    = carveobs::view().carve.thrownCount();
        brushesBefore   = brushes::count();
        edict_t* rocket = fireMissile(player, "W_FireRocket");
        edict_t* nade   = fireMissile(player, "W_FireGrenade");
        t.check(rocket != nullptr && nade != nullptr, name, "a rocket and a grenade fired");
        if (rocket)
        {
            // Stop the centre one unit short of the wall, then three. Both owners must
            // hit in the first case and clear the second. A point clears both.
            const auto clearance = [&](float distance)
            {
                glm::vec3 a{spots[0].hit + spots[0].normal * 16.0};
                glm::vec3 b{spots[0].hit + spots[0].normal * static_cast<double>(distance)};
                return SV_Move(&a.x, rocket->v.mins, rocket->v.maxs, &b.x, MOVE_MISSILE, rocket);
            };
            const auto checkSize = [&]
            {
                const trace_t nearWall = clearance(1.f), clear = clearance(3.f);
                return !nearWall.startsolid && nearWall.fraction < 1.f && nearWall.ent == qcvm->edicts &&
                       !clear.startsolid && clear.fraction == 1.f;
            };
            t.check(checkSize(), name, "player rocket hits at one unit of clearance and passes at three");
            const auto owner = rocket->v.owner;
            rocket->v.owner  = 0;
            t.check(checkSize(), name, "non-player rocket uses the same clearance");
            rocket->v.owner = owner;
            // Two runtime solids, just like the lips of a carved opening. A line
            // clears both slits, but the swept rocket needs four units of space.
            const auto slit = [&](double halfGap, bool pass)
            {
                const glm::dvec3 mid = spots[0].hit + spots[0].normal * 24.0;
                const int        top = brushes::create(
                    brushes::box(mid + glm::dvec3{-4, -4, halfGap}, mid + glm::dvec3{4, 4, 12}, "base"));
                const int bottom = brushes::create(
                    brushes::box(mid + glm::dvec3{-4, -4, -12}, mid + glm::dvec3{4, 4, -halfGap}, "base"));
                glm::vec3     a{mid + spots[0].normal * 12.0}, b{mid - spots[0].normal * 12.0};
                const trace_t shot          = SV_Move(&a.x, rocket->v.mins, rocket->v.maxs, &b.x, MOVE_MISSILE, rocket);
                const bool    openLine      = line(glm::dvec3{a}, glm::dvec3{b}, rocket).fraction == 1.f;
                const bool    removedTop    = top && brushes::remove(top);
                const bool    removedBottom = bottom && brushes::remove(bottom);
                return removedTop && removedBottom && openLine && !shot.startsolid && (shot.fraction == 1.f) == pass;
            };
            t.check(slit(1.5, false), name, "rocket blocked by a three-unit opening");
            t.check(slit(3.0, true), name, "rocket fits through a six-unit opening");
            place(rocket, spots[0].hit + spots[0].normal * 64.0, -spots[0].normal * 1000.0);
        }
        if (nade)
        {
            bool ok = false;
            for (za::SizeT i = 3; i < spots.size() && !ok; ++i)
            {
                const glm::dvec3 at = spots[i].hit + spots[i].normal * 64.0;
                const double     F  = floorUnder(at, player, ok);
                if (ok)
                {
                    nadeAt = glm::dvec3{at.x, at.y, F};
                    place(nade, nadeAt + glm::dvec3{0.0, 0.0, 6.0}, glm::dvec3{0.0});
                    Con_Printf("geomodx: the grenade on the floor before wall %d\n", static_cast<int>(i));
                }
            }
            t.check(ok, name, "a floor before a wall");
        }
    }
    else if (!strcmp(phase, "rocketcheck"))
    {
        const blastcarve::Stats& st = blastcarve::stats();
        Con_Printf(
            "geomodx: rocket and grenade -- %d carved, %d refused, %d brushes made (%d -> %d), %d rubble thrown, "
            "%d live;\ngeomodx: the last crater: promote %.2f ms, cut %.2f ms\n",
            st.carved,
            st.refused,
            brushes::count() - brushesBefore,
            brushesBefore,
            brushes::count(),
            carveobs::view().carve.thrownCount() - thrownBefore,
            carveobs::view().carve.liveCount(),
            st.promoteMs,
            st.cutMs);
        t.check(st.carved == 2, name, "both blasts carved (T_RadiusDamage)");
        t.check(st.refused == 0, name, "none refused");
        t.check(brushes::count() > brushesBefore, name, "pieces made");
        t.check(open(spots[0].hit - spots[0].normal * 4.0), name, "the wall open 4 units in at the rocket's hit");
        t.check(open(nadeAt - glm::dvec3{0.0, 0.0, 4.0}), name, "the floor open 4 units down under the grenade");
        t.check(carveobs::view().carve.thrownCount() > thrownBefore, name, "rubble thrown");
        t.check(carveobs::view().carve.liveCount() > 0 &&
                    carveobs::view().carve.liveCount() <= static_cast<int>(vr_geomod_rubble_max.value),
                name,
                "rubble lying, within the cap");
    }
    else if (!strcmp(phase, "big"))
    {
        // Wall 2, or the next with room behind it: past the map's edge is bedrock (geomodvoid), so a wall at the edge
        // (a listen host's wall 2 on e1m1: 16 units from it) holds no player's box 12 units in; its floor flat (not the
        // grenade's crater).
        za::SizeT k  = 2;
        bool      ok = false;
        double    F  = 0.0;
        for (; k < spots.size(); ++k)
        {
            F = floorUnder(spots[k].hit + spots[k].normal * 24.0, player, ok);
            if (ok && insideMap(spots[k].hit - spots[k].normal * 64.0))
            {
                break;
            }
        }
        k                  = za::min(k, spots.size() - 1);
        const Spot&      s = spots[k];
        const glm::dvec3 foot{s.hit.x, s.hit.y, F + 40.0};
        const ResetCvar  mats{vr_blastmat, 0.f}; // (geomodkinds: the wall's material out of it -- e1m1's metal is 0.5x)
        const float      old = vr_geomod_explosion_scale.value;
        Cvar_SetValueQuick(&vr_geomod_explosion_scale, 2.f);
        const blastcarve::Outcome o = blastAt(foot, s.normal, 120.f);
        Cvar_SetValueQuick(&vr_geomod_explosion_scale, old);
        t.check(ok && o == blastcarve::Outcome::Queued, name, "a big blast at the wall's foot carves");
        const glm::vec3 p{glm::vec3{foot - s.normal * 12.0} + glm::vec3{0.f, 0.f, static_cast<float>(F + 26.0 - foot.z)}};
        t.check(carveobs::view().playerFits(p), name, "a player's box stands 12 units into the old wall");
        Con_Printf("geomodx: big -- radius %.0f at (%.0f %.0f %.0f) facing (%.1f %.1f), %d brushes now\n",
                   blastcarve::radiusFor(240.f),
                   foot.x,
                   foot.y,
                   foot.z,
                   s.normal.x,
                   s.normal.y,
                   brushes::count());
    }
    else if (!strcmp(phase, "off"))
    {
        const Spot& s     = spots[4];
        const int   b0    = brushes::count();
        const int   boxes = geomod::boxCount();
        const float old   = vr_geomod_explosions.value;
        Cvar_SetValueQuick(&vr_geomod_explosions, 0.f);
        const blastcarve::Outcome o = blastAt(s.hit, s.normal, 120.f);
        Cvar_SetValueQuick(&vr_geomod_explosions, old);
        t.check(o == blastcarve::Outcome::Off, name, "off: the blast says so");
        t.check(brushes::count() == b0 && geomod::boxCount() == boxes, name, "off: nothing carved (no brush, no box)");
        t.check(open(s.hit + s.normal * 4.0) && !open(s.hit - s.normal * 4.0), name, "off: the wall still whole");
    }
    else if (!strcmp(phase, "budget"))
    {
        blastcarve::resetStats();
        const int b0      = brushes::count();
        double    promote = 0.0, cut = 0.0, worst = 0.0;
        int       n = 0, outcomes[static_cast<int>(blastcarve::Outcome::Count)]{};
        for (za::SizeT i = 4; i < spots.size() && n < 30; ++i, ++n)
        {
            const blastcarve::Outcome o = blastAt(spots[i].hit, spots[i].normal, 120.f);
            ++outcomes[static_cast<int>(o)];
            if (o == blastcarve::Outcome::Queued)
            {
                promote += blastcarve::stats().promoteMs;
                cut += blastcarve::stats().cutMs;
                worst = glm::max(worst,
                                 glm::max(blastcarve::stats().mergeMs,
                                          glm::max(blastcarve::stats().promoteMs, blastcarve::stats().cutMs)));
            }
        }
        // Three more on one spot, overlapping (16 apart).
        const Spot&      s    = spots[4];
        const glm::dvec3 side = glm::normalize(glm::cross(s.normal, glm::dvec3{0.0, 0.0, 1.0}));
        for (int k = 0; k < 3; ++k)
        {
            ++outcomes[static_cast<int>(blastAt(s.hit + side * (16.0 * k) + glm::dvec3{0.0, 0.0, 8.0 * k}, s.normal, 120.f))];
        }
        const blastcarve::Stats& st = blastcarve::stats();
        Con_Printf(
            "geomodx: budget -- %d blasts: %d carved, %d refused, %d full, %d no surface, %d sky, %d brush model;\ngeomodx: budget -- "
            "brushes %d -> %d of %d (%.1f a crater: %d promoted, %d merged away, %d cut into %d), boxes %d of %d;\ngeomodx: budget -- steps: promote %.2f ms, cut %.2f ms mean, "
            "worst %.2f ms\n",
            n + 3,
            st.carved,
            st.refused,
            outcomes[static_cast<int>(blastcarve::Outcome::Full)],
            outcomes[static_cast<int>(blastcarve::Outcome::NoSurface)],
            outcomes[static_cast<int>(blastcarve::Outcome::Sky)],
            outcomes[static_cast<int>(blastcarve::Outcome::BrushModel)],
            b0,
            brushes::count(),
            brushes::capacity(),
            st.carved ? static_cast<double>(brushes::count() - b0) / st.carved : 0.0,
            st.promoted,
            st.merged,
            st.cut,
            st.made,
            geomod::boxCount(),
            geomod::maxBoxes,
            st.carved ? promote / st.carved : 0.0,
            st.carved ? cut / st.carved : 0.0,
            worst);
        t.check(n == 30, name, "30 walls blasted");
        t.check(st.refused == 0, name, "no carve refused half made");
        t.check(st.carved >= 24, name, "most of them carved");
        t.check(brushes::count() <= brushes::capacity(), name, "within the cap");
        // Every ray from the overlapping craters' middle stops on something (a gap: the void, or the far rooms).
        int              gaps = 0;
        const glm::dvec3 mid  = s.hit + side * 16.0 + s.normal * 4.0;
        for (int k = 0; k < 64; ++k)
        {
            const double     z = 1.0 - 2.0 * (k + 0.5) / 64.0, r = glm::sqrt(1.0 - z * z), a = 2.39996323 * k;
            const glm::dvec3 d{r * glm::cos(a), r * glm::sin(a), z};
            const trace_t    tr = line(mid, mid + d * 8192.0, player);
            gaps += tr.fraction >= 1.f ? 1 : 0;
        }
        t.check(gaps == 0, name, "every ray from the overlapping craters stops on something");
    }
    else if (!strcmp(phase, "perf"))
    {
        perfStart(player, t, name);
    }
    else if (!strcmp(phase, "capfill"))
    {
        // (vr_geomodx_test capfill <total> <from>: blasts from..total-1, so a run's later calls go on)
        const int total = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 30, from = Cmd_Argc() > 3 ? atoi(Cmd_Argv(3)) : 0;
        capFill(t, name, from, za::max(total - from, 0));
    }
    else if (!strcmp(phase, "capstat"))
    {
        capStat(t, name);
    }
    else if (!strcmp(phase, "ahead"))
    {
        // carvefast4: the groups' models a swap's commit takes ready-made from the pool (brushes::aheadStats).
        // `ahead on`: from here each one taken is also merged the plain way and compared; `ahead`: the counts since.
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "on"))
        {
            brushes::aheadCheck(true);
            return; // (no verdict: the later `ahead` gives it)
        }
        const brushes::AheadStats a = brushes::aheadStats();
        Con_Printf(
            "geomodx: ahead -- %d group models taken from the pool, %d merged at the commit, %d checked, %d differed; "
            "%d pieces' bounds from their models checked, %d differed\n",
            a.used,
            a.missed,
            a.checked,
            a.differed,
            a.bounds,
            a.boundsDiffered);
        t.check(a.used > 0, name, "a commit took a group's model merged ahead");
        t.check(a.checked == 0 || a.checked == a.used, name, "every one taken checked");
        t.check(a.differed == 0, name, "each the same model as the plain merge");
        t.check(a.boundsDiffered == 0, name, "each installed piece's bounds from its model the same as from its faces");
        brushes::aheadCheck(false);
    }
    else if (!strcmp(phase, "body"))
    {
        // carvefast5 (4b): a group's Box3D body updated in place when a carve makes its model again (the shapes of the
        // pieces kept stay). `body on`: from here each updated body's shapes are compared with its model's pieces;
        // `body`: the counts.
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "on"))
        {
            box3d::moverUpdateCheck(true);
            return; // (no verdict: the later `body` gives it)
        }
        const box3d::MoverUpdates u = box3d::moverUpdates();
        Con_Printf(
            "geomodx: body -- %d group bodies updated in place: %d shapes kept, %d made, %d destroyed; %d checked, "
            "%d wrong\n",
            u.bodies,
            u.kept,
            u.made,
            u.gone,
            u.checked,
            u.wrong);
        t.check(u.bodies > 0, name, "a group's body was updated in place");
        t.check(u.kept > u.made, name, "most of its shapes kept");
        t.check(u.wrong == 0, name, "each updated body's shapes its model's pieces");
        box3d::moverUpdateCheck(false);
    }
    else if (!strcmp(phase, "late"))
    {
        // carvefast5: the light's slices "still running" when asked to stop (brushlight::trySync: a worker the OS has
        // not scheduled) -- the frame's light step and a crater's steps left for the next frame. `late N`: from here N
        // of every N + 1 tries are made to say so; `late`: the counts since, and none made to from here. What the
        // carve must come out as (the same pieces, the same light) is the caller's check (worldrelight_test.sh).
        if (Cmd_Argc() > 2)
        {
            carveobs::view().setLate(Q_atoi(Cmd_Argv(2)));
            return; // (no verdict: the later `late` gives it)
        }
        int tries = 0, late = 0;
        carveobs::view().lateCounts(tries, late);
        Con_Printf("geomodx: late -- %d of %d stops of the light's slices said still running (put off a frame)\n", late, tries);
        t.check(late > 0, name, "a step was put off");
        t.check(late < tries, name, "and went on");
        carveobs::view().setLate(0);
    }
    else if (!strcmp(phase, "lighteven"))
    {
        // carvelight (after a sweep, its light baked): the craters' cut faces that show -- a point 2 off their middle
        // open now, in the solid the map had, and a point 1 off it in no other brush (a sliver lying on a face hides
        // it) -- are lit as the ones beside them (their middles within 48 units): none
        // black among lit ones, none far brighter than the rest (the bake's fill of a crater: brushlight's
        // craterFill; a deep hole's end is dark as a whole). A face's light: its luxels' mean.
        struct Shown
        {
            glm::dvec3 at{0.0};
            double     light{0.0};
        };
        za::Vector<Shown> shown;
        int               unbaked = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            if (!geomod::isWorldPiece(b.group) || geomod::isEntityPiece(b.group) || b.group == geomod::bedrockGroup)
            {
                return;
            }
            brushes::forEachPolygon(b,
                                    [&](int face, const glm::dvec3* pts, int cnt)
            {
                glm::dvec3 c{0.0};
                for (int k = 0; k < cnt; ++k)
                {
                    c += pts[k] / static_cast<double>(cnt);
                }
                const glm::dvec3 n = b.faces[static_cast<za::SizeT>(face)].normal, o = c + n * 2.0;
                const glm::vec3  q{c + n};
                vec3_t           v{static_cast<float>(o.x), static_cast<float>(o.y), static_cast<float>(o.z)};
                int              compiled = CONTENTS_EMPTY;
                (void)hull::worldSolidAt(o, compiled);
                double mean  = 0.0;
                bool   baked = false;
                if (SV_PointContents(v) != CONTENTS_EMPTY || compiled != CONTENTS_SOLID ||
                    brushes::blocks(q, q, b.id) || !carveobs::view().faceLight(b.id, face, mean, baked))
                {
                    return;
                }
                unbaked += baked ? 0 : 1;
                shown.pushBack(Shown{c, mean});
            });
        });
        za::Vector<double> beside;
        double             sum      = 0.0;
        int                compared = 0, dark = 0, bright = 0;
        for (const Shown& f : shown)
        {
            sum += f.light;
            beside.clear();
            for (const Shown& g : shown)
            {
                if (&g != &f && glm::length(g.at - f.at) <= 48.0)
                {
                    beside.pushBack(g.light);
                }
            }
            if (beside.size() < 3)
            {
                continue;
            }
            za::quickSort(beside.begin(), beside.end());
            const double median   = beside[beside.size() / 2];
            const bool   isDark   = median >= 16.0 && f.light < median * 0.25,
                         isBright = f.light >= 32.0 && f.light > median * 2.5;
            ++compared;
            dark += isDark ? 1 : 0;
            bright += isBright ? 1 : 0;
            if ((isDark || isBright) && dark + bright <= 8)
            {
                Con_Printf("geomodx: lighteven -- the face at %.0f %.0f %.0f: light %.1f, the %d beside it %.1f\n",
                           f.at.x,
                           f.at.y,
                           f.at.z,
                           f.light,
                           static_cast<int>(beside.size()),
                           median);
            }
        }
        const double mean = shown.empty() ? 0.0 : sum / static_cast<double>(shown.size());
        Con_Printf(
            "geomodx: lighteven -- %d crater faces shown (light %.1f), %d with 3 or more beside them: %d under a "
            "quarter of those, %d over 2.5 times them\n",
            static_cast<int>(shown.size()),
            mean,
            compared,
            dark,
            bright);
        t.check(compared >= 20, name, "the sweep's craters show cut faces beside each other");
        t.check(unbaked == 0, name, "every one baked");
        t.check(mean >= 8.0, name, "they are lit");
        t.check(dark * 25 <= compared, name, "at most one in 25 under a quarter of the faces beside it");
        t.check(bright * 25 <= compared, name, "at most one in 25 over 2.5 times them");
    }
    else if (!strcmp(phase, "sweep"))
    {
        if (!sweepStep(t, name))
        {
            return; // (not done: again next frame, no verdict yet)
        }
    }
    else if (!strcmp(phase, "soak"))
    {
        soakStart(t, name);
    }
    else if (!strcmp(phase, "soakcheck"))
    {
        if (!soakCheck(player, t, name))
        {
            return; // (not done: again next frame, no verdict yet)
        }
    }
    else if (!strcmp(phase, "blastat"))
    {
        // geomodfix: one real rocket straight at wall i's middle (geomodrender_test: its crater seen from `view i`)
        const int i = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        blastcarve::resetStats();
        settleState       = Settle{};
        settleState.since = profile::nextFrameSerial();
        edict_t* rocket   = t.check(i >= 0 && i < static_cast<int>(spots.size()), name, "a wall of find's")
                                ? fireMissile(player, "W_FireRocket")
                                : nullptr;
        t.check(rocket != nullptr, name, "a rocket fired");
        if (rocket)
        {
            const Spot& s = spots[static_cast<za::SizeT>(i)];
            place(rocket, s.hit + s.normal * 64.0, -s.normal * 1000.0);
        }
    }
    else if (!strcmp(phase, "blastview"))
    {
        // geomodsquares: one real rocket from the player's eye along the view, turned by [yaw] [pitch] degrees (his
        // notes' setpos and view: the crater where he shot it).
        blastcarve::resetStats();
        settleState     = Settle{};
        edict_t* rocket = fireMissile(player, "W_FireRocket");
        t.check(rocket != nullptr, name, "a rocket fired");
        if (rocket)
        {
            vec3_t ang{player->v.v_angle[0], player->v.v_angle[1], 0.f};
            ang[1] += Cmd_Argc() > 2 ? float(Q_atof(Cmd_Argv(2))) : 0.f;
            ang[0] += Cmd_Argc() > 3 ? float(Q_atof(Cmd_Argv(3))) : 0.f;
            vec3_t f, r, u;
            AngleVectors(ang, f, r, u);
            const glm::dvec3 dir{f[0], f[1], f[2]};
            const glm::dvec3 eye{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.view_ofs[2]};
            const trace_t    tr = worldtrace::serverLine(glm::vec3{eye}, glm::vec3{eye + dir * 4096.0}, player);
            viewHit             = ViewHit{tr.fraction < 1.f, glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]}, dir};
            place(rocket, eye + dir * 16.0, dir * 1000.0);
            char tex[16]{};
            (void)geomod::textureAt(viewHit.at, glm::dvec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]}, tex);
            Con_Printf("geomodx: blastview meets %s (%s -> %s)\n",
                       tex,
                       blastcarve::materialName(blastcarve::materialOf(tex)),
                       geomod::insideTexture(tex));
            Con_Printf("geomodx: blastview from (%.0f %.0f %.0f) along (%.2f %.2f %.2f), the view meets (%.0f %.0f %.0f)\n",
                       eye.x,
                       eye.y,
                       eye.z,
                       dir.x,
                       dir.y,
                       dir.z,
                       viewHit.at.x,
                       viewHit.at.y,
                       viewHit.at.z);
        }
    }
    else if (!strcmp(phase, "inworld"))
    {
        // geomodbridge (after blastview and settle): every piece promoted from the world's own brushes lies in the
        // compiled world's solid (its vertices' middle in a solid leaf, past the map's box aside: bedrock made there),
        // and what the view met opened. vrstart's bridge: a flat leaf under a plank became the carve's whole box (a
        // cube of planks in the air under the bridge, the bridge left whole).
        const qmodel_t* w      = sv.worldmodel;
        int             pieces = 0, outside = 0;
        glm::dvec3      first{0.0};
        brushes::forEach([&](const brushes::Brush& b)
        {
            if (!geomod::isWorldPiece(b.group) || geomod::isEntityPiece(b.group))
            {
                return;
            }
            glm::dvec3 sum{0.0};
            int        n = 0;
            brushes::forEachPolygon(b,
                                    [&](int, const glm::dvec3* pts, int cnt)
            {
                for (int k = 0; k < cnt; ++k)
                {
                    sum += pts[k];
                    ++n;
                }
            });
            if (n == 0 || !w)
            {
                return;
            }
            const glm::dvec3 mid = sum / static_cast<double>(n);
            if (mid.x < w->mins[0] || mid.y < w->mins[1] || mid.z < w->mins[2] || mid.x > w->maxs[0] ||
                mid.y > w->maxs[1] || mid.z > w->maxs[2])
            {
                return; // (bedrock past the map's box)
            }
            ++pieces;
            int contents = CONTENTS_EMPTY;
            (void)hull::worldSolidAt(mid, contents);
            if (contents != CONTENTS_SOLID && contents != CONTENTS_SKY)
            {
                first = outside++ == 0 ? mid : first;
            }
        });
        Con_Printf(
            "geomodx: inworld -- %d world pieces, %d with their middle out of the world's solid (first at %.0f %.0f "
            "%.0f)\n",
            pieces,
            outside,
            first.x,
            first.y,
            first.z);
        t.check(pieces > 0, name, "the blast promoted world pieces");
        t.check(outside == 0, name, "every world piece in the compiled world's solid (none made in the air)");
        t.check(viewHit.hit && open(viewHit.at + viewHit.dir * 4.0), name, "it broke where the view met it (open 4 in)");
    }
    else if (!strcmp(phase, "blastaim"))
    {
        // geomoddraw: one real rocket at what the crosshair is on, from 32 units short of it (into an existing hole:
        // the hitch of a carve in a carved group); settle waits it out and prints its worst frame.
        glm::vec3 from{}, dir{}, at{};
        blastcarve::resetStats();
        settleState       = Settle{};
        settleState.since = profile::nextFrameSerial();
        const bool aimed  = crosshair::target(from, dir, at);
        edict_t* rocket = t.check(aimed, name, "the crosshair has a target") ? fireMissile(player, "W_FireRocket") : nullptr;
        t.check(rocket != nullptr, name, "a rocket fired");
        if (rocket)
        {
            const glm::dvec3 d{glm::normalize(dir)};
            place(rocket, glm::dvec3{at} - d * 32.0, d * 1000.0);
        }
    }
    else if (!strcmp(phase, "settle"))
    {
        // geomodfix: a frame at a time until the blast carved, nothing is left to carve and 60 frames passed after
        // (the crater's pieces shown, their slots and groups written), then its verdict.
        const blastcarve::Stats& st   = blastcarve::stats();
        const bool               done = st.carved + st.refused > 0 && blastcarve::pending() == 0;
        settleState.quiet             = done ? settleState.quiet + 1 : 0;
        if (settleState.quiet < 60 && ++settleState.tries < 2000)
        {
            Cbuf_InsertText("wait\nvr_geomodx_test settle\n");
            return; // (not done: again next frame, no verdict yet)
        }
        Con_Printf("geomodx: settle -- %d carved, %d refused, %d pieces, after %d frames\n",
                   st.carved,
                   st.refused,
                   st.pieces,
                   settleState.tries);
        if (settleState.since > 0) // (geomoddraw: the worst frame since the rocket, CPU and its carve's steps)
        {
            double worstCpu = 0.0;
            for (unsigned long long k = settleState.since; k + 8 < profile::nextFrameSerial(); ++k)
            {
                worstCpu = za::max(worstCpu, carveperf::frameCpu(k));
            }
            carveperf::Frame w;
            const double     carveMs = carveperf::worstSince(settleState.since, &w);
            char             steps[256]{};
            int              at = 0;
            for (int i = 0; i < static_cast<int>(carveperf::Step::Count) && at < static_cast<int>(sizeof(steps)); ++i)
            {
                if (w.ms[i] >= 0.05)
                {
                    at += q_snprintf(steps + at,
                                     sizeof(steps) - static_cast<za::SizeT>(at),
                                     " %s %.2f",
                                     carveperf::stepName(static_cast<carveperf::Step>(i)),
                                     w.ms[i]);
                }
            }
            Con_Printf("geomodx: settle -- worst frame CPU %.2f ms; worst carve frame %.2f ms:%s\n", worstCpu, carveMs, steps);
        }
        t.check(st.carved > 0, name, "the blast carved");
        t.check(blastcarve::pending() == 0 && settleState.quiet >= 60, name, "settled (nothing left to carve)");
    }
    else if (!strncmp(phase, "save", 4))
    {
        if (!saveCase(phase, t, name))
        {
            return; // (savegold not done: again next frame, no verdict yet)
        }
    }
    else if (!strcmp(phase, "rubble"))
    {
        Con_Printf("geomodx: rubble -- %d live (%d moving), %d thrown, cap %d\n",
                   carveobs::view().carve.liveCount(),
                   carveobs::view().carve.movingCount(),
                   carveobs::view().carve.thrownCount(),
                   static_cast<int>(vr_geomod_rubble_max.value));
        t.check(carveobs::view().carve.thrownCount() > static_cast<int>(vr_geomod_rubble_max.value),
                name,
                "more thrown than the cap");
        t.check(carveobs::view().carve.liveCount() > 0 &&
                    carveobs::view().carve.liveCount() <= static_cast<int>(vr_geomod_rubble_max.value),
                name,
                "the live rubble capped");
    }
    else if (!strcmp(phase, "rubblegone"))
    {
        Con_Printf("geomodx: rubblegone -- %d live\n", carveobs::view().carve.liveCount());
        t.check(carveobs::view().carve.liveCount() == 0, name, "no rubble left after its life");
    }
    else if (!strcmp(phase, "dig"))
    {
        digCase(player, t, name, Cmd_Argc() > 2 ? Cmd_Argv(2) : "", Cmd_Argc() < 4 || strcmp(Cmd_Argv(3), "loose"));
    }
    else if (!strcmp(phase, "edge"))
    {
        // geomodvoid: a region promoted across the map's +x edge (at the wall nearest it): past the edge all solid
        // (the recovered brushes stop 64 out: before, the void there was emptied), its pieces bedrock, never cut.
        const dmodel_t& w = sv.worldmodel->submodels[0];
        glm::dvec3      from{0.0};
        if (t.check(digStart(player, glm::dvec3{1.0, 0.0, 0.0}, from), name, "a wall facing -x"))
        {
            const double     X = w.maxs[0];
            const glm::dvec3 lo{X - 48.0, from.y - 40.0, from.z - 40.0}, hi{X + 200.0, from.y + 40.0, from.z + 40.0};
            geomod::PromoteStats ps;
            t.check(geomod::promote(lo, hi, ps), name, "the region promoted");
            int solid = 0, samples = 0;
            for (double x = X + 1.0; x < hi.x; x += 16.0)
            {
                for (int k = 0; k < 9; ++k)
                {
                    const glm::vec3 p{float(x), float(from.y + (k % 3 - 1) * 32.0), float(from.z + (k / 3 - 1) * 32.0)};
                    vec3_t          q{p.x, p.y, p.z};
                    solid += SV_PointContents(q) == CONTENTS_SOLID ? 1 : 0;
                    ++samples;
                }
            }
            int outside = 0, rock = 0;
            brushes::forEach([&](const brushes::Brush& b)
            {
                glm::dvec3 blo{}, bhi{};
                if (geomod::isWorldPiece(b.group) && brushes::bounds(b, blo, bhi) && bhi.x > X + 0.5)
                {
                    ++outside;
                    rock += b.group == geomod::bedrockGroup && blo.x >= X - 0.5 ? 1 : 0;
                }
            });
            Con_Printf(
                "geomodx: edge -- x %.0f: %d of %d points past it solid; %d pieces past it, %d bedrock (%d made, "
                "%d bedrock)\n",
                X,
                solid,
                samples,
                outside,
                rock,
                ps.pieces,
                ps.bedrock);
            t.check(solid == samples, name, "past the map's edge all solid");
            t.check(outside > 0 && rock == outside, name, "every piece past the edge bedrock");
            // A carve into the edge: what is past it stays.
            const int before = brushes::count();
            for (int k = 0; k < 3; ++k)
            {
                const trace_t at = line(from, from + glm::dvec3{4096.0, 0.0, 0.0}, player);
                (void)blastAt(glm::dvec3{at.endpos[0], at.endpos[1], at.endpos[2]}, glm::dvec3{-1.0, 0.0, 0.0}, 240.f);
            }
            int stays = 0, along = 0;
            for (double x = X + 1.0; x < hi.x; x += 16.0, ++along)
            {
                vec3_t q{float(x), float(from.y), float(from.z)};
                stays += SV_PointContents(q) == CONTENTS_SOLID ? 1 : 0;
            }
            const trace_t end = line(from, from + glm::dvec3{4096.0, 0.0, 0.0}, player);
            Con_Printf(
                "geomodx: edge -- after 3 blasts there: %d brushes (%d before), %d of %d past the edge solid; a "
                "line stops at x %.0f\n",
                brushes::count(),
                before,
                stays,
                along,
                end.endpos[0]);
            t.check(stays == along, name, "blasts at the edge cut nothing past it");
            t.check(end.fraction < 1.f && end.endpos[0] <= X + 0.1f, name, "a line through the blasts stops at the edge");
        }
    }
    else if (!strcmp(phase, "digview"))
    {
        if (t.check(dig.set, name, "a dig before"))
        {
            // In the hole, 128 short of its end (its axis), the eyes on it, looking at its end.
            const glm::dvec3 at = dig.from + dig.dir * za::max(0.0, dig.depth - 128.0) +
                                  glm::dvec3{0.0, 0.0, dig.dir.z != 0.0 ? 0.0 : -22.0};
            for (int i = 0; i < 3; ++i)
            {
                player->v.origin[i]   = float(at[i]);
                player->v.velocity[i] = 0.f;
            }
            player->v.angles[2] = player->v.v_angle[2] = 0.f;
            player->v.angles[0] = player->v.v_angle[0] = dig.dir.z > 0.0 ? -80.f : dig.dir.z < 0.0 ? 80.f : 0.f;
            player->v.angles[1] = player->v.v_angle[1] = dig.dir.z != 0.0
                                                             ? 0.f
                                                             : float(glm::degrees(glm::atan(dig.dir.y, dig.dir.x)));
            player->v.fixangle                         = 1.f;
            player->v.movetype                         = MOVETYPE_NOCLIP; // (held there: no fall down the hole)
            SV_LinkEdict(player, false);
            Con_Printf("geomodx: digview from (%.0f %.0f %.0f), %.0f deep\n", at.x, at.y, at.z, dig.depth);
        }
    }
    else if (!strcmp(phase, "viewcheck"))
    {
        // geomodsquares: the player still where `view i` put him (geomodrender's before shot was taken from the map's
        // start: a view issued in the client's first frames is undone by its spawn)
        const int i = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        if (t.check(i >= 0 && i < static_cast<int>(spots.size()), name, "a wall of find's"))
        {
            const glm::dvec3 at = viewAt;
            const double     dx = player->v.origin[0] - at.x, dy = player->v.origin[1] - at.y;
            Con_Printf("geomodx: viewcheck %d -- the player at (%.0f %.0f %.0f), the view's (%.0f %.0f)\n",
                       i,
                       player->v.origin[0],
                       player->v.origin[1],
                       player->v.origin[2],
                       at.x,
                       at.y);
            t.check(dx * dx + dy * dy < 1.0, name, "the player where the view put him");
        }
    }
    else if (!strcmp(phase, "spots"))
    {
        // geomodinsides: find's walls, each with its texture, material and the inside a cut there shows (a spot to
        // shoot a given material at: `view N` then `blastat N`).
        for (za::SizeT i = 0; i < spots.size(); ++i)
        {
            char tex[16]{};
            (void)geomod::textureAt(spots[i].hit, spots[i].normal, tex);
            Con_Printf("geomodx: spot %d at (%.0f %.0f %.0f) normal (%.2f %.2f %.2f): %s, %s -> %s\n",
                       static_cast<int>(i),
                       spots[i].hit.x,
                       spots[i].hit.y,
                       spots[i].hit.z,
                       spots[i].normal.x,
                       spots[i].normal.y,
                       spots[i].normal.z,
                       tex,
                       blastcarve::materialName(blastcarve::materialOf(tex)),
                       geomod::insideTexture(tex));
        }
        t.check(!spots.empty(), name, "find's walls listed");
    }
    else if (!strcmp(phase, "insidesdump"))
    {
        // insidesgrunge: the built-ins (the bedrock, the core, the insides) as made, a row each in one PNG (colours,
        // lit by their relief two ways, heights): `insidesdump <file>`, in the game's folder.
        char path[MAX_OSPATH]{};
        q_snprintf(path, sizeof(path), "%s/%s", com_gamedir, Cmd_Argc() > 2 ? Cmd_Argv(2) : "insides.png");
        t.check(carveobs::view().carve.dumpBuiltins(path), name, "the built-ins written");
        Con_Printf("geomodx: insidesdump %s\n", path);
    }
    else if (!strcmp(phase, "view") || !strcmp(phase, "viewdown"))
    {
        const int i = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        if (t.check(i >= 0 && i < static_cast<int>(spots.size()), name, "a wall of find's"))
        {
            view(player, i, !strcmp(phase, "viewdown"));
        }
    }
    else if (kindsCase(phase, player, t, name))
    {
        // (geomodkinds: classify, kinds, material, ad)
    }
    else if (texmatCase(phase, player, t, name))
    {
        // (texmarksmat: texmat, texmatrows, texmatcheck)
    }
    else
    {
        t.check(false, name, "a known phase");
    }
    t.verdict(name);
}

void dump_f()
{
    geomod::dumpBlasts(carveobs::view().carve.liveCount());
    glm::dvec3 cameraOrigin{}, cameraDirection{};
    carveobs::view().camera(Cmd_LocalSeat(), cameraOrigin, cameraDirection);
    Con_Printf("geomodx: the view at (%.0f %.0f %.0f) direction (%.3f %.3f %.3f)\n",
               cameraOrigin.x,
               cameraOrigin.y,
               cameraOrigin.z,
               cameraDirection.x,
               cameraDirection.y,
               cameraDirection.z);
}

} // namespace

[[nodiscard]] bool insideMap(const glm::dvec3& p)
{
    const dmodel_t& w = sv.worldmodel->submodels[0];
    for (int i = 0; i < 3; ++i)
    {
        if (p[i] < static_cast<double>(w.mins[i]) || p[i] > static_cast<double>(w.maxs[i]))
        {
            return false;
        }
    }
    return true;
}

void registerCommands()
{
    Cmd_AddCommand("vr_geomodx_test", test_f);
    Cmd_AddCommand("vr_geomodx_dump", dump_f);
}

} // namespace qvr::geomodx
