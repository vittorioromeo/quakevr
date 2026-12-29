// vr_treeboughs_test.cpp -- vr_tree_test, and the trees' commands for the Debug menu and the pictures (vr_treeboughs.hpp).

#include "vr_treeboughs.hpp"

#include "vr_burnfx.hpp"
#include "vr_device.hpp"
#include "vr_emissive.hpp"
#include "vr_flatplay.hpp"
#include "vr_geom.hpp"
#include "vr_grasscut.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/InitializerList.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>

#include "q_stdinc.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "render.h"

#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_t.hpp"

namespace qvr::treeboughs
{
namespace
{

constexpr const char* TEST    = "vr_tree_test";
constexpr int         SETTLE  = 90;
constexpr int         GIVE_UP = 8000; // frames any one step may wait (a safety net: "timed out")
constexpr float       PUSHED  = 0.05f;
constexpr float       EYE     = 22.f; // over the player's origin

enum class Step : za::U8
{
    Off,
    Load,
    Body,  // you, your head in the bough
    Rest,  // gone: it springs back
    Hand,  // (the headset) your hand in it
    Rest2, // and out
    Blast,
    Rest3,
    Cut,
    Burning,
    Dark, // burnt out: its light too
    Saving,
    Loading,
    Again, // the map loaded anew
    MidFire,
    MidSaving, // saved with the fire going
    MidLoading,
    Many, // more trees burning than may cast light
    Moved,
};

struct Test
{
    Step           step{Step::Off};
    testkit::Tally tally;
    za::String     map;
    int            frames{0}, settled{0};
    bool           left{false}; // the map was seen to go
    int            bough{-1};
    BoughInfo      was;
    float          most{0.f};
    float          told{0.f};
    za::U32        hash{0};
    int            mostAlight{0};
    float          light{0.f}, lightMost{0.f}, lightFirst{0.f}, lightJump{0.f}; // the trees' lights, summed
    float          lightLow{0.f}, lightHigh{0.f};                               // their height
    float          lightLater{0.f}; // the saved fire's, a moment later unsaved
    int            alight{0};
};
mem::Device<Test>   theTest; // one test at a time, the local game's (it loads maps)
[[nodiscard]] Test& test()
{
    return theTest;
}

void check(const bool ok, const char* what)
{
    test().tally.check(ok, TEST, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", TEST, what);
    }
}

void go(const Step s)
{
    test().step    = s;
    test().frames  = 0;
    test().settled = 0;
    test().left    = false;
    test().most    = 0.f;
}

void finish()
{
    testBody(glm::vec3{0.f}, 0.f);
    Cbuf_AddText("vr_mock_hand_aim main off\n");
    test().tally.verdict(TEST);
    test().step = Step::Off;
}

// The burning trees' lights as cast now, in this view's lights: how many, their trees, their brightness, their middle.
struct Lit
{
    int       lights{0}, trees{0};
    int       wide{0}; // ... reaching as far as only a shadowed one does
    float     sum{0.f};
    glm::vec3 at{0.f};
};
template <class Fn>
void forEachTreeLight(Fn&& fn) // fn(its number, the light)
{
    const double now = cl.time;
    for (const dlight_t& d : cl_dlights)
    {
        if (const int k = emissive::treeLightKey - d.key;
            k >= 0 && k < emissive::treeLightSlots * 2 && d.die >= now && d.radius > 0.f)
        {
            fn(k, d);
        }
    }
}

[[nodiscard]] Lit litNow()
{
    Lit  l;
    bool slots[emissive::treeLightSlots]{};
    forEachTreeLight([&](const int k, const dlight_t& d)
    {
        ++l.lights;
        slots[k / 2] = true;
        l.sum += d.color[0];
        l.at += geom::vec(d.origin) * d.color[0];
        l.wide += d.radius > 0.65f * vr_tree_burn_light_reach.value ? 1 : 0;
    });
    for (const bool s : slots)
    {
        l.trees += s ? 1 : 0;
    }
    l.at /= za::max(l.sum, 1e-6f);
    return l;
}

// Each frame a tree burns: the light's most, its first, its largest step from one frame to the next, its heights.
void watchLight()
{
    Test&     t = test();
    const Lit l = litNow();
    if (l.lights > 0 && t.lightMost <= 0.f)
    {
        t.lightFirst = l.sum;
        t.lightLow = t.lightHigh = l.at.z;
    }
    t.lightJump = za::max(t.lightJump, za::fabs(l.sum - t.light));
    t.lightMost = za::max(t.lightMost, l.sum);
    t.lightHigh = l.lights > 0 ? za::max(t.lightHigh, l.at.z) : t.lightHigh;
    t.light     = l.sum;
}

// The burning tree nearest to the eye (its light's nearer half) is lit: one of the lights is at it.
[[nodiscard]] bool nearestLit(const glm::vec3& eye)
{
    glm::vec3 at{0.f};
    float     best = 1e30f;
    for (const Blaze& z : blazes())
    {
        for (int k = 0; k < 2; ++k)
        {
            if (const float d = glm::length(z.at[k] - eye); z.heat[k] > 0.1f && d < best)
            {
                best = d;
                at   = z.at[k];
            }
        }
    }
    bool found = false;
    forEachTreeLight([&](int, const dlight_t& d) { found = found || glm::length(geom::vec(d.origin) - at) < 12.f; });
    return found;
}

// A full bough of each of the `most` trees nearest to `at` set alight. Returns the trees.
int burnTrees(const glm::vec3& at, const int most)
{
    int lit[8]{}, n = 0;
    while (n < most && n < 8)
    {
        int   best = -1;
        float dist = 1e30f;
        for (int i = 0; i < count(); ++i)
        {
            const BoughInfo b    = info(i);
            const float     d    = glm::length(b.middle - at);
            bool            done = b.tree < 0 || b.opaque <= 90;
            for (int k = 0; k < n; ++k)
            {
                done = done || lit[k] == b.tree;
            }
            if (!done && d < dist)
            {
                best = i;
                dist = d;
            }
        }
        if (best < 0)
        {
            break;
        }
        const BoughInfo b = info(best);
        (void)burn(b.tip, 14.f);
        lit[n++] = b.tree;
    }
    return n;
}

[[nodiscard]] bool inGame()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 &&
           cl.viewentity < cl.num_entities;
}

// The map (again, when `again`: it must have been seen to go) in and settled.
[[nodiscard]] bool mapIn(const bool again)
{
    const bool in  = inGame() && ZA_STRSTR(cl.worldmodel->name, va("/%s.bsp", test().map.cStr()));
    test().left    = test().left || !in;
    test().settled = in && (test().left || !again) ? test().settled + 1 : 0;
    return test().settled >= SETTLE;
}

// A full bough with nothing odd about it, the nearest to `at`: a bough's number, -1 none.
[[nodiscard]] int pick(const glm::vec3& at)
{
    int   best = -1;
    float dist = 1e30f;
    for (int i = 0; i < count(); ++i)
    {
        const BoughInfo b = info(i);
        const float     d = glm::length(b.middle - at);
        if (b.tree >= 0 && b.opaque > 90 && glm::length(b.tip - b.root) > 50.f && d < dist)
        {
            best = i;
            dist = d;
        }
    }
    return best;
}

void standAt(const glm::vec3& eye)
{
    Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", eye.x, eye.y, eye.z - EYE));
}

// Boughs burnt or burning: of tree `tree`, and of the others.
void burntBoughs(const int tree, int& mine, int& others)
{
    mine = others = 0;
    for (int i = 0; i < count(); ++i)
    {
        const BoughInfo b = info(i);
        if (b.burnt + b.alight > 0)
        {
            ++(b.tree == tree ? mine : others);
        }
    }
}

// Its way out from the root, level, and across.
void axes(const BoughInfo& b, glm::vec3& out, glm::vec3& across)
{
    const glm::vec2 d{b.tip - b.root};
    out    = glm::vec3{glm::normalize(glm::length(d) > 1.f ? d : glm::vec2{1.f, 0.f}), 0.f};
    across = glm::vec3{-out.y, out.x, 0.f};
}

// A blade 60 long across the bough `share` of the way out, swept 10 along it.
int cutAcross(const BoughInfo& b, const float share)
{
    glm::vec3 out{0.f}, across{0.f};
    axes(b, out, across);
    const glm::vec3 m = b.root + (b.tip - b.root) * share, half = across * 30.f;
    int             n = 0;
    for (const float up : {-4.f, 0.f, 4.f, 8.f}) // (the bough's ridge is over the line root to tip)
    {
        const glm::vec3 at = m + glm::vec3{0.f, 0.f, up};
        n += cut(at - half, at + half, at - half + out * 10.f, at + half + out * 10.f, out * 300.f);
    }
    return n;
}

void test_f()
{
    if (test().step != Step::Off)
    {
        Con_Printf("%s: already running\n", TEST);
        return;
    }
    test()     = Test{};
    test().map = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "vrstart"};
    // Smoothing by the clock (geom::shareAt72: the boughs', the drips', the sounds' speeds): as set at 72 Hz, and two
    // frames at 144 as far as one at 72
    const float half = 1.f - geom::shareAt72(0.3f, 1.f / 144.f);
    check(za::fabs(geom::shareAt72(0.3f, 1.f / 72.f) - 0.3f) < 1e-5f, "smoothing at 72 Hz as set");
    check(za::fabs(1.f - half * half - 0.3f) < 1e-5f, "smoothing at 144 Hz as fast as at 72");
    Cbuf_AddText(va("map %s\n", Cmd_Quote(test().map.cStr())));
    go(Step::Load);
}

