// vr_startmode.cpp -- VR or flat screen: which one a start plays, and what happens when VR can't start
// (vr_startmode.hpp).

#include "vr_startmode.hpp"

#include "vr_flatplay.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_startlog.hpp"
#include "vr_xr_runtime.hpp"

#include "q_stdinc.h"
#include "q_defs.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "input.h"
#include "keys.h"
#include "screen.h"
#include "vr_api_host.h"
#include "vr_api_fs.h"
#include "vr_api_runtime.h"

#include "vr_cvars.hpp" // (vr_backend)
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_s.hpp"

#include "SDL_events.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <stdlib.h>

namespace qvr::startmode
{
namespace
{

// Input at the question stops its countdown; after this long without any, it runs again (someone who then put the
// headset on is never kept waiting).
constexpr double idleRestart = 60.0;

// "+vr_startmode_test <n>" on the command line, read before the `+` commands apply: 1 the question and its pages in a
// test run too, 2 the same and the wait for SteamVR stopped at once, as by Escape.
[[nodiscard]] int testMode()
{
    const int i = COM_CheckParm("+vr_startmode_test");
    return i && i + 1 < com_argc ? Q_atoi(com_argv[i + 1]) : static_cast<int>(vr_startmode_test.value);
}

} // namespace

// A start no player sits at: a page would wait for nobody, and no achievement is his. (The kit, the multiplayer
// harness, Setup's preparation run and the game's own background copies all set the variables.)
const char* automatedRun()
{
    for (const char* name : {"QVR_TEST_BACKGROUND", "QVR_TEST_HIDDEN", "QVR_NO_ERROR_DIALOG"})
    {
        if (getenv(name))
        {
            return name;
        }
    }
    for (const char* flag :
         {"-prepare",
          "-evalcopy",
          "-bugreport",
          "-cmdinbox",
          "-nostartmap",
          "-foreignconfigs",
          "-unattended",
          "-vr-unattended",
          "-hidemirror",
          "-vr-hide-mirror"})
    {
        if (COM_CheckParm(flag))
        {
            return flag;
        }
    }
    return nullptr;
}

namespace
{

// Why this start asks nothing (the flag, variable or platform that says so); null: it asks.
[[nodiscard]] const char* noQuestion()
{
    if (isDedicated)
    {
        return "a dedicated server";
    }
    if (VR_Android())
    {
        return "a standalone headset";
    }
    for (const char* flag : {"-flatscreenmode", "-vrmode", "-ragtool"})
    {
        if (COM_CheckParm(flag))
        {
            return flag;
        }
    }
    if (testMode() > 0)
    {
        return nullptr;
    }
    for (const char* flag : {"-vrmock", "+vr_backend", "+vr_enabled"})
    {
        if (COM_CheckParm(flag))
        {
            return flag;
        }
    }
    if (const char* why = automatedRun())
    {
        return why;
    }
    if (vr_enabled.value == 0.f)
    {
        return "vr_enabled 0";
    }
    return q_strcasecmp(vr_backend.string, "openxr") ? "vr_backend" : nullptr;
}

void closeMenu()
{
    if (key_dest == key_menu)
    {
        menu::closeStartPage();
    }
}

void settle()
{
    current().step = Step::Settled;
    closeMenu();
    if (current().startHeld)
    {
        current().startHeld = false;
        Cbuf_AddText("vr_startgame\n");
    }
}

// The question answered: kept for the next starts if asked to.
void answer(bool flat, const char* how)
{
    if (current().step != Step::Asking)
    {
        return;
    }
    Con_Printf("Start: %s (%s)\n", flat ? "flat screen" : "VR", how);
    if (flat)
    {
        flatplay::setPlays(true, "Play on Flat Screen");
    }
    settle();
}

void remember(bool flat)
{
    if (vr_start_remember.value != 0.f)
    {
        Cvar_SetValueQuick(&vr_start_in, flat ? 2.f : 1.f);
    }
}

void decide()
{
    if (const char* why = noQuestion())
    {
        current().step = Step::Settled;
        Con_DPrintf("Start: no question (%s)\n", why);
        return;
    }
    if (vr_start_in.value == 1.f || vr_start_in.value == 2.f)
    {
        current().step  = Step::Settled;
        const bool flat = vr_start_in.value == 2.f;
        Con_Printf("Start: %s (remembered: Options > Start Game In)\n", flat ? "flat screen" : "VR");
        if (flat)
        {
            flatplay::setPlays(true, "Start Game In: Flat Screen");
        }
        return;
    }
    current().step     = Step::Asking;
    current().askedAt  = Sys_DoubleTime();
    current().deadline = current().askedAt + vr_startmode_seconds.value;
    Con_Printf("Start: VR or flat screen? (-vrmode or -flatscreenmode answers it; VR in %g s)\n",
               vr_startmode_seconds.value);
}

// A page stays up until it is answered (a map's load, the corner's buttons or the console may have taken its place).
void keepUp(bool failure, bool loading)
{
    // (The game starts in the console: only one opened since is left alone.)
    const bool console = current().pageOpened && key_dest == key_console;
    if (!console && !loading && !menu::startPageShown(failure))
    {
        current().pageOpened = true;
        menu::openStartPage(failure);
    }
}

void test_f()
{
    Con_Printf("startmode: %s, flat play %s, VR %s, page %s, start map %s, remembered %g\n",
               current().step == Step::Undecided ? "undecided"
               : current().step == Step::Asking  ? "asking"
                                                 : "settled",
               flatplay::active() ? "on" : "off",
               current().failed ? "failed"
               : vrActive()     ? "on"
                                : "off",
               menu::startPageShown(false)  ? "question"
               : menu::startPageShown(true) ? "failure"
                                            : "none",
               current().startHeld ? "held" : "free",
               vr_start_in.value);
    if (current().failed)
    {
        Con_Printf("startmode: reason: %s | %s\n", failureLine(0), failureLine(2));
        if (failureLine(1)[0])
            Con_Printf("startmode: advice: %s\n", failureLine(1));
    }
    if (asking())
    {
        Con_Printf("startmode: countdown: %s\n", countdownLine());
    }
}

void choose_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(what, "vr"))
    {
        playVr();
    }
    else if (!ZA_STRCMP(what, "flat"))
    {
        playFlat();
    }
    else if (!ZA_STRCMP(what, "again"))
    {
        tryAgain();
    }
    else
    {
        Con_Printf("vr_startmode_choose vr|flat|again: the start's question, or VR Didn't Start, answered\n");
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_startmode_status", test_f);
    Cmd_AddCommand("vr_startmode_choose", choose_f);
    registerWaitTest();
}

bool waitsForAnswer()
{
    if (current().step == Step::Undecided)
    {
        decide();
    }
    return current().step == Step::Asking;
}

void holdStartGame()
{
    current().startHeld = true;
}

bool asking()
{
    return current().step == Step::Asking;
}

void touched()
{
    if (asking())
    {
        current().deadline = Sys_DoubleTime() + idleRestart + vr_startmode_seconds.value;
    }
}

void pointer(float x, float y)
{
    StartMode& s = current();
    if (s.mouseSeen && (za::fabs(x - s.mouseX) > 3.f || za::fabs(y - s.mouseY) > 3.f))
    {
        touched();
    }
    if (!s.mouseSeen || za::fabs(x - s.mouseX) > 3.f || za::fabs(y - s.mouseY) > 3.f)
    {
        s.mouseX = x, s.mouseY = y;
    }
    s.mouseSeen = true;
}

void frame(bool loading)
{
    if (asking())
    {
        if (Sys_DoubleTime() >= current().deadline)
        {
            answer(false, "no answer");
            return;
        }
        keepUp(false, loading);
    }
    else if (current().failurePage)
    {
        keepUp(true, loading);
    }
}

void vrStarting()
{
    current().stopped = false;
    if (current().failed)
    {
        current().failed = current().failurePage = false;
        flatplay::setPlays(false, "VR tried again");
    }
}

void vrStarted()
{
    if (menu::startPageShown(true))
    {
        closeMenu();
    }
}

void vrFailed(bool openxr)
{
    if (!openxr || VR_Android())
    {
        return;
    }
    current().failed     = true;
    current().pageOpened = false;
    flatplay::setPlays(true, "VR didn't start");
    current().failurePage = testMode() > 0 || !automatedRun();
    if (!current().failurePage)
    {
        SCR_CenterPrintFor("VR didn't start: playing on the flat screen.\nOptions > Try VR Again", 8.f);
    }
}

bool vrIsOff()
{
    return current().failed;
}

namespace
{
// The wait's held keys (StartMode::heldKeys): a key gone down in it noted (`fresh`: not an autorepeat of a key held
// from before); let go: forgotten, true if it was one.
[[nodiscard]] bool isHeld(const StartMode& s, const int code)
{
    for (const int k : s.heldKeys)
    {
        if (k == code)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool anyHeld(const StartMode& s)
{
    for (const int k : s.heldKeys)
    {
        if (k != 0)
        {
            return true;
        }
    }
    return false;
}

void hold(StartMode& s, const int code, const bool fresh)
{
    if (!fresh || code == 0 || isHeld(s, code))
    {
        return;
    }
    for (int& k : s.heldKeys)
    {
        if (k == 0)
        {
            k = code;
            return;
        }
    }
}

bool letGo(StartMode& s, const int code)
{
    for (int& k : s.heldKeys)
    {
        if (k == code && code != 0)
        {
            k = 0;
            return true;
        }
    }
    return false;
}
} // namespace

bool waitForSteamVr(double waited, double most, bool headsetFound)
{
    loadbar::panel(headsetFound ? "SteamVR is starting your headset" : "Starting SteamVR",
                   va("Waiting for your headset: %d s", static_cast<int>(waited)),
                   waited / za::max(most, 1.0),
                   "Esc: stop and play on the flat screen");
    // (Astra's review of next, follow-up 4.) A press that begins in the wait is the wait's alone, in both halves: its
    // text dropped, its release kept back now or after the wait (waitTakes), a pad's button masked till let go
    // (IN_HoldOverPads: the pads are polled). A release of a press from before the wait stays for the game, which saw
    // the press. Escape or a pad's B stops the wait. The other events (the mouse's motion, the window's) stay queued.
    StartMode& s = current();
    SDL_PumpEvents();
    SDL_Event event;
    while (SDL_PeepEvents(&event, 1, SDL_GETEVENT, SDL_TEXTEDITING, SDL_TEXTINPUT) > 0)
    {
    }
    SDL_Event kept[32];
    int       keep = 0;
    while (SDL_PeepEvents(&event, 1, SDL_GETEVENT, SDL_KEYDOWN, SDL_KEYUP) > 0)
    {
        const int code = static_cast<int>(event.key.keysym.scancode);
        if (event.type == SDL_KEYDOWN)
        {
            s.stopped = s.stopped || event.key.keysym.sym == SDLK_ESCAPE;
            hold(s, code, !event.key.repeat);
        }
        else if (!letGo(s, code) && keep < 32)
        {
            kept[keep++] = event;
        }
    }
    while (SDL_PeepEvents(&event, 1, SDL_GETEVENT, SDL_MOUSEBUTTONDOWN, SDL_MOUSEBUTTONUP) > 0)
    {
        const unsigned bit = 1u << (event.button.button & 31);
        if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            s.heldMouse |= bit;
        }
        else if ((s.heldMouse & bit) != 0)
        {
            s.heldMouse &= ~bit;
        }
        else if (keep < 32)
        {
            kept[keep++] = event;
        }
    }
    while (SDL_PeepEvents(&event, 1, SDL_GETEVENT, SDL_CONTROLLERBUTTONDOWN, SDL_CONTROLLERBUTTONUP) > 0)
    {
        s.stopped = s.stopped ||
                    (event.type == SDL_CONTROLLERBUTTONDOWN && event.cbutton.button == SDL_CONTROLLER_BUTTON_B);
    }
    if (keep > 0)
    {
        (void)SDL_PeepEvents(kept, keep, SDL_ADDEVENT, 0, 0);
    }
    IN_HoldOverPads();
    s.stopped = s.stopped || SDL_HasEvent(SDL_QUIT) || testMode() == 2;
    return !s.stopped;
}

bool waitTakes(const void* sdlEvent)
{
    StartMode&       s = current();
    const SDL_Event& e = *static_cast<const SDL_Event*>(sdlEvent);
    if (s.heldMouse == 0 && !anyHeld(s))
    {
        return false;
    }
    switch (e.type)
    {
        case SDL_KEYDOWN:
            return isHeld(s, static_cast<int>(e.key.keysym.scancode));
        case SDL_KEYUP:
            return letGo(s, static_cast<int>(e.key.keysym.scancode));
        case SDL_TEXTINPUT:
        case SDL_TEXTEDITING:
            return anyHeld(s); // (a held key's autorepeat types)
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
        {
            const unsigned bit  = 1u << (e.button.button & 31);
            const bool     held = (s.heldMouse & bit) != 0;
            if (e.type == SDL_MOUSEBUTTONUP)
            {
                s.heldMouse &= ~bit;
            }
            return held;
        }
        default:
            return false;
    }
}

bool waitStopped()
{
    return current().stopped;
}

const char* countdownLine()
{
    const int left = za::max(0, static_cast<int>(ZA_MATH_CEIL(current().deadline - Sys_DoubleTime())));
    if (left > static_cast<int>(vr_startmode_seconds.value))
    {
        return "Choose where to play."; // (stopped by input)
    }
    q_snprintf(current().countdown, sizeof(current().countdown), "VR starts in %d second%s", left, left == 1 ? "" : "s");
    return current().countdown;
}

const char* failureLine(int line)
{
    if (current().stopped)
    {
        return line == 0 ? "You stopped waiting for SteamVR." : "";
    }
    return xrruntime::failureLine(line);
}

void playVr()
{
    if (asking())
    {
        remember(false);
        answer(false, "Play in VR");
    }
}

void playFlat()
{
    if (asking())
    {
        remember(true);
        answer(true, "Play on Flat Screen");
    }
    else if (current().failurePage)
    {
        current().failurePage = false;
        closeMenu();
    }
}

void tryAgain()
{
    if (current().failed)
    {
        current().failurePage = false;
        closeMenu();
        Cbuf_AddText("vr_restart\n");
    }
}

bool back()
{
    if (current().failurePage)
    {
        playFlat();
        return true;
    }
    return asking(); // (the question has no way back)
}

} // namespace qvr::startmode

extern "C" int VR_StartWaitTakes(const void* sdlEvent)
{
    return qvr::startmode::waitTakes(sdlEvent) ? 1 : 0;
}
