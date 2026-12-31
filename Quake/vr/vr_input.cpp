#include "vr_cheats.hpp"
#include "vr_protocol.hpp"
// vr_input.cpp -- controller input: keys, locomotion, turning, haptics.
//
// Controller buttons are Quake keys, so everything they do comes from bindings (defaults in
// quakevr/default.cfg) and can be rebound -- with aliases -- from the console or the bindings
// menu. They reuse Ironwail's gamepad keys: the main hand (always the right controller)
// is the "right" half of a gamepad (RT, RB, A, B, RS), the off hand the "left" half (LT, LB, X,
// Y, LS). Menus understand these keys already.
//
// The left stick moves (analog, see VR_AdjustMove; vr_stick_swap 1: the right one,
// hands::moveHand); the other stick turns, and pushed up or down it is DPAD UP/DOWN. In
// menus the moving stick is the DPAD; the turning one
// only scrolls a page with a scrollbar or is DPAD UP/DOWN (never left/right: it doesn't change
// settings); the menu button closes the menu from any page.

#include "vr_seat_observations.hpp"
#include "vr_svstatus.hpp"
#include "vr_local_motion_client.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <stdlib.h>
#include "vr_animrec.hpp"
#include "vr_testkit.hpp"
#include "vr_bullettime.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_menu.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_chainsaw.hpp"
#include "vr_magholster.hpp"
#include "vr_armrun.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_version.h"
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "menu.h"
#include "host.h"
#include "Zancle/Math/Atan2.hpp"
#include "vr_backend.hpp"
#include "vr_hands.hpp"
#include "vr_gunsfx.hpp"
#include "vr_input.hpp"
#include "vr_player_controls.hpp"
#include "vr_client.hpp"
#include "vr_doom.hpp"
#include "vr_main.hpp"
#include "vr_menuui.hpp"
#include "vr_vkeyboard.hpp"
#include "vr_motion.hpp"
#include "vr_holstersetup.hpp"
#include "vr_floorcal.hpp"
#include "vr_poserec.hpp"
#include "vr_barrelmask.hpp"
#include "vr_humlook.hpp"
#include "vr_bladeedit.hpp"
#include "vr_poselive.hpp"
#include "vr_posestudio.hpp"
#include "vr_posing.hpp"
#include "vr_teleport.hpp"
#include "vr_voicenotes.hpp"
#include "vr_voicechat.hpp"
#include "vr_weaponwheel.hpp"
#include "vr_takes.hpp"
#include "vr_seated.hpp"
#include "vr_timescale.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_holsterzones.hpp"
#include "vr_toolgun.hpp"
#include "vr_arenacards.hpp"
#include "vr_worldui.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp" // (its window pausing his own walking: VR_AdjustMove below)
#include "vr_navfollow.hpp"    // (vr_nav_follow walks him: VR_AdjustMove below)
#include "vr_flycam.hpp"       // (the flatscreen fly camera has his move keys too: VR_AdjustMove below)
#include "vr_geom.hpp"
#include "vr_slide.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatplay.hpp"
#include "vr_mem.hpp"

#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Copysign.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_proto.h"
#include "vr_seat_dispatch.hpp"
extern "C" cvar_t sv_maxspeed;                              // sv_user.c: the stick's top speed fits it (moveTopSpeed)
extern "C" cvar_t sv_accelerate, sv_stopspeed, sv_friction; // sv_user.c, sv_phys.c: the stick's least speed (moveMinSpeed)

using namespace qvr;

namespace
{

// A take playing back (vr_motion_play): the controllers' key commands go ahead of whatever waits in the
// command buffer (a script's remaining commands and waits), as they run at once in the headset; else a grip
// pressed in a replay would take its weapon only after the script. In game only (menus as usual).
za::String playbackCommands;

void keyEvent(int key, bool down)
{
    if (!motion::playing() || key_dest != key_game)
    {
        Key_Event(key, down);
        return;
    }
    const bool was        = Key_Seat()->down[key] != 0;
    Key_Seat()->down[key] = down;
    const char* kb        = Key_Seat()->bindings[key];
    if (!kb || down == was)
    {
        return;
    }
    if (down)
    {
        playbackCommands += kb[0] == '+' ? za::String{va("%s %i", kb, key)} : za::String{kb};
        playbackCommands += '\n';
    }
    else if (kb[0] == '+')
    {
        playbackCommands += va("-%s %i", kb + 1, key);
        playbackCommands += '\n';
    }
}

struct ButtonKeys
{
    bool HandInput::* button;
    int               key[HAND_COUNT]; // off hand, main hand
};

constexpr ButtonKeys buttonKeys[] = {
    {&HandInput::trigger, {K_LTRIGGER, K_RTRIGGER}},
    {&HandInput::grip, {K_LSHOULDER, K_RSHOULDER}},
    {&HandInput::primary, {K_XBUTTON, K_ABUTTON}},
    {&HandInput::secondary, {K_YBUTTON, K_BBUTTON}},
    {&HandInput::stickClick, {K_LTHUMB, K_RTHUMB}},
};
constexpr int buttonKindCount = static_cast<int>(sizeof(buttonKeys) / sizeof(buttonKeys[0]));

// Swap Face Buttons (vr_button_swap; left-handed play, the brief of 2026-11-24): the face buttons and stick clicks send
// the other controller's keys (X sends ABUTTON, A sends XBUTTON, Y BBUTTON, LTHUMB's click RTHUMB...), so whatever is
// bound to A acts from X without a bind rewritten, menus and the key capture included (a key bound while swapped works
// swapped). A hand's own command run by a swapped key acts on the hand pressed (his words 2026-11-24 "Yes, follow the
// hand": a +flickreloadleft bound to XBUTTON, sent by A, flicks the right gun; `keyMirrored`, vr_client.cpp
// commandHand: the grab and flick-reload commands). Only the keys: what reads a hand's own button (the weapon wheel
// opening round the hand that held its button, the grappling hook's and the reload's bits for the gun in that hand, the
// flashlight, a voice note at the mouth, the toolgun, the posing modes) keeps the physical hand, and the settings that
// name a button or a side themselves (vr_menu_button's Y and B, vr_bullettime_trigger's and vr_crouch_button's
// left and right stick) are the physical ones, as their own rows say. The swap is latched at each press
// (`buttonSwapLatch`), so a button held while the setting changes lets go of the key it pressed (no key stuck down).
bool buttonSwapLatch[HAND_COUNT][buttonKindCount]{}; // seat-shared: the headset's controllers (one headset, one VR player)
bool keyMirrored[MAX_KEYS]{}; // seat-shared: the headset's controllers; the key's last press came from the other
                              // controller's button (input::mirroredKey)

[[nodiscard]] bool swappable(const ButtonKeys& b)
{
    return b.button == &HandInput::primary || b.button == &HandInput::secondary || b.button == &HandInput::stickClick;
}

// `b` with its keys as hand `h`'s button sends them now: swapped when it was pressed with vr_button_swap on (`down`: a
// press, latched now).
[[nodiscard]] ButtonKeys swappedKeys(const ButtonKeys& b, int h, bool down)
{
    const int kind = static_cast<int>(&b - buttonKeys);
    if (down)
    {
        buttonSwapLatch[h][kind] = vr_button_swap.value != 0.f && swappable(b);
    }
    ButtonKeys out = b;
    if (buttonSwapLatch[h][kind])
    {
        out.key[0] = b.key[1];
        out.key[1] = b.key[0];
    }
    if (down && swappable(b))
    {
        keyMirrored[out.key[h]] = buttonSwapLatch[h][kind]; // (kept till its next press: its release's command reads it)
    }
    return out;
}

// vr_debug_buttons: a controller button pressed or let go (the hand, the button, its key and what the key is bound to),
// and what took it before the game got its key (`takenBy`; nullptr: the game got it). The face buttons also drive the
// grappling hook while the game has the keys (secondaryHeld, primaryHeld: its reel and unreel).
void logButton(int h, const ButtonKeys& b, bool now, int key, const char* takenBy)
{
    if (!vr_debug_buttons.value)
    {
        return;
    }
    const char* name = b.button == &HandInput::trigger ? "trigger"
                       : b.button == &HandInput::grip  ? "grip"
                       : b.button == &HandInput::primary
                           ? (h == HAND_MAIN ? "lower face button (A)" : "lower face button (X)")
                       : b.button == &HandInput::secondary
                           ? (h == HAND_MAIN ? "upper face button (B)" : "upper face button (Y)")
                           : "stick click";
    const char* kb   = Key_Seat()->bindings[key];
    Con_Printf("VR buttons: %s hand's %s %s: key %s (bound to \"%s\")%s%s%s\n",
               h == HAND_MAIN ? "main" : "off",
               name,
               now ? "pressed" : "let go",
               Key_KeynumToString(key),
               kb ? kb : "",
               takenBy ? ", taken by " : "",
               takenBy ? takenBy : "",
               !takenBy && key_dest != key_game ? " (not in the game: no reel or unreel)" : "");
}

// A stick direction acting as a key: pressed past 0.7, released below 0.5, auto-repeating in
// menus.
struct StickKey
{
    int    key{};
    bool   down{false};
    double nextRepeat{0.0};
};

StickKey stickKeys[] = {{K_DPAD_UP}, {K_DPAD_DOWN}, {K_DPAD_LEFT}, {K_DPAD_RIGHT}};

[[nodiscard]] posing::Button posingButton(bool HandInput::* button)
{
    return button == &HandInput::trigger     ? posing::Button::Trigger
           : button == &HandInput::grip      ? posing::Button::Grip
           : button == &HandInput::primary   ? posing::Button::Primary
           : button == &HandInput::secondary ? posing::Button::Secondary
                                             : posing::Button::StickClick;
}

// The menu button is Escape: it opens and closes the menu and can never be unbound. In a menu it goes back to the game
// at once, from any page (menuui::backToGame: the menu opens again on that page); B and Y go back a page (NOTES.md
// vrfiringrange_2026-09-30_00-21-35). Waiting for a key to bind, it is Escape (the binding cancelled).
void escape()
{
    Key_Event(K_ESCAPE, true);
    Key_Event(K_ESCAPE, false);
}

InputState previous; // last frame's input

// A stick click's switch bouncing (vr_stick_click_debounce): a press within that many seconds of the click's letting go
// (or of a bounce's) is swallowed whole, its letting go too, so the game, the menu gestures and every tool see one click
// (his takes: let go, then 11-44 ms later a press of 11-33 ms; the sprint toggle switched twice, 2026-11-21). A press
// still held past the window is a press then. Before everything else reads the buttons (update), live or a take's.
struct ClickDebounce
{
    bool   held{false};      // the click as passed on
    bool   bouncing{false};  // a press being swallowed
    double releasedAt{-1e9}; // realtime the click (or its last bounce) let go
    int    bounces{0};       // swallowed so far (vr_debug_buttons, the test)
    int    presses{0};       // passed on so far (the test: its key, bound to +speed or the like)
};
ClickDebounce clickDebounce[HAND_COUNT]; // seat-shared: the headset's two controllers' switches (one headset, one VR player)

void debounceStickClicks(InputState& in)
{
    const double window = CLAMP(0.0, static_cast<double>(vr_stick_click_debounce.value), 0.25);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        ClickDebounce& d   = clickDebounce[h];
        const bool     raw = in.hands[h].stickClick;
        if (raw && !d.held)
        {
            if (realtime - d.releasedAt < window)
            {
                if (!d.bouncing)
                {
                    d.bounces++;
                    if (vr_debug_buttons.value)
                    {
                        Con_Printf("button: %s stick click bounced %.0f ms after letting go (vr_stick_click_debounce): ignored\n",
                                   h == HAND_MAIN ? "main" : "off",
                                   (realtime - d.releasedAt) * 1000.0);
                    }
                }
                d.bouncing = true;
            }
            else
            {
                d.held     = true;
                d.bouncing = false;
                d.presses++;
            }
        }
        else if (!raw && (d.held || d.bouncing))
        {
            d.held       = false;
            d.bouncing   = false;
            d.releasedAt = realtime;
        }
        in.hands[h].stickClick = d.held;
    }
}

void menuButton(int hand, bool now, bool before, const char* source)
{
    if (!now || before)
    {
        return;
    }
    const bool closes = key_dest == key_menu && m_state != m_none && !M_WaitingForKeyBinding();
    if (vr_debug_buttons.value)
    {
        Con_Printf("VR buttons: %s hand's %s: %s\n",
                   hand == HAND_MAIN ? "main" : "off",
                   source,
                   closes                 ? "closes the menu"
                   : key_dest == key_game ? "opens the menu"
                                          : "Escape");
    }
    if (closes)
    {
        menuui::backToGame(hand);
    }
    else
    {
        escape();
    }
}

// vr_menu_button: the menu without the controller's menu button, which some controllers and runtimes never pass on (a
// player's Pico Neo 3 under SteamVR). Each way is a press of the menu button (menuButton, and the posing mode's): it
// opens the menu, or closes it from any page.
// - 1 and up: both stick clicks together, the second within chordWindow of the first (or in the same frame). That second
//   click (press and release) is the menu's: the game never gets it. The first went to the game as ever (+speed or
//   vr_kick, or bullet time's stick).
// - 2: or Y (the off hand's upper button) held holdSeconds in the game; 3: B (the main hand's) so. The press reached the
//   game first (a weapon switch), as a tap must not wait.
// - 4: or Y pressed: Y is taken whole (press and release), before the posing mode, the toolgun or a voice note.
// Never while a take plays back (vr_motion_play: its sticks are the take's).
constexpr double chordWindow = 0.3;
constexpr double holdSeconds = 0.8;

struct MenuGestures
{
    double      stickDown[HAND_COUNT]{};  // when each stick click went down (realtime)
    bool        stickTaken[HAND_COUNT]{}; // that stick click is the chord's (its release goes nowhere either)
    bool        yTaken{false};            // vr_menu_button 4: Y held as the menu
    double      holdSince{-1.0};          // vr_menu_button 2, 3: the held button's press in the game (-1: none)
    bool        holdDone{false};          // this hold has opened the menu, or began outside the game
    bool        press[HAND_COUNT]{};      // this frame: a gesture pressed the menu with this hand
    const char* source[HAND_COUNT]{};     // ... which (vr_debug_buttons)
    bool        menuWas[HAND_COUNT]{};    // last frame's menu press, the button's or a gesture's
};
MenuGestures menuGestures;

[[nodiscard]] int menuButtonMode()
{
    return motion::playing() ? 0 : CLAMP(0, static_cast<int>(vr_menu_button.value), 4);
}

// A button of hand `h` changed (`now`): true when a menu gesture takes it (the game never gets it).
[[nodiscard]] bool menuGestureButton(const InputState& in, int h, bool HandInput::* button, bool now)
{
    MenuGestures& g    = menuGestures;
    const int     mode = menuButtonMode();
    if (button == &HandInput::stickClick)
    {
        const int o = 1 - h;
        if (!now)
        {
            const bool taken = g.stickTaken[h];
            g.stickTaken[h]  = false;
            return taken;
        }
        g.stickDown[h] = realtime;
        if (g.stickTaken[h])
        {
            return true; // (the chord's other click, in the same frame)
        }
        const bool otherHeld = in.hands[o].stickClick && !g.stickTaken[o];
        const bool otherJust = otherHeld && (!previous.hands[o].stickClick || realtime - g.stickDown[o] <= chordWindow);
        if (mode < 1 || !otherJust)
        {
            return false;
        }
        g.stickTaken[h] = true;
        if (!previous.hands[o].stickClick)
        {
            g.stickTaken[o] = true; // (both in this frame: the other's press, still to come, is the chord's too)
        }
        g.press[h]  = true;
        g.source[h] = "both sticks clicked";
        flatkick::cancelPress(
            chordWindow); // (vrkick2: the right stick's click clicked first kicked: not when it was the menu's)
        return true;
    }
    if (button == &HandInput::secondary && h == HAND_OFF)
    {
        if (now && mode == 4)
        {
            g.yTaken    = true;
            g.press[h]  = true;
            g.source[h] = "Y (vr_menu_button 4)";
            return true;
        }
        if (!now && g.yTaken)
        {
            g.yTaken = false;
            return true;
        }
    }
    return false;
}

// Once a frame, before the buttons: vr_menu_button 2 and 3, Y or B held in the game (as the game got it: not a voice
// note's, the flashlight's, the posing mode's...).
void menuHold(const bool secondaryDown[HAND_COUNT])
{
    MenuGestures& g    = menuGestures;
    const int     mode = menuButtonMode();
    const int     h    = mode == 2 ? HAND_OFF : HAND_MAIN;
    if ((mode != 2 && mode != 3) || !secondaryDown[h])
    {
        g.holdSince = -1.0;
        g.holdDone  = false;
        return;
    }
    if (g.holdSince < 0.0)
    {
        g.holdSince = realtime;
        g.holdDone  = key_dest != key_game; // (a hold that began in a menu: B and Y go back a page there)
    }
    if (!g.holdDone && key_dest == key_game && realtime - g.holdSince >= holdSeconds)
    {
        g.holdDone  = true;
        g.press[h]  = true;
        g.source[h] = h == HAND_OFF ? "Y held" : "B held";
    }
}

// The main hand's stick scrolls the menu page (menuui::scrollStick) from when it is pushed on a
// page that scrolls until it is let go back to the middle.
bool mainStickScrolls = false;

// Each hand's upper face button (B/Y) held, as a key the game got (not taken by the posing mode, a voice note or the
// flashlight): the grappling hook reels while it is (secondaryHeld, sent to the QC with the move).
bool secondaryDown[HAND_COUNT] = {};
// And the lower one (A/X): the hook unreels while it is (primaryHeld).
bool primaryDown[HAND_COUNT] = {};

glm::vec2 moveAxes{0.f};

// Smooth + Teleport (vr_teleport_enabled 2; vr_teleport.cpp; archive/ROUND24.md "Teleport and smooth locomotion together"): the
// turning stick pushed forward aims a teleport with its hand, back to the middle lands, pulled back cancels. Its left and
// right still turn, never while it aims nor until it is back in the middle after a cancel; the moving stick doesn't walk
// while it aims; a push that began as a turn never becomes an aim. Swimming, its forward swims up as ever (+moveup).
struct TeleportStick
{
    bool armed{false}; // back in the middle since the last turn or aim: a push forward may aim
    bool aiming{false};
    bool settling{false}; // cancelled: the stick is the teleport's until back in the middle
    bool ran{false};      // routeSticks's walking branch ran this frame
};
struct TurnState
{
    TeleportStick teleport;
    bool          snapTurnArmed{true};
};
seat::PerSeat<TurnState, seat::Lifetime::Client, seat::Replication::Local> turnStates{"turning stick"};

// The comfort vignette (vr_comfort_vignette): how much the sticks move and turn you now (0 .. 1, eased), this frame's
// smooth turn (0 .. 1), and the seconds left of a snap turn's pulse.
struct ComfortMotion
{
    float amount{0.f};
    float turn{0.f};
    float snapPulse{0.f};
};
ComfortMotion comfortMotion;

struct PendingHaptic
{
    double time;
    int    hand;
    float  seconds;
    float  frequency;
    float  amplitude;
};

