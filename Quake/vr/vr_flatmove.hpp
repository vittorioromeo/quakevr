// vr_flatmove.hpp -- flatscreen play's slide and lean (-flatscreenmode; docs/vr-port/FLATPLAY.md, "Sliding" and
// "Leaning"; archive/ROUND24.md, "Flat-screen slide and lean").
//
// The slide (vr_flat_slide, vr_flat_slide_*): crouching while running faster than vr_flat_slide_min starts it, on the
// server (the shared slide, vr_slide.cpp, a headset's too with vr_slide: VR_SlideMove, from SV_AirMove): his speed
// boosted, then no walking and no ground friction but its own, a slope pulling him down it, until he is slower than
// vr_flat_slide_end, lets go of the crouch or jumps (a jump keeps the speed: Quake's air move). Here, flatscreen play's
// client side: it reads the local server's word (sliding) for the view's extra drop and the body's pose
// (vr_avatar_pitch.cpp: the trunk leant back, the legs out in front), and the flat slide's tests.
//
// The lean (vr_flat_lean, vr_flat_lean_*): Q / E hold (or toggle) a lean: the eye moves sideways (no further than a
// trace at its side lets it, vr_flat_lean_margin off the wall), and down as it swings, the view and the held weapon
// roll, the body tilts from the hips to the eye (the pose's head and its lean: vr_hands.cpp placeFlat). Everything
// downstream -- the hands, the crosshair's ray, the ironsight, the wall's tilt (vr_flatsight.cpp) -- reads the leant
// head, so it all moves as one. The server meets shots and missiles with the leant upper body (VR_LeanHitBoxes), never
// his box against the world.

#pragma once

#include <glm/vec3.hpp>


namespace qvr::seat
{
struct Seat;
}

namespace qvr::flatmove
{

// VR_ClientInit: the cvars' commands (+flatleanleft, ..., vr_flatslide_selftest, vr_flatslide_test, vr_flatlean_test,
// vr_flatmove_status).
void init();

// flatplay::frame, every frame the mode runs (after its keys): the lean keys, the lean's ease and its wall clamp, the
// slide's eased share, the running tests. `on` false: the mode is not running (everything back to rest).
void frame(bool on);

// The lean as the pose takes it this frame, world units: the eye's move (sideways and down) and the view's roll
// (degrees, + right). Zero outside the mode and standing straight.
[[nodiscard]] glm::vec3 leanShift();
// vr_seat_test: the current seat's lean commands held (+flatleanright 1, +flatleanleft -1, both or none 0).
[[nodiscard]] int   leanCommand();
[[nodiscard]] float leanRoll();
// The lean's signed share now, -1 (full left) .. 1 (full right), the wall's clamp in it (the tests, the status).
[[nodiscard]] float leanShare();
// Lying down, the lean's roll the lying body takes (degrees, + right: the view's roll times how far down he is): the
// avatar rolls its lying trunk in place about its long axis by it (vr_avatar_pitch.cpp bodyLeanRollTurn). 0 otherwise.
// `own`: the seat whose body it is.
[[nodiscard]] float proneLeanRoll(seat::Seat& own);

// The local player sliding (the local server's word; a client of another server: his crouch held at a slide's speed
// on the ground), and the slide pose's eased share 0..1 (the view's extra drop: vr_flat_slide_drop).
[[nodiscard]] bool  sliding();
[[nodiscard]] float slideShare();
// The slide's pose wanted: sliding, or off a ledge or a ramp's lip mid-slide (the slide goes on when he lands). The
// body's lean back, the view's drop, the slide's turn: held through the air, not dropped and taken again (2026-11-09:
// off the lip of e1m1's button ramp, a third of a second in the air, the view rose 3.7 units over the body and fell on
// landing, the gun and the body with it). sliding() is the slide on the ground (its sound, the tests).
[[nodiscard]] bool slidePose();
// A slide guessed from this client's own input (his crouch held, on the ground, at a slide's speed): a demo's slide
// (sliding); before mpsync a remote client's, which took a crouch-walk at speed for one (vr_mp_sync_report's red check).
[[nodiscard]] bool guessedSlide();

// How much further down the slide puts his eyes now (units; flatplay::crouchDrop adds it).
[[nodiscard]] float slideDrop();
// How far behind the eye the slide's leant-back trunk hangs from (units: vr_flat_slide_neck_back; the avatar takes it
// by its slide share). 0 outside the mode; `other`: another player's body (his slide, whatever this client's mode).
[[nodiscard]] float slideNeckBack(bool other = false);

// (ropefix5) vr_flatmantle_test running (vr_rope_hop_test waits for its end).
[[nodiscard]] bool mantleTestRunning();

} // namespace qvr::flatmove
