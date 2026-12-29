// decls/vr_grapple.h -- the game functions of vr_grapple.cpp, vr_grapple_test.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_Grapple_Debug ();
float VR_Grapple_RopeMode ();
float VR_Grapple_MaxLen ();
void VR_Grapple_Haptic (game::Ent self, float, float, float, float);
float VR_Grapple_MonsterMass (game::Ent);
float VR_Grapple_IsPlainPickup (game::Ent);
float VR_Grapple_IsProp (game::Ent);
float VR_Grapple_Movable (game::Ent);
game::Ent VR_Grapple_PropHolder (game::Ent);
float VR_Grapple_Turned (game::Ent);
glm::vec3 VR_Grapple_Local (game::Ent, game::Ent, glm::vec3);
float VR_Grapple_HookScale (game::Ent);
float VR_Grapple_NewHookScale ();
float VR_Grapple_HookHome ();
float VR_Grapple_HookShortest ();
glm::vec3 VR_Grapple_HookPoint (game::Ent);
glm::vec3 VR_Grapple_RopeEnd (game::Ent);
void VR_Grapple_RopeShape (game::Ent);
float VR_Grapple_TagOf (float);
float VR_Grapple_WithTag (float, float);
float VR_Grapple_StripTag (float);
float VR_Grapple_StripTagOf (float, float);
game::Ent VR_Grapple_HookOf (float);
float VR_Grapple_NewTag ();
float VR_Grapple_HolsterWeapon (game::Ent, float);
float VR_Grapple_HolsterFlags (game::Ent, float);
void VR_Grapple_SetHolsterFlags (game::Ent, float, float);
glm::vec3 VR_Grapple_HolsterPos (game::Ent, float);
float VR_Grapple_HandHas (game::Ent, float, float);
float VR_Grapple_HolsterHas (game::Ent, float, float);
float VR_Grapple_PropHas (game::Ent, float);
float VR_Grapple_NextHolster (float);
void VR_Grapple_GunInHand (game::Ent, float);
float VR_Grapple_FindGun (game::Ent);
void VR_Grapple_Commit (game::Ent);
game::Ent getHook (game::Ent self, float);
float getHookOut (game::Ent self, float);
float getOnHook (game::Ent self, float);
float VR_Grapple_ButtonsBusy (float);
void VR_Grapple_EndTrail (game::Ent);
void GrappleTrail (game::Ent, glm::vec3, float);
game::Str VR_Grapple_StateName (float);
void VR_Grapple_SetShootable (game::Ent, float);
void VR_Grapple_SetState (game::Ent, float, game::Str);
float VR_Grapple_MustRelease (game::Ent self, float);
void VR_Grapple_Rearm (game::Ent self, float);
void VR_Grapple_Home (game::Ent, game::Str);
void VR_Grapple_Loosen (game::Ent, game::Str);
void VR_Grapple_Retract (game::Ent, game::Str);
void VR_Grapple_Free (game::Ent, game::Str, float);
void VR_Grapple_QuickRelease (game::Ent self, float);
void VR_Grapple_Detach (float);
void VR_Grapple_Shot (game::Ent, float);
void VR_Grapple_FlightOver ();
void VR_Grapple_Bite (game::Ent, game::Ent, glm::vec3);
void GrappleAnchor ();
float VR_Grapple_FlightProps (game::Ent);
void W_FireGrapple (game::Ent self, float);
void VR_Grapple_Taut (game::Ent self, game::Ent, float, float);
void VR_Grapple_PullProp (game::Ent, glm::vec3, glm::vec3);
void VR_Grapple_MoveMonster (game::Ent, game::Ent, glm::vec3, float);
void VR_Grapple_Stagger (game::Ent);
float VR_Grapple_TargetGone (game::Ent);
void VR_Grapple_AutoPull (game::Ent self, game::Ent, float);
void VR_Grapple_ReelFeel (game::Ent self, game::Ent, float, float, float);
void VR_Grapple_Stamina (game::Ent self, game::Ent);
void VR_Grapple_Log (game::Ent, float, float, float, game::Str);
float VR_Grapple_UnreelButton (game::Ent self, game::Ent, float, float, float);
void VR_Grapple_Payout (game::Ent, float, float);
float VR_Grapple_LoadRests (game::Ent self, game::Ent);
void VR_Grapple_Unwind (game::Ent self, game::Ent, float, float);
float VR_Grapple_Hangs (game::Ent);
void VR_Grapple_LoadMotion (game::Ent self, game::Ent, game::Ent);
void VR_Grapple_Settle (game::Ent);
float VR_Grapple_HoldBack (game::Ent, float, float);
void VR_Grapple_ServicePlain (game::Ent, float, float);
float VR_Grapple_TowSpeed (game::Ent);
void VR_Grapple_Tow (game::Ent self, game::Ent, float, glm::vec3);
void VR_Grapple_ServiceProp (game::Ent, float, float);
void VR_Grapple_ServiceMonster (game::Ent, float, float);
void VR_Grapple_ServiceAnchor (game::Ent, float, float);
void VR_Grapple_PullAlong (game::Ent, glm::vec3, glm::vec3, float);
void VR_Grapple_HoldTwo (game::Ent, game::Ent, glm::vec3, float, game::Ent, glm::vec3, float);
void VR_Grapple_ServiceLying (game::Ent);
void VR_Grapple_ServiceRetract (game::Ent, float);
float VR_Grapple_OtherDriver (float);
float VR_Grapple_ReelHeld (game::Ent self, float);
float VR_Grapple_UnreelHeld (game::Ent self, float);
float VR_Grapple_Buttons (game::Ent self, game::Ent, float);
float VR_Grapple_Trigger (game::Ent, float);
void VR_Grapple_ServiceHeld (game::Ent, float);
void VR_Grapple_Service (game::Ent);
void VR_Grapple_PlayerFrame ();
void VR_Grapple_GunFrames (game::Ent self);
void VR_Grapple_WorldFrame ();
void VR_Grapple_Report ();
void VR_Grapple_TestTake ();
void VR_Grapple_TestTouch ();
} // namespace qc
