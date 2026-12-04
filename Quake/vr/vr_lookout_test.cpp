// vr_lookout_test.cpp -- vr_lookout_test (lookout, his flat note 2026-12-03: "a small wooden protrusion ... on top of
// the lookout that popped out a little bit from the side so that they can attach a rope to it with a tool gun and make
// it also an option for the player to climb the lookout tower using a rope"). Flat-screen play (-flatscreenmode), map
// vrstart (Misc/quakevr/maps/vrstart_gen.py build_tower: the rope beam out of the deck's west side, its underside 303,
// the deck's top 316, a gap in the west railing at it). A toolgun rope placed on the ground under the beam's end (the
// spawn tool's own place: climbrope::ghostPlaced, toolgunPlaced, the Rope Settings as set) hangs from the beam (its top
// at the underside) down to the ground; walked into, it is taken (vr_flat_rope), climbed looking up to its top, and a
// jump off it (looking up, jump held) mantles onto the deck (the flat mantle after a jump off a rope: vr_climb.cpp
// ropeJump). Prints "lookoutrope: N passed, M failed".

#include "vr_lookout_test.hpp"
#include "q_defs.h"
#include "q_types.h"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_climbrope.hpp"
#include "vr_flatplay.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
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
constexpr float  ropeY     = -770.f;
constexpr float  beamUnder = 303.f; // the beam's underside
constexpr float  deckTop   = 316.f;
constexpr double stepMost  = 8.0; // seconds a step may take (a safety net: a FAIL "timed out")

enum class Step : za::U8
{
    Idle,
    Settle, // placed west of the rope facing it, on the ground
    Walk,   // forward into it: taken
    Climb,  // looking up, forward: up it until he rises no more
    Jump,   // jump off it looking up: onto the deck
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
    Cbuf_InsertText("-forward\n-jump\n");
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
    if (!flatplay::active() || !sv.active || q_strcasecmp(sv.name, "vrstart"))
    {
        Con_Printf("%s: FAIL usage: flat-screen play (-flatscreenmode) in a game you host, map vrstart\n", tag);
        return;
    }
    progs::ServerVm vm;
    edict_t*        pl = progs::localPlayer();
    if (!pl)
    {
        return;
    }
    st = State{};
    // The toolgun's rope placed on the ground under the beam's end: hung from the beam, down to the ground.
    const float                 ground = floorAt(pl, ropeX, ropeY, beamUnder - 4.f);
    const glm::vec3             at{ropeX, ropeY, ground};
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
    // West of it, facing it (east): on the ground.
    const float px  = ropeX - 40.f;
    const float pz  = floorAt(pl, px, ropeY, beamUnder - 4.f) - pl->v.mins[2] + 1.f;
    pl->v.origin[0] = pl->v.oldorigin[0] = px;
    pl->v.origin[1] = pl->v.oldorigin[1] = ropeY;
    pl->v.origin[2] = pl->v.oldorigin[2] = pz;
    pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
    SV_LinkEdict(pl, false);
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
    cl.viewangles[PITCH] = st.pitch;
    cl.viewangles[YAW]   = 0.f;
    st.frames++;
    bool        on = false, mantling = false;
    const int   ropes   = climb::flatRopes(pl, on);
    const int   mantles = climb::flatMantles(pl, mantling);
    const bool  ground  = (static_cast<int>(pl->v.flags) & FL_ONGROUND) != 0;
    const float feet    = pl->v.origin[2] + pl->v.mins[2];
    if (cl.time - st.stepAt > stepMost)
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
            if (st.frames >= 36)
            {
                st.ropes0 = ropes;
                Cbuf_InsertText("+forward\n");
                enter(Step::Walk);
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
                check(st.topFeet >= beamUnder - 110.f, va("climbed up it: the feet at %.1f at its top", st.topFeet));
                st.mantles0 = mantles;
                st.pitch    = -35.f; // (looking up, past vr_flat_mantle_look)
                Cbuf_InsertText("+jump\n");
                enter(Step::Jump);
            }
            break;
        case Step::Jump:
            // (The mantle takes the beam's top, 3 under the deck's, or the deck's lip; forward still held walks on
            // onto the deck through the railing's gap.)
            if (mantles > st.mantles0 && ground && !mantling && !on && feet < beamUnder - 4.f)
            {
                check(false, va("mantled, then fell: feet at %.1f (%.1f %.1f)", feet, pl->v.origin[0], pl->v.origin[1]));
                finish();
            }
            else if (mantles > st.mantles0 && ground && !mantling && !on && za::abs(feet - deckTop) <= 2.f &&
                     pl->v.origin[0] > 1090.f)
            {
                check(true,
                      va("jumped off its top looking up: mantled, walked onto the deck: feet at %.1f, at %.1f %.1f",
                         feet,
                         pl->v.origin[0],
                         pl->v.origin[1]));
                finish();
            }
            else if (!on && ground && mantles == st.mantles0 && st.frames > 10)
            {
                check(false,
                      va("jumped off it, no mantle: landed at %.1f (%.1f %.1f)", feet, pl->v.origin[0], pl->v.origin[1]));
                finish();
            }
            break;
    }
}

} // namespace qvr::lookouttest