// seatlocal: the buzzes due on the current seat's own controllers (seat::Part::Haptics): the server's QVR_SVC_HAPTIC goes
// to one player, read by his seat's client; played by the seat whose controllers they are (a headset plays seat 1).
struct SeatHaptics
{
    za::Vector<PendingHaptic> pending;
};
[[nodiscard]] za::Vector<PendingHaptic>& pendingHapticsNow()
{
    return seat::part<SeatHaptics>(seat::current(), seat::Part::Haptics).pending;
}

[[nodiscard]] float deadzone(float v)
{
    const float dz = CLAMP(0.f, vr_deadzone.value / 100.f, 0.9f);
    if (za::fabs(v) < dz)
    {
        return 0.f;
    }
    return (v - za::copysign(dz, v)) / (1.f - dz);
}

// vr_move_snap: a stick's direction within that many degrees of an axis (straight ahead, back, a side) exactly on it,
// the rest of the 45 degrees to the diagonal spread over what is left: no jump, the diagonals stay, the length is kept.
[[nodiscard]] glm::vec2 moveSnap(glm::vec2 stick)
{
    const float snap = CLAMP(0.f, vr_move_snap.value, 40.f);
    if (snap <= 0.f)
    {
        return stick;
    }
    const float deg  = glm::degrees(za::atan2(stick.x, stick.y));
    const float axis = 90.f * glm::floor(deg / 90.f + 0.5f);
    const float off  = deg - axis;
    const float away = za::fabs(off);
    const float kept = away <= snap ? 0.f : za::copysign((away - snap) * 45.f / (45.f - snap), off);
    if (kept == 0.f)
    {
        // (Exactly: a straight push's side part is 0, not a float's cosine of 90 degrees.)
        const float len     = glm::length(stick);
        const int   quarter = static_cast<int>(axis / 90.f);
        return quarter == 0    ? glm::vec2{0.f, len}
               : quarter == 1  ? glm::vec2{len, 0.f}
               : quarter == -1 ? glm::vec2{-len, 0.f}
                               : glm::vec2{0.f, -len};
    }
    const float rad = glm::radians(axis + kept);
    return glm::length(stick) * glm::vec2{glm::sin(rad), glm::cos(rad)};
}

// Thumbstick locomotion (archive/ROUND22.md "Thumbstick locomotion response"). The moving stick's radial deadzone: the
// push's length past vr_deadzone (inner, %) up to 1 - vr_deadzone_outer (%) rescaled onto 0..1 (just past the inner one
// starts from 0; the last outer % is full), its direction kept: a diagonal as a straight push, and a push longer than 1
// (some sticks' corners) as 1. The menus' and turning's per-axis deadzone() stays.
[[nodiscard]] glm::vec2 moveStick(glm::vec2 stick)
{
    const float inner = CLAMP(0.f, vr_deadzone.value / 100.f, 0.9f);
    const float outer = CLAMP(0.f, vr_deadzone_outer.value / 100.f, 0.95f - inner);
    const float len   = glm::length(stick);
    if (!(len > inner)) // (NaN too)
    {
        return glm::vec2{0.f};
    }
    const float m = za::min(1.f, (len - inner) / (1.f - inner - outer));
    return moveSnap(stick) * (m / len);
}

// vr_move_hold: a full push kept as the thumb slips off it (his thumb held hard forward, 2026-11-02: 0.55..0.75 for a
// tenth of a second about three times a second, each a run up to 28% slower for a moment). It stays full for
// vr_move_hold seconds, then falls to the push at moveHoldFall a second; under moveHoldLeast (letting go, creeping) it
// follows at once. A push that never was full follows at once too: slow walking answers as ever.
constexpr float moveHoldFall  = 4.f;
constexpr float moveHoldLeast = 0.25f;
constexpr float moveHoldFull  = 0.999f;
struct MoveHold
{
    float push{0.f};
    float left{0.f};
};
MoveHold moveHeld;

[[nodiscard]] glm::vec2 moveHold(glm::vec2 axes, float dt)
{
    MoveHold&   h    = moveHeld;
    const float m    = glm::length(axes);
    const float hold = vr_move_hold.value;
    if (hold <= 0.f || m < moveHoldLeast)
    {
        h = MoveHold{m, 0.f};
        return axes;
    }
    if (m >= moveHoldFull)
    {
        h = MoveHold{1.f, hold};
        return axes;
    }
    if (h.push <= m)
    {
        h.push = m;
        return axes;
    }
    if (h.left > 0.f)
    {
        h.left -= dt;
    }
    else
    {
        h.push = za::max(m, h.push - moveHoldFall * dt);
    }
    return axes * (h.push / m);
}

// The stick's push (moveStick's length, 0..1) on the response curve (vr_move_curve: its power; 1 linear).
[[nodiscard]] float moveCurve(float m, float power)
{
    return za::pow(CLAMP(0.f, m, 1.f), CLAMP(0.25f, power, 4.f));
}

// The speed at a full push: walking cl_forwardspeed, running that times cl_movespeedkey, neither past sv_maxspeed
// (the server's clamp: as the client knows it, the cvar, as in_sdl.c's gamepad; a listen server's own), so the
// whole travel maps onto 0..what the server gives. (Stamina's and crouching's lower clamps are the server's.)
[[nodiscard]] float moveTopSpeed(bool running)
{
    const float cap = sv_maxspeed.value > 0.f ? sv_maxspeed.value : 1e9f;
    return za::min(cl_forwardspeed.value * (running ? cl_movespeedkey.value : 1.f), cap);
}

// Walk into run (vr_move_autorun): how far walking has eased into running (0..1), rising while the push is past
// vr_move_autorun_threshold, falling under it.
constexpr float autorunRiseSeconds = 0.3f;
constexpr float autorunFallSeconds = 0.2f;
float           autorunBlend       = 0.f;

[[nodiscard]] bool autorunOn(bool running)
{
    return vr_move_autorun.value != 0.f && !running && cl_alwaysrun.value == 0.f;
}

// The least speed a push past the deadzone asks, on the ground (vr_move_min_speed): Quake's ground friction (under
// sv_stopspeed it takes sv_stopspeed * sv_friction a second) beats the acceleration (sv_accelerate times the speed
// asked, a second) under sv_stopspeed * sv_friction / sv_accelerate, 40: asked less, you stand (or creep a few units a
// second). -1 (the default) that and a tenth more, 0 none (from 0), more that. In water and the air, none (no such floor).
[[nodiscard]] float moveMinSpeed()
{
    if (!cl.onground || cl.inwater)
    {
        return 0.f;
    }
    if (vr_move_min_speed.value >= 0.f)
    {
        return vr_move_min_speed.value;
    }
    return sv_accelerate.value > 0.f ? 1.1f * sv_stopspeed.value * sv_friction.value / sv_accelerate.value : 0.f;
}

// A top speed on the curve (c, 0..1), from the least speed (floor) up: a push past the deadzone always moves you.
[[nodiscard]] float moveRamp(float top, float c, float floor)
{
    return c > 0.f && top > floor ? floor + (top - floor) * c : top * c;
}

// The stick's speed at push m (moveStick's length): running or walking, the top speed on the curve (from floor, the
// least, up: moveMinSpeed); walking with vr_move_autorun, the walk spread over 0..the threshold and eased (blend 0..1)
// into the run's.
[[nodiscard]] float moveSpeed(float m, bool running, float blend, float power, float floor = 0.f)
{
    if (!autorunOn(running))
    {
        return moveRamp(moveTopSpeed(running), moveCurve(m, power), floor);
    }
    const float threshold = CLAMP(0.1f, vr_move_autorun_threshold.value, 1.f);
    const float walk      = moveRamp(moveTopSpeed(false), moveCurve(za::min(1.f, m / threshold), power), floor);
    const float run       = moveRamp(moveTopSpeed(true), moveCurve(m, power), floor);
    return walk + (za::max(run, walk) - walk) * CLAMP(0.f, blend, 1.f);
}

// The speed button as a toggle (vr_sprint_toggle): each press switches to the other speed (VR_SpeedPressed); the
// switch ends by itself (sprintToggleFrame) when you stop after moving with it: nothing asked to move across the ground
// for sprintToggleIdleSeconds (a stick flicked through its deadzone, forward to back, keeps it; a press while standing
// waits for you to move), at death, the intermission, a new map (input::resetSprintToggle), a menu opening over the
// game (as the held buttons let go: VR_AdjustMove), or the setting's going off. The main thread's (commands, the move).
constexpr double sprintToggleIdleSeconds = 0.3;

struct SprintToggle
{
    bool   on{false};        // switched to the other speed
    bool   moved{false};     // moved across the ground since (only then does stopping end it)
    double stillSince{-1.0}; // realtime the last move ended (-1: moving, or not yet moved)
};
// (Managed: resetSprintToggle clears the signing-on seat's.)
seat::PerSeat<SprintToggle, seat::Lifetime::Managed, seat::Replication::Local> sprintToggles;
[[nodiscard]] SprintToggle&                                                    sprintToggle()
{
    return sprintToggles.get(seat::currentCtx());
}

// Once a move (VR_AdjustMove): moving, whether anything asks to move across the ground (the stick past its deadzone,
// keys, a gamepad).
void sprintToggleFrame(bool moving)
{
    SprintToggle& t = sprintToggle();
    if (vr_sprint_toggle.value == 0.f || cl.stats[STAT_HEALTH] <= 0 || cl.intermission)
    {
        t = {};
        return;
    }
    if (!t.on)
    {
        return;
    }
    if (moving)
    {
        t.moved      = true;
        t.stillSince = -1.0;
    }
    else if (t.moved && t.stillSince < 0.0)
    {
        t.stillSince = realtime;
    }
    else if (t.moved && realtime - t.stillSince >= sprintToggleIdleSeconds)
    {
        t = {};
    }
}

// The other speed by double-tapping the moving stick (vr_move_doubletap; a tester's idea, 2026-11-18): a quick push (half its
// travel past the deadzone or more, let go within vr_move_doubletap_window seconds), let go (back under a quarter of
// its travel, as moveHold's letting go), then a push the same way (within 45 degrees) within the window again: the
// Default Speed's other (running, or walking with Default Speed: Run; his ask, 2026-11-21) until the stick is let go
// again. A slow first push (walking), a long gap or a push another way is no double tap (the
// later push may begin one). It ends as the sprint toggle does too: at death, the intermission, a new map
// (input::resetSprintToggle), a menu over the game, the setting's going off. It wins over the speed button
// (VR_AdjustMove: the Default Speed's other, whatever the button says); the stick's only, not keys or a gamepad. Its own
// clock (the frames' times summed): the same at any frame rate.
constexpr float doubleTapPush    = 0.5f;    // a push: moveStick's length (0..1 past the deadzone) this much or more
constexpr float doubleTapLetGo   = 0.25f;   // let go: under this (moveHoldLeast)
constexpr float doubleTapSameWay = 0.7071f; // the second push within 45 degrees of the first (its cosine)

struct DoubleTap
{
    enum Phase
    {
        Idle,    // nothing yet
        First,   // a push held (since: its start)
        Gap,     // a quick push let go (since: its letting go)
        Running, // the second push: running until let go
    };
    Phase     phase{Idle};
    double    clock{0.0}; // the frames' times summed
    double    since{0.0};
    glm::vec2 dir{0.f}; // the first push's direction (length 1)
};
DoubleTap doubleTap;

// One frame of it: push, the moving stick (moveAxes: past its deadzone, 0..1 long), dt the frame's seconds.
void doubleTapStep(DoubleTap& t, glm::vec2 push, double dt)
{
    t.clock += dt;
    const double window = CLAMP(0.05, static_cast<double>(vr_move_doubletap_window.value), 2.0);
    const float  m      = glm::length(push);
    const bool   pushed = m >= doubleTapPush;
    const bool   letGo  = !(m >= doubleTapLetGo); // (NaN too)
    switch (t.phase)
    {
        case DoubleTap::Idle:
            if (pushed)
            {
                t = {DoubleTap::First, t.clock, t.clock, push / m};
            }
            break;
        case DoubleTap::First:
            if (letGo)
            {
                const bool quick = t.clock - t.since <= window;
                t                = {quick ? DoubleTap::Gap : DoubleTap::Idle, t.clock, t.clock, t.dir};
            }
            break;
        case DoubleTap::Gap:
            if (pushed)
            {
                const bool again = t.clock - t.since <= window && glm::dot(push / m, t.dir) >= doubleTapSameWay;
                t                = {again ? DoubleTap::Running : DoubleTap::First, t.clock, t.clock, push / m};
            }
            else if (t.clock - t.since > window)
            {
                t = {DoubleTap::Idle, t.clock, t.clock, t.dir};
            }
            break;
        case DoubleTap::Running:
            if (letGo)
            {
                t = {DoubleTap::Idle, t.clock, t.clock, t.dir};
            }
            break;
    }
}

// Once a move (VR_AdjustMove): moving, the moving stick (moveAxes; 0 under a menu).
void doubleTapFrame(glm::vec2 moving)
{
    if (vr_move_doubletap.value == 0.f || cl.stats[STAT_HEALTH] <= 0 || cl.intermission)
    {
        doubleTap = {};
        return;
    }
    doubleTapStep(doubleTap, moving, CLAMP(0.0, host_frametime, 0.1));
}

// The stick's horizontal speed last asked of the server (VR_AdjustMove; the test and vr_debug_stick).
float lastStickSpeed = 0.f;

// Whether a menu was over the game at the seat's last move (VR_AdjustMove: its opening lets the movement buttons go).
seat::PerSeat<bool, seat::Lifetime::Client, seat::Replication::Local> menuWasOver{"input menu transition"};

void stickKey(StickKey& k, float value, bool menu)
{
    constexpr double repeatDelay    = 0.4;
    constexpr double repeatInterval = 0.12;

    if (!k.down && value > 0.7f)
    {
        k.down       = true;
        k.nextRepeat = realtime + repeatDelay;
        Key_Event(k.key, true);
    }
    else if (k.down && value < 0.5f)
    {
        k.down = false;
        Key_Event(k.key, false);
    }
    else if (k.down && menu && realtime >= k.nextRepeat)
    {
        k.nextRepeat = realtime + repeatInterval;
        Key_Event(k.key, true);
    }
}

void turn(float x, bool& snapTurnArmed)
{
    if (!vr_enable_joystick_turn.value)
    {
        return;
    }

    // Snap by vr_snap_turn degrees, or turn smoothly at vr_turn_speed.
    if (vr_snap_turn.value > 0.f)
    {
        if (za::fabs(x) < 0.3f)
        {
            snapTurnArmed = true;
        }
        else if (snapTurnArmed && za::fabs(x) > 0.7f)
        {
            snapTurnArmed = false;
            hands::stickTurn(x > 0.f ? -vr_snap_turn.value : vr_snap_turn.value, true);
            comfortMotion.snapPulse = 0.3f;
        }
    }
    else if (const float v = deadzone(x); v != 0.f)
    {
        comfortMotion.turn = za::min(1.f, za::fabs(v));
        // (In slow motion at its real-time speed with vr_timescale_turn_realtime or Sandevistan.)
        hands::stickTurn(-v * static_cast<float>(host_frametime) * timescale::turnSpeedup() * 100.f * vr_turn_speed.value,
                         false);
    }
}

// A shove also closes the comfort vignette when there is no stick motion.
// Guests use the strength sent with their own movement state.
[[nodiscard]] float shoveSlide()
{
    const auto ctx = seat::currentCtx({});
    if (!svstatus::local().active)
    {
        const int movement = ctx.client().stats[protocol::STAT_QVR_MOVESTATE];
        return static_cast<float>((movement >> localmotion::shoveShift) & localmotion::shoveMax) / localmotion::shoveMax;
    }
    return za::clamp(localmotion::host().shoveSpeed(ctx.index()) / localmotion::fullShove, 0.f, 1.f);
}

// Once a frame, after the sticks: the comfort vignette's target (moving: the stick's push, or an enemy's shove sliding
// you: archive/ROUND22.md, "The vore shoves you"; turning: smooth turning's, or a snap's pulse, at once), eased in
// quickly and out more slowly.
void updateComfort()
{
    ComfortMotion& c    = comfortMotion;
    const int      mode = static_cast<int>(vr_comfort_vignette.value);
    const float    dt   = static_cast<float>(CLAMP(0.0, host_frametime, 0.1));
    // (A slide, vr_slide, moves you whatever the stick does: as a stick's full push; so does its view drop easing in
    // and out, vr_slide_camera.)
    const float slid    = slide::headsetSliding() || slide::viewDropMoving() ? 1.f : 0.f;
    const float moving  = mode == 1 || mode == 2
                              ? za::min(1.f, za::max(za::max(glm::length(moveAxes), shoveSlide()), slid))
                              : 0.f;
    const float turning = mode == 1 || mode == 3 ? za::max(c.turn, c.snapPulse > 0.f ? 1.f : 0.f) : 0.f;
    const float target  = key_dest == key_game ? za::max(moving, turning) : 0.f;
    const float tau     = target > c.amount ? 0.08f : 0.25f;
    c.amount += (target - c.amount) * za::min(1.f, dt / tau);
    if (turning > 0.f && c.snapPulse > 0.f)
    {
        c.amount = za::max(c.amount, target); // a snap is at once: so is its vignette
    }
    c.snapPulse = za::max(0.f, c.snapPulse - dt);
    c.turn      = 0.f;
}

