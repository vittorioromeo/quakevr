// vr_flatfeet.cpp -- flatfeet (his feedback 2026-11-29: "in flatscreen mode it seems like the players' feet penetrate
// the floor a little bit, this is noticeable in splitscreen"): the drawn feet against the floor under them.
//
// vr_flat_feet_test (Misc/quakevr/flat_feet_test.sh): two flat seats in a coop game on vrtesthall, each seat's own body
// and its copy of the other seat's, standing, crouched, walking (asserted), up stairs and a ramp (printed).
//
// vr_feet_floor (Debug menu, Avatar): this seat's drawn feet over the floor under them, in units (below 0: sunk in it):
// your own body's lowest foot vertex (the posed mesh, skinned as drawn) and each other player's body's sole (its ankle
// less the ankle's height over the sole, as posed), each against a trace down under it.
#include "vr_flatfeet.hpp"
#include <stddef.h>

#include "vr_avatar.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "world.h"
#include "input.h"
#include "Zancle/Container/Vector.hpp"
#include "vr_mpavatar.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_units.hpp"
#include "render.h"
#include "cvars/vr_cvars_flat.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::flatfeet
{

namespace
{

// seat-shared: posedMesh's buffers, reused (filled and read within one call)
struct MeshScratch
{
    za::Vector<glm::vec3>     verts;
    za::Vector<unsigned>      tris;
    za::Vector<unsigned char> parts;
    za::Vector<unsigned char> body; // per vertex: on a torso-and-legs triangle
} mesh;

// The floor under `p` (x, y): a trace down from `from` units over `top`.
[[nodiscard]] float floorUnder(const glm::vec3& p, const float top)
{
    const glm::vec3 start{p.x, p.y, top};
    const trace_t   tr = worldtrace::world(start, start - glm::vec3{0.f, 0.f, 128.f}, true);
    return tr.fraction < 1.f ? tr.endpos[2] : -1e9f;
}

// How far `p` (x, y) is from the segment a..b, flat.
[[nodiscard]] float flatDistance(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec2 q{p.x, p.y}, s{a.x, a.y}, e{b.x, b.y};
    const glm::vec2 d    = e - s;
    const float     len2 = glm::dot(d, d);
    const float     t    = len2 > 1e-6f ? glm::clamp(glm::dot(q - s, d) / len2, 0.f, 1.f) : 0.f;
    return glm::length(q - (s + d * t));
}

} // namespace

bool ownFeet(Feet& out)
{
    avatar::Skeleton k;
    if (!avatar::skeleton(k) || !k.legs || !avatar::posedMesh(mesh.verts, mesh.tris, mesh.parts))
    {
        return false;
    }
    const size_t n = mesh.verts.size();
    mesh.body.resize(n);
    for (size_t i = 0; i < n; i++)
    {
        mesh.body[i] = 0;
    }
    for (size_t t = 0; t < mesh.parts.size(); t++)
    {
        if (mesh.parts[t] == 0)
        {
            for (int c = 0; c < 3; c++)
            {
                mesh.body[mesh.tris[t * 3 + c]] = 1;
            }
        }
    }
    for (int side = 0; side < 2; side++)
    {
        // The foot's vertices: under the knee's middle, near the line from the heel (behind the ankle) to the toe.
        const glm::vec3 toe   = k.toe[side];
        const glm::vec3 heel  = k.ankle[side] - (toe - k.ankle[side]) * 0.35f;
        const float     reach = 0.07f * k.m2w;
        const float     under = (k.ankle[side].z + k.knee[side].z) * 0.5f;
        float           low   = 1e9f;
        glm::vec3       at    = k.ankle[side];
        for (size_t i = 0; i < n; i++)
        {
            const glm::vec3& v = mesh.verts[i];
            if (mesh.body[i] && v.z < under && v.z < low && flatDistance(v, heel, toe) < reach)
            {
                low = v.z;
                at  = v;
            }
        }
        out.found[side]     = low < 1e8f;
        out.sole[side]      = low < 1e8f ? low : k.ankle[side].z - k.sole[side];
        out.floor[side]     = floorUnder(at, k.knee[side].z);
        out.ankleSole[side] = k.ankle[side].z - k.sole[side];
        out.ahead[side]     = glm::dot(at - k.ankle[side], toe - k.ankle[side]) /
                              za::max(1e-3f, glm::dot(toe - k.ankle[side], toe - k.ankle[side]));
    }
    return true;
}

bool otherFeet(const int player, Feet& out)
{
    avatar::Skeleton k;
    if (!avatar::otherSkeleton(player, k) || !k.legs)
    {
        return false;
    }
    for (int side = 0; side < 2; side++)
    {
        out.sole[side]      = k.ankle[side].z - k.sole[side];
        out.ankleSole[side] = out.sole[side];
        // (the floor under the ankle and the toe: the higher, the step a foot stands on)
        out.floor[side] = za::max(floorUnder(k.ankle[side], k.knee[side].z), floorUnder(k.toe[side], k.knee[side].z));
    }
    return true;
}

float gap(const Feet& f)
{
    return za::min(f.sole[0] - f.floor[0], f.sole[1] - f.floor[1]);
}

namespace
{

// deskcam: this seat's view as last drawn (VR_FlatViewDrop's, before a lean), its posed head and its flat body's own
// eye height, each over its box's feet (the server's box: a local game). False: not in a local flat-screen game.
[[nodiscard]] bool eyeHeights(float& view, float& head, float& body)
{
    if (!flatplay::active() || !sv.active || cl.viewentity < 1 || cl.viewentity > svs.maxclients ||
        !svs.clients[cl.viewentity - 1].edict)
    {
        return false;
    }
    const edict_t* p    = svs.clients[cl.viewentity - 1].edict;
    const float    feet = p->v.origin[2] + p->v.mins[2];
    view                = flatplay::lastViewOrigin().z - feet;
    head                = hands::current().head.z - feet;
    body                = units::eyeHeight() * units::metresToUnits();
    return true;
}

void feetFloor_f()
{
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        Con_Printf("vr_feet_floor: not in a game\n");
        return;
    }
    Feet f;
    if (ownFeet(f))
    {
        Con_Printf(
            "vr_feet_floor: you (player %d): lowest foot vertex over the floor %.2f %.2f (ankle less sole %.2f %.2f; "
            "mesh %d %d; %d verts)\n",
            cl.viewentity,
            f.sole[0] - f.floor[0],
            f.sole[1] - f.floor[1],
            f.ankleSole[0] - f.floor[0],
            f.ankleSole[1] - f.floor[1],
            f.found[0] ? 1 : 0,
            f.found[1] ? 1 : 0,
            static_cast<int>(mesh.verts.size()));
    }
    else
    {
        Con_Printf("vr_feet_floor: you: no posed body with legs\n");
    }
    for (int p = 1; p <= cl.maxclients && p < MAX_SCOREBOARD + 1; p++)
    {
        if (p != cl.viewentity && otherFeet(p, f))
        {
            Con_Printf("vr_feet_floor: player %d: sole over the floor %.2f %.2f\n",
                       p,
                       f.sole[0] - f.floor[0],
                       f.sole[1] - f.floor[1]);
        }
    }
    float view = 0.f, head = 0.f, body = 0.f;
    if (eyeHeights(view, head, body))
    {
        Con_Printf("vr_feet_floor: eyes: view %.2f, posed head %.2f, body %.2f units over your box's feet (lift %.2f)\n",
                   view,
                   head,
                   body,
                   flatplay::eyeLift());
    }
}

// vr_flat_eye_test (deskcam; Misc/quakevr/flat_eye_test.sh): standing still in flat play, this seat's view as last
// drawn and its posed head at its body's own eye height over its box's feet (deskcam), its lower foot
// on the floor. Prints "flat_eye_test: N passed, M failed".
void eyeTest_f()
{
    testkit::Tally tally;
    const auto     check = [&](const bool ok, const char* what)
    {
        if (tally.check(ok, "flat_eye_test", what))
        {
            Con_Printf("flat_eye_test: PASS %s\n", what);
        }
    };
    float view = 0.f, head = 0.f, body = 0.f;
    if (!eyeHeights(view, head, body))
    {
        check(false, "in a local flat-screen game");
    }
    else
    {
        check(za::abs(view - body) < 0.5f, va("the view %.2f units over the feet, the body's eye height %.2f", view, body));
        check(za::abs(head - view) < 0.5f, va("the posed head %.2f units over the feet, with the view", head));
        Feet        f;
        const float gap = ownFeet(f) ? za::min(f.sole[0] - f.floor[0], f.sole[1] - f.floor[1]) : 99.f;
        check(za::abs(gap) < 0.5f, va("the lower foot on the floor (%.2f units over it)", gap));
    }
    testkit::verdict("flat_eye_test", tally.passed, tally.failed);
}

// ---- vr_flat_feet_test ----

enum class Step
{
    Off,
    WaitGame,   // seat 1 in the game
    WaitJoined, // seat 2 signed on
    Settle,     // each seat has the other's calibration
    Cases,      // each case: placed, settled, sampled, checked
    WaitLeft,   // seat 2 left
};

// A case (vrtesthall: its floor at 0, its stairs 16 high and 16 deep rising east from x 96 at y 544..640, its 22 degree
// ramp rising north from y 460 at x -240..-80): where each seat's player stands (x, y, yaw), seat 1 walking or not, both
// crouched or not, and what is checked: `strict` both seats' lower foot within flatTolerance of the floor all along (on
// a flat floor, standing), else only that no foot sinks deeper than flatTolerance (walking: a foot in the air is fine);
// `report` only printed (stairs and the ramp: the feet stand on the box's floor, not on each step and slope under them).
struct Case
{
    const char* name;
    float       x[2], y[2], yaw[2];
    bool        walk;
    bool        crouch;
    bool        strict;
    bool        report;
};
constexpr Case cases[] = {
    {"standing", {-160.f, -60.f}, {300.f, 300.f}, {0.f, 180.f}, false, false, true, false},
    {"crouched", {-160.f, -60.f}, {300.f, 300.f}, {0.f, 180.f}, false, true, true, false},
    {"walking", {-60.f, -160.f}, {300.f, 300.f}, {0.f, 0.f}, true, false, false, false},
    {"up the stairs", {-50.f, -50.f}, {592.f, 500.f}, {0.f, 0.f}, true, false, false, true},
    {"up the ramp", {-160.f, -60.f}, {300.f, 300.f}, {90.f, 90.f}, true, false, false, true},
};
constexpr int caseCount = static_cast<int>(sizeof(cases) / sizeof(cases[0]));

constexpr float flatTolerance = 0.5f; // units: the brief's "within ~0.5 u"
constexpr int   stepFrames    = 1440; // a step's give-up (20 s of game time): FAIL "timed out"
constexpr int   settleFrames = 90; // a case's settling after the placing (the crouch's ease, the copies' interpolation)
constexpr int   sampleFrames = 72; // ... then sampled this many drawn frames (a second; a walk's full stride)

// One body's gaps over a case's samples (units, the lower foot over its floor).
struct Range
{
    float lo{1e9f}, hi{-1e9f};
    int   n{0};
    int   loFoot{-1}; // (legs2) the lowest sample's foot (0 left) and whether the walk had it planted
    bool  loPlanted{false};
    float loAhead{0.f}; // ... where along the foot its lowest vertex was (a share of the ankle to the toe)
    void  add(const float g, const int foot = -1, const bool planted = false, const float ahead = 0.f)
    {
        if (g < lo)
        {
            loFoot    = foot;
            loPlanted = planted;
            loAhead   = ahead;
        }
        lo = za::min(lo, g);
        hi = za::max(hi, g);
        n++;
    }
};

// seat-shared: vr_flat_feet_test's own state machine (it reads every seat's bodies in each seat's scope)
struct FeetTest
{
    testkit::Tally tally;
    Step           step{Step::Off};
    int            frames{0};
    int            index{0};
    int            phase{0};
    Range          own[2], other[2]; // per seat: its own body, its copy of the other seat's
    Range view[2], head[2]; // deskcam: per seat, its drawn view's and its posed head's height over its box's feet
    float bodyEye[2]{};     // ... and its flat body's own eye height (units)
} test;

bool check(const bool ok, const char* what)
{
    if (test.tally.check(ok, "flat_feet_test", what))
    {
        Con_Printf("flat_feet_test: PASS %s\n", what);
    }
    return ok;
}

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
    test.phase  = 0;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] int playerOf(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n ? n->cstate.viewentity : 0;
}

