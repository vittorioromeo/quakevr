// vr_magholster_test.cpp -- vr_magholster_test (vr_magholster_test.hpp; GitHub #87, ROUND28 "issue87"): the right hip's
// weapon bound to its magnetic holster (the off hand's stick click there), drawn, and let go of: on the floor, into deep
// water (floating), shallow water (on its bottom), lava and slime, drifting fast across deep water, from a swimming
// player's hand; through a save and a load (in the air, at rest, afloat) and a level change. Each time it must come home
// (the time return, vr_magholster_return_time) within the case's time, and never while still moving: at its launch it
// has moved less than a float's bob in the last half second, and in a liquid it was in it for vr_magholster_land_time
// at least. The liquids are found in the map's leaves (its first wide enough pool of that depth). One verdict line.
// `vr_magholster_test <case>` runs one case; `vr_magholster_test_spots` prints the current map's pools.

#include "vr_magholster_test.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "server.h"
#include "world.h"
#include "progs.h"
#include "gl_model.h"
#include "host.h"

#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "cvars/vr_cvars_magholster.hpp"

#include "Zancle/Math/MinMax.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <string.h>

namespace qvr::magholstertest
{
namespace
{

using namespace progs;

constexpr const char* TEST    = "vr_magholster_test";
constexpr const char* SAVE    = "qvr_magholster_test";
constexpr int         RATE    = 72;        // the fixed frames a second (run.sh)
constexpr int         GIVE_UP = RATE * 30; // frames a step may wait (a safety net: "timed out")
constexpr int         SLOT    = 3;         // the right hip's holster (the shotgun's at the start)

enum class Kind
{
    Land,    // let go of where the player stands
    Deep,    // put over deep water
    Shallow, // over shallow water (it lies on the bottom, under the surface)
    Lava,
    Slime,
    Swim, // the player swimming in deep water lets go of it
};

enum class Save
{
    None,
    Air,    // saved and loaded a few frames after it was let go of
    Rest,   // after it lay still 2 s
    Float,  // in the liquid, after 1.5 s
    Level,  // the level changed while it lies away from the body (it comes home with the player: SetChangeParms)
    Flight, // 0.1 s into its flight home
};

struct Case
{
    const char* name;
    const char* map;
    Kind        kind;
    Save        save;
    float       drift;  // metres a second across the surface it is put down with
    float       within; // seconds from the drop it must be home in
};

// clang-format off
constexpr Case cases[] = {
    {"land",        "e1m1", Kind::Land,    Save::None,  0.f, 8.f},
    {"land_air",    "e1m1", Kind::Land,    Save::Air,   0.f, 9.f},
    {"land_rest",   "e1m1", Kind::Land,    Save::Rest,  0.f, 10.f},
    {"land_level",  "e1m1", Kind::Land,    Save::Level, 0.f, 10.f},
    {"land_flight", "e1m1", Kind::Land,    Save::Flight, 0.f, 9.f},
    {"deep",        "e1m1", Kind::Deep,    Save::None,  0.f, 12.f},
    {"deep_drift",  "e1m1", Kind::Deep,    Save::None,  2.f, 14.f},
    {"deep_save",   "e1m1", Kind::Deep,    Save::Float, 0.f, 14.f},
    {"swim",        "e1m1", Kind::Swim,    Save::None,  0.f, 12.f},
    {"shallow",     "e2m6", Kind::Shallow, Save::None,  0.f, 10.f},
    {"lava",        "e3m4", Kind::Lava,    Save::None,  0.f, 12.f},
    {"slime",       "e1m1", Kind::Slime,   Save::None,  0.f, 12.f},
};
// clang-format on
constexpr int numCases = static_cast<int>(sizeof(cases) / sizeof(cases[0]));

enum class Step
{
    Idle,
    Load,
    Bind,
    Draw,
    Move,
    Drop,
    Watch,
    Loading, // a save's load or a level change under way
    Done,
};

struct Test
{
    Step           step{Step::Idle};
    int            frames{0};
    int            waited{0};
    int            index{0};
    int            only{-1}; // one case (vr_magholster_test <case>), or all
    int            uid{0};
    int            prop{-1};
    bool           saved{false};
    double         dropAt{-1.0};             // sv.qcvm.time it was let go of
    double         wetAt{-1.0};              // sv.qcvm.time it was first in the liquid
    double         stillAt{-1.0};            // sv.qcvm.time it last moved more than a bob (Watch)
    double         launchAt{-1.0};           // sv.qcvm.time it was called home
    float          lowZ{1e9f}, highZ{-1e9f}; // its height's range afloat, from 2 s after going in
    float          moved{0.f};               // its move in the half second before its launch (units)
    float          launchDepth{0.f};         // how far under the surface its origin was then (units; land 0)
    glm::vec3      spot{0.f};                // the liquid's surface over the pool, or the player's spot
    float          depth{0.f};
    glm::vec3      ring[RATE / 2]; // its origin the last half second
    int            ringN{0};
    testkit::Tally tally;
    // The mock's commands to come (the console's `wait` is one frame: a script's waitN is counted here).
    struct Pending
    {
        int  at{0}; // the test's frame it is due on
        char text[160]{};
    };
    Pending pending[24];
    int     pendingN{0};
    int     clock{0}; // frames in the game since the test began
};
Test test; // seat-shared: one test at a time, the local game's (it loads maps)

// Runs a run.sh-style script: commands split at ';', "waitN" waiting N frames before the rest.
void script(const char* text)
{
    int  delay = 0;
    char cmd[160];
    while (*text)
    {
        const char* end = strchr(text, ';');
        const int   len = end ? static_cast<int>(end - text) : static_cast<int>(strlen(text));
        q_strlcpy(cmd, text, za::min(len + 1, static_cast<int>(sizeof(cmd))));
        text += end ? len + 1 : len;
        if (!strncmp(cmd, "wait", 4))
        {
            delay += cmd[4] ? Q_atoi(cmd + 4) : 1;
        }
        else if (cmd[0] && test.pendingN < static_cast<int>(sizeof(test.pending) / sizeof(test.pending[0])))
        {
            Test::Pending& p = test.pending[test.pendingN++];
            p.at             = test.clock + delay;
            q_strlcpy(p.text, cmd, sizeof(p.text));
        }
    }
}

// The commands due now into the console's buffer; whether none are left to come.
bool flush()
{
    int kept = 0;
    for (int i = 0; i < test.pendingN; i++)
    {
        if (test.pending[i].at <= test.clock)
        {
            Cbuf_AddText(va("%s\n", test.pending[i].text));
        }
        else
        {
            test.pending[kept++] = test.pending[i];
        }
    }
    test.pendingN = kept;
    return kept == 0;
}

const Case& current()
{
    return cases[test.index];
}

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST, what);
    if (ok)
    {
        Con_Printf("%s: ok %s\n", TEST, what);
    }
}

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
    test.waited = 0;
}