void runHaptics()
{
    za::Vector<PendingHaptic>& pending = pendingHapticsNow();
    for (auto it = pending.begin(); it != pending.end();)
    {
        if (realtime >= it->time)
        {
            if (!gunsfx::punchOwns(it->hand)) // (a shot's own punch over its flat buzz: vr_gunsfx.cpp)
            {
                haptics::pulse(it->hand, it->seconds, it->amplitude, it->frequency);
            }
            it = pending.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

// vr_move_report [label]: Move Towards' setting, the yaws (world degrees) of what can steer, and where the player is walking.
void moveReport_f()
{
    const hands::State& s = hands::current();
    Con_Printf("move report %s: mode %d head %.1f torso %.1f left %.1f right %.1f walk %.1f speed %.0f\n",
               Cmd_Argv(1),
               static_cast<int>(vr_movement_mode.value),
               s.headAngles.y,
               s.bodyYaw,
               s.rot[HAND_OFF].y,
               s.rot[HAND_MAIN].y,
               glm::degrees(za::atan2(cl.velocity[1], cl.velocity[0])),
               za::sqrt(cl.velocity[0] * cl.velocity[0] + cl.velocity[1] * cl.velocity[1]));
}

// vr_doubletap_test (Misc/quakevr/doubletap_test.sh; archive/ROUND25.md "comfort"): the double tap's steps (doubleTapStep) fed
// pushes frame by frame at 72 a second, the window 0.3 s: two quick pushes the same way run, the stick let go ends it, a
// thumb's dip doesn't; a slow first push, a slow gap, a push another way, a push never let go between, pushes too weak:
// no run; the push another way begins a double tap of its own. Ends "vr_doubletap_test: N passed, M failed".
// vr_doubletap_test state <label>: the live one's phase and the speed last asked (the script's check with the mock stick).
constexpr int doubleTapReadyGiveUp = 1200;
int           doubleTapReadyFrames = 0;

void doubleTapTest_f()
{
    // vr_doubletap_test ready: holds the rest of the script a frame at a time until the game is on and the hands
    // tracked (at most doubleTapReadyGiveUp frames, then says so).
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "ready"))
    {
        if ((cls.signon != SIGNONS || !hands::current().valid) && doubleTapReadyFrames < doubleTapReadyGiveUp)
        {
            doubleTapReadyFrames++;
            Cbuf_InsertText("wait;vr_doubletap_test ready\n");
            return;
        }
        Con_Printf("doubletap state ready: in game %d after %d frames\n", cls.signon == SIGNONS ? 1 : 0, doubleTapReadyFrames);
        doubleTapReadyFrames = 0;
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "state"))
    {
        Con_Printf("doubletap state %s: running %d phase %d speed %.0f toggle %d presses %d bounces %d\n",
                   Cmd_Argc() > 2 ? Cmd_Argv(2) : "",
                   doubleTap.phase == DoubleTap::Running ? 1 : 0,
                   static_cast<int>(doubleTap.phase),
                   static_cast<double>(lastStickSpeed),
                   sprintToggle().on ? 1 : 0,
                   clickDebounce[HAND_OFF].presses,
                   clickDebounce[HAND_OFF].bounces + clickDebounce[HAND_MAIN].bounces);
        return;
    }
    const float window = vr_move_doubletap_window.value;
    Cvar_SetValueQuick(&vr_move_doubletap_window, 0.3f);
    struct Step
    {
        glm::vec2 push;
        int       frames;
    };
    const glm::vec2 fwd{0.f, 0.9f}, side{0.9f, 0.f}, off30{0.45f, 0.78f}, none{0.f};
    struct Case
    {
        const char* what;
        Step        steps[6];
        int         count;
        bool        runs;
    };
    const Case cases[] = {
        {"two quick pushes forward run", {{fwd, 8}, {none, 8}, {fwd, 8}}, 3, true},
        {"the stick let go ends it", {{fwd, 8}, {none, 8}, {fwd, 8}, {none, 1}}, 4, false},
        {"a thumb's dip (0.3 of the travel) keeps it", {{fwd, 8}, {none, 8}, {fwd, 8}, {fwd / 3.f, 10}, {fwd, 4}}, 5, true},
        {"the second push 30 degrees off runs", {{fwd, 8}, {none, 8}, {off30, 8}}, 3, true},
        {"a slow first push (0.42 s, walking) doesn't", {{fwd, 30}, {none, 8}, {fwd, 8}}, 3, false},
        {"a slow gap (0.42 s through the middle) doesn't", {{fwd, 8}, {none, 30}, {fwd, 8}}, 3, false},
        {"the second push another way (90 degrees) doesn't", {{fwd, 8}, {none, 8}, {side, 8}}, 3, false},
        {"... which begins its own: a third push that way runs", {{fwd, 8}, {none, 8}, {side, 8}, {none, 8}, {side, 8}}, 5, true},
        {"never let go between (0.35 of the travel) doesn't", {{fwd, 8}, {fwd * 0.39f, 8}, {fwd, 8}}, 3, false},
        {"pushes too weak (0.4) don't", {{fwd * 0.44f, 8}, {none, 8}, {fwd * 0.44f, 8}}, 3, false},
    };
    testkit::Tally tally;
    char           line[192];
    for (const Case& c : cases)
    {
        DoubleTap t;
        for (int i = 0; i < c.count; i++)
        {
            for (int f = 0; f < c.steps[i].frames; f++)
            {
                doubleTapStep(t, c.steps[i].push, 1.0 / 72.0);
            }
        }
        const bool runs = t.phase == DoubleTap::Running;
        q_snprintf(line, sizeof(line), "%s (running %d, phase %d)", c.what, runs ? 1 : 0, static_cast<int>(t.phase));
        if (tally.check(runs == c.runs, "vr_doubletap_test", line))
        {
            Con_Printf("vr_doubletap_test: PASS %s\n", line);
        }
    }
    Cvar_SetValueQuick(&vr_move_doubletap_window, window);
    tally.verdict("vr_doubletap_test");
}

// Bump when quakevr/vr_bindings.cfg changes in a way existing configs should pick up.
// 4 (vrkick2): the right stick's click kicks (vr_kick) instead of the main hand's reload (migrateRThumb).
// 5 (noreloadbtn): no reload button in VR: a key's +reloadoff/+reloadmain/+reloadleft/+reloadright bind is cleared and
// vr_stick_up 2 (the stick held up reloading) becomes 0 (migrateReloadBinds).
constexpr int bindingsVersion = 5;

// F10 was "quit" in the shipped default.cfg until the third-person toggle took it (tpcam): a saved config that still
// has the old default there gets vr_flat_tp_toggle (a player's own F10 bind is left alone).
extern "C" int Key_StringToKeynum(const char* str); // keys.c

void migrateF10()
{
    const int   n = Key_StringToKeynum("F10");
    const char* b = n >= 0 ? Key_Seat()->bindings[n] : nullptr;
    if (b && !q_strcasecmp(b, "quit"))
    {
        Key_SetBinding(n, "vr_flat_tp_toggle");
    }
}

// vrkick2 (his answer 2026-12-03 to "which button should kick in VR by default": "Right stick click"): bindings version
// 4 moved the right stick's click from +reloadmain to vr_kick. A config already at version 3 keeps all its other binds
// (vr_bindings.cfg is not run again over them): only a right stick still on the old default gets the kick; one he bound
// himself keeps its own. The main hand's reload moved to the turning stick held up (vr_stick_up 2).
void migrateRThumb()
{
    const char* b = Key_Seat()->bindings[K_RTHUMB];
    if (b && !q_strcasecmp(b, "+reloadmain"))
    {
        Key_SetBinding(K_RTHUMB, "vr_kick");
        Con_Printf("Quake VR: the right stick's click kicks now (vr_kick)\n");
    }
}

// noreloadbtn (his words 2026-12-03: "remove the reload buttons completely from VR. We want the simple reload mode to
// basically require the players to bring their weapons to their holsters to reload them, and the immersive mode should
// work as today, so there should be no manual reload button whatsoever"): bindings version 5 clears every key still
// bound to one of the gone reload commands (X's shipped +reloadoff; the keyboard's n and m, default.cfg's before): the
// key is left unbound, nothing new assigned. vr_stick_up 2 (the turning stick held up: the main hand's reload) becomes
// 0 (nothing). Every other bind stays. vr_kick_test checks it (migrationChecks).
void migrateReloadBinds()
{
    int cleared = 0;
    for (int k = 0; k < MAX_KEYS; k++)
    {
        const char* b = Key_Seat()->bindings[k];
        if (b && (!q_strcasecmp(b, "+reloadoff") || !q_strcasecmp(b, "+reloadmain") ||
                  !q_strcasecmp(b, "+reloadleft") || !q_strcasecmp(b, "+reloadright")))
        {
            Key_SetBinding(k, "");
            cleared++;
        }
    }
    const bool stickUp = vr_stick_up.value == 2.f;
    if (stickUp)
    {
        Cvar_SetValueQuick(&vr_stick_up, 0.f);
    }
    if (cleared > 0 || stickUp)
    {
        Con_Printf(
            "Quake VR: no reload button in VR any more (a gun reloads at its holster, or by hand): %d reload "
            "bind%s cleared%s\n",
            cleared,
            cleared == 1 ? "" : "s",
            stickUp ? ", Turning Stick Up set to nothing" : "");
    }
}

void checkBindings_f()
{
    migrateF10();
    takes::defaultKeys();        // the keyboard's take keys, once, where unbound (vr_takes_keys)
    voicenotes::defaultKey();    // the keyboard's voice note key (M: +voicenote), once, where unbound (vr_note_keys)
    flatplay::fillPadDefaults(); // a flat-screen gamepad's buttons, once, where the config has none (padflat)
    if (vr_bindings_version.value >= bindingsVersion)
    {
        return;
    }
    if (vr_bindings_version.value >= 3.f)
    {
        if (vr_bindings_version.value < 4.f)
        {
            migrateRThumb();
        }
        migrateReloadBinds();
        Cvar_SetValueQuick(&vr_bindings_version, static_cast<float>(bindingsVersion));
        return;
    }

    migrateReloadBinds(); // (an old config's X on +reloadoff: vr_bindings.cfg no longer binds X over it)
    Con_Printf("Quake VR: setting the controller bindings (vr_bindings.cfg)\n");
    Cbuf_InsertText("exec vr_bindings.cfg\n");
    Cvar_SetValueQuick(&vr_bindings_version, static_cast<float>(bindingsVersion));
}

// vr_bindings_reset (Debug > Logging > Restore Controller Bindings): vr_bindings.cfg again, whatever the version.
void resetBindings_f()
{
    migrateReloadBinds();
    Con_Printf("Quake VR: setting the controller bindings (vr_bindings.cfg)\n");
    Cbuf_InsertText("exec vr_bindings.cfg\n");
    Cvar_SetValueQuick(&vr_bindings_version, static_cast<float>(bindingsVersion));
}

// guardBindings' last repair, for qvr_openxr.txt (describeBindings): its log is not open yet at vr_startgame.
char bindingsRepair[256];

[[nodiscard]] bool bindsGrab(int key)
{
    const char* b = Key_Seat()->bindings[key];
    return b && q_strcasestr(b, "grab");
}

// ---- vr_stick_curve_test [x y z]: the stick's locomotion response (archive/ROUND22.md "Thumbstick locomotion response"). First
// the response itself (moveStick, moveSpeed) over a sweep of pushes and angles: a table of push -> speed, linear and
// curved, and the checks (monotonic, nothing inside the deadzone, full at 80%, about half at 55% with 1.6, running's
// top sv_maxspeed, diagonals as straight). Then, in a map (a listen server), each case below driven on the moving stick
// from x y z (default: where the player stands; room round it for 200 units): the speed asked and the player's after
// it settles. Ends "stick curve test: N passed, M failed". Sets the speeds it measures against (cl_forwardspeed 200,
// cl_movespeedkey 2, sv_maxspeed 320), the head steering, no crouch or stamina slowing; puts them back after.
struct StickCase
{
    float push{};  // the stick's raw length
    float angle{}; // degrees from straight ahead (clockwise)
    bool  run{};
    bool  autorun{};
    float curve{};
    int   mode{1};  // vr_movement_mode (1 the head steers; 0, 2, 3 a hand; 4 the torso)
    int   where{0}; // 0 on the ground, 1 swimming (the test hall's pool), 2 noclip
};

constexpr StickCase stickCases[] = {
    // clang-format off
    {0.05f, 0.f, false, false, 1.6f},  {0.12f, 0.f, false, false, 1.6f}, {0.3f, 0.f, false, false, 1.6f},  {0.5f, 0.f, false, false, 1.6f},
    {0.65f, 0.f, false, false, 1.6f},  {0.8f, 0.f, false, false, 1.6f},  {0.95f, 0.f, false, false, 1.6f},
    {1.f, 0.f, false, false, 1.6f},    {0.65f, 45.f, false, false, 1.6f}, {1.f, 45.f, false, false, 1.6f},
    {1.2f, 45.f, false, false, 1.6f},  {1.f, 120.f, false, false, 1.6f}, {0.65f, 0.f, false, false, 1.f},
    {0.65f, 0.f, true, false, 1.6f},   {0.9f, 0.f, true, false, 1.6f},   {0.95f, 0.f, true, false, 1.6f},
    {1.f, 0.f, true, false, 1.6f},     {1.f, 45.f, true, false, 1.6f},   {1.2f, 30.f, true, false, 1.6f},
    {0.8f, 0.f, false, true, 1.6f},    {0.85f, 0.f, false, true, 1.6f},  {1.f, 0.f, false, true, 1.6f},
    {1.f, 45.f, false, true, 1.6f},
    // the hands steering, swimming and noclip: the same push still moves you (they take the same forward and side)
    {1.f, 0.f, false, false, 1.6f, 0}, {1.f, 0.f, false, false, 1.6f, 2}, {1.f, 0.f, true, false, 1.6f, 3},
    {0.65f, 0.f, false, false, 1.6f, 0}, {1.f, 0.f, false, false, 1.6f, 1, 1}, {0.65f, 0.f, true, false, 1.6f, 1, 1},
    {1.f, 0.f, true, false, 1.6f, 1, 2}, {0.65f, 0.f, false, false, 1.6f, 1, 2},
    // clang-format on
};
constexpr int   stickCaseCount    = static_cast<int>(sizeof(stickCases) / sizeof(stickCases[0]));
constexpr int   stickSettleSpan   = 12;    // frames the speed must hold still over
constexpr int   stickGiveUpFrames = 900;   // a case not settled by then: FAIL "timed out" (a safety net)
constexpr float stickTestWalk     = 200.f; // the speeds the test sets and measures against
constexpr float stickTestRun      = 320.f;
constexpr float stickTestOuter    = 20.f;                          // vr_deadzone_outer's default (a full push from 80%)
constexpr float stickTestFull     = 0.9f - stickTestOuter / 100.f; // the travel 0..1 spans, past the inner 10%

struct StickTest
{
    bool      active{false};
    int       index{0};
    int       frames{0};
    glm::vec3 start{0.f};
    glm::vec2 stick{0.f};
    float     history[stickSettleSpan]{};
    float     moved[stickCaseCount]{};
    int       passed{0};
    int       failed{0};
    // the settings it changes, put back after
    float alwaysrun{0.f}, speedkey{0.f}, forward{0.f}, maxspeed{0.f}, crouch{0.f}, stamina{0.f}, mode{0.f};
    float curve{0.f}, autorun{0.f}, threshold{0.f}, inner{0.f}, outer{0.f}, least{0.f}, snap{0.f}, hold{0.f};
    // vr_stick_run_test: its run (-1: the curve test), that run's frames, full speed reached (at frame), the most and
    // the least speed since, the least asked
    int   run{-1};
    int   runFrames{0};
    int   runReachedAt{-1};
    int   runLowAt{0};
    float runTop{0.f}, runLow{0.f}, runAskedLow{0.f};
    // The drawn steps (run 0): the client's origin last frame, the frames left unmeasured after a put-back, and the
    // steps' count, sum, sum of squares, least and most.
    glm::vec3 drawnLast{0.f};
    int       drawnSkip{0};
    int       drawnSteps{0};
    double    drawnSum{0.0}, drawnSquares{0.0};
    float     drawnLeast{0.f}, drawnMost{0.f};
    // The sweep's case and its worst heading and speed errors; the line's distance to go, where it began and its height.
    int   sweepCase{0};
    float sweepHeading{0.f}, sweepSpeed{0.f}, sweepPushed{0.f};
    float lineLength{0.f}, lineZLow{0.f}, lineZHigh{0.f}, lineZStep{0.f};
    int   lineAir{0};
    int   lineStrays{0};
};
StickTest stickTest;
int       stickDebugFrames = 0; // vr_debug_stick: frames since its last line

void stickCheck(bool ok, const char* what)
{
    (ok ? stickTest.passed : stickTest.failed)++;
    if (!ok)
    {
        Con_Printf("stick curve: FAIL %s\n", what);
    }
}

// What a case should ask on the ground, worked out apart from moveSpeed: the push past 10% to 80% onto 0..1, on the
// curve, from the least speed (44: 1.1 sv_stopspeed sv_friction / sv_accelerate) to 200 walking or 320 running;
// walking into running (settled: run past the 0.9 threshold, else the walk over 0..0.9).
[[nodiscard]] float stickExpected(const StickCase& c)
{
    const float m = CLAMP(0.f, (c.push - 0.1f) / stickTestFull, 1.f);
    if (m == 0.f)
    {
        return 0.f;
    }
    const float least = 1.1f * sv_stopspeed.value * sv_friction.value / sv_accelerate.value;
    if (c.autorun && !c.run)
    {
        return m >= 0.9f ? za::max(least + (stickTestRun - least) * za::pow(m, c.curve), stickTestWalk)
                         : least + (stickTestWalk - least) * za::pow(za::min(1.f, m / 0.9f), c.curve);
    }
    return least + ((c.run ? stickTestRun : stickTestWalk) - least) * za::pow(m, c.curve);
}

[[nodiscard]] localmotion::Sample stickPlayer()
{
    return localmotion::host().sample(CL_SeatIndex());
}
[[nodiscard]] float stickPlayerSpeed(const localmotion::Sample& p)
{
    return glm::length(glm::vec2{p.velocity.x, p.velocity.y});
}

void stickTestRestore()
{
    StickTest& t = stickTest;
    Cvar_SetValueQuick(&cl_alwaysrun, t.alwaysrun);
    Cvar_SetValueQuick(&cl_movespeedkey, t.speedkey);
    Cvar_SetValueQuick(&cl_forwardspeed, t.forward);
    Cvar_SetValueQuick(&sv_maxspeed, t.maxspeed);
    Cvar_SetValueQuick(&vr_crouch_speed, t.crouch);
    Cvar_SetValueQuick(&vr_stamina_speed, t.stamina);
    Cvar_SetValueQuick(&vr_movement_mode, t.mode);
    Cvar_SetValueQuick(&vr_move_curve, t.curve);
    Cvar_SetValueQuick(&vr_move_autorun, t.autorun);
    Cvar_SetValueQuick(&vr_move_autorun_threshold, t.threshold);
    Cvar_SetValueQuick(&vr_deadzone, t.inner);
    Cvar_SetValueQuick(&vr_deadzone_outer, t.outer);
    Cvar_SetValueQuick(&vr_move_min_speed, t.least);
    Cvar_SetValueQuick(&vr_move_snap, t.snap);
    Cvar_SetValueQuick(&vr_move_hold, t.hold);
}

void stickTestFinish()
{
    stickTest.active = false;
    stickTest.stick  = glm::vec2{0.f};
    stickTestRestore();
    if (stickTest.index > 0)
        seatobs::fixture().setNoclip(CL_SeatIndex(), false);
    qvr::testkit::verdict(stickTest.run == 100 ? "stick line test"
                          : stickTest.run >= 0 ? "stick run test"
                                               : "stick curve test",
                          stickTest.passed,
                          stickTest.failed);
}

