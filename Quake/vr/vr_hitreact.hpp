// vr_hitreact.hpp -- living hit reactions (archive/ROUND22.md, "Active ragdolls: living hit reactions"; vr_hit_react): a living
// monster struck flinches where it was struck, drawn by every client. Not a ragdoll: an additive kick layered on its
// animation, springing back in a few tenths of a second; its AI, its hitboxes and the server's frames are untouched.
//
// The server sends each blow (QVR_SVC_HITREACT: Quake/game/vr_hitreact.cpp, hitreact): the point struck, the push's direction,
// the part (PositionalDamage's: the head, an arm, a leg, the body), the damage and its share of the monster's health.
// The client draws it:
// - A monster with a ragdoll rig (vr_ragdoll.cpp's: grunts, knights, ogres, ...): the bone struck and its parents turned
//   round their joints by the push's torque (a head snaps back, an arm swings, the torso twists), a leg hit's knee
//   buckling and the torso leaning over it; each bone's turn carried by its children. Drawn through r_lerpmodels 3's
//   bone path (vr_animsmooth.cpp: a 3x4 delta per bone the alias shader adds, RigKick), whatever Model Animation is.
// - Any other model (or vr_hit_react 2): the whole model tilted about its feet by the push (its entity matrix).
// Each kick's turn follows a damped spring's answer to a blow (peak in about 70 ms, a small swing back, gone by about
// half a second: vr_hit_react_time), its size by the share of health the blow took (vr_hit_react_strength); kicks add up.

#pragma once

