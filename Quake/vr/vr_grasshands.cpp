// vr_grasshands.cpp -- see vr_grasshands.hpp.

#include "vr_grasshands.hpp"
#include "q_types.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "vr_grass.hpp"
#include "vr_geom.hpp"
#include "vr_grassbend.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_render.hpp"
#include "vr_testkit.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_grassburn.hpp"
#include "vr_attach.hpp"

#include <glm/geometric.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::grass::grasshands
{
namespace
{

// A hand's benders: the hand, then what it holds along its length.
constexpr int MAX_POINTS = 10;
// A point that moved farther than this in a frame jumped (a teleport, a respawn, a weapon swapped): no speed.
constexpr float JUMP_CUT = 64.f;
// A bottom this low over the floor is pressed down on it (a hand's middle stops about its radius over it).
constexpr float PRESSED = 3.f;
// A hand's own thickness under its middle (its bottom), times its bend's radius.
constexpr float HAND_BOTTOM = 0.5f;

struct Point
{
    glm::vec3 at{0.f};
    float     radius{0.f}; // its bend round it (units)
    float     thick{0.f};  // its bottom this far under `at`
    glm::vec3 vel{0.f};
};

struct HandPoints
{
    Point       pts[MAX_POINTS];
    int         count{0};
    bool        holds{false};   // something held (pts[1..])
    const char* weaponName{""}; // the weapon entity in the hand (vr_grass_hand_test, vr_grass_hand_info)
    int         weaponSlot{-2}; // its slot (-2: not drawn)
    glm::vec3   heldA{0.f};     // the held thing's length's ends (vr_grass_hand_test)
    glm::vec3   heldB{0.f};
    int         lastShapes{0};  // splatted last frame
    float       lastCrush{0.f}; // the most crush splatted last frame
};

struct GrassHands
{
    HandPoints hand[2];
    double     time{-1.0}; // cl.time of the points (stale: not splatted)
    int        lastShapes{0};
    bool       alsoWanted{false}; // (ambmoss: the moss reads the points, the grass off)
};

// seat-shared: the local player's hands as last posed (one pair of hands per client).
GrassHands st;

// The thing's length along its box's longest edge, `toWorld` its box's corners: up to `room` points along it.
template <typename ToWorld>
int alongBox(const glm::vec3& lo, const glm::vec3& hi, const ToWorld& toWorld, Point* out, const int room, HandPoints& hp)
{
    const glm::vec3 o  = toWorld(lo);
    const glm::vec3 ex = toWorld(glm::vec3{hi.x, lo.y, lo.z}) - o;
    const glm::vec3 ey = toWorld(glm::vec3{lo.x, hi.y, lo.z}) - o;
    const glm::vec3 ez = toWorld(glm::vec3{lo.x, lo.y, hi.z}) - o;
    const float     lx = glm::length(ex), ly = glm::length(ey), lz = glm::length(ez);
    glm::vec3       axis = ex;
    float           len = lx, w1 = ly, w2 = lz;
    if (ly >= lx && ly >= lz)
    {
        axis = ey;
        len  = ly;
        w1   = lx;
        w2   = lz;
    }
    else if (lz >= lx && lz >= ly)
    {
        axis = ez;
        len  = lz;
        w1   = lx;
        w2   = ly;
    }
    if (len < 0.5f || room <= 0)
    {
        return 0;
    }
    const glm::vec3 mid   = o + (ex + ey + ez) * 0.5f;
    const float     thick = za::clamp((w1 + w2) * 0.25f, 0.75f, 12.f);
    const float     rad   = thick * za::clamp(vr_grass_hand_held.value, 0.f, 6.f) + 2.f;
    if (vr_grass_hand_held.value <= 0.f)
    {
        return 0;
    }
    hp.heldA        = mid - axis * 0.5f;
    hp.heldB        = mid + axis * 0.5f;
    const int steps = za::clamp(static_cast<int>(za::ceil(len / za::max(rad * 1.25f, 2.f))), 1, room - 1);
    int       n     = 0;
    for (int i = 0; i <= steps && n < room; ++i)
    {
        Point& p = out[n++];
        p.at     = hp.heldA + axis * (static_cast<float>(i) / static_cast<float>(steps));
        p.radius = rad;
        p.thick  = thick;
    }
    return n;
}

// The weapon in a hand (an alias model, drawn as the renderer does: its frames' box through its matrix).
int weaponPoints(const view::ViewEntity& we, Point* out, const int room, HandPoints& hp)
{
    const qmodel_t* m = we.ent.model;
    if (!we.visible || !m || m->type != mod_alias)
    {
        return 0;
    }
    const int slot = weapons::slotForModel(m);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return 0;
    }
    float mm[16];
    render::anchorMatrix(we, glm::vec3{0.f}, mm);
    const glm::mat4   mat = glm::make_mat4(mm);
    const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(m)));
    const glm::vec3   so{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    const glm::vec3   sc{za::max(hdr->scale[0], 1e-6f), za::max(hdr->scale[1], 1e-6f), za::max(hdr->scale[2], 1e-6f)};
    // (the matrix takes the model's packed vertices: its box's corners packed the same way)
    const auto toWorld = [&](const glm::vec3& p) { return glm::vec3{mat * glm::vec4{(p - so) / sc, 1.f}}; };
    return alongBox(glm::vec3{m->mins[0], m->mins[1], m->mins[2]},
                    glm::vec3{m->maxs[0], m->maxs[1], m->maxs[2]},
                    toWorld,
                    out,
                    room,
                    hp);
}