// The response's own checks and its table (the test's first part; also Debug > Tests > Stick: Curve Table).
void stickTable()
{
    // (the curve itself, from 0; "ground": from the least speed on the ground, moveMinSpeed's default)
    const float least = 1.1f * sv_stopspeed.value * sv_friction.value / za::max(sv_accelerate.value, 1e-3f);
    Con_Printf("stick curve: push | m     | walk lin | walk 1.6 | run lin | run 1.6 | ground walk 1.6 | ground run 1.6\n");
    for (int i = 0; i <= 20; ++i)
    {
        const float r = static_cast<float>(i) * 0.05f;
        const float m = glm::length(moveStick({0.f, r}));
        Con_Printf("stick curve: %4.2f | %5.3f | %8.1f | %8.1f | %7.1f | %7.1f | %15.1f | %14.1f\n",
                   r,
                   m,
                   moveSpeed(m, false, 0.f, 1.f),
                   moveSpeed(m, false, 0.f, 1.6f),
                   moveSpeed(m, true, 0.f, 1.f),
                   moveSpeed(m, true, 0.f, 1.6f),
                   moveSpeed(m, false, 0.f, 1.6f, least),
                   moveSpeed(m, true, 0.f, 1.6f, least));
    }

    char what[160];
    // on the ground: monotonic, and a push just past the deadzone moves you (Quake's friction holds nothing under 40)
    for (const bool run : {false, true})
    {
        float last      = 0.f;
        bool  monotonic = true, moves = true;
        for (int i = 11; i <= 120; ++i)
        {
            const float v = moveSpeed(glm::length(moveStick({0.f, static_cast<float>(i) * 0.01f})), run, 0.f, 1.6f, least);
            monotonic = monotonic && v >= last - 1e-4f;
            moves     = moves && v >= 40.f;
            last      = v;
        }
        q_snprintf(what, sizeof(what), "ground %s: monotonic, at least 40 past the deadzone", run ? "run" : "walk");
        stickCheck(monotonic && moves, what);
    }
    for (const float p : {1.f, 1.6f, 3.f})
    {
        for (const bool run : {false, true})
        {
            const float top       = run ? stickTestRun : stickTestWalk;
            float       last      = 0.f;
            bool        monotonic = true, dead = true, full = true;
            for (int i = 0; i <= 120; ++i)
            {
                const float r = static_cast<float>(i) * 0.01f;
                const float v = moveSpeed(glm::length(moveStick({0.f, r})), run, 0.f, p);
                monotonic     = monotonic && v >= last - 1e-4f;
                last          = v;
                dead          = dead && (r > 0.1f || v == 0.f);
                full          = full && (r < 0.805f || za::fabs(v - top) < 0.01f);
            }
            q_snprintf(what, sizeof(what), "curve %.1f %s: monotonic", p, run ? "run" : "walk");
            stickCheck(monotonic, what);
            q_snprintf(what, sizeof(what), "curve %.1f %s: nothing inside the deadzone", p, run ? "run" : "walk");
            stickCheck(dead, what);
            q_snprintf(what, sizeof(what), "curve %.1f %s: full speed (%.0f) from an 80%% push", p, run ? "run" : "walk", top);
            stickCheck(full, what);
        }
    }
    const float half = moveSpeed(glm::length(moveStick({0.f, 0.55f})), false, 0.f, 1.6f) / stickTestWalk;
    Con_Printf("stick curve: curve 1.6 at a 55%% push: %.3f of the top speed\n", half);
    stickCheck(half > 0.45f && half < 0.55f, "curve 1.6: about half speed at a 55% push");

    // diagonals as straight, and never past a full push
    bool diagonal = true;
    for (const float r : {0.2f, 0.5f, 0.65f, 0.9f, 1.f, 1.3f})
    {
        const float straight = glm::length(moveStick({0.f, r}));
        for (int a = 0; a < 360; a += 15)
        {
            const float rad = static_cast<float>(a) * (3.14159265f / 180.f);
            const float l   = glm::length(moveStick({r * glm::sin(rad), r * glm::cos(rad)}));
            diagonal        = diagonal && za::fabs(l - straight) < 1e-4f && l <= 1.0001f;
        }
    }
    stickCheck(diagonal, "diagonals as straight pushes, never past 1");

    // walking into running: the walk full at the threshold, the blend never down, never past the run's top
    Cvar_SetValueQuick(&vr_move_autorun, 1.f);
    bool blendUp = true;
    for (const float m : {0.5f, 0.9f, 0.95f, 1.f})
    {
        float last = 0.f;
        for (int b = 0; b <= 10; ++b)
        {
            const float v = moveSpeed(m, false, static_cast<float>(b) * 0.1f, 1.6f);
            blendUp       = blendUp && v >= last - 1e-4f && v <= stickTestRun + 0.01f;
            last          = v;
        }
    }
    stickCheck(blendUp, "walk into run: the blend only adds, up to the run's top");
    stickCheck(za::fabs(moveSpeed(0.9f, false, 0.f, 1.6f) - stickTestWalk) < 0.01f,
               "walk into run: full walk at the threshold");
    stickCheck(za::fabs(moveSpeed(1.f, false, 1.f, 1.6f) - stickTestRun) < 0.01f, "walk into run: full run eased in");
    Cvar_SetValueQuick(&vr_move_autorun, 0.f);
}

void stickTestSetCase()
{
    StickTest&       t = stickTest;
    const StickCase& c = stickCases[t.index];
    Cvar_SetValueQuick(&cl_alwaysrun, c.run ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_move_autorun, c.autorun ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_move_curve, c.curve);
    Cvar_SetValueQuick(&vr_movement_mode, static_cast<float>(c.mode));
    const float rad = c.angle * (3.14159265f / 180.f);
    t.stick         = {c.push * glm::sin(rad), c.push * glm::cos(rad)};
    t.frames        = 0;
    const int seat  = CL_SeatIndex();
    seatobs::fixture().setNoclip(seat, c.where == 2);
    seatobs::fixture().place(seat, c.where == 1 ? glm::vec3{384.f, -256.f, -64.f} : t.start, true);
}

// The settings both stick tests measure against (saved, put back by stickTestRestore).
void stickTestSetUp()
{
    StickTest& t = stickTest;
    t            = StickTest{};
    t.alwaysrun  = cl_alwaysrun.value;
    t.speedkey   = cl_movespeedkey.value;
    t.forward    = cl_forwardspeed.value;
    t.maxspeed   = sv_maxspeed.value;
    t.crouch     = vr_crouch_speed.value;
    t.stamina    = vr_stamina_speed.value;
    t.mode       = vr_movement_mode.value;
    t.curve      = vr_move_curve.value;
    t.autorun    = vr_move_autorun.value;
    t.threshold  = vr_move_autorun_threshold.value;
    t.inner      = vr_deadzone.value;
    t.outer      = vr_deadzone_outer.value;
    t.least      = vr_move_min_speed.value;
    t.snap       = vr_move_snap.value;
    t.hold       = vr_move_hold.value;
    // (The curve test holds each push; the run test sets its own.)
    Cvar_SetValueQuick(&vr_move_hold, 0.f);
    Cvar_SetValueQuick(&cl_alwaysrun, 0.f);
    Cvar_SetValueQuick(&cl_movespeedkey, 2.f);
    Cvar_SetValueQuick(&cl_forwardspeed, stickTestWalk);
    Cvar_SetValueQuick(&sv_maxspeed, stickTestRun);
    Cvar_SetValueQuick(&vr_crouch_speed, 0.f);
    Cvar_SetValueQuick(&vr_stamina_speed, 0.f);
    Cvar_SetValueQuick(&vr_movement_mode, 1.f);
    Cvar_SetValueQuick(&vr_move_autorun, 0.f);
    Cvar_SetValueQuick(&vr_move_autorun_threshold, 0.9f);
    Cvar_SetValueQuick(&vr_deadzone, 10.f);
    Cvar_SetValueQuick(&vr_deadzone_outer, stickTestOuter);
    Cvar_SetValueQuick(&vr_move_min_speed, -1.f);
}

void stickTest_f()
{
    StickTest& t = stickTest;
    if (t.active)
    {
        Con_Printf("stick curve: already running\n");
        return;
    }
    stickTestSetUp();

    stickTable();
    const bool table = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "table");
    const auto p     = stickPlayer();
    if (table || !p.valid || !vrActive())
    {
        if (!table)
        {
            Con_Printf("stick curve: no player in VR (a map, in VR): the response only\n");
        }
        stickTestFinish();
        return;
    }
    if (Cmd_Argc() >= 4)
    {
        t.start = {static_cast<float>(atof(Cmd_Argv(1))),
                   static_cast<float>(atof(Cmd_Argv(2))),
                   static_cast<float>(atof(Cmd_Argv(3)))};
    }
    else
    {
        t.start = {p.origin[0], p.origin[1], p.origin[2]};
    }
    if (p.noclip)
        seatobs::fixture().walk(CL_SeatIndex());
    t.active = true;
    t.index  = 0;
    stickTestSetCase();
}

// ---- vr_stick_run_test [x y z] [outer [snap [hold]]]: a run held at a full push (his voice notes of 2026-11-01: "once
// every few steps, the player slows down a little bit ... like a hitch"; of 2026-11-02: hitches still, and "a bit
// angled even if my thumbstick is completely straight"; archive/ROUND23.md "Running hitch" and "Thumbstick walking").
// Three runs of 10 s (720 frames) forward, running (320), the head steering, from x y z (default: where the player
// stands; flat floor round it for 96 units): 0 the stick pushed fully forward, still; 1 a thumb held hard forward as it
// slips: the push's length 0.82..1.0, its angle +-8 degrees; 2 his thumb as recorded (stickRunThumb, 0.61..0.91). Each:
// once the speed is full (320 within 1%), it never dips more than 2% under the most it reached. Each time the player is
// 96 units from the start it is put back there, its velocity kept (a run of 3200 units in a room). In run 0 the steps
// the client draws must be even: within 3% (rms) of their mean (at vr_fixed_frames_rate 120 and vr_fixed_frames_jitter
// 0.2, a headset's, what vr_display_clock takes away). Then the sweep: stickSweepCases pushes from rest, each angle at
// two lengths, the head level and 40 degrees down: the velocity's heading within 0.5 degrees of what the stick's angle
// asks through a straight zone of 15 degrees, the speed within 1.5%. outer, snap, hold: vr_deadzone_outer,
// vr_move_snap, vr_move_hold (the responses before these fixes: 5, 0, 0), else their defaults. The settings the curve
// test sets (stickTestSetUp), put back after. Ends "stick run test: N passed, M failed".
constexpr int   stickRunFrames      = 720;   // a run: 10 s
constexpr int   stickRunReachFrames = 216;   // not full by then: FAIL (a safety net)
constexpr float stickRunDip         = 0.02f; // the most a run may dip under its top
constexpr float stickRunRoom        = 96.f;  // how far from the start the player runs before it is put back
constexpr int   stickRunCount       = 3;
constexpr float stickDrawnEven      = 0.03f; // the most the drawn steps may spread (rms over their mean)
constexpr int   stickDrawnSkip      = 6;     // frames not measured from a put-back (the client catching up with it)

// His thumb in his run of 2026-11-02 (the note's replay, frames 1301.., every 0.1 s, the push's length).
constexpr float stickRunThumb[] = {0.74f, 0.87f, 0.65f, 0.77f, 0.87f, 0.61f, 0.80f, 0.91f, 0.86f, 0.67f, 0.79f, 0.85f, 0.70f};
constexpr int stickRunThumbCount = static_cast<int>(sizeof(stickRunThumb) / sizeof(stickRunThumb[0]));

// The push on frame f of run r: 0 full, still; 1 a slow wobble and a tremor (0.86..1.0) and, every 40 frames (0.55 s)
// for 7 (0.1 s), a slip to 0.82; the angle swaying +-8 degrees; 2 his thumb's lengths, the same sway.
[[nodiscard]] glm::vec2 stickRunPush(int r, int f)
{
    if (r == 0)
    {
        return {0.f, 1.f};
    }
    constexpr float tau = 6.2831853f;
    const float     s   = static_cast<float>(f) / 72.f;
    float len = f % 40 < 7 ? 0.82f : 0.93f + 0.05f * glm::sin(tau * 1.7f * s) + 0.02f * glm::sin(tau * 7.3f * s);
    if (r == 2)
    {
        const float at = s * 10.f;
        const int   i  = static_cast<int>(at);
        const float u  = at - static_cast<float>(i);
        const float a  = stickRunThumb[i % stickRunThumbCount];
        len            = a + (stickRunThumb[(i + 1) % stickRunThumbCount] - a) * u;
    }
    const float a = 8.f * (tau / 360.f) * glm::sin(tau * 0.9f * s);
    return {len * glm::sin(a), len * glm::cos(a)};
}

void stickRunPlace(const localmotion::Sample& p, bool still);

// The sweep: the angles (degrees clockwise from straight ahead), the lengths and the head's pitches.
constexpr float stickSweepAngles[] =
    {0.f, 5.f, 10.f, 14.f, -5.f, -10.f, -14.f, 20.f, 30.f, 45.f, 60.f, 80.f, 90.f, -90.f, 135.f, 180.f};
constexpr float stickSweepLengths[]  = {1.f, 0.6f};
constexpr float stickSweepPitches[]  = {0.f, 40.f};
constexpr int   stickSweepAngleCount = static_cast<int>(sizeof(stickSweepAngles) / sizeof(stickSweepAngles[0]));
constexpr int   stickSweepCases      = stickSweepAngleCount * 2 * 2;
constexpr int   stickSweepRest       = 4;            // frames at rest with the head turned, before a push
constexpr float stickSweepPushSeconds = 14.f / 72.f; // pushed for: the speed full (Quake's acceleration) in under 60 units
constexpr float stickSweepZone        = 15.f;        // vr_move_snap's default, worked out apart from moveSnap
constexpr float stickSweepHeadingMost = 0.5f;
constexpr float stickSweepSpeedMost   = 0.015f;

// The heading a stick's angle asks through the straight zone, off the head's (clockwise, degrees).
[[nodiscard]] float stickSweepWanted(float angle)
{
    const float axis = 90.f * glm::floor(angle / 90.f + 0.5f);
    const float off  = angle - axis;
    const float away = za::fabs(off);
    return axis +
           (away <= stickSweepZone ? 0.f : za::copysign((away - stickSweepZone) * 45.f / (45.f - stickSweepZone), off));
}

// Each frame of the sweep (the head's pitch by vr_mock_look: a real head's stays its own; level or not, it must not matter).
void stickSweepTick(const localmotion::Sample& p)
{
    StickTest&  t         = stickTest;
    const int   perLength = stickSweepAngleCount;
    const float angle     = stickSweepAngles[t.sweepCase % perLength];
    const float length    = stickSweepLengths[(t.sweepCase / perLength) % 2];
    const float pitch     = stickSweepPitches[t.sweepCase / (perLength * 2)];
    if (t.runFrames == 0)
    {
        t.stick = glm::vec2{0.f};
        Cbuf_AddText(va("vr_mock_look %g 0\n", pitch));
    }
    ++t.runFrames;
    if (t.runFrames <= stickSweepRest)
    {
        stickRunPlace(p, true); // (at rest: the last case's push is gone a frame late)
        t.sweepPushed = 0.f;
    }
    if (t.runFrames == stickSweepRest)
    {
        const float rad = glm::radians(angle);
        t.stick         = length * glm::vec2{glm::sin(rad), glm::cos(rad)};
        return;
    }
    t.sweepPushed += static_cast<float>(host_frametime);
    if (t.runFrames < stickSweepRest || t.sweepPushed < stickSweepPushSeconds)
    {
        return;
    }
    // The heading against the head's yaw now; the speed against what the push asks (running, from the least speed).
    const float speed       = stickPlayerSpeed(p);
    const float heading     = geom::yawDelta(hands::current().headAngles.y,
                                             glm::degrees(za::atan2(p.velocity[1], p.velocity[0])));
    const float err         = za::fabs(geom::yawDelta(heading, stickSweepWanted(angle)));
    const float least       = 1.1f * sv_stopspeed.value * sv_friction.value / sv_accelerate.value;
    const float m           = CLAMP(0.f, (length - 0.1f) / stickTestFull, 1.f);
    const float wantedSpeed = least + (stickTestRun - least) * za::pow(m, vr_move_curve.value);
    const float speedErr    = za::fabs(speed / wantedSpeed - 1.f);
    t.sweepHeading          = za::max(t.sweepHeading, err);
    t.sweepSpeed            = za::max(t.sweepSpeed, speedErr);
    if (pitch == 0.f && length == 1.f)
    {
        Con_Printf("stick run: sweep: stick %+.0f deg: heading %+.2f off the head's (asks %+.2f), speed %.1f\n",
                   angle,
                   heading,
                   stickSweepWanted(angle),
                   speed);
    }
    char what[200];
    q_snprintf(what,
               sizeof(what),
               "sweep: stick %+.0f deg, push %.1f, head pitch %.0f: heading %.2f deg off (%.2f the most), speed %.1f (asks %.1f)",
               angle,
               length,
               pitch,
               err,
               stickSweepHeadingMost,
               speed,
               wantedSpeed);
    stickCheck(err <= stickSweepHeadingMost && speedErr <= stickSweepSpeedMost, what);
    t.runFrames = 0;
    if (++t.sweepCase < stickSweepCases)
    {
        return;
    }
    Con_Printf("stick run: sweep: %d pushes: worst heading error %.2f deg, worst speed error %.2f%%\n",
               stickSweepCases,
               t.sweepHeading,
               100.f * t.sweepSpeed);
    Cbuf_AddText("vr_mock_look 0 0\n");
    stickTestFinish();
}

// vr_stick_line_test x y z <length>: from x y z the stick fully forward along where the head looks (vr_mock_turn_to
// first), running, without a put-back: over a real floor and its seams (his arena's). Once full, the speed within 2% of
// its top, on the ground all the way, the height never moving more than 0.1 unit a frame, until <length> units or
// blocked (a wall: the line ends there, what it crossed counts). Ends "stick line test: N passed, M failed".
constexpr int   stickLineRun        = 100; // StickTest::run's value
constexpr float stickLineZStep      = 0.1f;
constexpr int   stickLineStrayLines = 14;

void stickLine_f()
{
    if (stickTest.active || Cmd_Argc() != 5)
    {
        Con_Printf(stickTest.active ? "stick line: a stick test is already running\n"
                                    : "usage: vr_stick_line_test x y z <length>\n");
        return;
    }
    const auto p = stickPlayer();
    if (!p.valid || !vrActive())
    {
        Con_Printf("stick line: no player in VR (a map, in VR)\n");
        return;
    }
    stickTestSetUp();
    StickTest& t = stickTest;
    Cvar_SetValueQuick(&cl_alwaysrun, 1.f);
    Cvar_SetQuick(&vr_deadzone_outer, vr_deadzone_outer.default_string);
    t.start        = {static_cast<float>(atof(Cmd_Argv(1))),
                      static_cast<float>(atof(Cmd_Argv(2))),
                      static_cast<float>(atof(Cmd_Argv(3)))};
    t.lineLength   = static_cast<float>(atof(Cmd_Argv(4)));
    t.active       = true;
    t.run          = stickLineRun;
    t.runReachedAt = -1;
    t.runLow       = 1e9f;
    t.lineZLow     = 1e9f;
    t.lineZHigh    = -1e9f;
    t.stick        = glm::vec2{0.f, 1.f};
    stickRunPlace(p, true);
}

