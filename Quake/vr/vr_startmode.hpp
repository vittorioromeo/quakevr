// vr_startmode.hpp -- VR or flat screen: which one a start plays (docs/vr-port/LAUNCH_FLAGS.md, "VR or flat screen").
//
// -vrmode or -flatscreenmode says it (our shortcuts, QuakeVR.bat, Setup and the Linux launcher pass one). Without
// either the game asks once its settings are read, on a menu page before any map: Play in VR, Play on Flat Screen, with
// Remember My Choice (vr_start_in). No answer for vr_startmode_seconds takes VR: someone in a headset can't see the
// desktop. The game's own menu, not a box of the system's: one piece of code for Windows and Linux, a countdown, a
// mouse, a keyboard or a gamepad, and it can be tested hidden. Starts that never ask: noQuestion (vr_startmode.cpp).
//
// VR that can't start (a headset off, no runtime): flat-screen play as if -flatscreenmode had been given
// (flatplay::setPlays), and a page that says why, with Try VR Again (vr_restart does the same).
#pragma once

namespace qvr::startmode
{

enum class Step
{
    Undecided, // the configs haven't run yet
    Asking,
    Settled
};

// The start's state: one for the game and its one headset, kept beside the backend (vr_main.cpp's State).
struct StartMode
{
    Step   step     = Step::Undecided;
    double askedAt  = 0.0;             // the question's first frame
    double deadline = 0.0;             // VR without an answer (later than the countdown: stopped by input)
    float  mouseX = 0.f, mouseY = 0.f; // where the mouse was (pointer)
    bool   mouseSeen   = false;
    bool   startHeld   = false; // vr_startgame waits for the answer
    bool   failed      = false; // VR couldn't start: flat-screen play stands in for it
    bool   failurePage = false; // ... and the player hasn't answered its page yet
    bool   pageOpened  = false; // the page was up once: a console over it since is the player's
    bool   stopped     = false; // the player stopped waiting for SteamVR, this start
    // Presses that began while waiting for SteamVR, still held: the game gets neither half (waitForSteamVr, waitTakes)
    int      heldKeys[16]{}; // SDL scancodes (0: a free place)
    unsigned heldMouse = 0;  // SDL mouse buttons, a bit each
    char     countdown[64]{};
};
[[nodiscard]] StartMode& current(); // (vr_main.cpp; after VR_ClientAttach)

void registerCommands();

// A start no player sits at (a test, a script, Setup's preparation, a background copy): the flag or variable that says so.
[[nodiscard]] const char* automatedRun();

// VR_BeginFrame, before the backend starts, and VR_StartGame_f (the start's map): whether they wait for the answer.
// The first call after the configs ran decides (the flags, a remembered choice) or asks.
[[nodiscard]] bool waitsForAnswer();

// VR_StartGame_f came while the question was up: run again once it is answered.
void holdStartGame();

// Once a frame: the question's countdown, and the pages kept up until answered (`loading`: not while a map comes up).
void frame(bool loading);

// A VR start begins: flat-screen play that stood in for VR ends (kept if the player asked for flat screen).
void vrStarting();
// ... it ended: started, or not (flat-screen play takes over). `openxr`: a real runtime was asked for.
void vrStarted();
void vrFailed(bool openxr);

// While the game waits for SteamVR it started itself: the waiting panel drawn. False: the player stopped the wait.
[[nodiscard]] bool waitForSteamVr(double waited, double most, bool headsetFound);
// The player stopped it during this start: no other runtime is tried.
[[nodiscard]] bool waitStopped();
// IN_SendKeyEvents, after a wait: whether a window event is the rest of a press that began in it (an autorepeat,
// its release, a held key's text), which the game never sees (VR_StartWaitTakes).
[[nodiscard]] bool waitTakes(const void* sdlEvent);
// vr_startmode_wait_test (vr_startmode_waittest.cpp): registered, and its step once a frame.
void registerWaitTest();
void waitTestFrame();

// VR couldn't start and flat-screen play stands in for it (the menu's Try VR Again).
[[nodiscard]] bool vrIsOff();

// The pages (vr_menu_startmode.inc).
[[nodiscard]] bool        asking();
void                      touched(); // a key, a click or a pad's button at the question: the countdown stops
void                      pointer(float x, float y); // the mouse at the question (moved: as touched)
[[nodiscard]] const char* countdownLine();
[[nodiscard]] const char* failureLine(int line);
void                      playVr();
void                      playFlat();
void                      tryAgain();
[[nodiscard]] bool        back(); // Escape on either page; false: neither waits for an answer, Back as ever

} // namespace qvr::startmode
