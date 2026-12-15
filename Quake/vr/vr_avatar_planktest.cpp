// vr_avatar_planktest.cpp -- vr_body_plank_test (bodysink, his flat note vrstart_2026-12-11_13-45-59: "standing in
// some places near the wooden planks in VR Start, for example, inside the hut or on top of the bridge, can make the
// player's body sink down and the head float up"): on vrstart, standing still on the bridge's planks (by its east end,
// where he stood, and in its middle) and on the hut's (the settings pavilion), at spots a little apart across the
// planks so the body's middle and its feet stand over the cracks between them too. At each spot, once settled, the
// drawn body: its drop under the box's floor (the gait's terrainDrop: 0 on a level deck), the feet on the planks (the
// ankle over the box's floor as standing on it), the knees nearly straight, the neck no longer than its rest (the head
// on it) and the trunk upright under the head. Flat-screen or headset. Prints "bodyplank: N passed, M failed".
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "vr_testkit.hpp"
#include "vr_hands.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Vocabulary/Optional.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

struct Group
{
    const char* name;
    float       x0, y; // the first spot; the next ones `step` further along x
    float       step;
    int         count;
    float       yaw;
    float       deckZ;  // the floor's top
    bool        bridge; // the bridge's arched deck (its height from x)
};
// (vrstart_gen.py: BRIDGE x -868..-436, deck top 112 + 14 sin(pi (x + 868) / 432), planks 10 wide across x, 1.5 apart;
// PAVILION deck top 128, planks 11 wide across x, 1 apart. Steps under a crack's width: some spots stand on one. The
// first group, the control: the campaign terrace's flat stone floor, one brush, top 112.)
constexpr Group groups[] = {
    {"terrace (control)", -1150.f, -200.f, 3.f, 4, 151.f, 112.f, false},
    {"bridge east end", -472.f, -150.f, 1.4f, 9, 151.f, 112.f, true}, // (his note's -455 -172, facing 151)
    {"bridge middle", -658.f, -140.f, 1.4f, 9, 0.f, 112.f, true},
    {"bridge middle across", -658.f, -160.f, 1.4f, 9, 90.f, 112.f, true},
    {"hut", -54.f, -48.f, 0.9f, 13, 86.f, 128.f, false}, // (his note 13:45:07: -48 -48 152, facing 86)
};
constexpr int groupCount    = static_cast<int>(sizeof(groups) / sizeof(groups[0]));
constexpr int settleFrames  = 40; // after each setpos (the gait's drop eases at 10-24 a second)
constexpr int measureFrames = 8;

struct Worst
{
    float drop{0.f};       // the lowest terrainDropZ, units (<= 0)
    float footOff{0.f};    // the farthest a foot is off standing on the box's floor, units
    float knee{0.f};       // the most knee bend, degrees
    float headPelvis{0.f}; // the eye over the pelvis, units, most (sunk under the eye: the head over the neck)
    int   spot{-1};        // the spot of the lowest drop
};

struct PlankTest
{
    int            group{-1}; // -1 off
    int            spot{0};
    int            frame{0};
    int            hostFrame{-1};
    bool           verbose{false}; // "verbose": each spot's worst too
    Worst          worst[groupCount]{};
    Worst          here{}; // this spot's
    testkit::Tally tally;
};
PlankTest pt; // seat-shared: a test's own (one at a time, the local body)

void ptCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("bodyplank: PASS %s\n", line);
    }
    pt.tally.check(ok, "bodyplank", line);
}

[[nodiscard]] float deckTop(const Group& g, float x)
{
    if (!g.bridge)
    {
        return g.deckZ;
    }
    const float t = za::clamp((x + 868.f) / 432.f, 0.f, 1.f);
    return g.deckZ + 14.f * za::sin(glm::pi<float>() * t);
}

void place()
{
    const Group& g = groups[pt.group];
    const float  x = g.x0 + g.step * static_cast<float>(pt.spot);
    // Where the player's box rests on the deck (swept down onto it): a box set over the floor stays hovering there,
    // still on the ground from the last spot (placed a unit over it, the body stood 2.5 units under it).
    const glm::vec3 from{x, g.y, deckTop(g, x) + 40.f};
    float           z = deckTop(g, x) + 24.f;
    if (const za::Optional<trace_t>
            tr = worldtrace::move(from, {-16.f, -16.f, -24.f}, {16.f, 16.f, 32.f}, from - glm::vec3{0.f, 0.f, 60.f}, MOVE_NORMAL);
        tr && !tr->startsolid && tr->fraction < 1.f)
    {
        z = tr->endpos[2];
    }
    Cbuf_InsertText(va("setpos %g %g %g 10 %g 0\n",
                       static_cast<double>(x),
                       static_cast<double>(g.y),
                       static_cast<double>(z),
                       static_cast<double>(g.yaw)));
    pt.frame = 0;
}

void measure(const Body& b, Worst& w)
{
    const Bind& bd   = bind();
    const float drop = terrainDropZ();
    if (drop < w.drop)
    {
        w.drop = drop;
        w.spot = pt.spot;
    }
    w.headPelvis       = za::max(w.headPelvis, hands::current().head.z - b.bones[Pelvis].pos.z);
    const float ankleH = bd.pos[FootL].z * b.m2w;
    for (int side = 0; side < 2; side++)
    {
        const int       thigh = side == 0 ? ThighL : ThighR;
        const glm::vec3 hip   = b.bones[thigh].pos;
        const glm::vec3 knee  = b.bones[thigh + 1].pos;
        const glm::vec3 ankle = b.bones[thigh + 2].pos;
        w.footOff             = za::max(w.footOff, za::abs(ankle.z - ankleH - b.footFloorZ));
        const glm::vec3 u     = glm::normalize(knee - hip);
        const glm::vec3 v     = glm::normalize(ankle - knee);
        w.knee                = za::max(w.knee, glm::degrees(za::acos(za::clamp(glm::dot(u, v), -1.f, 1.f))));
    }
}

