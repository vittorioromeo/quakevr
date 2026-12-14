// vr_grasshands.cpp -- see vr_grasshands.hpp.

#include "vr_grasshands.hpp"
#include "q_types.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_mock.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "vr_grass.hpp"
#include "vr_geom.hpp"
#include "vr_grassbend.hpp"
#include "vr_grasssound.hpp"
#include "vr_avatar.hpp"
#include "vr_portals.hpp"
#include "vr_progs.hpp"
#include "vr_hands.hpp"
#include "vr_mpavatar.hpp"
#include "vr_seat.hpp"
#include "vr_players_iter.hpp"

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
#include "progs.h"
#include "server.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"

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
    bool        spear{false};
    glm::vec3   tip{}, tipDir{}, tipVel{};
    int         lastShapes{0};  // splatted last frame
    float       lastCrush{0.f}; // the most crush splatted last frame
};

struct GrassHands
{
    HandPoints hand[2];
    int        frame{-2};
    int        player{0};
    double     time{-1.0}; // cl.time of the points (stale: not splatted)
    int        lastShapes{0};
    int        otherPoints{0}, otherShapes{0};
    bool       alsoWanted{false}; // (ambmoss: the moss reads the points, the grass off)
};

// Each local seat's pose is visible in the other seats too. The remote
// cache is indexed by the player entity, sampled at most once in a host frame.
seat::PerSeat<GrassHands> localHands;                      // seat-shared: one pose per seat
GrassHands                remoteHands[MAX_SCOREBOARD + 1]; // seat-shared: one pose per visible remote player
[[nodiscard]] GrassHands& local()
{
    return localHands.get(seat::current().index);
}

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
    const int       n       = alongBox(lo, hi, toWorld, out, room, hp);
    for (int i = 0; i < n; ++i)
    {
        out[i].radius *= 0.5f; // match the narrow disturbance of a loose prop
    }
    return n;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_grass_hand_test

enum class TestStep : za::U8
{
    Off,
    Load,
    Place,
    Sweep,
    Swipe,
    Press,
    High,
    GunSet,
    Gun,
    Jump,
    Land,
    Shot,
};

constexpr int   testGiveUp     = 3000;
constexpr int   testMoveFrames = 48; // a sweep or a drag: 48 frames (2/3 s)
constexpr int   testHoldFrames = 24;
constexpr float testPlayerFeet = 24.f;

