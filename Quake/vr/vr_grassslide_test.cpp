// vr_grassslide_test.cpp -- vr_grass_slide_test (grassslide, 2026-12-07): a flatscreen slide across grass leaves the
// bend map crushed along its path, about the body's width (vr_grass.cpp splatSlide). See vr_grassslide_test.hpp.

#include "vr_grassslide_test.hpp"

#include "vr_grass.hpp"
#include "vr_grassbend.hpp"
#include "vr_mpavatar.hpp"
#include "vr_progs.hpp"
#include "vr_slide.hpp"
#include "vr_testkit.hpp"
#include "vr_tunables_api.hpp"
#include "Zancle/String/String.hpp"
#include "tunables/vr_tunables_grass.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "quakedef.h"
#include "server.h"
#include "world.h"

namespace qvr::grass::slidetest
{
namespace
{

constexpr const char* NAME = "vr_grass_slide_test";
// The lane looked for round the start: grassy (densityAt) and clear for the player's box, out to this far.
constexpr float LANE_LEN   = 448.f;
constexpr float LANE_STEP  = 16.f;
constexpr int   LANE_PTS   = static_cast<int>(LANE_LEN / LANE_STEP) + 1;
constexpr float LANE_LEAST = 320.f; // the shortest lane the test takes
// Where along the lane the crouch goes down (the run's speed reached by then).
constexpr float CROUCH_AT = 96.f;
// The body's path read this long after it passed (inside the bend map's 0.15 s hold), on its line and this far either
// side of it (the slide's band: vr_grass_slide_width 28 is 14 a side; a run's feet reach 6.4 + 9 = 15.4 a side).
constexpr float LAG      = 0.08f;
constexpr float SIDE_OFF = 11.f;
constexpr float CRUSHED  = 0.5f; // a texel this crushed counts (1: flat; it holds 1 through the hold)
constexpr int   HISTORY  = 64;
// A second after the slide's end (72 frames at the tests' fixed rate): the screenshot, the stretch still bent this much
constexpr int   LATER_FRAMES = 72;
constexpr float BENT         = 0.25f;

struct Past
{
    glm::vec3 feet{0.f};
    glm::vec2 dir{1.f, 0.f};
    double    time{-1.0};
};

struct Counts
{
    int frames{0};
    int centre{0};
    int sides{0}; // (both sides crushed)
};

struct Test
{
    int        phase{0}; // 0 off
    int        frames{0};
    bool       slide{true};
    bool       old{false};   // `old`: vr_grass_slide_width 0 for the run (the slide's crush before grassslide)
    za::String savedWidth{}; // ("" at its default)
    glm::vec3  start{0.f};
    float      yaw{0.f};
    glm::vec2  dir{1.f, 0.f};
    float      lane{0.f};
    za::Array<Past, HISTORY> past{};
    int                      pastHead{0};
    Counts                   run;
    Counts                   sliding;
    int                      laneBefore{0};  // lane points crushed before the run
    int                      laneAfter{0};   // ... as the slide ended, over the stretch it slid
    int                      laneSlid{0};    // lane points on that stretch
    int                      laneLater{0};   // ... still bent BENT a second after it ended (the screenshot's)
    float                    slideFrom{0.f}; // along the lane (units), where the slide started and ended
    float                    slideTo{0.f};
    testkit::Tally           tally;
};

// seat-shared: one test at a time, the local game's.
Test test;

glm::vec3 lanePoint(const float along)
{
    return test.start + glm::vec3{test.dir * along, 0.f};
}

[[nodiscard]] bool crushedAt(const glm::vec3& p, const float least = CRUSHED)
{
    return bendmap::read(p, za::clamp(vr_grass_spring.value, 0.f, 1.f)).crush >= least;
}

// The lane points crushed (`least` or more) between `from` and `to` along it (units), and how many there are.
int laneCrushed(const float from, const float to, int* total, const float least = CRUSHED)
{
    int n = 0;
    int t = 0;
    for (int i = 0; i < LANE_PTS; ++i)
    {
        const float along = LANE_STEP * static_cast<float>(i);
        if (along < from || along > to)
        {
            continue;
        }
        ++t;
        n += crushedAt(lanePoint(along) + glm::vec3{0.f, 0.f, 1.f}, least) ? 1 : 0;
    }
    if (total)
    {
        *total = t;
    }
    return n;
}

// From `from` (the player's origin), the longest grassy lane clear for his box along `yaw`.
float laneLength(edict_t* pl, const glm::vec3& from, const float yaw)
{
    const float     a = yaw * (3.14159265f / 180.f);
    const glm::vec3 d{za::cos(a), za::sin(a), 0.f};
    float           len = 0.f;
    for (int i = 1; i < LANE_PTS; ++i)
    {
        const glm::vec3 to = from + d * (LANE_STEP * static_cast<float>(i));
        vec3_t          f{from.x, from.y, from.z};
        vec3_t          t{to.x, to.y, to.z};
        if (SV_Move(f, pl->v.mins, pl->v.maxs, t, MOVE_NOMONSTERS, pl).fraction < 1.f ||
            densityAt(to + glm::vec3{0.f, 0.f, pl->v.mins[2] + 1.f}, 8.f) < 0.3f)
        {
            break;
        }
        len = LANE_STEP * static_cast<float>(i);
    }
    return len;
}

void record(const glm::vec3& feet, const glm::vec2& vel)
{
    Past& p = test.past[static_cast<za::SizeT>(test.pastHead % HISTORY)];
    p.feet  = feet;
    p.dir   = glm::dot(vel, vel) > 1.f ? glm::normalize(vel) : test.dir;
    p.time  = cl.time;
    ++test.pastHead;
}

// The body's path LAG seconds ago read: on its line, and both sides.
void sample(Counts& c)
{
    const Past* best = nullptr;
    for (int i = 0; i < HISTORY; ++i)
    {
        const Past& p = test.past[static_cast<za::SizeT>(i)];
        if (p.time >= 0.0 && p.time <= cl.time - LAG && (!best || p.time > best->time))
        {
            best = &p;
        }
    }
    if (!best || cl.time - best->time > LAG * 3.0)
    {
        return;
    }
    const glm::vec3 side{best->dir.y * SIDE_OFF, -best->dir.x * SIDE_OFF, 0.f};
    const glm::vec3 at = best->feet + glm::vec3{0.f, 0.f, 1.f};
    ++c.frames;
    c.centre += crushedAt(at) ? 1 : 0;
    c.sides += (crushedAt(at + side) && crushedAt(at - side)) ? 1 : 0;
}

void next(const int phase)
{
    test.phase  = phase;
    test.frames = 0;
}

void finish()
{
    Cbuf_InsertText("-forward\n-flatcrouch\n");
    const auto share = [](const int n, const int of)
    { return of > 0 ? static_cast<float>(n) / static_cast<float>(of) : 0.f; };
    Con_Printf("%s: lane %.0f u at yaw %.0f from %.0f %.0f %.0f (feet); slid %.0f..%.0f u; %s\n",
               NAME,
               test.lane,
               test.yaw,
               test.start.x,
               test.start.y,
               test.start.z,
               test.slideFrom,
               test.slideTo,
               test.slide ? "sliding" : "running only (noslide)");
    Con_Printf("%s: crushed lane points: before %d, after %d (1 s later still bent %.2f+: %d) of %d on the slid stretch\n",
               NAME,
               test.laneBefore,
               test.laneAfter,
               BENT,
               test.laneLater,
               test.laneSlid);
    Con_Printf(
        "%s: the path %.2f s behind: running %d frames (line %.2f, both sides %.2f), sliding %d frames (line %.2f, "
        "both sides %.2f)\n",
        NAME,
        LAG,
        test.run.frames,
        share(test.run.centre, test.run.frames),
        share(test.run.sides, test.run.frames),
        test.sliding.frames,
        share(test.sliding.centre, test.sliding.frames),
        share(test.sliding.sides, test.sliding.frames));
    char what[160];
    q_snprintf(what, sizeof(what), "no lane point crushed before the run (%d)", test.laneBefore);
    test.tally.check(test.laneBefore == 0, NAME, what);
    if (test.slide)
    {
        q_snprintf(what, sizeof(what), "a slide of 12 frames or more on the grass (%d)", test.sliding.frames);
        test.tally.check(test.sliding.frames >= 12, NAME, what);
        q_snprintf(what,
                   sizeof(what),
                   "its path crushed on its line (%.2f >= 0.95)",
                   share(test.sliding.centre, test.sliding.frames));
        test.tally.check(share(test.sliding.centre, test.sliding.frames) >= 0.95f, NAME, what);
        q_snprintf(what,
                   sizeof(what),
                   "its path crushed %.0f u either side (%.2f >= 0.95)",
                   SIDE_OFF,
                   share(test.sliding.sides, test.sliding.frames));
        test.tally.check(share(test.sliding.sides, test.sliding.frames) >= 0.95f, NAME, what);
        q_snprintf(what, sizeof(what), "the slid stretch crushed as it ended (%d of %d, most)", test.laneAfter, test.laneSlid);
        test.tally.check(test.laneSlid >= 4 && test.laneAfter * 4 >= test.laneSlid * 3, NAME, what);
    }
#ifndef QVR_RELEASE
    if (test.old)
    {
        const int id = tunableIndex(vr_grass_slide_width.name);
        test.savedWidth.empty() ? tunableReset(id) : tunableSet(id, test.savedWidth.cStr());
    }
#endif
    test.tally.verdict(NAME);
    next(0);
}

void testCmd_f()
{
    if (!sv.active || cls.state != ca_connected)
    {
        Con_Printf("%s: a game you host first (flatscreen play: -flatscreenmode; grass on)\n", NAME);
        testkit::verdict(NAME, 0, 1);
        return;
    }
    test       = Test{};
    test.slide = !(Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "noslide"));
    test.old   = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "old");
#ifndef QVR_RELEASE
    if (test.old) // (his own value put back as it ends)
    {
        const int id    = tunableIndex(vr_grass_slide_width.name);
        test.savedWidth = tunableChanged(id) ? za::String{vr_grass_slide_width.string} : za::String{};
        tunableSet(id, "0");
    }
#endif
    test.phase = 1;
    Cbuf_InsertText("-forward\n-flatcrouch\nvr_grass_goto land\n");
}