[[nodiscard]] bool liquid(int c)
{
    return c == CONTENTS_WATER || c == CONTENTS_SLIME || c == CONTENTS_LAVA;
}

[[nodiscard]] int contentsAt(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return SV_PointContents(v);
}

// The first pool of `want` contents at least 96 units wide each way whose depth under open air is in [lo, hi] (units):
// its surface's middle.
[[nodiscard]] bool findPool(int want, float lo, float hi, glm::vec3& surface, float& depth)
{
    const qmodel_t* m = sv.worldmodel;
    for (int i = 1; m && i <= m->numleafs; i++)
    {
        const mleaf_t& l = m->leafs[i];
        if (l.contents != want || l.minmaxs[3] - l.minmaxs[0] < 96.f || l.minmaxs[4] - l.minmaxs[1] < 96.f)
        {
            continue;
        }
        glm::vec3 p{(l.minmaxs[0] + l.minmaxs[3]) * 0.5f,
                    (l.minmaxs[1] + l.minmaxs[4]) * 0.5f,
                    (l.minmaxs[2] + l.minmaxs[5]) * 0.5f};
        if (contentsAt(p) != want)
        {
            continue;
        }
        glm::vec3 top = p;
        while (contentsAt(top + glm::vec3{0.f, 0.f, 1.f}) == want && top.z < p.z + 4096.f)
        {
            top.z += 1.f;
        }
        glm::vec3 floor = p;
        while (contentsAt(floor - glm::vec3{0.f, 0.f, 1.f}) == want && floor.z > p.z - 4096.f)
        {
            floor.z -= 1.f;
        }
        const float d = top.z - floor.z;
        if (d < lo || d > hi || contentsAt(top + glm::vec3{0.f, 0.f, 8.f}) != CONTENTS_EMPTY ||
            contentsAt(top + glm::vec3{0.f, 0.f, 72.f}) != CONTENTS_EMPTY ||
            contentsAt(floor - glm::vec3{0.f, 0.f, 2.f}) != CONTENTS_SOLID)
        {
            continue;
        }
        surface = top;
        depth   = d;
        return true;
    }
    return false;
}

