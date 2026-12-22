#include "vr_svstatus.hpp"
#include <cstdlib>
// vr_burnfx_test.cpp -- vr_burnfx_test [map]: a lit torch HELD in the hand (VR's or the flat screen's) brought to hanging
// moss, a cobweb and grass: each burns, sounds and smokes, then falls silent (vr_burnfx.hpp). His VR note 2026-12-12
// 17:02: "the moss doesn't seem to react if I'm holding a torch in my hand and putting the fire on the moss".

#include "vr_burnfx.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec2.hpp>

#include "q_types.h"
#include "client.h"
#include "client_seat.h"
#include "host.h"
#include "input.h"
#include "vr_seat_ctx.hpp"
#include "Zancle/Math/Abs.hpp"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "render.h"

#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_flatplay.hpp"
#include "vr_grass.hpp"
#include "vr_grassburn.hpp"
#include "vr_held.hpp"
#include "vr_hotsources.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "tunables/vr_tunables_moss.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "vr_walltorch.hpp"

namespace qvr::burnfx
{
namespace
{

constexpr const char* TEST        = "vr_burnfx_test";
constexpr int         GIVE_UP     = 72 * 40; // frames a step may wait
constexpr int         SETTLE      = 60;      // frames in the map before the torch is asked for
constexpr int         HOLD        = 90;      // frames the fire is held at a thing
constexpr int         MOVES       = 12;      // times the fire's place may be put right
constexpr float       LOWER       = 16.f;    // units under its place you take the torch at
constexpr float       PLACED      = 2.f;     // units: the fire this near where it is wanted is there
constexpr float       SMALL_PATCH = 4.f;     // the amount a small patch tells (four cells of grass)
constexpr float       QUIET       = 0.3f;    // the level it may sound at most
// Cells of grass a torch let go may light before it is out: a patch. (Lying still it burns a circle 10.5 units wide to
// each side, growing to 26: 34 cells. Rolling down a hill it leaves a trail instead, as long as the hill.)
constexpr float LYING_MOST  = 40.f;
constexpr float LYING_LEAST = 4.f;  // (and fresh grass under it does burn)
constexpr float LET_GO      = 52.f; // units over the grass its flame is let go at: too high to burn it from the hand
constexpr float LIES        = 48.f; // units from where it was let go: it lay, it did not roll off

constexpr glm::vec3 NEAR_VRSTART{196.f, -409.f, 134.f}; // the moss he held a torch to (note vrstart_2026-12-12_17-02-43)

enum class Step : za::U8
{
    Off,
    Load,
    Near,  // put near the moss to look for (the map's hint)
    Take,  // the torch made, taken
    Goto,  // the fire brought to the thing
    Hold,  // held there
    Cool,  // nothing more to burn there: the fire dies, silent
    Rid,   // the torches let go until now burn out, or what they light on their way would be the next one's
    Lying, // the torch let go where it burnt the grass: it lights a patch while it dies, then nothing, silent
    Small, // a small patch told: near silent
    Field, // a field burning at once (a flamethrower's): bounded, its cost
};
enum Thing : int
{
    Moss,
    Web,
    Grass,
    Things
};
constexpr const char* THING_NAMES[Things] = {"hanging moss", "a cobweb", "grass"};

struct Test
{
    Step           step{Step::Off};
    testkit::Tally tally;
    za::String     map;
    int            frames{0};
    int            settled{0};
    int            thing{0};
    int            moves{0};
    int            waitMove{0};
    glm::vec3      want{0.f};  // where the flame's foot is wanted
    glm::vec3      reach{0.f}; // the flame's foot from you, the torch held still
    glm::vec3      hint{0.f};  // where moss is looked for (none: where the map starts you)
    glm::vec3      root{0.f};  // the strand's root, the web's middle, the floor's spot
    float          len{0.f};
    float          peak{0.f}; // the loudest level while held
    int            voices{0}; // the most loops playing
    Stats          before;
    int            done{0};
    float          lastTold{0.f}; // the amount told when something last caught, and frames since
    int            since{0};
    int            looked{0}, noAhead{0}, noBody{0}, noWay{0}; // places looked at for a thing, and why not
    bool           lain{false};                                // the torch was let go (Lying)
    int            outAt{-1};                                  // the frame of Lying the torch went out at
    float          toldOut{0.f};                               // the amount told by then
    glm::vec3      letGo{0.f};                                 // the torch's flame then, and how far it got
    float          rolled{0.f};
};
// seat-shared: one test at a time, the local game's (it loads maps).
Test t;

// `n` frames for the commands before to act (the console's wait is of one).
void waits(const int n)
{
    for (int i = 0; i < n; ++i)
    {
        Cbuf_AddText("wait\n");
    }
}

void check(const bool ok, const char* what)
{
    if (t.tally.check(ok, TEST, what))
    {
        Con_Printf("%s: PASS %s\n", TEST, what);
    }
}

void go(const Step s)
{
    t.step    = s;
    t.frames  = 0;
    t.settled = 0;
}

void finish()
{
    Cbuf_AddText("-grabright\nreset vr_tree_burn\n");
    t.tally.verdict(TEST);
    t.step = Step::Off;
}

[[nodiscard]] bool openAir(const glm::vec3& p)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, cl.worldmodel);
    return leaf && leaf->contents == CONTENTS_EMPTY;
}