#include "q_defs.h"
#include "render.h"
#include "gl_model.h"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::hitreact
{

// QVR_SVC_HITREACT (vr_client.cpp's dispatch).
void parseEvent();

// QVR_SVC_ARMPOSE (vr_client.cpp's dispatch): an armed grunt's hands and weapon this server frame. relinkArms (the end
// of CL_RelinkEntities): its weapon drawn where its drawn body holds it, the hands' targets for armsWanted's IK.
void parseArmPose();
void relinkArms();
// Models in the latest arm pose, for matching a report shared by several guns. Both use CHAN_WEAPON.
[[nodiscard]] bool armedWith(int ent, const qmodel_t*& main, const qmodel_t*& off);

// A rigged entity's bones kicked now: for each bone, the rigid motion (posed model space, units) its posed vertices
// take on top of the animation: p' = rot[b] * p + pos[b]. `posed`: each bone's transform from the rest pose to the pose
// drawn. False if `e` reacts to nothing now (outputs untouched).
// Whether `e` has kicks under way (cheap: the bone path asks it first, before posing its bones).
[[nodiscard]] bool reacting(const entity_t* e);

bool boneKicks(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out);

// Armed humanoids' arms on their weapons (vr_agrunt_ik; QC vr_armedgrunt.qc, archive/ROUND22.md "Armed humanoids' arms: posed
// and skinned"): an armed humanoid's model drawn alive, its arms posed by its weapons and skinned (vr_agarms.cpp).
[[nodiscard]] bool armsWanted(const entity_t* e);
// ... for client entity `e` drawn with `model` (its own .mdl: while a frame draws it on the authored rig, e->model is
// the skinned copy, rig2::sourceModel gives its .mdl back; armsWanted on it then says no).
[[nodiscard]] bool armsWantedAs(const entity_t* e, const qmodel_t* model);

// Whether `e` has bone turns now (kicks, a strike's body, its legs' and upper body's turns), and them (boneKicks'
// form): kickInstance's (vr_animsmooth.cpp).
[[nodiscard]] bool bonesWanted(const entity_t* e);
bool boneTurns(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out);


// The whole-model tilt (models with no rig, or vr_hit_react 2): `matrix` (R_EntityMatrix's) turned about the model's
// feet. VR_AliasPreTransform's.
void tiltModel(const entity_t* e, float matrix[16]);

// tiltModel's cost (vr_hit_react_info) not counted while set: the AO gather's workers call it through
// VR_AliasPreTransform for the models not reacting (a lookup; vr_ao.cpp). Set and cleared on the main thread around them.
void pauseCost(bool paused);

// ... where it was drawn (world: its origin, its forward and up), alive (its posed arms' hands) or on a ragdoll (its
// drawn hand: ragdollProps). The one "where is this monster's weapon now" (QC weapondrawnpose(p, 0, 30 / 31 / 32): the
// disarm volumes, VR_AG_WeaponLine; a ragdoll's weapon placed there, VR_AG_RagProp). False: not drawn lately.
bool drawnWeapon(int prop, glm::vec3& at, glm::vec3& fw, glm::vec3& up);
// ... and how fast its point now at `point` (world) goes as drawn (units a second of the game's time: between its last
// two drawn places). The server's own weapon goes another way while its holder gets up (its arms blend out of the
// ragdoll), and stands still between its holder's steps, then goes the whole step in one frame.
bool drawnWeaponVel(int prop, const glm::vec3& point, glm::vec3& vel);

// Ragdoll `num` (its model `src`, the armed rig's; `scale` its size)'s weapon model `weapon` in its hand `side` (0 its main
// weapon's) placed as ragdollProps draws it (the hand's vertices fitted, its grip offsets) on the latest physics step's
// pose (ragdoll::skinnedVertices, not the drawn one between steps): `out` the weapon's frame (world: origin, units).
// vr_box3d_gunbody.cpp's gun shape follows it (Gun Collides With Owner). False: no armed rig, hand skin or published pose.
bool ragdollWeaponStep(int num, const qmodel_t* src, const qmodel_t* weapon, int side, float scale, rigpose::Rigid& out);

// Armed humanoid `ent`'s arm on `side` (0 right, 1 left) as its arms were solved lately (world): its shoulder, its
// elbow and its hand's grip point. QC weapondrawnpose(g, side, 57 / 58 / 59): the dazzle test's shielding forearm.
// False: not drawn lately.
bool drawnArm(int ent, int side, glm::vec3& shoulder, glm::vec3& elbow, glm::vec3& hand);
// ... and that hand's grip frame's turn as solved (its model's space: the Dazzle Studio's test of the hands' turns).
bool drawnHandTurn(int ent, int side, glm::quat& rot);
// ... the IK stretch its last pose message carried (its kind and pose class's, agpose::stretch; 1 none). False: none seen.
bool poseStretch(int ent, float& by);
// ... its head's middle as its arms were last solved (world; agarms::drawnHead). The Dazzle Studio's head clearance.
bool drawnHead(int ent, glm::vec3& head);
// ... shielding (the dazzle shield up): its held weapons' drawn surfaces from that head (the least of either weapon's
// distance less the head's radius: below 0 in it), `drawn` as drawn, `uncorrected` without the client's head clearance
// (vr_agrunt_dazzle_clear; archive/ROUND26.md "dazzle5"). False: not measured in the last frames (not shielding, no weapon).
bool shieldHeadClear(int ent, float& drawn, float& uncorrected);
// ... its wrist on `side` as drawn (world; the shielding forearm's end, the head clearance's pivot). False: as above.
bool drawnWrist(int ent, int side, glm::vec3& out);
// ... its hand's grip point on `side` as drawn less the head clearance's turn and slide (world: the shield's pose
// itself, the sweep's forearm and hand). False: as above.
bool clearedGrip(int ent, int side, glm::vec3& out);

// An armed humanoid's held weapon (entity `prop`) as the arms drew it lately (this listen server's own view, within
// the last 0.15 s): `turn` the rotation (world; its axis times degrees) from the server's forward to the drawn one, `off`
// the drawn origin less the server's. QC weapondrawnpose(p, 0, 21 / 22): its shots go along the drawn line
// (vr_agrunt_shot_drawn). False: not drawn lately.
bool drawnWeaponTurn(int prop, glm::vec3& turn, glm::vec3& off);

// End one drawn weapon check, shared by the console and the armed humanoid suite.
bool reportRagWeapon(const char* label, float maxError);

// vr_hit_react_info (Debug > Reports > Hit Reactions Now).
void registerCommands();

} // namespace qvr::hitreact