void stickLineTick(const localmotion::Sample& p)
{
    StickTest&  t     = stickTest;
    const float speed = stickPlayerSpeed(p);
    const float z     = p.origin[2];
    ++t.runFrames;
    if (t.runReachedAt < 0)
    {
        if (speed >= stickTestRun * 0.99f - 1.f)
        {
            t.runReachedAt = t.runFrames;
            t.lineZHigh = t.lineZLow = z;
        }
        else if (t.runFrames >= stickRunReachFrames)
        {
            Con_Printf("stick line: FAIL never full (%.1f after %d frames)\n", speed, t.runFrames);
            ++t.failed;
            stickTestFinish();
        }
        t.drawnLast = glm::vec3{p.origin[0], p.origin[1], z};
        return;
    }
    const float dx      = p.origin[0] - t.start.x;
    const float dy      = p.origin[1] - t.start.y;
    const float gone    = za::sqrt(dx * dx + dy * dy);
    const bool  blocked = speed < stickTestRun * 0.5f; // (a wall: stopped; a seam's catch would show in the dip first)
    if (!blocked)
    {
        t.runTop = za::max(t.runTop, speed);
        if (speed < t.runLow)
        {
            t.runLow   = speed;
            t.runLowAt = t.runFrames;
        }
        t.lineZLow  = za::min(t.lineZLow, z);
        t.lineZHigh = za::max(t.lineZHigh, z);
        t.lineZStep = za::max(t.lineZStep, za::fabs(z - t.drawnLast.z));
        t.lineAir += p.onGround ? 0 : 1;
        // (Where it strays from the speed asked: the first few frames' places, to look at.)
        if (za::fabs(speed / stickTestRun - 1.f) > stickRunDip * 0.5f && t.lineStrays++ < stickLineStrayLines)
        {
            Con_Printf("stick line: frame %d at %.1f %.1f %.2f (%.0f units): speed %.1f, velocity %.1f %.1f %.1f, %s\n",
                       t.runFrames,
                       p.origin[0],
                       p.origin[1],
                       z,
                       gone,
                       speed,
                       p.velocity[0],
                       p.velocity[1],
                       p.velocity[2],
                       p.onGround ? "on the ground" : "in the air");
        }
    }
    t.drawnLast = glm::vec3{p.origin[0], p.origin[1], z};
    if (!blocked && gone < t.lineLength)
    {
        return;
    }
    const float dip = t.runTop > 0.f ? 1.f - t.runLow / t.runTop : 1.f;
    Con_Printf(
        "stick line: %.0f units%s to %.0f %.0f: speed %.1f..%.1f (dip %.2f%%), height %.2f..%.2f, most a frame %.3f, "
        "frames in the air %d\n",
        gone,
        blocked ? " (blocked)" : "",
        p.origin[0],
        p.origin[1],
        t.runLow,
        t.runTop,
        100.f * dip,
        t.lineZLow,
        t.lineZHigh,
        t.lineZStep,
        t.lineAir);
    char what[120];
    q_snprintf(what,
               sizeof(what),
               "line: dipped %.2f%%, %.3f units a frame in height, %d frames in the air",
               100.f * dip,
               t.lineZStep,
               t.lineAir);
    stickCheck(dip <= stickRunDip && t.lineZStep <= stickLineZStep && t.lineAir == 0, what);
    stickTestFinish();
}

void stickRunPlace(const localmotion::Sample& p, bool still)
{
    auto start = stickTest.start;
    if (!still)
        start.z = p.origin.z;
    seatobs::fixture().place(CL_SeatIndex(), start, still);
}

void stickRunStart(int r)
{
    StickTest& t   = stickTest;
    t.run          = r;
    t.runFrames    = 0;
    t.runReachedAt = -1;
    t.runTop       = 0.f;
    t.runLow       = 1e9f;
    t.runAskedLow  = 1e9f;
    t.drawnSteps   = 0;
    t.drawnSum = t.drawnSquares = 0.0;
    t.drawnLeast                = 1e9f;
    t.drawnMost                 = 0.f;
    t.drawnSkip                 = stickDrawnSkip;
    t.stick                     = stickRunPush(r, 0);
    if (const auto p = stickPlayer(); p.valid)
    {
        stickRunPlace(p, true);
    }
}

void stickRun_f()
{
    if (stickTest.active)
    {
        Con_Printf("stick run: a stick test is already running\n");
        return;
    }
    const auto p = stickPlayer();
    if (!p.valid || !vrActive())
    {
        Con_Printf("stick run: no player in VR (a map, in VR)\n");
        return;
    }
    stickTestSetUp();
    StickTest& t = stickTest;
    Cvar_SetValueQuick(&cl_alwaysrun, 1.f);
    const int argc = Cmd_Argc();
    // (x y z first, or none: outer, snap and hold after them.)
    const int settings = argc >= 4 ? 4 : 1;
    Cvar_SetQuick(&vr_deadzone_outer, argc > settings ? Cmd_Argv(settings) : vr_deadzone_outer.default_string);
    Cvar_SetQuick(&vr_move_snap, argc > settings + 1 ? Cmd_Argv(settings + 1) : vr_move_snap.default_string);
    Cvar_SetQuick(&vr_move_hold, argc > settings + 2 ? Cmd_Argv(settings + 2) : vr_move_hold.default_string);
    t.start = argc >= 4 ? glm::vec3{static_cast<float>(atof(Cmd_Argv(1))),
                                    static_cast<float>(atof(Cmd_Argv(2))),
                                    static_cast<float>(atof(Cmd_Argv(3)))}
                        : glm::vec3{p.origin[0], p.origin[1], p.origin[2]};
    if (p.noclip)
        seatobs::fixture().walk(CL_SeatIndex());
    Con_Printf("stick run: vr_deadzone_outer %g, vr_move_snap %g, vr_move_hold %g, vr_display_clock %g, from %.0f %.0f %.0f\n",
               vr_deadzone_outer.value,
               vr_move_snap.value,
               vr_move_hold.value,
               vr_display_clock.value,
               t.start.x,
               t.start.y,
               t.start.z);
    t.active = true;
    stickRunStart(0);
}

// Each frame of a run: the push, the room, then full speed reached and the least and most since; after 720 frames its
// line and checks, then the next run.
void stickRunTick(const localmotion::Sample& p)
{
    StickTest& t = stickTest;
    if (t.run == stickLineRun)
    {
        stickLineTick(p);
        return;
    }
    if (t.run == stickRunCount)
    {
        stickSweepTick(p);
        return;
    }
    const float speed = stickPlayerSpeed(p);
    ++t.runFrames;
    t.stick        = stickRunPush(t.run, t.runFrames);
    const float dx = p.origin[0] - t.start.x;
    const float dy = p.origin[1] - t.start.y;
    if (dx * dx + dy * dy > stickRunRoom * stickRunRoom)
    {
        stickRunPlace(p, false);
        t.drawnSkip = stickDrawnSkip;
    }
    // The step the client draws this frame (the camera's, against the world).
    const glm::vec3 drawn{cl_entities[cl.viewentity].origin[0],
                          cl_entities[cl.viewentity].origin[1],
                          cl_entities[cl.viewentity].origin[2]};
    if (t.drawnSkip > 0)
    {
        --t.drawnSkip;
    }
    else if (t.runReachedAt >= 0)
    {
        const float step = glm::length(drawn - t.drawnLast);
        ++t.drawnSteps;
        t.drawnSum += step;
        t.drawnSquares += static_cast<double>(step) * step;
        t.drawnLeast = za::min(t.drawnLeast, step);
        t.drawnMost  = za::max(t.drawnMost, step);
    }
    t.drawnLast = drawn;
    static constexpr const char* names[stickRunCount] =
        {"full push, still", "a thumb held hard forward, slipping", "his thumb as recorded"};
    char what[200];
    if (t.runReachedAt < 0)
    {
        if (speed >= stickTestRun * 0.99f - 1.f)
        {
            t.runReachedAt = t.runFrames;
        }
        else if (t.runFrames >= stickRunReachFrames)
        {
            q_snprintf(what,
                       sizeof(what),
                       "run %d (%s): never full (%.1f after %d frames, asked %.1f)",
                       t.run,
                       names[t.run],
                       speed,
                       t.runFrames,
                       lastStickSpeed);
            stickCheck(false, what);
            t.runFrames = stickRunFrames; // (to the next run)
        }
    }
    if (t.runReachedAt >= 0)
    {
        t.runTop = za::max(t.runTop, speed);
        if (speed < t.runLow)
        {
            t.runLow   = speed;
            t.runLowAt = t.runFrames;
        }
        t.runAskedLow = za::min(t.runAskedLow, lastStickSpeed);
    }
    if (t.runFrames < stickRunFrames)
    {
        return;
    }
    if (t.runReachedAt >= 0)
    {
        const float dip = t.runTop > 0.f ? 1.f - t.runLow / t.runTop : 1.f;
        Con_Printf(
            "stick run: run %d (%s): full at frame %d; speed %.1f..%.1f (dip %.2f%%, the least at frame %d), "
            "asked at least %.1f\n",
            t.run,
            names[t.run],
            t.runReachedAt,
            t.runLow,
            t.runTop,
            100.f * dip,
            t.runLowAt,
            t.runAskedLow);
        q_snprintf(what,
                   sizeof(what),
                   "run %d (%s): dipped %.2f%% (%.1f under %.1f), at most %.0f%%",
                   t.run,
                   names[t.run],
                   100.f * dip,
                   t.runLow,
                   t.runTop,
                   100.f * stickRunDip);
        stickCheck(dip <= stickRunDip, what);
        if (t.run == 0 && t.drawnSteps > 0)
        {
            const double mean = t.drawnSum / t.drawnSteps;
            const double spread = za::sqrt(za::max(0.0, t.drawnSquares / t.drawnSteps - mean * mean)) / za::max(mean, 1e-6);
            Con_Printf("stick run: run 0: drawn steps %d, mean %.3f units, %.3f..%.3f, rms %.2f%% of the mean\n",
                       t.drawnSteps,
                       mean,
                       t.drawnLeast,
                       t.drawnMost,
                       100.0 * spread);
            q_snprintf(what,
                       sizeof(what),
                       "run 0: the drawn steps spread %.2f%%, at most %.0f%%",
                       100.0 * spread,
                       100.f * stickDrawnEven);
            stickCheck(spread <= stickDrawnEven, what);
        }
    }
    stickRunStart(t.run + 1); // (run stickRunCount: the sweep)
    if (t.run == stickRunCount)
    {
        t.runFrames = 0;
        t.sweepCase = 0;
    }
}

// Each frame (update): a case's speed settled (held still over stickSettleSpan frames, at least 48 frames in), its line
// and checks, then the next case from the start.
void stickTestTick()
{
    StickTest& t = stickTest;
    if (!t.active)
    {
        return;
    }
    const auto p = stickPlayer();
    if (!p.valid)
    {
        Con_Printf("stick curve: FAIL the player is gone\n");
        ++t.failed;
        stickTestFinish();
        return;
    }
    if (t.run >= 0)
    {
        stickRunTick(p);
        return;
    }
    const float speed                     = stickPlayerSpeed(p);
    const float before                    = t.history[t.frames % stickSettleSpan];
    t.history[t.frames % stickSettleSpan] = speed;
    ++t.frames;
    const StickCase& c       = stickCases[t.index];
    const bool       settled = t.frames >= 48 && za::fabs(speed - before) < 0.25f;
    if (!settled && t.frames < stickGiveUpFrames)
    {
        return;
    }

    const float                  expected = stickExpected(c);
    char                         what[200];
    static constexpr const char* places[] = {"", " swimming", " noclip"};
    q_snprintf(what,
               sizeof(what),
               "push %.2f at %.0f deg %s%s curve %.1f%s%s",
               c.push,
               c.angle,
               c.run ? "run" : "walk",
               c.autorun ? " autorun" : "",
               c.curve,
               c.mode != 1 ? va(" mode %d", c.mode) : "",
               places[c.where]);
    Con_Printf("stick curve: %s: asked %.1f (expected %.1f), moved %.1f%s\n",
               what,
               lastStickSpeed,
               expected,
               speed,
               settled ? "" : " (timed out)");
    char check[260];
    q_snprintf(check, sizeof(check), "%s: timed out", what);
    stickCheck(settled, check);
    if (c.mode == 1 && c.where == 0)
    {
        q_snprintf(check, sizeof(check), "%s: asked %.1f, expected %.1f", what, lastStickSpeed, expected);
        stickCheck(za::fabs(lastStickSpeed - expected) < 0.05f, check);
        q_snprintf(check, sizeof(check), "%s: moved %.1f, asked %.1f", what, speed, lastStickSpeed);
        stickCheck(za::fabs(speed - lastStickSpeed) <= 1.f + 0.01f * lastStickSpeed, check);
    }
    else
    {
        // a hand steering (where it points: no faster than the head), in water (slower: Quake's 0.7 and the swimming),
        // noclip (no floor: from 0): it moves, never past the top
        const float top = c.run ? stickTestRun : stickTestWalk;
        q_snprintf(check, sizeof(check), "%s: asked %.1f, moved %.1f (top %.0f)", what, lastStickSpeed, speed, top);
        // (immersive swimming, vr_swim 1: the stick at vr_swim_stick_speed, 0.25, of Quake's 0.7)
        const float slowest = c.where == 1 ? 0.1f : 0.3f;
        stickCheck(lastStickSpeed <= expected + 0.05f && speed > slowest * lastStickSpeed && lastStickSpeed > 0.f &&
                       speed <= lastStickSpeed * 1.01f + 1.f,
                   check);
    }
    t.moved[t.index] = speed;
    // the same push at an angle as straight ahead
    for (int i = 0; i < t.index; ++i)
    {
        const StickCase& o = stickCases[i];
        if (o.push == c.push && o.run == c.run && o.autorun == c.autorun && o.curve == c.curve && o.angle == 0.f &&
            c.angle != 0.f && o.mode == c.mode && o.where == c.where)
        {
            q_snprintf(check, sizeof(check), "%s: moved %.1f, straight %.1f", what, speed, t.moved[i]);
            stickCheck(za::fabs(speed - t.moved[i]) <= 1.f, check);
        }
    }

    if (++t.index >= stickCaseCount)
    {
        stickTestFinish();
        return;
    }
    stickTestSetCase();
}

// vr_debug_stick 1: twice a second, the moving stick's push (raw length, rescaled) and the speed asked and moved.
void stickDebug(glm::vec2 raw)
{
    if (vr_debug_stick.value == 0.f || ++stickDebugFrames < 36)
    {
        return;
    }
    stickDebugFrames    = 0;
    const auto  p       = stickPlayer();
    const float speed   = stickPlayerSpeed(p);
    const float heading = p.valid && speed > 1.f ? geom::yawDelta(hands::current().headAngles.y,
                                                                  glm::degrees(za::atan2(p.velocity[1], p.velocity[0])))
                                                 : 0.f;
    Con_Printf(
        "stick: push %.2f at %.1f deg -> %.3f, asked %.0f (top %.0f walk, %.0f run), moved %.0f, heading %.1f deg "
        "off the head's\n",
        glm::length(raw),
        glm::degrees(za::atan2(raw.x, raw.y)),
        glm::length(moveAxes),
        lastStickSpeed,
        moveTopSpeed(false),
        moveTopSpeed(true),
        speed,
        heading);
}

// ---- vr_noclip_fly_test: noclip flies where the camera looks (his ask, 2026-11-21; VR_AdjustMove's noclipFlies). In a
// map (a listen server; flat or VR, the same cases), each case: noclip, the look set and held, then the move pushed for
// noclipFlyDrive frames; the flight's climb (degrees above level, from the server's player between the push's 8th frame
// and its last) against the case's. Keys forward at 45 up, 45 down and level climb as the look; a strafe at 45 up and
// the up key stay level and straight up. With a headset also the stick: the head steering at 45 up, and a hand steering
// (vr_movement_mode 0, the moving hand turned up 30, the head level) climbs as the hand points. Ends "noclip fly test:
// N passed, M failed"; puts the player back on foot.
struct NoclipFlyCase
{
    float pitch; // the look's (down positive)
    int input; // 0 keys forward, 1 keys strafing right, 2 the up key, 3 the stick forward (the head), 4 the stick (a hand)
    const char* what;
};
constexpr NoclipFlyCase noclipFlyCases[] = {
    // clang-format off
    {-45.f, 0, "keys forward, look 45 up"}, {45.f, 0, "keys forward, look 45 down"}, {0.f, 0, "keys forward, level"},
    {-45.f, 1, "keys strafing, look 45 up"}, {-45.f, 2, "the up key, look 45 up"},   {-45.f, 3, "stick, the head 45 up"},
    {0.f, 4, "stick, the hand 30 up"},
    // clang-format on
};
constexpr int   noclipFlyCaseCount = static_cast<int>(sizeof(noclipFlyCases) / sizeof(noclipFlyCases[0]));
constexpr int   noclipFlyLook      = 10;    // frames the look settles over before the push
constexpr int   noclipFlySkip      = 8;     // the push's first frames, unmeasured (the move reaching the server)
constexpr int   noclipFlyDrive     = 48;    // frames pushed
constexpr float noclipFlyHandUp    = 100.f; // (the mock's moving hand rests 70 down: turned 100 up, it points 30 up)
constexpr float noclipFlyTolerance = 3.f;   // degrees

struct NoclipFlyTest
{
    bool           active{false};
    int            index{0};
    int            frames{0};
    glm::vec3      start{0.f};
    glm::vec3      from{0.f};
    float          expected{0.f};
    float          yaw{0.f};
    float          mode{1.f};
    testkit::Tally tally;
};
// seat-shared: the test's own
NoclipFlyTest noclipFlyTest;

[[nodiscard]] bool noclipFlySkipped(const NoclipFlyCase& c)
{
    return c.input >= 3 && !vrActive(); // (the flatscreen mode's stick is a gamepad's, not tracked)
}

void noclipFlyFinish()
{
    NoclipFlyTest& t = noclipFlyTest;
    t.active         = false;
    Cvar_SetValueQuick(&vr_movement_mode, t.mode);
    seatobs::fixture().setNoclip(CL_SeatIndex(), false);
    t.tally.verdict("noclip fly test");
}

void noclipFlyLookAt(float pitch)
{
    if (vrActive())
    {
        Cbuf_AddText(va("vr_mock_look %g %g\n", pitch, noclipFlyTest.yaw));
    }
    else
    {
        cl.viewangles[PITCH] = pitch;
        cl.viewangles[YAW]   = noclipFlyTest.yaw;
        cl.viewangles[ROLL]  = 0.f;
    }
}

void noclipFly_f()
{
    const auto p = stickPlayer();
    if (!p.valid)
    {
        Con_Printf("vr_noclip_fly_test: needs a map (a listen server)\n");
        return;
    }
    NoclipFlyTest& t = noclipFlyTest;
    t                = {};
    t.active         = true;
    t.start          = {p.origin[0], p.origin[1], p.origin[2] + 64.f};
    t.yaw            = hands::current().valid ? hands::current().headAngles.y : cl.viewangles[YAW];
    t.mode           = vr_movement_mode.value;
    Con_Printf("noclip fly test: %d cases from %.0f %.0f %.0f%s\n",
               noclipFlyCaseCount,
               t.start.x,
               t.start.y,
               t.start.z,
               vrActive() ? "" : " (flatscreen: the stick's cases skipped)");
}