struct GrassHandTest
{
    double wakeLeft{-1.0}; // cl.time as the sweeping hand's bend last reached the wake's blades
    double moveFrom{0.0};  // cl.time as the sweep or the drag began (moveFrames)
    float  moveF{0.f};     // the sweep's or the drag's frames so far, at 72 a second (moveFrames)
    bool   gunMid{false};  // the drag's halfway reading taken
    bool   swipe{false};   // vr_grass_hand_test e1m3 swipe: reverse across one blade several times
    float  swipeMin{0.f}, swipeMax{0.f}, swipeLast{0.f}, swipeStep{0.f};
    int    placedAt{0};      // Place: the frame you were first seen on the spot (setpos is the server's: frames later)
    int    walkAt{0};        // Place: the frame you were set walking (0: not yet)
    bool   noWalk{false};    // walking, you are moved off this spot: the test stays in noclip
    float  gateRank{-1.f};   // gate mode: the rank of the spot tried (gateSpot)
    int    gateTries{0};     // gate mode: spots given up for showing no view through their gate
    float  absoluteWas{0.f}; // vr_mock_hand_to_absolute before the sweep
    double tickAt{-1.0};     // cl.time of the test's last step (testStep: 72 a second of the game at most)
    double placedTime{0.0};  // cl.time and the wall clock as you were first seen on the spot
    double placedReal{0.0};
    int    viewAt{-1}; // gate mode: the frame the gate's view was first counted (-1: not yet)
    // The sweep as it went, a frame each: where the hand was asked to be and where it was (grassflake).
    struct Sample
    {
        double    time;
        glm::vec3 asked, at, feet;
        int       shapes;
        float     age;    // the bend map's newest write round the hand: seconds ago (< 0: none; freshestBy)
        glm::vec2 centre; // the bend map's centre
    };
    Sample         trace[192];
    int            traceCount{0};
    bool           traceAll{false}; // `trace`: every frame of it printed
    TestStep       step{TestStep::Off};
    za::String     map;
    int            frames{0};
    testkit::Tally tally;
    glm::vec3      spot{0.f}; // the grassy floor's middle (grass::landSpot)
    float          floorZ{0.f};
    glm::vec3      gunFar{0.f}; // the gun's far end (from the hand) as the drag ended
    glm::vec3      gunFarStart{0.f};
    glm::vec3      gunHand{0.f};   // the main hand as gunFar was taken
    bool           gate{false};    // `gate`: the spot in front of a teleporter, its view in the eye's frame
    bool           given{false};   // `at x y z`: the spot given (a grassy floor's point)
    float          sweepLow{1e9f}; // the sweeping hand's least height over the floor under it
    glm::vec3      gateAt{0.f};
    int            rustles{0};    // your hands' rustles as the sweep began
    bool           inAir{false};  // the jump: off the ground once
    int            downFrames{0}; // frames on the ground since (cl.onground comes and goes as you leave it)
    int            gateViews{0};  // `gate`: the most views through gates in a frame while you stood there
    float          jumpTop{0.f};  // the feet's most height over the floor
    float          jumpLean{0.f}; // the most lean of the blades beside where you stood, in the air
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
// (The line lies on a boundary of the bend map's texels, 4 units each: the blades read 3 units either side of it are
// then the texels whose middles are 2 from it, inside the hand's full push whatever the spot. A spot off that grid,
// e1m3's at y -1262.7, had the middle of one side's texel 4.7 from the line, at the edge of the hand's 5: nearly no
// push there, and the check failed once the hand kept to its line.)
[[nodiscard]] glm::vec3 sweepAt(const float t)
{
    const float y = za::floor((test.spot.y + 36.f) / bendmap::TEXEL + 0.5f) * bendmap::TEXEL - test.spot.y;
    return overTurf(glm::vec3{-24.f + 48.f * t, y, 10.f});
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
    const HandPoints& h  = local().hand[1];
    const glm::vec3   at = h.pts[0].at;
    return glm::length(h.heldA - at) > glm::length(h.heldB - at) ? h.heldA : h.heldB;
}

// The blade drawn at `p`'s floor: its lean from upright (degrees), as the shader bends it.
[[nodiscard]] float leanAt(const glm::vec3& p)
{
    return grass::bladeLean(glm::vec3{p.x, p.y, floorAt(p)});
}

// A wide stance can leave the texel between the boots untouched. Check
// the two actual ankle positions independently of the bend map's sole offsets.
[[nodiscard]] float underFeet(const glm::vec3& fallback)
{
    avatar::Skeleton rig;
    if (avatar::skeleton(rig) && rig.legs)
    {
        return za::max(leanAt(rig.ankle[0]), leanAt(rig.ankle[1]));
    }
    return leanAt(fallback);
}

// Blades beside where you stand that neither your feet nor your hands' places reach (the jump's check).
[[nodiscard]] glm::vec3 besideAt()
{
    return overTurf(glm::vec3{-30.f, -10.f, 0.f});
}

// `gate`: a grassy floor in front of one of the map's teleporters (turf under you and under the hands' places), the
// nearest such to the map's widest grassy floor.
// `rank` in and out: the choice's rank (nearest first), the next one past the rank given (-1: the first). The test
// goes down them till one shows a view through its gate (a gate in an alcove is not seen from every floor by it).
[[nodiscard]] bool gateSpot(glm::vec3& spot, glm::vec3& gateAt, float& rank)
{
    const float past = rank;
    glm::vec3   land{0.f};
    if (!grass::landSpot(land))
    {
        return false;
    }
    constexpr int      MOST = 32;
    portals::LightGate gates[MOST];
    const entity_t&    pe = cl_entities[cl.viewentity];
    // (the gates facing the grassy floor, then those facing where you start)
    int n = portals::lightGates(land + glm::vec3{0.f, 0.f, 32.f}, 16384.f, gates, MOST);
    n += portals::lightGates(glm::vec3{pe.origin[0], pe.origin[1], pe.origin[2]}, 16384.f, gates + n, MOST - n);
    float best = 1e30f;
    for (int g = 0; g < n; ++g)
    {
        const glm::vec3 fwd = glm::normalize(
            glm::vec3{gates[g].normal.x, gates[g].normal.y, 0.f} + glm::vec3{1e-6f, 0.f, 0.f});
        const glm::vec3 side = glm::vec3{-fwd.y, fwd.x, 0.f};
        for (float d = -560.f; d <= 560.f; d += 32.f) // (either side of it: which one it faces is the view's to say)
        {
            for (float l = -192.f; l <= 192.f && za::fabs(d) >= 112.f; l += 32.f)
            {
                const glm::vec3 p = gates[g].from + fwd * d + side * l;
                float           z = 0.f;
                if (!grass::turfBelow(p + glm::vec3{0.f, 0.f, 16.f}, 160.f, z))
                {
                    continue;
                }
                // (blades, not only a grassy texture, under you and under each of the hands' places, on one level
                // floor: the first choice took a bare patch a step under the hands' turf, where nothing can bend)
                constexpr glm::vec2 PLACES[] =
                    {{0.f, 0.f},
                     {-24.f, 36.f},
                     {24.f, 36.f},
                     {40.f, 36.f},
                     {-40.f, 36.f},
                     {-24.f, 64.f},
                     {24.f, 64.f},
                     {0.f, 88.f},
                     {-30.f, -10.f}};
                bool level = true;
                for (const glm::vec2& o : PLACES)
                {
                    float           zo = 0.f;
                    const glm::vec3 q{p.x + o.x, p.y + o.y, z + 8.f};
                    level = level && grass::turfBelow(q, 32.f, zo) && za::fabs(zo - z) < 1.f &&
                            grass::densityAt(glm::vec3{q.x, q.y, zo + 1.f}, 8.f) > 0.f;
                }
                if (!level)
                {
                    continue;
                }
                // (near the gate and in front of it first)
                const float far = za::fabs(d) + za::fabs(l) * 2.f + static_cast<float>(g) * 0.01f;
                if (far < best && far > past)
                {
                    best   = far;
                    spot   = glm::vec3{p.x, p.y, z};
                    gateAt = gates[g].from;
                }
            }
        }
    }
    rank = best;
    return best < 1e30f;
}

// You thrown straight up as a jump throws you (270 units/s: 45 units up), walking (the test's setpos left noclip on,
// where +jump only drifts up).
void launchPlayer(const float up = 270.f)
{
    progs::ServerVm vm;
    edict_t*        pl = sv.active ? progs::localPlayer() : nullptr;
    if (!pl)
    {
        return;
    }
    pl->v.movetype = MOVETYPE_WALK;
    if (up <= 0.f)
    {
        return; // (walking only: you come down on the floor and stand on it)
    }
    pl->v.velocity[2] = up;
    pl->v.flags       = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
}

// A check of a hand at a height over the floor: false, with a line saying so, where the mock could not put the hand
// there (its arm's reach, a floor that rolls under the hands' places: the check's premise is not met).
[[nodiscard]] bool handPlaced(const char* what, const float over, const float lo, const float hi)
{
    if (over >= lo && over <= hi)
    {
        return true;
    }
    Con_Printf("vr_grass_hand_test: (not checked) %s: the mock's hand is %.1f over the floor there (%.0f to %.0f wanted)\n",
               what,
               over,
               lo,
               hi);
    return false;
}

// A sweep or a drag goes by the clock, 108 units a second, whatever the frame rate: the frames since it began at 72 a
// second (the step's own count at fixed frames), a frame adding one at most (under 72 frames a second the move takes its
// 48 frames as before: the mock's hand follows a frame's step of it, not two; a hitch does not skip it). Counted
// in frames it was a 48-frame move: at real-time pacing on a light map (e2m3: 48 frames in 0.05 s) a flick of 1000
// units a second, which the mock's hand does not follow.
[[nodiscard]] float moveFrames()
{
    if (test.frames <= 1)
    {
        test.moveF  = 1.f;
        test.gunMid = false;
    }
    else
    {
        test.moveF += za::clamp(static_cast<float>((cl.time - test.moveFrom) * 72.0), 0.f, 6.f);
    }
    test.moveFrom = cl.time;
    return test.moveF;
}

// The sweep as it went: how far the hand was from where it was asked to be (across its line, along it, up), how long it
// took and how far you moved meanwhile. `all`: every frame of it too.
void printSweep(const bool all)
{
    float dyLo = 1e9f, dyHi = -1e9f, dxLo = 1e9f, dxHi = -1e9f, dzLo = 1e9f, dzHi = -1e9f, moved = 0.f;
    int   shapes = 0;
    for (int i = 0; i < test.traceCount; ++i)
    {
        const GrassHandTest::Sample& m = test.trace[i];
        if (all)
        {
            Con_Printf(
                "vr_grass_hand_test: (trace) %3d t %.3f asked %.1f %.1f %.1f the hand %.1f %.1f %.1f you %.1f %.1f %.1f "
                "shapes %d\n",
                i,
                m.time - test.trace[0].time,
                m.asked.x,
                m.asked.y,
                m.asked.z,
                m.at.x,
                m.at.y,
                m.at.z,
                m.feet.x,
                m.feet.y,
                m.feet.z,
                m.shapes);
        }
        if (i < 3)
        {
            continue; // (the hand on its way to the line's start)
        }
        dyLo  = za::min(dyLo, m.at.y - m.asked.y);
        dyHi  = za::max(dyHi, m.at.y - m.asked.y);
        dxLo  = za::min(dxLo, m.at.x - m.asked.x);
        dxHi  = za::max(dxHi, m.at.x - m.asked.x);
        dzLo  = za::min(dzLo, m.at.z - m.asked.z);
        dzHi  = za::max(dzHi, m.at.z - m.asked.z);
        moved = za::max(moved, glm::length(glm::vec2{m.feet} - glm::vec2{test.trace[0].feet}));
        shapes += m.shapes > 0 ? 1 : 0;
    }
    int   still   = 0;
    float slowest = 1e9f, fastest = 0.f, thinnest = 1e9f;
    for (int i = 4; i < test.traceCount; ++i)
    {
        const GrassHandTest::Sample& m    = test.trace[i];
        const GrassHandTest::Sample& prev = test.trace[i - 1];
        const float                  dt   = static_cast<float>(m.time - prev.time);
        const float                  v    = dt > 0.f ? glm::length(m.at - prev.at) / dt : 0.f;
        still += glm::length(m.at - prev.at) < 0.001f ? 1 : 0;
        slowest  = za::min(slowest, v);
        fastest  = za::max(fastest, v);
        thinnest = za::min(thinnest, grass::densityAt(m.at, burnmap::cutSpan()));
    }
    Con_Printf(
        "vr_grass_hand_test: (seen) the sweep's hand frame to frame: %.0f .. %.0f units/s, %d frames not moved; the "
        "grass at it %.2f at the thinnest; rustles so far %d\n",
        slowest,
        fastest,
        still,
        thinnest,
        grasssound::rustles(true) - test.rustles);
    Con_Printf(
        "vr_grass_hand_test: (seen) the sweep: %d frames in %.3f s; the hand from where it was asked: across the line "
        "%.1f .. %.1f, along it %.1f .. %.1f, up %.1f .. %.1f; splatted in %d frames; you moved %.1f units\n",
        test.traceCount,
        test.traceCount > 0 ? test.trace[test.traceCount - 1].time - test.trace[0].time : 0.0,
        dyLo,
        dyHi,
        dxLo,
        dxHi,
        dzLo,
        dzHi,
        shapes,
        moved);
}

// The mock's head turned for the test: down at the hands' places, or (gate mode) level at the teleporter. Sent as the
// test places you and again once you are seen on the spot: the first is lost when the spawn's own facing arrives after
// it (grassflake: in real time 3 runs of 4 stood on the first spot facing away from its gate, saw no view through it
// and went on to the next spot).
void lookForTest()
{
    const glm::vec3 to = test.gateAt - test.spot;
    // (vr_mock_look turns the head in the tracking space: the play space's own yaw comes off the world's. On e2m3 that
    // yaw is 0 in some real-time runs and 180 in others, and the head then faced straight away from the gate.)
    const float space = hands::playSpaceYaw();
    Cbuf_AddText(test.gate ? va("vr_mock_look 0 %.1f\n", za::atan2(to.y, to.x) * 57.29578f - space)
                           : va("vr_mock_look 45 %.1f\n", 90.f - space));
}

// The newest write of the bend map within the hand's bend round `hand` (seconds ago; < 0: none): the middle and eight
// places at 0.6 of its radius. (Not the texel under its middle alone: a texel keeps the stronger push it has, and the
// hand's own middle pushes nothing, so that one is as old as the hand's leading edge passing it, 0.07 s at 108 u/s.)
[[nodiscard]] float freshestBy(const glm::vec3& hand)
{
    const float r    = za::clamp(vr_grass_hand_radius.value, 0.f, 48.f) * 0.6f;
    const float z    = floorAt(hand);
    float       best = -1.f;
    for (int i = 0; i < 9; ++i)
    {
        const float ox = i == 0 ? 0.f : za::cos(static_cast<float>(i) * 0.7853982f) * r;
        const float oy = i == 0 ? 0.f : za::sin(static_cast<float>(i) * 0.7853982f) * r;
        const float a  = texelAt(glm::vec3{hand.x + ox, hand.y + oy, z}).age;
        if (a >= 0.f && (best < 0.f || a < best))
        {
            best = a;
        }
    }
    return best;
}

void checkSweep()
{
    printSweep(test.traceAll);
    // What a player would see go wrong in real time, frame by frame of the sweep (grassflake): the blades under the
    // hand written in the frame before each one it moved and was splatted in (not late: within two frames and 30 ms),
    // the game's clock never going back, and the bend map's centre staying where you are (no recentring under a hand).
    {
        int   splatted = 0, late = 0, back = 0;
        float oldest = 0.f, centreMoved = 0.f, youMoved = 0.f;
        for (int i = 4; i < test.traceCount; ++i)
        {
            const GrassHandTest::Sample& m    = test.trace[i];
            const GrassHandTest::Sample& prev = test.trace[i - 1];
            const float                  dt   = static_cast<float>(m.time - prev.time);
            back += dt < 0.f ? 1 : 0;
            centreMoved = za::max(centreMoved, glm::length(m.centre - test.trace[4].centre));
            youMoved    = za::max(youMoved, glm::length(glm::vec2{m.feet} - glm::vec2{test.trace[4].feet}));
            // (a moving hand's: one held still is written again at its own slower pace, checked by the press)
            if (m.shapes > 0 && prev.shapes > 0 && glm::length(m.at - prev.at) > 0.01f)
            {
                ++splatted;
                late += m.age < 0.f || m.age > 2.f * za::max(dt, 0.f) + 0.03f ? 1 : 0;
                oldest = za::max(oldest, m.age);
            }
        }
        check(splatted > 8 && late == 0 && back == 0 && centreMoved <= youMoved + 8.f,
              va("each frame of the sweep (%d): the bend map written round the hand the frame before (%d late, the oldest "
                 "%.3f s), the clock never back (%d), the bend map's centre still (moved %.1f, you %.1f)",
                 splatted,
                 late,
                 oldest,
                 back,
                 centreMoved,
                 youMoved));
    }
    // Along the line it went (behind it, its wake: the hand's past), the blades on either side pushed away from it.
    // (The middle of the way the hand really went: on e1m3's spot something solid stops the hand 22 units short of its
    // line's end, 2 past the line's own middle, and the blades there are a resting hand's, not a passing one's.)
    glm::vec3 a = sweepAt(0.5f);
    if (test.traceCount > 8)
    {
        const glm::vec3 from = test.trace[4].at, to = test.trace[test.traceCount - 1].at;
        const float     shortOf = glm::length(glm::vec2{sweepAt(1.f)} - glm::vec2{to});
        if (shortOf > 8.f)
        {
            Con_Printf(
                "vr_grass_hand_test: (note) the hand stopped %.0f units short of its line's end (something solid in "
                "its way): the blades beside the middle of the way it went are read\n",
                shortOf);
            a = sweepAt(za::clamp(((from.x + to.x) * 0.5f - sweepAt(0.f).x) / 48.f, 0.f, 1.f));
        }
    }
    const glm::vec3      b = sweepAt(0.25f);
    const glm::vec3      left{a.x, a.y + 3.f, test.floorZ}, right{a.x, a.y - 3.f, test.floorZ};
    const bendmap::Texel l = texelAt(left), r = texelAt(right), w = texelAt(glm::vec3{b.x, b.y, test.floorZ});
    // Blades each side at all: grass on the spot's own floor under the place read (a wall or a step beside the line
    // has none, and nothing to bend). A side without is noted and not held against the hand; one side at least.
    float      zl = test.floorZ, zr = test.floorZ;
    const bool turfL = grass::turfBelow(glm::vec3{left.x, left.y, test.floorZ + 48.f}, 96.f, zl) &&
                       za::fabs(zl - test.floorZ) < 4.f &&
                       grass::densityAt(glm::vec3{left.x, left.y, test.floorZ + 1.f}, 8.f) > 0.f;
    const bool turfR = grass::turfBelow(glm::vec3{right.x, right.y, test.floorZ + 48.f}, 96.f, zr) &&
                       za::fabs(zr - test.floorZ) < 4.f &&
                       grass::densityAt(glm::vec3{right.x, right.y, test.floorZ + 1.f}, 8.f) > 0.f;
    if (!turfL || !turfR)
    {
        Con_Printf(
            "vr_grass_hand_test: (note) 3 units beside the hand's line no grass on this floor at %.0f %.0f (%s: its "
            "floor %.1f) %s%.0f %.0f (%s: its floor %.1f): that side's blades not read\n",
            left.x,
            left.y,
            turfL ? "grass" : "none",
            zl,
            "and ",
            right.x,
            right.y,
            turfR ? "grass" : "none",
            zr);
    }
    check((turfL || turfR) && (!turfL || (l.age >= 0.f && l.push.y > 0.1f)) &&
              (!turfR || (r.age >= 0.f && r.push.y < -0.1f)),
          va("a hand swept through the blades (10 over the floor, 72 u/s): pushed away from its line (%.2f each side, "
             "%.2f the other)",
             l.push.y,
             r.push.y));
    // The wake is the hand's own past: its blades were last written while the hand's bend still reached them, and
    // are still bent. So the texel's age is held against the time since the hand left it (measured: wakeLeft), not
    // against a figure of the 72 Hz frame grid (it was "over 0.15 s": the sweep is 48 frames, 0.67 s at fixed frames,
    // but under 0.2 s at real-time pacing, where the wake read 0.14 s and failed with the grass right). What it
    // protects: a texel something else rewrites every frame has no wake (age near 0 whatever the time since: the
    // shoulder joins' crush, grassvr), and one written long before the hand came is not the hand's. The margins: a
    // quarter of the time and two 72 Hz frames early (the last frames' weak edge of the bend may not be taken over
    // the stronger one already there), 0.1 s late (the hand's radius crossed at its 108 u/s: 0.05 s, and a frame).
    const float since = test.wakeLeft >= 0.0 ? static_cast<float>(cl.time - test.wakeLeft) : -1.f;
    check(glm::length(w.push) > 0.05f && since > 0.f && w.age >= since * 0.75f - 0.03f && w.age <= since + 0.1f,
          va("its wake: the blades the hand left %.2f s ago were last written %.2f s ago, still bent (%.2f) and springing back",
             since,
             w.age,
             glm::length(w.push)));
    if (handPlaced("a hand moving in the blades crushes nothing", test.sweepLow, 8.5f, 64.f))
        check(l.crush < 0.05f && r.crush < 0.05f,
              va("a hand moving in the blades crushes nothing (%.2f)", za::max(l.crush, r.crush)));
    // (what is drawn: the shader's read of the map there, through the frame's uniforms)
    const float leanL = grass::bladeLean(left), leanR = grass::bladeLean(right);
    check((turfL || turfR) && (!turfL || leanL > 5.f) && (!turfR || leanR > 5.f),
          va("the blades beside its line drawn bent (%.0f and %.0f degrees from upright)", leanL, leanR));
    if ((turfL && leanL <= 5.f) || (turfR && leanR <= 5.f))
    {
        grass::bendInfoAt("vr_grass_hand_test: (why)", left);
    }
    const int rustled = grasssound::rustles(true) - test.rustles;
    check(rustled >= 1, va("the hand's sweep through the blades rustled (%d)", rustled));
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
    // The test's steps and waits are counted in frames of 1/72 s of the game: at fixed frames every frame is one, and
    // in real time a step is taken once that much game time has passed (grassflake: uncapped, e2m3 draws 300 to 800
    // frames a second, so "30 frames looking at the gate" was 0.04 to 0.1 s, "the hand sent to the sweep's start in
    // frame 2" went out before the server had moved you there, and "40 frames standing" was over before the hand
    // arrived: the sweep then began with the hand up to 48 units off its line). A sweep and a drag move every frame
    // drawn, by the clock (moveFrames).
    const bool moving = test.step == TestStep::Sweep || test.step == TestStep::Swipe || test.step == TestStep::Gun;
    if (!moving)
    {
        if (cl.time >= test.tickAt && cl.time - test.tickAt < 0.9 / 72.0)
        {
            return;
        }
        test.tickAt = cl.time;
    }
    if (++test.frames > testGiveUp)
    {
        const entity_t* pe = cl.viewentity > 0 && cl.viewentity < cl.num_entities ? &cl_entities[cl.viewentity] : nullptr;
        check(false,
              va("timed out in step %d: you at %.1f %.1f %.1f (%s the ground), the spot %.1f %.1f %.1f",
                 static_cast<int>(test.step),
                 pe ? pe->origin[0] : 0.f,
                 pe ? pe->origin[1] : 0.f,
                 pe ? pe->origin[2] : 0.f,
                 cl.onground ? "on" : "off",
                 test.spot.x,
                 test.spot.y,
                 test.spot.z));
        finish();
        return;
    }
    const bool ready = cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 && cl.viewentity < cl.num_entities;
    switch (test.step)
    {
        case TestStep::Load:
        {
            const glm::vec3 given = test.spot;
            if (!ready || test.frames < 8 || !ZA_STRSTR(cl.worldmodel->name, va("/%s.bsp", test.map.cStr())) ||
                !grass::landSpot(test.spot))
            {
                test.spot = given;
                return;
            }
            if (test.given)
            {
                float z   = given.z;
                test.spot = given;
                check(grass::turfBelow(given + glm::vec3{0.f, 0.f, 24.f}, 64.f, z),
                      va("the given spot %.0f %.0f %.0f is over a grassy floor (%.1f)", given.x, given.y, given.z, z));
                test.spot.z = z;
            }
            if (test.gate)
            {
                const bool found = gateSpot(test.spot, test.gateAt, test.gateRank);
                check(found,
                      va("a grassy floor in front of a teleporter (%.0f %.0f %.0f, its gate at %.0f %.0f %.0f)",
                         test.spot.x,
                         test.spot.y,
                         test.spot.z,
                         test.gateAt.x,
                         test.gateAt.y,
                         test.gateAt.z));
                if (!found)
                {
                    finish();
                    return;
                }
            }
            test.floorZ = test.spot.z;
            Cbuf_AddText(
                va("god\nnotarget\nsetpos %.1f %.1f %.1f\n", test.spot.x, test.spot.y, test.spot.z + testPlayerFeet + 1.f));
            // (looking down at the hands' places; `gate`: at the teleporter, level)
            const glm::vec3 to = test.gateAt - test.spot;
            Cbuf_AddText(test.gate ? va("vr_mock_look 0 %.1f\nvr_grass_map_show 1\n", za::atan2(to.y, to.x) * 57.29578f)
                                   : "vr_mock_look 45 90\nvr_grass_map_show 1\n");
            // (the shotgun in the main hand, gripped: a VR hand holds its weapon while its grip is held)
            Cbuf_AddText("+grabright\nvr_mock_button main grip 1\nimpulse 154\n"); // (150 + WID_SHOTGUN: given)
            test.step   = TestStep::Place;
            test.frames = 0;
            return;
        }
        case TestStep::Place:
        {
            test.gateViews = za::max(test.gateViews, portals::viewCount(0));
            if (test.gate && test.gateViews > 0 && test.viewAt < 0)
            {
                test.viewAt = test.frames;
                Con_Printf("vr_grass_hand_test: (seen) the gate's view comes %.3f s into the map\n", cl.time);
                Con_Printf(
                    "vr_grass_hand_test: (seen) the gate's view first counted in frame %d of this spot, %d frames, "
                    "%.3f s of the game and %.3f s of the wall clock after you were on it\n",
                    test.frames,
                    test.placedAt > 0 ? test.frames - test.placedAt : -1,
                    test.placedAt > 0 ? cl.time - test.placedTime : -1.0,
                    test.placedAt > 0 ? realtime - test.placedReal : -1.0);
            }
            const entity_t* pe = ready ? &cl_entities[cl.viewentity] : nullptr; // (gemrev low: checked first)
            const bool onSpot = pe && glm::length(glm::vec2{pe->origin[0] - test.spot.x, pe->origin[1] - test.spot.y}) <= 4.f;
            if (test.frames == 2)
            {
                handTo("off", sweepAt(0.f));
                // (the main hand and its gun kept behind you meanwhile: resting by the sweep's line they
                // pushed its blades their own way)
                handTo("main", overTurf(glm::vec3{-30.f, -36.f, burnmap::cutSpan() + 40.f}));
            }
            if (onSpot && test.placedAt == 0)
            {
                test.placedAt   = test.frames;
                test.placedTime = cl.time;
                test.placedReal = realtime;
                lookForTest();
                Con_Printf("vr_grass_hand_test: (seen) on the spot %.3f s into the map: the play space's yaw %.1f, the view's %.1f\n",
                           cl.time,
                           hands::playSpaceYaw(),
                           cl.viewangles[YAW]);
            }
            // The off hand at the sweep's start before the sweep begins: sent again while it is not there (a move is a
            // correction from where the hand was last seen, a frame or two old, and the first went out before you
            // were on the spot).
            const bool handThere = glm::length(local().hand[0].pts[0].at - sweepAt(0.f)) < 6.f;
            if (onSpot && test.placedAt != 0 && !handThere && test.frames > test.placedAt + 2 && (test.frames & 3) == 0)
            {
                handTo("off", sweepAt(0.f));
            }

            // You really stand on the spot: walking, once the server's setpos has put you there (it left noclip on,
            // hanging you a unit over the floor, touching nothing). A spot that moves a walking player off it (on
            // e1m3's sample something carries you 330 units away and 120 up) is stood on in noclip as before, its jump
            // not checked.
            if (onSpot && !test.noWalk && test.walkAt == 0 && test.frames >= test.placedAt + 2)
            {
                launchPlayer(0.f);
                test.walkAt = test.frames;
            }
            if (!onSpot && test.walkAt != 0 && !test.noWalk && test.frames > test.walkAt + 40)
            {
                Con_Printf(
                    "vr_grass_hand_test: (note) walking, you are moved off this spot (to %.0f %.0f %.0f): the test "
                    "stands on it in noclip, its jump not checked\n",
                    pe ? pe->origin[0] : 0.f,
                    pe ? pe->origin[1] : 0.f,
                    pe ? pe->origin[2] : 0.f);
                test.noWalk   = true;
                test.placedAt = 0;
                Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", test.spot.x, test.spot.y, test.spot.z + testPlayerFeet + 1.f));
                return;
            }
            // `gate`: no view through the gate from here in 30 frames of looking at it (it faces the other way, or is
            // round a corner): the next spot by a gate, up to 24 of them.
            if (test.gate && onSpot && test.gateViews == 0 && test.frames >= test.placedAt + 30 &&
                cl.time - test.placedTime >= 1.0 && test.gateTries < 24)
            {
                glm::vec3 spot{0.f}, gateAt{0.f};
                if (gateSpot(spot, gateAt, test.gateRank))
                {
                    const hands::State& hs = hands::current();
                    Con_Printf(
                        "vr_grass_hand_test: (note) no view through the gate from %.0f %.0f %.0f in %d frames, "
                        "%.3f s of the game, %.3f s of the wall clock on it (the head %.0f %.0f %.0f, facing "
                        "%.0f; the gate %.0f %.0f %.0f): the next spot\n",
                        test.spot.x,
                        test.spot.y,
                        test.spot.z,
                        test.frames - test.placedAt,
                        cl.time - test.placedTime,
                        realtime - test.placedReal,
                        hs.head.x,
                        hs.head.y,
                        hs.head.z,
                        hs.headAngles[YAW],
                        test.gateAt.x,
                        test.gateAt.y,
                        test.gateAt.z);
                    ++test.gateTries;
                    test.viewAt   = -1;
                    test.spot     = spot;
                    test.gateAt   = gateAt;
                    test.floorZ   = spot.z;
                    test.frames   = 2; // (the sweep's hand is sent to its new start below, next frame)
                    test.placedAt = test.walkAt = 0;
                    test.noWalk                 = false;
                    const glm::vec3 to          = gateAt - spot;
                    Cbuf_AddText(va("setpos %.1f %.1f %.1f\nvr_mock_look 0 %.1f\n",
                                    spot.x,
                                    spot.y,
                                    spot.z + testPlayerFeet + 1.f,
                                    za::atan2(to.y, to.x) * 57.29578f));
                    handTo("off", sweepAt(0.f));
                    // (the main hand and its gun kept behind you meanwhile: resting by the sweep's line they
                    // pushed its blades their own way)
                    handTo("main", overTurf(glm::vec3{-30.f, -36.f, burnmap::cutSpan() + 40.f}));
                    return;
                }
                test.gateTries = 24; // (no more spots: the check below fails)
            }
            if (!onSpot || !cl.onground || test.frames < test.placedAt + 40 || (test.walkAt == 0 && !test.noWalk))
            {
                return;
            }
            // (the gate's view, or every spot tried; the hand at the sweep's start, or 2 s of sending it there)
            if ((test.gate && test.gateViews == 0 && test.gateTries < 24) ||
                (!handThere && test.frames < test.placedAt + 144))
            {
                return;
            }

            if (test.gate)
            {
                Con_Printf("vr_grass_hand_test: (seen) the spot %.0f %.0f %.0f by the gate at %.0f %.0f %.0f, the %d. tried\n",
                           test.spot.x,
                           test.spot.y,
                           test.spot.z,
                           test.gateAt.x,
                           test.gateAt.y,
                           test.gateAt.z,
                           test.gateTries + 1);
            }
            float      z     = 0.f;
            const bool under = grass::turfBelow(test.spot + glm::vec3{0.f, 36.f, 8.f}, 32.f, z);
            check(under, va("grass under the hands' places (its floor %.1f, the spot's %.1f)", z, test.floorZ));
            test.floorZ = z;
            if (test.gate)
            {
                check(test.gateViews > 0,
                      va("a teleporter's view in the eye's frame (%d views through gates, the map's gate sides %d)",
                         test.gateViews,
                         portals::mapGates()));
            }
            const float feetLean = underFeet(test.spot);
            const float flat     = za::clamp(vr_grass_crush.value, 0.f, 88.f);
            check(feetLean > flat * 0.5f,
                  va("standing on the grass: the blade under your feet drawn crushed (%.0f degrees, Flatness %.0f)",
                     feetLean,
                     flat));
            if (feetLean <= flat * 0.5f)
            {
                grass::bendInfoAt("vr_grass_hand_test: (why)", glm::vec3{test.spot.x, test.spot.y, floorAt(test.spot)});
            }
            test.rustles = grasssound::rustles(true);
            // (the sweep's hand put at its place each frame from the play space's own, not corrected from where it
            // was last seen: that correction lags a frame or two, and at 300 to 800 frames a second the hand went in
            // bursts of 13 to 2000 units a second about the line)
            test.absoluteWas = vr_mock_hand_to_absolute.value;
            Cvar_SetValueQuick(&vr_mock_hand_to_absolute, 1.f);
            Cbuf_AddText("screenshot\n"); // (before: nothing bent by the hands)
            test.step   = TestStep::Sweep;
            test.frames = 0;
            return;
        }
        case TestStep::Sweep:
        {
            if (const float f = moveFrames(); f <= static_cast<float>(testMoveFrames) + 0.5f)
            {
                handTo("off", sweepAt(za::min(f / static_cast<float>(testMoveFrames), 1.f)));
                if (test.traceCount < 192 && ready)
                {
                    const entity_t& me            = cl_entities[cl.viewentity];
                    test.trace[test.traceCount++] = GrassHandTest::
                        Sample{cl.time,
                               sweepAt(za::min(f / static_cast<float>(testMoveFrames), 1.f)),
                               local().hand[0].pts[0].at,
                               glm::vec3{me.origin[0], me.origin[1], me.origin[2]},
                               local().hand[0].lastShapes,
                               freshestBy(local().hand[0].pts[0].at),
                               glm::vec2{grass::bendCentre()}};
                }
                if (f > 2.f)
                {
                    const glm::vec3 at = local().hand[0].pts[0].at;
                    test.sweepLow      = za::min(test.sweepLow, at.z - floorAt(at));
                    if (glm::length(glm::vec2{at} - glm::vec2{sweepAt(0.25f)}) <=
                        za::clamp(vr_grass_hand_radius.value, 0.f, 48.f))
                    {
                        test.wakeLeft = cl.time;
                    }
                }
                return;
            }
            checkSweep();
            if (test.swipe)
            {
                test.step   = TestStep::Swipe;
                test.frames = 0;
                return;
            }
            Cvar_SetValueQuick(&vr_mock_hand_to_absolute, test.absoluteWas);
            handTo("off", pressAt());
            test.step   = TestStep::Press;
            test.frames = 0;
            return;
        }
        case TestStep::Swipe:
        {
            // A 144 u/s stroke across the centre of one texel, reversing every eight frames.
            const float f    = moveFrames();
            glm::vec3   root = sweepAt(0.5f);
            for (int k = 0; k < 2; ++k)
            {
                root[k] = (za::floor(root[k] / bendmap::TEXEL) + 0.5f) * bendmap::TEXEL;
            }
            const float phase = f - 16.f * za::floor(f / 16.f);
            handTo("off", root + glm::vec3{8.f - 2.f * za::fabs(phase - 8.f), 0.f, 0.f});
            const float bend = texelAt(root).push.x;
            if (f > 16.f)
            {
                test.swipeMin  = za::min(test.swipeMin, bend);
                test.swipeMax  = za::max(test.swipeMax, bend);
                test.swipeStep = za::max(test.swipeStep, za::fabs(bend - test.swipeLast));
            }
            test.swipeLast = bend;
            if (f < 64.f)
            {
                return;
            }
            check(test.swipeMin < -0.1f && test.swipeMax > 0.1f && test.swipeStep < 0.6f,
                  va("alternating swipes bend both ways smoothly (%.3f to %.3f, largest step %.3f rad)",
                     test.swipeMin,
                     test.swipeMax,
                     test.swipeStep));
            Cvar_SetValueQuick(&vr_mock_hand_to_absolute, test.absoluteWas);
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
            const glm::vec3      hand = local().hand[0].pts[0].at;
            const bendmap::Texel t    = texelAt(glm::vec3{hand.x, hand.y, floorAt(hand)});
            if (handPlaced("an empty hand pressed down on the grass", hand.z - floorAt(hand), -2.f, 6.f))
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
            const glm::vec3      hand = local().hand[0].pts[0].at;
            const bendmap::Texel t    = texelAt(glm::vec3{hand.x, hand.y, floorAt(hand)});
            // (nothing written there since it came: the texel empty, or older than its stay)
            if (handPlaced("a hand over the blades' tops", hand.z - floorAt(hand), burnmap::cutSpan() + 12.f, 1e9f))
                check(local().hand[0].lastShapes == 0 && (t.age < 0.f || t.age > 0.25f),
                      va("a hand over the blades' tops (%.0f over the floor): bends nothing (%d shapes, the texel's age %.2f s)",
                         hand.z - floorAt(hand),
                         local().hand[0].lastShapes,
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
            const HandPoints& h = local().hand[1];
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
            if (const float f = moveFrames(); f <= static_cast<float>(testMoveFrames) + 0.5f)
            {
                handTo("main", gunAt(za::min(f / static_cast<float>(testMoveFrames), 1.f)));
                if (!test.gunMid && f >= static_cast<float>(testMoveFrames / 2) - 0.5f)
                {
                    test.gunMid  = true;
                    test.gunFar  = gunFarEnd();
                    test.gunHand = local().hand[1].pts[0].at;
                }
                return;
            }
            // Where the gun's far end passed halfway through the drag (well off the hand's own bend), the blades bent.
            const glm::vec3      hand = local().hand[1].pts[0].at;
            const glm::vec3      p{test.gunFar.x, test.gunFar.y, floorAt(test.gunFar)};
            const bendmap::Texel t   = texelAt(p);
            const float          off = glm::length(glm::vec2{test.gunFar} - glm::vec2{test.gunHand});
            // (a gun the mock could only hold over the blades' tops drags through nothing)
            if (handPlaced("a held gun dragged through the grass (its far end)",
                           test.gunFar.z - floorAt(test.gunFar),
                           -4.f,
                           burnmap::cutSpan()))
                check(off > za::clamp(vr_grass_hand_radius.value, 0.f, 48.f) + 4.f && t.age >= 0.f &&
                          glm::length(t.push) > 0.1f,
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
            // (the gun let go and the hands lifted clear first: a gripping hand by a wall takes hold of it)
            Cbuf_AddText("-grabright\nvr_mock_button main grip 0\nvr_mock_hand_aim main off\n");
            handTo("main", overTurf(glm::vec3{-12.f, 30.f, burnmap::cutSpan() + 40.f}));
            handTo("off", overTurf(glm::vec3{12.f, 30.f, burnmap::cutSpan() + 40.f}));
            test.step   = TestStep::Jump;
            test.frames = 0;
            return;
        }
        case TestStep::Jump:
        {
            // In the air nothing of yours is on the grass: the blades beside where you stood stay up (your body's parts
            // are not benders: one whose model's box reached far under you crushed them as you rose, grassvr).
            if (test.frames < 6)
            {
                return;
            }
            if (test.noWalk)
            {
                Con_Printf(
                    "vr_grass_hand_test: (not checked) a jump on the grass: this spot moves a walking player off it\n");
                test.step   = TestStep::Shot;
                test.frames = 0;
                return;
            }
            if (test.frames == 6)
            {
                launchPlayer();
            }
            const entity_t& pe = cl_entities[cl.viewentity];
            const float     up = pe.origin[2] - testPlayerFeet - test.spot.z;
            test.downFrames    = cl.onground && up < 4.f ? test.downFrames + 1 : 0;
            if (up > 4.f)
            {
                test.inAir    = true;
                test.jumpTop  = za::max(test.jumpTop, up);
                test.jumpLean = za::max(test.jumpLean, leanAt(besideAt()));
            }
            if ((!test.inAir || test.downFrames < 6) && test.frames < 300)
            {
                return;
            }
            check(test.inAir && test.jumpTop > 24.f, va("a jump on the grass: %.0f units up", test.jumpTop));
            check(test.jumpLean < 20.f,
                  va("in the air: the blades 32 units from where you stood not crushed (%.0f degrees at most)",
                     test.jumpLean));
            if (test.jumpLean >= 20.f)
            {
                grass::bendInfoAt("vr_grass_hand_test: (why)", besideAt());
            }
            test.step   = TestStep::Land;
            test.frames = 0;
            return;
        }
        case TestStep::Land:
        {
            if (test.frames < testHoldFrames)
            {
                return;
            }
            const entity_t& pe       = cl_entities[cl.viewentity]; // (where you came down)
            const float     feetLean = underFeet(glm::vec3{pe.origin[0], pe.origin[1], pe.origin[2]});
            const float     flat     = za::clamp(vr_grass_crush.value, 0.f, 88.f);
            // (back on the turf you left: a throw that ended on a ledge, or never came down, is not a landing on grass)
            const float off  = glm::length(glm::vec2{pe.origin[0] - test.spot.x, pe.origin[1] - test.spot.y});
            const float over = pe.origin[2] - testPlayerFeet - test.spot.z;
            if (cl.onground && off < 8.f && over < 4.f)
            {
                check(feetLean > flat * 0.5f,
                      va("landed: the blade under your feet drawn crushed again (%.0f degrees)", feetLean));
            }
            else
            {
                Con_Printf("vr_grass_hand_test: (not checked) landed: you came down %.0f units from the spot, %.0f over it\n",
                           off,
                           over);
            }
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
    test       = GrassHandTest{};
    test.map   = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3"};
    test.gate  = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "gate"); // vr_grass_hand_test <map> gate
    test.swipe = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "swipe");
    // (a last word `trace`: every frame of the sweep printed, the asked place against the hand's)
    test.traceAll = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(Cmd_Argc() - 1), "trace");
    if (Cmd_Argc() > 5 && !q_strcasecmp(Cmd_Argv(2), "at")) // vr_grass_hand_test <map> at <x> <y> <z>
    {
        test.given = true;
        test.spot  = glm::vec3{Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5))};
    }
    test.step = TestStep::Load;
    if (vr_grass.value == 0.f)
    {
        Cvar_SetValueQuick(&vr_grass, 1.f);
    }
    Cbuf_AddText(va("map %s\n", test.map.cStr()));
}

void info_f()
{
    if (cl.maxclients > 1)
    {
        Con_Printf("grass hands: other players %d points, %d shapes last frame\n", local().otherPoints, local().otherShapes);
    }
    for (int h = 0; h < 2; ++h)
    {
        const HandPoints& hp = local().hand[h];
        if (hp.spear)
        {
            Con_Printf("grass hands: spear cutting tip %.1f %.1f %.1f, edge 4 units, speed %.1f\n",
                       hp.tip.x,
                       hp.tip.y,
                       hp.tip.z,
                       glm::length(hp.tipVel));
        }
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

void frame(const SeatCtx& ctx, const hands::State& s, const view::ViewEntity weapon[2])
{
    if (ctx.index() == 0)
    {
        testStep();
    }
    GrassHands&  st  = localHands.get(ctx);
    const double now = ctx.client().time;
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
        const bool wasSpear = hp.spear;
        hp.spear            = false;
        hp.count            = 0;
        hp.holds            = false;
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
        // The spear's drawn point can move rapidly while the gripping hand is still.
        // Its shaft brushes grass along the whole box but has no cutting edge.
        if (hp.holds && q_strcasestr(hp.weaponName, "spear"))
        {
            glm::vec3 handle, tip;
            if (view::heldWeaponLine(h, handle, tip) && glm::length(tip - handle) > 0.1f)
            {
                const glm::vec3 d = tip - hp.tip;
                hp.tipVel = wasSpear && st.frame == host_framecount - 1 && dt > 0.f && dt < 0.25f && glm::length(d) < JUMP_CUT
                                ? d / dt
                                : glm::vec3{0.f};
                hp.spear  = true;
                hp.tip    = tip;
                hp.tipDir = glm::normalize(tip - handle);
            }
        }
        // Each one's speed from its last place (the same point of the same thing as last frame)
        const bool timed = st.frame == host_framecount - 1 && st.player == ctx.viewEntity() && dt > 0.f && dt < 0.25f &&
                           was == hp.count;
        for (int i = 0; i < hp.count; ++i)
        {
            Point&          q = hp.pts[i];
            const glm::vec3 d = timed ? q.at - old[i].at : glm::vec3{0.f};
            q.vel             = timed && glm::length(d) < JUMP_CUT ? d / dt : glm::vec3{0.f};
        }
    }
    st.time   = now;
    st.frame  = host_framecount;
    st.player = ctx.viewEntity();
}

namespace
{
// Only the geometry the remote wearer actually sent. No local inventory lookup,
// attachment tests or destructive sweeps on behalf of a network copy.
void sampleRemote(const SeatCtx& ctx, GrassHands& pose, const RemotePlayerCtx& player)
{
    if (pose.frame == host_framecount)
    {
        return;
    }
    const float dt = static_cast<float>(ctx.client().time - pose.time);
    for (int h = 0; h < 2; ++h)
    {
        HandPoints&      hp  = pose.hand[h];
        const HandPoints old = hp;
        hp                   = HandPoints{};
        if (!player.hasHand[h])
        {
            continue;
        }
        Point& p = hp.pts[hp.count++];
        p.at     = player.handPos[h];
        p.radius = za::clamp(vr_grass_hand_radius.value, 0.f, 48.f);
        p.thick  = p.radius * HAND_BOTTOM;
        if (const view::ViewEntity* weapon = mpavatar::drawnWeapon(player.entNum, h))
        {
            hp.weaponSlot = weapons::slotForModel(weapon->ent.model);
            hp.count += weaponPoints(*weapon, hp.pts + 1, MAX_POINTS - 1, hp);
        }
        if (pose.frame == host_framecount - 1 && dt > 0.f && dt < 0.25f)
        {
            const int n = old.weaponSlot == hp.weaponSlot && old.count == hp.count ? hp.count : za::min(1, old.count);
            for (int i = 0; i < n; ++i)
            {
                const glm::vec3 d = hp.pts[i].at - old.pts[i].at;
                hp.pts[i].vel     = glm::dot(d, d) < JUMP_CUT * JUMP_CUT ? d / dt : glm::vec3{0.f};
            }
        }
    }
    pose.player = player.entNum;
    pose.frame  = host_framecount;
    pose.time   = ctx.client().time;
}

template <typename F>
void forEachPose(const SeatCtx& ctx, F&& fn)
{
    fn(localHands.get(ctx));
    if (ctx.client().maxclients <= 1 || vr_grass_hand_radius.value <= 0.f)
    {
        return;
    }
    if (seat::inPlay() > 1)
    {
        seat::forEachLocalSeat([&](const SeatCtx& other)
        {
            GrassHands& pose = localHands.get(other);
            if (other.index() != ctx.index() && other.client().worldmodel == ctx.client().worldmodel &&
                pose.player == other.viewEntity() && pose.frame >= host_framecount - 1)
            {
                fn(pose);
            }
        });
    }
    forEachVisiblePlayer(ctx,
                         [&](const PlayerSample& p)
    {
        if (p.isRemote() && p.avatar)
        {
            GrassHands& pose = remoteHands[p.entNum];
            sampleRemote(ctx, pose, p);
            fn(pose);
        }
    });
}

int splatPose(const SeatCtx& ctx, GrassHands& st, float gather, bool recordStats)
{
    if (st.frame < host_framecount - 1)
    {
        if (recordStats)
        {
            st.hand[0].lastShapes = st.hand[1].lastShapes = st.lastShapes = 0;
        }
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
    for (int h = 0; h < 2; ++h)
    {
        HandPoints& hp     = st.hand[h];
        float       speed2 = 0.f;
        glm::vec3   brushAt{};
        int         shapes = 0;
        float       bestK  = 0.f;
        for (int i = 0; i < hp.count; ++i)
        {
            const Point& p = hp.pts[i];
            if (p.radius <= 0.f)
            {
                continue;
            }
            const float dx = p.at.x - ctx.eye().x, dy = p.at.y - ctx.eye().y;
            const float rMax = gather + p.radius;
            if (dx * dx + dy * dy > rMax * rMax)
            {
                continue;
            }
            const float bottom = p.at.z - p.thick;
            float       floorZ = 0.f;
            if (!grass::turfBelow(glm::vec3{p.at.x, p.at.y, bottom}, top + 8.f, floorZ))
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
            // Keep the real bottom: a hand over a short blade can still be below the tallest tuft.
            bendmap::splatCircle(
                bendmap::Circle{glm::vec3{p.at.x, p.at.y, za::max(floorZ, bottom)},
                                glm::vec2{p.vel},
                                p.radius,
                                push * (0.35f + 0.65f * depth),
                                foot,
                                k,
                                dur,
                                true});
            const float speed = glm::dot(p.vel, p.vel);
            if (speed > speed2 && (push > 0.f || k > 0.f))
            {
                speed2  = speed;
                brushAt = glm::vec3{p.at.x, p.at.y, za::max(floorZ, bottom)};
            }
            ++shapes;
            bestK = za::max(bestK, foot > 0.f ? k : 0.f);
        }
        if (speed2 > 0.f && st.frame == host_framecount)
        {
            grasssound::brush(st.player,
                              h,
                              brushAt,
                              glm::sqrt(speed2),
                              ctx.client().time,
                              static_cast<float>(ctx.client().time - ctx.client().oldtime));
        }
        if (recordStats)
        {
            hp.lastShapes = shapes;
            hp.lastCrush  = bestK;
        }
        total += shapes;
    }
    if (recordStats)
    {
        st.lastShapes = total;
    }
    return total;
}
} // namespace

int splat(const SeatCtx& ctx)
{
    int         total  = 0;
    const float gather = bendmap::fadeSpan().y;
    GrassHands& mine   = localHands.get(ctx);
    mine.otherPoints = mine.otherShapes = 0;
    forEachPose(ctx,
                [&](GrassHands& pose)
    {
        const bool isMine = &pose == &mine;
        const int  shapes = splatPose(ctx, pose, gather, isMine);
        total += shapes;
        if (!isMine)
        {
            mine.otherPoints += pose.hand[0].count + pose.hand[1].count;
            mine.otherShapes += shapes;
        }
    });
    return total;
}

void visitPoints(const SeatCtx& ctx, za::FunctionRef<void(const glm::vec3&, float, const glm::vec3&)> fn)
{
    forEachPose(ctx,
                [&](const GrassHands& pose)
    {
        if (pose.frame < host_framecount - 1)
        {
            return;
        }
        for (const HandPoints& hp : pose.hand)
        {
            for (int i = 0; i < hp.count; ++i)
            {
                const Point& p = hp.pts[i];
                fn(p.at, p.radius, p.vel);
            }
        }
    });
}

void registerCommands()
{
    Cmd_AddCommand("vr_grass_hand_test", test_f);
    Cmd_AddCommand("vr_grass_hand_info", info_f);
}

void alsoWanted(const bool on)
{
    local().alsoWanted = on;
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
    for (const char* w :
         {"spear", "axe", "knife", "dagger", "sword", "saw", "blade", "machete", "sickle", "scythe", "bayonet"})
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
    const GrassHands& st = local();
    if (hand < 0 || hand > 1 || st.time < 0.0 || cl.time - st.time > 0.1 || cl.time < st.time)
    {
        return false;
    }
    const HandPoints& hp = st.hand[hand];
    if (!hp.holds || hp.count < 2 || hp.weaponSlot < 0)
    {
        return false;
    }
    if (edge == Edge::Sharp && q_strcasestr(hp.weaponName, "spear"))
    {
        if (!hp.spear || glm::length(hp.tipVel) < minSpeed)
        {
            return false;
        }
        vel = hp.tipVel;
        a   = hp.tip - hp.tipDir * 4.f;
        b   = hp.tip;
        return true;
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
    weaponSlot           = -2;
    const GrassHands& st = local();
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

void reset(int seatIndex)
{
    localHands.get(seatIndex) = GrassHands{};
    if (seatIndex != 0)
    {
        return;
    }
    for (GrassHands& rh : remoteHands)
    {
        rh = GrassHands{};
    }
}

} // namespace qvr::grass::grasshands
