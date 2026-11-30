// vr_seatmixed_test.cpp -- mixedseats (docs/vr-port/SPLITSCREEN.md, "Mixed VR + flat seats"), phase 1: vr_seat_mixed_test,
// run in the mock headset (no -flatscreenmode) hosting a local coop game (maxplayers 2 or more):
//   - the opt-in off: no desk seat, the desktop's devices seat 1's (as ever);
//   - vr_coop_flatseat 1: seat 2 joins as the desk seat, in a server slot of its own, viewing its own player;
//   - each seat's mode: seat 1 plays in the headset (vrActive, no flat play), seat 2 flat (flat play, its hands posed
//     from its own view at its own player), the headset up for both;
//   - (phase 2) the window shows seat 2's own view (window::View::Desk), both seats' views drawn every frame, seat 2's
//     filling the window from its own player, counted as drawn, with flat play's near plane (the window's float depth);
//     two screenshots of the window (as it joins, and after its walk: its visor booted);
//   - the routing: a desktop key (an SDL key event) presses seat 2's key and bind, not seat 1's; seat 2 walks by it, seat 1
//     stays; the mouse turns seat 2, not seat 1; a spare controller drives seat 2;
//   - vr_coop_flatseat 0: seat 2 leaves, the desktop's key seat 1's again.
// Verdict "seat_mixed_test: N passed, M failed".
#include "vid.h"
#include "vr_seat.hpp"

#include "vr_cvars.hpp"
#include "vr_api.h"
#include <glm/glm.hpp>
#include "q_stdinc.h"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "glquake.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_scancode.h"
#include "vr_backend.hpp"
#include "vr_api_render.h"
#include "vr_flatplay.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_testkit.hpp"
#include "vr_window.hpp"

#include "Zancle/Math/Abs.hpp"

#include <SDL.h>