[[nodiscard]] const char* contentsName(int c)
{
    return c == CONTENTS_WATER ? "water" : c == CONTENTS_SLIME ? "slime" : c == CONTENTS_LAVA ? "lava" : "?";
}

void spots_f()
{
    if (!sv.active)
    {
        return;
    }
    const float   m2u = units::metresToUnits();
    constexpr int liquids[]{CONTENTS_WATER, CONTENTS_SLIME, CONTENTS_LAVA};
    for (const int c : liquids)
    {
        glm::vec3 s;
        float     d;
        if (findPool(c, 2.f * m2u, 1e9f, s, d))
        {
            Con_Printf("%s: %s deep pool at %.0f %.0f %.0f (%.2f m)\n", TEST, contentsName(c), s.x, s.y, s.z, d / m2u);
        }
        if (findPool(c, 0.15f * m2u, 0.6f * m2u, s, d))
        {
            Con_Printf("%s: %s shallow pool at %.0f %.0f %.0f (%.2f m)\n", TEST, contentsName(c), s.x, s.y, s.z, d / m2u);
        }
    }
}

// The weapon prop (thrown_weapon) whose record has the bound id; -1 none.
[[nodiscard]] int findProp(int uid)
{
    const FieldOffsets& f = fields();
    for (int i = 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || strcmp(PR_GetString(e->v.classname), "thrown_weapon") != 0 || f.weaponinst < 0 || f.wi_uid < 0)
        {
            continue;
        }
        const int inst = fieldInt(e, f.weaponinst);
        if (inst && static_cast<int>(fieldFloat(PROG_TO_EDICT(inst), f.wi_uid)) == uid)
        {
            return i;
        }
    }
    return -1;
}

void startCase()
{
    const Case& c = current();
    test.uid      = 0;
    test.prop     = -1;
    test.saved    = false;
    test.dropAt = test.wetAt = test.stillAt = test.launchAt = -1.0;
    test.lowZ                                               = 1e9f;
    test.highZ                                              = -1e9f;
    test.moved = test.launchDepth = 0.f;
    test.ringN                    = 0;
    Con_Printf("%s: case %s (%s)\n", TEST, c.name, c.map);
    Cbuf_AddText(va("map %s\n", c.map));
    go(Step::Load);
}

void nextCase()
{
    if (test.only >= 0 || ++test.index >= numCases)
    {
        test.tally.verdict(TEST);
        test.step = Step::Idle;
        Cbuf_AddText("vr_mock_button main grip 0;vr_mock_button off grip 0\n");
        return;
    }
    startCase();
}

void fail(const char* what)
{
    check(false, va("%s: %s", current().name, what));
    nextCase();
}

void test_f()
{
    test = Test{};
    if (Cmd_Argc() > 1)
    {
        for (int i = 0; i < numCases; i++)
        {
            if (!strcmp(Cmd_Argv(1), cases[i].name))
            {
                test.only  = i;
                test.index = i;
            }
        }
        if (test.only < 0)
        {
            Con_Printf("%s: no case %s\n", TEST, Cmd_Argv(1));
            return;
        }
    }
    startCase();
}