void merge(Worst& into, const Worst& w, int spot)
{
    if (w.drop < into.drop)
    {
        into.drop = w.drop;
        into.spot = spot;
    }
    into.footOff    = za::max(into.footOff, w.footOff);
    into.knee       = za::max(into.knee, w.knee);
    into.headPelvis = za::max(into.headPelvis, w.headPelvis);
}

void printWorst(const char* name, int spot, const Worst& w)
{
    Con_Printf("bodyplank: %s%s%s: drop %.2f (spot %d), feet off the deck %.2f, knees %.1f deg, eye over the pelvis %.2f\n",
               name,
               spot >= 0 ? " spot " : "",
               spot >= 0 ? va("%d", spot) : "",
               static_cast<double>(w.drop),
               w.spot,
               static_cast<double>(w.footOff),
               static_cast<double>(w.knee),
               static_cast<double>(w.headPelvis));
}

void verdicts()
{
    // The terrace's flat stone: standing as on level ground (the standing body's own small drop and its feet's height
    // there: the planks' are held to it).
    const Worst& c = pt.worst[0];
    printWorst(groups[0].name, -1, c);
    ptCheck(c.drop > -6.f && c.footOff < 4.f && c.knee < 90.f,
            "%s: standing on level ground (drop %.2f > -6, feet off %.2f < 4, knees %.1f < 90)",
            groups[0].name,
            c.drop,
            c.footOff,
            c.knee);
    for (int i = 1; i < groupCount; i++)
    {
        const Group& g = groups[i];
        const Worst& w = pt.worst[i];
        printWorst(g.name, -1, w);
        // (before the fix, at the cracks: the body 12 units down, the feet 7.5 in them, the knees 120-156 degrees; in a
        // headset the trunk 12 under the neck: the head floating over it)
        ptCheck(w.drop > c.drop - 1.5f,
                "%s: the body not sunk under the deck (drop %.2f units; the terrace's %.2f - 1.5)",
                g.name,
                w.drop,
                c.drop);
        ptCheck(w.footOff < c.footOff + 1.5f,
                "%s: the feet on the planks (%.2f units off; the terrace's %.2f + 1.5)",
                g.name,
                w.footOff,
                c.footOff);
        ptCheck(w.knee < c.knee + 20.f,
                "%s: standing, the knees as on level ground (%.1f deg; the terrace's %.1f + 20)",
                g.name,
                w.knee,
                c.knee);
        ptCheck(w.headPelvis < c.headPelvis + 2.f,
                "%s: the head on the neck (the eye %.2f over the pelvis; the terrace's %.2f + 2)",
                g.name,
                w.headPelvis,
                c.headPelvis);
    }
    pt.group = -1;
    pt.tally.verdict("bodyplank");
}

void ptFrame(const Body& b)
{
    auto& gait = qvr::avatar::detail::activeMotion().gait;
    if (pt.group < 0 || pt.hostFrame == host_framecount)
    {
        return;
    }
    pt.hostFrame = host_framecount;
    if (++pt.frame > settleFrames)
    {
        measure(b, pt.here);
    }
    if (pt.frame < settleFrames + measureFrames)
    {
        return;
    }
    if (pt.verbose)
    {
        printWorst(groups[pt.group].name, pt.spot, pt.here);
        Con_Printf("bodyplank:   floors: box %.2f smooth %.2f middle %.2f (%d) feet %.2f (%d) %.2f (%d) terrainDrop %.2f vrFloorOff %.2f onground %d\n",
                   static_cast<double>(b.footFloorZ),
                   static_cast<double>(gait.smoothFloorZ),
                   static_cast<double>(gait.centerGroundZ),
                   gait.centerGroundValid ? 1 : 0,
                   static_cast<double>(gait.feet[0].groundZ),
                   gait.feet[0].groundValid ? 1 : 0,
                   static_cast<double>(gait.feet[1].groundZ),
                   gait.feet[1].groundValid ? 1 : 0,
                   static_cast<double>(gait.terrainDrop),
                   static_cast<double>(gait.vrFloorOff),
                   onGround() ? 1 : 0);
    }
    merge(pt.worst[pt.group], pt.here, pt.spot);
    pt.here = Worst{};
    if (++pt.spot >= groups[pt.group].count)
    {
        pt.spot = 0;
        if (++pt.group >= groupCount)
        {
            verdicts();
            return;
        }
    }
    place();
}

void test_f()
{
    pt = PlankTest{};
    if (!cl.worldmodel || !q_strcasestr(cl.worldmodel->name, "vrstart") || vr_body_mode.value < 1.f)
    {
        Con_Printf("bodyplank: FAIL needs map vrstart (its bridge and hut) and a body (vr_body_mode 1 or more)\n");
        testkit::verdict("bodyplank", 0, 1);
        return;
    }
    pt.verbose = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "verbose");
    Cbuf_InsertText("-forward\n-back\n-moveleft\n-moveright\n-jump\n");
    pt.group = 0;
    place();
}

} // namespace

void plankTestFrame(const Body& b)
{
    if (!posingOther())
    {
        ptFrame(b);
    }
}

void initPlankTest()
{
    Cmd_AddCommand("vr_body_plank_test", test_f);
}

} // namespace qvr::avatar::detail
