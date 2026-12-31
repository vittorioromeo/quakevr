// vr_flashlight.hpp -- the chest flashlight (vr_flashlight): a straight tactical torch (round 21; a
// right-angle one before) stored hanging from a clip on the belt's left (vr_flashlight_side) side, lens down (lighting
// only the feet: it is meant to be taken, clipped on a gun or worn on the head). Only deliberate presses switch or
// unclip it: an open, still hand. On the belt it is a holster slot like the others (round 26, "flashgrab"): an empty
// hand's grip in its grab zone takes it at once, moving or not (a hand arriving already closed does not: it must press
// there); Holster Setup drags its place and turn and sizes its grab zone (vr_flashlight_grab_range). A hand at it with
// the trigger switches it on or off; an empty hand's grip takes it, held in the fist like a real torch (the tube
// through the curled fingers, lighting along it: out of the thumb's side in the low grip, out of the little finger's in
// the overhead one; the upper face button, B or Y, turns it round in the fist); let go, it flies back to the chest on
// its retracting cord. Held near the gun in the other hand, B or Y clips it along the gun's barrel (under it, or beside
// a bulky gun): it lights where the gun aims until the free hand takes it off again (at the lamp, B or Y) or the gun
// leaves the hand (holstered, dropped, thrown, switched), when it goes back to the chest. Let go there instead, it
// clips on as well with vr_flashlight_auto_gun (the gun) or vr_flashlight_auto_head (the head). Held at a temple, B or
// Y clips it on the head (round 21), a head torch lighting where the head looks, until a hand at it takes it off (B or
// Y: back to the chest, or into the hand if it grips; or the grip alone: into the hand). On death, at the intermission
// and on any map change it goes back to the chest, switched as it was; a fresh start switches it off. vr_flashlight 2,
// Always on Head (patch 1.0.1): none of the above but the head torch. It is worn at the temple on vr_flashlight_side's
// side and never anywhere else (no torch on the belt, no taking it, no clipping it on a gun); a hand's trigger at it
// switches it. On when the mode is chosen and at a fresh start; a save restores it as it was (a save made in another
// mode: worn, on). Leaving the mode puts it back on the belt.
//
// Client-side only: its model is a VR view entity (progs/vrflashlight.mdl, make_flashlight.py) and
// its beam a spot light at the lens (lighting::dlightSpot: per pixel on the world and on models,
// with its own perspective shadow map), a faint wider spill cone and a faint glow at the lamp; and
// a soft cone of light in the air (vr_flashlight_beam), added onto each eye's scene. flashbeam (his item 13,
// 2026-11-28): the other players' lit torches' cones too (vr_flashlight_beams: Off, Yours Only, Everyone's), in
// network play and in each splitscreen seat's view.

#pragma once

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "vr_move.hpp"
#include "vr_hands.hpp"
#include "vr_view.hpp"

namespace qvr
{
class SeatStep;
}

