// vr_lookout_test.cpp -- vr_lookout_test (lookout, his flat note 2026-12-03: "a small wooden protrusion ... on top of
// the lookout that popped out a little bit from the side so that they can attach a rope to it with a tool gun and make
// it also an option for the player to climb the lookout tower using a rope"). Flat-screen play (-flatscreenmode), map
// vrstart (Misc/quakevr/maps/vrstart_gen.py build_tower: the rope beam out of the deck's west side, its underside 303,
// the deck's top 316, a gap in the west railing at it). A toolgun rope placed on the ground under the beam's end (the
// spawn tool's own place: climbrope::ghostPlaced, toolgunPlaced, the Rope Settings as set) hangs from the beam (its top
// at the underside) down to the ground; walked into, it is taken (vr_flat_rope), climbed looking up to its top, and a
// jump off it (looking up, jump held) mantles onto the deck (the flat mantle after a jump off a rope: vr_climb.cpp
// ropeJump). Prints "lookoutrope: N passed, M failed".
// lookout2 (his words 2026-12-04: "a wooden doorway frame on top of the tower where the hole for the rope-climbing entry
// currently is, and put the horizontal pole that goes outwards ... on top of the door frame, so that the player can
// climb the rope all the way up and easily jump on top of the tower without needing to mantle"): the beam on the
// doorway's lintel (its underside 404); the rope Length 352 (the default 256 hangs short of it); climbed to its top the
// feet are over the deck, and a jump off it looking ahead (forward held) lands on the deck through the doorway, no
// mantle. `vr_lookout_test vr <play>` (a headset, the mock: Misc/quakevr/climb/rope_plays.py's lookout_climb.txt): the
// mock hands climb it hand over hand until the feet are vrOverDeck over the deck, then a jump looking east (the view's
// way: vr_rope_jump_push) lands on the deck, no hold taken.

#include "vr_lookout_test.hpp"
#include "q_defs.h"
#include "q_types.h"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_climbrope.hpp"
#include "vr_flatplay.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_hands.hpp"
#include "cvars/vr_cvars_rope.hpp"
#include <glm/vec3.hpp>
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "world.h"