// Whether the way from `a` to `b` is free of the world, `around` units to its sides too.
[[nodiscard]] bool clearWay(const glm::vec3& a, const glm::vec3& b, const float around)
{
    const glm::vec3 sides[] = {{0.f, 0.f, 0.f}, {around, 0.f, 0.f}, {-around, 0.f, 0.f}, {0.f, around, 0.f}, {0.f, -around, 0.f}};
    for (const glm::vec3& side : sides)
    {
        const glm::vec3 from = a + side;
        const glm::vec3 to   = b + side;
        vec3_t          v{from.x, from.y, from.z}, w{to.x, to.y, to.z}, hit;
        TraceLine(v, w, hit);
        if (!openAir(from) || hit[0] != 0.f || hit[1] != 0.f || hit[2] != 0.f) // (zero: nothing hit)
        {
            return false;
        }
    }
    return true;
}

// The flame of the lit torch held: its foot and tip; false: none.
[[nodiscard]] bool heldFlame(glm::vec3& foot, glm::vec3& tip)
{
    for (int h = 0; h < 2; ++h)
    {
        const int ent = held::heldEntity(h);
        if (ent > 0 && walltorch::flame(ent, foot, tip))
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] glm::vec3 playerAt()
{
    const entity_t& e = cl_entities[cl.viewentity];
    return glm::vec3{e.origin[0], e.origin[1], e.origin[2]};
}

// A place the flame's foot can be brought to with you in the open there, the torch held as it was first.
[[nodiscard]] bool standsOpen(const glm::vec3& footAt)
{
    const glm::vec3 you = footAt - t.reach;
    const float     yaw = glm::radians(static_cast<float>(cl.viewangles[YAW]));
    const glm::vec3 ahead{za::cos(yaw) * 48.f, za::sin(yaw) * 48.f, -LOWER}; // (where the torch is made)
    ++t.looked;
    if (!openAir(you + ahead) || !openAir(you + ahead * 0.5f))
    {
        ++t.noAhead;
        return false;
    }
    for (const float dz : {-LOWER - 22.f, 0.f, 26.f})
    {
        if (!openAir(you + glm::vec3{0.f, 0.f, dz}))
        {
            ++t.noBody;
            return false;
        }
    }
    // (the stick under the foot, and all of it raised from where it is taken)
    if (!clearWay(footAt - glm::vec3{0.f, 0.f, LOWER + 24.f}, footAt, 2.f))
    {
        ++t.noWay;
        return false;
    }
    return true;
}

[[nodiscard]] bool webOpen(const glm::vec3& middle)
{
    return standsOpen(middle - glm::vec3{0.f, 0.f, 16.f});
}

// Where the flame's foot goes for thing `k`; false: none on this map.
[[nodiscard]] bool target(const int k)
{
    if (k == Moss)
    {
        // (its foot at the strand's middle: the flame among the moss, its tip over the strands' roots)
        if (!ambmoss::pickStrand(playerAt(), &standsOpen, t.root, t.len))
        {
            return false;
        }
        t.want = t.root - glm::vec3{0.f, 0.f, t.len * 0.5f};
        return true;
    }
    if (k == Web)
    {
        if (!ambwebs::pickWeb(playerAt(), &webOpen, t.root))
        {
            return false;
        }
        t.want = t.root - glm::vec3{0.f, 0.f, 16.f};
        return true;
    }
    if (!grass::ready() || !grass::landSample(t.root))
    {
        return false;
    }
    t.want = t.root + glm::vec3{0.f, 0.f, 8.f};
    return true;
}

// How burnt the thing is now, 0..1.
[[nodiscard]] float burnt(const int k)
{
    return k == Moss  ? ambmoss::strandBurn(t.root)
           : k == Web ? (ambwebs::webBurns(t.root) ? 1.f : 0.f)
                      : grass::burnmap::read(t.root);
}

// The torch made ahead of you and taken in the main hand (the mock headset's raised ahead; the flat screen's needs none).
void takeTorch(const int ahead = 48)
{
    Cbuf_AddText("-grabright\nvr_mock_button main grip 0\n");
    waits(10);
    Cbuf_AddText(
        "vr_mock_hand main 0.1 1.25 -0.45 70 0 0\nvr_mock_hand off -0.25 0.85 -0.15 0 0 0\n"
        "vr_physics_spawn light_torch_small_walltorch ");
    Cbuf_AddText(va("%d 0\n", ahead));
    waits(20);
    // The grip solver uses the actual point of contact. Put the handle in the palm before taking
    // the torch, as in grip_pickups_test. A distant forced grab can catch the burning end.
    if (flatplay::active())
        Cbuf_AddText("+grabright\nvr_mock_button main grip 1\nvr_test_walltorch_shot 24\n");
    else
        Cbuf_AddText(
            "vr_rigid_place near:light_torch_small_walltorch main -1.4 0 -2.37 90 0 0 -10 0 0\n"
            "+grabright\nvr_mock_button main grip 1\n");
}

// A lit torch taken by the place its flame is wanted at (t.want), then brought there (Goto). You are put there first,
// `lower` units under your place, and the torch is taken there: a held one is let go over a long jump.
void bringTorch(const float lower, const bool laidOver)
{
    const glm::vec3 to = t.want - t.reach - glm::vec3{0.f, 0.f, lower};
    Cbuf_AddText(va("-grabright\nvr_mock_button main grip 0\nsetpos %.2f %.2f %.2f\n", to.x, to.y, to.z));
    waits(20);
    takeTorch();
    if (laidOver)
    {
        waits(40);
        Cbuf_AddText("vr_mock_hand main 0.1 1.0 -0.45 10 0 0\n"); // (the torch laid over towards the grass)
    }
    t.before   = stats();
    t.peak     = 0.f;
    t.voices   = 0;
    t.moves    = 0;
    t.waitMove = 120;
}

void nextThing()
{
    for (; t.thing < Things; ++t.thing)
    {
        if (target(t.thing))
        {
            Con_Printf("%s: %s at %.0f %.0f %.0f: the flame's foot to %.0f %.0f %.0f\n",
                       TEST,
                       THING_NAMES[t.thing],
                       t.root.x,
                       t.root.y,
                       t.root.z,
                       t.want.x,
                       t.want.y,
                       t.want.z);
            bringTorch(t.thing == Grass ? -44.f : LOWER, t.thing == Grass);
            go(Step::Goto);
            return;
        }
        Con_Printf("%s: no %s to reach on %s (%d places looked at: %d no room ahead, %d for you, %d for the torch)\n",
                   TEST,
                   THING_NAMES[t.thing],
                   t.map.cStr(),
                   t.looked,
                   t.noAhead,
                   t.noBody,
                   t.noWay);
    }
    // A torch let go over grass (torchrope t1; his note 2026-12-12 23:05): level, or it rolls down the hill and what it
    // lights is as long as that (torchgrass: 39 cells on one compile of the hub's map, 64 on the next), and not yet burnt.
    if (!t.lain)
    {
        t.lain = true;
        if (grass::ready() && grass::landSpot(t.root))
        {
            t.want = t.root + glm::vec3{0.f, 0.f, LET_GO};
            Cbuf_AddText(flatplay::active() ? "impulse 47\n" : "-grabright\nvr_mock_button main grip 0\n");
            go(Step::Rid);
            return;
        }
        check(t.map != "vrstart", va("no level grass on %s to let a torch go over", t.map.cStr()));
    }
    // A small patch: told, hardly heard
    check(t.done > 0, va("%d of the three burnt by the held torch on this map", t.done));
    clear();
    lit(playerAt() + glm::vec3{40.f, 0.f, 0.f}, SMALL_PATCH);
    t.peak = 0.f;
    go(Step::Small);
}

void test_f()
{
    if (t.step != Step::Off)
    {
        Con_Printf("%s: already running\n", TEST);
        return;
    }
    t      = Test{};
    t.map  = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "vrstart"};
    t.hint = t.map == "vrstart" ? NEAR_VRSTART : glm::vec3{0.f};
    if (Cmd_Argc() > 4)
    {
        t.hint = glm::vec3{static_cast<float>(atof(Cmd_Argv(2))),
                           static_cast<float>(atof(Cmd_Argv(3))),
                           static_cast<float>(atof(Cmd_Argv(4)))};
    }
    // (the hub's pines hang over its grass: the held torch lights them too, and they tell theirs: vr_tree_test)
    Cbuf_AddText(va("vr_tree_burn 0\nmap %s\n", Cmd_Quote(t.map.cStr())));
    go(Step::Load);
}

