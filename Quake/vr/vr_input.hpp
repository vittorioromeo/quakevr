#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only header"
#endif
// vr_input.hpp -- controller input.

#pragma once

#include "vr_backend.hpp"
#include "vr_hands.hpp"
#include "Zancle/Base/SizeT.hpp"

namespace qvr::input
{

void init();

// After the start-up configs (vr_startgame): the controller keys with no grab bound to any (another config's gamepad
// bindings) get quakevr/vr_bindings.cfg again (vr_bindings_guard).
void guardBindings();

// The controller keys' bindings in a line (and guardBindings' repair, if any): qvr_openxr.txt at the session's start.
void describeBindings(char* out, za::SizeT size);

// Once per host frame with the backend's input.
void update(const InputState& in);

// Once per host frame after the hands: a jump in the room jumps in the game (vr_roomscale_jump).
void roomscaleJump(const hands::State& s);

// Whether the hand's upper face button (B on the main hand, Y on the off hand, by role) is held in the game: the
// grappling hook's reel (QVR_BUTTON_*HANDSECONDARY). Not while a menu or the console is up, nor when the posing mode,
// a voice note or the flashlight took the press.
[[nodiscard]] bool secondaryHeld(int hand);
// Whether that button is down on the controller now, whoever took its press (mpfix C5: push-to-talk by hand ends when
// it is up, though a page that takes every button ate its release).
[[nodiscard]] bool secondaryPressed(int hand);
// The same for the lower face button (A on the main hand, X on the off hand): the grappling hook's unreel
// (QVR_BUTTON_*HANDPRIMARY). Its key (jump, reload) is pressed as ever.
[[nodiscard]] bool primaryHeld(int hand);
// Whether `key`'s last press came from the other controller's button (vr_button_swap: X sent ABUTTON): its hand's
// commands (+reloadoff, +grabmain...) then act on the other hand, the one pressed (vr_client.cpp commandHand).
[[nodiscard]] bool mirroredKey(int key);

// What opens the menu, for the boards and hints: "menu button", or "menu button or both sticks" with vr_menu_button's
// stick chord on (vr_input.cpp).
[[nodiscard]] const char* menuButtonName();

// The comfort vignette now (vr_comfort_vignette): how dark the view's edges are, 0 .. 1 (vr_comfort_vignette_strength
// times how much the sticks move and turn you), for the eyes' post-process.
[[nodiscard]] float comfortVignette();

// A stick's axis past vr_deadzone (its inner %), rescaled from 0 there to 1 (the menus', turning's, the toolgun's).
[[nodiscard]] float stickAxis(float v);

// svc_quakevr QVR_SVC_HAPTIC (vr_client.cpp dispatches it).
void parseHaptic();
void queueHaptic(int hand, float delay, float duration, float frequency, float amplitude);
// seatlocal: the buzzes the current seat has due (vr_seat_local_test).
[[nodiscard]] int hapticsPending();

// A new map (VR_OnClientClearState): the speed button's toggle (vr_sprint_toggle) back to the Default Speed, and a
// double tap's run (vr_move_doubletap) ended.
void resetSprintToggle();

} // namespace qvr::input

namespace qvr::inputlag
{

// vr_inputlag_test (vr_inputlag.cpp): a desktop key or mouse motion's frames to the game.
void registerCommands();
// Once per host frame, at its end (VR_HostFrameEnd).
void frameEnd();

} // namespace qvr::inputlag