// mpslide (2026-12-07): vr_grass_trail_watch [player] [old] -- another player's slide as this client's grass has it (a
// remote player's in multiplayer: vr_grass.cpp's slide splat from his avatar's slide bit). His path while his avatar
// slides on the ground, a point every LANE_STEP; as his slide ends, the points crushed CRUSHED, and a second later those
// still bent BENT. `old`: vr_grass_slide_width 0 meanwhile (his feet alone, as before mpslide), his value put back.
constexpr const char* WATCH       = "vr_grass_trail_watch";
constexpr int         WATCH_PTS   = 48;
constexpr double      WATCH_WAIT  = 30.0; // s: his slide waited for this long
constexpr double      WATCH_LATER = 1.0;  // s after his slide's end: the second count

struct Watch
{
    int                             phase{0}; // 0 off, 1 waiting for his slide, 2 sliding, 3 the second after
    int                             ent{0};
    double                          since{0.0};
    int                             frames{0}; // his slide's frames seen on the ground
    za::Array<glm::vec3, WATCH_PTS> path{};
    int                             points{0};
    int                             crushedEnd{0};
    int                             bentLater{0};
    double                          seconds{0.0}; // his slide's length (cl.time)
    bool                            old{false};
    za::String                      savedWidth{};
    testkit::Tally                  tally;
};