// ---- the scenes (Debug menu; pictures and sound levels): a held torch burns one thing ahead of you, from its side -----

enum class Act : za::U8
{
    Off,
    Place, // you put before it, the view at its height
    Take,  // the torch taken
    Rest,  // held to its side: a shot
    Touch, // brought to it: a shot as it has caught, a shot as it burns
    After, // taken away: a shot
};

struct Scene
{
    Act       act{Act::Off};
    int       thing{0};
    int       frames{0};
    int       still{0};
    float     away{40.f}; // units from the eye to the thing
    float     side{7.f};  // units to its right the flame is held at it
    float     up{0.f};    // units the eye is over the thing (looking at it)
    bool      shots{true};
    float     kept[3]{}; // the flames' reaches (moss, webs, grass), 0 while the torch is taken
    glm::vec3 eye{0.f};
    glm::vec3 fwd{0.f};
    glm::vec3 right{0.f};
    glm::vec3 hand{0.2f, 1.3f, -0.45f}; // the mock hand, metres: right, up, back
    float     best{-1.f};               // the brightest place found, its light
    glm::vec3 bestAt{0.f};
    float     bestYaw{0.f};
};
// seat-shared: one scene at a time, the local game's.
Scene sc;

[[nodiscard]] float lightAt(const glm::vec3& p)
{
    vec3_t       v{p.x, p.y, p.z};
    lightcache_t cache{};
    return static_cast<float>(R_LightPoint(v, 0.f, &cache));
}

[[nodiscard]] glm::vec3 dirOf(const float yaw)
{
    return glm::vec3{za::cos(glm::radians(yaw)), za::sin(glm::radians(yaw)), 0.f};
}