namespace qvr::lookouttest
{

namespace
{

constexpr const char* tag = "lookoutrope";
constexpr float ropeX = 1055.f; // under the beam's very end (it stands out of the deck's side, x 1072, to 1052): he hangs past it
constexpr float ropeY     = -770.f;
constexpr float beamUnder = 404.f; // the beam's underside (lookout2: on the doorway's lintel, flush with its underside)
constexpr float deckTop   = 316.f;
constexpr float deckWest  = 1072.f;  // the deck's west side
constexpr float ropeLength = 352.f;  // the Rope Settings' Length the test sets (the default 256 is short of the ground)
constexpr double stepMost  = 8.0;    // seconds a step may take (a safety net: a FAIL "timed out")
constexpr double vrClimbMost = 40.0; // (VR) seconds the hand-over-hand climb may take
constexpr float  vrOverDeck  = 12.f; // (VR) the feet this far over the deck: he jumps

enum class Step : za::U8
{
    Idle,
    Settle,  // placed west of the rope facing it, on the ground
    Walk,    // forward into it: taken
    Climb,   // looking up, forward: up it until he rises no more
    Jump,    // jump off it looking ahead: onto the deck
    VrClimb, // (VR) the mock hands' play: hand over hand up it until the feet are over the deck
    VrJump,  // (VR) a jump off it looking ahead (east): onto the deck
};

struct State
{
    Step           step{Step::Idle};
    int            frames{0};
    double         stepAt{0.0};
    testkit::Tally tally;
    int            ropes0{0};   // the flat rope climbs when the walk began
    int            mantles0{0}; // the flat mantles when the jump began
    float          topFeet{-1e9f};
    int            still{0}; // climbing frames since the feet last rose
    float          pitch{0.f};
    float          lengthWas{-1.f}; // vr_rope_spawn_length before the test (put back at its end)
    bool           vr{false};       // `vr_lookout_test vr <play>`: a headset (the mock hands' play)
    bool           taken{false};    // (VR) a hand took the rope
    char           play[256]{};     // (VR) the mock play (Misc/quakevr/climb/rope_plays.py lookout_climb.txt)
};

State st; // seat-shared: a debug test of the host's player, one run at a time

void enter(Step s)
{
    st.step   = s;
    st.frames = 0;
    st.stepAt = cl.time;
}

void check(bool ok, const char* what)
{
    st.tally.check(ok, tag, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", tag, what);
    }
}

void finish()
{
    Cbuf_InsertText(st.vr ? "vr_mock_play\n-grabmain\n-graboff\n-jump\n" : "-forward\n-jump\n");
    if (st.lengthWas >= 0.f)
    {
        Cvar_SetValueQuick(&vr_rope_spawn_length, st.lengthWas);
    }
    st.tally.verdict(tag);
    st.step = Step::Idle;
}

// The floor's height under (x, y), from `from` down.
[[nodiscard]] float floorAt(edict_t* pl, float x, float y, float from)
{
    vec3_t        a{x, y, from}, b{x, y, from - 400.f};
    const trace_t tr = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, pl);
    return tr.endpos[2];
}

void start_f()
{
    const bool vr = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "vr");
    if (flatplay::active() == vr || !sv.active || q_strcasecmp(sv.name, "vrstart"))
    {
        Con_Printf(
            "%s: FAIL usage: map vrstart in a game you host; flat-screen play (-flatscreenmode): vr_lookout_test; "
            "a headset (the mock): vr_lookout_test vr <play>\n",
            tag);
        return;
    }
    progs::ServerVm vm;
    edict_t*        pl = progs::localPlayer();
    if (!pl)
    {
        return;
    }
    st    = State{};
    st.vr = vr;
    if (vr)
    {
        q_strlcpy(st.play, Cmd_Argv(2), sizeof(st.play));
    }
    // The toolgun's rope placed on the ground under the beam's end: hung from the beam, down to the ground. (lookout2:
    // the beam on the doorway's lintel, 404 up: the default Length 256 hangs short of it, in the air; 352 reaches.)
    const float     ground = floorAt(pl, ropeX, ropeY, deckTop - 20.f);
    const glm::vec3 at{ropeX, ropeY, ground};
    st.lengthWas = vr_rope_spawn_length.value;
    Cvar_SetValueQuick(&vr_rope_spawn_length, 256.f);
    const climbrope::GhostShape g0 = climbrope::ghostPlaced("vr_rope", at, 180.f);
    Con_Printf("%s: the default Length 256: its top at %.1f; the beam's underside %.0f over the ground at %.1f: %.0f\n",
               tag,
               g0.top.z,
               beamUnder,
               ground,
               beamUnder - 1.f - ground);
    Cvar_SetValueQuick(&vr_rope_spawn_length, ropeLength);
    const climbrope::GhostShape g = climbrope::ghostPlaced("vr_rope", at, 180.f);
    check(za::abs(g.top.z - (beamUnder - 1.f)) <= 2.f,
          va("the rope hangs from the beam: its top at %.1f (the beam's underside %.0f), the ground at %.1f",
             g.top.z,
             beamUnder,
             ground));
    check(g.end.z <= ground + 4.f, va("it reaches the ground: its end at %.1f, %.0f long", g.end.z, g.length));
    edict_t* e = box3d::spawnClass("vr_rope", at, glm::vec3{0.f});
    if (!e)
    {
        check(false, "the rope not made");
        finish();
        return;
    }
    climbrope::toolgunPlaced(e, at, 180.f);
    // West of it, facing it (east): on the ground. (VR: half a metre from it, where the play's hands meet it.)
    const float px  = vr ? ropeX - 0.5f * units::metresToUnits() : ropeX - 40.f;
    const float pz  = floorAt(pl, px, ropeY, beamUnder - 4.f) - pl->v.mins[2] + 1.f;
    pl->v.origin[0] = pl->v.oldorigin[0] = px;
    pl->v.origin[1] = pl->v.oldorigin[1] = ropeY;
    pl->v.origin[2] = pl->v.oldorigin[2] = pz;
    pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
    SV_LinkEdict(pl, false);
    if (vr)
    {
        hands::setServerYaw(0.f); // (the play space turned east, as a teleporter's angle turns it)
    }
    enter(Step::Settle);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_lookout_test", start_f);
}