// A prop, a torch, a gib held (the client entity drawn in the hand).
int heldPoints(const int num, Point* out, const int room, HandPoints& hp)
{
    glm::vec3 lo, hi;
    if (num <= 0 || num >= cl.num_entities || !held::drawnBox(num, lo, hi))
    {
        return 0;
    }
    const entity_t& e = cl_entities[num];
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    const glm::mat3 axes    = held::axesFromAngles(e.angles, e.model->type == mod_brush);
    const auto      toWorld = [&](const glm::vec3& p) { return origin + axes * p; };
    return alongBox(lo, hi, toWorld, out, room, hp);
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_grass_hand_test

enum class TestStep : za::U8
{
    Off,
    Load,
    Place,
    Sweep,
    Press,
    High,
    GunSet,
    Gun,
    Shot,
};

constexpr int   testGiveUp     = 3000;
constexpr int   testMoveFrames = 48; // a sweep or a drag: 48 frames (2/3 s)
constexpr int   testHoldFrames = 24;
constexpr float testPlayerFeet = 24.f;

struct GrassHandTest
{
    TestStep       step{TestStep::Off};
    za::String     map;
    int            frames{0};
    testkit::Tally tally;
    glm::vec3      spot{0.f}; // the grassy floor's middle (grass::landSpot)
    float          floorZ{0.f};
    glm::vec3      gunFar{0.f}; // the gun's far end (from the hand) as the drag ended
    glm::vec3      gunFarStart{0.f};
    glm::vec3      gunHand{0.f}; // the main hand as gunFar was taken
};

// seat-shared: the test's state.
GrassHandTest test;

void check(const bool ok, const char* what)
{
    test.tally.check(ok);
    Con_Printf("vr_grass_hand_test: %s %s\n", ok ? "PASS" : "FAIL", what);
}

void finish()
{
    Cbuf_AddText("-grabright\nvr_mock_button main grip 0\nvr_mock_hand_aim main off\nvr_grass_map_show 0\n");
    test.tally.verdict("vr_grass_hand_test");
    test.step = TestStep::Off;
}

[[nodiscard]] bendmap::Texel texelAt(const glm::vec3& p)
{
    return bendmap::read(p, za::clamp(vr_grass_spring.value, 0.f, 1.f));
}

void handTo(const char* hand, const glm::vec3& p)
{
    Cbuf_AddText(va("vr_mock_hand_to %s %.2f %.2f %.2f\n", hand, p.x, p.y, p.z));
}

// The grassy floor's height under `p` (the spot's where none: a rolling field's floor is not the spot's).
[[nodiscard]] float floorAt(const glm::vec3& p)
{
    float z = test.spot.z;
    return grass::turfBelow(glm::vec3{p.x, p.y, test.spot.z + 48.f}, 96.f, z) ? z : test.spot.z;
}

// `off` from the spot along the floor, off.z over the grassy floor there.
[[nodiscard]] glm::vec3 overTurf(const glm::vec3& off)
{
    const glm::vec3 p = test.spot + glm::vec3{off.x, off.y, 0.f};
    return glm::vec3{p.x, p.y, floorAt(p) + off.z};
}

// The sweep's line (the off hand, 10 over the floor, its bottom 7.5: in the blades, no crush), the press's spot and the
// gun's drag line, all on the +y side of the player standing on the spot.
[[nodiscard]] glm::vec3 sweepAt(const float t)
{
    return overTurf(glm::vec3{-24.f + 48.f * t, 36.f, 10.f});
}
[[nodiscard]] glm::vec3 pressAt()
{
    return overTurf(glm::vec3{40.f, 36.f, 2.f});
}
[[nodiscard]] glm::vec3 highAt()
{
    return overTurf(glm::vec3{-40.f, 36.f, burnmap::cutSpan() + 24.f});
}
[[nodiscard]] glm::vec3 gunAt(const float t)
{
    return overTurf(glm::vec3{-24.f + 48.f * t, 64.f, 9.f});
}

// The far end of the main hand's gun from the hand.
[[nodiscard]] glm::vec3 gunFarEnd()
{
    const HandPoints& h  = st.hand[1];
    const glm::vec3   at = h.pts[0].at;
    return glm::length(h.heldA - at) > glm::length(h.heldB - at) ? h.heldA : h.heldB;
}

void checkSweep()
{
    // Along the line it went (behind it, its wake: the hand's past), the blades on either side pushed away from it.
    const glm::vec3      a = sweepAt(0.5f), b = sweepAt(0.25f);
    const glm::vec3      left{a.x, a.y + 3.f, test.floorZ}, right{a.x, a.y - 3.f, test.floorZ};
    const bendmap::Texel l = texelAt(left), r = texelAt(right), w = texelAt(glm::vec3{b.x, b.y, test.floorZ});
    check(l.age >= 0.f && r.age >= 0.f && l.push.y > 0.1f && r.push.y < -0.1f,
          va("a hand swept through the blades (10 over the floor, 108 u/s): pushed away from its line (%.2f each side, "
             "%.2f the other)",
             l.push.y,
             r.push.y));
    check(glm::length(w.push) > 0.05f && w.age > 0.15f,
          va("its wake: the blades it passed %.2f s ago still bent (%.2f) and springing back", w.age, glm::length(w.push)));
    check(l.crush < 0.05f && r.crush < 0.05f,
          va("a hand moving in the blades crushes nothing (%.2f)", za::max(l.crush, r.crush)));
    const glm::vec3      far{a.x, a.y + 14.f, test.floorZ};
    const bendmap::Texel f = texelAt(far);
    check(f.age < 0.f || glm::length(f.push) < 0.05f,
          va("blades 14 units off its line untouched (%.2f)", f.age < 0.f ? 0.f : glm::length(f.push)));
}

void testStep()
{
    if (test.step == TestStep::Off)
    {
        return;
    }
    if (++test.frames > testGiveUp)
    {
        check(false, "timed out");
        finish();
        return;
    }
    const bool ready = cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 && cl.viewentity < cl.num_entities;
    switch (test.step)
    {
        case TestStep::Load:
        {
            if (!ready || test.frames < 8 || !ZA_STRSTR(cl.worldmodel->name, va("/%s.bsp", test.map.cStr())) ||
                !grass::landSpot(test.spot))
            {
                return;
            }
            test.floorZ = test.spot.z;
            Cbuf_AddText(va("god\nsetpos %.1f %.1f %.1f\n", test.spot.x, test.spot.y, test.spot.z + testPlayerFeet + 1.f));
            Cbuf_AddText("vr_mock_look 45 90\nvr_grass_map_show 1\n");
            // (the shotgun in the main hand, gripped: a VR hand holds its weapon while its grip is held)
            Cbuf_AddText("+grabright\nvr_mock_button main grip 1\nimpulse 154\n"); // (150 + WID_SHOTGUN: given)
            test.step   = TestStep::Place;
            test.frames = 0;
            return;
        }
        case TestStep::Place:
        {
            const entity_t* pe = ready ? &cl_entities[cl.viewentity] : nullptr; // (gemrev low: checked first)
            if (!pe || glm::length(glm::vec2{pe->origin[0] - test.spot.x, pe->origin[1] - test.spot.y}) > 4.f ||
                !cl.onground || test.frames < 16)
            {
                if (test.frames == 2)
                {
                    handTo("off", sweepAt(0.f));
                }
                return;
            }
            float      z     = 0.f;
            const bool under = grass::turfBelow(test.spot + glm::vec3{0.f, 36.f, 8.f}, 32.f, z);
            check(under, va("grass under the hands' places (its floor %.1f, the spot's %.1f)", z, test.floorZ));
            test.floorZ = z;
            Cbuf_AddText("screenshot\n"); // (before: nothing bent by the hands)
            test.step   = TestStep::Sweep;
            test.frames = 0;
            return;
        }
        case TestStep::Sweep:
        {
            if (test.frames <= testMoveFrames)
            {
                handTo("off", sweepAt(static_cast<float>(test.frames) / static_cast<float>(testMoveFrames)));
                return;
            }
            checkSweep();
            handTo("off", pressAt());
            test.step   = TestStep::Press;
            test.frames = 0;
            return;
        }
        case TestStep::Press:
        {
            if (test.frames < testHoldFrames)
            {
                return;
            }
            const glm::vec3      hand = st.hand[0].pts[0].at;
            const bendmap::Texel t    = texelAt(glm::vec3{hand.x, hand.y, floorAt(hand)});
            check(t.age >= 0.f && t.crush > 0.3f && t.crush <= vr_grass_hand_crush.value + 0.01f,
                  va("an empty hand pressed down on the grass (%.1f over the floor): a little crush (%.2f, at most %.2f)",
                     hand.z - floorAt(hand),
                     t.crush,
                     vr_grass_hand_crush.value));
            check(t.age >= 0.f && t.age < 0.2f, va("held there still: its texels kept fresh (age %.2f s)", t.age));
            handTo("off", highAt());
            test.step   = TestStep::High;
            test.frames = 0;
            return;
        }
        case TestStep::High:
        {
            if (test.frames < testHoldFrames)
            {
                return;
            }
            const glm::vec3      hand = st.hand[0].pts[0].at;
            const bendmap::Texel t    = texelAt(glm::vec3{hand.x, hand.y, floorAt(hand)});
            // (nothing written there since it came: the texel empty, or older than its stay)
            check(st.hand[0].lastShapes == 0 && (t.age < 0.f || t.age > 0.25f),
                  va("a hand over the blades' tops (%.0f over the floor): bends nothing (%d shapes, the texel's age %.2f s)",
                     hand.z - floorAt(hand),
                     st.hand[0].lastShapes,
                     t.age));
            handTo("main", gunAt(0.f));
            // (the gun held level-ish, pointing away across the drag: its far end well off the hand's own bend)
            const glm::vec3 aim = test.spot + glm::vec3{0.f, 600.f, 0.f};
            Cbuf_AddText(va("vr_mock_hand_aim main %.1f %.1f %.1f\n", aim.x, aim.y, aim.z));
            test.step   = TestStep::GunSet;
            test.frames = 0;
            return;
        }
        case TestStep::GunSet:
        {
            if (test.frames < 12)
            {
                return;
            }
            const HandPoints& h = st.hand[1];
            check(h.holds && h.count > 2 && glm::length(h.heldB - h.heldA) > 12.f,
                  va("the main hand's gun (%s, slot %d): %d benders along its %.0f units",
                     h.weaponName,
                     h.weaponSlot,
                     h.count - 1,
                     glm::length(h.heldB - h.heldA)));
            test.gunFarStart = gunFarEnd();
            test.step        = TestStep::Gun;
            test.frames      = 0;
            return;
        }
        case TestStep::Gun:
        {
            if (test.frames <= testMoveFrames)
            {
                handTo("main", gunAt(static_cast<float>(test.frames) / static_cast<float>(testMoveFrames)));
                if (test.frames == testMoveFrames / 2)
                {
                    test.gunFar  = gunFarEnd();
                    test.gunHand = st.hand[1].pts[0].at;
                }
                return;
            }
            // Where the gun's far end passed halfway through the drag (well off the hand's own bend), the blades bent.
            const glm::vec3      hand = st.hand[1].pts[0].at;
            const glm::vec3      p{test.gunFar.x, test.gunFar.y, floorAt(test.gunFar)};
            const bendmap::Texel t   = texelAt(p);
            const float          off = glm::length(glm::vec2{test.gunFar} - glm::vec2{test.gunHand});
            check(off > za::clamp(vr_grass_hand_radius.value, 0.f, 48.f) + 4.f && t.age >= 0.f && glm::length(t.push) > 0.1f,
                  va("a held gun dragged through the grass: bent where its far end went, %.0f units from the hand (%.2f, "
                     "%.1f over the floor)",
                     off,
                     t.age >= 0.f ? glm::length(t.push) : 0.f,
                     test.gunFar.z - floorAt(test.gunFar)));
            Con_Printf("vr_grass_hand_test: (seen) the main hand %.0f %.0f %.0f, the gun's far end %.0f %.0f %.0f\n",
                       hand.x,
                       hand.y,
                       hand.z,
                       test.gunFar.x,
                       test.gunFar.y,
                       test.gunFar.z);
            Cbuf_AddText("screenshot\n"); // (after: the sweep's wake, the press, the gun's drag)
            test.step   = TestStep::Shot;
            test.frames = 0;
            return;
        }
        case TestStep::Shot:
        {
            if (test.frames < 4)
            {
                return;
            }
            Cbuf_AddText("vr_grass_map_show 0\n");
            finish();
            return;
        }
        default:
            return;
    }
}

void test_f()
{
    if (test.step != TestStep::Off)
    {
        Con_Printf("vr_grass_hand_test: already running\n");
        return;
    }
    test      = GrassHandTest{};
    test.map  = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3"};
    test.step = TestStep::Load;
    if (vr_grass.value == 0.f)
    {
        Cvar_SetValueQuick(&vr_grass, 1.f);
    }
    Cbuf_AddText(va("map %s\n", test.map.cStr()));
}

void info_f()
{
    for (int h = 0; h < 2; ++h)
    {
        const HandPoints& hp = st.hand[h];
        Con_Printf(
            "grass hands: %s hand %d benders (%s; its weapon entity %s, slot %d; hand empty %d), %d shapes last "
            "frame, crush %.2f, at %.0f %.0f %.0f\n",
            h ? "main" : "off",
            hp.count,
            hp.holds ? "holding" : "empty",
            hp.weaponName,
            hp.weaponSlot,
            held::handEmpty(h) ? 1 : 0,
            hp.lastShapes,
            hp.lastCrush,
            hp.pts[0].at.x,
            hp.pts[0].at.y,
            hp.pts[0].at.z);
    }
}

} // namespace

