// vr_burnfx_test.cpp -- vr_burnfx_test [map]: a lit torch HELD in the hand (VR's or the flat screen's) brought to hanging
// moss, a cobweb and grass: each burns, sounds and smokes, then falls silent (vr_burnfx.hpp). His VR note 2026-12-12
// 17:02: "the moss doesn't seem to react if I'm holding a torch in my hand and putting the fire on the moss".

#include "vr_burnfx.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include "q_types.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "render.h"

#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_grass.hpp"
#include "vr_grassburn.hpp"
#include "vr_held.hpp"
#include "vr_hotsources.hpp"
#include "vr_testkit.hpp"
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
    int            looked{0}, noAhead{0}, noBody{0}, noWay{0}; // places looked at for a thing, and why not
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
    Cbuf_AddText("-grabright\n");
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
void takeTorch()
{
    Cbuf_AddText("-grabright\nvr_mock_button main grip 0\n");
    waits(10);
    Cbuf_AddText(
        "vr_mock_hand main 0.1 1.25 -0.45 70 0 0\nvr_mock_hand off -0.25 0.85 -0.15 0 0 0\n"
        "vr_physics_spawn light_torch_small_walltorch 48 0\n");
    waits(20);
    Cbuf_AddText("+grabright\nvr_mock_button main grip 1\nvr_test_walltorch_shot 24\n");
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
            // (you put there first, a little lower, and the torch taken there: a held one is let go over a long jump)
            const glm::vec3 to = t.want - t.reach - glm::vec3{0.f, 0.f, t.thing == Grass ? -44.f : LOWER};
            Cbuf_AddText(va("-grabright\nvr_mock_button main grip 0\nsetpos %.2f %.2f %.2f\n", to.x, to.y, to.z));
            waits(20);
            takeTorch();
            if (t.thing == Grass)
            {
                waits(40);
                Cbuf_AddText("vr_mock_hand main 0.1 1.0 -0.45 10 0 0\n"); // (the torch laid over towards the grass)
            }
            t.before   = stats();
            t.peak     = 0.f;
            t.voices   = 0;
            t.moves    = 0;
            t.waitMove = 120;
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
    Cbuf_AddText(va("map %s\n", t.map.cStr()));
    go(Step::Load);
}

} // namespace

void testInit()
{
    Cmd_AddCommand(TEST, test_f); // vr_burnfx_test [map [x y z]]: the held torch at the moss near there, a web, grass
}

void testFrame()
{
    if (t.step == Step::Off)
    {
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
    glm::vec3   fire{0.f}, tip{0.f};
    const bool  have = heldFlame(fire, tip);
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
            check(true,
                  va("nothing more to burn, the fire dies and falls silent (%.1f s)", static_cast<double>(t.frames) / 72.0));
            ++t.thing;
            nextThing();
            return;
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
            check(t.peak > 0.9f && t.voices <= FRONTS && s.puffs < 150 && s.embers < 200,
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