[[nodiscard]] bool wantsLiquid(Kind k, int& contents, float& lo, float& hi)
{
    const float m2u = units::metresToUnits();
    lo              = 1.5f * m2u;
    hi              = 1e9f;
    switch (k)
    {
        case Kind::Deep:
        case Kind::Swim:
            contents = CONTENTS_WATER;
            return true;
        case Kind::Shallow:
            contents = CONTENTS_WATER;
            lo       = 0.15f * m2u;
            hi       = 0.6f * m2u;
            return true;
        case Kind::Lava:
            contents = CONTENTS_LAVA;
            lo       = 0.5f * m2u;
            return true;
        case Kind::Slime:
            contents = CONTENTS_SLIME;
            lo       = 0.5f * m2u;
            return true;
        default:
            return false;
    }
}

// A frame of the dropped weapon: where it is, whether it went into the liquid, its bob, its launch.
void watch(edict_t* e)
{
    const float     m2u = units::metresToUnits();
    const glm::vec3 o{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    const int       fly = fields().vr_mag_fly;
    // (Afloat or on the bottom, or on lava, which bears a gun up on its surface: the liquid within 0.5 m under it.)
    const bool wet = liquid(contentsAt(o)) || liquid(contentsAt(o - glm::vec3{0.f, 0.f, 0.5f * m2u}));
    if (wet && test.wetAt < 0.0)
    {
        test.wetAt = sv.qcvm.time;
        Con_Printf("%s: %s: in the liquid %.2f s after the drop\n", TEST, current().name, sv.qcvm.time - test.dropAt);
    }
    if (fly >= 0 && fieldFloat(e, fly) != 0.f)
    {
        if (test.launchAt < 0.0)
        {
            test.launchAt = sv.qcvm.time;
            const int n   = za::min(test.ringN, RATE / 2);
            test.moved    = 0.f;
            for (int i = 0; i < n; i++)
            {
                test.moved = za::max(test.moved, glm::distance(test.ring[i], o));
            }
            test.launchDepth = wet ? test.spot.z - o.z : 0.f;
            Con_Printf(
                "%s: %s: called home %.2f s after the drop (%.2f s in the liquid), moved %.3f m in the last "
                "0.5 s, %.2f m under the surface, bob %.3f m\n",
                TEST,
                current().name,
                sv.qcvm.time - test.dropAt,
                test.wetAt >= 0.0 ? sv.qcvm.time - test.wetAt : 0.0,
                test.moved / m2u,
                test.launchDepth / m2u,
                test.highZ > test.lowZ ? (test.highZ - test.lowZ) / m2u : 0.f);
        }
        return;
    }
    test.ring[test.ringN % (RATE / 2)] = o;
    test.ringN++;
    if (wet && test.wetAt >= 0.0 && sv.qcvm.time - test.wetAt >= 2.0)
    {
        test.lowZ  = za::min(test.lowZ, o.z);
        test.highZ = za::max(test.highZ, o.z);
    }
}

void finishCase()
{
    const Case& c      = current();
    const float landT  = vr_magholster_land_time.value;
    const float bob    = 0.25f * units::metresToUnits();
    const bool  inPool = c.kind != Kind::Land;
    const float took   = static_cast<float>(sv.qcvm.time - test.dropAt);
    check(took <= c.within, va("%s: home in %.2f s (within %.0f s)", c.name, took, c.within));
    if (c.save != Save::Level)
    {
        check(test.launchAt >= 0.0, va("%s: called home by the holster (its launch seen)", c.name));
        check(test.moved <= bob,
              va("%s: still at its launch (moved %.3f m in the last 0.5 s)", c.name, test.moved / units::metresToUnits()));
    }
    if ((c.kind == Kind::Land || c.kind == Kind::Swim) && c.save != Save::Level)
    {
        // (Let go of by him, within the return distance: called by the time return, not a distance measured to a
        // holster point that was not on his body, as just after a load.)
        const float at = static_cast<float>(test.launchAt - test.dropAt);
        check(at >= vr_magholster_return_time.value - 0.05f, va("%s: called by the time return (%.2f s)", c.name, at));
    }
    if (inPool)
    {
        check(test.wetAt >= 0.0, va("%s: it went into the liquid", c.name));
        if (c.save == Save::None)
        {
            check(test.launchAt - test.wetAt >= landT,
                  va("%s: not called while going in (%.2f s in the liquid, land time %.1f)",
                     c.name,
                     test.launchAt - test.wetAt,
                     landT));
        }
    }
    nextCase();
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_magholster_test", test_f);
    Cmd_AddCommand("vr_magholster_test_spots", spots_f);
}

void testFrame()
{
    if (test.step == Step::Idle)
    {
        return;
    }
    if (++test.waited > GIVE_UP)
    {
        fail(va("timed out (step %d)", static_cast<int>(test.step)));
        return;
    }
    const Case& c = current();
    if (!sv.active || cls.signon != SIGNONS || !cl.worldmodel)
    {
        return;
    }
    ++test.frames; // (in the game: a load's frames are not counted)
    ++test.clock;
    if (!flush())
    {
        return; // (the mock's script still running)
    }
    if (test.step == Step::Loading)
    {
        if (test.frames < 2)
        {
            return;
        }
        PR_SwitchQCVM(&sv.qcvm);
        if (const int p = findProp(test.uid); p >= 0)
        {
            const edict_t* e = EDICT_NUM(p);
            Con_Printf("%s: %s: after the load at %.1f %.1f %.1f\n", TEST, c.name, e->v.origin[0], e->v.origin[1], e->v.origin[2]);
        }
        PR_SwitchQCVM(nullptr);
        if (test.dropAt < 0.0)
        {
            test.dropAt = sv.qcvm.time - 0.5;
        }
        go(Step::Watch);
    }
    PR_SwitchQCVM(&sv.qcvm);
    const float m2u = units::metresToUnits();
    switch (test.step)
    {
        case Step::Load:
            if (test.frames < RATE)
            {
                break;
            }
            Cbuf_AddText(
                "god;notarget;developer 1;vr_magholster 1;vr_magholster_return_time 3;"
                "vr_magholster_return_distance 4;vr_magholster_land_time 1;vr_magholster_flight_time 0.35\n");
            script(
                va("vr_mock_hand_to off holster %d;wait5;vr_mock_button off stickclick 1;wait3;"
                   "vr_mock_button off stickclick 0;wait3;vr_mock_hand off -0.3 1.0 -0.1 0 0 0",
                   SLOT));
            go(Step::Bind);
            break;
        case Step::Bind:
            test.uid = cl.stats[protocol::STAT_QVR_MAGBIND0 + SLOT];
            if (!test.uid)
            {
                break;
            }
            Con_Printf("%s: %s: weapon %d bound to holster %d\n", TEST, c.name, test.uid, SLOT);
            script(va("vr_mock_hand_to main holster %d;wait5;+grabright;vr_mock_button main grip 1", SLOT));
            go(Step::Draw);
            break;
        case Step::Draw:
            if (cl.stats[protocol::STAT_QVR_WEAPONUID] != test.uid)
            {
                break;
            }
            Cbuf_AddText("vr_mock_hand main 0.35 1.2 -0.3 70 0 0\n");
            {
                int   contents = 0;
                float lo = 0.f, hi = 0.f;
                if (wantsLiquid(c.kind, contents, lo, hi))
                {
                    if (!findPool(contents, lo, hi, test.spot, test.depth))
                    {
                        PR_SwitchQCVM(nullptr);
                        fail(va("no %s pool %.2f-%.2f m deep on %s", contentsName(contents), lo / m2u, hi / m2u, c.map));
                        return;
                    }
                    Con_Printf("%s: %s: %s pool at %.0f %.0f %.0f, %.2f m deep\n",
                               TEST,
                               c.name,
                               contentsName(contents),
                               test.spot.x,
                               test.spot.y,
                               test.spot.z,
                               test.depth / m2u);
                }
                if (c.kind == Kind::Swim)
                {
                    Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", test.spot.x, test.spot.y, test.spot.z - 8.f));
                }
            }
            go(Step::Move);
            break;
        case Step::Move:
            if (test.frames < 30)
            {
                break;
            }
            Cbuf_AddText("-grabright;vr_mock_button main grip 0\n");
            go(Step::Drop);
            break;
        case Step::Drop:
            test.prop = findProp(test.uid);
            if (test.prop < 0)
            {
                break;
            }
            test.dropAt = sv.qcvm.time;
            Con_Printf("%s: %s: let go of: entity %d\n", TEST, c.name, test.prop);
            if (c.kind != Kind::Land && c.kind != Kind::Swim)
            {
                Cbuf_AddText(va("vr_rigid_place %d %.1f %.1f %.1f 0 0 0 %.1f 0 0\n",
                                test.prop,
                                test.spot.x,
                                test.spot.y,
                                test.spot.z + 12.f,
                                c.drift * m2u));
            }
            go(Step::Watch);
            break;
        case Step::Watch:
        {
            const bool home = cl.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + SLOT] == test.uid &&
                              cl.stats[protocol::STAT_QVR_MAGBIND0 + SLOT] == test.uid;
            if (home && findProp(test.uid) < 0)
            {
                PR_SwitchQCVM(nullptr);
                finishCase();
                return;
            }
            const int p = findProp(test.uid);
            if (p >= 0)
            {
                watch(EDICT_NUM(p));
            }
            if (sv.qcvm.time - test.dropAt > c.within + 6.0)
            {
                edict_t* e = p >= 0 ? EDICT_NUM(p) : nullptr;
                PR_SwitchQCVM(nullptr);
                if (e)
                {
                    Con_Printf("%s: %s: still out: at %.0f %.0f %.0f, %.2f m/s, flags %d, waterlevel %.0f, movetype %.0f\n",
                               TEST,
                               c.name,
                               e->v.origin[0],
                               e->v.origin[1],
                               e->v.origin[2],
                               glm::length(glm::vec3{e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]}) / m2u,
                               static_cast<int>(e->v.flags),
                               e->v.waterlevel,
                               e->v.movetype);
                }
                fail("not home");
                return;
            }
            if (test.saved || c.save == Save::None || (test.launchAt >= 0.0 && c.save != Save::Flight))
            {
                break;
            }
            const double since = sv.qcvm.time - test.dropAt;
            const bool   now = (c.save == Save::Air && test.frames == 3) || (c.save == Save::Rest && since >= 2.0) ||
                               (c.save == Save::Float && test.wetAt >= 0.0 && sv.qcvm.time - test.wetAt >= 1.5) ||
                               (c.save == Save::Level && since >= 0.5) ||
                               (c.save == Save::Flight && test.launchAt >= 0.0 && sv.qcvm.time - test.launchAt >= 0.1);
            if (!now)
            {
                break;
            }
            test.saved = true;
            Con_Printf("%s: %s: %s %.2f s after the drop, at %.1f %.1f %.1f\n",
                       TEST,
                       c.name,
                       c.save == Save::Level ? "changelevel" : "save and load",
                       since,
                       p >= 0 ? EDICT_NUM(p)->v.origin[0] : 0.f,
                       p >= 0 ? EDICT_NUM(p)->v.origin[1] : 0.f,
                       p >= 0 ? EDICT_NUM(p)->v.origin[2] : 0.f);
            if (c.save == Save::Level)
            {
                Cbuf_AddText("changelevel e1m2\n");
                test.dropAt = -1.0; // (the new map's clock starts afresh: taken from its load, less this half second)
            }
            else
            {
                Cbuf_AddText(va("save %s\nload %s\n", SAVE, SAVE));
            }
            go(Step::Loading);
            break;
        }
        default:
            break;
    }
    PR_SwitchQCVM(nullptr);
}

} // namespace qvr::magholstertest
