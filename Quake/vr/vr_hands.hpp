// vr_hands.hpp -- per-frame client-side VR body state: head, hands, body yaw and crouch, in
// world space. Computed once per host frame from the backend's tracking (or the standing pose
// when VR is off) and shared by the VR move and the view entities.

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::hands
{

// (A glm vector member's `{}` is zero: glm's default constructor is defaulted, so value-initialization zeroes it. It
// spares the ~250 files that include this the overload resolution of glm::vec3{0.f} against glm's constructor
// templates, ~8 ms a file; bs3headers.)
struct State
{
    bool valid{false};
    // The time of this frame's poses (the tracking's: TrackingState::time after slow motion's filter, the player's own
    // clock; -1 unknown). The server's ticks (72 Hz) beat against the headset's frames, so a tick's pose may be one or
    // two frames newer than the last tick's: the melee's speeds are measured over the poses' times, not the ticks'.
    double poseTime{-1.0};

    glm::vec3 playerOrigin{}; // the player's box (its middle; the floor below the head less the lean)
    glm::vec3 lean{};         // the head's horizontal offset from it (vr_lean_radius)
    // The play space's turn about the vertical through playerOrigin + lean (hands::playSpaceYaw; flat screen: the aim's
    // yaw): what the thumbstick's turn moves. A hand's place on the body is its offset from there turned back by it.
    float turnYaw{0.f};
    // Where the play space's origin is in the world (flat screen: playerOrigin), turned by turnYaw: a tracked point's
    // world place is spaceOrigin + rotateYaw(its place in the room, turnYaw). Only the artificial movement (the stick's
    // walk and turn, a push, a fall, the stairs) moves it; the real body's moves in the room do not.
    glm::vec3 spaceOrigin{};
    glm::vec3 head{};          // world eye position
    glm::vec3 headAngles{};    // pitch, yaw, roll (view convention: pitch down is positive)
    float     headHeight{0.f}; // metres above the play-space floor
    float     bodyYaw{0.f};
    // Equipment Anchor Headset (vr_gear_anchor 1, your own body in a headset only): the holsters and pouches keep their
    // place from the head, turned to gearYaw (the head's yaw, past a deadzone: torso::gearYaw) instead of riding the
    // body (body::holsterPositions and the rest).
    bool  gearOnHead{false};
    float gearYaw{0.f};
    float crouchRatio{0.f}; // 0 standing .. 1 crouched (relative to vr_height_calibration)
    // Leaning (vr_lean_detect): how sure the head's offset from the box is a lean (1: the body stays where it stands)
    // rather than a step (0: it follows), and the cues that told (vr_debug_lean): the head's drop below its standing
    // height, its tilt towards the offset, the hands left behind, and that standing height (metres).
    float     leanHold{0.f};
    glm::vec4 leanCues{};
    float     standingHeight{0.f}; // the head's standing height (metres), learnt: how far down it has gone for a lean

    glm::vec3 eyeOrigin[2]{}; // [0] left, [1] right (headset only)
    glm::vec3 eyeAngles[2]{};

    glm::vec3 pos[2]{}; // [0] off hand, [1] main hand
    glm::vec3 rot[2]{};

    // Round 21, third pass: the controllers as tracked (their grip pose, before the calibration's angles, the held
    // weapon's Hand and Weapon Together offset and anything after: vr_show_controller), and their calibrated aim
    // (vr_gunangle and the rest: where the controller points, before the weapon's offset: vr_show_controller_laser).
    glm::vec3 controllerPos[2]{};
    glm::vec3 controllerRot[2]{};
    // The hand calibrated on its controller (hands::calibration), before the held weapon's Hand and Weapon Together
    // offset: the empty hand's place (Match Controller Preview).
    glm::vec3 calibratedPos[2]{};
    glm::vec3 calibratedRot[2]{};
    // Where the hand is before anything holds it out (the walls, the two-handed grip, the weight's spring): the
    // offsets' place (vr_debug_hand_offset measures from it).
    glm::vec3 unresolvedPos[2]{};
    glm::vec3 unresolvedRot[2]{}; // (and its turn: Ghost Hands draw it there)
    glm::vec3 aimRot[2]{};
    // After the posing test: each controller's grip pose (the runtime's: where its handle is; controllerPos/Rot are the
    // pose moved off it by the legacy controller pose): the Show Controller preview is drawn there.
    glm::vec3 gripPos[2]{};
    glm::vec3 gripRot[2]{};
    // The world turn the held weapon's Hand and Weapon Together offset gave the hand (rot = wholeTurn * the rot it had):
    // the view turns the weapon (posed from the rot before it) rigidly by it, so the muzzle turns exactly with it.
    glm::mat3 wholeTurn[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    // The world turn the hand calibration's roll gave the hand (calibratedRot = calTurn * the rot before it): the weapon
    // is posed from the rot before it and turned rigidly by it too (after it, wholeTurn), so that it rolls exactly with
    // the hand (its angle offsets are Euler angles added to the hand's: turned by them, it would turn a little otherwise).
    glm::mat3 calTurn[2]{glm::mat3{1.f}, glm::mat3{1.f}};

    // Where each hand's palm is (its middle, as the jointed hand is drawn free: the empty hand) relative to pos, in the
    // frame of rot (x forward, y right, z up: hands::redirect's), set by the view: a cup hotspot is taken by the palm.
    bool      palmValid[2]{false, false};
    glm::vec3 palmLocal[2]{};
    glm::vec3 visualRot[2]{}; // what the weapons are drawn at (flick spin)

    // Velocities in metres (radians) per second, in Quake axes turned with the play space, not
    // including the player's own movement: what the QC's thresholds and multipliers expect.
    glm::vec3 vel[2]{};
    glm::vec3 angVel[2]{};
    // The controller's own velocity behind each hand (slow motion: the slowed hand lags it, its speed capped at
    // vr_timescale_hand_speed; timescale::controllerPose), in the game's time as `vel`; `vel` otherwise. The hands'
    // gestures (the judo throw, the lift, the leg pull) go by it: the same real motion works in bullet time.
    glm::vec3 ownVel[2]{};
    glm::vec3 headVel{};

    int hotspot[2]{0, 0}; // body::Hotspot of each hand

    // Weapon muzzles, from the weapon models' anchor vertices: set by the view when it renders,
    // and kept until the next render (moves are sent before rendering).
    bool      muzzleValid[2]{false, false};
    glm::vec3 muzzle[2]{};
    // Each held gun's loading port (immersive reloading, vr_view.cpp loadPorts), placed with the muzzles: where a round
    // held in the other hand goes in.
    bool      loadPortValid[2]{false, false};
    glm::vec3 loadPort[2]{};
    // And the way a round lies going in there (unit, world; zero: none): the shotgun's tube and the super shotgun's
    // barrels forward (a shell's open end leads), a magazine gun's well up (the seated magazine's feed end). A loose
    // round loads by contact only lying so (QC vr_reload.qc VR_Reload_LooseFrame).
    glm::vec3 loadPortAxis[2]{};
    // And the way its opening faces (unit, world, outwards): the shotgun's port down from the receiver, the open super
    // shotgun's breech back from the barrels, a well down from the gun. A loose round goes in from that side only.
    glm::vec3 loadPortFace[2]{};
    // The magazine attached to each hand's gun (held by its handle or carried; immersive reloading, vr_view.cpp
    // magazineBox), as drawn: a box, its middle and its three half-axes (the first from the middle to the feed end, up
    // into the well; then across it, then through it). All four zero: none. The server tests hits and grips on it.
    bool      magBoxValid[2]{false, false};
    glm::vec3 magBox[2][4]{};
    // Where a magazine sits seated in each hand's gun, whether one is in or not (reloadmags: flat play's procedural reload
    // brings a new one there, vr_flatprocreload.cpp): the magazine prop's origin (its middle) and its model's axes (unit,
    // world: forward, left, up to the feed end), as QC VR_Reload_SeatedMagAngles has a seated one. Placed with the ports.
    bool      magSeatValid[2]{false, false};
    glm::vec3 magSeat[2][4]{};
    // Each hand on the magazine of the other hand's gun (within Pull Reach of its box, nearer it than the gun's other
    // grips; or holding it two-handed): its hotspot is body::HS_MAGAZINE from the next frame (twohand::updateHotspots).
    bool onMagazine[2]{false, false};
    bool magBoxEmbedded[2]{false, false}; // holdpoint: magBox is a stuck gun held by its handle (vr_view_weapon.cpp)
    // Where each hand was (pos) when the view placed the muzzles and ports above, at the end of its render. A move is
    // sent before the frame's render, so it carries them along by how far the hand has gone since (vr_client.cpp
    // handMuzzle): after a map load (the last render was the old map's, or this one's with the player at the world's
    // origin), a load or a teleport they were left far behind, and the server's line from the hand to its muzzle
    // crossed the map, pressing a button on the way (archive/ROUND21.md, "A far button pressed at a map load").
    glm::vec3 placedFrom[2]{};
    // And the play space's turn then (turnYaw): carriedSincePlaced carries a muzzle with the stick's turn since too (a
    // snap turn's 45 degrees: the server's blade line, and the gibs it places on it, from the hand turned). Not the
    // wrist's own turn: the blade line keeps following the swing as it always has (melee).
    float placedTurnYaw{0.f};

    // Where the other hand grips each weapon in the "fixed" two-handed display mode (a
    // foregrip vertex of the weapon model), placed with the muzzles.
    bool      grip2HValid[2]{false, false};
    glm::vec3 grip2H[2]{};
    float     grip2HBias[2]{0.f, 0.f};    // its hotspot's bias: units off the distance it is taken by (round 21)
    bool      grip2HCup[2]{false, false}; // it is a cup (a two-handed pistol grip): held, but no two-handed aim
    bool grip2HPalm[2]{false, false}; // a cup hotspot: grip2H is where the helping hand's palm goes (taken by the palm)
    float grip2HSticky[2]{1.f, 1.f}; // its hotspot's Stickiness: times how far the held hand may go off it before it lets go
};

// Hand calibration (Hand/Gun Calibration > Hand Calibration): where each hand sits on its controller, so that the drawn
// hand is where the real one is. `move`: centimetres along the controller's grip axes (x along the handle, y left, z up:
// Show Controller's red, green, blue, before its preview offsets). `turn`: degrees, pitch (down: vr_gunangle,
// vr_offhandpitch), yaw (left: vr_gunyaw, vr_offhandyaw), roll (the right side down) -- yaw then pitch turn the
// controller (about its tracked point, as ever), then the roll turns the hand about where it points, through the grip.
// The off hand's own values, or (vr_handcal_off_mirror) the main hand's mirrored: y, yaw and roll the other way. The
// whole hand moves (what it holds, its muzzle, its melee points, the body's arm); 0 moves nothing.
struct Calibration
{
    glm::vec3 move{};
    glm::vec3 turn{};
};
[[nodiscard]] Calibration calibration(int hand);

// Sides. The hands are the physical ones: HAND_OFF is always the left controller and HAND_MAIN the right, drawn, posed
// and solved as such (both work the same: either holds, fires, swings and climbs). There is no main hand setting: each
// thing with a side has its own (archive/ROUND21.md, "Handedness: separate options"): the stick that moves
// (vr_stick_swap; with Move Towards: Hand, its hand's pointing steers; the other stick turns), the wrist gadget's arm
// (vr_gadget_arm) and the torch's hip (vr_flashlight_side, vr_flashlight.cpp).
[[nodiscard]] int moveHand();   // the moving stick's hand: HAND_OFF (the left), or HAND_MAIN with vr_stick_swap 1
[[nodiscard]] int gadgetHand(); // the wrist gadget's arm: HAND_OFF (the left), or HAND_MAIN with vr_gadget_arm 1


// Where a hand's palm is (State::palmLocal), or its point if not known.
[[nodiscard]] glm::vec3 palmPoint(const State& s, int hand);

// The calibration's move of hand `hand` (0 off, 1 main) off its controller this frame (tracking space, metres): a mock
// hand put at a world point (vr_mock_hand_to_absolute) takes it off.
[[nodiscard]] glm::vec3 calibrationOffset(int hand);

// The server set the view yaw: turn the play space to match (headset only).
void setServerYaw(float yaw);

// The local player is walking through a teleporter (vr_portals.cpp): its view angle and body jump about to come are a
// turn by `yawDegrees` about the gate (the play space, the lean and the stairs' easing kept through), not a teleport's.
void portalCrossing(int seat, float yawDegrees);
// A walk through a teleporter's angle has not come from the server yet (the message setServerYaw is about to take), and
// the gate's turn (flat-screen play: vr_flatplay.cpp keeps the view going on as it was).
[[nodiscard]] bool portalAnglePending(float& yawDegrees);

// Turns the play space (thumbstick turning), in degrees, positive to the left.
void addTurn(float degrees);
// A turn of the turning stick (smooth, or a snap): the play space's, and the lean kept on the body (vr_lean_turn).
void                stickTurn(float degrees, bool snap);
[[nodiscard]] float playSpaceYaw();

// vr_body_error [mark|label]: where the game has the body (its box, the feet) in the room and which way it faces there,
// against the mark (vr_debug_body_error logs it).
void bodyError_f();

// Motion playback (vr_motion_play.cpp): the play space's turn as a take had it (a pending server yaw
// dropped), and the head's lean off the box's middle (world units, horizontal).
void setPlaySpaceYaw(float yaw);

// The calibration's pitch and yaw on a controller's tracked orientation (tracking space): where the hand points (the
// menu's laser).
[[nodiscard]] glm::quat aimedController(const glm::quat& controller, int hand);

// A new map (VR_OnClientClearState): what follows the client's time (cl.time starts over) begins afresh.
void resetClientState();
// Motion playback (vr_motion_play.cpp): a take starts afresh, as in a new game, whatever played before: the head's last
// position (not a step into this take), the lean, the torso and the hands' velocities.
void resetForPlayback();
// vr_recenter (VR Settings' Reset Position): the body back under the head now (after a lean, or steps the body couldn't
// follow), where its box fits; the torso turned to face where the head does.
void recenter_f();
void setLean(const glm::vec3& worldLean);

// A frame outside the host frames (a dialog's, VR_ModalMessageFrame): the head and hands read again from the new
// tracking, in the same host frame. Else the eyes kept the last host frame's head, and the headset showed that image
// stuck to the face.
void refresh();

// Flatscreen play (vr_flatplay.cpp): the pose made again from the view as it is now, this frame's mouse turn and the
// origin the client has just moved the player to (for the move, and again for the drawn hands). The frame's velocities
// are kept: they are measured between the frames' first poses, as ever (a pose made again at the frame's end would be
// next frame's, and the hands would difference to standing still).
void relatch();

// Updated at most once per host frame; valid only while connected to a VR-protocol server (or demoViewOnly()).
[[nodiscard]] State& current();

// A demo of another protocol (id's demo1-3) played on the Quest (or under -glescompat): the head placed for the eyes,
// the player's own models (hands, body, guns, holsters, the wrist gadget) and their lights not drawn: they are not the
// demo's (C4u, QUEST_OPTIMISATIONS.md 6za: in demo1 they cost the Quest 3 ~18 ms of GPU a frame).
[[nodiscard]] bool demoViewOnly();

// World-space distance the head walked in the play space since the last call (room-scale
// movement, sent with each move).
[[nodiscard]] glm::vec3 takeRoomscaleMove();

// Body anchor used for holsters, the torso and shoulder stocks: `offsets` are forward, right
// and up (scaled by vr_height_calibration), from the player origin under the head (with the lean).
[[nodiscard]] glm::vec3 bodyAnchor(const State& s, const glm::vec3& offsets);

// Round 21, third pass: a weapon slot's Hand and Weapon Together offset applied to a hand's pose (`h`: mirrored for
// the off hand), as the hands are updated with the held weapon's; `turn` the world turn it gave (true if it turned the
// hand). And the held weapon's taken off a pose of `s` (the posing mode's hand as an empty hand at its controller).
bool wholeOffset(int slot, int h, glm::vec3& pos, glm::vec3& rot, glm::mat3& turn);
void undoWholeOffset(const State& s, int h, glm::vec3& pos, glm::vec3& rot);

// Helpers.
[[nodiscard]] glm::vec3 forward(const glm::vec3& angles);
void                    angleVectors(const glm::vec3& angles, glm::vec3& fwd, glm::vec3& right, glm::vec3& up);
[[nodiscard]] glm::vec3 rotateYaw(const glm::vec3& v, float degrees);                 // about the vertical axis
[[nodiscard]] glm::vec3 redirect(const glm::vec3& v, const glm::vec3& angles);        // f*x + r*y + u*z
[[nodiscard]] glm::vec3 anglesFromVectors(const glm::vec3& fwd, const glm::vec3& up); // Quake angles
[[nodiscard]] glm::mat3 basisOf(const glm::vec3& angles); // Quake angles' axes (forward, left, up)
// A point the view placed on hand `h` at the end of its render (State::placedFrom, placedTurnYaw: the muzzle), carried
// onto the hand as it is now: its move and the play space's turn since.
[[nodiscard]] glm::vec3 carriedSincePlaced(const State& s, int h, const glm::vec3& placed);

} // namespace qvr::hands