void frame(const hands::State& s, const view::ViewEntity weapon[2])
{
    testStep();
    const double now = cl.time;
    const float  dt  = static_cast<float>(now - st.time);
    const bool   on  = s.valid && (st.alsoWanted || (vr_grass.value != 0.f && vr_grass_interact.value != 0.f)) &&
                       vr_grass_hand_radius.value > 0.f;
    for (int h = 0; h < 2; ++h)
    {
        HandPoints& hp  = st.hand[h];
        const int   was = hp.count;
        Point       old[MAX_POINTS];
        for (int i = 0; i < was; ++i)
        {
            old[i] = hp.pts[i];
        }
        hp.count = 0;
        hp.holds = false;
        if (!on)
        {
            hp.weaponName = ""; // (vr_grass_hand_info: no weapon of a frame not looked at; gemrev low)
            continue;
        }
        Point& p = hp.pts[hp.count++];
        p.radius = za::clamp(vr_grass_hand_radius.value, 0.f, 48.f);
        p.thick  = p.radius * HAND_BOTTOM;
        p.at     = s.pos[h];
        // What it holds: a weapon (not the fist), else a prop, torch or gib (once: one held in both hands is the main's)
        hp.weaponName = weapon[h].ent.model ? weapon[h].ent.model->name : "";
        hp.weaponSlot = weapon[h].visible && weapon[h].ent.model ? weapons::slotForModel(weapon[h].ent.model) : -2;
        int n         = weaponPoints(weapon[h], hp.pts + hp.count, MAX_POINTS - hp.count, hp);
        if (n == 0)
        {
            const int ent = held::heldEntity(h);
            if (ent > 0 && (h == 1 || ent != held::heldEntity(1)))
            {
                n = heldPoints(ent, hp.pts + hp.count, MAX_POINTS - hp.count, hp);
            }
        }
        hp.count += n;
        hp.holds = n > 0;
        // Each one's speed from its last place (the same point of the same thing as last frame)
        const bool timed = dt > 0.f && dt < 0.25f && was == hp.count;
        for (int i = 0; i < hp.count; ++i)
        {
            Point&          q = hp.pts[i];
            const glm::vec3 d = timed ? q.at - old[i].at : glm::vec3{0.f};
            q.vel             = timed && glm::length(d) < JUMP_CUT ? d / dt : glm::vec3{0.f};
        }
    }
    st.time = now;
}

