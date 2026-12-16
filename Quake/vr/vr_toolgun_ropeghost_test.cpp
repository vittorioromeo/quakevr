// vr_toolgun_ropeghost_test.cpp -- (toolpreview, his ask 2026-12-03 item 7: "the toolgun preview for
// ropes/chains/poles/etc actually showed the length and thickness properly") The spawn tool's ghost of a rope, a chain
// or a pole (climbrope::placement::preview) against the rope then made there (toolgun::spawnEntryAt, as the spawn
// tool makes one; climbrope::toolgunStrung for the two-point tiles).
//
// vr_toolgun_ropeghost_test (map vrropes: floor z 0, ceiling 480): each case's Rope Settings set (vr_rope_spawn_*), its
// ghost taken and its rope made at the same place: a rope hung short of the floor, a chain longer than the drop (the
// rest along the floor), a standing pole (floor to ceiling), a strung rope (the Span, slack), a strung slanted pole, a
// two-point rope, a two-point pole and a two-point chain (twochain: its ghost a chain). Once made (the next server
// frame; the command queued again until they are, a give-up FAIL "timed out"): each ghost's thickness, length
// (make()'s), top, pinned end and look (chain, pole, metal) the made rope's, and its drawn points as long as the rope.
// The settings are put back. Verdict: "vr_toolgun_ropeghost_test: N passed, M failed".

#include "vr_toolgun_catalog.hpp"
#include "q_defs.h"
#include "cmd.h"
#include "cvar.h"
#include "console.h"
#include "server.h"
#include "progs.h"
#include "vr_climbrope.hpp"
#include "vr_progs.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_toolact.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_rope.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>