[[nodiscard]] glm::vec3 eyeNow()
{
    return geom::vec(r_refdef.vieworg);
}

void info_f()
{
    const Stats& s = stats();
    Con_Printf(
        "vr_tree_info: %d boughs on %d trees; %d pushed now (%.2f the most), %d touched since the load; their cells "
        "made ahead in %.1f ms over %d frames\n",
        s.boughs,
        s.trees,
        s.moving,
        s.pushed,
        s.touched,
        s.readyMs,
        s.readyFrames);
    Con_Printf("vr_tree_info: cells: %d cut, %d burnt, %d alight; drawn with the %s program; %.4f ms the last frame, %.3f the most\n",
               s.cut,
               s.burnt,
               s.alight,
               s.live ? "boughs' own" : "plain",
               s.lastMs,
               s.mostMs);
    const Lit l = litNow();
    Con_Printf("vr_tree_info: lights: %d on %d of %d burning trees, %.2f bright, about %.0f %.0f %.0f\n",
               l.lights,
               l.trees,
               static_cast<int>(blazes().size()),
               l.sum,
               l.at.x,
               l.at.y,
               l.at.z);
}

// vr_tree_do trees [count]: the trees nearest to you set alight, a bough each.
// vr_tree_do <look|push|let|cut|burn> [bough] [distance]: one bough before you (the nearest when not named) and
// something done to it, for the pictures. look: you put `distance` from its tip, a little over it, looking at it.
void do_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "trees"))
    {
        Con_Printf("vr_tree_do: %d trees set alight\n", burnTrees(eyeNow(), Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 5));
        return;
    }
    const int bough = Cmd_Argc() > 2 && atoi(Cmd_Argv(2)) >= 0 ? atoi(Cmd_Argv(2)) : pick(eyeNow());
    if (bough < 0 || bough >= count())
    {
        Con_Printf("vr_tree_do: no bough\n");
        return;
    }
    const BoughInfo b = info(bough);
    glm::vec3       out{0.f}, across{0.f};
    axes(b, out, across);
    Con_Printf(
        "vr_tree_do: %s bough %d of tree %d, root %.0f %.0f %.0f, tip %.0f %.0f %.0f, push %.2f, %d cells, %d cut, "
        "%d burnt, %d alight\n",
        what,
        bough,
        b.tree,
        b.root.x,
        b.root.y,
        b.root.z,
        b.tip.x,
        b.tip.y,
        b.tip.z,
        b.push,
        b.opaque,
        b.cut,
        b.burnt,
        b.alight);
    if (!q_strcasecmp(what, "look"))
    {
        const float     dist  = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 90.f;
        const glm::vec3 eye   = b.middle + glm::normalize(out * 0.8f + across * 0.6f) * dist +
                                glm::vec3{0.f, 0.f, dist * 0.35f};
        const glm::vec3 d     = b.middle - eye;
        const float     yaw   = za::atan2(d.y, d.x) / geom::deg;
        const float     pitch = -za::atan2(d.z, glm::length(glm::vec2{d})) / geom::deg;
        // (before the rest of the script that asked: inserted, the last first)
        if (!flatplay::active())
        {
            Cbuf_InsertText(va("vr_mock_look %.1f 0\n", pitch));
        }
        Cbuf_InsertText(va("god 1\nnotarget 1\nnoclip 1\nsetpos %.1f %.1f %.1f %.1f %.1f 0\n",
                           eye.x,
                           eye.y,
                           eye.z - EYE,
                           flatplay::active() ? pitch : 0.f,
                           yaw));
    }
    else if (!q_strcasecmp(what, "push"))
    {
        testBody(b.middle - across * 10.f - glm::vec3{0.f, 0.f, 6.f}, 14.f);
    }
    else if (!q_strcasecmp(what, "let"))
    {
        testBody(glm::vec3{0.f}, 0.f);
    }
    else if (!q_strcasecmp(what, "cut"))
    {
        Con_Printf("vr_tree_do: %d cells cut\n", cutAcross(b, 0.55f));
    }
    else if (!q_strcasecmp(what, "burn"))
    {
        Con_Printf("vr_tree_do: %d cells set alight\n", burn(b.cut > 0 ? b.root + (b.tip - b.root) * 0.3f : b.tip, 12.f));
    }
}

