// decls/vr_util.h -- the game functions of vr_util.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
glm::vec3 VRGetWeaponFireRot (game::Ent self, float);
glm::vec3 VRGetWeaponFireRotFwd (game::Ent self, float);
void VR_WeaponFired (game::Ent self, float);
glm::vec3 VRForwardOf (glm::vec3);
int asPainFn (int);
int fromPainToTouchFn (int);
void VRSetMeleeHitSoundPlayed (game::Ent, float, float);
void VR_SoundVaried (game::Ent, float, game::Str, float, float);
void VRSetAttackFinished (game::Ent, float, float);
void VRSetWeaponFrame (game::Ent, float, float);
void VRSetAmmoCounter (game::Ent, float, float);
void VRSetWeaponFlags (game::Ent, float, float);
void VRSetWeaponClipSize (game::Ent, float, float);
void VRSetLavaGunFired (game::Ent, float, float);
glm::vec3 VRGetHeadPos (game::Ent);
glm::vec3 VRGetEntHandVelU (game::Ent, float);
float VRGetCurrentAmmo (game::Ent self, float);
float VRIsAmmolessWeapon (game::Ent self, float);
void VRPassEntWeapon (game::Ent, float, float);
void VRSetEntWeapon (game::Ent, float, float);
void VRSetEntWeaponFlags (game::Ent, float, float);
float VRGetEntWeapon (game::Ent, float);
int VRGetEntWeaponPtr (int, float);
int VRGetEntWeaponFlagsPtr (int, float);
float VRIsHandEmpty (game::Ent, float);
void VRSetHandEmpty (game::Ent, float);
float VRIsTouchingHandFake (game::Ent);
float VRGetTouchingHand (game::Ent);
float VRIsHandtouchHandFake (game::Ent);
float VRGetHandtouchHand (game::Ent);
float VRSetBit (float, float, float);
void VRSetTeleporting (game::Ent, float);
void VRSetOffHandGrabbingBit (game::Ent, float);
void VRSetOffHandPrevGrabbingBit (game::Ent, float);
void VRSetMainHandGrabbingBit (game::Ent, float);
void VRSetMainHandPrevGrabbingBit (game::Ent, float);
void VRSet2HAiming (game::Ent, float);
void VRSetOffHandReloadFlickingBit (game::Ent, float);
void VRSetOffHandPrevReloadFlickingBit (game::Ent, float);
void VRSetMainHandReloadFlickingBit (game::Ent, float);
void VRSetMainHandPrevReloadFlickingBit (game::Ent, float);
float VR_FlatPlay (game::Ent);
float VR_HandMotionTracked (game::Ent, float);
float VR_HandButtonSwing (game::Ent, float);
float VR_HandLinesKept (game::Ent);
float VR_HandMotionAction (game::Ent, float);
float VR_HandTwoFisted (game::Ent, float);
float VR_FlatGuardHand (game::Ent);
float VR_FlatFistGuard (game::Ent);
bool VR_PoseParries (game::Ent);
float VRIsWeaponReloadingEnabled (game::Ent);
float VRIsWeaponReloadingEnabledForInst (game::Ent, float, game::Ent);
float VRIsWeaponReloadingEnabledForWeapon (game::Ent, float);
float VRIsWeaponReloadingEnabledFor (game::Ent self, game::Ent, float);
float VRIsWeaponReloadFlickingEnabledFor (game::Ent self, game::Ent, float);
float VR_OwnerSpared (game::Ent self, game::Ent);
game::Ent VR_Player ();
game::Ent VR_NextPlayer (game::Ent);
game::Ent VR_PlayerAlive ();
float VR_IsLiquid (float);
float clamp (float, float, float);
float VR_Wrap180 (float);
glm::vec3 VR_Cross (glm::vec3, glm::vec3);
glm::vec3 VR_Lerp (glm::vec3, glm::vec3, float);
float VR_Smooth (float);
float VR_PointSegmentDistance (glm::vec3, glm::vec3, glm::vec3);
float VR_SegmentDistanceEps (glm::vec3, glm::vec3, glm::vec3, glm::vec3, float, float);
float VR_SegmentDistance (glm::vec3, glm::vec3, glm::vec3, glm::vec3);
float VR_Rope_IsChain (game::Ent);
float VR_Rope_Is (game::Ent);
} // namespace qc
