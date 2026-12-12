// vr_flatplay.hpp -- flatscreen play (-flatscreenmode): the VR game played on the desktop screen with the mouse and
// the keyboard (docs/vr-port/FLATPLAY.md).
//
// The mode is the flag plus no headset session (VR_IsActive() == 0). Without the flag, or in a headset, nothing here
// runs: the game is exactly as it was. With it, the flat player's hands are marked as tracked, so the VR gameplay --
// held weapons, the force grab, melee, body interactions -- runs on poses the game makes up from the view angles, the
// weapon in each hand and the player's own movement, instead of a headset's tracking.
//
// -flatscreenmode implies no VR backend: the mode needs no headset session to begin with, so the flag stands in for
// `vr_backend none; vr_restart` (vr_main.cpp's startBackend asks flatplay::flagGiven, and flatplay::noteBackendImplied
// says once what the flag implied). Start the game without the flag to play in a headset.

#pragma once

#include "cvar_type.h"
#include "cfgtext.h" // the config's text (writeSeatPadKeys)
#include "vr_tunables_api.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "cvar.h"
#include "vr_hands.hpp"

#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::avatar
{
struct Skeleton;
}

namespace qvr::flatplay
{

// The mode runs now: -flatscreenmode was given and no headset session is up.
[[nodiscard]] bool active();

// kickhit (his words 2026-12-01: "When shoving/kicking on low stamina, the animation should be slowed, starting from
// 0.8x speed all the way to 0.5x speed when stamina is completely depleted"): the kick's and the flat shove's animation
// speed for the stamina left now: 1 at or over vr_flat_blow_tired_at of the bar, below it vr_flat_blow_tired_fast down
// to vr_flat_blow_tired_slow at none. 1 without stamina (off, or a server without it).
[[nodiscard]] float tiredSpeed();

// What the swap key (vr_flat_key_swap, 3) does: the hands swap what they hold, met first with vr_flat_swap_anim
// (vr_flatswap.cpp), else at once (impulse 48). The holster menu's SWAP too (vr_flatholster.cpp); `what` for the debug line.
void swapHands(const char* what);

// -flatscreenmode was given, whatever the headset: vr_main.cpp's backend selection, which the flag implies no backend
// for (noteBackendImplied).
[[nodiscard]] bool flagGiven();

// The desktop window shows a flat player's view: -flatscreenmode, or mixedseats' desk seat beside a headset (its view
// in the window, SPLITSCREEN.md section 44). The window's own targets are made for flat play then (vr_flat_tonemap's
// float scene, the eyes' float depth for the hands' near plane: vr_flatlook.cpp, vr_stereo.cpp); the desk seat joining
// or leaving makes them again (vr_seatplay.cpp's deskFrame).
[[nodiscard]] bool windowFlat();

// The weapon `h` holds, as its settings' slot; -1 for an empty hand.
[[nodiscard]] int heldIn(int h);

// Whether `h` holds the dagger (the knight's sword of its kind: QC VR_SWORDKIND_DAGGER).
[[nodiscard]] bool daggerIn(int h);

// Whether `h` holds anything that is not a weapon: a prop, an item, a torch (STAT_QVR_CARRYMAIN / _CARRYOFF, or drawn
// in it: held::heldEntity), or a blade stuck in a body (axestick::handOnBlade: still held, drawn on it; his words
// 2026-11-21: "The hand should instead keep holding onto the embedded blade"). Such a hand is not free to steady the
// other hand's gun: that gun is held one-handed, no ironsight, each mouse button its own hand's, as dual wielding (his
// note 2026-11-10; vr_flatsight.cpp, vr_twohand.cpp).
[[nodiscard]] bool holdsThing(int h);

// Whether `h` holds a prop in its fist (vr_flat_carry_pose 2): a prop in this hand alone, no weapon. The hand is posed as
// the empty hand's guard, the prop in the fist, and V or its fire button strikes with it (vr_flat_prop_melee: the
// overhead swing, or the fist's punch); the game's melee takes the prop as what strikes (QC vr_carry.qc).
[[nodiscard]] bool propInFist(int h);

// The hand holding the only weapon held (heldIn), whichever hand that is; -1 with a weapon in each hand or in neither.
[[nodiscard]] int loneWeaponHand();

// The mouse's two buttons as a flatscreen player's hands take them (his words 2026-11-05; FLATPLAY.md, "The keys"):
// `lmb` is +attack's state (the left mouse button), `rmb` +offhandattack's (the right). With one weapon held and the
// other hand empty, whichever hand holds it, the left button fires it and the right is the ironsight (vr_flatsight.cpp,
// vr_flat_aim_mode), so it fires nothing; otherwise (a weapon in each hand, none, or anything in the hand beside the
// one weapon: a prop, a rock, a torch, holdsThing) the left button is the right hand's and the right the left's, as in
// VR. fire[HAND_MAIN], fire[HAND_OFF]: what each hand's trigger reads.
struct FireRoute
{
    bool fire[2]{false, false};
    bool rmbAims{false}; // the right button is the ironsight's (one weapon held)
    bool freeze{false}; // (systool) the toolgun's physgun holds something: the other hand's fire is its freeze, not a shot
};
[[nodiscard]] FireRoute routeFire(bool lmb, bool rmb);
// The move's jump bit from the jump key's state (bit 1 held, bit 2 fresh): lying down, a fresh press stands him up as
// the prone key does and sends no jump, nor does the held key after it (vr_flat_prone_jump_stands).
[[nodiscard]] int jumpBit(int state);

// A pose number (vr_flat_gun_*, vr_flat_ads_*, vr_flat_empty_*, vr_flat_support_*) clamped to the room it may move in,
// the view's frame either way: -30..30 units.
[[nodiscard]] float poseNum(const Tunable& c);

// Whether this hand's punch is running (its clock: flatplay's own, so never in a headset). The free hand on a grip lets
// go of it for as long (vr_flatsight.cpp, vr_twohand.cpp), and a press meanwhile is not a new punch.
[[nodiscard]] bool punching(int h);
// Seconds into this hand's running punch or swing (-1: none): it stands while the game is paused (menupause's test).
[[nodiscard]] double punchClock(int h);
// Whether this hand pushes in a shove running now (its windup, push and way back; vr_flat_key_shove). The free hand on
// a grip lets go of it for as long, as for a punch.
[[nodiscard]] bool shoving(int h);
// Whether a melee blow may start now (his words 2026-12-01: "Kicking should be disabled while crouching, laying down,
// sliding, swimming, mantling, and climbing ropes. Shoving should be disabled when laying down, climbing ropes, or
// holding a ragdoll/heavy prop via the H key."): null when it may, else why not ("crouching", ...). `kick` the front
// kick (vr_flatkick.cpp), else the shove (startShove).
[[nodiscard]] const char* blowBlocked(bool kick);
// The drawn view's tilt from a blow (degrees: pitch down, 0, roll): a punch tips it into the punch, a weapon's overhead
// swing back with the windup and forward with the strike (vr_flat_punch_cam_*, vr_flat_swing_cam_*). The view only: the
// aim and the shots stay (VR_FlatViewLean adds it). 0 outside the mode.
[[nodiscard]] glm::vec3 meleeViewTilt();
// How far empty hand `h`'s fingers close into a fist (0 open .. 1): its rest's share of the guard
// (vr_flat_empty_hand_pose), and all the way while it punches.
[[nodiscard]] float fistShare(int h);
// Hand angles `k` of the way from `a` to `b` (degrees; 0 `a`, 1 `b`): the shortest turn between them.
[[nodiscard]] glm::vec3 blendHandAngles(const glm::vec3& a, const glm::vec3& b, float k);
// Hand `h`'s angles with its fingers along `fingers` and its palm facing `palm` (world; flatplay's convention: at roll
// 0 the palm faces in), and the palm's way for hand angles `angles`. Shared by the swimming strokes and the blade grip.
[[nodiscard]] glm::vec3 handFacing(int h, const glm::vec3& fingers, const glm::vec3& palm);
[[nodiscard]] glm::vec3 palmOf(int h, const glm::vec3& angles);

// Whether this hand holds a melee weapon (the axe, mjolnir, a sword, the chainsaw, the crowbar, the super axe; AD's
// melee weapons are these ids too): at a wall it only goes back, never turns muzzle up (vr_flatsight.cpp).
[[nodiscard]] bool meleeIn(int h);
// Whether hand `h` holds a pole gun (the Crystal Lance) whose right mouse button parries as the spear's
// (vr_flat_pole_rmb_parry): no ironsight then (vr_flatsight.cpp adsApplies).
[[nodiscard]] bool poleParries(int h);
// Whether hand `h` is in a pole weapon's thrust (V; vr_flat_thrust), and `rot` turned by the thrust's own tip turn at
// this moment (vr_flat_thrust_wind_pitch .. _yaw, about the fist): flatsight aims the pole's line at the crosshair's
// point through the thrust too, then turns it so (polepose).
[[nodiscard]] bool      poleThrusts(int h);
[[nodiscard]] glm::vec3 poleThrustTurn(int h, const glm::vec3& rot);

// meleeIn less the chainsaw: a melee weapon swung by a handle (the axe, mjolnir, a sword, the crowbar, the super axe,
// AD's blades): its two-handed grip is the lowest on that handle (vr_view_weapon.cpp's chooseGrip).
[[nodiscard]] bool swungMelee(int h);

// Whether hand `h` holds a one-handed-only melee weapon (e.g. the dagger) that must stay 1H in flatscreen even when empty off hand.
[[nodiscard]] bool oneHandOnly(int h);

// syshands (part B Dual 9): what takes the free hand `helping` off a two-handed grip of the gun `holding` holds: its
// punch, the shove, the gun's reload trip, the quick grenade, the hands' swap, E's force grab, an attachment, a proc
// reload (not on its way back: freesForGrip, the grip may take it then), swimming, a dual reload's plan. The one list
// the hold (vr_twohand.cpp flatLetsGo) and the drawn hand (vr_flatsight.cpp gripWanted) read: before 2026-12-04 each
// had its own, and the proc reload's way back was drawn on the grip but ruled off it.
[[nodiscard]] bool freeHandBusy(int holding, int helping);

// Whether hand `h` currently holds a weapon in flipped (reverse) grip (flip share >= 0.5).
[[nodiscard]] bool flippedGrip(int h);
// Hand `h`'s flip as drawn (0..1, turning over as the flip does; 0 for none or a bot's): the throw's wind-up of a
// flipped grip goes by it (vr_flat_throw_rev_*, vr_flatgrenade.cpp).
[[nodiscard]] float flipShare(int h);
// Hand angles `rot` turned about the fist by `turn` (pitch up, yaw, roll; degrees), yaw and roll times `side` (-1 the
// left hand): the poses' own turns (vr_flat_melee_2h_pitch .. _roll and the like).
[[nodiscard]] glm::vec3 turnedHandAngles(const glm::vec3& rot, const glm::vec3& turn, float side);
// The mouse buttons (1 the left, 2 the right) that are hand `h`'s attack as the hands hold things now (routeFire's
// routing; none with the holster menu or the wheel open): the throw key's cancel (vr_flatgrenade.cpp).
[[nodiscard]] int attackButtons(int h);

// Hand `h`'s melee blow as it would go now (flatxhair; his flat notes 2026-11-26 items 9 and 6, "it should always point
// at the target hit location correctly for both grip types"): the running blow's, else the one its attack button would
// start (a swing, a thrust; either grip). Its tip's way through the strike, rehearsed by the pose's own swing and
// thrust (noteStrikePath): `count` points (2 .. strikePathMost) into `pts`, from the strike's start to its end. False:
// no melee weapon's blow (a gun's fire button shoots: its shot's line is its crosshair's).
inline constexpr int strikePathMost = 13;
[[nodiscard]] bool   strikePath(int h, glm::vec3 (&pts)[strikePathMost], int& count);

// Hand `h`'s last melee blow (the fist's punch, a weapon's overhead swing or a thrust): seconds since its strike began
// (negative in its windup), the blows it has begun (a new one: a new count) and its weapon's weight (kg; 0 a fist or a
// prop, -1 a weapon whose data gives none). False with none yet (flatxhair's melee bloom, his flat notes 2026-11-26 item 10).
[[nodiscard]] bool lastStrike(int h, float& since, int& count, float& mass);

// The parry's guard (vr_flat_parry_*: the right mouse button held with one melee weapon, meleeIn): its share for hand
// `h` (0 at rest .. 1 in the guard), eased in and out over vr_flat_parry_in_time / _out_time.
[[nodiscard]] float parryShare(int h);
// flatparry2 (his flat note 2026-11-26: a parry in the inverted grip looked awkward): whether the guard asks hand `h`'s
// flipped grip to be drawn upright now (the button held, or the guard not yet eased out), vr_flat_parry_unflip_time >= 0.
// The view's gripFlipStep turns the grip back over that time and flips it again once this is false; everything that
// reads the drawn flip (revGripPose, flippedGrip, the blade's line the game reads) follows it. False outside flatscreen.
[[nodiscard]] bool parryUnflips(int h);

// The guard's blade grip (vr_flat_parry_blade; his notes 2026-11-23): whether the free hand is asked onto the blade of
// the weapon hand `holding` holds as a sword (twohand::swordBlade), in the guard. vr_twohand.cpp takes the half-sword
// grip only while it is, and lets go as it ends. False outside flatscreen play.
[[nodiscard]] bool bladeAsked(int holding);
// Its share (0 .. 1, eased over vr_flat_parry_blade_in_time / _out_time): how far the free hand has gone to the blade.
[[nodiscard]] float bladeShare(int holding);
// The most the free hand on the blade is ever from the holding hand (units, vr_flat_parry_blade_reach: about shoulder
// width, the crowbar's hotspot; a long sword's hotspot is brought in to it); 0 no limit. For the weapon hand `holding`
// holds: vr_flat_parry_shaft_reach where its point is the shaft's share (twohand::swordBlade's fallback, flatparry2:
// the ogres' hammer and mace near the head).
[[nodiscard]] float bladeReach(int holding);
// How far hand `h`'s spear thrust (vr_flat_thrust) has moved it along its pole now (units; negative drawn back), 0
// outside one.
[[nodiscard]] float thrustAlong(int h);
// How far out it is now, 0 (the pose, or drawn back) .. 1 (vr_flat_thrust_reach): the arms' IK stretch eases in by it
// (vr_flat_thrust_arm_stretch, vr_avatar.cpp armStretchNow).
[[nodiscard]] float thrustOutShare(int h);
// thrustpose: how far (degrees) hand `h`'s elbow swings out about its shoulder-to-wrist line now: a one-handed thrust's
// vr_flat_thrust_1h_elbow_out (a bayonet gun, a sword, a dagger; not a pole's, not a flipped grip's; the loose bayonet
// in the fist uses vr_flat_thrust_loose_elbow_out instead: thrustpose2) by its thrustShare (in over the windup, held
// through the strike, out over the way back); 0 otherwise (vr_avatar.cpp's arm pole).
[[nodiscard]] float thrustElbowOut(int h);
// How far the other hand on the pole is moved back along it from its place by hand `h`'s thrust now (units; negative
// forward): drawn back, by the whole draw (it stays put, the pole sliding back through it); thrust out, by
// vr_flat_thrust_off_slide times thrustOutShare (it rides with the pole, sliding back along it). Any pole weapon held
// as a spear (vr_view_weapon.cpp chooseGrip).
[[nodiscard]] float thrustOffSlide(int h);
// bayofix: how much of the free arm's reach no longer pulls back hand `h`'s gun held in two hands while V thrusts its
// bayonet (or dagger) now (0 .. vr_flat_thrust_2h_drive, by the thrust's share): both hands drive it forward
// (vr_flatsight.cpp pinToGrip / gripPull). 0 for a pole weapon, a gun with no blade on it, or no thrust.
[[nodiscard]] float bayonetDrive2H(int h);
// The free hand carried that share of the way to the blade's hotspot of the weapon in the guard (vr_flatsight.cpp
// apply, over its grip's pin and before vr_twohand takes the hold).
void bladePin(hands::State& s);

// The two-handed melee stance (vr_flat_melee_2h_*: a melee weapon swung by a handle, the other hand empty): its share
// for hand `h`, the one holding the weapon (0 the one-handed hold .. 1 the stance), eased in and out over vr_flat_melee_2h_time.
// While it is above 0 vr_flatsight.cpp carries the free hand onto the weapon's grip, and vr_twohand.cpp takes that grip
// whatever the line between the hands (the stance decides the pose, not the hands' line). 0 outside flatscreen play.
[[nodiscard]] float melee2HShare(int h);

// How hand `h` must be turned for the weapon it holds to shoot along the forward of `angles`, whatever its Shot Pitch
// and Yaw (the drawn gun and its muzzle follow the hand). A hand holding nothing: `angles`.
[[nodiscard]] glm::vec3 aimRotAt(const glm::vec3& angles, int h);

// The one console line for that implication (vr_main.cpp asks before it starts a backend).
void noteBackendImplied();

// VR_Init: reads the flag, registers vr_flatplay_status, vr_flat_punch, +flatcrouch / -flatcrouch.
void init();

// VR_BeginFrame, before the hands are posed: the keys (R, V, Left Ctrl, F, G, 3, Z, X; the leans Q and E:
// vr_flatmove.cpp) and each hand's fire button (the game's own fire state: with a weapon a swing strikes with it, that
// button starts that hand's punch), the cvars the mode stands in for (reloading off, the flashlight worn with F
// switching it, body interactions on), vr_flatplay itself.
void frame();
// Splitscreen (split11): a controller seat's (2-4) own part of frame(), run in its Scope after seat 1's frame().
void seatFrame();

// The crouch Left Ctrl / +flatcrouch holds, eased 0 standing .. 1 crouched, and how far it puts his head down (units):
// vr_hands.cpp's flat branch lowers his head and his height with it, view.c's VR_FlatViewDrop the drawn view. 0
// standing, and 0 outside the mode (a headset player crouches with his own tracked head).
[[nodiscard]] float crouchRatio();
// Whether the crouch key (Left Ctrl, +flatcrouch) is held now (not prone, and not while crouch only swims down under
// water): the move's word for the server (protocol::moveFlatCrouchBit), which also gates sliding. False outside the mode.
[[nodiscard]] bool crouchHeld();
// vr_seat_test: the current seat's +flatcrouch held (the command alone, in or out of the mode).
[[nodiscard]] bool crouchCommand();
// Whether the prone toggle (vr_flat_key_prone, vr_prone_toggle) is active now (protocol::moveFlatProneBit). Separate
// from crouchHeld so lying down at speed never starts a slide. False outside the mode or under water.
[[nodiscard]] bool proneHeld();
// The crouch keys held in water, flat play and vr_flat_crouch_swim on: 1 (they swim down only, CL_BaseMove); else 0.
[[nodiscard]] float crouchSwim();
// vr_flat_crouch_trace's sample, once a frame from VR_FlatViewDrop with the drawn eye's height (world z).
void traceCrouch(float eyeZ);
// Its gun sample (adscrouch), once a frame from VR_SetupViewEntities: the main hand's weapon as drawn this frame, its
// model's origin and forward in the drawn view's frame (forward, right, up), from the drawn eye.
void traceCrouchGun(const glm::vec3& at, const glm::vec3& forward);

// The model FOV (vr_flat_model_fov, docs/vr-port/FLATPLAY.md): the player's own models and what leaves them drawn as if at
// their own field of view, whatever the world's. View-space x and y are scaled round the view axis by
// tan(world / 2) / tan(model / 2), z and w left alone, so depth stays exact against the world and the centre of the screen
// does not move; the scale fades to 1 by distance from the eye, none past vr_flat_model_fov_far. Looks only: nothing
// measured, aimed or traced reads it. numbers: x the scale (0: off, and outside the mode), y near, z far.
struct ModelFov
{
    glm::vec3 eye{0.f};
    glm::vec3 axis{0.f};
    glm::vec3 numbers{0.f};
};
[[nodiscard]] ModelFov modelFov();
// r_alias.c's flushes in the view (not a shadow map's), counted for vr_flatplay_status with those inside a headset's
// eye: temporal AA collects motion only there (vr_temporal.cpp), and the model FOV does not scale what it collects.
void                noteModelFovBatch();
[[nodiscard]] float crouchDrop();
// deskcam: how far over Quake's standing eyes (cl.viewheight over the origin, 46 over the feet)
// a flat body of eye height `eyeMetres` at `m2u` units a metre stands its eyes: its own eye height less 46 (2.8 units
// at 1.55 m and vr_world_scale 1.2), within 24 either way (0 with no eye height).
[[nodiscard]] float bodyEyeLift(float eyeMetres, float m2u);
// The current seat's standing lift in the mode (bodyEyeLift of its body height); 0 outside it. The view, the posed head
// (vr_hands.cpp placeFlat) and the move's head are that much higher standing; crouchDrop measures from there, so a
// crouched or lying eye is where it was (the boxes are Quake's, unchanged).
[[nodiscard]] float eyeLift();
// The current seat's flat eye over its box's origin now: cl.viewheight + eyeLift() - crouchDrop().
[[nodiscard]] float eyeOverOrigin();
// Lying down's eased share (vr_flat_key_prone, vr_prone_toggle): 0 up .. 1 down; 0 outside the mode.
[[nodiscard]] float proneRatio();
// The last frame's view origin (V_CalcRefdef's, after the mode's drop and lean) and drawn main hand, world: the ramp
// slide test's jitter measure (vr_flatmove.cpp vr_flatslide_ramp_test).
[[nodiscard]] glm::vec3 lastViewOrigin();
[[nodiscard]] glm::vec3 lastMainHand();
[[nodiscard]] glm::vec3 lastPoseHead(); // (the head the hands were posed from)
// The drawn body the same way: the main hand's shoulder (each frame) and the pelvis (while traceBody(true): it solves
// the torso once more a frame).
void                    traceBody(bool on);
[[nodiscard]] glm::vec3 lastMainShoulder();
[[nodiscard]] glm::vec3 lastPelvis();
// The main hand as last drawn (drawnOffset: the pose's hand with the looks and the arm's hold), world, and how many
// drawn hands the arm's hold has pulled in so far (the slide jitter measure).
[[nodiscard]] glm::vec3 lastDrawnMainHand();
[[nodiscard]] int       armHolds();

// The flatscreen look's window (vr_flat_pitch_up, vr_flat_pitch_down), in the plain game's pitch (positive looking
// down): asked at Quake/cl_main.c's CL_AccumulateCmd, where the frame's looking has all landed in cl.viewangles
// (VR_FlatPitchClamp, vr_api.h). Outside the mode the angle comes back as it was, so plain play and a headset are
// bounded only by cl_maxpitch / cl_minpitch, as they were.
[[nodiscard]] float pitchClamp(float pitch);

// vr_hands.cpp's flat-screen branch: where each hand goes and how it is turned, in world space: the hands placed in the
// body's frame off the shoulders the arms hang from (handOnBody, vr_flat_body_pose; 0: the view's frame held to vr_flat_pose_pitch),
// each hand's punch a swing of that arm about its shoulder (punchSwing). The straight out-in-front pose stands when the mode is off.
void poseHands(hands::State& s, const glm::vec3& aim);

// The body pose's two asks of the avatar (vr_avatar.cpp solveTorso), both nothing with vr_flat_body_pose 0: how far the
// chest bends for this look's pitch (degrees, + forward: vr_flat_chest_down, _up), and the neck's move off the eye a
// full crouch makes, `levelFwd` being the level look's forward (world units: vr_flat_crouch_shoulder_down, _fwd).
[[nodiscard]] float chestPitch(float pitch);
// The slide's turn of the chest back to the view (degrees about the trunk, + left): with vr_flat_slide_legs the hips and legs
// face the slide's way (the body's yaw, poseHands) and the chest turns back towards the view, at most
// vr_flat_slide_legs_twist. 0 outside a slide and the mode.
[[nodiscard]] float trunkTwist();
// Lying down, how far further under the eye the drawn trunk hangs from (units, vr_flat_prone_neck_drop): the body lies
// lower than the view, the chest almost on the floor, the gun's poses and the view as they were. 0 outside the mode.
[[nodiscard]] float     proneNeckDrop();
[[nodiscard]] glm::vec3 crouchNeck(const glm::vec3& levelFwd, float pitch);
// crouchview: how far a trunk tipped `trunkTip` degrees forward (the crouch's fold over the hips) goes with the eye a
// look up has carried back and down (world units; nothing at a level look or a look down, nor for an upright trunk; all
// of the eye's move from vr_flat_eye_pitched_body degrees of tip): solveTorso moves the posed trunk by it.
[[nodiscard]] glm::vec3 lookUpCarry(const glm::vec3& lookAngles, float trunkTip);
// The free hand `h` hanging: the move from where it stands to where it would stand off the gun in its other hand had the look been
// level (what chooses the grip: vr_view_weapon.cpp). 0 outside the mode, with vr_flat_body_pose 0, and for a hand doing anything else.
[[nodiscard]] glm::vec3 levelHang(const hands::State& s, int h);
// The held weapon's Gun Out (units before vr_flat_reach) at the look `pitch` (Quake's, positive down), the crouch as it is now:
// vr_flat_gun_out level, vr_flat_gun_out_crouch crouched, going to vr_flat_gun_out_down / _up along a smooth curve. The sweep's.
[[nodiscard]] float gunOut(float pitch);
// How far the line from `rear` to `hand` stays out of the torso (units; negative: in it; huge with no body pose).
// flatsight's wall poses score the turned weapon's points with it.
[[nodiscard]] float torsoGap(const hands::State& s, const glm::vec3& rear, const glm::vec3& hand);
// How far back along `way` (world, unit length) the weapon hand `h` holds can go from where it is now, at most `most`,
// keeping the weapon's rear vr_flat_clear_stock out of the torso (or no deeper than it is now): a wall's push back
// (flatsight's pushBack) stops at the chest. `keep` (units, 0..vr_flat_clear_stock; negative: all of
// vr_flat_clear_stock) asks for less of that clearance. vr_flat_clear_stock 0 keeps none, as ever.
[[nodiscard]] float stockBackMost(const hands::State& s, int h, const glm::vec3& way, float most, float keep = -1.f);
// The drawn body's move with the drawn view (world units): the view's own move off the pose's eye -- the walk's bob, a
// step's easing -- by vr_flat_body_bob (all of it sighted), which the drawn hands ride too (drawnOffset), so body, arms
// and hands move as one. 0 outside the mode, off the body pose, and when the drawn view isn't his own eyes. (flatbob:
// less the walk's bob, view.c's and the forward one, which the hands and the camera keep: vr_flat_body_quake_bob 0.)
[[nodiscard]] glm::vec3 bodyRide(const hands::State& s);
// The drawn view's own move off the pose's eye (`move`: s.head with the mode's nudge, camShiftWorld -- the walk's bob,
// a step's easing) and its turn off the aim (`turn`, degrees: cl.viewangles to the drawn view's, the bob's roll, a
// punch, the idle sway): what the torch worn at the eyes rides (vr_flashlight.cpp, vr_flat_flashlight_bob). False (both
// zero) outside the mode or when the drawn view isn't his own eyes (a chase view, the third-person camera).
bool viewMove(const hands::State& s, glm::vec3& move, glm::vec3& turn);
// The drawn body as last posed, carried to where this frame's will stand (the head it is posed under: s.head with bodyRide;
// avatar::skeletonUnder): for what is placed before this frame's body is posed. False when the body is not posed.
[[nodiscard]] bool drawnSkeleton(const hands::State& s, avatar::Skeleton& out);
// The hands stand on the body (vr_flat_body_pose), in the mode.
[[nodiscard]] bool onBody();
// How far the chest's share of this look carries his head and neck (vr_flat_eye_lean). In the eye's place already: solveTorso's head.
[[nodiscard]] glm::vec3 headLean(const glm::vec3& aim);

// The drawn hand's looks (vr_view.cpp VR_SetupViewEntities, as a shake: the game's hands and the shots don't move):
// kept on the drawn view (its bob, roll and kick), with the step's sway (vr_flat_sway), the walk's bob (vr_flat_bob)
// and the turn's lag (vr_flat_turnlag, vr_flat_turnlag_speed), and held within vr_flat_arm_hold of the shoulder the arm
// hangs from so the hand stays on its arm. Zero outside the mode.
void drawnOffset(const hands::State& s, int h, glm::vec3& pos, glm::vec3& angles);
// Where drawnOffset drew hand `h` last (world; before a wall's tilt): vr_flatleanpose_test's drawn guns.
[[nodiscard]] glm::vec3 drawnHand(int h);
// Hand `h`'s gun's roll about its bore, degrees (as the view's roll): leaning (Q / E), vr_flat_lean_gun_roll of the
// view's lean roll (flatmove::leanRoll); sliding, vr_flat_slide_gun_roll by the slide's share, its top out to its
// hand's side. poseHands turns the hands with it and flatsight's aim at the crosshair's point keeps it. 0 otherwise.
[[nodiscard]] float gunRoll(int h);

// The tilt at a wall drawnOffset gave hand `h` last (flatsight::wallTilt; identity outside the mode), and the drawn
// hand's move by it (`shift`): the view puts the hotspot it placed on that drawn weapon back off it, so the game's
// two-handed grip keeps the untilted gun's.
[[nodiscard]] glm::mat3 drawnWallTurn(int h, glm::vec3& shift);

// The crosshair's ray as this pose has it: the pose's head (its crouch's drop in it) with the eye's nudges
// vr_flat_cam_fwd / _up / _side, along the aim; the head alone when the drawn view is not the player's own (a chase
// view, the ragdoll tool's orbit, a view standing further from his head than vr_flat_gun_near, eased to
// vr_flat_ads_near while the ironsight is on). The one ray the ironsight centres the held weapon on and the guns aim
// along (vr_flatsight.cpp): the hands carry the same nudge, so a camera nudge moves all of it together.
void crosshairRay(const hands::State& s, const glm::vec3& aim, glm::vec3& org, glm::vec3& dir);

// Where `h`'s shoulder is as the pose measures from it, and what an arm can hold a hand at from it (world units).
[[nodiscard]] glm::vec3 shoulderOf(const hands::State& s, int h);
// The same as a level look would have it (the chest's share of the look's pitch out of it), while the hand swap runs
// (vr_flatswap.cpp: its guard plays the same against the view at any pitch); shoulderOf otherwise.
[[nodiscard]] glm::vec3 levelShoulderOf(const hands::State& s, int h);
[[nodiscard]] float     armReach();
// The arm as it is, unstretched: shoulder to wrist, straight (the bones alone; units).
[[nodiscard]] float armLength();

// The eye's nudge (vr_flat_cam_*) in the world at the view's angles `aim`: 0 0 0 at the defaults, and outside the mode.
// The drawn body measures whether the view is inside its head from the eye it nudges (vr_avatar.cpp).
[[nodiscard]] glm::vec3 eyeNudge(const glm::vec3& aim);
// The neck's turn of the eye for a look at `aim` (vr_flat_eye_pivot, _fwd, _up; FLATPLAY.md, "The neck"), against a
// level look's eye, whoever's it is and whether or not this game plays flat: another flat-screen player's copy puts its
// drawn eyes there off the head he sends (adspose; his own values are taken to be these). 0 0 0 with the pivot off.
[[nodiscard]] glm::vec3 neckTurn(const glm::vec3& aim);
// adspose: another flat-screen player's eye off the head he sends, as his own view has it: the neck's turn and the chest's
// share of the look carrying it (neckPivotShift's, by this game's vr_flat_eye_* and vr_flat_chest_*, without the melee's lean).
[[nodiscard]] glm::vec3 seenEyeShift(const glm::vec3& aim);

// vr_flat_orbit: the drawn view off him, looking back at his own pose (a test aid: Debug > Reports).
struct Orbit
{
    float yaw{0.f};   // degrees round from the view's forward
    float dist{0.f};  // units off (0: in his eyes)
    float down{8.f};  // units below his eyes
    float pitch{0.f}; // degrees looking down (kick2h: from above, the legs' way)
};
extern Orbit orbit;
void         orbit_f();

// Tests (vr_flatplay_debug 2): the drawn weapon in the camera's frame, a line a frame.
void printDrawn(const float* origin, const float* angles);

// Tests (vr_flatplay_debug 2): the main hand's shot as the move sends it, against the view (vr_client.cpp buildMove).
void printMove(const hands::State& s);

// vr_flatplay_status: what the mode is, and its pose.
void status_f();

// vr_flat_punch [main|off] [v]: a hand's punch from the console, for the tests (V is a key and cannot be driven from a
// script; the fire buttons can, through +attack and +offhandattack). Only while the mode runs, and only with a weapon a
// swing strikes with; `v` as V's punch, whatever the hand holds (a gun's overhead swing).
void punch_f();

// vr_flat_shove_now: the shove key's shove from the console (vr_flat_key_shove's; the tests' button).
void shoveNow_f();

// vr_flat_melee_probe [1|0|done]: each punch's, overhead swing's and shove's numbers, a "flatmelee:" line as each ends
// (the hand over the eye, the weapon up and down, the shove's palm and fingers, the view's tilt); `done` the tests' end.
void meleeProbe_f();

// vr_flat_flick_test [frames] [degrees]: the view flicked hard, as the tests' mouse ("flatflick: done" at its end).
void flickTest_f();
void flickTestFrame();

// The keys flat play reads itself (vr_flat_key_*): each cvar holds a key's bind name ("" none). VR_FlatKeyOwned and
// Options > Controls' "Quake VR (flat screen)" group (menu.c, through VR_FlatKeyGet/Set: rebinding, conflicts) read
// this one list (vr_flatmove.cpp).
[[nodiscard]] za::Span<cvar_t* const> keyCvars();
// Each key cvar holds up to keySlots keys ("c CTRL": bind names, a space between; his words 2026-11-25, two bindings per
// action). One way to read and set them, for every action: keyNum (slot's key, -1 none), keyIs (one of its keys), keyHeld
// (one of them down now), setKey (a slot set, or cleared with key <= 0: the slots stay packed, a key in one slot only).
// Three since padflat (2026-11-28): the keyboard's two and a gamepad's button ("c CTRL BBUTTON"; FLATPLAY.md "A gamepad").
constexpr int     keySlots = 3; // (VR_FLATKEY_SLOTS, vr_api.h)
[[nodiscard]] int keyNum(const cvar_t& c, int slot);
// The `slot`th of its keyboard and mouse keys (a gamepad's buttons skipped: the keyboard's panels), -1 none.
[[nodiscard]] int keyNumKeyboard(const cvar_t& c, int slot);
// Its gamepad button (the first; an _ALT one is held with the alt layer's button), -1 none.
[[nodiscard]] int keyNumPad(const cvar_t& c);
// The gamepad button `key` set as the action's (in place of the button it had, or added; -1 its button cleared), its
// keyboard keys kept; the button taken off every other flat key first (one action a button).
void setPadKey(cvar_t& c, int key);
// Every flat key's gamepad button back to its default's (padflat; the keyboard's keys kept): the Controller Bindings
// screen's Reset for a gamepad.
void resetPadKeys();
// split21 (vr_flatmove.cpp): a seat 2-4's own gamepad buttons for the flat keys (its Controller Bindings screen sets
// them through setPadKey / resetPadKeys while it is current; the cvars stay seat 1's): cleared (seat_unbindall),
// whether it has them, written to the config (seat_flatkey lines, Key_SeatWriteBindings), the config's command.
void               seatPadKeysClear(int s);
[[nodiscard]] bool seatPadKeysOwn(int s);
void               writeSeatPadKeys(cfgtext_t* f, int s);
void               seatFlatKey_f();
// Once (vr_flat_pad_defaults_version): a config whose flat key has keys of its own but no gamepad button gets its
// default's button where no other flat key has it; a gamepad's alt layer and scoreboard binds where unbound.
void               fillPadDefaults();
[[nodiscard]] bool isPadKey(int key);
[[nodiscard]] bool keyIs(const cvar_t& c, int key);
[[nodiscard]] bool keyHeld(const cvar_t& c);
// Whether one of key cvar `c`'s keys that `except` does not list is held (flatkick: the punch's keys less the kick's).
[[nodiscard]] bool keyHeldExcept(const cvar_t& c, const cvar_t& except);
void               setKey(cvar_t& c, int slot, int key);
// Whether key cvar `c` is read now: the holsters' number keys (vr_flat_key_cycle_*, _holster_*, _drop_left/_right) only
// with vr_flat_holsters on (off, the number keys pick weapons as before).
[[nodiscard]] bool keyActive(const cvar_t& c);

// A bot's hands (MP bots phase 1; his words 2026-11-18: "reuse some of the code we use for the player in flatscreen mode
// for the weapon placement, melee attacks"), posed on the server by this file's own code with the bot's AI's decisions in
// place of the mouse and the keys: the guns' places off the shoulders, one gun or two (targetOffset), each turned so its
// shot goes at what the bot aims at (aimRotAtCrosshair), the melee hold's turn, the weapon's overhead swing
// (overheadSwing) and the parry's guard (parryPose). What a bot leaves out: the body pose (its hands off the old anchor in
// the view's frame, vr_flat_body_pose 0's), the crouch, the slide, the stance, the ironsight, walls and the drawn hand's
// looks; lying down only its gun pose, off its lying shoulders (BotPoseIn::lying). Hand indices as HAND_OFF / HAND_MAIN.
struct BotPoseIn
{
    glm::vec3 origin{0.f}; // its box's origin
    glm::vec3 eye{0.f};    // its eyes (origin + view_ofs)
    glm::vec3 aim{0.f};    // its view's angles
    glm::vec3 target{0.f}; // what it aims at (the guns turn to it, the swing comes down on it)
    bool      hasTarget{false};
    int       slot[2]{-1, -1}; // the Weapon Offsets slot each hand's weapon has (-1: an empty hand)
    int       wid[2]{0, 0};    // and its weapon id
    double    now{0.0};        // the server's time
    double    swingAt{-1e9};   // when its main hand's overhead swing began (the server's time)
    float     windup{0.f}; // seconds its swing is held raised at the top beyond a player's (its telegraph, by skill)
    float     parry{0.f};  // its main hand's share of the parry's guard (0..1, the AI eases it)
    float     eyeHeight{1.75f}; // its standing eye height (metres): its arms' length with it
    // (botliearms) Lying down's share (0..1, eased: its prone box): its hands then off its lying body's shoulders (laid
    // under and behind `drawnEye`, the head every client draws) at flat-screen play's lying-down gun pose
    // (vr_flat_gun_*_prone), not reaching up to where a standing body's would be.
    float     lying{0.f};
    glm::vec3 drawnEye{0.f};
};
struct BotPoseOut
{
    glm::vec3 pos[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 rot[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    int       swingPhase{0}; // the main hand's swing: 0 none, 1 the windup (strikes nothing), 2 the strike and after it
};
void poseBot(const BotPoseIn& in, BotPoseOut& out);

} // namespace qvr::flatplay