int splat()
{
    if (st.time < 0.0 || cl.time - st.time > 0.1 || cl.time < st.time)
    {
        st.hand[0].lastShapes = st.hand[1].lastShapes = st.lastShapes = 0;
        return 0;
    }
    const float top     = burnmap::cutSpan(); // (the tallest blade's top)
    const float crushHi = za::max(za::clamp(vr_grass_blade_min.value, 1.f, 64.f) *
                                      za::clamp(vr_grass_height.value, 0.4f, 2.f) * 0.5f,
                                  3.f);
    const float push    = za::clamp(vr_grass_hand_push.value, 0.f, 6.f);
    const float crush   = za::clamp(vr_grass_hand_crush.value, 0.f, 1.f);
    const float dur     = za::clamp(vr_grass_hand_wake.value, 0.05f, 20.f);
    int         total   = 0;
    for (HandPoints& hp : st.hand)
    {
        hp.lastShapes = 0;
        hp.lastCrush  = 0.f;
        for (int i = 0; i < hp.count; ++i)
        {
            const Point& p      = hp.pts[i];
            const float  bottom = p.at.z - p.thick;
            float        floorZ = 0.f;
            if (p.radius <= 0.f || !grass::turfBelow(glm::vec3{p.at.x, p.at.y, bottom}, top + 8.f, floorZ))
            {
                continue;
            }
            const float over = bottom - floorZ; // (its bottom over the floor: under it, pressed into it)
            if (over > top)
            {
                continue; // (over the blades' tips)
            }
            const float depth = za::clamp(1.f - over / top, 0.f, 1.f);
            const float k     = crush * (1.f - geom::smoothstep(PRESSED, PRESSED + crushHi, over, 1e-4f));
            const float foot  = k > 0.01f ? p.radius * 0.7f : 0.f;
            // Its bottom for the map: the map's texel reaches its shape's radius over and under the bottom, so one in
            // the blades' tops is brought down within that of the floor (its push weaker there: `depth`).
            const float reach = za::max(p.radius, foot);
            const float z     = za::clamp(bottom, floorZ, floorZ + reach * 1.4f);
            bendmap::splatCircle(
                bendmap::Circle{glm::vec3{p.at.x, p.at.y, z}, glm::vec2{p.vel}, p.radius, push * (0.35f + 0.65f * depth), foot, k, dur});
            ++hp.lastShapes;
            hp.lastCrush = za::max(hp.lastCrush, foot > 0.f ? k : 0.f);
        }
        total += hp.lastShapes;
    }
    st.lastShapes = total;
    return total;
}