// Each seat's player placed at the case's spot (setpos, then walking again: setpos turns noclip on), its keys let go.
void flatfeetPlace(const Case& c)
{
    for (int s = 0; s < 2; s++)
    {
        if (seat::plays(s) && playerOf(s) > 0)
        {
            Cbuf_AddText(va("seat %d -forward; seat %d -flatcrouch; seat %d setpos %g %g 24 0 %g 0; seat %d noclip\n",
                            s + 1,
                            s + 1,
                            s + 1,
                            static_cast<double>(c.x[s]),
                            static_cast<double>(c.y[s]),
                            static_cast<double>(c.yaw[s]),
                            s + 1));
        }
    }
}

// Each seat's view held to the case's yaw, level.
void holdViews(const Case& c)
{
    for (int s = 0; s < 2; s++)
    {
        const seat::Scope in(seat::at(s));
        cl.viewangles[YAW]   = c.yaw[s];
        cl.viewangles[PITCH] = 0.f;
    }
}

// Seat `s` (the current seat) just drawn: its own body and its copy of the other seat's as posed for that view.
void sample(const int s)
{
    Feet f;
    if (ownFeet(f))
    {
        const int               foot = f.sole[0] - f.floor[0] < f.sole[1] - f.floor[1] ? 0 : 1;
        const avatar::WalkState w    = avatar::walkState();
        test.own[s].add(gap(f), foot, w.walking && w.planted[foot], f.ahead[foot]);
    }
    if (otherFeet(playerOf(1 - s), f))
    {
        test.other[s].add(gap(f));
    }
    // deskcam: this seat's view (as just drawn) and posed head over its box's feet (the server's box: a local game)
    if (sv.active && playerOf(s) > 0 && playerOf(s) <= svs.maxclients && svs.clients[playerOf(s) - 1].edict)
    {
        const edict_t* p    = svs.clients[playerOf(s) - 1].edict;
        const float    feet = p->v.origin[2] + p->v.mins[2];
        test.view[s].add(r_refdef.vieworg[2] - feet);
        test.head[s].add(hands::current().head.z - feet);
        test.bodyEye[s] = units::eyeHeight() * units::metresToUnits();
    }
}