// The best way to look at a thing with its middle at `at`, if any; never true: every one is looked at.
[[nodiscard]] bool consider(const glm::vec3& at)
{
    const float light = lightAt(at);
    for (float yaw = 0.f; yaw < 360.f && light > sc.best; yaw += 45.f)
    {
        const glm::vec3 fwd   = dirOf(yaw);
        const glm::vec3 right = dirOf(yaw - 90.f);
        const glm::vec3 eye   = at - fwd * sc.away;
        const glm::vec3 low{0.f, 0.f, sc.thing == Grass ? 0.f : -8.f};
        if (clearWay(eye, at + low, 3.f) && clearWay(at + right * 32.f - fwd * 12.f + low, at + right * 6.f + low, 3.f) &&
            clearWay(eye + right * 12.f + low * 2.f, at + right * 30.f + low * 2.f, 3.f) && openAir(eye + low * 7.f) &&
            openAir(eye - fwd * 14.f))
        {
            sc.best    = light;
            sc.bestAt  = at;
            sc.bestYaw = yaw;
            break;
        }
    }
    return false;
}

void shot(const char* what)
{
    Con_Printf("vr_burnfx_scene: %s (%.2f burnt)\n", what, burnt(sc.thing));
    if (sc.shots)
    {
        Cbuf_AddText("screenshot\n");
    }
}

void act(const Act a)
{
    sc.act    = a;
    sc.frames = 0;
    sc.still  = 0;
}

// The mock hand moved so that the flame's foot comes to `want` (the torch tipped down to grass: the floor holds one
// upright too high); how far it is off.
float reachFor(const glm::vec3& want, const glm::vec3& foot)
{
    const glm::vec3 off = want - foot;
    if (sc.frames % 6 == 0)
    {
        sc.hand += glm::vec3{glm::dot(off, sc.right), off.z, -glm::dot(off, sc.fwd)} * (0.7f / 38.f);
        sc.hand = glm::clamp(sc.hand, glm::vec3{-1.5f, -0.4f, -2.2f}, glm::vec3{2.f, 2.6f, 0.3f});
        Cbuf_AddText(va("vr_mock_hand main %.3f %.3f %.3f %d 0 0\n",
                        sc.hand.x,
                        sc.hand.y,
                        sc.hand.z,
                        sc.thing == Grass && sc.act == Act::Touch ? -10 : 70));
        if (sc.frames % 72 == 0)
        {
            Con_DPrintf("vr_burnfx_scene: the flame %.1f %.1f %.1f off (right, up, ahead), the hand at %.2f %.2f %.2f m\n",
                        -glm::dot(off, sc.right),
                        -off.z,
                        -glm::dot(off, sc.fwd),
                        sc.hand.x,
                        sc.hand.y,
                        sc.hand.z);
        }
    }
    return glm::length(off);
}

void scene_f()
{
    if (Cmd_Argc() < 2 || !cl.worldmodel || cl.viewentity <= 0)
    {
        Con_Printf(
            "vr_burnfx_scene <moss|web|grass> [away 40] [side 7] [shots 1] [x y z yaw up]: a held torch burns one ahead of "
            "you (the mock headset): pictures of it before, as it catches, as it burns, after\n");
        return;
    }
    sc       = Scene{};
    sc.thing = Cmd_Argv(1)[0] == 'm' ? Moss : Cmd_Argv(1)[0] == 'w' ? Web : Grass;
    sc.away  = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : sc.away;
    sc.side  = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : sc.side;
    sc.shots = Cmd_Argc() <= 4 || atof(Cmd_Argv(4)) != 0.0;
    glm::vec3 root{0.f};
    float     len = 0.f;
    if (Cmd_Argc() > 8) // (the place and the heading given)
    {
        sc.bestAt  = glm::vec3{static_cast<float>(atof(Cmd_Argv(5))),
                               static_cast<float>(atof(Cmd_Argv(6))),
                               static_cast<float>(atof(Cmd_Argv(7)))};
        sc.bestYaw = static_cast<float>(atof(Cmd_Argv(8)));
        sc.best    = lightAt(sc.bestAt);
        sc.up      = Cmd_Argc() > 9 ? static_cast<float>(atof(Cmd_Argv(9))) : 0.f;
        if (sc.thing == Web)
        {
            (void)ambwebs::pickWeb(sc.bestAt, [](const glm::vec3&) { return true; }, sc.bestAt);
        }
        else if (sc.thing == Grass) // (the floor under it)
        {
            vec3_t from{sc.bestAt.x, sc.bestAt.y, sc.bestAt.z}, to{sc.bestAt.x, sc.bestAt.y, sc.bestAt.z - 400.f}, hit{};
            TraceLine(from, to, hit);
            sc.bestAt.z = hit[2] + 12.f;
        }
    }
    else if (sc.thing == Moss)
    {
        (void)ambmoss::pickStrand(playerAt(), &consider, root, len);
    }
    else if (sc.thing == Web)
    {
        (void)ambwebs::pickWeb(playerAt(), &consider, root);
    }
    else if (grass::landSample(root))
    {
        (void)consider(root + glm::vec3{0.f, 0.f, 12.f});
    }
    if (sc.best < 0.f)
    {
        Con_Printf("vr_burnfx_scene: no %s with room round it near you\n", THING_NAMES[sc.thing]);
        return;
    }
    t      = Test{};
    t.root = sc.bestAt;
    if (sc.thing == Moss)
    {
        // (the strand itself: the nearest to that middle)
        (void)ambmoss::pickStrand(sc.bestAt, [](const glm::vec3&) { return true; }, t.root, t.len);
    }
    else if (sc.thing == Grass)
    {
        t.root.z -= 12.f;
    }
    sc.fwd   = dirOf(sc.bestYaw);
    sc.right = dirOf(sc.bestYaw - 90.f);
    sc.eye   = sc.bestAt - sc.fwd * sc.away + glm::vec3{0.f, 0.f, sc.up};
    Con_Printf("vr_burnfx_scene: %s at %.0f %.0f %.0f, light %.0f, seen from %.0f %.0f %.0f yaw %.0f\n",
               THING_NAMES[sc.thing],
               sc.bestAt.x,
               sc.bestAt.y,
               sc.bestAt.z,
               sc.best,
               sc.eye.x,
               sc.eye.y,
               sc.eye.z,
               sc.bestYaw);
    // (the headset turns the view's pitch, not setpos)
    Cbuf_AddText(va("god\nnotarget\nnoclip 1\nsetpos %.2f %.2f %.2f 0 %.1f 0\nvr_mock_look %.1f 0\n",
                    sc.eye.x,
                    sc.eye.y,
                    sc.eye.z,
                    sc.bestYaw,
                    glm::degrees(za::atan2(sc.up, sc.away))));
    act(Act::Place);
}