// From VR_AdjustMove each client frame, before the move is made: the case's push as keys or the stick would give it.
void noclipFlyTick(float* forwardmove, float* sidemove, float* upmove)
{
    NoclipFlyTest& t = noclipFlyTest;
    if (!t.active)
    {
        return;
    }
    const auto p = stickPlayer();
    if (!p.valid)
    {
        t.tally.check(false, "noclip fly test", "the player is gone");
        noclipFlyFinish();
        return;
    }
    while (t.index < noclipFlyCaseCount && noclipFlySkipped(noclipFlyCases[t.index]))
    {
        ++t.index;
    }
    if (t.index >= noclipFlyCaseCount)
    {
        noclipFlyFinish();
        return;
    }
    const NoclipFlyCase& c = noclipFlyCases[t.index];
    const int            f = t.frames++;
    if (f == 0)
    {
        seatobs::fixture().setNoclip(CL_SeatIndex(), true);
        Cvar_SetValueQuick(&vr_movement_mode, c.input == 4 ? 0.f : 1.f);
        noclipFlyLookAt(c.pitch);
        if (c.input == 4)
        {
            Cbuf_AddText(va("vr_mock_hand_turn off %g 0 0\n", noclipFlyHandUp));
        }
    }
    if (f < noclipFlyLook)
    {
        seatobs::fixture().place(CL_SeatIndex(), t.start, true);
        moveAxes = glm::vec2{0.f};
        return;
    }
    // The push.
    switch (c.input)
    {
        case 0:
            *forwardmove += stickTestWalk;
            break;
        case 1:
            *sidemove += stickTestWalk;
            break;
        case 2:
            *upmove += stickTestWalk;
            break;
        default:
            break;
    }
    moveAxes         = c.input >= 3 ? glm::vec2{0.f, 1.f} : glm::vec2{0.f};
    const int pushed = f - noclipFlyLook;
    if (pushed == noclipFlySkip)
    {
        t.from = {p.origin[0], p.origin[1], p.origin[2]};
        // What it should climb at: the look's (keys, the head), level (a strafe), straight up (the up key), the hand's.
        const hands::State& s       = hands::current();
        const glm::vec3     handFwd = hands::forward(s.rot[hands::moveHand()]);
        t.expected                  = c.input == 1   ? 0.f
                                      : c.input == 2 ? 90.f
                                      : c.input == 4 ? glm::degrees(glm::asin(glm::clamp(handFwd.z, -1.f, 1.f)))
                                                     : -c.pitch;
    }
    if (pushed < noclipFlyDrive)
    {
        return;
    }
    const glm::vec3 to{p.origin[0], p.origin[1], p.origin[2]};
    const glm::vec3 d     = to - t.from;
    const float     level = za::sqrt(d.x * d.x + d.y * d.y);
    const float     moved = glm::length(d);
    const float     climb = moved > 0.f ? glm::degrees(za::atan2(d.z, level)) : 0.f;
    const float     least = 0.25f * stickTestWalk * static_cast<float>(noclipFlyDrive - noclipFlySkip) / 72.f;
    const bool      ok    = moved > least && za::fabs(climb - t.expected) <= noclipFlyTolerance;
    Con_Printf("noclip fly: %s: moved %.0f (at least %.0f), climb %.1f deg, expected %.1f%s\n",
               c.what,
               moved,
               least,
               climb,
               t.expected,
               ok ? "" : "  FAIL");
    t.tally.check(ok, "noclip fly test", c.what);
    if (c.input == 4)
    {
        Cbuf_AddText(va("vr_mock_hand_turn off %g 0 0\n", -noclipFlyHandUp));
    }
    moveAxes = glm::vec2{0.f};
    noclipFlyLookAt(0.f);
    ++t.index;
    t.frames = 0;
}

// vr_button_swap_test (Swap Face Buttons, vr_button_swap; run with a map loaded): presses the controllers' buttons as
// the headset would (into the frame's input, before anything reads it) and checks the keys the game gets: ABUTTON's
// +jump from A unswapped and from X swapped, never from the other; the triggers never swapped; a button held while the
// setting flips lets go of the key it pressed (none stuck); the key names follow (Key_KeynumToFriendlyString). Ends on
// "button swap test: N passed, M failed". The setting and ABUTTON's binding are put back.
// (+jump: the current seat's, CL_SeatInput()->jump: cl_input.c)

struct ButtonSwapCase
{
    float swap;
    int   hand;
    bool HandInput::* button;
    int               key;   // the key the game must hold (the only one of the face buttons' and stick clicks')
    bool              jumps; // the jump button held (ABUTTON +jump)
    int reload; // the hand whose flick is held (XBUTTON +flickreloadleft, RTHUMB +flickreloadright: the hand pressed), -1 none
    bool        flip; // the setting flipped while held
    const char* what;
};

constexpr ButtonSwapCase buttonSwapCases[] = {
    {0.f, HAND_MAIN, &HandInput::primary, K_ABUTTON, true, -1, false, "off: A sends ABUTTON (jumps)"},
    {0.f, HAND_OFF, &HandInput::primary, K_XBUTTON, false, HAND_OFF, false, "off: X sends XBUTTON (the left flick)"},
    {0.f, HAND_MAIN, &HandInput::stickClick, K_RTHUMB, false, HAND_MAIN, false, "off: the right stick's click (the right flick)"},
    {1.f, HAND_OFF, &HandInput::primary, K_ABUTTON, true, -1, false, "on: X sends ABUTTON (jumps)"},
    {1.f, HAND_MAIN, &HandInput::primary, K_XBUTTON, false, HAND_MAIN, false, "on: A sends XBUTTON (+flickreloadleft: the right flick)"},
    {1.f, HAND_OFF, &HandInput::secondary, K_BBUTTON, false, -1, false, "on: Y sends BBUTTON"},
    {1.f, HAND_MAIN, &HandInput::secondary, K_YBUTTON, false, -1, false, "on: B sends YBUTTON"},
    {1.f, HAND_MAIN, &HandInput::stickClick, K_LTHUMB, false, -1, false, "on: the right stick's click sends LTHUMB"},
    {1.f,
     HAND_OFF,
     &HandInput::stickClick,
     K_RTHUMB,
     false,
     HAND_OFF,
     false,
     "on: the left stick's click sends RTHUMB (+flickreloadright: the left flick)"},
    {1.f, HAND_MAIN, &HandInput::trigger, K_RTRIGGER, false, -1, false, "on: the right trigger stays RTRIGGER"},
    {0.f, HAND_MAIN, &HandInput::primary, K_ABUTTON, true, -1, true, "turned on while A is held: ABUTTON let go after"},
    {1.f, HAND_OFF, &HandInput::primary, K_ABUTTON, true, -1, true, "turned off while X is held: ABUTTON let go after"},
    {1.f, HAND_MAIN, &HandInput::primary, K_XBUTTON, false, HAND_MAIN, true, "turned off while A is held: the right flick let go after"},
};
constexpr int buttonSwapCaseCount = static_cast<int>(sizeof(buttonSwapCases) / sizeof(buttonSwapCases[0]));
constexpr int buttonSwapHold = 4; // frames a press is held before it is checked (its +jump runs from the command buffer)
constexpr int buttonSwapLetGo    = 4; // frames after the release before the next case
constexpr int buttonSwapKeys[]   = {K_ABUTTON, K_BBUTTON, K_XBUTTON, K_YBUTTON, K_LTHUMB, K_RTHUMB, K_RTRIGGER};
constexpr int buttonSwapBound[3] = {K_ABUTTON, K_XBUTTON, K_RTHUMB};
// (The hands' commands: the flick reload's, the reload buttons being gone, noreloadbtn; the shipped binds leave
// XBUTTON unbound and RTHUMB on vr_kick, which name no hand.)
constexpr const char* buttonSwapBinds[3] = {"+jump", "+flickreloadleft", "+flickreloadright"};

struct ButtonSwapTest
{
    bool           active{false};
    int            index{0};
    int            frames{0};
    bool           pressed{false};
    za::String     swapWas;
    za::String     bindsWas[3]; // ABUTTON's, XBUTTON's, RTHUMB's (set to +jump, +flickreloadleft, +flickreloadright)
    testkit::Tally tally;
};
ButtonSwapTest buttonSwapTest; // seat-shared: the test's own

void buttonSwapTest_f()
{
    ButtonSwapTest& t = buttonSwapTest;
    if (t.active || !vrActive() || cls.state != ca_connected || key_dest != key_game)
    {
        Con_Printf("button swap test: needs VR (the mock headset) and a map loaded, in the game; none running\n");
        return;
    }
    t         = ButtonSwapTest{};
    t.active  = true;
    t.swapWas = vr_button_swap.string;
    for (int i = 0; i < 3; i++)
    {
        t.bindsWas[i] = Key_Seat()->bindings[buttonSwapBound[i]] ? Key_Seat()->bindings[buttonSwapBound[i]] : "";
        Key_SetBinding(buttonSwapBound[i], buttonSwapBinds[i]);
    }
    Con_Printf("button swap test: %d cases\n", buttonSwapCaseCount);
}

// The test's press, into this frame's input (update, before anything reads it).
void buttonSwapTestInject(InputState& in)
{
    const ButtonSwapTest& t = buttonSwapTest;
    if (t.active && t.pressed)
    {
        const ButtonSwapCase& c    = buttonSwapCases[t.index];
        in.hands[c.hand].*c.button = true;
    }
}

void buttonSwapTestTick()
{
    ButtonSwapTest& t = buttonSwapTest;
    if (!t.active)
    {
        return;
    }
    constexpr const char* name = "button swap test";
    if (t.index >= buttonSwapCaseCount)
    {
        // The names: swapped, ABUTTON is named as X is unswapped (and back).
        Cvar_SetValueQuick(&vr_button_swap, 0.f);
        const za::String a = Key_KeynumToFriendlyString(K_ABUTTON), x = Key_KeynumToFriendlyString(K_XBUTTON);
        const za::String rs = Key_KeynumToFriendlyString(K_RTHUMB), ls = Key_KeynumToFriendlyString(K_LTHUMB);
        const za::String rt = Key_KeynumToFriendlyString(K_RTRIGGER);
        Cvar_SetValueQuick(&vr_button_swap, 1.f);
        const bool named = a == Key_KeynumToFriendlyString(K_XBUTTON) && x == Key_KeynumToFriendlyString(K_ABUTTON) &&
                           rs == Key_KeynumToFriendlyString(K_LTHUMB) && ls == Key_KeynumToFriendlyString(K_RTHUMB) &&
                           rt == Key_KeynumToFriendlyString(K_RTRIGGER) && a != x;
        Con_Printf("%s: %s swapped, ABUTTON is named \"%s\" (\"%s\" unswapped)\n",
                   name,
                   named ? "PASS" : "FAIL",
                   Key_KeynumToFriendlyString(K_ABUTTON),
                   a.cStr());
        t.tally.check(named);
        t.active = false;
        Cvar_Set("vr_button_swap", t.swapWas.cStr());
        for (int i = 0; i < 3; i++)
        {
            Key_SetBinding(buttonSwapBound[i], t.bindsWas[i].cStr());
        }
        t.tally.verdict(name);
        return;
    }
    const ButtonSwapCase& c = buttonSwapCases[t.index];
    if (t.frames == 0)
    {
        Cvar_SetValueQuick(&vr_button_swap, c.swap);
        t.pressed = true;
    }
    else if (t.frames == buttonSwapHold)
    {
        bool only = true;
        for (const int k : buttonSwapKeys)
        {
            only = only && (Key_Seat()->down[k] != 0) == (k == c.key);
        }
        const bool jumps               = (CL_SeatInput()->jump.state & 1) != 0;
        const bool reloads[HAND_COUNT] = {client::flickReloadHeld(HAND_OFF), client::flickReloadHeld(HAND_MAIN)};
        const bool ok                  = only && jumps == c.jumps && reloads[HAND_OFF] == (c.reload == HAND_OFF) &&
                                         reloads[HAND_MAIN] == (c.reload == HAND_MAIN);
        Con_Printf("%s: %s %s (held: key %s, jump %d, flick left %d right %d)\n",
                   name,
                   ok ? "PASS" : "FAIL",
                   c.what,
                   only ? Key_KeynumToString(c.key) : "another",
                   jumps ? 1 : 0,
                   reloads[HAND_OFF] ? 1 : 0,
                   reloads[HAND_MAIN] ? 1 : 0);
        t.tally.check(ok);
        if (c.flip)
        {
            Cvar_SetValueQuick(&vr_button_swap, c.swap != 0.f ? 0.f : 1.f);
        }
        t.pressed = false;
    }
    else if (t.frames == buttonSwapHold + buttonSwapLetGo)
    {
        bool none = (CL_SeatInput()->jump.state & 1) == 0 && !client::flickReloadHeld(HAND_OFF) &&
                    !client::flickReloadHeld(HAND_MAIN);
        for (const int k : buttonSwapKeys)
        {
            none = none && !Key_Seat()->down[k];
        }
        if (!none || c.flip)
        {
            Con_Printf("%s: %s %s (let go: no key held, no jump, no flick)\n", name, none ? "PASS" : "FAIL", c.what);
            t.tally.check(none);
        }
        ++t.index;
        t.frames = 0;
        return;
    }
    ++t.frames;
}

} // namespace