void judge(const Case& c)
{
    for (int s = 0; s < 2; s++)
    {
        const Range* rs[2] = {&test.own[s], &test.other[s]};
        for (int k = 0; k < 2; k++)
        {
            const Range& r     = *rs[k];
            const char*  whose = k == 0 ? "its own body" : "its copy of the other seat";
            if (r.n == 0)
            {
                check(c.report, va("%s: seat %d sampled %s (none posed)", c.name, s + 1, whose));
                continue;
            }
            const char* line = va(
                "%s: seat %d, %s: the lower foot over the floor %.2f .. %.2f units (%d frames; the lowest "
                "the %s foot%s, %.2f of the way to its toes)",
                c.name,
                s + 1,
                whose,
                static_cast<double>(r.lo),
                static_cast<double>(r.hi),
                r.n,
                r.loFoot == 0   ? "left"
                : r.loFoot == 1 ? "right"
                                : "?",
                r.loPlanted ? ", planted" : "",
                static_cast<double>(r.loAhead));
            if (c.report)
            {
                Con_Printf("flat_feet_test: INFO %s\n", line);
            }
            else if (c.strict)
            {
                check(r.lo >= -flatTolerance && r.hi <= flatTolerance, line);
            }
            else
            {
                check(r.lo >= -flatTolerance, line);
            }
        }
        // deskcam: standing still on the flat floor, the seat sees from its body's own eye
        // height and its posed head is there (no floor raised, the legs full length: the feet checks above).
        if (c.strict && !c.crouch)
        {
            const Range& v = test.view[s];
            const Range& h = test.head[s];
            const float  e = test.bodyEye[s];
            check(v.n > 0 && h.n > 0 && za::max(za::abs(v.lo - e), za::abs(v.hi - e)) < flatTolerance &&
                      za::max(za::abs(h.lo - e), za::abs(h.hi - e)) < flatTolerance,
                  va("%s: seat %d's eyes at its body's eye height %.2f units over its feet (view %.2f .. %.2f, head "
                     "%.2f .. %.2f)",
                     c.name,
                     s + 1,
                     static_cast<double>(e),
                     static_cast<double>(v.lo),
                     static_cast<double>(v.hi),
                     static_cast<double>(h.lo),
                     static_cast<double>(h.hi)));
        }
    }
}