// seat-shared: one watch at a time, this client's.
Watch watch;

// The path's points crushed `least` or more (its first and last left out: his slide's start and end).
int pathCrushed(const float least)
{
    int n = 0;
    for (int i = 1; i + 1 < watch.points; ++i)
    {
        n += crushedAt(watch.path[static_cast<za::SizeT>(i)] + glm::vec3{0.f, 0.f, 1.f}, least) ? 1 : 0;
    }
    return n;
}

// The path's crush now, a digit a point from his slide's start (tenths: 9 flat, 0 standing).
void printPath(const char* when)
{
    char row[WATCH_PTS + 1]{};
    for (int i = 0; i < watch.points; ++i)
    {
        const float c = bendmap::read(watch.path[static_cast<za::SizeT>(i)] + glm::vec3{0.f, 0.f, 1.f},
                                      za::clamp(vr_grass_spring.value, 0.f, 1.f))
                            .crush;
        row[i]        = static_cast<char>('0' + za::clamp(static_cast<int>(c * 10.f), 0, 9));
    }
    Con_Printf("%s: his path's crush %s (tenths, from the slide's start): %s\n", WATCH, when, row);
}

void watchFinish()
{
    const int of = za::max(watch.points - 2, 0);
    Con_Printf(
        "%s: player %d slid %d frames on the ground; path points crushed as it ended %d of %d, %.0f s later "
        "still bent %.2f+: %d (slide %.2f s)%s\n",
        WATCH,
        watch.ent,
        watch.frames,
        watch.crushedEnd,
        of,
        WATCH_LATER,
        BENT,
        watch.bentLater,
        watch.seconds,
        watch.old ? " (old: vr_grass_slide_width 0)" : "");
    char what[160];
    q_snprintf(what, sizeof(what), "his slide seen on the grass, 12 frames or more (%d)", watch.frames);
    watch.tally.check(watch.frames >= 12, WATCH, what);
    // (more than half, not vr_grass_slide_test's three quarters: a remote slide is seen ~0.15 s longer -- the
    // interpolation, the slide bit's message -- and its first points spring back first; his feet alone: about a third)
    q_snprintf(what, sizeof(what), "his slid path crushed as it ended (%d of %d, more than half)", watch.crushedEnd, of);
    watch.tally.check(of >= 4 && watch.crushedEnd * 2 > of, WATCH, what);
    q_snprintf(what, sizeof(what), "a second later a quarter of it still bent (%d of %d)", watch.bentLater, of);
    watch.tally.check(of >= 4 && watch.bentLater * 4 >= of, WATCH, what);
#ifndef QVR_RELEASE
    if (watch.old)
    {
        const int id = tunableIndex(vr_grass_slide_width.name);
        watch.savedWidth.empty() ? tunableReset(id) : tunableSet(id, watch.savedWidth.cStr());
    }
#endif
    watch.tally.verdict(WATCH);
    watch.phase = 0;
}