void registerCommands()
{
    Cmd_AddCommand("vr_grass_hand_test", test_f);
    Cmd_AddCommand("vr_grass_hand_info", info_f);
}

void alsoWanted(const bool on)
{
    st.alsoWanted = on;
}

bool bluntModel(const char* name)
{
    // (crowbar: v_crowbar; Mjolnir: v_hammer, g_hammer; AD's hammers and maces; a club; the fist: hand.mdl)
    for (const char* w : {"crowbar", "hammer", "mjol", "mace", "club", "progs/hand.mdl"})
    {
        if (q_strcasestr(name, w))
        {
            return true;
        }
    }
    return false;
}

bool sharpModel(const char* name)
{
    for (const char* w : {"axe", "knife", "dagger", "sword", "saw", "blade", "machete", "sickle", "scythe", "bayonet"})
    {
        if (q_strcasestr(name, w))
        {
            return true;
        }
    }
    return false;
}

bool bladeHeld(const int hand, const int slot)
{
    if (slot < 0)
    {
        return false;
    }
    // cutburn (his words 2026-12-05: "Blunt melee weapons like the crowbar should not cut grass, only bladed weapons
    // should"): a blunt one never cuts, whatever its hotspots (the crowbar and Mjolnir have a Blade hotspot: the melee's
    // striking length); a gun with a bayonet or a dagger on it does (attach::strikes: it has an edge and a point).
    const qmodel_t* m = weapons::heldModel(hand);
    if (m && bluntModel(m->name))
    {
        return false;
    }
    if (hand >= 0 && hand <= 1 && attach::strikes(view::ownGunLook(hand).attach))
    {
        return true;
    }
    if (m && sharpModel(m->name))
    {
        return true;
    }
    for (int i = 0; i < weapons::maxHotspots; ++i)
    {
        if (weapons::hotspot(slot, i).type == weapons::HotspotType::Blade)
        {
            return true;
        }
    }
    return false;
}