void finish()
{
    for (int s = 0; s < 2; s++)
    {
        Cbuf_AddText(va("seat %d -forward; seat %d -flatcrouch\n", s + 1, s + 1));
    }
    if (seat::plays(1))
    {
        seat::leaveSeat(1);
    }
    IN_MockPad(0, false);
    go(Step::WaitLeft);
}

void testFrameOn()
{
    FeetTest& t = test;
    t.frames++;
    if (t.frames > stepFrames && t.step != Step::WaitLeft)
    {
        check(false,
              va("timed out (step %d, case %d, phase %d; samples own %d %d, other %d %d)",
                 static_cast<int>(t.step),
                 t.index,
                 t.phase,
                 t.own[0].n,
                 t.own[1].n,
                 t.other[0].n,
                 t.other[1].n));
        finish();
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!(sv.active && svs.maxclients >= 2 && signedOn(0) && !cls.demoplayback))
            {
                return;
            }
            // (seat 1 off the map's one start first: seat 2 spawning onto it there was telefragged)
            if (t.phase == 0)
            {
                flatfeetPlace(cases[0]);
                t.phase  = 1;
                t.frames = 0;
                return;
            }
            if (t.frames < settleFrames)
            {
                return;
            }
            IN_MockPad(0, true);
            check(seat::joinPad(0) == 1, "seat 2 joins by a pad");
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
            if (signedOn(1))
            {
                go(Step::Settle);
            }
            return;
        case Step::Settle:
        {
            bool ready = true;
            for (int s = 0; s < 2 && ready; s++)
            {
                const int         other = playerOf(1 - s);
                const seat::Scope in(seat::at(s));
                ready = mpavatar::calibrationOf(other) != nullptr;
            }
            if (!ready)
            {
                return;
            }
            t.index = 0;
            go(Step::Cases);
            return;
        }
        case Step::Cases:
        {
            const Case& c = cases[t.index];
            switch (t.phase)
            {
                case 0:
                    flatfeetPlace(c);
                    holdViews(c);
                    if (c.crouch)
                    {
                        Cbuf_AddText("seat 1 +flatcrouch; seat 2 +flatcrouch\n");
                    }
                    t.own[0] = t.own[1] = t.other[0] = t.other[1] = Range{};
                    t.view[0] = t.view[1] = t.head[0] = t.head[1] = Range{};
                    t.phase                                       = 1;
                    t.frames                                      = 0;
                    return;
                case 1: // settling (counted frames: the crouch's ease and the copies' interpolation)
                    holdViews(c);
                    if (t.frames < settleFrames)
                    {
                        return;
                    }
                    if (c.walk)
                    {
                        Cbuf_AddText("seat 1 +forward\n");
                    }
                    t.phase  = 2;
                    t.frames = 0;
                    return;
                case 2: // sampling each drawn frame of both seats (VR_FlatFeetSeatDrawn)
                    holdViews(c);
                    if (t.own[0].n < sampleFrames || t.own[1].n < sampleFrames)
                    {
                        return;
                    }
                    judge(c);
                    if (c.strict)
                    {
                        Cbuf_AddText("screenshot\n"); // (standing and crouched: both tiles, each seat facing the other)
                    }
                    t.index++;
                    if (t.index >= caseCount)
                    {
                        finish();
                    }
                    else
                    {
                        go(Step::Cases);
                    }
                    return;
            }
            return;
        }
        case Step::WaitLeft:
            if (seat::inPlay() > 1 && t.frames < stepFrames)
            {
                return;
            }
            check(seat::inPlay() == 1, "seat 2 left: one seat plays");
            t.step = Step::Off;
            t.tally.verdict("flat_feet_test");
            return;
    }
}

// vr_flat_feet_test (Misc/quakevr/flat_feet_test.sh): run right before "map vrtesthall" in a coop game (maxplayers 2 or
// more, -flatscreenmode): seat 2 joins by a mock pad; each case places both seats' players, settles, then samples every
// drawn frame each seat's own body and its copy of the other seat's. Verdict "flat_feet_test: N passed, M failed".
void flatfeetTest_f()
{
    test = FeetTest{};
    go(Step::WaitGame);
    Con_Printf("flat_feet_test: started\n");
}

} // namespace

void seatDrawn(const int s)
{
    if (test.step == Step::Cases && test.phase == 2 && s >= 0 && s < 2)
    {
        sample(s);
    }
}

void testFrame()
{
    if (test.step != Step::Off)
    {
        testFrameOn();
    }
}

void init()
{
    Cmd_AddCommand("vr_feet_floor", feetFloor_f);
    Cmd_AddCommand("vr_flat_feet_test", flatfeetTest_f);
    Cmd_AddCommand("vr_flat_eye_test", eyeTest_f); // (deskcam)
}

} // namespace qvr::flatfeet

extern "C" void VR_FlatFeetSeatDrawn(int seat)
{
    qvr::flatfeet::seatDrawn(seat);
}