void sceneFrame()
{
    if (sc.act == Act::Off)
    {
        return;
    }
    if (++sc.frames > GIVE_UP)
    {
        Con_Printf("vr_burnfx_scene: gave up at step %d\n", static_cast<int>(sc.act));
        act(Act::Off);
        return;
    }
    glm::vec3  foot{0.f}, tip{0.f};
    const bool have = heldFlame(foot, tip);
    // (the flame's foot: a little under the thing's middle)
    const glm::vec3 at = sc.bestAt - glm::vec3{0.f, 0.f, sc.thing == Web ? 12.f : sc.thing == Grass ? 6.f : 8.f};
    // (within an arm's reach of the eye; under what hangs, over what grows)
    const glm::vec3 rest = sc.thing == Grass ? at + sc.right * 28.f - sc.fwd * 8.f + glm::vec3{0.f, 0.f, 22.f}
                                             : at + sc.right * 22.f - sc.fwd * 18.f - glm::vec3{0.f, 0.f, 26.f};
    switch (sc.act)
    {
        case Act::Place:
        {
            const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            if (sc.frames % 20 == 0 && glm::distance(view, sc.eye) > 1.f)
            {
                const glm::vec3 to = playerAt() + sc.eye - view;
                Cbuf_AddText(va("setpos %.2f %.2f %.2f\n", to.x, to.y, to.z));
                return;
            }
            if (sc.frames > 120)
            {
                sc.kept[0] = vr_moss_burn.value;
                sc.kept[1] = vr_amb_webs_burn.value;
                sc.kept[2] = vr_grass_burn_flame.value;
                Cbuf_AddText("vr_moss_burn 0\nvr_amb_webs_burn 0\nvr_grass_burn_flame 0\n");
                takeTorch(26);
                act(Act::Take);
            }
            return;
        }
        case Act::Take:
            sc.still = have ? sc.still + 1 : 0;
            if (sc.still > 40)
            {
                act(Act::Rest);
            }
            return;
        case Act::Rest:
            if (have && reachFor(rest, foot) < 4.f && sc.frames > 72 * 3) // (its trail gone)
            {
                shot("before");
                waits(2);
                Cbuf_AddText(va("vr_moss_burn %g\nvr_amb_webs_burn %g\nvr_grass_burn_flame %g\n",
                                static_cast<double>(sc.kept[0]),
                                static_cast<double>(sc.kept[1]),
                                static_cast<double>(sc.kept[2])));
                act(Act::Touch);
            }
            return;
        case Act::Touch:
        {
            const float off = have && sc.still == 0 ? reachFor(at + sc.right * sc.side, foot) : 0.f;
            sc.still        = sc.still > 0 || burnt(sc.thing) > 0.3f ? sc.still + 1 : 0;
            if (sc.still == (sc.thing == Web ? 8 : 14))
            {
                shot("catching");
            }
            if (sc.still == (sc.thing == Web ? 24 : 60)) // (a web is gone sooner)
            {
                shot("mid-burn");
                act(Act::After);
            }
            (void)off;
            return;
        }
        case Act::After:
            if (have)
            {
                (void)reachFor(rest, foot);
            }
            if (sc.frames == 72 * 4)
            {
                shot("after");
                Con_Printf("vr_burnfx_scene: done\n");
                act(Act::Off);
            }
            return;
        default:
            return;
    }
}