// Another player's entity in this update (1..maxclients, not this seat's).
[[nodiscard]] bool otherPlayer(const int p)
{
    return p > 0 && p <= cl.maxclients && p < cl.num_entities && p != cl.viewentity && cl_entities[p].model &&
           cl_entities[p].msgtime == cl.mtime[0];
}

void watchCmd_f()
{
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        Con_Printf("%s: in a game with another player first\n", WATCH);
        testkit::verdict(WATCH, 0, 1);
        return;
    }
    watch = Watch{};
    for (int i = 1; i < Cmd_Argc(); ++i)
    {
        watch.old = watch.old || !q_strcasecmp(Cmd_Argv(i), "old");
        watch.ent = watch.ent ? watch.ent : Q_atoi(Cmd_Argv(i));
    }
    if (watch.ent == 0) // (none named: the nearest other player)
    {
        float best = 1e30f;
        for (int p = 1; p <= cl.maxclients; ++p)
        {
            if (!otherPlayer(p))
            {
                continue;
            }
            const glm::vec3 d{cl_entities[p].origin[0] - r_refdef.vieworg[0],
                              cl_entities[p].origin[1] - r_refdef.vieworg[1],
                              cl_entities[p].origin[2] - r_refdef.vieworg[2]};
            if (glm::dot(d, d) < best)
            {
                best      = glm::dot(d, d);
                watch.ent = p;
            }
        }
    }
    if (!otherPlayer(watch.ent))
    {
        Con_Printf("%s: no other player %d in sight\n", WATCH, watch.ent);
        testkit::verdict(WATCH, 0, 1);
        return;
    }
#ifndef QVR_RELEASE
    if (watch.old)
    {
        const int id     = tunableIndex(vr_grass_slide_width.name);
        watch.savedWidth = tunableChanged(id) ? za::String{vr_grass_slide_width.string} : za::String{};
        tunableSet(id, "0");
    }
