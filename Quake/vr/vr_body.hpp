// vr_body.hpp -- the player's body in the world: holster positions and hand hotspots.

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

#include "Zancle/Container/Array.hpp"


namespace qvr::body
{

// How much of your body is drawn and posed (vr_body_mode: 0 only the hands, 1 and 2 the torso and arms, 3 the full
// body, legs and all). Flat play always has the full body, whatever the setting (hutpanels, his words 2026-12-11: "in
// flat screen ... the body type should always be full body"); read it here, never vr_body_mode itself.
[[nodiscard]] int mode();

enum Holster : int
{
    LeftShoulder,
    RightShoulder,
    LeftHip,
    RightHip,
    LeftUpper,
    RightUpper,
    HolsterCount
};

// The game code's QVR_HS_*.
enum Hotspot : int
{
    HS_NONE                   = 0,
    HS_OFFHAND_2H_GRAB        = 1,
    HS_MAINHAND_2H_GRAB       = 2,
    HS_LEFT_SHOULDER_HOLSTER  = 3,
    HS_RIGHT_SHOULDER_HOLSTER = 4,
    HS_LEFT_HIP_HOLSTER       = 5,
    HS_RIGHT_HIP_HOLSTER      = 6,
    HS_HAND_SWITCH            = 7,
    HS_LEFT_UPPER_HOLSTER     = 8,
    HS_RIGHT_UPPER_HOLSTER    = 9,
    HS_CARRIED_GRIP           = 10, // the handle of the gun the other hand carries by its foregrip (vr_twohand.cpp)
    HS_GRENADE_POUCH          = 11, // the grenade pouch at the small of the back (vr_handgrenade; either hand)
    HS_AMMO_POUCH             = 12, // the ammo pouch on the front of the belt (vr_reload_mode 3; either hand)
    HS_MAGAZINE = 13, // the magazine attached to the other hand's gun (vr_reload_mode 3: an empty hand gripping it holds it)
};

// Holster positions follow the body's lean and crouch (vr_avatar) with vr_body_anchors, else the
// old engine's placement. For several holsters, holsterPositions solves the body once.
using HolsterPositions = za::Array<glm::vec3, HolsterCount>;
[[nodiscard]] glm::vec3 holsterPosition(const hands::State& s, Holster holster);

// Where a holster rests on the drawn body (vr_body_mode, vr_body_anchors: the hips and upper
// holsters on its front): the way the body's surface faces there (`out`, away from the body), its
// up along the surface, and how far the holster's position stands out of it (world units). `out`
// is zero where the holster is not on the body (no body, the shoulders, the old placement).
struct HolsterPlate
{
    glm::vec3 out{0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
    float     clearance{0.f};
};
using HolsterPlates = za::Array<HolsterPlate, HolsterCount>;
[[nodiscard]] HolsterPositions holsterPositions(const hands::State& s, HolsterPlates* plates = nullptr);
// The yaw the holsters and pouches face (world degrees): the body's, or with Equipment Anchor Headset (vr_gear_anchor
// 1, hands::State::gearOnHead) the head's past its deadzone (State::gearYaw). Their drawn turn off the body takes it.
[[nodiscard]] float gearYaw(const hands::State& s);

// Your holsters as they sit on your standing body (fbmisc1123; holsterPositions' placement before the body's lean, crouch
// and thighs carry them), in the frame of the part that carries each (the hips' the pelvis, the others' the chest:
// avatar::Torso's frames as `s` stands, avatar::standing): its place in metres of the body, its plate's out and up
// (`out` zero for the shoulders) and clearance (metres). Another player's copy wears them so on its own posed parts
// (vr_mpavatar.cpp solveBotGear: a bot's, and every player's on his drawn body). False when `s` is not valid.
struct StandingHolsters
{
    za::Array<glm::vec3, HolsterCount> at{};
    HolsterPlates                      plate{};
};
[[nodiscard]] bool standingHolsters(const hands::State& s, StandingHolsters& out);

// The grenade pouch (vr_handgrenade, vr_grenade_pouch_*; archive/ROUND21.md, "Hand grenades from the back pouch"): on
// the belt at the small of the back, where a hand reaches for it, and (`plate`) the body's surface there (its `out`
// behind the back). Carried by the pelvis with vr_body_anchors, round the hips' ring (never in the body) whether the
// body is drawn or not (vr_body_mode 0: the player's own body is there), else the old placement's.
[[nodiscard]] bool      pouchEnabled();
[[nodiscard]] glm::vec3 pouchPosition(const hands::State& s, HolsterPlate* plate = nullptr);
[[nodiscard]] float     pouchReach(); // world units (vr_grenade_pouch_thresh)

// The ammo pouch (immersive reloading, vr_reload_mode 3; vr_ammo_pouch_*;
// docs/vr-port/RELOAD.md): on the front of the belt between the hip holsters, placed as they are (carried by the
// pelvis, on the belly's ring, the body drawn or not), where a hand reaches for it, and (`plate`) the body's surface there.
[[nodiscard]] bool      ammoPouchEnabled();
[[nodiscard]] glm::vec3 ammoPouchPosition(const hands::State& s, HolsterPlate* plate = nullptr);
[[nodiscard]] float     ammoPouchReach(); // world units (vr_ammo_pouch_thresh)

// All of them at once, the body solved once: what holsterPositions, pouchPosition (`withPouch`, else 0) and
// ammoPouchPosition (`withAmmo`, else 0) give one after the other, each solving it again.
struct GearPositions
{
    HolsterPositions holsters{};
    glm::vec3        pouch{0.f}, ammoPouch{0.f};
};
[[nodiscard]] GearPositions gearPositions(const hands::State& s, bool withPouch, bool withAmmo);
// The two pouches alone with their plates, the body solved once (pouchPosition's and ammoPouchPosition's answers; 0 for
// one left out).
struct PouchPlaces
{
    glm::vec3    pouch{0.f}, ammoPouch{0.f};
    HolsterPlate pouchPlate{}, ammoPlate{};
};
[[nodiscard]] PouchPlaces pouchPlaces(const hands::State& s, bool withPouch, bool withAmmo);

// Flat-screen play: what the drawn belt gear (the hip holsters, the ammo pouch, the grenade pouch) is moved by, on top of
// where the hands find it, to ride the drawn body on the view's bob (flatplay::bodyRide, which the drawn body and hands ride
// too) by the share vr_flat_holster_bob_h / _v leave out: 1 each, none (the gear holds still in the world as the view bobs,
// as before); 0, all of it (still on the drawn belt, so still on the screen). Zero with a headset (flatfix4, his words
// 2026-11-28 item 1: "the ammo pouch still goes up and down a lot" at 0). GearBob::Chest: the chest holsters' own share, by
// vr_flat_chest_bob_h / _v (flatfix5, his words 2026-11-29: "They also go up and down a lot").
enum class GearBob
{
    Belt,
    Chest
};
[[nodiscard]] glm::vec3 drawnGearRide(const hands::State& s, GearBob gear = GearBob::Belt);
// (flatholsterleg) Flat-screen play with the full body's legs: the share by which the hip holsters (and their guns) are
// fixed on the thighs as posed (vr_flat_holster_on_thigh: 1 on them, crouched too; 0 as with a headset: carried by the
// pelvis, riding the legs by vr_holster_leg_follow, the crouched shift and turn). 0 with a headset.
[[nodiscard]] float flatHolsterOnThigh();
// Holster `h`'s drawn sleeve and gun: the hips' by the belt's sliders (on the thigh: the body's ride), the chest's by
// theirs, the shoulders' none.
[[nodiscard]] glm::vec3 drawnHolsterRide(const hands::State& s, Holster h);

// The gear hidden while the player is dead (vr_dead_hide_gear, on; the author's note
// vrfiringrange_2026-10-08_00-02-05): the holsters and their guns, the ammo pouch, the grenade pouch and the wrist
// gadget (the flashlight and its cord hide while dead whatever this is: vr_flashlight.cpp setupView); the HUD is then
// the status bar on a hand, as with HUD: Status Bar. All back on respawning or loading a save (health over 0 again).
[[nodiscard]] bool gearHiddenForDeath();

// hands::bodyAnchor, carried by the chest with vr_body_anchors (the virtual stock's shoulders).
[[nodiscard]] glm::vec3 chestAnchor(const hands::State& s, const glm::vec3& offsets);

// Where each hand is (s.hotspot), for holstering, two-handed grabs and passing a weapon between
// hands.
void updateHotspots(hands::State& s);

// How near a hand must be to a holster to be at it (world units: vr_*_holster_thresh).
[[nodiscard]] float holsterReach(Holster holster);

// The hotspot of a holster, for highlighting it when a hand hovers it.
[[nodiscard]] Hotspot holsterHotspot(Holster holster);

// Tuning aids (old engine's vr_showfn): markers at the holsters (vr_show_hip_holsters,
// vr_show_shoulder_holsters, vr_show_upper_holsters) sized to their reach, green while a hand
// is there, and at the virtual stock's shoulders (vr_show_virtual_stock). Once per frame.
void queueDebug(const hands::State& s);

// vr_body_crouch_report: the crouched pose's share (vr_body_crouch_*), the torso, the arms as last posed, the holsters
// and the ammo pouch, units from the eyes in the body's facing (forward, right, up); `gear ring:` how far out of the
// player's torso the hip and upper holsters and both pouches are (1 its surface, under 1 inside: out of a real hand's
// reach), drawn body or not (Misc/quakevr/reload/pouchbody_test.sh).
void crouchReport_f();

// vr_flat_holster_bob_report: how far the legs' move (walking) carries the hip holsters and the ammo pouch now, across and
// up and down (world units), after flat-screen play's vr_flat_holster_bob_h / _v (Misc/quakevr/flatholsterbob_test.sh);
// the pouch and the right chest holster as drawn off the drawn eye (pouchcam, chestcam: forward, right, up).
void flatHolsterBobReport_f();

// vr_gear_anchor_test <part> (holsteranchor, GitHub #85; Misc/quakevr/gearanchor_test.sh): Equipment Anchor Headset.
// "still": every holster and pouch from your state now, then leant 30 degrees, the hips turned 45, walked 100 units and
// all three: each one's offset from the head in the gear's yaw no more than 1 unit off (the most printed). "mark": the
// gear's yaw marked; "flick <max>": it has turned less than <max> degrees since; "follow <yaw> <tol>": it faces within
// <tol> of <yaw> (the play space's degrees) now. "verdict": "vr_gear_anchor_test: N passed, M failed" (Body mode:
// vr_seated_status's lines against the placement before, by the script).
void gearAnchorTest_f();
// (swimpouch) vr_gear_swim_report [tag]: each holster's and pouch's distance from your real belt and chest
// (Equipment Anchor Headset's place) now, with the body's pitch; vr_gear_swim_test: the swimming tilt's checks.
void gearSwimReport_f();
void gearSwimTest_f();

} // namespace qvr::body
