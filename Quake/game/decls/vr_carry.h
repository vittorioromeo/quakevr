// decls/vr_carry.h -- the game functions of vr_carry.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void VR_Skewer_Link (game::Ent);
void VR_Skewer_ListRebuild ();
game::Ent VR_Skewer_ListFrom (game::Ent);
game::Ent VR_Skewer_ListFirst ();
game::Ent VR_Skewer_ListNext (game::Ent);
void VR_Skewer_Gone (game::Ent);
void VR_Skewer_Frame (game::Ent self);
game::Ent VR_Carry_Held (game::Ent, float);
float VR_Hand_KindOf (game::Ent);
void VR_Hand_Set (game::Ent, float, game::Ent, float);
void VR_Hand_Take (game::Ent, float, game::Ent);
void VR_Hand_Release (game::Ent, float, game::Str);
void VR_Hand_SetBusyEnt (game::Ent, float, game::Ent);
void VR_Hand_Busy (game::Ent, float, float, game::Ent, game::Str);
void VR_Hand_Unbusy (game::Ent, float, float, game::Str);
void VR_Hand_DeriveHand (game::Ent, float);
float VR_Hand_HeldOff (game::Ent, float);
void VR_Hand_Derive (game::Ent);
float VR_Hand_BusyHolds (game::Ent, float, float);
void VR_Hand_ReleaseThing (game::Ent, game::Ent, game::Str);
void VR_Hand_RekindHand (game::Ent, float, game::Ent);
void VR_Hand_Rekind (game::Ent);
void VR_Hand_Check (game::Ent, float);
void VR_Hand_Frame (game::Ent);
float VR_Carry_IsHolding (game::Ent, float);
void VR_Carry_Loose (game::Ent);
void VR_Carry_Forget (game::Ent);
float VR_Carry_PunchMult (game::Ent, float);
float VR_Carry_BodyPushes (game::Ent, float, game::Ent);
float VR_Carry_Hanging (game::Ent);
float VR_Carry_FloatGrace (game::Ent, float, game::Ent);
float VR_Carry_FloatGraceGrip (game::Ent, float, game::Ent);
void VR_Carry_FloatGraceFrame (game::Ent);
void VR_Carry_Nudge (game::Ent, float, game::Ent);
game::Str VR_Carry_GrabSound (game::Ent);
void VR_Carry_FitToHand (game::Ent, float, game::Ent);
void VR_Carry_Start (game::Ent, float, game::Ent);
void VR_Carry_Regrip (game::Ent self, float, game::Ent);
float VR_Thrown_Mass (game::Ent);
float VR_Thrown_Lenient (game::Ent);
float VR_Thrown_HitSpeed (game::Ent);
float VR_Thrown_HeavyMult (game::Ent, float);
float VR_Thrown_2hMult (game::Ent);
float VR_Thrown_Damage (game::Ent, float);
glm::vec3 VR_Throw_Spin (glm::vec3, float, float);
void VR_Throw_TwoHanded (game::Ent, game::Ent);
float VR_Throw_2hRecent (float);
float VR_Throw_Inherit (game::Ent);
glm::vec3 VR_Throw_BackProject (game::Ent self, game::Ent, float, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, float);
float VR_Throw_Stale (game::Ent, float);
float VR_Throw_HandMayStrike (game::Ent, float);
float VR_SmallGib_BlowSpared (game::Ent);
float VR_Throw_SparedBlows (game::Ent, game::Ent);
void VR_Throw_SelfStart (game::Ent, game::Ent);
game::Ent VR_Throw_Thrower (game::Ent);
void VR_Throw_SelfFrame ();
float VR_Prop_Approach (game::Ent, game::Ent, glm::vec3);
float VR_Prop_ImpactWeight (float);
float VR_Prop_Flung (float, float, float);
// systhrow: the one strike of a thrown, flung or dropped thing (C++ only, no table line): thing, target, by, damage,
// VR_HIT_BLADE/BASH, mass kg, speed u/s; returns the damage after the zone. The last one's note (the tests').
float VR_Thrown_Strike (game::Ent, game::Ent, game::Ent, float, float, float, float);
struct ThrownStrikeNote
{
	int targ{0}; // its target's edict offset
	float zone{0.0f}; // PositionalDamage's region (VR_REGION_HEAD...)
	float mat{0.0f}; // the material used (a target that never bleeds: stone)
	float dmg{0.0f};
	int staggered{0};
	int count{0}; // strikes so far
};
const ThrownStrikeNote& VR_Thrown_StrikeLast ();
// systhrow (sysauditB Thrown 5): the two-hand throw's hand velocity and flick (both hands averaged, times `mult`) or one
// hand's (C++ only, no table line): a weapon's and a prop's alike.
glm::vec3 VR_Throw_HandsVel (game::Ent, float, float, float, glm::vec3&);
void VR_Carry_Throw (game::Ent self, game::Ent, glm::vec3);
glm::vec3 VR_Carry_ThrowVel (game::Ent, glm::vec3, glm::vec3, float);
void VR_Carry_Release (float, game::Ent);
void VR_CollectFx_Note (game::Ent);
void VR_CollectFx_Send (game::Ent self, float, game::Ent, float);
float VR_Carry_IsCollectable (game::Ent, float);
void VR_Carry_ItemsFrame (game::Ent self);
void VR_Carry_FullCue (game::Ent self, float, game::Ent);
void VR_Carry_Take (float, game::Ent);
float VR_Carry_On (game::Ent);
float VR_Carry_AutoCollect (float, game::Ent);
float VR_Carry_AtHolster (game::Ent self, float);
void VR_Carry_HoldGiven (game::Ent, float, game::Ent);
float VR_Carry_GivenHeld (game::Ent self, float, game::Ent);
void VR_Carry_HandFrame (float);
float VR_Carry_FollowTeleported (game::Ent self, game::Ent, glm::vec3, glm::vec3, float);
void VR_Carry_Teleported (game::Ent, glm::vec3);
float VR_Carry_Follow (game::Ent, glm::vec3);
void VR_Carry_Dead (game::Ent self);
void VR_Carry_KeepAlive (game::Ent);
void VR_Carry_TrySecondHand (game::Ent self, float);
void VR_Carry_EndTwoHands (game::Ent self, game::Ent);
void VR_Carry_TwoHandFrame ();
float VR_Carry_GripPressed (game::Ent, float);
void VR_Ragdoll_Handtouch ();
void VR_Ragdoll_LetGo (game::Ent self, float, game::Ent);
float VR_Ragdoll_HandSpares (game::Ent, game::Ent, float);
float VR_Ragdoll_HandFrame (game::Ent self, float, game::Ent);
void VR_Carry_Handtouch ();
void VR_Carry_Weapontouch ();
void VR_Gib_Touch ();
void VR_Gib_FadeAnew (game::Ent);
void VR_MakeGibGrabbable (game::Ent);
float VR_Gib_IsDestroyable (game::Ent);
float VR_SmallGib_BlowBursts (game::Ent);
void VR_Gib_Hit (game::Ent, game::Ent, float, glm::vec3, game::Str);
void VR_Gib_MakeDestroyable (game::Ent, float);
float VR_Gib_TurnedByThrower (game::Ent);
float VR_Gib_HardThrow (game::Ent);
float VR_Gib_BurstSpeed (game::Ent);
float VR_Gib_Impact (game::Ent, float, glm::vec3, game::Str);
float VR_Prop_Kind (game::Ent);
game::Str VR_Prop_KindName (float);
float VR_Prop_Full (game::Ent);
float VR_Prop_BreakSpeed (game::Ent, float);
float VR_Prop_HandWearFrom (float);
float VR_Prop_WearFrom (game::Ent, float, float, float, game::Str);
float VR_Prop_Wear (game::Ent, float, float, game::Str);
float VR_Prop_Impact (game::Ent, float, glm::vec3, game::Str, game::Ent);
float VR_Prop_BlowDamage (game::Ent self, game::Ent, float, float);
float VR_Prop_HeldSmash (game::Ent, glm::vec3, glm::vec3);
float VR_Gib_HandImpact (game::Ent, float, glm::vec3, float, game::Str);
void VR_Gib_Think2 (game::Ent self);
void VR_Gib_Released (game::Ent, float, float);
float VR_Gib_Damage (game::Ent, game::Ent, game::Ent, float);
void VR_Gib_Die (game::Ent self);
bool VR_Gib_TriggerRemove (game::Ent); // (hurt_touch: a gib gone quietly; C++ only, no table line)
void VR_Head_StopFlies (game::Ent);
void VR_Head_RemoveSilenced (game::Ent self);
void VR_BloodMist (glm::vec3, glm::vec3, float);
glm::vec3 VR_Gib_Middle (game::Ent);
void VR_Gib_Burst (game::Ent, glm::vec3);
float VR_Dummy_Clean (game::Ent);
float VR_Gore_Bleeds (game::Ent);
void VR_Gore_Hit (game::Ent, game::Ent, game::Ent, float);
void VR_Gore_Burst (glm::vec3, glm::vec3, float);
void VR_Gore_Gibbed (game::Ent self);
void VR_Gore_Killed (game::Ent);
glm::vec3 VR_Gore_Fling (glm::vec3);
float VR_Gore_Stick (game::Ent, glm::vec3, glm::vec3, float);
void VR_Gore_Handover (game::Ent self);
void VR_Gib_FlingThink2 (game::Ent self);
void VR_Gore_WatchFling (game::Ent);
void VR_Gib_StuckThink2 (game::Ent self);
float VR_Gib_StrikeDamage (float);
void VR_Gib_Blow (game::Ent self, float, game::Ent, float, glm::vec3, glm::vec3);
void VR_Gib_Struck (game::Ent, float, game::Ent);
float VR_Slab (float, float, float, float);
float VR_SegmentBox (glm::vec3, glm::vec3, glm::vec3, glm::vec3);
game::Ent VR_Gib_HeldByOther (game::Ent, float);
float VR_Gib_OnLine (game::Ent, glm::vec3, glm::vec3, float);
void VR_Gib_KnockOut (game::Ent, game::Ent);
void VR_Gib_TraceHeld (game::Ent self, glm::vec3, glm::vec3);
void VR_Gib_HeldFrameHand (float);
void VR_Gib_HeldFrame ();
void VR_Carry_Setup (game::Ent);
} // namespace qc
