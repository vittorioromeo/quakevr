// vr_revspin.hpp -- revspin (his request 2026-12-04/05, "like Revolver Ocelot"): the heavy revolver spun round the
// trigger finger by a flick of the wrist.
//
// A sharp flick of the wrist up or down about the revolver's own pitch axis (its right, wherever the hand points: the
// torch flick's measure, vr_flashlight.cpp flickFlip, in the gun's frame), the hand itself fairly still, the cylinder
// closed and no shot just fired, spins the gun in that hand round its trigger guard (the pivot on the trigger finger),
// that way, with momentum: each flick the same way adds speed (up to a cap), one the other way brakes (the wrist coming
// back just after a flick does not count), friction slows it and, slow, its last turn eases it home pointing forward
// (the grip back in the palm, the usual hold). The trigger during a spin catches it: it eases home within the catch
// time and fires nothing (the press and its release are the catch's; the next press fires). A light tick a turn in the
// hand, a firmer one on the catch; a whoosh a turn and a click on the catch. Looks only: the hand, the aim and the
// server's gun stay where they are, the drawn gun turns (vr_view_weapon.cpp setupWeapon), and the other players see it
// turn as you draw it (the drawn weapon's place and turn: VrDrawnHand). Flat-screen play: the vr_revolver_twirl_now
// command spins the revolver in your hand (bind it). Tunables: Debug > Tunables > Weapons > Revolver Spin
// (vr_revolver_twirl_*); vr_revolver_twirl_debug prints each flick taken or refused and why; vr_revolver_twirl_test is
// its self-test (Debug > Tests).

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "vr_hands.hpp"

struct qmodel_s;

namespace qvr::revspin
{

void init();

// Once per hands update (vr_hands.cpp, after the flick reload's): the flicks judged, the spins stepped (game time), the
// trigger's catch, the ticks; and the self-test's next step.
void update(const hands::State& s);

// revspin2: the guns that spin (the nail pistol and the flare gun with vr_revolver_twirl_pistols, each round its own
// pivot, vr_revolver_twirl_npistol_pivot_* / _flaregun_pivot_*).
enum class Kind
{
    None,
    Revolver,
    NailPistol,
    FlareGun,
};
// The kind of gun `model` is (None: one that never spins).
[[nodiscard]] Kind kindOf(const qmodel_s* model);
// The drawn revolver in `hand` (setupWeapon, your own, before it is placed): the gun's turn in the hand unspun
// (`handRot` the hand's angles, `gunBasis` the gun's axes: forward, left, up, as anglesBasis), remembered for the
// flicks' axis; and, spinning, `gunBasis` and `gunPos` (its model's origin) turned about the trigger guard. True when
// it turned them. `kind` the gun drawn: only the one spinning is turned (gemrev2: the frame of a switch the new gun
// was turned about the old one's pivot).
bool turnDrawn(int hand, Kind kind, const glm::vec3& handRot, glm::mat3& gunBasis, glm::vec3& gunPos);
// Your own gun drawn in `hand` this frame (setupWeapon; None: none or one that doesn't spin): which spins there.
void noteDrawn(int hand, Kind kind);
// Where `hand`'s index fingertip is drawn in that gun's frame (forward, left, up from its model's origin, unspun): the
// pivot's measure (vr_revolver_twirl_test prints it; vr_revolver_twirl_pivot_*).
void noteIndexTip(int hand, const glm::vec3& inGun);

// Whether `hand`'s trigger is the spin's now (spinning, or the catch's press not yet let go): its fire bit is not sent
// (vr_client.cpp).
[[nodiscard]] bool holdsFire(int hand);

// `hand`'s gun fired (vr_weaponfx.cpp playerFired): no flick for vr_revolver_twirl_recoil_lockout.
void fired(int hand);

// How far the gun in `hand` has spun (degrees, signed: + the barrel going down first), and whether it spins (a
// catch or the last turn's ease included).
[[nodiscard]] float angle(int hand);
[[nodiscard]] bool  spinning(int hand);

// revfingers: how far `hand`'s fingers (all but the index, the spin's pivot in the trigger guard) are eased off the
// grip to their relaxed curl (vr_revolver_twirl_hand_relaxed) while the gun spins: 0 holding ..
// vr_revolver_twirl_hand_open, opening over vr_revolver_twirl_hand_blend as it starts and closed again as it comes home
// (vr_view_hands.cpp poseFinger; the curls drawn are what the other players see: VrDrawnHand).
[[nodiscard]] float handOpen(int hand);

// revspin2 (his notes vrtesthall 2026-12-05 16-35): the spin's own finger pose, eased in and out with the hand's open
// ease (0 at rest .. 1 spinning): the index's curl each joint (vr_revolver_twirl_index_bend, inside the guard) in
// `bend`, and the result its weight; and how much of the fingers' dodge out of the spinning gun is drawn over the open
// pose (vr_revolver_twirl_finger_ik, _finger_ik_strength, times that ease; vr_view_hands.cpp poseFinger finds the
// dodge: the curl nearest the pose whose finger clears the gun as drawn).
[[nodiscard]] float indexBend(int hand, float& bend);
[[nodiscard]] float dodgeWeight(int hand);
// The self-test's notes of a finger's dodge this frame (curls a joint, the means): the pose, the dodge found, drawn.
void noteDodge(int hand, int finger, float pose, float dodge, float drawn);

void reset();

} // namespace qvr::revspin