namespace qvr::input
{

float stickAxis(float v)
{
    return deadzone(v);
}

void init()
{
    Cmd_AddCommand("vr_checkbindings", checkBindings_f);
    Cmd_AddCommand("vr_bindings_reset", resetBindings_f);
    Cmd_AddCommand("vr_bindings_check", guardBindings); // what vr_startgame runs (tests)
    Cmd_AddCommand("vr_stick_curve_test", stickTest_f);
    Cmd_AddCommand("vr_stick_run_test", stickRun_f);
    Cmd_AddCommand("vr_button_swap_test", buttonSwapTest_f);
    Cmd_AddCommand("vr_stick_line_test", stickLine_f);
    Cmd_AddCommand("vr_noclip_fly_test", noclipFly_f);
    Cmd_AddCommand("vr_cheats_status", [] { Con_Printf("vr_cheats_status: %s\n", cheats::stateLine()); });
    Cmd_AddCommand("vr_move_report", moveReport_f);
    Cmd_AddCommand("vr_doubletap_test", doubleTapTest_f);
    armrun::init(); // vr_armrun_report, vr_armrun_test
}

// 1.0.1 (archive/ROUND22.md "Controls as if another controller": a player's left trigger jumped, his grips grabbed nothing, A
// did nothing: Ironwail's own gamepad bindings, LTRIGGER +jump, LSHOULDER/RSHOULDER "impulse 12"/"impulse 10", from a
// config run after Quake VR's). A controller with a grab on none of its keys is never a VR player's choice (no weapon,
// ladder or ledge can be taken in that hand; a config that rebinds only the left grip leaves the right one grabbing):
// the VR bindings again. Rebinding a grip to another grab command (an alias with "grab" in its name) is left alone.
void guardBindings()
{
    if (vr_bindings_guard.value == 0.f)
    {
        return;
    }
    bool grabs[HAND_COUNT] = {};
    for (const ButtonKeys& b : buttonKeys)
    {
        for (int h = 0; h < HAND_COUNT; ++h)
        {
            grabs[h] = grabs[h] || bindsGrab(b.key[h]);
        }
    }
    if (grabs[0] && grabs[1])
    {
        return;
    }

    const auto bound = [](int key) { return Key_Seat()->bindings[key] ? Key_Seat()->bindings[key] : ""; };
    q_snprintf(bindingsRepair,
               sizeof(bindingsRepair),
               "no grab on %s controller's keys (LTRIGGER \"%s\", LSHOULDER \"%s\", RSHOULDER \"%s\", ABUTTON \"%s\")",
               !grabs[0] && !grabs[1] ? "either"
               : !grabs[0]            ? "the left"
                                      : "the right",
               bound(K_LTRIGGER),
               bound(K_LSHOULDER),
               bound(K_RSHOULDER),
               bound(K_ABUTTON));
    Con_Warning(
        "Quake VR: %s: another config's gamepad bindings. Setting the controller bindings again (vr_bindings.cfg; "
        "vr_bindings_guard 0: never)\n",
        bindingsRepair);
    // Where they may have come from: the loose configs on the search path that ran at the start (a pak's are Quake's
    // own; only the game folder's own autoexec.cfg and config.cfg, vr_foreign_configs 0, and its own saved config).
    for (const searchpath_t* s = com_searchpaths; s; s = s->next)
    {
        for (const char* name : {"config.cfg", "autoexec.cfg", CONFIG_NAME})
        {
            const bool ran = (Cmd_ForeignConfigsAllowed() && ZA_STRCMP(name, CONFIG_NAME) != 0) ||
                             COM_SamePath(s->filename, com_gamedir);
            if (!s->pack && ran && Sys_FileType(va("%s/%s", s->filename, name)) == FS_ENT_FILE)
            {
                Con_Printf("  %s/%s\n", s->filename, name);
            }
        }
    }
    Cbuf_InsertText("exec vr_bindings.cfg\n");
}

void describeBindings(char* out, za::SizeT size)
{
    const auto bound = [](int key) { return Key_Seat()->bindings[key] ? Key_Seat()->bindings[key] : ""; };
    q_snprintf(out,
               size,
               "LTRIGGER \"%s\", RTRIGGER \"%s\", LSHOULDER \"%s\", RSHOULDER \"%s\", XBUTTON \"%s\", ABUTTON \"%s\", YBUTTON \"%s\", "
               "BBUTTON \"%s\"%s%s",
               bound(K_LTRIGGER),
               bound(K_RTRIGGER),
               bound(K_LSHOULDER),
               bound(K_RSHOULDER),
               bound(K_XBUTTON),
               bound(K_ABUTTON),
               bound(K_YBUTTON),
               bound(K_BBUTTON),
               bindingsRepair[0] ? "; set again at the start: " : "",
               bindingsRepair);
}

namespace
{
const InputState released; // (update: without VR, everything is released)

// The weapon wheel's button (vr_weaponwheel_button; vr_weaponwheel.cpp) held as the game got it (after every tool and
// mode that takes it: the flashlight's, a voice note's, the toolgun's...): vr_weaponwheel_hold seconds on, the wheel
// opens round that hand and the game's key is let go (its press reached the game at once: a tap must not wait; B and Y
// do nothing by default, vr_weapon_cycle_mode 0). Its letting go is then the wheel's (the pick), never the game's.
// The button's bit sent with the move (secondaryHeld, primaryHeld: the QC's QVR_VRBITS0_*HAND_SECONDARY) is held back
// while the hold may still open the wheel: on its press edge the server ejects a magazine (vr_reload_eject_button),
// breaks open the super shotgun, swings out the revolver's cylinder, so a hold that opened the wheel emptied the gun
// first (ROUND25 "holsterammo": the nailgun's 24 rounds fell out on the floor). Let go before the wheel opens (a tap),
// the bit goes for wheelTapPulse seconds then (a press edge the server sees, whatever its frame rate).
struct WheelHold
{
    bool   down[HAND_COUNT]{};       // held, as the game got it
    double since[HAND_COUNT]{};      // pressed at (realtime)
    bool   taken[HAND_COUNT]{};      // the wheel opened on this hold
    bool   withheld[HAND_COUNT]{};   // its bit held back from the move (the wheel could open on it)
    double pulseUntil[HAND_COUNT]{}; // a tap's bit sent until (realtime)
};
WheelHold        wheelHold; // seat-shared: the headset's controllers (one headset, one VR player)
constexpr double wheelTapPulse = 0.1;

[[nodiscard]] const ButtonKeys& wheelButtonKeys()
{
    const int kind = weaponwheel::buttonKind();
    return buttonKeys[kind == 1 ? 4 : kind == 2 ? 2 : 3]; // (stickClick, primary, secondary)
}

// The bit sent with the move for `button` of hand `h`, held (`down`) as the game got it: the wheel's button's held back
// while its hold may open the wheel, and a tap's sent for wheelTapPulse (WheelHold).
[[nodiscard]] bool wheelMoveBit(int h, bool HandInput::* button, bool down)
{
    if (button != wheelButtonKeys().button)
    {
        return down;
    }
    return realtime < wheelHold.pulseUntil[h] || (down && !wheelHold.withheld[h]);
}

// Once a frame, before the buttons: a hold long enough opens the wheel.
void wheelHoldFrame()
{
    WheelHold&        w = wheelHold;
    const ButtonKeys& b = wheelButtonKeys();
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (!w.down[h] || w.taken[h] || realtime - w.since[h] < weaponwheel::holdSeconds() || !weaponwheel::canOpen(h))
        {
            continue;
        }
        w.taken[h]    = true;
        const int key = swappedKeys(b, h, false).key[h]; // (the key its press sent: vr_button_swap)
        keyEvent(key, false);                            // (the game's key let go: the hook's reel, a held +speed)
        secondaryDown[h] = b.button == &HandInput::secondary ? false : secondaryDown[h];
        primaryDown[h]   = b.button == &HandInput::primary ? false : primaryDown[h];
        logButton(h, b, false, key, "the weapon wheel (held: it opens)");
        weaponwheel::open(h);
    }
}

// update's phases: a hand's button changed: whatever takes it first (a menu gesture, a tool, a mode), else its key.
void buttonChanged(const InputState& in, int h, const ButtonKeys& b, bool now)
{
    // The weapon wheel's button let go after it opened the wheel: the wheel's pick (wheelHoldFrame let the key go).
    if (!now && b.button == wheelButtonKeys().button && wheelHold.taken[h])
    {
        wheelHold.down[h] = wheelHold.taken[h] = wheelHold.withheld[h] = false;
        logButton(h, b, now, b.key[h], "the weapon wheel (let go: its pick)");
        weaponwheel::release(h);
        return;
    }
    // A menu gesture's button is the menu's alone (vr_menu_button: both stick clicks, Y).
    if (menuGestureButton(in, h, b.button, now))
    {
        logButton(h, b, now, b.key[h], "the menu gesture (vr_menu_button)");
        return;
    }
    // A take's in and out marks (vr_takes_chord: a grip held, then its hand's lower or upper button), during a take only.
    if (takes::controllerButton(h, static_cast<int>(posingButton(b.button)), now))
    {
        logButton(h, b, now, b.key[h], "a take's mark (vr_takes_chord)");
        return;
    }
    // Holster Setup takes every button while it runs (vr_holstersetup.cpp): nothing reaches the game.
    if (holstersetup::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "Holster Setup");
        return;
    }
    // So do Floor Calibration and the Pose Data Recorder (vr_floorcal.cpp, vr_poserec.cpp; not the menu button).
    if (floorcal::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "Floor Calibration");
        return;
    }
    if (poserec::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "the Pose Data Recorder");
        return;
    }
    // So does Edit Blade Shape (vr_bladeedit.cpp).
    if (bladeedit::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "Edit Blade Shape");
        return;
    }
    // And the Texture Studio's strokes while it paints (vr_humstudio.cpp).
    if (humlook::studioButton(h, static_cast<int>(posingButton(b.button)), now))
    {
        logButton(h, b, now, b.key[h], "Texture Studio");
        return;
    }
    // And Paint Barrel Mask (vr_barrelmask.cpp).
    if (barrelmask::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "Paint Barrel Mask");
        return;
    }
    // And the Pose Studio (vr_posestudio.cpp): the grips, triggers, B/Y (not A/X or the sticks: you walk).
    if (posestudio::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "the Pose Studio");
        return;
    }
    // The weapon posing mode takes the buttons pressed while it runs (vr_posing.cpp).
    if (posing::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "the weapon posing mode");
        return;
    }
    // The Arena Wave Editor: a trigger while it's open is its click (vr_waveeditor.cpp).
    if (waveeditor::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "the wave editor");
        return;
    }
    // A map's menu panel: a trigger with its laser on it is the menu's click there (vr_worldui.cpp).
    if (worldui::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "a map's menu panel");
        return;
    }
    // The Survival Arena's perk cards: a trigger with its laser on their panel picks (vr_arenacards.cpp).
    if (arenacards::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "the perk cards");
        return;
    }
    // The toolgun's hand: its trigger, B/Y (its menu) and X/A (the sticks); the other trigger while its physgun
    // holds something (vr_toolgun.cpp).
    if (toolgun::button(h, posingButton(b.button), now))
    {
        logButton(h, b, now, b.key[h], "the toolgun");
        return;
    }
    // The off hand's upper button at the mouth records a voice note instead (not while that hand holds
    // the flashlight or is at it on the head: its Y turns it round in the fist, clips it on the head or
    // takes it off; a note's release always ends it).
    if (h == HAND_OFF && b.button == &HandInput::secondary && (!now || !flashlight::wantsSecondary(HAND_OFF)) &&
        voicenotes::offhandButton(now))
    {
        logButton(h, b, now, b.key[h], "a voice note");
        return;
    }
    // In a multiplayer game with voice chat on push-to-talk (and Voice Notes off), the same button at the mouth talks.
    if (h == HAND_OFF && b.button == &HandInput::secondary && voicechat::offhandButton(now))
    {
        logButton(h, b, now, b.key[h], "push-to-talk");
        return;
    }
    // With the motion recorder armed, its record button (vr_motion_button) starts and ends a take instead.
    if (motion::button(h, b.button, now))
    {
        logButton(h, b, now, b.key[h], "the motion recorder");
        return;
    }
    // With the animation recorder armed, its record button (vr_ar_button) starts and ends a recording instead.
    if (animrec::button(h, b.button, now))
    {
        logButton(h, b, now, b.key[h], "the animation recorder");
        return;
    }
    // At a holster with a weapon in it (or one bound), the magnetic holsters' bind button binds it to the
    // holster or unbinds it (vr_magholster_button; vr_magholster.cpp): its key is never sent.
    // (crouchtut: a press of the stick whose key kicks binds only from a hand holding a weapon, still: else it kicks.)
    const char* bound  = b.key[h] > 0 ? Key_Seat()->bindings[b.key[h]] : nullptr;
    const bool  kicker = b.button == &HandInput::stickClick && bound && !q_strncasecmp(bound, "vr_kick", 7);
    if (magholster::button(h, b.button, now, kicker))
    {
        logButton(h, b, now, b.key[h], "the magnetic holsters");
        return;
    }
    // A stick press chosen for the crouch toggle (vr_crouch_button 2 or 3) does only that.
    if (b.button == &HandInput::stickClick && seated::stickPress(h, now))
    {
        logButton(h, b, now, b.key[h], "the crouch toggle");
        return;
    }
    // A stick press chosen to start bullet time (vr_bullettime_trigger) does only that in the game; its
    // bound key (LTHUMB: +speed, RTHUMB: vr_kick by default) is never sent.
    if (b.button == &HandInput::stickClick && bullettime::stickPress(h, now))
    {
        logButton(h, b, now, b.key[h], "bullet time");
        return;
    }
    // A grip in a holster zone switched to dragging takes hold of it (vr_holster_zone_<kind>_drag): never the
    // game's (no gun drawn or put away there).
    if (b.button == &HandInput::grip && zones::dragGrip(h, now))
    {
        logButton(h, b, now, b.key[h], "a holster zone's drag");
        return;
    }
    // An empty hand at the cord's handle of the chainsaw in the other takes the cord (vr_chainsaw.cpp).
    if (b.button == &HandInput::grip && chainsaw::grip(h, now))
    {
        return;
    }
    // A hand at the chest flashlight switches it (trigger) or takes it (grip) instead; the
    // upper button (B/Y) clips it on a gun or takes it off (the flashlight's grip then).
    if (b.button == &HandInput::trigger || b.button == &HandInput::grip || b.button == &HandInput::secondary)
    {
        const auto fb = b.button == &HandInput::trigger ? flashlight::Button::Trigger
                        : b.button == &HandInput::grip  ? flashlight::Button::Grip
                                                        : flashlight::Button::Secondary;
        if (now)
        {
            flashlight::notePress(h); // (before the lighter, which may take the press: the probe's presslit)
        }
        if (fb != flashlight::Button::Secondary && lighter::button(h, fb == flashlight::Button::Grip, now))
        {
            return;
        }
        if (flashlight::button(h, fb, now))
        {
            for (int g = 0; g < 2; g++) // (either hand: a release can pass the torch to the other one)
            {
                if (flashlight::tookGrip(g))
                {
                    keyEvent(buttonKeys[1].key[g], false); // the grip's key
                }
            }
            logButton(h, b, now, b.key[h], "the flashlight");
            return;
        }
    }
    // The floating keyboard's: a key pressed, its bar dragged or its corner resized with the trigger, a grip on it drags it.
    if ((b.button == &HandInput::trigger && vkeyboard::trigger(h, now)) ||
        (b.button == &HandInput::grip && vkeyboard::grip(h, now)))
    {
        logButton(h, b, now, b.key[h], "the floating keyboard");
        return;
    }
    // A grip on the menu panel's frame takes hold of it (vr_menu_grab).
    if (b.button == &HandInput::grip && menuui::gripButton(h, now))
    {
        logButton(h, b, now, b.key[h], "the menu panel's grab");
        return;
    }
    // A trigger pointing at the menu is its mouse button.
    const int key = b.button == &HandInput::trigger ? menuui::triggerKey(h, now, b.key[h]) : b.key[h];
    logButton(h, b, now, key, nullptr);
    keyEvent(key, now);
    if (b.button == wheelButtonKeys().button)
    {
        if (!now && wheelHold.down[h] && wheelHold.withheld[h])
        {
            wheelHold.pulseUntil[h] = realtime + wheelTapPulse; // (a tap: its bit now, as a press the server sees)
        }
        wheelHold.down[h]     = now;
        wheelHold.since[h]    = now ? realtime : wheelHold.since[h];
        wheelHold.taken[h]    = false;
        wheelHold.withheld[h] = now && key_dest == key_game && weaponwheel::holdsButtonBack(h);
    }
    if (b.button == &HandInput::secondary)
    {
        secondaryDown[h] = now;
    }
    else if (b.button == &HandInput::primary)
    {
        primaryDown[h] = now;
    }
    if (now && key_dest == key_menu && !vr_disablehaptics.value)
    {
        // A click under the finger, as the old engine gave in menus.
        pendingHapticsNow().pushBack({realtime, h, 0.02f, 150.f, 0.3f});
    }
}

// The turning stick taken from aiming (a menu, a mode, swimming, another Teleport choice): an aim under way cancelled.
void teleportStickOff(const SeatCtx& ctx, TeleportStick& teleStick)
{
    if (teleStick.aiming)
    {
        teleport::stickAim(ctx, 1 - hands::moveHand(), false, true);
    }
    teleStick = TeleportStick{};
}

// The turning stick `st` of hand `hand` in the game (TeleportStick): true while it is the teleport's (no turning, no
// +moveup, no walking).
[[nodiscard]] bool teleportStick(const SeatCtx& ctx, TurnState& state, glm::vec2 st, int hand, const localmotion::Sample& motion)
{
    TeleportStick& t = state.teleport;
    t.ran            = true;
    if (!teleport::stickMode() || !motion.valid || motion.waterLevel >= 2)
    {
        teleportStickOff(ctx, t);
        t.ran = true;
        return false;
    }
    const float len = glm::length(st);
    if (len < 0.3f)
    {
        t.armed    = true;
        t.settling = false;
    }
    if (t.settling)
    {
        return true;
    }
    if (!t.aiming)
    {
        if (!t.armed || st.y <= 0.7f || za::fabs(st.x) >= 0.5f * st.y)
        {
            if (za::fabs(st.x) > 0.3f)
            {
                t.armed = false; // turning: no aim until back in the middle
            }
            return false;
        }
        t.aiming            = true;
        t.armed             = false;
        state.snapTurnArmed = false;
    }
    if (st.y < -0.5f)
    {
        t.aiming   = false;
        t.settling = true;
        teleport::stickAim(ctx, hand, false, true);
        return true;
    }
    if (len < 0.3f)
    {
        t.aiming = false;
        teleport::stickAim(ctx, hand, false, false);
        return false;
    }
    teleport::stickAim(ctx, hand, true, false);
    return true;
}

void routeSticksTo(const SeatCtx& ctx, TurnState& state, const InputState& in, const HandInput& off, const HandInput& main, bool active);

// The sticks: the menu's keys, a tool's or mode's, or walking and turning.
void routeSticks(const InputState& in, const HandInput& off, const HandInput& main, bool active)
{
    const auto ctx       = seat::currentCtx({});
    auto&      state     = turnStates.get(ctx);
    auto&      teleStick = state.teleport;
    teleStick.ran        = false;
    routeSticksTo(ctx, state, in, off, main, active);
    if (!teleStick.ran)
    {
        teleportStickOff(ctx, teleStick);
        (void)slide::stickGesture(main.stick, false); // (a menu or a tool has the sticks: no slide gesture held)
        (void)seated::stickDown(main.stick.x, main.stick.y, false, false); // (nor the crouch toggle's)
    }
    slide::frame();         // (vr_slide_test)
    seated::testFrame(ctx); // (vr_crouch_toggle_test)
}

