// decls/vr_wpnholster.h -- the game functions of vr_wpnholster.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float getHolsterWeapon (game::Ent self, float);
void setHolsterWeapon (game::Ent self, float, float);
void setHolsterWeaponModel (game::Ent self, float, game::Str);
float getHolsterWeaponFlags (game::Ent self, float);
void setHolsterWeaponFlags (game::Ent self, float, float);
float isReloadHolsterHotspot (float, float, game::Ent);
void forcegrabbable_think_impl (game::Ent self);
void forcegrabbable_think (game::Ent self);
void wpnthrow_think ();
void forcegrabbable_touch ();
void wpnthrow_touch ();
void wpnthrow_handtouch_impl (float, int, int, int, int);
float wpnthrow_midair_catch (game::Ent, game::Ent, float);
float wpnthrow_hand_takes (game::Ent, game::Ent, float);
float wpnthrow_handtouch_ent_hand (game::Ent, float);
void wpnthrow_handtouch_ent (game::Ent);
void wpnthrow_handtouch ();
game::Str VRGetHolsterName (float);
float VRIsHolsterHovered (game::Ent, float);
void VRSetHolsterHovered (game::Ent, float, float);
float VRIsHolsterPrevHovered (game::Ent, float);
void UpdateHolsterHover (game::Ent);
void VRHolsterHaptic (game::Ent self, game::Ent, float, float);
void VRHolsterHapticBuzz (game::Ent self, game::Ent, float, float);
void SetThrownWeaponMetalNoiseOnTouch (game::Ent, float);
float GetThrownWeaponMetalNoiseOnTouch (game::Ent);
void SetThrownWeaponDisappearOnHit (game::Ent, float);
float GetThrownWeaponDisappearOnHit (game::Ent);
void SetThrownWeaponDealDamage (game::Ent, float);
float GetThrownWeaponDealDamage (game::Ent);
void SetThrownWeaponBaseDamage (game::Ent, float);
float GetThrownWeaponBaseDamage (game::Ent);
void SetThrownWeaponTimeout (game::Ent, float);
float GetThrownWeaponTimeout (game::Ent);
void MakeGrabbable (game::Ent);
void MakeThrown ();
glm::vec3 LegacyThrowVelocity (float, glm::vec3);
glm::vec3 LegacyThrowSpin (glm::vec3, glm::vec3);
float VRMetersToUnits ();
float VR_Throw_Gravity ();
float VR_Throw_GravityScale ();
float VR_Throw_DmgSpeed ();
void CreateThrownWeapon ();
glm::vec3 randomVec (float);
void CreateWeaponDrop (game::Ent, float, glm::vec3);
game::Ent VR_DeathDropOf (game::Ent, float, float, game::Ent, float);
void VR_DeathDrops (game::Ent);
void CreateAmmoBoxWeaponDrop (game::Ent, float, glm::vec3);
float VRAngleBetween (glm::vec3, glm::vec3);
glm::vec3 VRThrowAssist (game::Ent, glm::vec3, glm::vec3, float);
glm::vec3 VRThrowSpinCapped (glm::vec3);
glm::vec3 VR_Throw_WeaponVel (float, float, glm::vec3, glm::vec3, float, game::Ent); // (systhrow: its record, AD_WeaponModel)
glm::vec3 VR_Throw_WeaponVel (float, float, glm::vec3, glm::vec3, float); // (no record: the base model's)
void DropWeaponInHandScaled (game::Ent self, game::Ent, float, float, float, float);
void DropWeaponInHand (game::Ent self, game::Ent, float, float, float);
void VRPutWeaponInHolster (game::Ent self, game::Ent, float, float, float, float, game::Ent);
void VRReloadWeapon (game::Ent, float, float, float);
void VRUnloadWeapon (game::Ent self, game::Ent, float, float, float);
void VRTryReloadWeapon (game::Ent, float, float, float);
void VRTryUnloadWeapon (game::Ent self, game::Ent, float, float, float);
float VRWeaponLoadProtected (game::Ent, float);
float VRWeaponGivenHeld (game::Ent, float);
void VR_Scene_HoldGiven (game::Ent, float);
float VRWeaponLetGo (game::Ent, float, float);
float VRLetGoDropsAt (float);
float VRWeaponLeavingHand (game::Ent self, game::Ent, float);
void VRHandStopFiring (game::Ent, float);
void VRHandOffWeapon (game::Ent self, game::Ent, float);
float VRTryHandOff (game::Ent, float, float, float);
void VRTakeCarriedWeapon (game::Ent self, game::Ent, float);
void VRWeightWrenchFrame (float);
void VRHolsterRefused (game::Ent, float, float, float, float);
void VRHolsterHandWeapon (game::Ent self, game::Ent, float, float);
void VRSwitchWeaponHands (game::Ent, float);
float VR_FlatSwap_Passable (game::Ent, float);
float VR_FlatSwap_Give (game::Ent, float, float, game::Ent);
void VR_FlatSwapHands (game::Ent);
void VRDrawHolsterWeapon (game::Ent self, game::Ent, float, float);
void VRLetGoAtHolster (game::Ent self, game::Ent, float, float, float, float, float);
void VRWeaponLetGoDone (game::Ent, float);
void DoHandImpl (game::Ent, float, float, float, float, float, float);
void W_Frame ();
void SuperDamageSound (game::Ent self);
} // namespace qc
namespace qct
{
void VR_Throw_WeaponVel ();
} // namespace qct