namespace qvr::toolgun
{
namespace
{
constexpr const char* testName = "vr_toolgun_ropeghost_test";
constexpr int         giveUp   = 200; // checks queued (a frame apart) before a FAIL "timed out"

struct RopeGhostCase
{
    const char* label;     // its tile (Spawn > Props > Ropes)
    const char* classname; // (a two-point one's)
    float       length, thickness, poleThickness, span, rise, slack, metal;
    glm::vec3   at;     // the ghost's feet (or a two-point one's first end)
    glm::vec3   b{0.f}; // a two-point one's second end
    bool        twoPoint{false};
    bool        pinnedEnd{true}; // its end held where it was made (a free hung rope's swings: not checked)
};
// clang-format off
constexpr RopeGhostCase ropeGhostCases[] = {
    {"Rope",  "vr_rope",  256.f, 2.f,  3.f, 0.f,   0.f,   0.f,  0.f, {-400.f, -300.f, 0.f}, {}, false, false},
    {"Chain", "vr_chain", 600.f, 1.5f, 3.f, 0.f,   0.f,   0.f,  0.f, {-200.f, -300.f, 0.f}, {}, false, false},
    {"Pole",  "vr_pole",  2048.f, 2.f, 4.f, 0.f,   0.f,   0.f,  1.f, {0.f,    -300.f, 0.f}, {}, false, true},
    {"Rope",  "vr_rope",  256.f, 3.f,  3.f, 300.f, 0.f,   0.1f, 0.f, {200.f,  -300.f, 0.f}, {}, false, true},
    {"Pole",  "vr_pole",  256.f, 2.f,  6.f, 200.f, 100.f, 0.1f, 0.f, {400.f,  -200.f, 0.f}, {}, false, true},
    {"Rope",  "vr_rope",  256.f, 2.5f, 3.f, 0.f,   0.f,   0.2f, 0.f, {-600.f, -500.f, 200.f}, {-300.f, -500.f, 250.f}, true, true},
    {"Pole",  "vr_pole",  256.f, 2.f,  5.f, 0.f,   0.f,   0.2f, 0.f, {300.f,  -500.f, 1.f},   {400.f,  -500.f, 300.f}, true, true},
    {"Chain", "vr_chain", 256.f, 2.f,  3.f, 0.f,   0.f,   0.15f, 0.f, {-300.f, 200.f, 200.f}, {0.f,    200.f, 250.f}, true, true}, // (twochain)
};
// clang-format on
constexpr int ropeGhostCaseCount = static_cast<int>(sizeof(ropeGhostCases) / sizeof(ropeGhostCases[0]));

struct RopeGhostTest
{
    bool                  running{false};
    int                   tries{0};
    int                   made[ropeGhostCaseCount]{};
    climbrope::GhostShape ghost[ropeGhostCaseCount]{};
    float                 saved[11]{};
};
RopeGhostTest ropeGhostTest; // seat-shared: the server's (one test at a time)

cvar_t* const ropeGhostCvars[11] =
    {&vr_rope_spawn_length,
     &vr_rope_spawn_thickness,
     &vr_rope_spawn_pole_thickness,
     &vr_rope_spawn_span,
     &vr_rope_spawn_rise,
     &vr_rope_spawn_slack,
     &vr_rope_spawn_metal,
     &vr_rope_spawn_segments,
     &vr_rope_spawn_pinned,
     &vr_rope_spawn_mass,
     &vr_rope_spawn_stiffness};

[[nodiscard]] int entryOf(const char* label, bool twoPoint)
{
    for (int i = 0; i < spawnableCount(); i++)
    {
        const bool two = !ZA_STRNCMP(spawnableName(i), "Two-Point ", 10);
        if (two == twoPoint && !ZA_STRCMP(spawnableName(i) + (two ? 10 : 0), label))
        {
            return i;
        }
    }
    return -1;
}

void setCase(const RopeGhostCase& c)
{
    Cvar_SetValueQuick(&vr_rope_spawn_length, c.length);
    Cvar_SetValueQuick(&vr_rope_spawn_thickness, c.thickness);
    Cvar_SetValueQuick(&vr_rope_spawn_pole_thickness, c.poleThickness);
    Cvar_SetValueQuick(&vr_rope_spawn_span, c.span);
    Cvar_SetValueQuick(&vr_rope_spawn_rise, c.rise);
    Cvar_SetValueQuick(&vr_rope_spawn_slack, c.slack);
    Cvar_SetValueQuick(&vr_rope_spawn_metal, c.metal);
    Cvar_SetValueQuick(&vr_rope_spawn_segments, 0.f);
    Cvar_SetValueQuick(&vr_rope_spawn_pinned, 0.f);
}

void finish(testkit::Tally& t)
{
    RopeGhostTest& s = ropeGhostTest;
    for (int k = 0; k < 11; k++)
    {
        Cvar_SetValueQuick(ropeGhostCvars[k], s.saved[k]);
    }
    s.running = false;
    t.verdict(testName);
}

void start()
{
    TOOLACT_HOST_ONLY("vr_toolgun_ropeghost_test: the host's own ropes, strung as the tool strings one");
    RopeGhostTest& s = ropeGhostTest;
    s                = RopeGhostTest{};
    testkit::Tally t;
    if (!sv.active || ZA_STRCMP(sv.name, "vrropes"))
    {
        t.check(false, testName, "needs map vrropes");
        t.verdict(testName);
        return;
    }
    for (int k = 0; k < 11; k++)
    {
        s.saved[k] = ropeGhostCvars[k]->value;
    }
    const progs::ServerVm vm;
    for (int i = 0; i < ropeGhostCaseCount; i++)
    {
        const RopeGhostCase& c = ropeGhostCases[i];
        setCase(c);
        const int entry = entryOf(c.label, c.twoPoint);
        if (!t.check(entry >= 0, testName, c.label))
        {
            continue;
        }
        constexpr float       yaw = 180.f; // (the ghost facing -x: a strung rope goes +x, away from the player)
        za::Vector<glm::vec3> points;
        s.ghost[i] = climbrope::placement::preview({c.classname, c.at, c.b, yaw, c.twoPoint}, climbrope::placementTrace, points);
        edict_t* e = spawnEntryAt(progs::placementPlayer(Cmd_LocalSeat()), entry, c.at, yaw);
        if (e && c.twoPoint)
        {
            climbrope::toolgunStrung(e, c.at, c.b); // (twoPointPlace's)
        }
        s.made[i] = e ? NUM_FOR_EDICT(e) : 0;
        t.check(s.made[i] != 0, testName, "a rope made");
        Con_Printf("%s: case %d %s%s: ghost %.1f long (drawn %.1f), %.2f thick, top %.1f %.1f %.1f, end %.1f %.1f %.1f\n",
                   testName,
                   i,
                   c.twoPoint ? "Two-Point " : "",
                   c.label,
                   s.ghost[i].length,
                   s.ghost[i].drawn,
                   s.ghost[i].thickness,
                   s.ghost[i].top.x,
                   s.ghost[i].top.y,
                   s.ghost[i].top.z,
                   s.ghost[i].end.x,
                   s.ghost[i].end.y,
                   s.ghost[i].end.z);
    }
    if (t.failed)
    {
        finish(t);
        return;
    }
    s.running = true;
    Cbuf_AddText(va("wait\n%s check\n", testName));
}

void check()
{
    RopeGhostTest& s = ropeGhostTest;
    if (!s.running)
    {
        return;
    }
    testkit::Tally        t;
    const progs::ServerVm vm;
    climbrope::GhostShape made[ropeGhostCaseCount]{};
    bool                  all = true;
    for (int i = 0; i < ropeGhostCaseCount; i++)
    {
        all = climbrope::madeShape(s.made[i], made[i]) && all;
    }
    if (!all)
    {
        if (++s.tries > giveUp)
        {
            t.check(false, testName, "timed out (a rope not made)");
            finish(t);
            return;
        }
        Cbuf_AddText(va("wait\n%s check\n", testName));
        return;
    }
    for (int i = 0; i < ropeGhostCaseCount; i++)
    {
        const RopeGhostCase&         c = ropeGhostCases[i];
        const climbrope::GhostShape& g = s.ghost[i];
        const climbrope::GhostShape& m = made[i];
        Con_Printf("%s: case %d made %.1f long, %.2f thick, top %.1f %.1f %.1f, end %.1f %.1f %.1f\n",
                   testName,
                   i,
                   m.length,
                   m.thickness,
                   m.top.x,
                   m.top.y,
                   m.top.z,
                   m.end.x,
                   m.end.y,
                   m.end.z);
        const char* what = va("case %d (%s%s)", i, c.twoPoint ? "Two-Point " : "", c.label);
        t.check(za::fabs(g.thickness - m.thickness) < 0.01f,
                testName,
                va("%s thickness %.2f, made %.2f", what, g.thickness, m.thickness));
        t.check(za::fabs(g.length - m.length) < 0.5f, testName, va("%s length %.1f, made %.1f", what, g.length, m.length));
        t.check(glm::distance(g.top, m.top) < 0.5f, testName, va("%s top off by %.1f", what, glm::distance(g.top, m.top)));
        if (c.pinnedEnd)
        {
            t.check(glm::distance(g.end, m.end) < 1.f, testName, va("%s end off by %.1f", what, glm::distance(g.end, m.end)));
        }
        t.check(za::fabs(g.drawn - g.length) < za::max(0.5f, g.length * 0.01f),
                testName,
                va("%s drawn %.1f long, the rope %.1f", what, g.drawn, g.length));
        t.check(g.chain == m.chain && g.pole == m.pole && g.metal == m.metal, testName, va("%s look", what));
    }
    finish(t);
}

QVR_DEBUG_CMD void ropeGhostTest_f()
{
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "check"))
    {
        check();
        return;
    }
    start();
}
} // namespace

void registerRopeGhostTest()
{
    Cmd_AddCommand(testName, ropeGhostTest_f);
}
} // namespace qvr::toolgun