// ---- burncost: vr_burnfx_seats_test: two splitscreen seats see the same fire on the moss and the webs ----
// Run in a local coop game (maxplayers 2 or more), right before its map command (Misc/quakevr/burn_seats_test.sh: map
// vrstart, -flatscreenmode). Seat 2 joins by a mock pad; both are put on the mossy ledge of the cost runs
// (qvr-kit/review/repo_review/burncost/bench.sh), unclipped, looking the same way. Unlit, both views draw the moss and the webs, nothing
// alight. Then a blast's burn at the moss and every web near set on fire: 20 frames on, both views drew them on that
// frame, by one clock, the same strands, and the webs' vertices alight in both (ambmoss::seatDraw, ambwebs::seatDraw).
constexpr const char* SEATS_TEST = "vr_burnfx_seats_test";

enum class SeatStep
{
    Off,
    WaitGame,
    WaitJoined,
    Placed,
    Burning,
};

struct SeatsTest
{
    SeatStep       step{SeatStep::Off};
    int            frames{0};
    testkit::Tally tally;
};

SeatsTest seats; // seat-shared: the test's own state (it watches both seats)

[[nodiscard]] bool seatSignedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

void seatsCheck(const bool ok, const char* what)
{
    if (seats.tally.check(ok, SEATS_TEST, what))
    {
        Con_Printf("%s: PASS %s\n", SEATS_TEST, what);
    }
}

void seatsGo(const SeatStep s)
{
    seats.step   = s;
    seats.frames = 0;
}

void seatsEnd()
{
    seats.tally.verdict(SEATS_TEST);
    seats.step = SeatStep::Off;
}

void seatsFrame()
{
    if (seats.step == SeatStep::Off)
    {
        return;
    }
    if (++seats.frames > 72 * 60)
    {
        seatsCheck(false, va("step %d timed out", static_cast<int>(seats.step)));
        seatsEnd();
        return;
    }
    SeatDraw m0{}, m1{}, w0{}, w1{};
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        if (ctx.index() > 1)
            return;
        (ctx.index() ? m1 : m0) = ambmoss::seatDraw(ctx);
        (ctx.index() ? w1 : w0) = ambwebs::seatDraw(ctx);
    });
    const bool mossNow = m0.frame >= host_framecount - 1 && m1.frame >= host_framecount - 1;
    const bool websNow = w0.frame >= host_framecount - 1 && w1.frame >= host_framecount - 1;
    switch (seats.step)
    {
        case SeatStep::WaitGame:
            if (!(qvr::svstatus::local().supports(2) && seatSignedOn(0) && !cls.demoplayback))
            {
                return;
            }
            IN_MockPad(0, true);
            seatsCheck(seat::joinPad(0) == 1, "seat 2 joins by a pad");
            seatsGo(SeatStep::WaitJoined);
            return;
        case SeatStep::WaitJoined:
            if (!seatSignedOn(1) || !seat::plays(1))
            {
                return;
            }
            Cbuf_AddText(
                "vr_burnfx_glow 1\nseat 1 god\nseat 2 god\nseat 1 notarget\nseat 2 notarget\n"
                "seat 1 noclip 1\nseat 2 noclip 1\n"
                "seat 1 setpos -238 -576 185 0 135 0\nseat 2 setpos -238 -576 185 0 135 0\n");
            seatsGo(SeatStep::Placed);
            return;
        case SeatStep::Placed:
            if (seats.frames < 90)
            {
                return;
            }
            seatsCheck(mossNow && m0.drawn > 0 && m1.drawn > 0 && m0.alight == 0,
                       va("unlit: both seats' views draw the moss, none alight (%d and %d strands, %d alight)",
                          m0.drawn,
                          m1.drawn,
                          m0.alight));
            seatsCheck(websNow && w0.drawn > 0 && w1.drawn > 0 && w0.alight == 0 && w1.alight == 0,
                       va("unlit: both draw the webs, none alight (%d and %d vertices; %d and %d alight)",
                          w0.drawn,
                          w1.drawn,
                          w0.alight,
                          w1.alight));
            // The hub layout changes. Ignite a strand the map actually grew, as the save test does.
            seatsCheck(ambmoss::testDamage(1, 0) == 1, "ignited live moss");
            Cbuf_AddText("vr_amb_webs_burn_nearest all 1500\n");
            seatsGo(SeatStep::Burning);
            return;
        case SeatStep::Burning:
            if (seats.frames < 20)
            {
                return;
            }
            seatsCheck(mossNow && m0.alight > 0 && m0.drawn > 0 && m0.drawn == m1.drawn,
                       va("alight: both views draw the same burning moss on one frame (%d and %d strands drawn, %d alight "
                          "on the map; frames %d and %d)",
                          m0.drawn,
                          m1.drawn,
                          m0.alight,
                          m0.frame,
                          m1.frame));
            seatsCheck(websNow && w0.alight > 0 && w1.alight > 0 && za::abs(w0.alight - w1.alight) * 10 <= w0.alight,
                       va("alight: both views draw the webs' fire (%d and %d vertices alight of %d and %d)",
                          w0.alight,
                          w1.alight,
                          w0.drawn,
                          w1.drawn));
            seatsCheck(za::abs(m0.clock - m1.clock) <= 0.02f && za::abs(w0.clock - w1.clock) <= 0.02f &&
                           za::abs(m0.clock - w0.clock) <= 0.02f,
                       va("by one clock (the moss's %.3f and %.3f, the webs' %.3f and %.3f)",
                          static_cast<double>(m0.clock),
                          static_cast<double>(m1.clock),
                          static_cast<double>(w0.clock),
                          static_cast<double>(w1.clock)));
            seatsEnd();
            return;
        default:
            return;
    }
}