#endif
    watch.phase = 1;
    watch.since = cl.time;
    Con_Printf("%s: watching player %d\n", WATCH, watch.ent);
}

void watchFrame()
{
    if (watch.phase == 0)
    {
        return;
    }
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        watch.tally.check(false, WATCH, "still in the game");
        watchFinish();
        return;
    }
    const mpavatar::Avatar* av = mpavatar::of(watch.ent);
    const entity_t&         e  = cl_entities[watch.ent];
    const bool sliding = av && av->sliding && (av->moves & mpavatar::avatarOnGround) != 0 && otherPlayer(watch.ent);
    if (watch.phase == 1 && sliding)
    {
        watch.phase = 2;
        watch.since = cl.time;
    }
    switch (watch.phase)
    {
        case 1:
            if (cl.time - watch.since > WATCH_WAIT)
            {
                watch.tally.check(false, WATCH, "his slide seen within 30 s");
                watchFinish();
            }
            break;
        case 2:
            if (sliding)
            {
                ++watch.frames;
                const glm::vec3 feet{e.origin[0], e.origin[1], e.origin[2] - 24.f};
                const glm::vec2 step = watch.points > 0
                                           ? glm::vec2{feet - watch.path[static_cast<za::SizeT>(watch.points - 1)]}
                                           : glm::vec2{1e3f};
                if (watch.points < WATCH_PTS && glm::dot(step, step) >= LANE_STEP * LANE_STEP)
                {
                    watch.path[static_cast<za::SizeT>(watch.points++)] = feet;
                }
                break;
            }
            watch.crushedEnd = pathCrushed(CRUSHED);
            watch.seconds    = cl.time - watch.since;
            printPath("as it ended");
            watch.phase = 3;
            watch.since = cl.time;
            break;
        case 3:
            if (cl.time - watch.since >= WATCH_LATER)
            {
                watch.bentLater = pathCrushed(BENT);
                printPath("a second later");
                watchFinish();
            }
            break;
        default:
            break;
    }
}

} // namespace