void frame()
{
    if (st.step == Step::Idle)
    {
        return;
    }
    progs::ServerVm vm;
    edict_t*        pl = progs::localPlayer();
    if (!pl || !sv.active)
    {
        return;
    }
    if (!st.vr)
    {
        cl.viewangles[PITCH] = st.pitch; // (VR: the headset's; its yaw the play space's, turned east at the start)
        cl.viewangles[YAW]   = 0.f;
    }
    st.frames++;
    bool        on = false, mantling = false;
    const int   ropes   = climb::flatRopes(pl, on);
    const int   mantles = climb::flatMantles(pl, mantling);
    const int   hands   = climb::ropeHands(pl);
    const bool  ground  = (static_cast<int>(pl->v.flags) & FL_ONGROUND) != 0;
    const float feet    = pl->v.origin[2] + pl->v.mins[2];
    on                  = st.vr ? hands > 0 : on;
    if (cl.time - st.stepAt > (st.step == Step::VrClimb ? vrClimbMost : stepMost))
    {
        check(false,
              va("timed out (step %d, on the rope %d, feet at %.1f, at %.1f %.1f)",
                 static_cast<int>(st.step),
                 on ? 1 : 0,
                 feet,
                 pl->v.origin[0],
                 pl->v.origin[1]));
        finish();
        return;
    }
    switch (st.step)
    {
        case Step::Idle:
            break;
        case Step::Settle:
            st.frames = ground ? st.frames : 0;
            if (st.frames >= 36 && st.vr)
            {
                st.topFeet = feet;
                Cbuf_InsertText(va("vr_mock_play \"%s\"\n", st.play)); // (the play's own commands: run with no wait)
                enter(Step::VrClimb);
            }
            else if (st.frames >= 36)
            {
                st.ropes0 = ropes;
                Cbuf_InsertText("+forward\n");
                enter(Step::Walk);
            }
            break;
        case Step::VrClimb:
            if (on && !st.taken)
            {
                st.taken = true;
                check(true, va("a hand took the rope (feet at %.1f)", feet));
            }
            else if (st.taken && !on)
            {
                check(false, va("let go of the rope climbing it (feet at %.1f, the highest %.1f)", feet, st.topFeet));
                finish();
                break;
            }
            st.topFeet = za::max(st.topFeet, feet);
            if (on && feet >= deckTop + vrOverDeck)
            {
                check(true, va("climbed hand over hand: the feet at %.1f, over the deck (%.0f)", feet, deckTop));
                Cbuf_InsertText("vr_mock_play\n+jump\n");
                enter(Step::VrJump);
            }
            break;
        case Step::VrJump:
            if (st.frames == 2)
            {
                Cbuf_InsertText("-jump\n-grabmain\n-graboff\n");
            }
            if (!on && climb::climbing(pl))
            {
                check(false,
                      va("jumped off it: took a hold or mantled (feet at %.1f, at %.1f %.1f)",
                         feet,
                         pl->v.origin[0],
                         pl->v.origin[1]));
                finish();
            }
            else if (!on && ground && za::abs(feet - deckTop) <= 2.f && pl->v.origin[0] + pl->v.mins[0] > deckWest)
            {
                check(true,
                      va("jumped off it looking ahead: through the doorway onto the deck, no hold or mantle: feet at "
                         "%.1f, at %.1f %.1f",
                         feet,
                         pl->v.origin[0],
                         pl->v.origin[1]));
                finish();
            }
            else if (!on && ground && st.frames > 10)
            {
                check(false,
                      va("jumped off it: landed at %.1f (%.1f %.1f), not on the deck", feet, pl->v.origin[0], pl->v.origin[1]));
                finish();
            }
            break;
        case Step::Walk:
            if (ropes > st.ropes0 && on)
            {
                check(true, va("walked into, the rope taken (feet at %.1f)", feet));
                st.pitch   = -60.f; // (looking up: forward climbs)
                st.topFeet = feet;
                enter(Step::Climb);
            }
            break;
        case Step::Climb:
            if (!on)
            {
                check(false, va("let go of the rope climbing it (feet at %.1f)", feet));
                finish();
                break;
            }
            st.still   = feet > st.topFeet + 0.5f ? 0 : st.still + 1;
            st.topFeet = za::max(st.topFeet, feet);
            if (st.still >= 36)
            {
                check(st.topFeet > deckTop + 4.f,
                      va("climbed up it: at its top the feet at %.1f, over the deck (%.0f)", st.topFeet, deckTop));
                st.mantles0 = mantles;
                st.pitch    = 0.f; // (lookout2: looking ahead, forward held: a jump through the doorway onto the deck)
                Cbuf_InsertText("+jump\n");
                enter(Step::Jump);
            }
            break;
        case Step::Jump:
            // (lookout2: the feet over the deck at the rope's top, a jump off it looking ahead with forward held lands
            // on the deck through the doorway: no mantle.)
            if (mantles > st.mantles0 || mantling)
            {
                check(false,
                      va("jumped off it: a mantle (feet at %.1f, at %.1f %.1f)", feet, pl->v.origin[0], pl->v.origin[1]));
                finish();
            }
            else if (!on && ground && za::abs(feet - deckTop) <= 2.f && pl->v.origin[0] + pl->v.mins[0] > deckWest)
            {
                check(true,
                      va("jumped off its top looking ahead: through the doorway onto the deck, no mantle: feet at %.1f, "
                         "at %.1f %.1f",
                         feet,
                         pl->v.origin[0],
                         pl->v.origin[1]));
                finish();
            }
            else if (!on && ground && st.frames > 10)
            {
                check(false,
                      va("jumped off it: landed at %.1f (%.1f %.1f), not on the deck", feet, pl->v.origin[0], pl->v.origin[1]));
                finish();
            }
            break;
    }
}

} // namespace qvr::lookouttest