bool bladeSweep(const int hand, const float minSpeed, glm::vec3& a, glm::vec3& b, glm::vec3& vel, const Edge edge)
{
    if (hand < 0 || hand > 1 || st.time < 0.0 || cl.time - st.time > 0.1 || cl.time < st.time)
    {
        return false;
    }
    const HandPoints& hp = st.hand[hand];
    if (!hp.holds || hp.count < 2 || hp.weaponSlot < 0)
    {
        return false;
    }
    float fastest = 0.f;
    for (int i = 1; i < hp.count; ++i)
    {
        const float s = glm::length(hp.pts[i].vel);
        if (s > fastest)
        {
            fastest = s;
            vel     = hp.pts[i].vel;
        }
    }
    if (fastest < minSpeed || (edge == Edge::Sharp && !bladeHeld(hand, hp.weaponSlot)))
    {
        return false;
    }
    a = hp.heldA;
    b = hp.heldB;
    return true;
}

int handPoints(const int hand, float* at, float* radius, float* vel, const int room, float* heldA, float* heldB, int& weaponSlot)
{
    weaponSlot = -2;
    if (hand < 0 || hand > 1 || st.time < 0.0 || cl.time - st.time > 0.1 || cl.time < st.time)
    {
        return 0;
    }
    const HandPoints& hp = st.hand[hand];
    const int         n  = za::min(hp.count, room);
    for (int i = 0; i < n; ++i)
    {
        for (int k = 0; k < 3; ++k)
        {
            at[i * 3 + k]  = hp.pts[i].at[k];
            vel[i * 3 + k] = hp.pts[i].vel[k];
        }
        radius[i] = hp.pts[i].radius;
    }
    for (int k = 0; k < 3; ++k)
    {
        heldA[k] = hp.heldA[k];
        heldB[k] = hp.heldB[k];
    }
    weaponSlot = hp.holds ? hp.weaponSlot : -2;
    return n;
}

} // namespace qvr::grass::grasshands