namespace qvr::seat
{

namespace
{

constexpr const char* testName = "seat_mixed_test";
constexpr int giveUpFrames = 1440; // a step's give-up (20 s of game time): a FAIL "timed out"
constexpr int walkFrames = 72;     // seat 2 holds W this long (1 s)
constexpr int testKey = 'w';
constexpr int testPad = 0;
constexpr int viewFrames = 12; // the view step's frames (each draws both views)

enum class Step
{
    Off,
    WaitGame,  // the local game in play, seat 1 signed on
    WaitJoin,  // vr_coop_flatseat 1: seat 2 in, signed on, viewing its player
    View,      // (phase 2) the window shows seat 2's view, both seats drawn
    Walk,      // W held on the desktop: seat 2 walks
    Mouse,     // the mouse moved: seat 2 turns
    WaitLeave, // vr_coop_flatseat 0: seat 2 out
    KeyBack,   // the desktop's key seat 1's again
};

// seat-shared: vr_seat_mixed_test's own state machine
struct MixedTest
{
    testkit::Tally tally;
    Step step = Step::Off;
    int frames = 0;
    vec3_t start0{}, start1{};
    float yaw0 = 0.f, yaw1 = 0.f;
    int drawn0 = 0, drawn1 = 0; // the seats' drawn frames as the view step began
} mixedTest;

bool check(const bool ok, const char* what)
{
    if(mixedTest.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    return ok;
}

void go(const Step s)
{
    mixedTest.step = s;
    mixedTest.frames = 0;
}

void pushKey(const bool down)
{
    SDL_Event e{};
    e.type = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.keysym.scancode = SDL_SCANCODE_W;
    e.key.keysym.sym = SDLK_w;
    SDL_PushEvent(&e);
}

void finish()
{
    pushKey(false);
    IN_MockPad(testPad, false);
    Cvar_SetQuick(&vr_coop_flatseat, "0");
    mixedTest.step = Step::Off;
    mixedTest.tally.verdict(testName);
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] edict_t* playerOf(const int s)
{
    const int slot = serverSlot(s);
    return slot >= 0 && slot < svs.maxclients && svs.clients[slot].active ? svs.clients[slot].edict : nullptr;
}

[[nodiscard]] float flatDistance(const vec3_t a, const vec3_t b)
{
    return glm::distance(glm::vec2{a[0], a[1]}, glm::vec2{b[0], b[1]});
}

[[nodiscard]] float seatYaw(const int s)
{
    const Scope in(at(s));
    return cl.viewangles[YAW];
}

[[nodiscard]] float turned(const float a, const float b)
{
    return za::abs(geom::yawDelta(a, b));
}

// Each seat's mode, asked in its own scope.
void checkModes()
{
    {
        const Scope in(at(0));
        check(vrActive() && VR_IsActive() && !flatplay::active() && headsetUp(),
            "seat 1 plays in the headset (vrActive, no flat play)");
    }
    {
        const Scope in(at(1));
        check(!vrActive() && !VR_IsActive() && flatplay::active() && headsetUp() && VR_HeadsetUp(),
            "seat 2 plays flat (no vrActive, flat play on) while the headset runs");
        // its hands posed from its own view at its own player (flatplay's, not the headset's tracking)
        const hands::State& h = hands::current();
        const entity_t& me = cl_entities[cl.viewentity];
        const float d = glm::distance(h.pos[HAND_MAIN], glm::vec3{me.origin[0], me.origin[1], me.origin[2]});
        check(h.valid && d < 64.f, va("seat 2's hands posed at its own player (main hand %.1f units from it)", d));
    }
    check(vrActive() && !currentIsDesk(), "outside a seat scope: seat 1 current, in the headset");
}

void testFrame()
{
    MixedTest& t = mixedTest;
    if(++t.frames > giveUpFrames)
    {
        check(false, va("timed out (step %d)", static_cast<int>(t.step)));
        finish();
        return;
    }
    switch(t.step)
    {
    case Step::Off:
        return;
    case Step::WaitGame:
        if(!sv.active || !signedOn(0) || t.frames < 36)
        {
            return;
        }
        if(!check(headsetUp(), "a headset session is up (the mock headset: run without -flatscreenmode)") ||
            !check(svs.maxclients > 1, va("a local multiplayer game (maxplayers %d)", svs.maxclients)))
        {
            finish();
            return;
        }
        check(deskJoined() < 0 && CL_SeatDesk() == 0 && inPlay() == 1,
            "the opt-in off: no desk seat, the desktop's devices seat 1's");
        Cvar_SetQuick(&vr_coop_flatseat, "1");
        go(Step::WaitJoin);
        return;
    case Step::WaitJoin:
    {
        const clientseat_t* n1 = CL_SeatNetIfMade(1);
        if(deskJoined() != 1 || !signedOn(1) || !n1 || n1->cstate.viewentity <= 0 || !playerOf(1) || t.frames < 36)
        {
            return;
        }
        const int slot = serverSlot(1);
        check(slot > 0 && serverSlot(0) == 0, va("seat 2 joined as the desk seat in a slot of its own (%d)", slot));
        check(n1->cstate.viewentity == slot + 1, va("seat 2's client views its own player (entity %d)", n1->cstate.viewentity));
        check(CL_SeatDesk() == 1 && padOf(1) < 0, "the desktop's devices drive seat 2 (no pad of its own)");
        checkModes();
        t.drawn0 = V_SeatViewOf(0)->drawnframes;
        t.drawn1 = V_SeatViewOf(1)->drawnframes;
        go(Step::View);
        return;
    }
    case Step::View:
    {
        // phase 2: the window shows seat 2's own view, drawn every frame after the eyes; seat 1's still drawn (the eyes)
        if(t.frames < viewFrames)
        {
            return;
        }
        const seatview_t* v1 = V_SeatViewOf(1);
        const int drew1 = v1->drawnframes - t.drawn1, drew0 = V_SeatViewOf(0)->drawnframes - t.drawn0;
        check(window::view() == window::View::Desk, "the window shows the desk seat's view (not the mirror)");
        check(SCR_ViewsDrawn() == 2 && SCR_SeatsDrawn() == 1, va("two views drawn, no tiles (views %d, tiles %d)", SCR_ViewsDrawn(), SCR_SeatsDrawn()));
        check(drew1 >= viewFrames - 1 && drew0 >= viewFrames - 1,
            va("both seats' views drawn every frame (seat 2 %d, seat 1 %d of %d)", drew1, drew0, viewFrames));
        vrect_t win;
        SCR_SeatWindow(&win);
        check(v1->drawnrect.width == win.width && v1->drawnrect.height == win.height,
            va("seat 2's view fills the window (%dx%d of %dx%d)", v1->drawnrect.width, v1->drawnrect.height, win.width, win.height));
        {
            const Scope in(at(1));
            check(CL_SeatDrawn() != 0, "seat 2 counts as drawn (its world relinked, its effects fed)");
            check(VR_FlatNearPlane() > 0.f, va("seat 2's view has flat play's near plane (the window's float depth: %.2f)", VR_FlatNearPlane()));
            const entity_t& me = cl_entities[cl.viewentity];
            const float d = glm::distance(glm::vec3{v1->drawnorg[0], v1->drawnorg[1], v1->drawnorg[2]},
                glm::vec3{me.origin[0], me.origin[1], me.origin[2]});
            check(d < 64.f, va("seat 2's view is from its own player (%.1f units from it)", d));
            Key_SetBinding(testKey, "+forward"); // (seat 2's own copy of the keyboard's binds)
        }
        Cbuf_AddText("screenshot\n"); // (the run's -Out: the window as seat 2 sees it)
        VectorCopy(playerOf(0)->v.origin, t.start0);
        VectorCopy(playerOf(1)->v.origin, t.start1);
        pushKey(true);
        go(Step::Walk);
        return;
    }
    case Step::Walk:
        if(t.frames == 2)
        {
            check(Key_SeatOf(1)->down[testKey] && !Key_SeatOf(0)->down[testKey],
                "a desktop key is seat 2's (held there, not in seat 1)");
            check((CL_SeatInputOf(1)->forward.state & 1) && !(CL_SeatInputOf(0)->forward.state & 1),
                "its bind ran as seat 2 (+forward held by seat 2, not seat 1)");
        }
        if(t.frames < walkFrames)
        {
            return;
        }
        {
            const float d1 = flatDistance(playerOf(1)->v.origin, t.start1);
            const float d0 = flatDistance(playerOf(0)->v.origin, t.start0);
            check(d1 > 16.f, va("seat 2 walked by the desktop's key (%.1f units)", d1));
            check(d0 < 4.f, va("seat 1 stayed (%.1f units)", d0));
        }
        pushKey(false);
        t.yaw0 = seatYaw(0);
        t.yaw1 = seatYaw(1);
        IN_MockMouseMotion(300, 0);
        check(Key_SeatOf(1)->mouse_dx == 300 && Key_SeatOf(0)->mouse_dx == 0,
            va("the mouse's motion is seat 2's (seat 2 %d, seat 1 %d)", Key_SeatOf(1)->mouse_dx, Key_SeatOf(0)->mouse_dx));
        go(Step::Mouse);
        return;
    case Step::Mouse:
        if(t.frames < 3)
        {
            return;
        }
        {
            const float d1 = turned(seatYaw(1), t.yaw1);
            const float d0 = turned(seatYaw(0), t.yaw0);
            float fov1 = 0.f;
            {
                const Scope in(at(1));
                fov1 = r_refdef.basefov;
            }
            check(d1 > 1.f, va("the mouse turned seat 2 (%.1f degrees; its view's base fov %.1f)", d1, fov1));
            check(d0 < 0.5f, va("the mouse left seat 1 alone (%.2f degrees)", d0));
            check(!Key_SeatOf(1)->down[testKey], "the desktop key let go in seat 2");
        }
        Cbuf_AddText("screenshot\n"); // (later: its visor booted, after its walk and turn)
        IN_MockPad(testPad, true);
        check(IN_PadSeat(testPad) == 1, va("a spare controller drives seat 2 (pad 1 drives seat %d)", IN_PadSeat(testPad) + 1));
        IN_MockPad(testPad, false);
        Cvar_SetQuick(&vr_coop_flatseat, "0");
        go(Step::WaitLeave);
        return;
    case Step::WaitLeave:
        if(deskJoined() >= 0 || plays(1) || serverSlot(1) >= 0) // (the server lets its slot go as it reads the disconnect)
        {
            return;
        }
        check(CL_SeatDesk() == 0 && inPlay() == 1, va("vr_coop_flatseat 0: seat 2 left, its slot freed (desk %d, %d in play)", CL_SeatDesk(), inPlay()));
        check(vrActive() && flatplay::active() == false, "seat 1 still in the headset");
        pushKey(true);
        go(Step::KeyBack);
        return;
    case Step::KeyBack:
        if(t.frames < 2)
        {
            return;
        }
        check(Key_SeatOf(0)->down[testKey] && !Key_SeatOf(1)->down[testKey], "the desktop's key is seat 1's again");
        finish();
        return;
    }
}

// vr_seat_mixed_test: in the mock headset, before or in a local coop game (maxplayers 2 or more).
void mixedTest_f()
{
    mixedTest = MixedTest{};
    Cvar_SetQuick(&vr_coop_flatseat, "0");
    Con_Printf("%s: start\n", testName);
    go(Step::WaitGame);
}

} // namespace

void mixedTestFrame()
{
    if(mixedTest.step != Step::Off)
    {
        testFrame();
    }
}

void registerMixedCommands()
{
    Cmd_AddCommand("vr_seat_mixed_test", mixedTest_f);
}

} // namespace qvr::seat
