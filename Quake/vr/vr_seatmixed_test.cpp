// vr_seatmixed_test.cpp -- mixedseats (docs/vr-port/SPLITSCREEN.md, "Mixed VR + flat seats"), phase 1: vr_seat_mixed_test,
// run in the mock headset (no -flatscreenmode) hosting a local coop game (maxplayers 2 or more):
//   - the opt-in off: no desk seat, the desktop's devices seat 1's (as ever);
//   - vr_coop_flatseat 1: seat 2 joins as the desk seat, in a server slot of its own, viewing its own player;
//   - each seat's mode: seat 1 plays in the headset (vrActive, no flat play), seat 2 flat (flat play, its hands posed
//     from its own view at its own player), the headset up for both;
//   - (phase 2) the window shows seat 2's own view (window::View::Desk), both seats' views drawn every frame, seat 2's
//     filling the window from its own player, counted as drawn, with flat play's near plane (the window's float depth);
//     two screenshots of the window (as it joins, and after its walk: its visor booted);
//   - (sightmixed) each seat's iron sights in its own colour: seat 1's in the headset's eyes, seat 2's in the window (the
//     sighted skins' images each view bound, read back: the texels that differ between them in each seat's hue), swapped
//     in without an upload;
//   - (flatseatleak) the headset's controllers reach seat 1 alone: the VR moving stick walks seat 1, seat 2 stands and its
//     move has none of it; the VR main hand raised moves seat 1's arm, seat 2's arms (its own view's body, seat 1's view of
//     it) kept; seat 2's usercmd and VR move (as the server has them) within their idle range under each VR input alone
//     (the sticks, the hand, the grips, A, X, B and Y, a stick click) and all at once;
//   - the routing: a desktop key (an SDL key event) presses seat 2's key and bind, not seat 1's; seat 2 walks by it, seat 1
//     stays; the mouse turns seat 2, not seat 1; a spare controller drives seat 2;
//   - (phase 3) seat 2's flat play end to end: it takes a nail gun walked over, its holster menu switches weapons, the
//     desktop's mouse button fires it (seat 1's ammo kept), R held on the desktop reloads it,
//     vr_hurt on its slot hurts it alone (its view's damage tint, its hands' flinch: hitflinch); Escape on the desktop
//     opens its own menu, in its view, while seat 1's key_dest stays the game's and seat 1 walks on (no pause), Escape shuts it; its console likewise (seat
//     1's toggleconsole waits for it: one console);
//   - (phase 4) seat 1 fires in the headset (the mock controller's trigger) and is hurt (its hands flinch, seat 2's
//     not: hitflinch), seat 2's ammo and health kept;
//     the sound of two listeners (a quiet world, a looping test sound heard to half the listeners' distance, each
//     output's level measured over 0.3 s of mix): shared (his Default output), his own sound is in the one output and he
//     has no output of his own; his own output (the test's sink), his own sound in his output and not the headset's, a
//     sound at the headset's head in the headset's and not his; the mixer's cost with his own mix under 32 looping sounds;
//   - its menu's Quit, confirmed: seat 2 leaves, vr_coop_flatseat 0 (not joined again), no menu left; the desktop's key
//     seat 1's again; (phase 4) vr_coop_flatseat 1 brings it back, 0 takes it out again (the opt-in's leave), its sound
//     with it, the desktop's key seat 1's.
// Verdict "seat_mixed_test: N passed, M failed".
#include "q_types.h"
#include "vid_rect.h"
#include "q_sound.h"
#include "client_seat.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "q_items.h"
#include "menu.h"
#include "SDL_mouse.h"
#include "vr_seat.hpp"
#include "vr_sights.hpp"
#include "vr_engine_render.hpp"
#include "cvars/vr_cvars_misc_s.hpp"

#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_api_host.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "world.h"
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
#include "vr_api_render.h"
#include "vr_box3d.hpp"
#include "vr_deskaudio.hpp"
#include "vr_flatholster.hpp"
#include "vr_flatplay.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_blood.hpp"
#include "vr_painknock.hpp"
#include "vr_playerscheme.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_window.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "vr_avatar.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_weaponstudio.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <SDL.h>

