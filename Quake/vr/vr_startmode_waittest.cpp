// vr_startmode_waittest.cpp -- vr_startmode_wait_test found|cancel (Astra's review of next, follow-up 4;
// Misc/quakevr/startmode_wait_test.sh): the input the window gets while the game waits for SteamVR it started
// (startmode::waitForSteamVr, the waiting panel). A wait is played through as the OpenXR start runs it (the panel's
// call each 250 ms; here one a step, no sleep), with the keyboard's, the mouse's and a mock pad's input made around it:
//   before the wait Y and the pad's paddle 2 go down (the game sees them; flat play owns H); in it W is pressed and
//   let go with its typed text, the left mouse button clicked, Y and paddle 2 let go, K, paddle 1 and the right trigger
//   pressed and held; `cancel`: Escape pressed (and held), which stops the wait; `found`: the wait runs on till SteamVR
//   "finds" the headset. After it the held keys' autorepeats come, then everything is let go.
// Checks: the wait ended as it should; nothing of the presses made in it is left queued for the game (text, clicks,
// releases), but Y's release (its press was the game's) is; the game never sees W, K, the click, paddle 1 or Escape go
// down (no stray press from an autorepeat or a pad button held across the end, no menu opened), sees Y and paddle 2 go
// down and up, and no key is left held. Verdict "startmode_wait_test: N passed, M failed".

#include "vr_startmode.hpp"

#include "vr_testkit.hpp"
#include "vr_device.hpp"

#include "q_stdinc.h"
#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "input.h"
#include "keys.h"

#include "SDL_events.h"
#include "SDL_gamecontroller.h"

#include "Zancle/Base/Strcmp.hpp"

namespace qvr::startmode
{
namespace
{

constexpr const char* TEST   = "startmode_wait_test";
constexpr int         settle = 10; // frames for queued events to reach the game

enum class Step
{
    Off,
    Before, // Y and paddle 2 down (the game's)
    Wait,   // the wait played through, then the autorepeats queued
    After,  // the queue read by the game
    Let,    // everything let go
    End,
};

// vr_startmode_wait_test's own state machine (the window's input is one)
struct WaitTest
{
    testkit::Tally tally;
    Step           step   = Step::Off;
    int            frames = 0;
    bool           cancel = false;
    int            hits[10]{}; // the game's presses by name (hitNames)
};
mem::Device<WaitTest>   theTest; // one test at a time
[[nodiscard]] WaitTest& test()
{
    return theTest;
}

constexpr const char* hitNames[] = {"w", "k", "mouse1", "p1", "y", "-y", "p2", "-p2", "rt"};

void check(const bool ok, const char* what)
{
    if (test().tally.check(ok, TEST, what))
    {
        Con_Printf("%s: PASS %s\n", TEST, what);
    }
}

void go(const Step s)
{
    test().step   = s;
    test().frames = 0;
}

void key(const SDL_Scancode code, const SDL_Keycode sym, const bool down, const bool repeat = false)
{
    SDL_Event e{};
    e.type                = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state           = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.repeat          = repeat ? 1 : 0;
    e.key.keysym.scancode = code;
    e.key.keysym.sym      = sym;
    SDL_PushEvent(&e);
}

void text(const char* typed)
{
    SDL_Event e{};
    e.type = SDL_TEXTINPUT;
    q_strlcpy(e.text.text, typed, sizeof(e.text.text));
    SDL_PushEvent(&e);
}

void click(const bool down)
{
    SDL_Event e{};
    e.type          = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    e.button.state  = down ? SDL_PRESSED : SDL_RELEASED;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.clicks = 1;
    SDL_PushEvent(&e);
}

[[nodiscard]] int hits(const char* name)
{
    for (int i = 0; i < static_cast<int>(sizeof(hitNames) / sizeof(hitNames[0])); ++i)
    {
        if (!ZA_STRCMP(hitNames[i], name))
        {
            return test().hits[i];
        }
    }
    return -1;
}

// The wait as the OpenXR start runs it, the input made at its steps. True: it ran on to its end (SteamVR found).
[[nodiscard]] bool playWait()
{
    vrStarting(); // (a new start: not stopped)
    constexpr int steps = 6;
    for (int i = 0; i < steps; ++i)
    {
        if (i == 0)
        {
            key(SDL_SCANCODE_W, SDLK_w, true);
            text("w");
            click(true);
        }
        else if (i == 1)
        {
            key(SDL_SCANCODE_W, SDLK_w, false);
            click(false);
            key(SDL_SCANCODE_Y, SDLK_y, false);
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_PADDLE2, false);
            key(SDL_SCANCODE_K, SDLK_k, true);
            text("k");
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_PADDLE1, true);
            IN_MockPadTriggers(0, 0.f, 1.f);
        }
        else if (i == 2 && test().cancel)
        {
            key(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, true);
        }
        if (!waitForSteamVr(0.25 * i, 0.25 * steps, true))
        {
            return false;
        }
    }
    return true;
}