void seatsTest_f()
{
    seats      = SeatsTest{};
    seats.step = SeatStep::WaitGame;
}

} // namespace

void testInit()
{
    Cmd_AddCommand(SEATS_TEST, seatsTest_f); // (burncost: in a local coop game, before its map: burn_seats_test.sh)
    Cmd_AddCommand("vr_burnfx_scene", scene_f);
    Cmd_AddCommand(TEST, test_f); // vr_burnfx_test [map [x y z]]: the held torch at the moss near there, a web, grass
}

void testFrame()
{
    seatsFrame();
    if (t.step == Step::Off)
    {
        sceneFrame();
        return;
    }
    if (++t.frames > GIVE_UP)
    {
        check(false,
              va("step %d timed out (%s)", static_cast<int>(t.step), t.thing < Things ? THING_NAMES[t.thing] : "the end"));
        finish();
        return;
    }
    if (cls.state != ca_connected || cls.signon != SIGNONS || !cl.worldmodel || cl.viewentity <= 0 ||
        cl.viewentity >= cl.num_entities)
    {
        t.settled = 0;
        return;
    }
    const Stats s = stats();
    t.since       = s.told == t.lastTold ? t.since + 1 : 0;
    t.lastTold    = s.told;
    glm::vec3  fire{0.f}, tip{0.f};
    const bool have = heldFlame(fire, tip);
    switch (t.step)
    {
        case Step::Load:
            if (++t.settled < SETTLE)
            {
                return;
            }
            check(s.alight == 0 && s.told == 0.f,
                  va("a map's own flames burn what is at them unheard (%.1f told, %d alight)", s.told, s.alight));
            Cbuf_AddText("god\nnotarget\nnoclip 1\n");
            waits(10);
            takeTorch();
            go(Step::Take);
            return;
        case Step::Take:
            t.settled = have ? t.settled + 1 : 0;
            if (t.settled < SETTLE)
            {
                return;
            }
            t.reach = fire - playerAt();
            check(true,
                  va("a lit wall torch held in the hand (its flame's foot %.0f %.0f %.0f from you)",
                     t.reach.x,
                     t.reach.y,
                     t.reach.z));
            if (t.hint != glm::vec3{0.f})
            {
                Cbuf_AddText(va("setpos %.2f %.2f %.2f\n", t.hint.x, t.hint.y, t.hint.z));
            }
            go(Step::Near);
            return;
        case Step::Near:
            if (++t.settled < SETTLE)
            {
                return; // (the moss and the webs there grown)
            }
            nextThing();
            return;
        case Step::Goto:
        {
            if (!have)
            {
                return; // (times out: the torch dropped)
            }
            if (t.waitMove > 0)
            {
                --t.waitMove;
                return;
            }
            const glm::vec3 off = t.want - fire;
            t.peak              = za::max(t.peak, s.level);
            t.voices            = za::max(t.voices, s.voices);
            if (glm::length(off) > PLACED && t.moves < MOVES)
            {
                const glm::vec3 to = playerAt() + off;
                Cbuf_AddText(va("setpos %.2f %.2f %.2f\n", to.x, to.y, to.z));
                ++t.moves;
                t.waitMove = 12;
                return;
            }
            if (t.thing == Things)
            {
                // (burncost: the flat screen lets go with its Drop key, impulse 47; a grip let go is VR's and did
                // nothing there: the torch stayed in the hand, alight, and "lies alight 9.0 s" failed)
                Cbuf_AddText(flatplay::active() ? "impulse 47\n" : "-grabright\nvr_mock_button main grip 0\n");
                t.before = stats();
                t.outAt  = -1;
                t.letGo  = fire;
                go(Step::Lying);
                return;
            }
            check(glm::length(off) < 12.f,
                  va("the held fire at %s (%.1f units off it)", THING_NAMES[t.thing], glm::length(off)));
            go(Step::Hold);
            return;
        }
        case Step::Hold:
        {
            t.peak   = za::max(t.peak, s.level);
            t.voices = za::max(t.voices, s.voices);
            if (t.frames < HOLD)
            {
                return;
            }
            const float b = burnt(t.thing);
            Con_Printf("%s: the flame from %.1f %.1f %.1f to z %.1f\n", TEST, fire.x, fire.y, fire.z, tip.z);
            const za::Span<const hot::Source> hots = hot::sources();
            for (za::SizeT i = 0; i < hots.size(); ++i)
            {
                const hot::Source& h = hots[i];
                if (glm::distance(h.at, fire) < 48.f)
                {
                    Con_Printf("%s:   %s at %.1f %.1f %.1f, foot %.1f tip %.1f, size %.1f x%.1f%s%s\n",
                               TEST,
                               hot::kindName(h.kind),
                               h.at.x,
                               h.at.y,
                               h.at.z,
                               h.bottom,
                               h.top,
                               h.size,
                               h.grow,
                               h.moving ? ", moving" : "",
                               h.standing ? ", standing" : "");
                }
            }
            check(b > 0.5f, va("%s burns at the held torch's fire (%.2f)", THING_NAMES[t.thing], b));
            check(s.told > t.before.told && t.peak > 0.f && s.puffs > t.before.puffs,
                  va("it is heard and smokes (%.1f told, level %.2f at most, %d puffs, %d embers, %d voices)",
                     s.told - t.before.told,
                     t.peak,
                     s.puffs - t.before.puffs,
                     s.embers - t.before.embers,
                     t.voices));
            check(t.voices <= FRONTS, va("few voices (%d)", t.voices));
            t.done += b > 0.5f ? 1 : 0;
            go(Step::Cool);
            return;
        }
        case Step::Cool:
            if (s.alight > 0 || s.voices > 0)
            {
                return;
            }
            check(t.since < 72 * 3,
                  va("the fire dies and falls silent %.1f s after the last thing caught",
                     static_cast<double>(t.since) / 72.0));
            ++t.thing;
            nextThing();
            return;
        case Step::Rid:
        {
            bool torch = false;
            for (const hot::Source& h : hot::sources())
            {
                torch = torch || h.kind == hot::Kind::Torch;
            }
            if (t.frames < 10 || torch || s.alight > 0)
            {
                return;
            }
            bringTorch(-24.f, false);
            go(Step::Goto);
            return;
        }
        case Step::Lying:
        {
            // A torch let go dies (vr_walltorch_die_time): alight it lights the grass under it, a patch; out, nothing.
            const float dies  = za::max(vr_walltorch_die_time.value, 0.1f);
            bool        torch = false;
            for (const hot::Source& h : hot::sources())
            {
                if (h.kind == hot::Kind::Torch)
                {
                    torch    = true;
                    t.rolled = za::max(t.rolled, glm::distance(glm::vec2{h.at}, glm::vec2{t.letGo}));
                }
            }
            if (torch && static_cast<float>(t.frames) < (dies + 3.f) * 72.f)
            {
                return;
            }
            if (t.outAt < 0)
            {
                t.outAt   = t.frames;
                t.toldOut = s.told;
            }
            if ((s.alight > 0 || s.voices > 0) && t.frames - t.outAt < 72 * 4)
            {
                return;
            }
            check(!torch && static_cast<float>(t.outAt) <= (dies + 1.f) * 72.f,
                  va("a torch let go lies alight %.1f s, then is out (it dies in %g s at most)",
                     static_cast<double>(t.outAt) / 72.0,
                     static_cast<double>(dies)));
            check(t.rolled < LIES,
                  va("it lies where it was let go (%.0f units off at most)", static_cast<double>(t.rolled)));
            check(t.toldOut - t.before.told > LYING_LEAST && t.toldOut - t.before.told < LYING_MOST,
                  va("alight, it lit %.1f cells of the grass under it (a patch: %.0f to %.0f)",
                     static_cast<double>(t.toldOut - t.before.told),
                     static_cast<double>(LYING_LEAST),
                     static_cast<double>(LYING_MOST)));
            check(s.told == t.toldOut && s.alight == 0 && s.voices == 0,
                  va("out, it lights nothing more and all is silent %.1f s later (%.1f told since, %d alight, %d heard)",
                     static_cast<double>(t.frames - t.outAt) / 72.0,
                     static_cast<double>(s.told - t.toldOut),
                     s.alight,
                     s.voices));
            nextThing();
            return;
        }
        case Step::Small:
            t.peak = za::max(t.peak, s.level);
            if (s.alight > 0 || t.frames < 10)
            {
                return;
            }
            check(t.peak > 0.f && t.peak < QUIET, va("a small patch is near silent (level %.2f of 1)", t.peak));
            clear();
            t.peak   = 0.f;
            t.voices = 0;
            go(Step::Field);
            return;
        case Step::Field:
        {
            // (forty burns a frame for a second, each a flamethrower's flame on fresh grass, over 400 units)
            for (int i = 0; i < 40 && t.frames <= 72; ++i)
            {
                const float a = static_cast<float>(i + t.frames * 40) * 2.39996f;
                const float d = 200.f * static_cast<float>(i) / 40.f;
                lit(playerAt() + glm::vec3{za::cos(a) * d, za::sin(a) * d, -24.f}, 6.f);
            }
            t.peak   = za::max(t.peak, s.level);
            t.voices = za::max(t.voices, s.voices);
            if (t.frames < 80 || s.alight > 0)
            {
                return;
            }
            check(t.peak > 0.9f && t.voices <= FRONTS &&
                      static_cast<float>(s.puffs) < 150.f * za::max(1.f, vr_burnfx_smoke.value) && s.embers < 200,
                  va("a whole field burning: level %.2f, %d voices, %d puffs, %d embers, out after %.1f s, %.3f ms a frame "
                     "at most",
                     t.peak,
                     t.voices,
                     s.puffs,
                     s.embers,
                     static_cast<double>(t.frames - 72) / 72.0,
                     s.mostMs));
            finish();
            return;
        }
        default:
            return;
    }
}

} // namespace qvr::burnfx
