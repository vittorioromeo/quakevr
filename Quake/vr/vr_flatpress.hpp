// vr_flatpress.hpp -- flatscreen play: a free hand reaches for a wall button (flathandpress; his words 2026-12-05: "when
// the player has one free hand or is holding a single weapon with two hands and they're looking at a button and near it,
// the free hand or off hand will automatically (smoothly and quickly) point towards the button with an open palm and goes
// forward a bit so that as the player moves towards the button the hand will physically press it").
//
// A button a hand presses (a func_button that is not shot: QC's button_handtouch, VR_Button_Pressable at rest) whose
// nearest point is within vr_flat_press_dist of the eye and whose middle is within vr_flat_press_cone of the view's middle
// (kept vr_flat_press_keep_* further once it has it), seen from the eye, takes the hand vr_flathand.cpp gives
// (flathand::User::Button: the main hand free, else the off hand, else a two-handed grip's hand, which lets go of it).
// That hand eases out (vr_flat_press_in_time) towards the button's face, as far as vr_flat_press_reach of the arm, its
// palm open and turned to the face, the fingers up (flathandpress2: the palm's middle aimed at the middle of the face
// turned to the eye, corrected along the face from its point nearest the shoulder by vr_flat_press_center_max at most,
// the arm kept in reach and off the body's middle, then the manual offsets; another button looked at: the hand blends
// to it over vr_flat_press_switch_time, vr_flat_press_switch_margin keeping the one it has); walking in brings the face to it
// and the hand's own touch presses the button (the same .handtouch a headset's hand presses through). While the hand is
// on its way the body's touch does not press it (vr_flat_press_hand_only: vr_physics.cpp touch, claims). Looking away, the
// button pressed or out of reach: the hand eases back (vr_flat_press_out_time) and a grip's hand takes the grip again.
// flathand3 (along a row of buttons): while the hand is out another button inside the keep cone takes it over
// (vr_flat_press_switch_wide); a button no longer looked at keeps the hand out, held in front of the view, for
// vr_flat_press_grace; off to the side and out of reach the arm turns towards the button rather than folding back to the
// chest (vr_flat_press_depth); the hand's place and turn follow the pose critically damped (vr_flat_press_glide).
// vr_flatpress_strafe_test (vrstart's campaign row) is its test.
//
// Each local desktop seat queries buttons for its own loopback player. Never in a
// headset. A joining client's reach is found on the server's VM instead (serverFrame) and sent to him alone
// (QVR_SVC_FLATPRESS): his client poses its hand towards the button he is told of, and his hand's own touch presses it
// as any networked hand does (flatpressmp). vr_flatpress_report (Debug > Reports) prints it; vr_flatpress_test is its
// test (e1m1).
#pragma once

#include "vr_hands.hpp"
#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>

namespace qvr::flatpress
{

// vr_flatpress_report, vr_flatpress_test.
void init();

// Once a frame from flatplay::frame: the test's step.
void frame();

// After the other flat poses (flatplay's pose chain, after the world panels' pointing hand): the button looked at
// found, the hand taken or given back, and its pose blended in by its share. `aim`: the view's angles.
void apply(hands::State& s, const glm::vec3& aim);

// flathandpress2: the reaching hand's drawn palm (hands::current) off the middle of the button's face, along the face
// (units; -1: no reach). The aim (vr_flat_press_center) puts the palm's middle there before the manual offsets.
[[nodiscard]] float palmError();

// How open hand `h` is held by the reach, 0..1 (vr_view.cpp's finger curls; flatplay::fistShare opens the guard's fist).
[[nodiscard]] float openShare(int h);

// pressthumb: how open its thumb is held with it, 0..1 (flat play's thumb is closed otherwise: vr_view.cpp targetCurl),
// and the turn of the thumb's base that spreads it from the index finger (handrig::Pose::metacarpal) at the full reach.
[[nodiscard]] float     thumbShare(int h);
[[nodiscard]] glm::quat thumbSpread();

// Whether the body of player edict `playerNum` touching button edict `buttonNum` must not press it: a hand reaches for
// it (vr_flat_press_hand_only). The server's touch (vr_physics.cpp).
[[nodiscard]] bool claims(int playerNum, int buttonNum);

// Whether button edict `buttonNum` is a headset's (its label starts "{vronly}": the hub's VR Calibration) and player edict
// `playerNum` has no headset (his last move: flat-screen play, or his session over): never pressed by him, however he
// does it (QC button_touch, VR_Button_PressBy, button_fire), nor reached for. Read each time: right at once when his mode changes. On the server's VM.
[[nodiscard]] bool refuses(int playerNum, int buttonNum);

// (flatpressmp) The server's tick (VR_ServerFrameEnd, vr_server.cpp): every flatscreen player's button reach found on
// the server's VM -- a joining client's, the host's own found in apply below -- sent to that player alone
// (QVR_SVC_FLATPRESS). His client poses its hand towards it; the posed hand's own touch presses the button as any
// networked hand does (vr_physics.cpp handTouches).
void serverFrame();

// QVR_SVC_FLATPRESS, read whole (vr_client.cpp): the button the server has this player's hand reaching for.
void parseReach();

// The button this player's hand reaches for now (0: none) and the hand doing it (0 off, 1 main, -1 none): the reach's
// truth, sent in the move (vr_client.cpp buildMove). The server takes it for the body's touch claims on the button
// (claims) and keeps it as its detection's (serverFrame's).
[[nodiscard]] int reachedButton();
[[nodiscard]] int reachedHand();

// The server's touch (vr_physics.cpp): whether button edict `buttonNum` is watched (reached for, or the test's), and
// that a touch by hand `hand` (2: the body's) fired it.
[[nodiscard]] bool watched(int buttonNum);
void               fired(int buttonNum, int hand);

} // namespace qvr::flatpress