void frame()
{
    watchFrame();
    if (test.phase == 0)
    {
        return;
    }
    progs::ServerVm vm;
    edict_t*        pl = progs::localPlayer();
    if (!pl || !cl.worldmodel)
    {
        return;
    }
    ++test.frames;
    const glm::vec3 origin{pl->v.origin[0], pl->v.origin[1], pl->v.origin[2]};
    const glm::vec3 feet = origin + glm::vec3{0.f, 0.f, pl->v.mins[2]};
    const glm::vec2 vel{pl->v.velocity[0], pl->v.velocity[1]};
    const bool      ground = (static_cast<int>(pl->v.flags) & FL_ONGROUND) != 0;
    const float     along  = glm::dot(glm::vec2{origin - test.start}, test.dir);
    if (test.frames > 72 * 12)
    {
        test.tally.check(false, NAME, "timed out");
        finish();
        return;
    }
    switch (test.phase)
    {
        case 1: // vr_grass_goto put him on the grass (setpos: noclip): noclip off once there, then find the lane
            if (test.frames == 3)
            {
                Cbuf_InsertText("noclip\n");
            }
            if (test.frames < 20 || !ground)
            {
                break;
            }
            {
                // Standing spots on a 64 u grid out to 512 u round the sample, each with 16 ways: the longest lane
                glm::vec3 best = origin;
                for (int gx = -8; gx <= 8; ++gx)
                {
                    for (int gy = -8; gy <= 8; ++gy)
                    {
                        const glm::vec3 top = origin +
                                              glm::vec3{64.f * static_cast<float>(gx), 64.f * static_cast<float>(gy), 48.f};
                        vec3_t        f{top.x, top.y, top.z};
                        vec3_t        t{top.x, top.y, top.z - 144.f};
                        const trace_t down = SV_Move(f, pl->v.mins, pl->v.maxs, t, MOVE_NOMONSTERS, pl);
                        if (down.startsolid || down.allsolid || down.fraction >= 1.f || down.plane.normal[2] < 0.9f)
                        {
                            continue;
                        }
                        const glm::vec3 at{down.endpos[0], down.endpos[1], down.endpos[2] + 0.5f};
                        if (densityAt(at + glm::vec3{0.f, 0.f, pl->v.mins[2] + 1.f}, 8.f) < 0.3f)
                        {
                            continue;
                        }
                        for (int i = 0; i < 16; ++i)
                        {
                            const float yaw = 22.5f * static_cast<float>(i);
                            const float len = laneLength(pl, at, yaw);
                            if (len > test.lane)
                            {
                                test.lane = len;
                                test.yaw  = yaw;
                                best      = at;
                            }
                        }
                    }
                }
                const float a = test.yaw * (3.14159265f / 180.f);
                test.dir      = glm::vec2{za::cos(a), za::sin(a)};
                if (test.lane < LANE_LEAST)
                {
                    char what[96];
                    q_snprintf(what, sizeof(what), "a grassy lane %.0f u long near the grass sample (%.0f)", LANE_LEAST, test.lane);
                    test.tally.check(false, NAME, what);
                    finish();
                    return;
                }
                // (placed, not setpos: it turns noclip on)
                pl->v.origin[0]   = best.x;
                pl->v.origin[1]   = best.y;
                pl->v.origin[2]   = best.z;
                pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
                SV_LinkEdict(pl, false);
                test.start         = best + glm::vec3{0.f, 0.f, pl->v.mins[2]};
                cl.viewangles[YAW] = test.yaw;
                next(5);
            }
            break;
        case 5: // settled on the lane's start: run
            cl.viewangles[YAW]   = test.yaw;
            cl.viewangles[PITCH] = 0.f;
            if (test.frames >= 15 && ground)
            {
                cl.viewangles[YAW]   = test.yaw;
                cl.viewangles[PITCH] = 0.f;
                test.laneBefore      = laneCrushed(48.f, LANE_LEN, nullptr); // (past his own feet at the start)
                Cbuf_InsertText("+forward\n");
                next(2);
            }
            break;
        case 2: // running up to the crouch
            cl.viewangles[YAW] = test.yaw;
            record(feet, vel);
            if (along > 32.f && ground)
            {
                sample(test.run);
            }
            if (along >= CROUCH_AT)
            {
                if (test.slide)
                {
                    Cbuf_InsertText("+flatcrouch\n");
                }
                test.slideFrom = along;
                next(3);
            }
            break;
        case 3: // sliding (noslide: running on) to its end, or the lane's
        {
            cl.viewangles[YAW] = test.yaw;
            record(feet, vel);
            const bool on = slide::state(cl.viewentity).on;
            if (ground && (on || !test.slide) && test.frames > 2)
            {
                sample(test.sliding);
            }
            const bool ended = test.slide ? (test.frames > 6 && !on) : along >= test.lane - 64.f;
            if (ended || along >= test.lane - 24.f)
            {
                test.slideTo         = along;
                test.laneAfter       = laneCrushed(test.slideFrom + 16.f, test.slideTo - 16.f, &test.laneSlid);
                cl.viewangles[YAW]   = test.yaw + 180.f; // (the screenshot: looking back along the path)
                cl.viewangles[PITCH] = 30.f;
                Cbuf_InsertText("-forward\n-flatcrouch\n");
                next(4);
            }
            break;
        }
        case 4: // the view turned back down the path drawn: the verdict and the screenshot
            cl.viewangles[YAW]   = test.yaw + 180.f;
            cl.viewangles[PITCH] = 30.f;
            if (test.frames == LATER_FRAMES)
            {
                test.laneLater = laneCrushed(test.slideFrom + 16.f, test.slideTo - 16.f, nullptr, BENT);
                Cbuf_InsertText("screenshot\n");
            }
            if (test.frames >= LATER_FRAMES + 2)
            {
                finish();
            }
            break;
        default:
            break;
    }
}

void init()
{
    Cmd_AddCommand(NAME, testCmd_f);   // vr_grass_slide_test [noslide]: Debug > Grass
    Cmd_AddCommand(WATCH, watchCmd_f); // vr_grass_trail_watch [player] [old]: Debug > Grass
}

} // namespace qvr::grass::slidetest