namespace qvr::seat
{

namespace
{

constexpr const char* testName     = "seat_mixed_test";
constexpr int         giveUpFrames = 1440; // a step's give-up (20 s of game time): a FAIL "timed out"
constexpr int         walkFrames   = 72;   // seat 2 holds W this long (1 s)
constexpr int         testKey      = 'w';
constexpr int         testPad      = 0;
constexpr int         viewFrames   = 12;  // the view step's frames (each draws both views)
constexpr float       nailgunWid   = 6.f; // the nail gun's weapon id (.weapon of the hand holding it)
constexpr int         switchFrames = 30;  // the nail gun's raise back in the hand, before it fires
constexpr int         tapFrames = 2; // a tapped desktop key held this long (let go before the step's checks at frame 3)

enum class Step
{
    Off,
    WaitGame, // the local game in play, seat 1 signed on
    WaitJoin, // vr_coop_flatseat 1: seat 2 in, signed on, viewing its player
    View,     // (phase 2) the window shows seat 2's view, both seats drawn
    Sights,   // (sightmixed) seat 1's sight colour in the eyes, seat 2's in the window, swapped without uploads
    VrStick,  // (flatseatleak) the VR moving stick pushed: seat 1 walks, seat 2 stays (its move has none of it)
    VrSettle, // the stick let go: both players still again
    VrHands,  // the VR main hand raised: seat 1's arm follows, seat 2's arms (its own view's, seat 1's view of it) kept
    Generic,  // seat 2's move and pose idle, then with every VR input at once: the same (within the idle's own range)
    VrDone,   // the VR input let go: both players still again
    Walk,     // W held on the desktop: seat 2 walks
    Mouse,    // the mouse moved: seat 2 turns
    Pickup,   // (phase 3) a nail gun at seat 2's feet: it takes it, walked over
    Switch,   // seat 2's holster menu (R on a holster): another weapon into its hand, then the nail gun back
    Fire,     // the desktop's mouse button held: seat 2 fires (its nails go down), seat 1's ammo kept
    Reload,   // R held on the desktop: seat 2's magazine filled again
    Hurt,     // vr_hurt on seat 2's slot: its health (the server's, its client's), its damage flash; seat 1's kept
    HeadFire, // (phase 4) seat 1 fires in the headset (the mock controller's trigger): its magazine or shells go down
    HeadHurt, // vr_hurt on seat 1's slot: its health; seat 2's kept
    Tools, // (deskseattools) each seat's tools ask its own player (progs::seatPlayer); the toolgun's god cheat run as
           // seat 2 gods seat 2 only; the studios (seat 1's dev tools) stay shut for seat 2
    Audio, // the sounds of both listeners: shared, then his own output (the test's sink), each output measured
    AudioCost, // the mixer's cost with his own mix, under a load of looping sounds
    MenuOpen,  // Escape on the desktop: seat 2's own menu, in its view; seat 1's game goes on (it walks, no pause)
    MenuClose, // Escape again: seat 2's menu shut
    Console,   // seat 2's toggleconsole: its console in its view; seat 1's game; toggled back
    Quit,      // its menu's Quit, confirmed: it leaves
    WaitLeave, // seat 2 out, the opt-in off
    KeyBack,   // the desktop's key seat 1's again
    Rejoin,    // (phase 4) vr_coop_flatseat 1 again: seat 2 back in
    OffLeave,  // vr_coop_flatseat 0: seat 2 out by the opt-in (the Debug menu's toggle), its slot freed
    KeyBack2,  // the desktop's key seat 1's again
};

// (phase 4) the audio step's parts: a looping test sound at one listener, heard out to half the listeners' distance
// (the other listener outside it), each output's level measured over audioWindow seconds of mix
enum class Sound
{
    SharedDesk, // shared: at seat 2's own player (his own sound): the one output has it (at the shared level)
    OwnDesk,    // his own output: at seat 2's own player: his output loud, the headset's quiet
    OwnHead,    // his own output: at the headset's head: the headset's output loud, his quiet
    Done,
};
constexpr float audioWindow = 0.3f; // seconds of the mix measured per sound
// (seatfails) before each test sound both outputs are quiet: looked at quietWindow seconds of the mix at a time, under
// quietLevel dB (with nothing playing the headset's mix measures -68 dB here); never quiet in quietGiveUp s: a FAIL
constexpr float quietWindow = 0.1f;
constexpr float quietLevel  = -60.f;
constexpr float quietGiveUp = 10.f;
constexpr float costWindow  = 0.5f; // seconds of the mix under the cost step's load
constexpr int   testChannel = 7;    // the test sound's entity channel (none of the game's)

// (flatseatleak) the VR-input steps
constexpr int vrStickFrames = 72; // the VR moving stick held this long (1 s)
constexpr int vrHandFrames  = 36; // the VR hand raised this long before the arms are compared (the IK's eases settled)
constexpr int phaseFrames = 36; // the generic step's phases: idle (seat 2's own range of its move's fields), then each
                                // VR input alone (vrInputs), then all of them at once, this long each
// the generic step's VR inputs: each phase's commands on, then off (the turning stick turns back as long: seat 1 faces
// as it did for the later steps)
struct VrInput
{
    const char* name;
    const char* on;
    const char* half; // half way through (null: nothing)
    const char* off;
};
constexpr VrInput vrInputs[] = {
    {"moving stick", "vr_mock_stick off 0.7 0.7\n", nullptr, "vr_mock_stick off 0 0\n"},
    {"turning stick", "vr_mock_stick main 1 0\n", "vr_mock_stick main -1 0\n", "vr_mock_stick main 0 0\n"},
    {"main hand raised", "vr_mock_hand main 0.3 1.8 -0.5\n", nullptr, "vr_mock_hand main\n"},
    {"grips",
     "vr_mock_button main grip 1\nvr_mock_button off grip 1\n",
     nullptr,
     "vr_mock_button main grip 0\nvr_mock_button off grip 0\n"},
    {"A button", "vr_mock_button main primary 1\n", nullptr, "vr_mock_button main primary 0\n"},
    {"X button", "vr_mock_button off primary 1\n", nullptr, "vr_mock_button off primary 0\n"},
    {"B and Y buttons",
     "vr_mock_button main secondary 1\nvr_mock_button off secondary 1\n",
     nullptr,
     "vr_mock_button main secondary 0\nvr_mock_button off secondary 0\n"},
    // (one stick: both at once are the menu, vr_menu_button 1)
    {"main stick click", "vr_mock_button main stickclick 1\n", nullptr, "vr_mock_button main stickclick 0\n"},
};
constexpr int   vrInputCount = static_cast<int>(sizeof(vrInputs) / sizeof(vrInputs[0]));
constexpr int   vrPhases     = vrInputCount + 1; // each alone, then all at once
constexpr float armKept      = 0.5f; // units: an arm joint of seat 2 moved no more than this as the VR hand rose
constexpr float fieldSlack = 0.5f; // a move field past its idle range by more than this (units, degrees): VR input reached it
// seat 2's move's fields the generic step compares: its usercmd as the server has it, its VR move (from its origin)
constexpr int         deskFields = 39;
constexpr const char* deskFieldNames[deskFields] =
    {"forwardmove", "sidemove",    "upmove",         "cmd pitch",    "cmd yaw",      "cmd roll",   "head pitch",
     "head yaw",    "head roll",   "play space yaw", "off hand x",   "off hand y",   "off hand z", "main hand x",
     "main hand y", "main hand z", "off pitch",      "off yaw",      "off roll",     "main pitch", "main yaw",
     "main roll",   "VR bits",     "buttons",        "head x",       "head y",       "head z",     "drawn off x",
     "drawn off y", "drawn off z", "drawn main x",   "drawn main y", "drawn main z", "body yaw",   "head height",
     "origin x",    "origin y",    "origin z",       "view height"};

// seat-shared: vr_seat_mixed_test's own state machine
struct MixedTest
{
    testkit::Tally tally;
    Step           step   = Step::Off;
    int            frames = 0;
    vec3_t         start0{}, start1{};
    float          yaw0 = 0.f, yaw1 = 0.f;
    int            drawn0 = 0, drawn1 = 0; // the seats' drawn frames as the view step began
    // (phase 3) the play steps' marks
    int          items0  = 0;               // seat 1's items as seat 2's nail gun was laid down
    float        weapon1 = 0.f;             // seat 2's weapon last seen
    int          presses = 0, changes = 0;  // its holster menu's clicks sent, the weapons it took
    float        want   = 0.f;              // the weapon a click is to bring into its hand (0: none sent yet)
    float        nails1 = 0.f, ammo0 = 0.f; // seat 2's nails, seat 1's shells + nails as the shooting began
    int          clip1   = -1;              // seat 2's magazine as a step began (-1: none read)
    float        health0 = 0.f, health1 = 0.f;
    double       svTime    = 0.0;             // the server's time as the menu opened
    int          menuDraws = 0, conDraws = 0; // the menu's draws in a seat's view, the desk console's, as a step began
    bool         walking = false;             // seat 1's +forward held (its game goes on under seat 2's menu)
    int          total   = 0;                 // the test's frames
    int          mark    = 0;                 // (deskseattools) the tools step's phase
    SDL_Scancode tapCode = SDL_SCANCODE_UNKNOWN; // a tapped key to let go at frame tapUpAt (0: none)
    SDL_Keycode  tapSym  = SDLK_UNKNOWN;
    int          tapUpAt = 0;
    // (phase 4) the headset player's play and the sound steps
    int   clip0    = -1; // seat 1's magazine as it began to fire
    float shells0  = 0.f;
    Sound sound    = Sound::SharedDesk;
    int   soundEnt = -1;    // the test sound's entity (-1: none playing)
    bool  soundOn  = false; // the sound started and the outputs' stats reset: measuring
    float quietFor = 0.f;   // (seatfails) seconds of the mix waited so far for quiet outputs before the next sound
    // (flatseatleak) the VR-input steps' marks
    vec3_t    home0{};        // seat 1's origin as the VR stick began (put back after the VR steps)
    float     cmdMax1 = 0.f;  // seat 2's largest move (forward + side + up) the server had while the VR stick pushed
    glm::vec3 arm0{0.f};      // seat 1's main wrist from its head as the VR hand rose (its own body)
    glm::vec3 arms1[4]{};     // seat 2's elbows and wrists from its head: its own view's body
    glm::vec3 arms1Seen[4]{}; // ... and seat 1's view of it
    bool      seen1 = false, own1 = false, own0 = false;    // which of those bodies were posed
    float     idleMin[deskFields]{}, idleMax[deskFields]{}; // seat 2's move's fields over the idle frames
    float     vrDev[deskFields]{}; // ... how far past that range they went in this VR input's phase
    // (sightmixed) the sights step: each seat's sight settings as it began (put back after), the uploads then
    char         sightWas[2][3][32]{};
    unsigned int sightUploads0 = 0;
} mixedTest;

bool check(const bool ok, const char* what)
{
    if (mixedTest.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    return ok;
}

void go(const Step s)
{
    mixedTest.step   = s;
    mixedTest.frames = 0;
}

void pushKeyCode(const SDL_Scancode sc, const SDL_Keycode sym, const bool down)
{
    SDL_Event e{};
    e.type                = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state           = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.keysym.scancode = sc;
    e.key.keysym.sym      = sym;
    SDL_PushEvent(&e);
}

void pushKey(const bool down)
{
    pushKeyCode(SDL_SCANCODE_W, SDLK_w, down);
}

// (phase 3) a desktop key pressed now, let go tapFrames later, as a hand does (a press's down and up in one frame's
// events put the up after what the down opened: a menu's keyboard capture took it, the key left held in the seat)
void tapKey(const SDL_Scancode sc, const SDL_Keycode sym)
{
    pushKeyCode(sc, sym, true);
    mixedTest.tapCode = sc;
    mixedTest.tapSym  = sym;
    mixedTest.tapUpAt = mixedTest.total + tapFrames;
}

void tapRelease()
{
    MixedTest& t = mixedTest;
    if (t.tapUpAt > 0 && t.total >= t.tapUpAt)
    {
        pushKeyCode(t.tapCode, t.tapSym, false);
        t.tapUpAt = 0;
    }
}

void pushMouseButton(const bool down)
{
    SDL_Event e{};
    e.type          = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.state  = down ? SDL_PRESSED : SDL_RELEASED;
    SDL_PushEvent(&e);
}

void finish()
{
    pushKey(false);
    pushMouseButton(false);
    if (mixedTest.tapUpAt > 0)
    {
        pushKeyCode(mixedTest.tapCode, mixedTest.tapSym, false);
        mixedTest.tapUpAt = 0;
    }
    if (mixedTest.walking)
    {
        Cbuf_AddText("seat 1 -forward\n");
    }
    IN_MockPad(testPad, false);
    Cbuf_AddText("vr_mock_button main trigger 0\nvr_mock_button main grip 0\nseat 1 -attack\n");
    if (mixedTest.soundEnt >= 0)
    {
        S_StopSound(mixedTest.soundEnt, testChannel);
        mixedTest.soundEnt = -1;
    }
    deskaudio::setTestSink(false);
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

// The rounds in the magazine of the gun in a player's main hand (its weapon record's wi_clip; -1: none)
[[nodiscard]] int clipOf(edict_t* p)
{
    const progs::FieldOffsets& pf = progs::fields();
    if (!p || pf.weaponinst < 0 || pf.wi_clip < 0)
    {
        return -1;
    }
    const int ref  = progs::fieldInt(p, pf.weaponinst);
    edict_t*  inst = ref > 0 ? reinterpret_cast<edict_t*>(reinterpret_cast<byte*>(sv.qcvm.edicts) + ref) : nullptr;
    return inst && !inst->free ? static_cast<int>(progs::fieldFloatOr(inst, pf.wi_clip, -1.f)) : -1;
}

[[nodiscard]] keydest_t destOf(const int s)
{
    const Scope in(at(s));
    return Key_SeatDest();
}

[[nodiscard]] float flatDistance(const vec3_t a, const vec3_t b)
{
    // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): callers pass vec3_ts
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
        const hands::State& h  = hands::current();
        const entity_t&     me = cl_entities[cl.viewentity];
        const float         d  = glm::distance(h.pos[HAND_MAIN], glm::vec3{me.origin[0], me.origin[1], me.origin[2]});
        check(h.valid && d < 64.f, va("seat 2's hands posed at its own player (main hand %.1f units from it)", d));
    }
    check(vrActive() && !currentIsDesk(), "outside a seat scope: seat 1 current, in the headset");
}

// (phase 4) how far apart the desk player's listener and the headset's are (the test sounds are heard to half of it)
[[nodiscard]] float listenersApart()
{
    vec3_t org, right;
    int    ent = 0;
    if (!CL_DeskListener(org, right, &ent))
    {
        return 0.f;
    }
    return glm::distance(glm::vec3{org[0], org[1], org[2]},
                         glm::vec3{listener_origin[0], listener_origin[1], listener_origin[2]});
}

// The test sound (a looping crackle) started on entity `ent`'s test channel at `org`, heard out to `radius` units; the
// outputs' stats reset.
void startSound(const int ent, const vec3_t org, const float radius)
{
    MixedTest& t = mixedTest;
    if (t.soundEnt >= 0)
    {
        S_StopSound(t.soundEnt, testChannel);
    }
    sfx_t* sfx = S_PrecacheSound("ambience/fire1.wav");
    vec3_t at;
    VectorCopy(org, at);
    S_StartSound(ent, testChannel, sfx, at, 1.f, 1000.f / radius);
    t.soundEnt = ent;
    snd_outputstats_t o;
    S_OutputStats(&o, true);
    t.soundOn = true;
}

// (seatfails, 2026-12-13) Both outputs quiet before a test sound starts. The room's reverb (vr_snd_reverb: 2 s of the
// simulated response) rings on in the headset's output after a sound stops, and the mix runs on the wall clock while
// the game's frames do not: on a fast run the next sound's 0.3 s began within the last one's tail and measured it ("his
// own sound in his output -31 dB, not the headset's -38 dB": the shared step's sound ringing out, nothing of his own
// output's sound in the headset's), on a slow one (the author's game running: an idle-priority run) it had rung out
// (-61 dB). The mix a quietWindow at a time; false while an output is louder than quietLevel. A FAIL after quietGiveUp
// seconds of mix, then on. The step's frames are not counted meanwhile (the wait is the mix's time, not frames).
[[nodiscard]] bool outputsQuiet()
{
    MixedTest& t = mixedTest;
    t.frames     = za::min(t.frames, 2);
    snd_outputstats_t o;
    S_OutputStats(&o, false);
    const float seconds = static_cast<float>(o.painted) / static_cast<float>(shm->speed);
    if (seconds < quietWindow)
    {
        return false;
    }
    S_OutputStats(&o, true);
    const float head = static_cast<float>(o.mainrms), desk = static_cast<float>(o.deskrms);
    t.quietFor += seconds;
    if ((head >= quietLevel || desk >= quietLevel) && t.quietFor < quietGiveUp)
    {
        return false;
    }
    Con_Printf("%s: the outputs quiet after %.2f s of mix (the headset's %.1f dB, his %.1f dB)\n",
               testName,
               static_cast<double>(t.quietFor),
               static_cast<double>(head),
               static_cast<double>(desk));
    if (t.quietFor >= quietGiveUp)
    {
        check(false, va("the outputs quiet before the test sound (%.1f dB, %.1f dB after %.0f s)", head, desk, t.quietFor));
    }
    t.quietFor = 0.f;
    return true;
}

// The steps after the audio's: the headset player's menu step's start (seat 2's Escape)
void toMenuOpen()
{
    mixedTest.menuDraws = menuTileDraws();
    tapKey(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE);
    go(Step::MenuOpen);
}

// The audio step's frame: each sound's two outputs measured (vr_seatmixed_test's Sound)
void audioFrame()
{
    MixedTest& t = mixedTest;
    if (t.frames == 1)
    {
        Cbuf_AddText("ambient_level 0\n"); // (a quiet world: no ambience, no sound left playing, the static ones too)
        S_StopAllSounds(true);
        Cvar_SetQuick(&vr_coop_flatseat_audio, "");
        deskaudio::setTestSink(false);
        t.sound    = Sound::SharedDesk;
        t.soundOn  = false;
        t.quietFor = 0.f;
        snd_outputstats_t o;
        S_OutputStats(&o, true);
        return;
    }
    if (!shm)
    {
        check(false, "sound on (the run's -Sound, SDL_AUDIODRIVER=dummy)");
        toMenuOpen();
        return;
    }
    const float apart = listenersApart();
    if (!t.soundOn)
    {
        const deskaudio::Mode want = t.sound == Sound::SharedDesk ? deskaudio::Shared : deskaudio::Own;
        if (want == deskaudio::Own && deskaudio::mode() != deskaudio::Own)
        {
            deskaudio::setTestSink(true);
        }
        if (deskaudio::mode() != want || snd_deskmode != static_cast<int>(want))
        {
            return; // (S_Update takes the mode on its next frame)
        }
        if (!outputsQuiet())
        {
            return;
        }
        if (t.sound == Sound::SharedDesk)
        {
            check(true, "his Default (system) output shares the headset's (the one mix has his listener)");
        }
        else if (t.sound == Sound::OwnDesk)
        {
            check(true, "another output: his own mix (the test's sink; the dummy driver has one device)");
        }
        if (!check(apart > 24.f, va("the listeners apart (%.0f units)", apart)))
        {
            toMenuOpen();
            return;
        }
        vec3_t org, right;
        int    ent = 0;
        if (t.sound == Sound::OwnHead)
        {
            VectorCopy(listener_origin, org);
        }
        else
        {
            (void)CL_DeskListener(org, right, &ent);
        }
        startSound(ent, org, apart * 0.5f);
        return;
    }
    snd_outputstats_t o;
    S_OutputStats(&o, false);
    if (static_cast<float>(o.painted) < audioWindow * static_cast<float>(shm->speed))
    {
        return;
    }
    const float head = static_cast<float>(o.mainrms), desk = static_cast<float>(o.deskrms);
    switch (t.sound)
    {
        case Sound::SharedDesk:
            check(head > -60.f && o.deskpeak == 0 && desk <= -199.f,
                  va("shared: his own sound in the one output (%.1f dB; no output of his own: %.1f dB)", head, desk));
            t.sound = Sound::OwnDesk;
            break;
        case Sound::OwnDesk:
            check(desk > -60.f && head < desk - 20.f,
                  va("his own output: his own sound in his output (%.1f dB), not the headset's (%.1f dB)", desk, head));
            t.sound = Sound::OwnHead;
            break;
        case Sound::OwnHead:
            check(head > -60.f && desk < head - 20.f,
                  va("own output: a sound at the head in the headset's (%.1f dB), not his (%.1f dB)", head, desk));
            t.sound = Sound::Done;
            break;
        case Sound::Done:
            break;
    }
    // (seatfails) the sound stopped as soon as it is measured, and the next one waits for the outputs to go quiet
    t.soundOn = false;
    S_StopSound(t.soundEnt, testChannel);
    t.soundEnt = -1;
    t.quietFor = 0.f;
    S_OutputStats(&o, true);
    if (t.sound == Sound::Done)
    {
        go(Step::AudioCost);
    }
}

// The cost step's frame: the mix with his own output under 32 looping sounds round the headset (vr_snd_bench_spawn)
void audioCostFrame()
{
    MixedTest& t = mixedTest;
    if (t.frames == 1)
    {
        Cbuf_AddText("vr_snd_bench_spawn 32 200\n");
        return;
    }
    if (t.frames == 3)
    {
        snd_outputstats_t o;
        S_OutputStats(&o, true);
        return;
    }
    snd_outputstats_t o;
    S_OutputStats(&o, false);
    if (t.frames < 3 || static_cast<float>(o.painted) < costWindow * static_cast<float>(shm->speed))
    {
        return;
    }
    const double seconds = static_cast<double>(o.painted) / static_cast<double>(shm->speed);
    const double paintUs = o.paintsec / seconds * 1e6, deskUs = o.desksec / seconds * 1e6;
    // (the console's lines are cut at its width: the numbers on lines of their own)
    Con_Printf("%s: mix cost (32 looping sounds): %.0f us CPU per s of sound\n", testName, paintUs);
    Con_Printf("%s: mix cost: his mix %.0f us (%.0f%%), the headset's %.0f us\n",
               testName,
               deskUs,
               100.0 * o.desksec / o.paintsec,
               paintUs - deskUs);
    Con_Printf("%s: mix levels: his %.1f dB, the headset's %.1f dB\n", testName, o.deskrms, o.mainrms);
    check(o.desksec > 0.0 && o.desksec < o.paintsec, "his own mix costs less than the whole mix (the numbers above)");
    S_StopAllSounds(true);
    deskaudio::setTestSink(false);
    Cbuf_AddText("ambient_level 0.3\n");
    toMenuOpen();
}

// (flatseatleak) seat 2's move as the server has it: its usercmd and its VR move, positions from its origin (false: none)
[[nodiscard]] bool deskMove(float out[deskFields])
{
    edict_t*      p    = playerOf(1);
    const int     slot = serverSlot(1);
    const VrMove* m    = p ? server::clientMove(p) : nullptr;
    if (!m || slot < 0)
    {
        return false;
    }
    const usercmd_t& c = svs.clients[slot].cmd;
    const glm::vec3  o{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
    int              i    = 0;
    const auto       put3 = [&](const glm::vec3& v)
    {
        out[i++] = v.x;
        out[i++] = v.y;
        out[i++] = v.z;
    };
    put3({c.forwardmove, c.sidemove, c.upmove});
    put3({c.viewangles[0], c.viewangles[1], c.viewangles[2]});
    put3(m->headAngles);
    out[i++] = m->vrYaw;
    put3(m->hands[HAND_OFF].pos - o);
    put3(m->hands[HAND_MAIN].pos - o);
    put3(m->hands[HAND_OFF].rot);
    put3(m->hands[HAND_MAIN].rot);
    out[i++] = static_cast<float>(m->vrBits0);
    out[i++] = static_cast<float>(m->buttons);
    put3(m->headPos - o);
    put3(m->drawn[HAND_OFF].handOrigin - o);
    put3(m->drawn[HAND_MAIN].handOrigin - o);
    out[i++] = m->body.yaw;
    out[i++] = m->body.headHeight;
    out[i++] = o.x;
    out[i++] = o.y;
    out[i++] = o.z;
    out[i++] = p->v.view_ofs[2];
    return i == deskFields;
}

// (flatseatleak) an angle field's difference, wrapped (the others' plain)
[[nodiscard]] bool angleField(const int f)
{
    return (f >= 3 && f <= 9) || (f >= 16 && f <= 21) || f == 33;
}

// (flatseatleak) seat s's own body's arm joints from its head (its view's: avatar::skeleton), side 1 the main hand's
[[nodiscard]] bool ownArms(const int s, glm::vec3 out[4])
{
    const Scope      in(at(s));
    avatar::Skeleton k;
    if (!avatar::skeleton(k))
    {
        return false;
    }
    out[0] = k.elbow[0] - k.head;
    out[1] = k.wrist[0] - k.head;
    out[2] = k.elbow[1] - k.head;
    out[3] = k.wrist[1] - k.head;
    return true;
}

// (flatseatleak) seat 1's view of seat 2's body's arm joints from its head
[[nodiscard]] bool seenArms(glm::vec3 out[4])
{
    avatar::Skeleton k;
    if (!avatar::seatOtherSkeleton(0, serverSlot(1) + 1, k))
    {
        return false;
    }
    out[0] = k.elbow[0] - k.head;
    out[1] = k.wrist[0] - k.head;
    out[2] = k.elbow[1] - k.head;
    out[3] = k.wrist[1] - k.head;
    return true;
}

[[nodiscard]] float armsMoved(const glm::vec3 a[4], const glm::vec3 b[4])
{
    float most = 0.f;
    for (int j = 0; j < 4; j++)
    {
        most = za::max(most, glm::distance(a[j], b[j]));
    }
    return most;
}

// (flatseatleak) the VR-input steps: whatever the headset's controllers do reaches seat 1 alone (his words 2026-12-01:
// the VR player's thumbstick moved the flat-screen player too; his hands' motion moved the flat-screen player's arms).
void leakFrame()
{
    MixedTest& t = mixedTest;
    switch (t.step)
    {
        case Step::VrStick:
        {
            if (t.frames == 1)
            {
                VectorCopy(playerOf(0)->v.origin, t.start0);
                VectorCopy(playerOf(1)->v.origin, t.start1);
                t.cmdMax1 = 0.f;
                VectorCopy(playerOf(0)->v.origin, t.home0);
                Cbuf_AddText("vr_mock_stick off 0 1\n");
                return;
            }
            const usercmd_t& c = svs.clients[serverSlot(1)].cmd;
            t.cmdMax1          = za::max(t.cmdMax1, za::abs(c.forwardmove) + za::abs(c.sidemove) + za::abs(c.upmove));
            if (t.frames < vrStickFrames)
            {
                return;
            }
            const float d0 = flatDistance(playerOf(0)->v.origin, t.start0);
            const float d1 = flatDistance(playerOf(1)->v.origin, t.start1);
            check(d0 > 16.f, va("the VR stick walked seat 1 (%.1f units)", d0));
            check(d1 < 4.f, va("the VR stick left seat 2 standing (%.1f units)", d1));
            check(t.cmdMax1 == 0.f, va("seat 2's move had none of the VR stick (largest %.1f)", t.cmdMax1));
            Cbuf_AddText("vr_mock_stick off 0 0\n");
            go(Step::VrSettle);
            return;
        }
        case Step::VrSettle:
        {
            const float v0 = glm::length(glm::vec2{playerOf(0)->v.velocity[0], playerOf(0)->v.velocity[1]});
            const float v1 = glm::length(glm::vec2{playerOf(1)->v.velocity[0], playerOf(1)->v.velocity[1]});
            if (t.frames < 3 || v0 > 1.f || v1 > 1.f)
            {
                return;
            }
            glm::vec3 a0[4];
            t.own0  = ownArms(0, a0);
            t.arm0  = a0[3];
            t.own1  = ownArms(1, t.arms1);
            t.seen1 = seenArms(t.arms1Seen);
            check(t.own0 && t.seen1,
                  va("the bodies posed (seat 1's own %d, seat 1's view of seat 2 %d, seat 2's own %d)", t.own0, t.seen1, t.own1));
            Cbuf_AddText("vr_mock_hand main 0.25 1.75 -0.6\n");
            go(Step::VrHands);
            return;
        }
        case Step::VrHands:
        {
            if (t.frames < vrHandFrames)
            {
                return;
            }
            glm::vec3 a0[4], a1[4], s1[4];
            if (t.own0 && ownArms(0, a0))
            {
                const float d = glm::distance(a0[3], t.arm0);
                check(d > 4.f, va("the VR hand raised moved seat 1's arm (its wrist %.1f units)", d));
            }
            if (t.own1 && ownArms(1, a1))
            {
                const float d = armsMoved(a1, t.arms1);
                check(d < armKept, va("seat 2's own arms kept as the VR hand rose (moved %.2f units)", d));
            }
            if (t.seen1 && seenArms(s1))
            {
                const float d = armsMoved(s1, t.arms1Seen);
                check(d < armKept, va("seat 2's arms as seat 1 sees them kept as the VR hand rose (moved %.2f units)", d));
            }
            Cbuf_AddText("vr_mock_hand main\n");
            go(Step::Generic);
            return;
        }
        case Step::Generic:
        {
            float f[deskFields];
            if (!deskMove(f))
            {
                check(false, "seat 2's move known to the server");
                go(Step::Walk);
                return;
            }
            const int  ph = (t.frames - 1) / phaseFrames; // 0 idle, 1..vrInputCount one VR input, vrPhases all of them
            const int  at = (t.frames - 1) % phaseFrames;
            const auto send = [](const int phase, const int which)
            {
                // which: 0 on, 1 half way, 2 off
                for (int k = 0; k < vrInputCount; k++)
                {
                    if (phase == vrPhases || phase == k + 1)
                    {
                        const VrInput& v = vrInputs[k];
                        const char*    c = which == 0 ? v.on : which == 1 ? v.half : v.off;
                        if (c)
                        {
                            Cbuf_AddText(c);
                        }
                    }
                }
            };
            if (ph == 0)
            {
                for (int i = 0; i < deskFields; i++)
                {
                    t.idleMin[i] = at == 0 ? f[i] : za::min(t.idleMin[i], f[i]);
                    t.idleMax[i] = at == 0 ? f[i] : za::max(t.idleMax[i], f[i]);
                    t.vrDev[i]   = 0.f;
                }
                if (at == phaseFrames - 1)
                {
                    send(1, 0);
                }
                return;
            }
            for (int i = 0; i < deskFields; i++)
            {
                const float lo  = t.idleMin[i];
                const float hi  = t.idleMax[i];
                const float off = angleField(i) ? za::max(za::abs(geom::yawDelta(f[i], lo)) - (hi - lo), 0.f)
                                                : za::max(za::max(lo - f[i], f[i] - hi), 0.f);
                t.vrDev[i]      = za::max(t.vrDev[i], off);
            }
            if (at == phaseFrames / 2)
            {
                send(ph, 1);
            }
            if (at < phaseFrames - 1)
            {
                return;
            }
            send(ph, 2);
            int worst = 0;
            int past  = 0;
            for (int i = 0; i < deskFields; i++)
            {
                past += t.vrDev[i] > fieldSlack ? 1 : 0;
                worst = t.vrDev[i] > t.vrDev[worst] ? i : worst;
            }
            const char* input = ph == vrPhases ? "every VR input at once" : vrInputs[ph - 1].name;
            check(past == 0,
                  va("seat 2's usercmd and pose unchanged by the VR %s (%d of %d fields past their idle range; most: %s by "
                     "%.2f)",
                     input,
                     past,
                     deskFields,
                     deskFieldNames[worst],
                     t.vrDev[worst]));
            for (int i = 0; i < deskFields; i++)
            {
                if (t.vrDev[i] > fieldSlack)
                {
                    Con_Printf("%s: (%s) seat 2's %s went %.2f past its idle range [%.2f, %.2f]\n",
                               testName,
                               input,
                               deskFieldNames[i],
                               t.vrDev[i],
                               t.idleMin[i],
                               t.idleMax[i]);
                }
                t.vrDev[i] = 0.f;
            }
            if (ph < vrPhases)
            {
                send(ph + 1, 0);
                return;
            }
            go(Step::VrDone);
            return;
        }
        case Step::VrDone:
        {
            // the VR input let go: both players still again before the desktop's key walks seat 2
            const float v0 = glm::length(glm::vec2{playerOf(0)->v.velocity[0], playerOf(0)->v.velocity[1]});
            const float v1 = glm::length(glm::vec2{playerOf(1)->v.velocity[0], playerOf(1)->v.velocity[1]});
            if (t.frames < 3 || v0 > 1.f || v1 > 1.f)
            {
                return;
            }
            // seat 1 put back where the VR stick found it (the later steps walk it where the map has room)
            edict_t* p0 = playerOf(0);
            VectorCopy(t.home0, p0->v.origin);
            VectorCopy(vec3_origin, p0->v.velocity);
            {
                const progs::ServerVm vm; // (the client's frame: no VM is current)
                SV_LinkEdict(p0, false);
            }
            VectorCopy(playerOf(0)->v.origin, t.start0);
            VectorCopy(playerOf(1)->v.origin, t.start1);
            pushKey(true);
            go(Step::Walk);
            return;
        }
        default:
            return;
    }
}

// (sightmixed) the sights' colours: frame 1 each seat its own (seat 1 sightHues[0], seat 2 sightHues[1], no front post
// shift), sightSettle frames for the swaps' first uploads, then the probe over sightProbeFrames: the images each seat's
// views bound, read back
constexpr float       sightHues[2]     = {120.f, 240.f}; // green in the headset, blue at the desk
constexpr int         sightSettle      = 12;
constexpr int         sightProbeFrames = 12;
constexpr float       sightHueSlack    = 25.f; // degrees: a view's sights within this of its seat's hue
cvar_t* const         sightVars[3]     = {&vr_sight_hue, &vr_sight_saturation, &vr_sight_front_hue_shift};
constexpr const char* sightSet[2][3]   = {{"120", "1", "0"}, {"240", "1", "0"}};

[[nodiscard]] float hueApart(const float a, const float b)
{
    const float d = za::fabs(a - b);
    return d > 180.f ? 360.f - d : d;
}

void sightsFrame()
{
    MixedTest& t = mixedTest;
    if (t.frames == 1)
    {
        for (int s = 0; s < 2; ++s)
        {
            const Scope in(at(s));
            for (int k = 0; k < 3; ++k)
            {
                q_strlcpy(t.sightWas[s][k], sightVars[k]->string, sizeof(t.sightWas[s][k]));
                Cvar_SetQuick(sightVars[k], sightSet[s][k]);
            }
        }
        return;
    }
    if (t.frames == sightSettle)
    {
        unsigned int swaps = 0;
        int          kept = 0, keyed = 0;
        TexMgr_VariantStats(&t.sightUploads0, &swaps, &kept, &keyed);
        sights::probeStart();
        return;
    }
    if (t.frames < sightSettle + sightProbeFrames)
    {
        return;
    }
    sights::probeStop();
    const sights::ProbeResult r       = sights::probeCompare(0, 1);
    unsigned int              uploads = 0, swaps = 0;
    int                       kept = 0, keyed = 0;
    TexMgr_VariantStats(&uploads, &swaps, &kept, &keyed);
    uploads -= t.sightUploads0;
    Con_Printf(
        "%s: sights: %d skins in both views (%d one image, %d unread), %d texels differ, hue %.0f in the eyes, "
        "%.0f in the window; %u uploads, %d keyed, %d kept aside\n",
        testName,
        r.skins,
        r.same,
        r.unread,
        r.texels,
        static_cast<double>(r.hue[0]),
        static_cast<double>(r.hue[1]),
        uploads,
        keyed,
        kept);
    check(r.skins > 0 && r.unread == 0, va("a sighted skin drawn in both views, read back (%d skins)", r.skins));
    check(r.texels > 0 && hueApart(r.hue[0], sightHues[0]) < sightHueSlack,
          va("the headset's eyes draw seat 1's sights in its own colour (hue %.0f, want %.0f; %d texels differ)",
             static_cast<double>(r.hue[0]),
             static_cast<double>(sightHues[0]),
             r.texels));
    check(r.texels > 0 && hueApart(r.hue[1], sightHues[1]) < sightHueSlack,
          va("the window draws seat 2's sights in its own colour (hue %.0f, want %.0f)",
             static_cast<double>(r.hue[1]),
             static_cast<double>(sightHues[1])));
    check(r.steady, "each view bound one image of each sighted skin over the probe");
    check(uploads == 0, va("the colours swapped in, not uploaded, at every view (%u uploads over the probe)", uploads));
    for (int s = 0; s < 2; ++s)
    {
        const Scope in(at(s));
        for (int k = 0; k < 3; ++k)
        {
            Cvar_SetQuick(sightVars[k], t.sightWas[s][k]);
        }
    }
    go(Step::VrStick);
}

void testFrame()
{
    MixedTest& t = mixedTest;
    t.total++;
    tapRelease();
    if (++t.frames > giveUpFrames)
    {
        check(false, va("timed out (step %d)", static_cast<int>(t.step)));
        finish();
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!sv.active || !signedOn(0) || t.frames < 36)
            {
                return;
            }
            if (!check(headsetUp(), "a headset session is up (the mock headset: run without -flatscreenmode)") ||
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
            if (deskJoined() != 1 || !signedOn(1) || !n1 || n1->cstate.viewentity <= 0 || !playerOf(1) || t.frames < 36)
            {
                return;
            }
            const int slot = serverSlot(1);
            check(slot > 0 && serverSlot(0) == 0, va("seat 2 joined as the desk seat in a slot of its own (%d)", slot));
            check(n1->cstate.viewentity == slot + 1,
                  va("seat 2's client views its own player (entity %d)", n1->cstate.viewentity));
            check(CL_SeatDesk() == 1 && padOf(1) < 0, "the desktop's devices drive seat 2 (no pad of its own)");
            checkModes();
            t.drawn0 = V_SeatViewOf(0)->drawnframes;
            t.drawn1 = V_SeatViewOf(1)->drawnframes;
            go(Step::View);
            return;
        }
        case Step::VrStick:
        case Step::VrSettle:
        case Step::VrHands:
        case Step::Generic:
        case Step::VrDone:
            leakFrame();
            return;
        case Step::View:
        {
            // phase 2: the window shows seat 2's own view, drawn every frame after the eyes; seat 1's still drawn (the eyes)
            if (t.frames < viewFrames)
            {
                return;
            }
            const seatview_t* v1    = V_SeatViewOf(1);
            const int         drew1 = v1->drawnframes - t.drawn1, drew0 = V_SeatViewOf(0)->drawnframes - t.drawn0;
            check(window::view() == window::View::Desk, "the window shows the desk seat's view (not the mirror)");
            check(SCR_ViewsDrawn() == 2 && SCR_SeatsDrawn() == 1,
                  va("two views drawn, no tiles (views %d, tiles %d)", SCR_ViewsDrawn(), SCR_SeatsDrawn()));
            check(drew1 >= viewFrames - 1 && drew0 >= viewFrames - 1,
                  va("both seats' views drawn every frame (seat 2 %d, seat 1 %d of %d)", drew1, drew0, viewFrames));
            vrect_t win;
            SCR_SeatWindow(&win);
            check(v1->drawnrect.width == win.width && v1->drawnrect.height == win.height,
                  va("seat 2's view fills the window (%dx%d of %dx%d)",
                     v1->drawnrect.width,
                     v1->drawnrect.height,
                     win.width,
                     win.height));
            {
                const Scope in(at(1));
                check(CL_SeatDrawn() != 0, "seat 2 counts as drawn (its world relinked, its effects fed)");
                check(VR_FlatNearPlane() > 0.f,
                      va("seat 2's view has flat play's near plane (the window's float depth: %.2f)", VR_FlatNearPlane()));
                const entity_t& me = cl_entities[cl.viewentity];
                const float     d  = glm::distance(glm::vec3{v1->drawnorg[0], v1->drawnorg[1], v1->drawnorg[2]},
                                                   glm::vec3{me.origin[0], me.origin[1], me.origin[2]});
                check(d < 64.f, va("seat 2's view is from its own player (%.1f units from it)", d));
                // deskcam: the desk seat sees from its flat body's own eye height over its
                // box's feet (vr_flat_body_height at the world scale's units), its posed head there too.
                const edict_t* p2      = playerOf(1);
                const float    feet    = p2->v.origin[2] + p2->v.mins[2];
                const float    bodyEye = units::eyeHeight() * units::metresToUnits();
                const float    viewEye = v1->drawnorg[2] - feet, headEye = hands::current().head.z - feet;
                check(za::abs(viewEye - bodyEye) < 0.5f && za::abs(headEye - bodyEye) < 0.5f,
                      va("seat 2's eyes at its body's eye height (view %.2f, head %.2f, body %.2f units over its feet; "
                         "flatplay::eyeLift %.2f)",
                         viewEye,
                         headEye,
                         bodyEye,
                         flatplay::eyeLift()));
                Key_SetBinding(testKey, "+forward"); // (seat 2's own copy of the keyboard's binds)
                Key_SetBinding(K_MOUSE1, "+attack");
            }
            Cbuf_AddText("screenshot\n"); // (the run's -Out: the window as seat 2 sees it)
            go(Step::Sights);
            return;
        }
        case Step::Sights:
            sightsFrame();
            return;
        case Step::Walk:
            if (t.frames == 2)
            {
                check(Key_SeatOf(1)->down[testKey] && !Key_SeatOf(0)->down[testKey],
                      "a desktop key is seat 2's (held there, not in seat 1)");
                check((CL_SeatInputOf(1)->forward.state & 1) && !(CL_SeatInputOf(0)->forward.state & 1),
                      "its bind ran as seat 2 (+forward held by seat 2, not seat 1)");
            }
            if (t.frames < walkFrames)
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
            if (t.frames < 3)
            {
                return;
            }
            {
                const float d1   = turned(seatYaw(1), t.yaw1);
                const float d0   = turned(seatYaw(0), t.yaw0);
                float       fov1 = 0.f;
                {
                    const Scope in(at(1));
                    fov1 = r_refdef.basefov;
                }
                check(d1 > 1.f, va("the mouse turned seat 2 (%.1f degrees; its view's base fov %.1f)", d1, fov1));
                check(d0 < 0.5f, va("the mouse left seat 1 alone (%.2f degrees)", d0));
                check(!Key_SeatOf(1)->down[testKey], "the desktop key let go in seat 2");
            }
            {
                // nameicons: each seat's control scheme (its marker's icon on the other's screen), at the server too
                int scheme[2]{};
                for (int s = 0; s < 2; s++)
                {
                    const Scope in(at(s));
                    scheme[s] = playerscheme::current();
                }
                check(scheme[0] == playerscheme::Headset && scheme[1] == playerscheme::KeyboardMouse &&
                          playerscheme::schemeByte(serverSlot(0)) == scheme[0] &&
                          playerscheme::schemeByte(serverSlot(1)) == scheme[1],
                      va("seat 1's control scheme the headset, the desk seat's keyboard and mouse (%s, %s; the server's "
                         "%s, %s)",
                         playerscheme::name(scheme[0]),
                         playerscheme::name(scheme[1]),
                         playerscheme::name(playerscheme::schemeByte(serverSlot(0))),
                         playerscheme::name(playerscheme::schemeByte(serverSlot(1)))));
            }
            Cbuf_AddText("screenshot\n"); // (later: its visor booted, after its walk and turn)
            IN_MockPad(testPad, true);
            check(IN_PadSeat(testPad) == 1,
                  va("a spare controller drives seat 2 (pad 1 drives seat %d)", IN_PadSeat(testPad) + 1));
            IN_MockPad(testPad, false);
            {
                // phase 3: a nail gun laid at seat 2's feet (the map's spawn function: an item as any)
                edict_t* p1 = playerOf(1);
                t.items0    = static_cast<int>(playerOf(0)->v.items);
                const glm::vec3 feet{p1->v.origin[0], p1->v.origin[1], p1->v.origin[2] + p1->v.mins[2] + 1.f};
                check(box3d::spawnClass("weapon_nailgun", feet, glm::vec3{0.f}) != nullptr,
                      "a nail gun laid at seat 2's feet");
            }
            go(Step::Pickup);
            return;
        case Step::Pickup:
        {
            edict_t* p1 = playerOf(1);
            if (!(static_cast<int>(p1->v.items) & IT_NAILGUN))
            {
                return;
            }
            check(true,
                  va("seat 2 took the nail gun, walked over (%d frames; in its hand: weapon %.0f)", t.frames, p1->v.weapon));
            check(static_cast<int>(playerOf(0)->v.items) == t.items0, "seat 1's items kept");
            t.weapon1 = p1->v.weapon;
            go(Step::Switch);
            return;
        }
        case Step::Switch:
        {
            // flat play's holsters (vr_flat_holsters, on: the weapon keys do nothing then): its holster menu's R on a holster
            // (impulse 62 + 3i: that holster and the right hand trade) takes another weapon, then the nail gun back the same way
            edict_t* p1 = playerOf(1);
            if (t.want == 0.f)
            {
                if (t.frames < 2)
                {
                    return;
                }
                const float avoid = t.changes == 0 ? p1->v.weapon : -1.f;
                const float seek  = t.changes == 0 ? -1.f : nailgunWid;
                int         slot  = -1;
                float       wid   = 0.f;
                {
                    const Scope in(at(1));
                    for (int i = 0; i < flatholster::holsterSlots && slot < 0; i++)
                    {
                        const float w = static_cast<float>(cl.stats[protocol::STAT_QVR_HOLSTERWEAPON0 + i]);
                        if (w > 0.f && w != avoid && (seek < 0.f || w == seek))
                        {
                            slot = i;
                            wid  = w;
                        }
                    }
                }
                if (!check(slot >= 0,
                           va("seat 2's holsters hold %s (its client's holster stats)",
                              t.changes == 0 ? "another weapon" : "the nail gun")))
                {
                    finish();
                    return;
                }
                t.want = wid;
                t.presses++;
                Cbuf_AddText(va("seat 2 impulse %d\n", 62 + 3 * slot));
                return;
            }
            if (p1->v.weapon != t.want)
            {
                return;
            }
            if (t.changes == 0)
            {
                check(true,
                      va("seat 2's holster menu's R took weapon %.0f into its hand (the nail gun holstered)", t.want));
                t.changes = 1;
                t.want    = 0.f;
                go(Step::Switch);
                return;
            }
            if (t.frames < switchFrames)
            {
                return; // (its raise: it fires once up)
            }
            int items = 0;
            {
                const Scope in(at(1));
                items = cl.items;
            }
            check((items & IT_NAILGUN) != 0, va("seat 2's client has the nail gun (items %d)", items));
            check(true, "seat 2's holster menu brought the nail gun back to its hand");
            t.nails1 = p1->v.ammo_nails;
            t.clip1  = clipOf(p1);
            t.ammo0  = playerOf(0)->v.ammo_shells + playerOf(0)->v.ammo_nails;
            pushMouseButton(true);
            go(Step::Fire);
            return;
        }
        case Step::Fire:
        {
            edict_t* p1 = playerOf(1);
            if (t.frames == 2)
            {
                check(Key_SeatOf(1)->down[K_MOUSE1] && !Key_SeatOf(0)->down[K_MOUSE1] &&
                          (CL_SeatInputOf(1)->attack.state & 1) && !(CL_SeatInputOf(0)->attack.state & 1),
                      "the desktop's mouse button is seat 2's (+attack held by seat 2, not seat 1)");
            }
            const int c = clipOf(p1);
            if (p1->v.ammo_nails > t.nails1 - 3.f && (t.clip1 <= 0 || c > t.clip1 - 3))
            {
                return;
            }
            pushMouseButton(false);
            check(true,
                  va("seat 2 fired the nail gun (nails %.0f -> %.0f, magazine %d -> %d)", t.nails1, p1->v.ammo_nails, t.clip1, c));
            check(playerOf(0)->v.ammo_shells + playerOf(0)->v.ammo_nails == t.ammo0, "seat 1's ammo kept");
            go(Step::Reload);
            return;
        }
        case Step::Reload:
        {
            // R held on the desktop a few frames (flat play's reload key, polled each frame)
            edict_t* p1 = playerOf(1);
            if (t.frames == 4)
            {
                t.clip1 = clipOf(p1);
                pushKeyCode(SDL_SCANCODE_R, SDLK_r, true);
            }
            if (t.frames == 8)
            {
                check(Key_SeatOf(1)->down['r'] && !Key_SeatOf(0)->down['r'], "the desktop's R held by seat 2, not seat 1");
                pushKeyCode(SDL_SCANCODE_R, SDLK_r, false);
            }
            const int c = clipOf(p1);
            if (t.frames <= 8 || c <= t.clip1)
            {
                return;
            }
            check(true,
                  va("R on the desktop reloaded seat 2's nail gun (magazine %d -> %d, %d frames)", t.clip1, c, t.frames));
            t.health0 = playerOf(0)->v.health;
            t.health1 = p1->v.health;
            Cbuf_AddText(va("vr_hurt 10 %d\n", serverSlot(1)));
            go(Step::Hurt);
            return;
        }
        case Step::Hurt:
        {
            edict_t* p1    = playerOf(1);
            int      shown = 0;
            float    flash = 0.f;
            bool     flinch[2]{false, false}; // hitflinch: each seat's hands knocked by a hit (painknock::knocked)
            bool     blood[2]{false, false};  // bloodseat: a hit's blood on each seat's screen (blood::hitShown)
            for (int s = 0; s < 2; s++)
            {
                const Scope in(at(s));
                flinch[s] = painknock::knocked();
                blood[s]  = blood::hitShown();
                if (s == 1)
                {
                    shown = cl.stats[STAT_HEALTH];
                    flash = static_cast<float>(cl.cshifts[CSHIFT_DAMAGE].percent);
                }
            }
            if (p1->v.health >= t.health1 || static_cast<float>(shown) >= t.health1)
            {
                return;
            }
            check(true,
                  va("seat 2 took the damage (health %.0f -> %.0f; its client shows %d)", t.health1, p1->v.health, shown));
            check(flash > 0.f, va("seat 2's view flashes for it (its damage tint %.0f)", flash));
            check(flinch[1] && !flinch[0],
                  va("seat 2's hands flinch, seat 1's in the headset don't (flinch %d %d)",
                     flinch[0] ? 1 : 0,
                     flinch[1] ? 1 : 0));
            check(blood[1] && !blood[0],
                  va("seat 2's screen bleeds, seat 1's in the headset doesn't (blood %d %d)",
                     blood[0] ? 1 : 0,
                     blood[1] ? 1 : 0));
            check(playerOf(0)->v.health == t.health0, va("seat 1's health kept (%.0f)", playerOf(0)->v.health));
            // (phase 4) the headset player's turn: he fires with the mock controller's trigger
            t.shells0 = playerOf(0)->v.ammo_shells;
            t.clip0   = clipOf(playerOf(0));
            t.nails1  = p1->v.ammo_nails;
            t.clip1   = clipOf(p1);
            // (as the VR firing tests do: the main hand's grip held, a shotgun given into it (impulse 154, a frame
            // after the grip: MP_PLAN.md), then the trigger pulled with +attack in its scope)
            Cbuf_AddText("vr_mock_button main grip 1\n");
            go(Step::HeadFire);
            return;
        }
        case Step::HeadFire:
        {
            edict_t* p0 = playerOf(0);
            if (t.frames == 3)
            {
                Cbuf_AddText("seat 1 impulse 154\n");
            }
            if (t.frames == 36)
            {
                t.shells0 = p0->v.ammo_shells;
                t.clip0   = clipOf(p0);
                Cbuf_AddText("seat 1 +attack\nvr_mock_button main trigger 1\n");
            }
            if (t.frames <= 36)
            {
                return;
            }
            const int  c0    = clipOf(p0);
            const bool fired = p0->v.ammo_shells < t.shells0 || (t.clip0 >= 0 && c0 >= 0 && c0 < t.clip0);
            if (!fired && t.frames < 324)
            {
                return;
            }
            Cbuf_AddText("vr_mock_button main trigger 0\nseat 1 -attack\nvr_mock_button main grip 0\n");
            check(fired,
                  va("seat 1 fired in the headset (shells %.0f -> %.0f, magazine %d -> %d, weapon %.0f)",
                     t.shells0,
                     p0->v.ammo_shells,
                     t.clip0,
                     c0,
                     p0->v.weapon));
            check(playerOf(1)->v.ammo_nails == t.nails1 && clipOf(playerOf(1)) == t.clip1, "seat 2's ammo kept");
            t.health0 = p0->v.health;
            t.health1 = playerOf(1)->v.health;
            Cbuf_AddText("vr_hurt 10 0\n");
            go(Step::HeadHurt);
            return;
        }
        case Step::HeadHurt:
        {
            // (hitflinch: its client told of the hit too -- its health shown lower -- before the hands are judged)
            int  shown = 0;
            bool flinch[2]{false, false};
            bool blood[2]{false, false};
            for (int s = 0; s < 2; s++)
            {
                const Scope in(at(s));
                flinch[s] = painknock::knocked();
                blood[s]  = blood::hitShown();
                if (s == 0)
                {
                    shown = cl.stats[STAT_HEALTH];
                }
            }
            if (playerOf(0)->v.health >= t.health0 || static_cast<float>(shown) >= t.health0)
            {
                return;
            }
            check(true, va("seat 1 took the damage (health %.0f -> %.0f)", t.health0, playerOf(0)->v.health));
            check(playerOf(1)->v.health == t.health1, va("seat 2's health kept (%.0f)", playerOf(1)->v.health));
            check(flinch[0] && !flinch[1],
                  va("seat 1's hands flinch in the headset, seat 2's don't (flinch %d %d)",
                     flinch[0] ? 1 : 0,
                     flinch[1] ? 1 : 0));
            check(blood[0] && !blood[1],
                  va("seat 1's eyes bleed in the headset, seat 2's screen doesn't (blood %d %d)",
                     blood[0] ? 1 : 0,
                     blood[1] ? 1 : 0));
            go(Step::Tools);
            return;
        }
        case Step::Tools:
        {
            // (the toolgun's Cheats page runs its command as the menu's seat: `seat 2 god 1` is that path's command)
            const auto godded = [](const int s) { return (static_cast<int>(playerOf(s)->v.flags) & FL_GODMODE) != 0; };
            if (t.frames == 1)
            {
                edict_t* own[2] = {nullptr, nullptr};
                for (int s = 0; s < 2; s++)
                {
                    const Scope in(at(s));
                    own[s] = progs::seatPlayer();
                }
                check(own[0] == playerOf(0) && own[1] == playerOf(1),
                      "each seat's tools ask its own player (seat 1's scope: seat 1's, seat 2's: seat 2's)");
                check(!godded(0) && !godded(1), "neither player in god mode yet");
                Cbuf_AddText(
                    "seat 2 god 1\nseat 2 vr_weaponstudio_open\nseat 2 vr_rigstudio\nseat 2 vr_reloadstudio open\n"
                    "seat 2 vr_armourstudio_window open\n");
                return;
            }
            if (t.mark == 0)
            {
                if (!godded(1))
                {
                    return;
                }
                check(!godded(0), "the god cheat run as seat 2 gods seat 2 only (seat 1 not)");
                {
                    const Scope in(at(1));
                    check(progs::seatPlayer() == playerOf(1) && godded(1),
                          "seat 2's scope reads its own god mode on (the toolgun Cheats page's source)");
                }
                check(!weaponstudio::active() && !rigstudio::active() && !reloadstudio::open(),
                      "the studios (seat 1's dev tools) stay shut when seat 2 asks");
                Cbuf_AddText("seat 2 god 0\n");
                t.mark = 1;
                return;
            }
            if (godded(1))
            {
                return;
            }
            check(!godded(0), "seat 2's god mode off again, seat 1's untouched");
            t.mark = 0;
            go(Step::Audio);
            return;
        }
        case Step::Audio:
            audioFrame();
            return;
        case Step::AudioCost:
            audioCostFrame();
            return;
        case Step::MenuOpen:
            if (t.frames == 3)
            {
                check(keyDestOf(1) == key_menu && destOf(1) == key_menu && m_state != m_none,
                      va("Escape on the desktop opened seat 2's own menu (its key_dest %d, menu %d)",
                         static_cast<int>(keyDestOf(1)),
                         static_cast<int>(m_state)));
                check(keyDestOf(0) == key_game && destOf(0) == key_game && key_dest == key_game,
                      "seat 1's keys still go to its game (its key_dest the game's)");
                check(VR_MenuSeat() == 0 && !VR_SeatMenusPause(), "seat 1's scope has no menu, the game not held");
                VectorCopy(playerOf(0)->v.origin, t.start0);
                t.svTime = sv.qcvm.time;
                Cbuf_AddText("seat 1 +forward\n");
                t.walking = true;
            }
            if (t.frames < 3 + walkFrames)
            {
                return;
            }
            {
                const float d0 = flatDistance(playerOf(0)->v.origin, t.start0);
                check(sv.qcvm.time > t.svTime + 0.5,
                      va("the game runs on under seat 2's menu (%.2f s)", sv.qcvm.time - t.svTime));
                check(d0 > 16.f, va("seat 1 walks on while seat 2's menu is open (%.1f units)", d0));
                check(menuTileDraws() > t.menuDraws + walkFrames / 2,
                      va("seat 2's menu drawn in its own view (%d frames)", menuTileDraws() - t.menuDraws));
            }
            Cbuf_AddText("seat 1 -forward\nscreenshot\n"); // (the window: seat 2's menu over its view)
            t.walking = false;
            tapKey(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE);
            go(Step::MenuClose);
            return;
        case Step::MenuClose:
            if (t.frames < 3)
            {
                return;
            }
            check(keyDestOf(1) == key_game && m_state == m_none, "Escape again shut seat 2's menu");
            t.conDraws = SCR_DeskConsoleDraws();
            Cbuf_AddText("seat 2 toggleconsole\n");
            go(Step::Console);
            return;
        case Step::Console:
            if (t.frames == 12)
            {
                check(keyDestOf(1) == key_console && keyDestOf(0) == key_game,
                      va("seat 2's console down, seat 1's game (key_dest %d, %d)",
                         static_cast<int>(keyDestOf(1)),
                         static_cast<int>(keyDestOf(0))));
                check(SCR_DeskConsoleDraws() > t.conDraws,
                      va("seat 2's console drawn in its own view (%d frames)", SCR_DeskConsoleDraws() - t.conDraws));
                Cbuf_AddText("toggleconsole\n"); // (seat 1's: refused while seat 2's is down, one console)
                Cbuf_AddText("screenshot\n");
            }
            if (t.frames == 14)
            {
                check(keyDestOf(0) == key_game && keyDestOf(1) == key_console,
                      "seat 1's toggleconsole waits for seat 2's console (one console)");
                Cbuf_AddText("seat 2 toggleconsole\n");
            }
            if (t.frames < 17)
            {
                return;
            }
            check(keyDestOf(1) == key_game, "seat 2's console up again");
            tapKey(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE);
            go(Step::Quit);
            return;
        case Step::Quit:
            // its menu's Quit: "Leave the game, player 2?", Enter on Leave
            if (t.frames == 3)
            {
                check(keyDestOf(1) == key_menu,
                      va("seat 2's menu open again (key_dest %d, menu %d)",
                         static_cast<int>(keyDestOf(1)),
                         static_cast<int>(m_state)));
                Cbuf_AddText("seat 2 menu_quit\n");
            }
            if (t.frames < 6)
            {
                return;
            }
            check(m_state == m_confirm && keyDestOf(1) == key_menu,
                  va("its Quit asks first (menu %d)", static_cast<int>(m_state)));
            tapKey(SDL_SCANCODE_RETURN, SDLK_RETURN);
            go(Step::WaitLeave);
            return;
        case Step::WaitLeave:
            if (deskJoined() >= 0 || plays(1) ||
                serverSlot(1) >= 0) // (the server lets its slot go as it reads the disconnect)
            {
                return;
            }
            check(CL_SeatDesk() == 0 && inPlay() == 1,
                  va("seat 2 left by its menu's Leave, its slot freed (desk %d, %d in play)", CL_SeatDesk(), inPlay()));
            check(vr_coop_flatseat.value == 0.f, "its Leave turned the opt-in off (it does not join again)");
            check(key_dest == key_game && m_state == m_none,
                  va("seat 1's keys its game's, no menu left open (key_dest %d, menu %d)",
                     static_cast<int>(key_dest),
                     static_cast<int>(m_state)));
            check(vrActive() && flatplay::active() == false, "seat 1 still in the headset");
            pushKey(true);
            go(Step::KeyBack);
            return;
        case Step::KeyBack:
            if (t.frames < 2)
            {
                return;
            }
            check(Key_SeatOf(0)->down[testKey] && !Key_SeatOf(1)->down[testKey], "the desktop's key is seat 1's again");
            // (phase 4) the other way out: the opt-in (the Debug menu's toggle) on again, then off
            pushKey(false);
            Cvar_SetQuick(&vr_coop_flatseat, "1");
            go(Step::Rejoin);
            return;
        case Step::Rejoin:
            if (deskJoined() != 1 || !signedOn(1) || !playerOf(1) || t.frames < 36)
            {
                return;
            }
            check(serverSlot(1) > 0 && CL_SeatDesk() == 1,
                  va("vr_coop_flatseat 1 again: seat 2 back in (slot %d)", serverSlot(1)));
            Cvar_SetQuick(&vr_coop_flatseat, "0");
            go(Step::OffLeave);
            return;
        case Step::OffLeave:
            if (deskJoined() >= 0 || plays(1) || serverSlot(1) >= 0)
            {
                return;
            }
            check(CL_SeatDesk() == 0 && inPlay() == 1 && deskaudio::mode() == deskaudio::None,
                  va("vr_coop_flatseat 0: seat 2 left, its slot freed, his sound with him (desk %d, %d in play)",
                     CL_SeatDesk(),
                     inPlay()));
            check(vrActive() && !flatplay::active() && key_dest == key_game,
                  "seat 1 still in the headset, its keys its game's");
            pushKey(true);
            go(Step::KeyBack2);
            return;
        case Step::KeyBack2:
            if (t.frames < 2)
            {
                return;
            }
            check(Key_SeatOf(0)->down[testKey] && !Key_SeatOf(1)->down[testKey],
                  "the desktop's key is seat 1's again (after the opt-in's leave)");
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
    if (mixedTest.step != Step::Off)
    {
        testFrame();
    }
}

void registerMixedCommands()
{
    Cmd_AddCommand("vr_seat_mixed_test", mixedTest_f);
}

} // namespace qvr::seat