void routeSticksTo(const SeatCtx& ctx, TurnState& state, const InputState& in, const HandInput& off, const HandInput& main, bool active)
{
    const bool menu = key_dest != key_game;
    if (menu)
    {
        // The off hand's stick navigates and changes values (the arrow keys). The main hand's only
        // scrolls (on a page with a scrollbar) or moves the selection up and down: its left and
        // right do nothing, so that navigating never changes a setting by accident (round 20).
        if (glm::length(off.stick) > 0.3f || glm::length(main.stick) > 0.3f)
        {
            menuui::sticksPushed(); // (a grip held on the panel is the fine modifier, not its grab)
        }
        const bool scrolls = menuui::scrollStick(main.stick.y);
        if (scrolls && za::fabs(main.stick.y) > 0.3f)
        {
            mainStickScrolls = true;
        }
        else if (za::fabs(main.stick.x) < 0.3f && za::fabs(main.stick.y) < 0.3f)
        {
            mainStickScrolls = false;
        }
        glm::vec2 stick = off.stick;
        if (!scrolls && !mainStickScrolls)
        {
            stick.y += main.stick.y;
        }
        stickKey(stickKeys[0], stick.y, true);
        stickKey(stickKeys[1], -stick.y, true);
        stickKey(stickKeys[2], -stick.x, true);
        stickKey(stickKeys[3], stick.x, true);
        moveAxes = glm::vec2{0.f};
    }
    else if (waveeditor::shown())
    {
        // The Arena Wave Editor open: the sticks are its wheel (no walking, no turning).
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        (void)waveeditor::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else if (poselive::sticksTaken())
    {
        // The Pose Studio's Live mode paused: either stick left or right scrubs its tape (no walking, no turning).
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        poselive::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else if (toolgun::sticksTaken())
    {
        // The toolgun's physgun holding something, or its X/A held: the sticks move and turn what it holds or places
        // (no walking, no turning).
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        toolgun::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else if (holstersetup::active())
    {
        // Holster Setup: the player stands still (the game paused); the stick of a hand holding a holster resizes it.
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        holstersetup::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else if (barrelmask::active())
    {
        // Paint Barrel Mask: the player stands still; the pointing hand's stick sizes the brush.
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        barrelmask::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else if (bladeedit::active())
    {
        // Edit Blade Shape: the player stands still while the hands shape the blade.
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        bladeedit::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else if (posing::active())
    {
        // Posing: the player stands still; the confirming hand's stick turns the floating weapon.
        for (StickKey& k : stickKeys)
        {
            stickKey(k, 0.f, false);
        }
        moveAxes = glm::vec2{0.f};
        posing::sticks(in.hands[HAND_OFF].stick, in.hands[HAND_MAIN].stick);
    }
    else
    {
        // (A map's menu panel under the turning hand's laser that scrolls: its stick's up and down scroll it, vr_worldui.cpp.)
        glm::vec2 turning = main.stick;
        if (worldui::stick(1 - hands::moveHand(), turning.y))
        {
            turning.y = 0.f;
        }
        const auto motion = localmotion::sample(ctx);
        const bool aims   = teleportStick(ctx, state, turning, 1 - hands::moveHand(), motion);
        // (vr_slide: the turning stick pulled straight down slides, and is then no +movedown and no turn: only on foot
        // out of the water, where +movedown does nothing -- swimming or flying it is +movedown as ever.)
        // A remote snapshot reports immersion but has no movetype. Keep land gestures available there.
        const bool onFoot = !motion.valid || ((motion.walking || !svstatus::local().active) && motion.waterLevel < 2);
        const bool slides = slide::stickGesture(turning, !aims && vr_slide.value != 0.f && onFoot && !flatplay::active());
        // (vrkick2, vr_stick_up: the turning stick flicked straight up on foot kicks (1; 0 nothing, the default since
        // noreloadbtn), and is then no +moveup: on foot out of the water it does nothing -- swimming or flying it is +moveup.)
        const bool kicks = flatkick::vrStickUp(turning.x,
                                               turning.y,
                                               !aims && onFoot && !flatplay::active() && key_dest == key_game);
        // (crouchtut, vr_crouch_button 1: pulled straight down on foot it toggles the crouch, unless running fast
        // enough for vr_slide's slide, which then wins; swimming or flying it is +movedown as ever.)
        const float runSpeed = motion.valid ? glm::length(glm::vec2{motion.velocity.x, motion.velocity.y}) : 0.f;
        const bool  crouches = seated::stickDown(turning.x,
                                                 turning.y,
                                                 !aims && onFoot && !flatplay::active(),
                                                 vr_slide.value != 0.f && runSpeed >= vr_flat_slide_min.value);
        stickKey(stickKeys[0], aims || kicks ? 0.f : turning.y, false);
        stickKey(stickKeys[1], aims || slides || crouches ? 0.f : -turning.y, false);
        stickKey(stickKeys[2], 0.f, false);
        stickKey(stickKeys[3], 0.f, false);
        // (vr_stick_curve_test drives the moving stick while it runs.)
        const glm::vec2 moving = aims ? glm::vec2{0.f} : stickTest.active ? stickTest.stick : off.stick;
        moveAxes               = moveHold(moveStick(moving), CLAMP(0.f, static_cast<float>(host_frametime), 0.1f));
        stickDebug(off.stick);
        if (active && !aims && !slides && !crouches)
        {
            // (vr_debug_stick_turn: a held push for an unworn headset's tests, spacewarp3)
            turn(za::clamp(turning.x + vr_debug_stick_turn.value, -1.f, 1.f), state.snapTurnArmed);
        }
    }
}

} // namespace

const char* menuButtonName()
{
    return vr_menu_button.value >= 1.f ? "menu button or both sticks" : "menu button";
}

void update(const InputState& tracked)
{
    // Without VR, everything is released (keys held when the session ends must come up).
    const bool active = vrActive();
    InputState raw    = active ? tracked : released;
    buttonSwapTestInject(raw); // (vr_button_swap_test's press)
    debounceStickClicks(raw);
    // Doom on the wrist gadget with the focus takes the gadget hand's stick and buttons (its menu button stays
    // Quake's): Quake sees them let go meanwhile (vr_doom.hpp).
    InputState masked;
    const bool doomTakes = doom::takesOffHand(raw);
    if (doomTakes)
    {
        masked      = raw;
        const int g = hands::gadgetHand();
        HandInput none;
        none.menu       = raw.hands[g].menu;
        masked.hands[g] = none;
    }
    const InputState& in = doomTakes ? masked : raw;

    // The sticks by what they do: the moving one (vr_stick_swap: the right), the turning one.
    const HandInput& off  = in.hands[hands::moveHand()];
    const HandInput& main = in.hands[1 - hands::moveHand()];

    // Where the hands point at the menu, before the trigger clicks there.
    vkeyboard::update(hands::current()); // (first: a laser on the keyboard is not the menu's)
    menuui::update(hands::current());

    // vr_menu_button's ways to the menu: Y or B held (the stick chord and Y pressed: with the buttons, below).
    for (int h = 0; h < HAND_COUNT; h++)
    {
        menuGestures.press[h] = false;
    }
    menuHold(secondaryDown);
    wheelHoldFrame(); // (the weapon wheel's button held: it opens)

    for (int h = 0; h < HAND_COUNT; h++)
    {
        for (const ButtonKeys& b : buttonKeys)
        {
            const bool now = in.hands[h].*b.button;
            if (now != previous.hands[h].*b.button)
            {
                buttonChanged(in, h, swappedKeys(b, h, now), now);
            }
        }

        // The menu button, or a gesture standing for it (a press for one frame).
        const bool menuNow      = in.hands[h].menu || menuGestures.press[h];
        const bool menuBefore   = menuGestures.menuWas[h];
        menuGestures.menuWas[h] = menuNow;
        if (menuNow == menuBefore ||
            (!holstersetup::button(h, posing::Button::Menu, menuNow) &&
             !bladeedit::button(h, posing::Button::Menu, menuNow) && !barrelmask::button(h, posing::Button::Menu, menuNow) &&
             !posestudio::button(h, posing::Button::Menu, menuNow) && !posing::button(h, posing::Button::Menu, menuNow)))
        {
            menuButton(h, menuNow, menuBefore, menuGestures.press[h] ? menuGestures.source[h] : "menu button");
        }
    }

    // A grip pressed on the way to the flashlight takes it as the hand comes to rest there: the game saw the press,
    // it sees the grip let go now (the release is the flashlight's).
    flashlight::lateGrips();
    zones::dragFrame(); // (a holster zone held by a hand follows it)
    for (int g = 0; g < HAND_COUNT; g++)
    {
        if (flashlight::tookGrip(g))
        {
            keyEvent(buttonKeys[1].key[g], false);
        }
    }

    routeSticks(in, off, main, active);

    updateComfort();
    stickTestTick();
    buttonSwapTestTick();
    previous = in;
    if (!playbackCommands.empty())
    {
        Cbuf_InsertText(playbackCommands.cStr());
        playbackCommands.clear();
    }
    runHaptics();
}

// (flatseatleak) The readers below are of the headset's controllers: none of them is the desk seat's (mixed seats,
// SPLITSCREEN.md section 44: it plays flat beside the headset on the desktop's keyboard, mouse and pads). His view has no
// comfort vignette of the headset's motion, his move no face buttons of its controllers, his pad's keys no swap of theirs.
float comfortVignette()
{
    const float strength = CLAMP(0.f, vr_comfort_vignette_strength.value, 1.f);
    return vr_comfort_vignette.value != 0.f && !seat::currentIsDesk() ? strength * comfortMotion.amount : 0.f;
}

bool secondaryHeld(int hand)
{
    return hand >= 0 && hand < HAND_COUNT && !seat::currentIsDesk() &&
           wheelMoveBit(hand, &HandInput::secondary, secondaryDown[hand]) && key_dest == key_game;
}

bool secondaryPressed(int hand)
{
    return hand >= 0 && hand < HAND_COUNT && !seat::currentIsDesk() && previous.hands[hand].secondary;
}

bool mirroredKey(int key)
{
    return key > 0 && key < MAX_KEYS && !seat::currentIsDesk() && keyMirrored[key];
}

bool primaryHeld(int hand)
{
    return hand >= 0 && hand < HAND_COUNT && !seat::currentIsDesk() &&
           wheelMoveBit(hand, &HandInput::primary, primaryDown[hand]) && key_dest == key_game;
}

} // namespace qvr::input

// A key as the player finds it (Key_KeynumToFriendlyString: the binding pages, messages naming a key): swapped, a face
// button's or stick click's key comes from the other controller's button (ABUTTON from X), so it is named by that one.
// The VR controllers only (an SDL gamepad's keys are its own: VR off). The six keys swap in pairs, so this is its own
// inverse.
extern "C" int VR_ButtonSwapKey(int key)
{
    if (vr_enabled.value == 0.f || vr_button_swap.value == 0.f)
    {
        return key;
    }
    for (const ButtonKeys& b : buttonKeys)
    {
        if (swappable(b) && (key == b.key[0] || key == b.key[1]))
        {
            return key == b.key[0] ? b.key[1] : b.key[0];
        }
    }
    return key;
}

// The speed button's going down (IN_SpeedDown): with vr_sprint_toggle, a switch to the other speed, or back.
extern "C" void VR_SpeedPressed()
{
    if (vr_sprint_toggle.value != 0.f)
    {
        sprintToggle() = {!sprintToggle().on};
    }
}

// The speed button's state for every run-or-walk choice: held, or with vr_sprint_toggle its switch.
extern "C" int VR_SpeedButton(int held)
{
    return vr_sprint_toggle.value != 0.f ? sprintToggle().on : held != 0;
}

namespace
{
// Noclip flies where what steers points (his ask, 2026-11-21: "always go towards where the camera is pointing"). The
// server's SV_NoclipMove takes a tracked-hands client's move (a headset's, and the flatscreen mode's: QVR_BUTTON_HANDSTRACKED)
// along the head's level yaw and its upmove doubled straight up (VR_NoclipAngles), so the flight's pitch is put here: a
// push along `steer` (pitch, yaw) becomes its level part on forward and side and its rise on upmove, at half (the server
// doubles it). The up and down keys (jump, crouch) keep going straight up and down.
// Read this seat's authoritative movement mode, including on a remote connection.
bool noclipFlies()
{
    return CL_NoclipActive() && (qvr::vrActive() || qvr::flatplay::active());
}

// The push `fwd`, `side` (any length: the speed is in them) along `steer`'s yaw and pitch, into the head's level frame.
void flyMove(const glm::vec3& steer, float headYaw, float fwd, float side, float* forwardmove, float* sidemove, float* upmove)
{
    glm::vec3 f, r, u, vfwd, vright, vup;
    qvr::hands::angleVectors({steer.x, steer.y, 0.f}, f, r, u);
    qvr::hands::angleVectors({0.f, steer.y, 0.f}, vfwd, r, vup); // (r: the steer's level right)
    const glm::vec3 move = fwd * f + side * r;
    qvr::hands::angleVectors({0.f, headYaw, 0.f}, vfwd, vright, vup);
    *forwardmove += glm::dot(move, vfwd);
    *sidemove += glm::dot(move, vright);
    *upmove += move.z * 0.5f;
}
} // namespace

// Thumbstick locomotion. Running or walking as with the keyboard (walking: cl_alwaysrun 0, the
// default; the speed button switches): running is cl_movespeedkey times the speed, and the stick, being
// analog, moves at cl_forwardspeed in every direction (as the old engine did), on the response curve and never past
// sv_maxspeed (moveSpeed: a full push is the most the server gives; vr_move_autorun eases a walk into a run). The server steers by
// the head (.v_viewangle): with
// vr_movement_mode 1 the stick moves relative to the head; with 0 it moves where the moving hand
// (hands::moveHand) points, with 2 the left hand, 3 the right hand, with 4 where the torso faces (hands::State::bodyYaw),
// expressed relative to the head. Either way, pointing what steers up or down while pushing forward swims up or down (from
// the old engine's VR_Move): that hand, or the head in modes 1 and 4 (the torso's direction is only a yaw).
extern "C" void VR_AdjustMove(float* forwardmove, float* sidemove, float* upmove)
{
    // A menu over the game (flat or VR; the game running on under it: live preview, multiplayer): the player stops.
    // Its opening lets every held movement button go (keys, console +commands: CL_ReleaseMoveButtons), so nothing
    // resumes on its close until pressed again; while it is open no move at all (keys, sticks, mouse, gamepad).
    // Mixed seats (SPLITSCREEN.md section 44): the desk seat plays flat beside the headset, and nothing of the headset's
    // controllers is his -- the moving stick, its double tap, the arm swing, the walk into a run, the stick's speed last
    // asked -- nor the headset player's tools that pause his walking (flatseatleak; his words 2026-12-01: "When the VR
    // player moves with the thumbstick, the flatscreen player is incorrectly moved as well"). His keys and pads only.
    const bool desk     = seat::currentIsDesk();
    const bool menuOver = key_dest == key_menu; // (the seat's own beside a desk seat: Seat::keyDest)
    bool&      wasOver  = menuWasOver.get(seat::currentCtx());
    if (menuOver && !wasOver)
    {
        CL_ReleaseMoveButtons();
        sprintToggle() = {};
        if (!desk)
        {
            doubleTap = {};
        }
    }
    wasOver = menuOver;
    if (desk)
    {
        sprintToggleFrame(!menuOver && (*forwardmove != 0.f || *sidemove != 0.f));
        if (menuOver)
        {
            *forwardmove = 0.f;
            *sidemove    = 0.f;
            *upmove      = 0.f;
        }
        else if (noclipFlies() && (*forwardmove != 0.f || *sidemove != 0.f))
        {
            // (noclip: his keys fly where his view looks, as flat play's)
            const glm::vec3 look{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
            const float     keyFwd  = *forwardmove;
            const float     keySide = *sidemove;
            *forwardmove            = 0.f;
            *sidemove               = 0.f;
            flyMove(look, look.y, keyFwd, keySide, forwardmove, sidemove, upmove);
        }
        return;
    }
    armrun::step(!menuOver); // (the arm-swing sprint's detector: every move, the stick pushed or not)
    armrun::noteSpeed(0.f);  // (none unless the stick asks for some below: armrun::runningArms)
    sprintToggleFrame(!menuOver && (moveAxes != glm::vec2{0.f} || *forwardmove != 0.f || *sidemove != 0.f));
    doubleTapFrame(menuOver ? glm::vec2{0.f} : moveAxes);
    // The Weapon Studio's window owns his move keys while it is open -- W A S D and Q E fly its drawn camera there
    // (vr_weaponstudio.cpp) -- so his own walking is paused for those frames, whatever his keys and his sticks were
    // pressed to. Nothing here is kept, so the window's Close gives the walking back exactly as it was; his looking is
    // untouched either way.
    // The flatscreen fly camera likewise: its W A S D fly the camera, and he stands still (vr_flycam.cpp).
    if (menuOver || weaponstudio::active() || flycam::on())
    {
        *forwardmove   = 0.f;
        *sidemove      = 0.f;
        *upmove        = 0.f;
        lastStickSpeed = 0.f;
        return;
    }

    noclipFlyTick(forwardmove, sidemove, upmove); // (vr_noclip_fly_test's push)
    const float m = glm::length(moveAxes);
    // vr_nav_follow (vr_navfollow.cpp): walked after another player along the navmesh, as his own keys would, till his
    // own move, look or jump hands it back.
    if (navfollow::clientMove(forwardmove, sidemove, upmove, m != 0.f))
    {
        lastStickSpeed = 0.f;
        return;
    }
    // Noclip: the keys' push flies where the camera looks (the head; the flatscreen mode's view).
    const bool flies = noclipFlies();
    const glm::vec3 lookAngles = hands::current().valid ? hands::current().headAngles
                                                        : glm::vec3{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
    if (flies && (*forwardmove != 0.f || *sidemove != 0.f))
    {
        const float keyFwd  = *forwardmove;
        const float keySide = *sidemove;
        *forwardmove        = 0.f;
        *sidemove           = 0.f;
        flyMove(lookAngles, lookAngles.y, keyFwd, keySide, forwardmove, sidemove, upmove);
    }
    // The speed button's choice (held or vr_sprint_toggle's switch, against the Default Speed); a double tap's, the
    // Default Speed's other whatever the button says (his ask, 2026-11-21: with Default Speed: Run it walks).
    const bool running = doubleTap.phase == DoubleTap::Running
                             ? cl_alwaysrun.value == 0.f
                             : (VR_SpeedButton(seat::current().input.speed.state & 1) != 0) != (cl_alwaysrun.value != 0.f);
    const float threshold = CLAMP(0.1f, vr_move_autorun_threshold.value, 1.f);
    const float dt        = CLAMP(0.f, static_cast<float>(host_frametime), 0.1f);
    autorunBlend          = !autorunOn(running) || m == 0.f ? 0.f
                            : m >= threshold                ? za::min(1.f, autorunBlend + dt / autorunRiseSeconds)
                                                            : za::max(0.f, autorunBlend - dt / autorunFallSeconds);
    if (m == 0.f)
    {
        lastStickSpeed = 0.f;
        return;
    }

    // The push's direction (length 1) at the curve's speed (moveSpeed); swimming up or down as fast relatively.
    // The arm-swing sprint (vr_armrun): its top speed, between the walk and the run, in place of the running or walking one.
    const bool  armSwing = armrun::on();
    const float armTop   = armSwing ? armrun::topSpeed(moveTopSpeed(false), moveTopSpeed(true)) : 0.f;
    const float speed    = armSwing ? moveRamp(armTop, moveCurve(m, vr_move_curve.value), moveMinSpeed())
                                    : moveSpeed(m, running, autorunBlend, vr_move_curve.value, moveMinSpeed());
    armrun::noteSpeed(speed);
    const float         speedScale = cl_forwardspeed.value > 0.f ? speed / (m * cl_forwardspeed.value) : 0.f;
    const glm::vec2     dir        = moveAxes / m;
    const hands::State& s          = hands::current();

    float fwd  = dir.y;
    float side = dir.x;

    const int mode = static_cast<int>(vr_movement_mode.value);
    // 2 the left hand, 3 the right hand; 0 the moving stick's (1: the head steers; 4: the torso).
    const bool handSteers = mode != 1 && mode != 4;
    const int  hand       = mode == 2 ? HAND_OFF : mode == 3 ? HAND_MAIN : hands::moveHand();
    if (flies)
    {
        // Noclip: the stick flies where what steers points: the steering hand, the head, or the torso's yaw at the
        // head's pitch.
        const glm::vec3 steer = !s.valid     ? lookAngles
                                : mode == 4  ? glm::vec3{s.headAngles.x, s.bodyYaw, 0.f}
                                : handSteers ? s.rot[hand]
                                             : s.headAngles;
        flyMove(steer, s.valid ? s.headAngles.y : lookAngles.y, fwd * speed, side * speed, forwardmove, sidemove, upmove);
        lastStickSpeed = speed;
        return;
    }
    if (s.valid && mode == 4)
    {
        glm::vec3 tfwd, tright, tup, vfwd, vright, vup;
        hands::angleVectors({0.f, s.bodyYaw, 0.f}, tfwd, tright, tup);
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, vfwd, vright, vup);
        const glm::vec3 move = dir.y * tfwd + dir.x * tright;
        fwd                  = glm::dot(move, vfwd);
        side                 = glm::dot(move, vright);
    }
    else if (s.valid && handSteers)
    {
        glm::vec3 lfwd, lright, lup;
        hands::angleVectors(s.rot[hand], lfwd, lright, lup);

        // Pointing (nearly) straight up or down: steer with the hand's up vector instead.
        if (za::fabs(lfwd.z) > 0.8f)
        {
            if (lfwd.z < -0.8f)
            {
                lfwd = -lfwd;
            }
            else
            {
                lup = -lup;
            }
            za::genericSwap(lup, lfwd);
        }

        // Tilting the hand must not change the speed.
        const float     fac  = 1.f / za::fmax(za::fabs(lup.z), 0.2f);
        const glm::vec3 move = (dir.y * lfwd + dir.x * lright) * fac;

        glm::vec3 vfwd, vright, vup;
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, vfwd, vright, vup);
        fwd  = glm::dot(move, vfwd);
        side = glm::dot(move, vright);
        // (A rolled hand's compensation never past the push: the top speed stays the top.)
        if (const float l = za::sqrt(fwd * fwd + side * side); l > 1.f)
        {
            fwd /= l;
            side /= l;
        }
    }

    *forwardmove += fwd * speed;
    *sidemove += side * speed;
    lastStickSpeed = speed * za::sqrt(fwd * fwd + side * side);

    if (s.valid)
    {
        // Swimming up or down follows what steers: the steering hand, or the head (modes 1 and 4).
        const glm::vec3 steerFwd = handSteers ? hands::forward(s.rot[hand]) : hands::forward(s.headAngles);
        *upmove += cl_upspeed.value * moveAxes.y * steerFwd.z * speedScale;
    }
}

namespace qvr::input
{

namespace
{
bool jumping = false; // roomscaleJump: the jump key held (the head rising)
} // namespace

void roomscaleJump(const hands::State& s)
{
    // (Seated: never; sitting up quickly would raise the head over the standing height: vr_seated.hpp.)
    const bool rising = vr_roomscale_jump.value && !seated::active() && vrActive() && s.valid && key_dest == key_game &&
                        !posing::active() && !holstersetup::active() &&
                        s.headVel.z > vr_roomscale_jump_threshold.value && s.headHeight > vr_height_calibration.value;
    if (rising != jumping)
    {
        jumping = rising;
        Cbuf_AddText(rising ? "+jump\n" : "-jump\n");
    }
}

// A tap while standing arms the next move. Once moving, an idle
// timeout disarms it. Never replay a speed key or a stick gesture.
void saveControls(savefx::Writer& w)
{
    const SprintToggle& t = sprintToggle();
    w.u8(t.on);
    w.u8(t.moved);
    w.f32(t.stillSince < 0 ? -1.f : static_cast<float>(za::clamp(realtime - t.stillSince, 0., sprintToggleIdleSeconds)));
}

void restoreControls(savefx::Reader& r)
{
    const auto  on = r.u8(), moved = r.u8();
    const float idle = r.f32();
    if (!r.ok || on > 1 || moved > on ||
        !(idle == -1.f || (moved && idle >= 0 && idle <= static_cast<float>(sprintToggleIdleSeconds))))
        return;
    if (vr_sprint_toggle.value != 0.f)
        sprintToggle() = {on != 0, moved != 0, idle < 0 ? -1. : realtime - idle};
}

namespace
{
// (The signing-on seat's own: another player joining leaves the others' running as it is.)
void resetSprintToggle(const SeatCtx& ctx)
{
    sprintToggles.get(ctx) = SprintToggle{};
    if (!seat::currentIsDesk())
    {
        doubleTap = {};
    }
}

// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the sprint toggle (a new map or a load waits for
// you to move again).
mem::Reset inputClientStateReset{"input", mem::ResetEvent::ClientState, mem::ResetPhase::State, &resetSprintToggle};
} // namespace

void parseHaptic()
{
    const int   hand      = MSG_ReadByte();
    const float delay     = MSG_ReadFloat();
    const float duration  = MSG_ReadFloat();
    const float frequency = MSG_ReadFloat();
    const float amplitude = MSG_ReadFloat();

    queueHaptic(hand, delay, duration, frequency, amplitude);
}

void queueHaptic(int hand, float delay, float duration, float frequency, float amplitude)
{
    // At most 10 s ahead (a NaN or a huge delay would never come due: kept for ever), at most 64 waiting.
    if ((hand == HAND_OFF || hand == HAND_MAIN) && pendingHapticsNow().size() < 64)
    {
        const double wait = ZA_ISFINITE(delay) ? CLAMP(0.0, static_cast<double>(delay), 10.0) : 0.0;
        pendingHapticsNow().pushBack({realtime + wait, hand, duration, frequency, amplitude});
    }
}

int hapticsPending()
{
    return static_cast<int>(pendingHapticsNow().size());
}

} // namespace qvr::input