void fresh_f()
{
    fresh();
}

} // namespace

void init()
{
    Cmd_AddCommand(TEST, test_f);
    Cmd_AddCommand("vr_tree_info", info_f);
    Cmd_AddCommand("vr_tree_do", do_f);
    Cmd_AddCommand("vr_tree_fresh", fresh_f);
}

void testFrame()
{
    Test& t = test();
    if (t.step == Step::Off)
    {
        return;
    }
    if (++t.frames > GIVE_UP)
    {
        check(false, va("step %d timed out", static_cast<int>(t.step)));
        finish();
        return;
    }
    const bool loads = t.step == Step::Load || t.step == Step::Loading || t.step == Step::Again || t.step == Step::MidLoading;
    if (!loads && !inGame())
    {
        return;
    }
    const BoughInfo b = loads ? BoughInfo{} : info(t.bough);
    const Stats&    s = stats();
    t.most            = za::max(t.most, b.push);
    glm::vec3 out{0.f}, across{0.f};
    axes(t.was, out, across);
    switch (t.step)
    {
        case Step::Load:
        {
            if (!mapIn(false))
            {
                return;
            }
            check(s.boughs > 0 && s.trees > 1, va("%s: %d boughs on %d trees", t.map.cStr(), s.boughs, s.trees));
            check(!s.live && hash() == 0 && s.touched == 0,
                  va("nobody near: no bough touched (%d), the plain program drawn", s.touched));
            t.bough = pick(eyeNow());
            if (t.bough < 0)
            {
                check(false, "a full bough to try");
                finish();
                return;
            }
            t.was = info(t.bough);
            Con_Printf("%s: bough %d of tree %d at %.0f %.0f %.0f (%d cells)\n",
                       TEST,
                       t.bough,
                       t.was.tree,
                       t.was.middle.x,
                       t.was.middle.y,
                       t.was.middle.z,
                       t.was.opaque);
            Cbuf_AddText("god 1\nnotarget 1\nnoclip 1\n");
            standAt(t.was.middle - glm::vec3{0.f, 0.f, 2.f});
            go(Step::Body);
            return;
        }
        case Step::Body:
            if (t.frames < 60)
            {
                return;
            }
            check(b.push > PUSHED && s.live,
                  va("your head in it pushes the bough aside (%.2f of its length; drawn with its own program: %s)",
                     b.push,
                     s.live ? "yes" : "no"));
            standAt(t.was.middle + out * 300.f);
            go(Step::Rest);
            return;
        case Step::Rest:
        case Step::Rest2:
        case Step::Rest3:
            if (s.moving > 0 || t.frames < 3)
            {
                return;
            }
            check(b.push == 0.f && !s.live && hash() == 0,
                  va("let go, it swings back to its rest (%d frames), the plain program again", t.frames));
            if (t.step == Step::Rest && !flatplay::active())
            {
                standAt(t.was.middle - glm::vec3{0.f, 0.f, 34.f} + across * 34.f);
                go(Step::Hand);
                return;
            }
            if (t.step == Step::Rest3)
            {
                const glm::vec3 hit  = glm::mix(t.was.root, t.was.tip, 0.78f);
                const glm::vec3 high = hit + glm::vec3{0.f, 0.f, 32.f}, low = hit - glm::vec3{0.f, 0.f, 32.f};
                check(shot(high, low, 0.f) == 0 && info(t.bough).cut == 0, "shot cuts disabled leave the bough whole");
                const int shotCells = shot(high, low, 1.f);
                check(shotCells > 1 && info(t.bough).cut > 1, va("a shot through the stem drops %d cells", shotCells));
                t.told          = static_cast<float>(grass::cut::stats().spawned);
                const int cells = cutAcross(t.was, 0.55f);
                check(cells > 4 && info(t.bough).cut > 0, va("a blade across it cuts %d cells of needles", cells));
                check(burn(t.was.tip, 10.f) == 0, "what was past the cut fell with it: nothing left at the tip to burn");
                check(grass::cut::stats().spawned > static_cast<za::U32>(t.told),
                      va("bits of it fall (%u)", grass::cut::stats().spawned - static_cast<za::U32>(t.told)));
                go(Step::Cut);
                return;
            }
            shake(t.was.middle - glm::vec3{0.f, 0.f, 60.f}, 180.f, 1.8f);
            go(Step::Blast);
            return;
        case Step::Hand:
            Cbuf_AddText(va("vr_mock_hand_to main %.1f %.1f %.1f\n", t.was.middle.x, t.was.middle.y, t.was.middle.z));
            if (t.frames < 90)
            {
                return;
            }
            check(t.most > PUSHED * 0.6f, va("your hand in it pushes the bough aside (%.2f)", t.most));
            standAt(t.was.middle + out * 300.f);
            go(Step::Rest2);
            return;
        case Step::Blast:
        {
            if (t.frames < 8)
            {
                return;
            }
            int far = 0;
            for (int i = 0; i < count(); ++i)
            {
                const BoughInfo o = info(i);
                far += o.push > 0.f && glm::length(o.root - t.was.middle) > 600.f ? 1 : 0;
            }
            check(s.moving > 3 && t.most > PUSHED && far == 0,
                  va("a blast shakes the tree: %d boughs swing (%.2f), %d far off", s.moving, t.most, far));
            go(Step::Rest3);
            return;
        }
        case Step::Cut:
        {
            if (t.frames < 10)
            {
                return;
            }
            // (looked at, so that the cells are sent)
            if (t.frames == 10)
            {
                Cbuf_AddText(va("vr_tree_do look %d\n", t.bough));
                return;
            }
            if (t.frames < 40)
            {
                return;
            }
            const int differs = textureDiffers();
            check(s.live && differs == 0, va("drawn cut: the texture is the cells' (%d tiles differ)", differs));
            t.told        = burnfx::stats().told;
            const int lit = burn(t.was.root + (t.was.tip - t.was.root) * 0.3f, 12.f);
            check(lit > 0, va("a flame at what is left sets %d cells alight", lit));
            check(litNow().lights == 0, "nothing burnt yet: no light");
            go(Step::Burning);
            return;
        }
        case Step::Burning:
        {
            t.mostAlight = za::max(t.mostAlight, s.alight);
            watchLight();
            if (s.alight > 0)
            {
                return;
            }
            int mine = 0, others = 0;
            burntBoughs(t.was.tree, mine, others);
            const int left = b.opaque - b.cut;
            check(b.burnt * 2 > left, va("the fire goes along the bough: %d of its %d cells burnt", b.burnt, left));
            check(mine > 1 && others == 0,
                  va("it climbs its tree (%d boughs) and leaves the others alone (%d)", mine, others));
            check(burnfx::stats().told > t.told,
                  va("it crackles and smokes (%.0f cells' worth told)", burnfx::stats().told - t.told));
            Con_Printf("%s: the tree burnt in %.1f s, %d cells alight at most\n",
                       TEST,
                       static_cast<float>(t.frames) / 72.f,
                       t.mostAlight);
            check(textureDiffers() == 0, "burnt: the texture is the cells'");
            go(Step::Dark);
            return;
        }
        case Step::Dark:
            watchLight();
            if (litNow().lights > 0 && t.frames < 400)
            {
                return;
            }
            check(litNow().lights == 0 && blazes().empty(), va("burnt out, its light is gone (%d frames on)", t.frames));
            check(t.lightMost > vr_tree_burn_light.value && t.lightFirst < t.lightMost * 0.15f,
                  va("burning, it lights what is round it: from %.2f up to %.2f", t.lightFirst, t.lightMost));
            check(t.lightHigh - t.lightLow > 40.f,
                  va("the light goes up the tree with the fire (%.0f units)", t.lightHigh - t.lightLow));
            check(t.lightJump < t.lightMost * 0.06f,
                  va("no pop: %.1f%% of its most from one frame to the next",
                     t.lightJump / za::max(t.lightMost, 0.01f) * 100.f));
            t.hash = hash();
            Cbuf_AddText("save tree_test 0\n");
            go(Step::Saving);
            return;
        case Step::Saving:
            if (t.frames < 30 || Host_IsSaving())
            {
                return;
            }
            Cbuf_AddText("load tree_test\n");
            go(Step::Loading);
            return;
        case Step::Loading:
            if (!mapIn(true))
            {
                return;
            }
            check(hash() == t.hash && s.live,
                  va("saved and loaded: the same cells cut and burnt (%08x, %08x before)", hash(), t.hash));
            Cbuf_AddText(va("map %s\n", Cmd_Quote(t.map.cStr())));
            go(Step::Again);
            return;
        case Step::Again:
            if (!mapIn(true))
            {
                return;
            }
            check(hash() == 0 && !s.live, "the map again: its trees as new");
            Cbuf_AddText("god 1\nnotarget 1\nnoclip 1\n");
            standAt(t.was.middle + out * 300.f);
            burnfx::lightning(t.was.middle - across * 48.f, t.was.middle + across * 48.f);
            check(hash() != 0 && info(t.bough).cut == 0, "lightning sets the bough alight without severing it");
            go(Step::MidFire);
            return;
        case Step::MidFire:
            if (s.alight < 500)
            {
                return;
            }
            t.alight = s.alight;
            t.light  = litNow().sum;
            Cbuf_AddText("save tree_mid 0\n");
            go(Step::MidSaving);
            return;
        case Step::MidSaving:
            // (it burns on meanwhile, its light rising: a loaded fire is a few frames on from its save, its light
            // without the running one's lag behind it)
            if (t.frames < 20 || Host_IsSaving())
            {
                return;
            }
            t.lightLater = litNow().sum;
            Cbuf_AddText("load tree_mid\n");
            go(Step::MidLoading);
            return;
        case Step::MidLoading:
        {
            (void)mapIn(true);
            if (t.settled < 5)
            {
                return;
            }
            const Lit l = litNow();
            check(za::fabs(static_cast<float>(s.alight - t.alight)) < static_cast<float>(t.alight) * 0.2f,
                  va("loaded in the middle of a fire: it burns on (%d cells alight, %d when saved)", s.alight, t.alight));
            // (a fifth to each side: the flicker)
            check(t.light > 0.f && l.sum > t.light * 0.8f && l.sum < t.lightLater * 1.2f,
                  va("... and lights what is round it at once (%.2f; %.2f when saved, %.2f a moment later)",
                     l.sum,
                     t.light,
                     t.lightLater));
            fresh();
            check(blazes().empty(), "its trees as new: no fire to cast light");
            Cbuf_AddText("god 1\nnotarget 1\nnoclip 1\n");
            t.alight = burnTrees(t.was.middle, 6);
            go(Step::Many);
            return;
        }
        case Step::Many:
        case Step::Moved:
        {
            if (t.frames < 400)
            {
                return;
            }
            const Lit l   = litNow();
            const int cap = static_cast<int>(vr_tree_burn_lights.value);
            check(static_cast<int>(blazes().size()) == t.alight && t.alight > cap && l.trees == cap,
                  va("%d trees burn, the %d nearest cast light (%d lights on %d)",
                     static_cast<int>(blazes().size()),
                     cap,
                     l.lights,
                     l.trees));
            const bool shadows = vr_shadow_dlights.value > 0.f && vr_tree_burn_light_shadows.value == 1.f;
            check(shadows ? l.wide == 1 || l.wide == 2 : vr_shadow_dlights.value > 0.f || l.wide == 0,
                  va("shadows: one tree's lights at most (%d of %d lights reach the whole way)", l.wide, l.lights));
            check(nearestLit(eyeNow()),
                  t.step == Step::Many ? "the nearest of them does" : "gone to another, the nearest there does");
            if (t.step == Step::Many)
            {
                // (to the one farthest off)
                glm::vec3 to{0.f};
                float     most = -1.f;
                for (const Blaze& z : blazes())
                {
                    const int   k = z.heat[0] > z.heat[1] ? 0 : 1;
                    const float d = glm::length(z.at[k] - eyeNow());
                    to            = d > most ? z.at[k] + glm::vec3{z.axis * (k == 0 ? 90.f : -90.f), 0.f} : to;
                    most          = za::max(most, d);
                }
                standAt(to);
                go(Step::Moved);
                return;
            }
            finish();
            return;
        }
        default:
            return;
    }
}

} // namespace qvr::treeboughs