namespace qvr::savefx
{
struct Writer;
struct Reader;
} // namespace qvr::savefx
namespace qvr::flashlight
{

void init();

// A map's load (VR_NewMap): the torch's model loaded and its shape read from it, not in the map's first frame.
void prepare();
void prepareGunSpots(); // the map's load, after the guns: where it clips on each (1-2 ms a gun, as it first came near)

// Once per frame, as the view is set up, before it moves the drawn hands (out of the body, out of models, knocked,
// shaken): the hands the game reads, what lights the lamp up for a hand (as a press there is judged on them).
void noteGameHands(const hands::State& s);

// Once per frame, as the view is set up: moves the lamp, places its model in `ve` and lights its
// beam.
void setupView(const SeatStep& own, const hands::State& s, view::ViewEntity& ve);

// This client's torch as last placed (multiplayer: the move's, for the other players; MP_PLAN.md, "Held weapons'
// state"): where it is, its model shown, lit, its reach.
void netLamp(VrDrawnLamp& out);

// An online client's level change (VR_OnRemoteLevelChange), the current seat's: out, left where it is worn, as
// saveState does on the host.
void remoteLevelChange();

// Another player's torch (vr_mpavatar.cpp; `lamp` from his entity's origin `origin`): its model placed in `ve` (hidden
// when his is not shown) and, lit, its beam's spot, spill and glow lights as yours are lit (unshadowed; keys of
// `player`). And its beam's visible cone in the air (flashbeam, vr_flashlight_beams 2: so that you see whose torch is
// on and where its light comes from), shaped for this frame and drawn with yours (drawTranslucent).
void drawOther(int player, const VrDrawnLamp& lamp, const glm::vec3& origin, view::ViewEntity& ve);
// How many of `player`'s torch's lights are alive now (vr_mp_avatars' mp_lamp line).
[[nodiscard]] int otherLights(int player);
// flashbeam: 1 when `player`'s torch's visible beam was shaped (and shows) this frame or the last (mp_lamp's beam=);
// how many other players' beams this seat's view shows (vr_seat_render_test's torch steps).
[[nodiscard]] int otherBeam(int player);
[[nodiscard]] int otherBeams();

// The cord (vr_flashlight_cord), in each eye's opaque scene (VR_DrawSceneOpaque): lit, depth-tested.
void drawOpaque();

// Whether the cord was drawn in the last frame (vr_gear_status; vr_flashlight_cord_info).
[[nodiscard]] bool cordDrawn();

// The visible beam, in each eye's scene after the translucent pass (VR_DrawSceneTranslucent):
// depth-tested, added onto the scene.
void drawTranslucent();

enum class Button
{
    Trigger,
    Grip,
    Secondary // the upper face button: B on the right controller, Y on the left
};

// A press of `hand`'s, before the lighter or the lamp takes it: whether the lamp was lit for it (vr_flashlight_probe).
void notePress(int hand);

// A controller's trigger, grip or upper face button pressed or released (vr_input.cpp). True when
// the flashlight takes it (switching it, holding it, turning it round in the fist, clipping it to a
// gun or taking it off): the game does not see it. A press it takes, it also takes the release of.
[[nodiscard]] bool button(int hand, Button b, bool pressed);

// After a Secondary press it took: true (once) when the flashlight went into `hand` whose grip the
// game had seen pressed (a hand on the gun's foregrip taking the lamp off): the game must see the
// grip let go, the flashlight has it now.
[[nodiscard]] bool tookGrip(int hand);

// Once a frame (vr_input.cpp, after the buttons): a grip pressed before the hand reached the lamp takes it with the
// grip still held, on the head only, as the hand comes to rest at it (the late grip, archive/ROUND21.md "Flashlight:
// lit, gripped, nothing"; on the belt a hand arriving closed takes nothing, round 26). Then tookGrip(hand) is true: the
// game saw that press and must see it let go.
void lateGrips();

// Once a frame, after the input (the hands as last placed): a sharp flick of the wrist up or down turns the torch held
// in a hand over, as its B/Y does (vr_flashlight_flick; voice note vrfiringrange 17:28).
void flicks();

// A fresh game's baseline: off, on the chest. Loading subsequently restores the saved state.
void reset();
// Player field/level parm persistence. Transient poses and model pointers are rebuilt.
// `levelChange` (a changelevel, not a save): the light switched off where it is, belt, hand, gun or head, in every
// mode and in flat play, and saved so (his note 2026-12-17: a lit beam alerts the next level's monsters). A loaded
// save keeps its own.
void saveState(bool levelChange = false);
void restoreState();
void saveFlight(savefx::Writer&);
void restoreFlight(savefx::Reader&);

// Whether `hand` holds the flashlight: that hand does not force grab (its move tells the server,
// QVR_BUTTON_*HANDBUSY, and its aim beam is not drawn).
[[nodiscard]] bool holds(int hand);

// Whether the lamp was lit up for `hand` in the last view: its next grip press is the lamp's.
[[nodiscard]] bool litFor(int hand);

// How far `hand` is from where it reaches the lamp not held (on the body, on its way home, on the head; on a gun, the
// free hand), over that reach: below 1 it is at the lamp (lit, taken by a press). Very large when no hand reaches it.
// vr_body_collide lets the body go of a hand coming to it (as of a hand coming to a holster): the hand is drawn where
// it is, at the lamp that lights up for it.
[[nodiscard]] float reachRatio(const hands::State& s, int hand);

// The game directory changed (VR_OnGameDirChanged): the guns' torch spots (by model name) forgotten, the torch's
// shape read again from its model.
void onGameDirChanged();

// vr_model_reload: models were read again (`torch`: the torch's among them, its Shape read again and printed).
void onModelsReloaded(bool torch);

// Where the torch held by `hand` is drawn this frame (its entity's origin and angles, as setupView places it): for the
// hand's grasp, solved before the torch is placed (no frame's lag between them).
[[nodiscard]] bool heldPlace(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& angles);

// Round 21, the author's tuning notes: how a hand's fingers hold the torch, per grip (vr_flashlight_low_* and _high_*),
// as a weapon's (Weapon Offsets > Fingers on the Weapon).
struct Fingers
{
    bool      manual{false}; // Manual: each finger at its curl, no fitting; else they wrap the torch
    float     curl[5]{};     // thumb first: 0 open, 1 a fist (Manual)
    float     thumbAcross{}; // the thumb across the palm, 0..1 (Manual)
    float     overlap{0.3f}; // how far the fingers and palm may sink into it, 0..1 of weapons::maxOverlapCm (Automatic)
    float     bias[5]{};     // the finger tweaks, thumb first: a share of a full curl (negative: more open)
    glm::vec3 thumb{0.f};    // the thumb's place (as a weapon's Thumb X/Y/Z)
};

// How `hand`'s fingers hold the torch it holds (false: it does not hold it).
[[nodiscard]] bool fingers(int hand, Fingers& out);

// Round 21: whether `hand`'s upper face button (B/Y) is the flashlight's now: the hand holds it, or it is on the head
// and the hand is at it. The off hand's Y then does not start a voice note at the mouth (vr_input.cpp).
[[nodiscard]] bool wantsSecondary(int hand);

// The beam as last lit (the host's own lamp; none while off): its lens, axis, reach (units) and the cosine of its
// cone's half angle (the monsters' eyes, vr_stealth.cpp). False when it is off.
[[nodiscard]] bool beamNow(glm::vec3& lens, glm::vec3& dir, float& range, float& cosOuter);

// Whether a dynamic light is one of the lamp's own (its spot, spill and glow): it lights what it points at, not its holder.
[[nodiscard]] bool ownsLight(int key);

// Holster Setup (vr_holstersetup.cpp; round 26, "flashgrab"): the belt torch as a holster slot, where its settings put
// it now (vr_flashlight_forward/_up/_out, _tilt/_yaw/_roll, mirrored by vr_flashlight_side), wherever the torch is.
struct BeltSlot
{
    glm::vec3 tail{0.f}, lens{0.f}, middle{0.f}; // its axis's ends and middle (world)
    glm::quat rot{1.f, 0.f, 0.f, 0.f};           // its turn (x along the beam, z the switch's side)
    float     reach{0.f};                        // units from its axis a hand takes it at (vr_flashlight_grab_range)
};
// False: no torch on the belt (off, Always on Head, flatscreen play).
[[nodiscard]] bool beltSlot(const hands::State& s, BeltSlot& out);
// How deep `p` is in the slot's grab zone: 0 on its axis, 1 at its reach, more outside.
[[nodiscard]] float beltRatio(const BeltSlot& slot, const glm::vec3& p);
// Sets vr_flashlight_tilt, _yaw and _roll (rounded to half degrees) so that the belt torch is turned `rot` in the world.
void setBeltTurn(const hands::State& s, const glm::quat& rot);

} // namespace qvr::flashlight