void testFrame()
{
    WaitTest& t = test();
    t.frames++;
    switch (t.step)
    {
        case Step::Off:
        case Step::End:
            return;
        case Step::Before:
            if (t.frames == 1 && key_dest == key_console)
            {
                Cbuf_AddText("toggleconsole\n"); // (a script's console: the keys are the game's)
            }
            if (t.frames == 3) // (the binds in place, the console gone)
            {
                key(SDL_SCANCODE_Y, SDLK_y, true);
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_PADDLE2, true);
            }
            if (t.frames < settle)
            {
                return;
            }
            check(key_dest == key_game, "the keys are the game's (no console, no menu)");
            check(hits("y") == 1 && Key_SeatOf(0)->down['y'] != 0 && hits("p2") == 1,
                  va("before the wait: Y and the pad's paddle 2 down, the game's (%d, %d)", hits("y"), hits("p2")));
            go(Step::Wait);
            return;
        case Step::Wait:
        {
            const bool found = playWait();
            check(found != t.cancel,
                  t.cancel ? "Escape in the wait stops it" : "the wait runs on to its end with no Escape");
            check(waitStopped() == t.cancel, t.cancel ? "the start knows the player stopped it" : "not stopped");
            check(!SDL_HasEvent(SDL_TEXTINPUT), "no text typed in the wait left for the game");
            check(!SDL_HasEvents(SDL_MOUSEBUTTONDOWN, SDL_MOUSEBUTTONUP), "no click made in the wait left for the game");
            SDL_Event queued[16];
            const int n        = SDL_PeepEvents(queued, 16, SDL_PEEKEVENT, SDL_KEYDOWN, SDL_KEYUP);
            bool      yUp      = false;
            int       otherKey = 0;
            for (int i = 0; i < n; ++i)
            {
                const bool isY = queued[i].key.keysym.scancode == SDL_SCANCODE_Y && queued[i].type == SDL_KEYUP;
                yUp            = yUp || isY;
                otherKey += isY ? 0 : 1;
            }
            check(yUp, "Y's release (its press before the wait) left for the game");
            check(otherKey == 0, va("no other key event of the wait left for the game (%d)", otherKey));
            // What comes after the wait: the held keys' autorepeats.
            key(SDL_SCANCODE_K, SDLK_k, true, true);
            if (t.cancel)
            {
                key(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, true, true);
            }
            go(Step::After);
            return;
        }
        case Step::After:
            if (t.frames < settle)
            {
                return;
            }
            key(SDL_SCANCODE_K, SDLK_k, false);
            key(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, false);
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_PADDLE1, false);
            IN_MockPadTriggers(0, 0.f, 0.f);
            go(Step::Let);
            return;
        case Step::Let:
            if (t.frames < settle)
            {
                return;
            }
            check(hits("y") == 1 && hits("-y") == 1, va("Y: down once, up once (%d, %d)", hits("y"), hits("-y")));
            check(hits("p2") == 1 && hits("-p2") == 1,
                  va("the pad's paddle 2, down before the wait and let go in it: down once, up once (%d, %d)",
                     hits("p2"),
                     hits("-p2")));
            check(hits("w") == 0, va("W pressed and let go in the wait: never the game's (%d)", hits("w")));
            check(hits("mouse1") == 0, va("the click in the wait: never the game's (%d)", hits("mouse1")));
            check(hits("k") == 0, va("K held across the end: its autorepeat never a press (%d)", hits("k")));
            check(hits("rt") == 0, va("the pad's right trigger pulled across the end: never a press (%d)", hits("rt")));
            check(hits("p1") == 0, va("the pad's paddle 1 held across the end: never a press (%d)", hits("p1")));
            check(key_dest != key_menu, "no menu opened by a key of the wait");
            bool      held   = false;
            const int keys[] = {'y', 'w', 'k', K_MOUSE1, K_PADDLE1, K_PADDLE2, K_ESCAPE};
            for (const int k : keys)
            {
                held = held || Key_SeatOf(0)->down[k];
            }
            check(!held, "no key left held");
            IN_MockPad(0, false);
            Cbuf_AddText("unbind w; unbind k; unbind y; unbind mouse1; unbind paddle1; unbind paddle2; unbind rtrigger\n");
            t.step = Step::End;
            t.tally.verdict(TEST);
            return;
    }
}

void hit_f()
{
    for (int i = 0; i < static_cast<int>(sizeof(hitNames) / sizeof(hitNames[0])) && Cmd_Argc() > 1; ++i)
    {
        test().hits[i] += ZA_STRCMP(hitNames[i], Cmd_Argv(1)) ? 0 : 1;
    }
}

// vr_startmode_wait_test found|cancel: see the top.
void waitTest_f()
{
    test()        = WaitTest{};
    test().cancel = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "cancel");
    Cbuf_AddText(
        "bind w \"vr_startmode_wait_hit w\"; bind k \"vr_startmode_wait_hit k\"; "
        "bind mouse1 \"vr_startmode_wait_hit mouse1\"; bind paddle1 \"vr_startmode_wait_hit p1\"; bind rtrigger \"vr_startmode_wait_hit rt\"; "
        "alias +smwy \"vr_startmode_wait_hit y\"; alias -smwy \"vr_startmode_wait_hit -y\"; bind y +smwy; "
        "alias +smwp \"vr_startmode_wait_hit p2\"; alias -smwp \"vr_startmode_wait_hit -p2\"; bind paddle2 +smwp\n");
    IN_MockPad(0, true);
    go(Step::Before);
    Con_Printf("%s: started (%s)\n", TEST, test().cancel ? "cancel" : "found");
}

} // namespace

void registerWaitTest()
{
    Cmd_AddCommand("vr_startmode_wait_test", waitTest_f);
    Cmd_AddCommand("vr_startmode_wait_hit", hit_f);
}

void waitTestFrame()
{
    testFrame();
}

} // namespace qvr::startmode
