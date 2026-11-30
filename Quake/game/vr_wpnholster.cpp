// vr_wpnholster.cpp -- the game code of QuakeC's vr_wpnholster.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_wpnholster.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg3.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_wpnholster.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int holsterhover = 948;
constexpr int holsterprevhover = 954;
} // namespace g
namespace fld
{
constexpr int holsterprevhover = 641;
constexpr int holsterhover = 635;
constexpr int angles = 19;
constexpr int stickyarmed = 613;
constexpr int stickypending = 614;
} // namespace fld
namespace qb
{
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int propthink = 307;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int impactsound = 300;
constexpr int particle2 = 67;
constexpr int remove = 14;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int weapongrabspot = 84;
constexpr int clientpref = 243;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int atan2 = 64;
constexpr int findradius = 20;
constexpr int weaponvalue = 125;
constexpr int throwvelocity = 131;
constexpr int weapondrawnpose = 95;
constexpr int ejectcasings = 75;
constexpr int weaponanygrip = 85;
constexpr int portal_carry = 321;
constexpr int isragdoll = 149;
constexpr int ragdollgrab = 155;
constexpr int ragdollrelease = 172;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int getHolsterWeapon = 3007;
constexpr int setHolsterWeapon = 3008;
constexpr int setHolsterWeaponModel = 3009;
constexpr int getHolsterWeaponFlags = 3010;
constexpr int setHolsterWeaponFlags = 3011;
constexpr int isReloadHolsterHotspot = 3012;
constexpr int forcegrabbable_think_impl = 3013;
constexpr int forcegrabbable_think = 3014;
constexpr int wpnthrow_think = 3015;
constexpr int forcegrabbable_touch = 3016;
constexpr int wpnthrow_touch = 3017;
constexpr int wpnthrow_handtouch_impl = 3018;
constexpr int wpnthrow_midair_catch = 3019;
constexpr int wpnthrow_handtouch_ent_hand = 3020;
constexpr int wpnthrow_handtouch_ent = 3021;
constexpr int wpnthrow_handtouch = 3022;
constexpr int VRGetHolsterName = 3024;
constexpr int VRIsHolsterHovered = 3025;
constexpr int VRSetHolsterHovered = 3026;
constexpr int VRIsHolsterPrevHovered = 3027;
constexpr int UpdateHolsterHover = 3028;
constexpr int VRHolsterHaptic = 3029;
constexpr int VRHolsterHapticBuzz = 3030;
constexpr int SetThrownWeaponMetalNoiseOnTouch = 3031;
constexpr int GetThrownWeaponMetalNoiseOnTouch = 3032;
constexpr int SetThrownWeaponDisappearOnHit = 3033;
constexpr int GetThrownWeaponDisappearOnHit = 3034;
constexpr int SetThrownWeaponDealDamage = 3035;
constexpr int GetThrownWeaponDealDamage = 3036;
constexpr int SetThrownWeaponBaseDamage = 3037;
constexpr int GetThrownWeaponBaseDamage = 3038;
constexpr int SetThrownWeaponTimeout = 3039;
constexpr int GetThrownWeaponTimeout = 3040;
constexpr int MakeGrabbable = 3041;
constexpr int MakeThrown = 3042;
constexpr int LegacyThrowVelocity = 3043;
constexpr int LegacyThrowSpin = 3044;
constexpr int VRMetersToUnits = 3045;
constexpr int VR_Throw_Gravity = 3046;
constexpr int VR_Throw_GravityScale = 3047;
constexpr int VR_Throw_DmgSpeed = 3048;
constexpr int CreateThrownWeapon = 3049;
constexpr int randomVec = 3050;
constexpr int CreateWeaponDrop = 3051;
constexpr int VR_DeathDropOf = 3052;
constexpr int VR_DeathDrops = 3053;
constexpr int CreateAmmoBoxWeaponDrop = 3054;
constexpr int getWeaponMode = 3055;
constexpr int VRAngleBetween = 3056;
constexpr int VRThrowAssist = 3057;
constexpr int VRThrowSpinCapped = 3058;
constexpr int VR_Throw_WeaponVel = 3059;
constexpr int DropWeaponInHandScaled = 3060;
constexpr int DropWeaponInHand = 3061;
constexpr int VRPutWeaponInHolster = 3062;
constexpr int VRReloadWeapon = 3063;
constexpr int VRUnloadWeapon = 3064;
constexpr int VRTryReloadWeapon = 3065;
constexpr int VRTryUnloadWeapon = 3066;
constexpr int VRWeaponLoadProtected = 3067;
constexpr int VRWeaponGivenHeld = 3068;
constexpr int VR_Scene_HoldGiven = 3069;
constexpr int VRWeaponLetGo = 3070;
constexpr int VRLetGoDropsAt = 3071;
constexpr int VRWeaponLeavingHand = 3072;
constexpr int VRHandStopFiring = 3073;
constexpr int VRHandOffWeapon = 3074;
constexpr int VRTryHandOff = 3075;
constexpr int VRTakeCarriedWeapon = 3076;
constexpr int VRWeightWrenchFrame = 3077;
constexpr int VRHolsterRefused = 3078;
constexpr int VRHolsterHandWeapon = 3079;
constexpr int VRSwitchWeaponHands = 3080;
constexpr int VR_FlatSwap_Passable = 3081;
constexpr int VR_FlatSwap_Give = 3082;
constexpr int VR_FlatSwapHands = 3083;
constexpr int VRDrawHolsterWeapon = 3084;
constexpr int VRLetGoAtHolster = 3085;
constexpr int VRWeaponLetGoDone = 3086;
constexpr int DoHandImpl = 3087;
constexpr int W_Frame = 3088;
constexpr int SuperDamageSound = 3089;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_wpnholster.qc:7
float getHolsterWeapon (float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHolsterWeapon, 2);
	const Ent self = game::self ();
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return self.holsterweapon0; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return self->holsterweapon0;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return self.holsterweapon1; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return self->holsterweapon1;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { return self.holsterweapon2; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return self->holsterweapon2;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { return self.holsterweapon3; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return self->holsterweapon3;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { return self.holsterweapon4; }
	if (xHolster == G->FL_CLIENT_)
	{
		return self->holsterweapon4;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { return self.holsterweapon5; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return self->holsterweapon5;
	}
	// bprint("`getHolsterWeapon`: invalid holster ID: ");
	QBUILTIN(qb::bprint, QSTR(57225, "`getHolsterWeapon`: invalid holster ID: "));
	// bprint(ftos(xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHolster));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// return self.holsterweapon0;
	return self->holsterweapon0;
}

// vr_wpnholster.qc:24
void setHolsterWeapon (float xHolster, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeapon, 2);
	const Ent self = game::self ();
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { self.holsterweapon0 = v; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweapon0, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { self.holsterweapon1 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweapon1, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { self.holsterweapon2 = v; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::holsterweapon2, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { self.holsterweapon3 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::holsterweapon3, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { self.holsterweapon4 = v; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		self.set (&qfields::holsterweapon4, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { self.holsterweapon5 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		self.set (&qfields::holsterweapon5, v);
		return;
	}
	// bprint("`setHolsterWeapon`: invalid holster ID: ");
	QBUILTIN(qb::bprint, QSTR(57226, "`setHolsterWeapon`: invalid holster ID: "));
	// bprint(ftos(xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHolster));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// }
}

// vr_wpnholster.qc:44
void setHolsterWeaponModel (float xHolster, int v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeaponModel, 2);
	const Ent self = game::self ();
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { self.holsterweaponmodel0 = v; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel0, game::Str (v));
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { self.holsterweaponmodel1 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel1, game::Str (v));
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { self.holsterweaponmodel2 = v; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::holsterweaponmodel2, game::Str (v));
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { self.holsterweaponmodel3 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel3, game::Str (v));
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { self.holsterweaponmodel4 = v; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		self.set (&qfields::holsterweaponmodel4, game::Str (v));
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { self.holsterweaponmodel5 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponmodel5, game::Str (v));
		return;
	}
	// bprint("`setHolsterWeaponModel`: invalid holster ID: ");
	QBUILTIN(qb::bprint, QSTR(57227, "`setHolsterWeaponModel`: invalid holster ID: "));
	// bprint(ftos(xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHolster));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// }
}

// vr_wpnholster.qc:60
float getHolsterWeaponFlags (float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHolsterWeaponFlags, 2);
	const Ent self = game::self ();
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  return self.holsterweaponflags0;
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return self->holsterweaponflags0;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) return self.holsterweaponflags1;
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return self->holsterweaponflags1;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       return self.holsterweaponflags2;
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return self->holsterweaponflags2;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      return self.holsterweaponflags3;
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return self->holsterweaponflags3;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     return self.holsterweaponflags4;
	if (xHolster == G->FL_CLIENT_)
	{
		return self->holsterweaponflags4;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    return self.holsterweaponflags5;
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return self->holsterweaponflags5;
	}
	// bprint("`getHolsterWeaponFlags`: invalid holster ID: ");
	QBUILTIN(qb::bprint, QSTR(57228, "`getHolsterWeaponFlags`: invalid holster ID: "));
	// bprint(ftos(xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHolster));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// return self.holsterweaponflags0;
	return self->holsterweaponflags0;
}

// vr_wpnholster.qc:77
void setHolsterWeaponFlags (float xHolster, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHolsterWeaponFlags, 2);
	const Ent self = game::self ();
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { self.holsterweaponflags0 = v; return; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags0, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { self.holsterweaponflags1 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags1, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { self.holsterweaponflags2 = v; return; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::holsterweaponflags2, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { self.holsterweaponflags3 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags3, v);
		return;
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { self.holsterweaponflags4 = v; return; }
	if (xHolster == G->FL_CLIENT_)
	{
		self.set (&qfields::holsterweaponflags4, v);
		return;
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { self.holsterweaponflags5 = v; return; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		self.set (&qfields::holsterweaponflags5, v);
		return;
	}
	// bprint("`setHolsterWeaponFlags`: invalid holster ID: ");
	QBUILTIN(qb::bprint, QSTR(57229, "`setHolsterWeaponFlags`: invalid holster ID: "));
	// bprint(ftos(xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHolster));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// }
}

// vr_wpnholster.qc:97
float isReloadHolsterHotspot (float xHotspot, float xWeapon, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::isReloadHolsterHotspot, 3);
	float mode;
	// float mode = VR_Reload_ModeOfInst(xWeapon, xInst); // (the weapon's own override, else the global)
	mode = qc::VR_Reload_ModeOfInst(xWeapon, xInst);
	// if(mode == QVR_RELOADMODE_ALLHOLSTERS)
	if (mode == G->TRUE_)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(mode == QVR_RELOADMODE_NONE)
	if (mode == G->cVR_OffHand)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xHotspot == QVR_HS_LEFT_HIP_HOLSTER ||
	// xHotspot == QVR_HS_RIGHT_HIP_HOLSTER;
	return (xHotspot == G->AID_LAVA_NAILS_) || (xHotspot == G->QVR_HS_RIGHT_HIP_HOLSTER_);
}

// vr_wpnholster.qc:117
void forcegrabbable_think_impl ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_think_impl, 2);
	float ternary, t0;
	// propthink((VR_EnemyGun_DepletedSkipped(self) || VR_Run_RefusesEnt(self)) ? 0 : vr_weapondrop_particles_on);
	t0 = qc::VR_EnemyGun_DepletedSkipped(G->self.ofs ());
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_Run_RefusesEnt(G->self.ofs ());
	}
	if (t0 || F(OFS_RETURN))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->vr_weapondrop_particles_on;
	}
	QBUILTIN(qb::propthink, ternary);
	// }
}

// vr_wpnholster.qc:124
void forcegrabbable_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_think, 1);
	const Ent self = game::self ();
	// forcegrabbable_think_impl();
	qc::forcegrabbable_think_impl();
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// }
}

// vr_wpnholster.qc:145
void wpnthrow_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_think, 2);
	float ternary, t0;
	// if(deathmatch && time > GetThrownWeaponTimeout(self))
	t0 = G->deathmatch != 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::GetThrownWeaponTimeout(G->self.ofs ());
		t0 = G->time > F(OFS_RETURN);
	}
	if (G->deathmatch && t0)
	{
		// VR_Saw_PropStop(self);
		qc::VR_Saw_PropStop(G->self.ofs ());
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// VR_Saw_PropThink();
	qc::VR_Saw_PropThink();
	// if(VR_AxeStick_IsStuck(self))
	t0 = qc::VR_AxeStick_IsStuck(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// VR_AxeStick_Think(); // stuck in something by its blade (vr_axestick.qc)
		qc::VR_AxeStick_Think();
		// if(self.think == wpnthrow_think)
		if (E(G->self)->think == G->wpnthrow_think)
		{
			// self.nextthink = (self.vr_stick_kind == 2 && VR_Embed_Held(self)) ? time : time + 0.02; // (2: AXESTICK_PROP)
			if (E(G->self)->vr_stick_kind == 2.0f && qc::VR_Embed_Held(G->self.ofs ()))
			{
				ternary = G->time;
			}
			else
			{
				ternary = G->time + 0.0199999996f;
			}
			game::self ().set (&qfields::nextthink, ternary);
		}
		// return;
		return;
	}
	// forcegrabbable_think_impl();
	qc::forcegrabbable_think_impl();
	// self.nextthink = time + 0.02;
	game::self ().set (&qfields::nextthink, G->time + 0.0199999996f);
	// }
}

// vr_wpnholster.qc:171
void forcegrabbable_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::forcegrabbable_touch, 3);
	float finalDmg, posDmgType, adjDmg, ternary_77505, pop, wasAlive, t2;
	int t1 = I(77513); // (read before written on a path: the VM's slot)
	int ternary, ternary_77501, ternary_77504, thrower, t0;
	glm::vec3 dir, v0;
	// if(self.owner != world && other == self.owner)
	t0 = QI(E(G->self)->owner != G->world);
	if (t0)
	{
		t1 = QI(G->other == E(G->self)->owner);
	}
	if (QF(t0) && QF(t1))
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// VR_Prop_Flung(0, 0, TRUE);
	qc::VR_Prop_Flung(0.0f, 0.0f, G->TRUE_);
	// if(!self.vr_rigid)
	if (!QI(E(G->self)->vr_rigid))
	{
		// self.gravity = 0;
		game::self ().set (&qfields::gravity, 0.0f);
	}
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT && other.takedamage && vlen(self.velocity) < VR_Thrown_HitSpeed(self))
	t1 = QI(E(G->other)->takedamage);
	t0 = QI((E(G->self)->throwhit == G->cVR_OffHand) && QF(t1));
	if (t0)
	{
		t1 = QI(qbi::vlen(E(G->self)->velocity));
		t1 = QI(QF(t1) < qc::VR_Thrown_HitSpeed(G->self.ofs ()));
	}
	if (QF(t0) && QF(t1))
	{
		// self.netname != "" ? self.netname : self.classname, other.classname, vlen(self.velocity) / VRMetersToUnits(),
		if (QI(QCPP_SNE(E(G->self)->netname, QSTR(53425, ""))))
		{
			ternary = E(G->self)->netname.id ();
		}
		else
		{
			ternary = E(G->self)->classname.id ();
		}
		t0 = QI(qbi::vlen(E(G->self)->velocity));
		t0 = QI(QF(t0) / qc::VRMetersToUnits());
		// VR_Thrown_HitSpeed(self) / VRMetersToUnits()));
		t1 = QI(qc::VR_Thrown_HitSpeed(G->self.ofs ()));
		t1 = QI(QF(t1) / qc::VRMetersToUnits());
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57230, "throw hit: %s into %s at %.1f m/s, under %.1f: no damage, th..."), ternary, E(G->other)->classname.bits (), t0, t1));
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
		// self.throwhit = QVR_THROWHIT_HIT;
		game::self ().set (&qfields::throwhit, G->TRUE_);
	}
	// if(self.throwhit == QVR_THROWHIT_NEVER_HIT)
	if (E(G->self)->throwhit == G->cVR_OffHand)
	{
		// float finalDmg = VR_Thrown_Damage(self, vlen(self.velocity));
		F(OFS_RETURN) = qbi::vlen(E(G->self)->velocity);
		finalDmg = qc::VR_Thrown_Damage(G->self.ofs (), F(OFS_RETURN));
		// if(GetThrownWeaponDealDamage(self) && other.takedamage)
		t0 = QI(qc::GetThrownWeaponDealDamage(G->self.ofs ()));
		t1 = QI(E(G->other)->takedamage);
		if (QF(t0) && QF(t1))
		{
			// VR_SoundVaried(self, CHAN_AUTO, VR_Hit_Metal(other) ? impactsound(VR_MAT_METAL, VR_Hit_BlowKind(self, self.owner, VR_HIT_BLADE), VR_IMPACT_SOUND) : "fisthit.wav
			t0 = QI(qc::VR_Hit_Metal(G->other.ofs ()) != 0.0f);
			if (t0)
			{
				F(OFS_RETURN) = qc::VR_Hit_BlowKind(G->self.ofs (), QI(E(G->self)->owner.bits ()), 6.0f);
				t0 = QI(QBUILTINF(qb::impactsound, 3.0f, F(OFS_RETURN), 0.0f));
				ternary_77501 = t0;
			}
			else
			{
				ternary_77501 = QSTR(53746, "fisthit.wav");
			}
			qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, ternary_77501, 1.0f, G->TRUE_);
			// VR_Blunt_HitLayer(self, CHAN_AUTO, other);
			qc::VR_Blunt_HitLayer(G->self.ofs (), G->cVR_OffHand, G->other.ofs ());
			// float posDmgType = PositionalDamage(other, self.origin, normalize(self.velocity));
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
			posDmgType = qc::PositionalDamage(G->other.ofs (), E(G->self)->origin, QV(OFS_RETURN));
			// float adjDmg = finalDmg * PositionalDamageFactor(posDmgType);
			adjDmg = finalDmg * qc::PositionalDamageFactor(posDmgType);
			// spawn_touchblood(adjDmg);
			qc::spawn_touchblood(adjDmg);
			// self.netname != "" ? self.netname : self.classname, other.classname, vlen(self.velocity),
			if (QI(QCPP_SNE(E(G->self)->netname, QSTR(53425, ""))))
			{
				ternary_77504 = E(G->self)->netname.id ();
			}
			else
			{
				ternary_77504 = E(G->self)->classname.id ();
			}
			F(OFS_RETURN) = qbi::vlen(E(G->self)->velocity);
			// vlen(self.velocity) / VRMetersToUnits(), VR_Thrown_HitSpeed(self) / VRMetersToUnits(), adjDmg, finalDmg));
			t0 = QI(F(OFS_RETURN));
			t1 = QI(qbi::vlen(E(G->self)->velocity));
			t1 = QI(QF(t1) / qc::VRMetersToUnits());
			t2 = qc::VR_Thrown_HitSpeed(G->self.ofs ());
			t2 = t2 / qc::VRMetersToUnits();
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57231, "throw hit: %s into %s at %.0f u/s (%.1f m/s; hurts from %.1f..."), ternary_77504, E(G->other)->classname.bits (), t0, t1, t2, adjDmg, finalDmg));
			// dprint(sprintf(" hands %g: x%.2f)\n", self.vr_throw_2h ? 2 : 1, VR_Thrown_2hMult(self)));
			if (E(G->self)->vr_throw_2h != 0.0f)
			{
				ternary_77505 = 2.0f;
			}
			else
			{
				ternary_77505 = 1.0f;
			}
			F(OFS_RETURN) = qc::VR_Thrown_2hMult(G->self.ofs ());
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57232, " hands %g: x%.2f)\n"), ternary_77505, F(OFS_RETURN)));
			// entity thrower = VR_Throw_Thrower(self); // (its owner; past vr_throw_self_grace the player who threw it)
			thrower = qc::VR_Throw_Thrower(G->self.ofs ());
			// if(other == thrower)
			if (G->other.ofs () == thrower)
			{
				// self.classname, vlen(self.velocity), time - self.carry_letgo_time, adjDmg));
				F(OFS_RETURN) = qbi::vlen(E(G->self)->velocity);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57233, "throw: %s fell on its thrower at %.0f u/s, %.2f s after the ..."), E(G->self)->classname.bits (), F(OFS_RETURN), G->time - E(G->self)->carry_letgo_time, adjDmg));
			}
			// float pop = VR_Dismember_ThrownArm(other, self, thrower, adjDmg); // VR: a heavy blunt thing at the head pops it if it kills (vr_decap.qc)
			pop = qc::VR_Dismember_ThrownArm(G->other.ofs (), G->self.ofs (), thrower, adjDmg);
			// float wasAlive = other.health > 0 && !other.vr_corpse && !other.vr_corpse_dying;
			t0 = QI(E(G->other)->health > 0.0f);
			if (t0)
			{
				t1 = QI(!E(G->other)->vr_corpse);
			}
			t0 = QI(QF(t0) && QF(t1));
			if (t0)
			{
				t1 = QI(!E(G->other)->vr_corpse_dying);
			}
			wasAlive = QF(t0) && QF(t1);
			// vr_throw_bladein = (vr_throw_bladestuck || VR_Throw_PointFirst(self, other));
			if (!(G->vr_throw_bladestuck != 0.0f))
			{
				F(OFS_RETURN) = qc::VR_Throw_PointFirst(G->self.ofs (), G->other.ofs ());
			}
			G->vr_throw_bladein = G->vr_throw_bladestuck || F(OFS_RETURN);
			// VR_Decap_Damage(other, self, thrower, adjDmg, pop);
			qc::VR_Decap_Damage(G->other.ofs (), G->self.ofs (), thrower, adjDmg, pop);
			// vr_throw_bladein = FALSE;
			G->vr_throw_bladein = G->cVR_OffHand;
			// if(wasAlive && (other.health <= 0 || other.vr_corpse || other.vr_corpse_dying))
			t0 = QI(wasAlive != 0.0f);
			if (t0)
			{
				t0 = QI((E(G->other)->health <= 0.0f) || E(G->other)->vr_corpse);
				t1 = QI(E(G->other)->vr_corpse_dying);
				t0 = QI(QF(t0) || QF(t1));
			}
			if (wasAlive && QF(t0))
			{
				// self.vr_throw_kill = time;
				game::self ().set (&qfields::vr_throw_kill, G->time);
			}
			// VR_HotBlade_ThrownStruck(self, other, thrower, wasAlive, self.origin, normalize(self.velocity));
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
			qc::VR_HotBlade_ThrownStruck(G->self.ofs (), G->other.ofs (), thrower, wasAlive, E(G->self)->origin, QV(OFS_RETURN));
			// self.vr_fling_hit = time; // (not hit again as a flung prop as it bounces off: VR_FLING_REHIT)
			game::self ().set (&qfields::vr_fling_hit, G->time);
			// else
			// if(GetThrownWeaponMetalNoiseOnTouch(self))
		}
		else
		{
			t0 = QI(qc::GetThrownWeaponMetalNoiseOnTouch(G->self.ofs ()) != 0.0f);
			if (t0)
			{
				// VR_SoundVaried(self, CHAN_AUTO, "player/axhit2.wav", 0.65, ATTN_NORM);
				qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(53747, "player/axhit2.wav"), 0.649999976f, G->TRUE_);
			}
			// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 24);
			QBUILTIN(qb::particle2, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand, 24.0f);
			// if(GetThrownWeaponDisappearOnHit(self) == TRUE)
		}
		F(OFS_RETURN) = qc::GetThrownWeaponDisappearOnHit(G->self.ofs ());
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// VR_Saw_PropStop(self);
			qc::VR_Saw_PropStop(G->self.ofs ());
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
		// self.throwhit = QVR_THROWHIT_HIT;
		game::self ().set (&qfields::throwhit, G->TRUE_);
	}
	// if(!self.vr_rigid && !(self.flags & FL_ONGROUND) && vlen(self.velocity) > 2.0)
	t0 = QI(!E(G->self)->vr_rigid);
	if (t0)
	{
		t1 = QI(!(float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(qbi::vlen(E(G->self)->velocity) > 2.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// vector dir = normalize(self.velocity);
		dir = qbi::normalize(E(G->self)->velocity);
		// dir_z = 0;
		dir.z = 0.0f;
		// traceline(self.origin - dir * 2, self.origin + dir * 8, FALSE, self);
		v0 = E(G->self)->origin - (dir * 2.0f);
		QBUILTIN(qb::traceline, v0, E(G->self)->origin + (dir * 8.0f), G->cVR_OffHand, G->self);
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// setorigin(self, trace_endpos - dir * 8);
			QBUILTIN(qb::setorigin, G->self, G->trace_endpos - (dir * 8.0f));
		}
		// dir = normalize(self.velocity);
		dir = qbi::normalize(E(G->self)->velocity);
		// dir_x = 0;
		dir.x = 0.0f;
		// dir_y = 0;
		dir.y = 0.0f;
		// traceline(self.origin - dir * 2, self.origin + dir * 2, FALSE, self);
		v0 = E(G->self)->origin - (dir * 2.0f);
		QBUILTIN(qb::traceline, v0, E(G->self)->origin + (dir * 2.0f), G->cVR_OffHand, G->self);
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// setorigin(self, trace_endpos - dir * 2);
			QBUILTIN(qb::setorigin, G->self, G->trace_endpos - (dir * 2.0f));
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.avelocity = '0 0 0';
			game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// }
	}
}

// vr_wpnholster.qc:292
void wpnthrow_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_touch, 2);
	bool t0;
	// if(VR_AxeStick_IsStuck(self))
	t0 = qc::VR_AxeStick_IsStuck(G->self.ofs ()) != 0.0f;
	if (t0)
	{
		// return; // stuck in something by its blade: bodies walking into it do nothing (vr_axestick.qc)
		return;
	}
	// forcegrabbable_touch();
	qc::forcegrabbable_touch();
	// }
}

// vr_wpnholster.qc:303
void wpnthrow_handtouch_impl (float xHand, int ent, int entPlayer, int xOutEntWeapon, int xOutEntWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_impl, 3);
	float k, spot, ternary_77511, flags, t3, t4, t5;
	int grab, ternary, ternary_77507, ternary_77508, ternary_77509, ternary_77512, ternary_77513, ternary_77514, ternary_77516, ternary_77517;
	glm::vec3 v4;
	// if(ent.vr_wpn_from == entPlayer)
	if (E(ent)->vr_wpn_from.ofs () == entPlayer)
	{
		// float k = floor(random() * 3);
		k = qbi::floor(qbi::random() * 3.0f);
		// string grab = k < 1 ? "vr/phys/grab_metal1.wav" : (k < 2 ? "vr/phys/grab_metal2.wav" : "vr/phys/grab_metal3.wav");
		if (k < 1.0f)
		{
			ternary = QSTR(54225, "vr/phys/grab_metal1.wav");
		}
		else
		{
			if (k < 2.0f)
			{
				ternary_77507 = QSTR(54226, "vr/phys/grab_metal2.wav");
			}
			else
			{
				ternary_77507 = QSTR(54227, "vr/phys/grab_metal3.wav");
			}
			ternary = ternary_77507;
		}
		grab = ternary;
		// if(ent.weapon == WID_AXE)
		if (E(ent)->weapon == 2.0f)
		{
			// grab = k < 1 ? "vr/phys/grab_wood1.wav" : (k < 2 ? "vr/phys/grab_wood2.wav" : "vr/phys/grab_wood3.wav");
			if (k < 1.0f)
			{
				ternary_77508 = QSTR(54231, "vr/phys/grab_wood1.wav");
			}
			else
			{
				if (k < 2.0f)
				{
					ternary_77509 = QSTR(54232, "vr/phys/grab_wood2.wav");
				}
				else
				{
					ternary_77509 = QSTR(54233, "vr/phys/grab_wood3.wav");
				}
				ternary_77508 = ternary_77509;
			}
			grab = ternary_77508;
		}
		// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), grab, 0.9, ATTN_NORM);
		qc::VR_SoundVaried(entPlayer, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), grab, 0.899999976f, G->TRUE_);
		// VRGunHaptic(xHand, 0.12, 75, 0.7);
		qc::VRGunHaptic(xHand, 0.119999997f, 75.0f, 0.699999988f);
		// dprint(sprintf("weapon: %s taken back (%s)\n", ent.classname, grab));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57234, "weapon: %s taken back (%s)\n"), E(ent)->classname.bits (), grab));
		// else
		// VR_SoundVaried(ent, CHAN_AUTO, "weapons/pkup.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried(ent, G->cVR_OffHand, QSTR(53931, "weapons/pkup.wav"), 1.0f, G->TRUE_);
		// VRGunHaptic(xHand, 0.3, 75, 1.0);
		qc::VRGunHaptic(xHand, 0.300000012f, 75.0f, 1.0f);
		// if(VR_AxeStick_IsStuck(ent))
	}
	t3 = qc::VR_AxeStick_IsStuck(ent) != 0.0f;
	if (QI(t3))
	{
		// VR_AxeStick_PulledOut(ent); // out of what it was stuck in (vr_axestick.qc)
		qc::VR_AxeStick_PulledOut(ent);
	}
	// float spot = (forcegrabCatching || ent.vr_grab_by_handle) ? 0 : weapongrabspot(entPlayer, xHand, ent);
	if (G->forcegrabCatching || E(ent)->vr_grab_by_handle)
	{
		ternary_77511 = 0.0f;
	}
	else
	{
		ternary_77511 = QBUILTINF(qb::weapongrabspot, entPlayer, xHand, ent);
	}
	spot = ternary_77511;
	// if(cvar_hget(cvarh_developer))
	t3 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t3))
	{
		// xHand == cVR_MainHand ? "main" : "off", vlen(VRGetEntHandPos(entPlayer, xHand) - ent.origin),
		if (xHand == G->TRUE_)
		{
			ternary_77512 = QSTR(53500, "main");
		}
		else
		{
			ternary_77512 = QSTR(53501, "off");
		}
		v4 = (E(entPlayer)->handpos * float(xHand != G->cVR_OffHand)) + (E(entPlayer)->offhandpos * float(xHand == G->cVR_OffHand));
		F(OFS_RETURN) = qbi::vlen(v4 - E(ent)->origin);
		// spot == 5 ? ", anywhere on it" : spot ? sprintf(", by its hotspot %g", spot - 1) : ""));
		t4 = F(OFS_RETURN);
		if (spot == 5.0f)
		{
			ternary_77513 = QSTR(57236, ", anywhere on it");
		}
		else
		{
			if (spot != 0.0f)
			{
				t5 = QBUILTINF(qb::sprintf, QSTR(57237, ", by its hotspot %g"), spot - 1.0f);
				ternary_77514 = QI(t5);
			}
			else
			{
				ternary_77514 = QSTR(53425, "");
			}
			ternary_77513 = ternary_77514;
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57235, "weapon: %s taken into the %s hand, %g units from its handle%..."), E(ent)->netname.bits (), ternary_77512, t4, ternary_77513));
	}
	// VR_Saw_PropTaken(ent); // a chainsaw still running: its fuel as burnt, its sound the hand's from now on
	qc::VR_Saw_PropTaken(ent);
	// float flags = ent.weaponflags - (ent.weaponflags & QVR_WPNFLAG_FOREGRIP_CARRIED);
	flags = E(ent)->weaponflags - (float)((int)E(ent)->weaponflags & (int)G->VR_ATT_DAGGER_);
	// if(spot)
	if (spot != 0.0f)
	{
		// flags = flags | QVR_WPNFLAG_FOREGRIP_CARRIED;
		flags = (float)((int)flags | (int)G->VR_ATT_DAGGER_);
	}
	// flags = VR_RevGrip_OnTake(ent, entPlayer, xHand, flags, forcegrabCatching);
	flags = qc::VR_RevGrip_OnTake(ent, entPlayer, xHand, flags, G->forcegrabCatching);
	// *xOutEntWeapon = ent.weapon;
	QCPP_STOREP(xOutEntWeapon, QI(E(ent)->weapon));
	// *xOutEntWeaponFlags = flags;
	QCPP_STOREP(xOutEntWeaponFlags, QI(flags));
	// VRSetEntWeaponInst(entPlayer, xHand, WeaponInst_Owned(entPlayer, ent.weapon, ent.weaponinst ? ent.weaponinst : WeaponInst_New(0))); // (its magazine, its id; a 
	if (E(ent)->weaponinst)
	{
		ternary_77516 = E(ent)->weaponinst.ofs ();
	}
	else
	{
		ternary_77516 = qc::WeaponInst_New(0.0f);
	}
	I(OFS_RETURN) = qc::WeaponInst_Owned(entPlayer, E(ent)->weapon, ternary_77516);
	qc::VRSetEntWeaponInst(entPlayer, xHand, QI(F(OFS_RETURN)));
	// if(cvar_hget(cvarh_developer))
	t5 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t5))
	{
		// dprint(sprintf("weapon: %s hand takes %s\n", xHand == cVR_MainHand ? "main" : "off", VRWeaponInstDesc(entPlayer, xHand)));
		if (xHand == G->TRUE_)
		{
			ternary_77517 = QSTR(53500, "main");
		}
		else
		{
			ternary_77517 = QSTR(53501, "off");
		}
		I(OFS_RETURN) = qc::VRWeaponInstDesc(entPlayer, xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57238, "weapon: %s hand takes %s\n"), ternary_77517, F(OFS_RETURN)));
	}
	// VR_FlailHead_Taken(ent, entPlayer, xHand); // AD support: a flail's head lying about becomes the hand's (vr_ad_melee.qc)
	qc::VR_FlailHead_Taken(ent, entPlayer, xHand);
	// MG3_Bloody_PropTaken(ent, entPlayer); // the toolgun's bloody shotguns: what their pickup gives (vr_mg3_weapons.qc)
	qc::MG3_Bloody_PropTaken(ent, entPlayer);
	// remove(ent);
	QBUILTIN(qb::remove, ent);
	// self = entPlayer;
	G->self = Ent (entPlayer);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// }
}

// vr_wpnholster.qc:372
float wpnthrow_midair_catch (int ent, int entPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_midair_catch, 2);
	float t1 = F(81448); // (read before written on a path: the VM's slot)
	float window, grabbed, released, t0, t8, t9;
	// float window = cvar_hget(cvarh_vr_weapon_catch_window);
	window = qbi::cvar_hget(G->cvarh_vr_weapon_catch_window);
	// if(window <= 0 || (ent.flags & FL_ONGROUND) || ent.fg_state == 1 || vlen(ent.velocity) < 30)
	t0 = window <= 0.0f;
	if (!QI(t0))
	{
		t1 = (float)((int)E(ent)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(ent)->fg_state == 1.0f;
	}
	if ((t0 || t1) || qbi::vlen(E(ent)->velocity) < 30.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(entPlayer, xHand))
	if (!QI(((!(!(float)((int)E(entPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(entPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return FALSE;
		return 0.0f;
	}
	// float grabbed = VR_HandGrabUtil_Impl_GetLastGrabTime(entPlayer, xHand);
	grabbed = (E(entPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(entPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// float released = VR_HandGrabUtil_Impl_GetLastReleaseTime(entPlayer, xHand);
	t9 = E(entPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand);
	released = (E(entPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) + t9;
	// if(grabbed <= released || time >= grabbed + window)
	t8 = grabbed <= released;
	if (!QI(t8))
	{
		t9 = G->time >= (grabbed + window);
	}
	if (t8 || t9)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(released + 0.125 > grabbed)
	if ((released + 0.125f) > grabbed)
	{
		// return ent.velocity_z < 0 && time >= released + 0.05;
		t8 = E(ent)->velocity.z < 0.0f;
		if (QI(t8))
		{
			t9 = G->time >= (released + 0.0500000007f);
		}
		return t8 && t9;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_wpnholster.qc:396
float wpnthrow_handtouch_ent_hand (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_ent_hand, 3);
	float pStartedGrabbing, performWeaponSwitch, t0, t4, t12;
	int entPlayer, pWeaponPtr, pWeaponFlagsPtr, ternary;
	// entity entPlayer = ent.handtouch_ent;
	entPlayer = E(ent)->handtouch_ent.ofs ();
	// if(VR_Run_RefusesEnt(ent))
	t0 = qc::VR_Run_RefusesEnt(ent) != 0.0f;
	if (QI(t0))
	{
		// return FALSE; // Melee Only: a gun is never taken in hand (a grab, a catch, a grunt's yank: it falls), vr_run_meleeonly.qc
		return 0.0f;
	}
	// if(!VR_Hand_Free(entPlayer, xHand, VR_HANDFREE_LOCKED)) // (a busy hand catches no weapon)
	t0 = qc::VR_Hand_Free(entPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float pStartedGrabbing = VR_HandGrabUtil_StartedHandGrabbing(entPlayer, xHand);
	pStartedGrabbing = qc::VR_HandGrabUtil_StartedHandGrabbing(entPlayer, xHand);
	// float* pWeaponPtr = VRGetEntWeaponPtr(entPlayer, xHand);
	pWeaponPtr = QI(QF(qc::VRGetEntWeaponPtr(entPlayer, xHand)));
	// float* pWeaponFlagsPtr = VRGetEntWeaponFlagsPtr(entPlayer, xHand);
	pWeaponFlagsPtr = QI(QF(qc::VRGetEntWeaponFlagsPtr(entPlayer, xHand)));
	// float performWeaponSwitch = FALSE;
	performWeaponSwitch = 0.0f;
	// if(VRGetHandtouchHand(ent) == xHand && (pStartedGrabbing || forcegrabCatching || wpnthrow_midair_catch(ent, entPlayer, xHand)))
	if (qc::VRGetHandtouchHand(ent) == xHand && ((pStartedGrabbing || G->forcegrabCatching) || qc::wpnthrow_midair_catch(ent, entPlayer, xHand)))
	{
		// performWeaponSwitch = TRUE;
		performWeaponSwitch = G->TRUE_;
		// else if(VRGetHandtouchHand(ent) == xHand && cvar_hget(cvarh_vr_debug_carry) >= 2)
	}
	else
	{
		if (qc::VRGetHandtouchHand(ent) == xHand && qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f)
		{
			// xHand == cVR_MainHand ? "main" : "off", time, VR_HandGrabUtil_IsHandGrabbing(entPlayer, xHand),
			if (xHand == G->TRUE_)
			{
				ternary = QSTR(53500, "main");
			}
			else
			{
				ternary = QSTR(53501, "off");
			}
			t12 = ((!(!(float)((int)E(entPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(entPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
			// time - VR_HandGrabUtil_Impl_GetLastGrabTime(entPlayer, xHand),
			t4 = G->time - ((E(entPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(entPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand)));
			// time - VR_HandGrabUtil_Impl_GetLastReleaseTime(entPlayer, xHand)));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57239, "weapon: %s not taken by the %s hand at %.3f: grip %g, presse..."), E(ent)->netname.bits (), ternary, G->time, t12, t4, G->time - ((E(entPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) + (E(entPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand)))));
		}
		// if(performWeaponSwitch)
	}
	if (performWeaponSwitch != 0.0f)
	{
		// if(!forcegrabCatching && VR_Embed_Grip(ent, entPlayer, xHand))
		if (!G->forcegrabCatching && qc::VR_Embed_Grip(ent, entPlayer, xHand))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// pWeaponPtr, pWeaponFlagsPtr);
		qc::wpnthrow_handtouch_impl(xHand, ent, entPlayer, pWeaponPtr, pWeaponFlagsPtr);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_wpnholster.qc:444
void wpnthrow_handtouch_ent (int entWpn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch_ent, 3);
	bool t0;
	// if(wpnthrow_handtouch_ent_hand(entWpn, cVR_OffHand)) { return; }
	t0 = qc::wpnthrow_handtouch_ent_hand(entWpn, G->cVR_OffHand) != 0.0f;
	if (t0)
	{
		return;
	}
	// if(wpnthrow_handtouch_ent_hand(entWpn, cVR_MainHand)) { return; }
	t0 = qc::wpnthrow_handtouch_ent_hand(entWpn, G->TRUE_) != 0.0f;
	if (t0)
	{
		return;
	}
	// }
}

// vr_wpnholster.qc:450
void wpnthrow_handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wpnthrow_handtouch, 2);
	float t0;
	// if(cvar_hget(cvarh_vr_debug_axestick) >= 2 && VR_AxeStick_IsStuck(self))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) >= 2.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AxeStick_IsStuck(G->self.ofs ());
	}
	if (t0 && F(OFS_RETURN))
	{
		// dprint(sprintf("axestick: a hand (%g) on the stuck %s, grabbing %g\n", VRGetHandtouchHand(self), self.netname,
		F(OFS_RETURN) = qc::VRGetHandtouchHand(G->self.ofs ());
		// VR_HandGrabUtil_StartedHandGrabbing(self.handtouch_ent, VRGetHandtouchHand(self))));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetHandtouchHand(G->self.ofs ());
		F(OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing(QI(E(G->self)->handtouch_ent.bits ()), F(OFS_RETURN));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57240, "axestick: a hand (%g) on the stuck %s, grabbing %g\n"), t0, E(G->self)->netname.bits (), F(OFS_RETURN)));
	}
	// wpnthrow_handtouch_ent(self);
	qc::wpnthrow_handtouch_ent(G->self.ofs ());
	// }
}

// vr_wpnholster.qc:467
int VRGetHolsterName (float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGetHolsterName, 2);
	// if(xHolster == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return "Left shoulder"; }
	if (xHolster == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QSTR(57241, "Left shoulder");
	}
	// if(xHolster == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return "Right shoulder"; }
	if (xHolster == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QSTR(57242, "Right shoulder");
	}
	// if(xHolster == QVR_HS_LEFT_HIP_HOLSTER)       { return "Left thigh"; }
	if (xHolster == G->AID_LAVA_NAILS_)
	{
		return QSTR(57243, "Left thigh");
	}
	// if(xHolster == QVR_HS_RIGHT_HIP_HOLSTER)      { return "Right thigh"; }
	if (xHolster == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QSTR(57244, "Right thigh");
	}
	// if(xHolster == QVR_HS_LEFT_UPPER_HOLSTER)     { return "Left waist"; }
	if (xHolster == G->FL_CLIENT_)
	{
		return QSTR(57245, "Left waist");
	}
	// if(xHolster == QVR_HS_RIGHT_UPPER_HOLSTER)    { return "Right waist"; }
	if (xHolster == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QSTR(57246, "Right waist");
	}
	// bprint("`VRGetHolsterName`: invalid holster ID: ");
	QBUILTIN(qb::bprint, QSTR(57247, "`VRGetHolsterName`: invalid holster ID: "));
	// bprint(ftos(xHolster));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, xHolster));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// return 0;
	return I(616);
}

// vr_wpnholster.qc:483
float VRIsHolsterHovered (int xEntPlayer, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHolsterHovered, 4);
	float t1;
	// return xEntPlayer.holsterhover[VRHolsterToIndex(xHolster)];
	t1 = QCPP_LOADF(xEntPlayer, (qc::ArrayGet_holsterhover((xHolster - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - float(xHolster > G->AID_PLASMA_)), I(OFS_RETURN)));
	return t1;
}

// vr_wpnholster.qc:488
void VRSetHolsterHovered (int xEntPlayer, float xHolster, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSetHolsterHovered, 4);
	// xEntPlayer.holsterhover[VRHolsterToIndex(xHolster)] = xValue;
	qc::ArrayGet_holsterhover((xHolster - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - float(xHolster > G->AID_PLASMA_));
	QSETF(xEntPlayer, I(OFS_RETURN), 206669, xValue);
	// }
}

// vr_wpnholster.qc:493
float VRIsHolsterPrevHovered (int xEntPlayer, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRIsHolsterPrevHovered, 4);
	float t1;
	// return xEntPlayer.holsterprevhover[VRHolsterToIndex(xHolster)];
	t1 = QCPP_LOADF(xEntPlayer, (qc::ArrayGet_holsterprevhover((xHolster - G->QVR_HS_LEFT_SHOULDER_HOLSTER_) - float(xHolster > G->AID_PLASMA_)), I(OFS_RETURN)));
	return t1;
}

// vr_wpnholster.qc:500
void UpdateHolsterHover (int xEntPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateHolsterHover, 31);
	// xEntPlayer.holsterprevhover[0] = xEntPlayer.holsterhover[0];
	QSETF(xEntPlayer, fld::holsterprevhover, 206679, E(xEntPlayer)->holsterhover_0_);
	// xEntPlayer.holsterprevhover[1] = xEntPlayer.holsterhover[1];
	QSETF(xEntPlayer, I(g::holsterprevhover + 1), 206682, QCPP_LOADF(xEntPlayer, I(g::holsterhover + 1)));
	// xEntPlayer.holsterprevhover[2] = xEntPlayer.holsterhover[2];
	QSETF(xEntPlayer, I(g::holsterprevhover + 2), 206685, QCPP_LOADF(xEntPlayer, I(g::holsterhover + 2)));
	// xEntPlayer.holsterprevhover[3] = xEntPlayer.holsterhover[3];
	QSETF(xEntPlayer, I(g::holsterprevhover + 3), 206688, QCPP_LOADF(xEntPlayer, I(g::holsterhover + 3)));
	// xEntPlayer.holsterprevhover[4] = xEntPlayer.holsterhover[4];
	QSETF(xEntPlayer, I(g::holsterprevhover + 4), 206691, QCPP_LOADF(xEntPlayer, I(g::holsterhover + 4)));
	// xEntPlayer.holsterprevhover[5] = xEntPlayer.holsterhover[5];
	QSETF(xEntPlayer, I(g::holsterprevhover + 5), 206694, QCPP_LOADF(xEntPlayer, I(g::holsterhover + 5)));
	// xEntPlayer.holsterhover[0] = FALSE;
	QSETF(xEntPlayer, fld::holsterhover, 206696, 0.0f);
	// xEntPlayer.holsterhover[1] = FALSE;
	QSETF(xEntPlayer, I(g::holsterhover + 1), 206698, 0.0f);
	// xEntPlayer.holsterhover[2] = FALSE;
	QSETF(xEntPlayer, I(g::holsterhover + 2), 206700, 0.0f);
	// xEntPlayer.holsterhover[3] = FALSE;
	QSETF(xEntPlayer, I(g::holsterhover + 3), 206702, 0.0f);
	// xEntPlayer.holsterhover[4] = FALSE;
	QSETF(xEntPlayer, I(g::holsterhover + 4), 206704, 0.0f);
	// xEntPlayer.holsterhover[5] = FALSE;
	QSETF(xEntPlayer, I(g::holsterhover + 5), 206706, 0.0f);
	// }
}

// vr_wpnholster.qc:516
void VRHolsterHaptic (int xEntPlayer, float xHand, float xHolster)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHaptic, 2);
	float holsterHapticsMode, t, t0;
	// if(!xEntPlayer.ishuman)
	if (!QI(E(xEntPlayer)->ishuman))
	{
		// return;
		return;
	}
	// holsterHapticsMode = clientpref(xEntPlayer, cvarh_vr_holster_haptics);
	holsterHapticsMode = QBUILTINF(qb::clientpref, xEntPlayer, G->cvarh_vr_holster_haptics);
	// if(holsterHapticsMode == 1 /* continuous ./)
	if (holsterHapticsMode == 1.0f)
	{
		// VRGunHaptic(xHand, 0.1, 75, 0.02);
		qc::VRGunHaptic(xHand, 0.100000001f, 75.0f, 0.0199999996f);
		// }
		return;
	}
	// else if(!VRIsHolsterPrevHovered(xEntPlayer, xHolster) &&
	t0 = !qc::VRIsHolsterPrevHovered(xEntPlayer, xHolster);
	if (QI(t0))
	{
		// VRIsHolsterHovered(xEntPlayer, xHolster) &&
		F(OFS_RETURN) = qc::VRIsHolsterHovered(xEntPlayer, xHolster);
	}
	// holsterHapticsMode == 2 /* once ./)
	if ((t0 && F(OFS_RETURN)) && (holsterHapticsMode == 2.0f))
	{
		// float t = max(0.05, cvar_hget(cvarh_vr_holster_haptic_time));
		t = qbi::max_(0.0500000007f, qbi::cvar_hget(G->cvarh_vr_holster_haptic_time));
		// VR_Haptic_HolsterHover(xHand);
		qc::VR_Haptic_HolsterHover(xHand);
		// dprint("holster haptic: hand "); dprint(ftos(xHand)); dprint(", holster "); dprint(ftos(xHolster));
		QBUILTIN(qb::dprint, QSTR(57249, "holster haptic: hand "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, xHand));
		QBUILTIN(qb::dprint, QSTR(57250, ", holster "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, xHolster));
		// dprint(", "); dprint(ftos(rint(t * 1000))); dprint(" ms\n");
		QBUILTIN(qb::dprint, QSTR(54021, ", "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(t * 1000.0f)));
		QBUILTIN(qb::dprint, QSTR(57251, " ms\n"));
	}
	// }
}

// vr_wpnholster.qc:545
void VRHolsterHapticBuzz (int xEntPlayer, float xHand, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHapticBuzz, 2);
	// if(!xEntPlayer.ishuman)
	if (!QI(E(xEntPlayer)->ishuman))
	{
		// return;
		return;
	}
	// VRGunHaptic(xHand, 0.1, 75, 0.5);
	qc::VRGunHaptic(xHand, 0.100000001f, 75.0f, 0.5f);
	// }
}

// vr_wpnholster.qc:555
void SetThrownWeaponMetalNoiseOnTouch (int ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponMetalNoiseOnTouch, 3);
	// ent.fixangle = xValue;
	Ent (ent).set (&qfields::fixangle, xValue);
	// }
}

// vr_wpnholster.qc:560
float GetThrownWeaponMetalNoiseOnTouch (int ent)
{
	const FnFrame frame (fnum::GetThrownWeaponMetalNoiseOnTouch, 2);
	// return ent.fixangle;
	return E(ent)->fixangle;
}

// vr_wpnholster.qc:565
void SetThrownWeaponDisappearOnHit (int ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponDisappearOnHit, 3);
	// ent.lip = xValue;
	Ent (ent).set (&qfields::lip, xValue);
	// }
}

// vr_wpnholster.qc:570
float GetThrownWeaponDisappearOnHit (int ent)
{
	const FnFrame frame (fnum::GetThrownWeaponDisappearOnHit, 2);
	// return ent.lip;
	return E(ent)->lip;
}

// vr_wpnholster.qc:575
void SetThrownWeaponDealDamage (int ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponDealDamage, 3);
	// ent.health = xValue;
	Ent (ent).set (&qfields::health, xValue);
	// }
}

// vr_wpnholster.qc:580
float GetThrownWeaponDealDamage (int ent)
{
	const FnFrame frame (fnum::GetThrownWeaponDealDamage, 2);
	// return ent.health;
	return E(ent)->health;
}

// vr_wpnholster.qc:585
void SetThrownWeaponBaseDamage (int ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponBaseDamage, 3);
	// ent.frags = xValue;
	Ent (ent).set (&qfields::frags, xValue);
	// }
}

// vr_wpnholster.qc:590
float GetThrownWeaponBaseDamage (int ent)
{
	const FnFrame frame (fnum::GetThrownWeaponBaseDamage, 2);
	// return ent.frags;
	return E(ent)->frags;
}

// vr_wpnholster.qc:596
void SetThrownWeaponTimeout (int ent, float xValue)
{
	const FnFrame frame (fnum::SetThrownWeaponTimeout, 3);
	// ent.thrownweapon_timeout = xValue;
	Ent (ent).set (&qfields::thrownweapon_timeout, xValue);
	// }
}

// vr_wpnholster.qc:601
float GetThrownWeaponTimeout (int ent)
{
	const FnFrame frame (fnum::GetThrownWeaponTimeout, 2);
	// return ent.thrownweapon_timeout;
	return E(ent)->thrownweapon_timeout;
}

// vr_wpnholster.qc:606
void MakeGrabbable (int newmis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MakeGrabbable, 15);
	// newmis.movetype = MOVETYPE_TOSS;
	Ent (newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// newmis.throwhit = QVR_THROWHIT_NEVER_HIT;
	Ent (newmis).set (&qfields::throwhit, 0.0f);
	// newmis.throwstabilizedim = -1;
	Ent (newmis).set (&qfields::throwstabilizedim, -1.0f);
	// newmis.flags |= FL_EASYHANDTOUCH;
	Ent (newmis).set (&qfields::flags, (float)((int)E(newmis)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// SetThrownWeaponMetalNoiseOnTouch(newmis, FALSE);
	qc::SetThrownWeaponMetalNoiseOnTouch(newmis, G->cVR_OffHand);
	// }
}

// vr_wpnholster.qc:627
void MakeThrown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MakeThrown, 6);
	float xWeapon = F(OFS_PARM2);
	float xWeaponFlags = F(OFS_PARM3);
	float xDisappearOnHit, xDealDamage, xBaseDamage, ternary, t0;
	int newmis = I(OFS_PARM0);
	int thrower = I(OFS_PARM1);
	int xInst = I(OFS_PARM4);
	int ternary_77520, t1;
	glm::vec3 xOrigin = QV(OFS_PARM5);
	glm::vec3 xRotation = QV(OFS_PARM6);
	glm::vec3 xThrowVel = QV(OFS_PARM7);
	glm::vec3 xAVel, v0, v1;
	// float xBaseDamage)
	xAVel = QV(54559);
	xDisappearOnHit = F(54562);
	xDealDamage = F(54605);
	xBaseDamage = F(54608);
	// MakeGrabbable(newmis);
	qc::MakeGrabbable(newmis);
	// newmis.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (newmis).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// SetThrownWeaponDisappearOnHit(newmis, xDisappearOnHit);
	qc::SetThrownWeaponDisappearOnHit(newmis, xDisappearOnHit);
	// SetThrownWeaponDealDamage(newmis, xDealDamage);
	qc::SetThrownWeaponDealDamage(newmis, xDealDamage);
	// SetThrownWeaponBaseDamage(newmis, xBaseDamage * (xWeapon == WID_SWORD ? VR_SwordKind_DamageMult(xWeaponFlags) : 1));
	if (xWeapon == 13.0f)
	{
		t1 = QI(qc::VR_SwordKind_DamageMult(xWeaponFlags));
		ternary = QF(t1);
	}
	else
	{
		ternary = 1.0f;
	}
	qc::SetThrownWeaponBaseDamage(newmis, xBaseDamage * ternary);
	// SetThrownWeaponMetalNoiseOnTouch(newmis, TRUE);
	qc::SetThrownWeaponMetalNoiseOnTouch(newmis, G->TRUE_);
	// newmis.owner = thrower;
	Ent (newmis).set (&qfields::owner, Ent (thrower));
	// newmis.vr_throw_self = 0;
	Ent (newmis).set (&qfields::vr_throw_self, 0.0f);
	// VR_DamageCredit_SetWeapon(newmis, xWeapon); // (its blow the weapon's: vr_dmgcredit.qc)
	qc::VR_DamageCredit_SetWeapon(newmis, xWeapon);
	// newmis.throwstabilize = 8;
	Ent (newmis).set (&qfields::throwstabilize, 8.0f);
	// newmis.throwstabilizedim = WeaponIdToThrowStabilizeDim(xWeapon);
	F(OFS_RETURN) = qc::WeaponIdToThrowStabilizeDim(xWeapon);
	Ent (newmis).set (&qfields::throwstabilizedim, F(OFS_RETURN));
	// newmis.angles = xRotation;
	Ent (newmis).set (&qfields::angles, xRotation);
	// newmis.angles_x = newmis.angles_x * -1;
	QSETF(newmis, fld::angles, 206863, E(newmis)->angles.x * -1.0f);
	// newmis.touch = wpnthrow_touch;
	Ent (newmis).set (&qfields::touch, G->wpnthrow_touch);
	// newmis.handtouch = wpnthrow_handtouch;
	Ent (newmis).set (&qfields::handtouch, G->wpnthrow_handtouch);
	// newmis.classname = "thrown_weapon";
	Ent (newmis).set (&qfields::classname, game::Str (QSTR(53762, "thrown_weapon")));
	// newmis.netname = WeaponNameOf(xWeapon, xWeaponFlags);
	I(OFS_RETURN) = qc::WeaponNameOf(xWeapon, xWeaponFlags);
	Ent (newmis).set (&qfields::netname, game::Str (I(OFS_RETURN)));
	// newmis.avelocity = xAVel;
	Ent (newmis).set (&qfields::avelocity, xAVel);
	// newmis.waterlevel = 0;
	Ent (newmis).set (&qfields::waterlevel, 0.0f);
	// newmis.ammocounter = 0; // water frame counter
	Ent (newmis).set (&qfields::ammocounter, 0.0f);
	// newmis.think = wpnthrow_think;
	Ent (newmis).set (&qfields::think, G->wpnthrow_think);
	// newmis.nextthink = time + 0.02;
	Ent (newmis).set (&qfields::nextthink, G->time + 0.0199999996f);
	// SetThrownWeaponTimeout(newmis, time + VR_WPN_DM_LIFETIME); // removal time (timeout) in deathmatch
	qc::SetThrownWeaponTimeout(newmis, G->time + G->VR_MELEE_JUMP_);
	// newmis.weapon = xWeapon;
	Ent (newmis).set (&qfields::weapon, xWeapon);
	// newmis.weaponflags = xWeaponFlags;
	Ent (newmis).set (&qfields::weaponflags, xWeaponFlags);
	// newmis.weaponinst = xInst ? xInst : WeaponInst_New(0); // its record: its magazine, its id
	if (xInst)
	{
		ternary_77520 = xInst;
	}
	else
	{
		ternary_77520 = qc::WeaponInst_New(0.0f);
	}
	Ent (newmis).set (&qfields::weaponinst, Ent (ternary_77520));
	// float tmp = WeaponIdToThrowBounds(xWeapon);
	t0 = qc::WeaponIdToThrowBounds(xWeapon);
	// tmp_bounds_x = tmp;
	v0.x = t0;
	// tmp_bounds_y = tmp;
	v0.y = t0;
	// tmp_bounds_z = tmp;
	v0.z = t0;
	// setmodel(newmis, AD_WeaponModel(xWeapon, xWeaponFlags, newmis.weaponinst)); // (AD support: an upgraded one's own)
	I(OFS_RETURN) = qc::AD_WeaponModel(xWeapon, xWeaponFlags, QI(E(newmis)->weaponinst.bits ()));
	QBUILTIN(qb::setmodel, newmis, F(OFS_RETURN));
	// setsize(newmis, -tmp_bounds, tmp_bounds);
	QBUILTIN(qb::setsize, newmis, glm::vec3(0.0f, 0.0f, 0.0f) - v0, v0);
	// setorigin(newmis, xOrigin);
	QBUILTIN(qb::setorigin, newmis, xOrigin);
	// newmis.velocity = xThrowVel + thrower.velocity * VR_Throw_Inherit(thrower); // (a player's: vr_throw_inherit of it)
	v1 = E(thrower)->velocity;
	v1 = v1 * qc::VR_Throw_Inherit(thrower);
	Ent (newmis).set (&qfields::velocity, xThrowVel + v1);
	// if(vlen(xThrowVel) >= VR_THROW_MISSILE_SPEED * VR_Thrown_Lenient(newmis))
	t1 = QI(qbi::vlen(xThrowVel));
	F(OFS_RETURN) = qc::VR_Thrown_Lenient(newmis);
	if (QF(t1) >= (G->VR_THROW_MISSILE_SPEED_ * F(OFS_RETURN)))
	{
		// VR_Throw_SelfStart(newmis, thrower); // (a player's throw spares him only for vr_throw_self_grace)
		qc::VR_Throw_SelfStart(newmis, thrower);
		// else if(thrower.flags & FL_CLIENT)
	}
	else if ((float)((int)E(thrower)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vlen(xThrowVel), VR_THROW_MISSILE_SPEED * VR_Thrown_Lenient(newmis), thrower.netname));
		t1 = QI(qbi::vlen(xThrowVel));
		F(OFS_RETURN) = qc::VR_Thrown_Lenient(newmis);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57252, "thrown: %s let go of gently (%.0f u/s, under %.0f): never hu..."), E(newmis)->netname.bits (), t1, G->VR_THROW_MISSILE_SPEED_ * F(OFS_RETURN), E(thrower)->netname.bits ()));
	}
	// newmis.vr_rigid = 1;
	Ent (newmis).set (&qfields::vr_rigid, 1.0f);
	// newmis.vr_spin = VRThrowSpinCapped(xAVel * 0.0175);
	QSETV(OFS_RETURN, qc::VRThrowSpinCapped(xAVel * 0.0175000001f));
	Ent (newmis).set (&qfields::vr_spin, QV(OFS_RETURN));
	// newmis.avelocity = '0 0 0';
	Ent (newmis).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// }
	QCPP_DONE(); return;
}

// vr_wpnholster.qc:706
glm::vec3 LegacyThrowVelocity (float xWeapon, glm::vec3 xThrowVel)
{
	const FnFrame frame (fnum::LegacyThrowVelocity, 3);
	glm::vec3 v0;
	// return xThrowVel * 120 * WeaponIdToThrowMult(xWeapon);
	v0 = xThrowVel * 120.0f;
	v0 = v0 * qc::WeaponIdToThrowMult(xWeapon);
	return v0;
}

// vr_wpnholster.qc:711
glm::vec3 LegacyThrowSpin (glm::vec3 xThrowVel, glm::vec3 xAVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LegacyThrowSpin, 2);
	glm::vec3 v0;
	// makevectors(xThrowVel);
	QBUILTIN(qb::makevectors, xThrowVel);
	// return xAVel_x * v_forward * 30
	// + xAVel_y * v_right * -30
	v0 = ((xAVel.x * G->v_forward) * 30.0f) + ((xAVel.y * G->v_right) * -30.0f);
	// + xAVel_z * v_up * -30;
	return v0 + ((xAVel.z * G->v_up) * -30.0f);
}

// vr_wpnholster.qc:719
float VRMetersToUnits ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMetersToUnits, 2);
	float t0;
	// return cvar_hget(cvarh_vr_world_scale) / (1.5 * 0.0254);
	t0 = qbi::cvar_hget(G->cvarh_vr_world_scale) / 0.0381000005f;
	return t0;
}

// vr_wpnholster.qc:726
float VR_Throw_Gravity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Gravity, 2);
	float t0;
	// if(cvar_hget(cvarh_vr_throw_gravity) > 0)
	t0 = qbi::cvar_hget(G->cvarh_vr_throw_gravity) > 0.0f;
	if (QI(t0))
	{
		// return cvar_hget(cvarh_vr_throw_gravity) * VRMetersToUnits();
		t0 = qbi::cvar_hget(G->cvarh_vr_throw_gravity);
		t0 = t0 * qc::VRMetersToUnits();
		return t0;
	}
	// return cvar_hget(cvarh_sv_gravity);
	return qbi::cvar_hget(G->cvarh_sv_gravity);
}

// vr_wpnholster.qc:736
float VR_Throw_GravityScale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_GravityScale, 2);
	float t0;
	// if(cvar_hget(cvarh_sv_gravity) > 0)
	t0 = qbi::cvar_hget(G->cvarh_sv_gravity) > 0.0f;
	if (QI(t0))
	{
		// return VR_Throw_Gravity() / cvar_hget(cvarh_sv_gravity);
		F(OFS_RETURN) = qc::VR_Throw_Gravity();
		t0 = F(OFS_RETURN);
		t0 = t0 / qbi::cvar_hget(G->cvarh_sv_gravity);
		return t0;
	}
	// return 0;
	return 0.0f;
}

// vr_wpnholster.qc:746
float VR_Throw_DmgSpeed ()
{
	const FnFrame frame (fnum::VR_Throw_DmgSpeed, 1);
	float t0;
	// return 700 * VRMetersToUnits() / 120;
	t0 = 700.0f * qc::VRMetersToUnits();
	return t0 / 120.0f;
}

// vr_wpnholster.qc:757
void CreateThrownWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateThrownWeapon, 5);
	float xWeapon = F(OFS_PARM1);
	float xWeaponFlags = F(OFS_PARM2);
	float xDisappearOnHit, xDealDamage, xBaseDamage, t0;
	int thrower = I(OFS_PARM0);
	int xInst = I(OFS_PARM3);
	int newmis;
	glm::vec3 xOrigin = QV(OFS_PARM4);
	glm::vec3 xRotation = QV(OFS_PARM5);
	glm::vec3 xThrowVel = QV(OFS_PARM6);
	glm::vec3 xAVel = QV(OFS_PARM7);
	// float xBaseDamage) CreateThrownWeapon =
	xDisappearOnHit = F(54559);
	xDealDamage = F(54562);
	xBaseDamage = F(54605);
	// if(!VR_Pack_WeaponAvailable(xWeapon)) { return world; }
	t0 = qc::VR_Pack_WeaponAvailable(xWeapon);
	if (!QI(t0))
	{
		I(OFS_RETURN) = G->world.ofs (); return;
	}
	// xWeaponFlags = VR_Pack_WeaponFlags(xWeapon, xWeaponFlags);
	xWeaponFlags = qc::VR_Pack_WeaponFlags(xWeapon, xWeaponFlags);
	// entity newmis = spawn();
	newmis = QBUILTINI(qb::spawn);
	// xBaseDamage);
	QSETV(54559, xAVel);
	F(54562) = xDisappearOnHit;
	F(54605) = xDealDamage;
	F(54608) = xBaseDamage;
	QCALL(qc::MakeThrown, newmis, thrower, xWeapon, xWeaponFlags, xInst, xOrigin, xRotation, xThrowVel);
	// if((thrower.flags & FL_MONSTER) || thrower.vr_was_monster) // (a gibbed one's head: TryEnemyDrop after ThrowHead)
	t0 = (float)((int)E(thrower)->flags & (int)G->FL_MONSTER_);
	if (t0 || E(thrower)->vr_was_monster)
	{
		// newmis.vr_monster_drop = time; // dropped by a monster: it can't hurt players just yet (vr_prop_drop_grace)
		Ent (newmis).set (&qfields::vr_monster_drop, G->time);
		// newmis.weaponinst.vr_enemy_drop = 1; // (its record: still a monster's drop in a hand, a holster, dropped again)
		Ent (E(newmis)->weaponinst).set (&qfields::vr_enemy_drop, 1.0f);
	}
	// newmis.vr_drop_born = time;
	Ent (newmis).set (&qfields::vr_drop_born, G->time);
	// newmis.vr_depleted = VR_Weapon_Spent(xWeapon, newmis.weaponinst);
	F(OFS_RETURN) = qc::VR_Weapon_Spent(xWeapon, QI(E(newmis)->weaponinst.bits ()));
	Ent (newmis).set (&qfields::vr_depleted, F(OFS_RETURN));
	// if(xWeapon == WID_FLAREGUN)
	if (xWeapon == 30.0f)
	{
		// newmis.skin = VR_FlareGun_Skin(newmis.weaponinst.wi_clip); // (its muzzles sooted by the flares fired: vr_flaregun.qc)
		F(OFS_RETURN) = qc::VR_FlareGun_Skin(E(E(newmis)->weaponinst)->wi_clip);
		Ent (newmis).set (&qfields::skin, F(OFS_RETURN));
	}
	// VR_EnemyWeapons_MakeRoom(newmis); // (a single-use enemy weapon: at most vr_enemy_weapon_drop_max lie about)
	qc::VR_EnemyWeapons_MakeRoom(newmis);
	// VR_FuelTank_Attach(newmis, thrower); // AD support: a flamethrower's or poison sprayer's tank with it (vr_ad_enemyguns.qc)
	qc::VR_FuelTank_Attach(newmis, thrower);
	// VR_FlailHead_Attach(newmis, thrower); // AD support: the death sergeant's flail's head on its chain (vr_ad_melee.qc)
	qc::VR_FlailHead_Attach(newmis, thrower);
	// return newmis;
	I(OFS_RETURN) = newmis; return;
}

// vr_wpnholster.qc:793
glm::vec3 randomVec (float range)
{
	const FnFrame frame (fnum::randomVec, 1);
	glm::vec3 res;
	// res_x = crandom() * range;
	res.x = qc::crandom() * range;
	// res_y = crandom() * range;
	res.y = qc::crandom() * range;
	// res_z = crandom() * range;
	res.z = qc::crandom() * range;
	// return res;
	return res;
}

// vr_wpnholster.qc:804
void CreateWeaponDrop (int thrower, float xWeapon, glm::vec3 xOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateWeaponDrop, 2);
	float t0;
	glm::vec3 throwVel, v0, v1, v2;
	// throwVel = randomVec(0.9);
	throwVel = qc::randomVec(0.899999976f);
	// throwVel_z = 1.1 + random() * 1.1;
	t0 = qbi::random() * 1.10000002f;
	throwVel.z = 1.10000002f + t0;
	// WeaponInst_Owned(thrower, xWeapon, WeaponInst_New(WeaponIdToBaseClipSize(xWeapon))) /* a new one, loaded (a player's: his variant) ./,
	I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(xWeapon));
	I(OFS_RETURN) = qc::WeaponInst_OwnedNew(thrower, xWeapon, QI(F(OFS_RETURN))); // (weaponident: a new record)
	// xOrigin, randomVec(180),
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(180.0f));
	// LegacyThrowVelocity(xWeapon, throwVel), LegacyThrowSpin(throwVel, randomVec(20)),
	v0 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::LegacyThrowVelocity(xWeapon, throwVel));
	v1 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(20.0f));
	QSETV(OFS_RETURN, qc::LegacyThrowSpin(throwVel, QV(OFS_RETURN)));
	// WeaponIdToThrowDamage(xWeapon)
	v2 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWeapon);
	// );
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	QCALL(qc::CreateThrownWeapon, thrower, xWeapon, 0.0f, t0, xOrigin, v0, v1, v2);
	// }
}

// vr_wpnholster.qc:825
int VR_DeathDropOf (int thrower, float xWeapon, float xFlags, int xInst, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropOf, 2);
	float t1;
	glm::vec3 throwVel, v0, v1, v2;
	// if(xWeapon == WID_FIST)
	if (xWeapon == 0.0f)
	{
		// return world;
		return G->world.ofs ();
	}
	// if(xHand)
	if (xHand != 0.0f)
	{
		// xFlags = xFlags - (xFlags & QVR_WPNFLAG_FOREGRIP_CARRIED); // a hand's state, not the weapon's (as a hand's throw)
		xFlags = xFlags - (float)((int)xFlags & (int)G->VR_ATT_DAGGER_);
		// xFlags = xFlags - (xFlags & QVR_WPNFLAG_SAW_STATE);
		xFlags = xFlags - (float)((int)xFlags & (int)G->IID_EMPATHY_SHIELDS_);
	}
	// xInst = WeaponInst_Ensure(thrower, xInst, xWeapon, WeaponIdToBaseClipSize(xWeapon));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(xWeapon);
	xInst = qc::WeaponInst_Ensure(thrower, xInst, xWeapon, F(OFS_RETURN));
	// vector throwVel = randomVec(0.9);
	throwVel = qc::randomVec(0.899999976f);
	// throwVel_z = 1.1 + random() * 1.1;
	t1 = qbi::random() * 1.10000002f;
	throwVel.z = 1.10000002f + t1;
	// return CreateThrownWeapon(thrower, xWeapon, xFlags, xInst, thrower.origin, randomVec(180),
	QSETV(OFS_RETURN, qc::randomVec(180.0f));
	// LegacyThrowVelocity(xWeapon, throwVel), LegacyThrowSpin(throwVel, randomVec(20)),
	v0 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::LegacyThrowVelocity(xWeapon, throwVel));
	v1 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(20.0f));
	QSETV(OFS_RETURN, qc::LegacyThrowSpin(throwVel, QV(OFS_RETURN)));
	// WeaponIdToThrowDamage(xWeapon)
	v2 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWeapon);
	// );
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	return QCALLI(qc::CreateThrownWeapon, thrower, xWeapon, xFlags, xInst, E(thrower)->origin, v0, v1, v2);
}

// vr_wpnholster.qc:849
void VR_DeathDrops (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDrops, 6);
	float hs, t1;
	int t0;
	// VR_DeathDropOf(p, p.weapon, p.weaponflags, p.weaponinst, TRUE);
	qc::VR_DeathDropOf(p, E(p)->weapon, E(p)->weaponflags, QI(E(p)->weaponinst.bits ()), G->TRUE_);
	// VR_DeathDropOf(p, p.weapon2, p.weaponflags2, p.weaponinst2, TRUE);
	qc::VR_DeathDropOf(p, E(p)->weapon2, E(p)->weaponflags2, QI(E(p)->weaponinst2.bits ()), G->TRUE_);
	// p.weaponinst = world;
	Ent (p).set (&qfields::weaponinst, G->world);
	// p.weaponinst2 = world;
	Ent (p).set (&qfields::weaponinst2, G->world);
	// float hs = QVR_HS_LEFT_SHOULDER_HOLSTER;
	hs = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// while(hs <= QVR_HS_RIGHT_UPPER_HOLSTER)
	for (;;)
	{
		frame.loop (2);
		if (!(hs <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) break;
		// if(hs != QVR_HS_HAND_SWITCH) // (not a holster)
		if (hs != G->AID_PLASMA_)
		{
			// VR_DeathDropOf(p, VR_Grapple_HolsterWeapon(p, hs), VR_Grapple_HolsterFlags(p, hs), VRGetEntHolsterWeaponInst(p, hs),
			F(OFS_RETURN) = qc::VR_Grapple_HolsterWeapon(p, hs);
			t0 = QI(F(OFS_RETURN));
			F(OFS_RETURN) = qc::VR_Grapple_HolsterFlags(p, hs);
			t1 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VRGetEntHolsterWeaponInst(p, hs);
			// FALSE);
			qc::VR_DeathDropOf(p, QF(t0), t1, QI(F(OFS_RETURN)), G->cVR_OffHand);
			// VRSetEntHolsterWeaponInst(p, hs, world);
			qc::VRSetEntHolsterWeaponInst(p, hs, G->world.ofs ());
		}
		// hs = hs + 1;
		hs = hs + 1.0f;
	}
	// }
	// }
}

// vr_wpnholster.qc:868
void CreateAmmoBoxWeaponDrop (int thrower, float xWeapon, glm::vec3 xOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CreateAmmoBoxWeaponDrop, 2);
	float t0;
	glm::vec3 throwVel, v0, v1, v2;
	// throwVel = randomVec(0.1);
	throwVel = qc::randomVec(0.100000001f);
	// throwVel_z = 0.2 + random() * 0.1;
	t0 = qbi::random() * 0.100000001f;
	throwVel.z = 0.200000003f + t0;
	// WeaponInst_Owned(thrower, xWeapon, WeaponInst_New(WeaponIdToBaseClipSize(xWeapon))) /* a new one, loaded (a player's: his variant) ./,
	I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(xWeapon));
	I(OFS_RETURN) = qc::WeaponInst_OwnedNew(thrower, xWeapon, QI(F(OFS_RETURN))); // (weaponident: a new record)
	// xOrigin, randomVec(180),
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(180.0f));
	// LegacyThrowVelocity(xWeapon, throwVel), LegacyThrowSpin(throwVel, randomVec(20)),
	v0 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::LegacyThrowVelocity(xWeapon, throwVel));
	v1 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(20.0f));
	QSETV(OFS_RETURN, qc::LegacyThrowSpin(throwVel, QV(OFS_RETURN)));
	// WeaponIdToThrowDamage(xWeapon)
	v2 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWeapon);
	// );
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	QCALL(qc::CreateThrownWeapon, thrower, xWeapon, 0.0f, t0, xOrigin, v0, v1, v2);
	// }
}

// vr_wpnholster.qc:885
float getWeaponMode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::getWeaponMode, 2);
	// return cvar_hget(cvarh_vr_holster_mode);
	F(OFS_PARM0) = G->cvarh_vr_holster_mode;
	QCPP_BUILTIN(207269, 1, 241); // cvar_hget
	return F(OFS_RETURN);
}

// vr_wpnholster.qc:891
float VRAngleBetween (glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRAngleBetween, 11);
	float t3;
	glm::vec3 c;
	// c_x = xA_y * xB_z - xA_z * xB_y;
	c.x = (xA.y * xB.z) - (xA.z * xB.y);
	// c_y = xA_z * xB_x - xA_x * xB_z;
	c.y = (xA.z * xB.x) - (xA.x * xB.z);
	// c_z = xA_x * xB_y - xA_y * xB_x;
	c.z = (xA.x * xB.y) - (xA.y * xB.x);
	// return atan2(vlen(c), xA * xB) * (180 / 3.14159265);
	F(OFS_RETURN) = qbi::vlen(c);
	t3 = QBUILTINF(qb::atan2, F(OFS_RETURN), qdot(xA, xB)) * 57.2957764f;
	return t3;
}

// vr_wpnholster.qc:905
glm::vec3 VRThrowAssist (int xThrower, glm::vec3 xOrigin, glm::vec3 xVel, float xGravity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRThrowAssist, 2);
	float speed, cone, full, range, flatSpeed, bestScore, bestAngle, a, score, x, y, g_, s, disc, theta, k, t0, t7, t8;
	int best, e;
	glm::vec3 dir, flatVel, bestPos, c, flat, d, flatD, aim, v0, v1;
	// if(!cvar_hget(cvarh_vr_throw_assist))
	t0 = qbi::cvar_hget(G->cvarh_vr_throw_assist);
	if (!QI(t0))
	{
		// return xVel;
		return xVel;
	}
	// float speed = vlen(xVel);
	speed = qbi::vlen(xVel);
	// if(speed < 1 || xGravity <= 0)
	if ((speed < 1.0f) || (xGravity <= 0.0f))
	{
		// return xVel;
		return xVel;
	}
	// vector dir = normalize(xVel);
	dir = qbi::normalize(xVel);
	// float cone = cvar_hget(cvarh_vr_throw_assist_cone);
	cone = qbi::cvar_hget(G->cvarh_vr_throw_assist_cone);
	// float full = cvar_hget(cvarh_vr_throw_assist_full);
	full = qbi::cvar_hget(G->cvarh_vr_throw_assist_full);
	// float range = cvar_hget(cvarh_vr_throw_assist_range);
	range = qbi::cvar_hget(G->cvarh_vr_throw_assist_range);
	// vector flatVel = xVel;
	flatVel = xVel;
	// flatVel_z = 0;
	flatVel.z = 0.0f;
	// float flatSpeed = vlen(flatVel);
	flatSpeed = qbi::vlen(flatVel);
	// if(flatSpeed < 1)
	if (flatSpeed < 1.0f)
	{
		// flatSpeed = 1;
		flatSpeed = 1.0f;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestScore = 1000000;
	bestScore = 1000000.0f;
	// float bestAngle = 0;
	bestAngle = 0.0f;
	// vector bestPos = '0 0 0';
	bestPos = glm::vec3(0.0f, 0.0f, 0.0f);
	// entity e = findradius(xOrigin, range);
	e = QBUILTINI(qb::findradius, xOrigin, range);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e != xThrower && e.takedamage && e.health > 0 && ((e.flags & FL_MONSTER) || e.solid == SOLID_BSP) &&
		t7 = E(e)->takedamage;
		t0 = (e != xThrower) && t7;
		if (QI(t0))
		{
			t7 = E(e)->health > 0.0f;
		}
		t0 = t0 && t7;
		if (QI(t0))
		{
			t7 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
			t8 = t7 != 0.0f;
			if (!QI(t8))
			{
				t8 = E(e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			t7 = t7 || t8;
		}
		t0 = t0 && t7;
		if (QI(t0))
		{
			// e.classname != "player")
			t7 = QCPP_SNE(E(e)->classname, QSTR(53483, "player"));
		}
		if (t0 && t7)
		{
			// vector c = (e.absmin + e.absmax) * 0.5;
			c = (E(e)->absmin + E(e)->absmax) * 0.5f;
			// vector flat = c - xOrigin;
			flat = c - xOrigin;
			// flat_z = 0;
			flat.z = 0.0f;
			// c = c + e.velocity * (vlen(flat) / flatSpeed);
			v0 = E(e)->velocity;
			t0 = qbi::vlen(flat) / flatSpeed;
			c = c + (v0 * t0);
			// float a = VRAngleBetween(dir, normalize(c - xOrigin));
			QSETV(OFS_RETURN, qbi::normalize(c - xOrigin));
			a = qc::VRAngleBetween(dir, QV(OFS_RETURN));
			// if(a <= cone)
			if (a <= cone)
			{
				// traceline(xOrigin, c, TRUE, xThrower);
				QBUILTIN(qb::traceline, xOrigin, c, G->TRUE_, xThrower);
				// if(trace_fraction == 1 || trace_ent == e)
				if ((G->trace_fraction == 1.0f) || (G->trace_ent.ofs () == e))
				{
					// float score = a / cone + 0.2 * vlen(c - xOrigin) / range;
					t0 = a / cone;
					t7 = 0.200000003f * qbi::vlen(c - xOrigin);
					score = t0 + (t7 / range);
					// if(score < bestScore)
					if (score < bestScore)
					{
						// bestScore = score;
						bestScore = score;
						// best = e;
						best = e;
						// bestAngle = a;
						bestAngle = a;
						// bestPos = c;
						bestPos = c;
					}
					// e = e.chain;
				}
			}
		}
		e = E(e)->chain.ofs ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// return xVel;
		return xVel;
	}
	// vector d = bestPos - xOrigin;
	d = bestPos - xOrigin;
	// vector flatD = d;
	flatD = d;
	// flatD_z = 0;
	flatD.z = 0.0f;
	// float x = vlen(flatD);
	x = qbi::vlen(flatD);
	// float y = d_z;
	y = d.z;
	// float g = xGravity;
	g_ = xGravity;
	// float s = speed;
	s = speed;
	// float disc = s * s * s * s - g * (g * x * x + 2 * y * s * s);
	disc = (((s * s) * s) * s) - (g_ * (((g_ * x) * x) + (((2.0f * y) * s) * s)));
	// if(disc < 0)
	if (disc < 0.0f)
	{
		// s = speed * (1 + cvar_hget(cvarh_vr_throw_assist_speed));
		t0 = 1.0f + qbi::cvar_hget(G->cvarh_vr_throw_assist_speed);
		s = speed * t0;
		// disc = s * s * s * s - g * (g * x * x + 2 * y * s * s);
		disc = (((s * s) * s) * s) - (g_ * (((g_ * x) * x) + (((2.0f * y) * s) * s)));
	}
	// if(disc >= 0 && x > 1)
	if ((disc >= 0.0f) && (x > 1.0f))
	{
		// float theta = atan2(s * s - sqrt(disc), g * x);
		t0 = s * s;
		t0 = t0 - qbi::sqrt(disc);
		theta = QBUILTINF(qb::atan2, t0, g_ * x);
		// aim = normalize(flatD) * cos(theta) + '0 0 1' * sin(theta);
		QSETV(OFS_RETURN, qbi::normalize(flatD));
		v0 = QV(OFS_RETURN);
		v0 = v0 * qbi::cos(theta);
		v1 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::sin(theta);
		aim = v0 + v1;
		// else
		// s = speed;
	}
	else
	{
		s = speed;
		// aim = normalize(flatD) * (flatSpeed / speed);
		QSETV(OFS_RETURN, qbi::normalize(flatD));
		aim = QV(OFS_RETURN) * (flatSpeed / speed);
		// aim_z = dir_z;
		aim.z = dir.z;
		// aim = normalize(aim);
		aim = qbi::normalize(aim);
		// float k = cvar_hget(cvarh_vr_throw_assist_strength);
	}
	k = qbi::cvar_hget(G->cvarh_vr_throw_assist_strength);
	// if(bestAngle > full && cone > full)
	if ((bestAngle > full) && (cone > full))
	{
		// k = k * (cone - bestAngle) / (cone - full);
		k = (k * (cone - bestAngle)) / (cone - full);
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// particle2(bestPos, '0 0 0', QVR_PARTICLE_PRESET_GUNPICKUP, 8);
		QBUILTIN(qb::particle2, bestPos, glm::vec3(0.0f, 0.0f, 0.0f), G->FL_CLIENT_, 8.0f);
	}
	// return normalize(dir * (1 - k) + aim * k) * (speed + (s - speed) * k);
	QSETV(OFS_RETURN, qbi::normalize((dir * (1.0f - k)) + (aim * k)));
	return QV(OFS_RETURN) * (speed + ((s - speed) * k));
}

// vr_wpnholster.qc:1023
glm::vec3 VRThrowSpinCapped (glm::vec3 xAVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRThrowSpinCapped, 2);
	float rate, spinMax;
	// float rate = vlen(xAVel);
	rate = qbi::vlen(xAVel);
	// float spinMax = cvar_hget(cvarh_vr_throw_spin_max);
	spinMax = qbi::cvar_hget(G->cvarh_vr_throw_spin_max);
	// if(rate > spinMax && rate > 0)
	if ((rate > spinMax) && (rate > 0.0f))
	{
		// return xAVel * (spinMax / rate);
		return xAVel * (spinMax / rate);
	}
	// return xAVel;
	return xAVel;
}

// vr_wpnholster.qc:1038
glm::vec3 VR_Throw_WeaponVel (float xWeapon, float xWeaponFlags, glm::vec3 xVel, glm::vec3 xFlick, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_WeaponVel, 2);
	float weight, throwMass, t0;
	glm::vec3 v0;
	// float weight = 1 + (WeaponIdToThrowMult(xWeapon) - 1) * cvar_hget(cvarh_vr_throw_weight_influence);
	t0 = qc::WeaponIdToThrowMult(xWeapon) - 1.0f;
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_throw_weight_influence);
	weight = 1.0f + t0;
	// float throwMass = weaponvalue(WeaponIdToModel(xWeapon, xWeaponFlags), "w_mass");
	throwMass = QBUILTINF(qb::weaponvalue, QF(qc::WeaponIdToModel(xWeapon, xWeaponFlags)), QSTR(54222, "w_mass"));
	// return throwvelocity(xVel, xFlick, throwMass, xHands) * VRMetersToUnits() * weight *
	v0 = QBUILTINV(qb::throwvelocity, xVel, xFlick, throwMass, xHands);
	v0 = v0 * qc::VRMetersToUnits();
	v0 = v0 * weight;
	// cvar_hget(cvarh_vr_weapon_throw_velocity_mult);
	v0 = v0 * qbi::cvar_hget(G->cvarh_vr_weapon_throw_velocity_mult);
	return v0;
}

// vr_wpnholster.qc:1052
void DropWeaponInHandScaled (int ent, float xHand, float xWeapon, float xWeaponFlags, float xVelScale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropWeaponInHandScaled, 10);
	const Ent self = game::self ();
	float twoHThrowVelMult, throwHands, throwMass, throwGravity, age, sawRuns, gravityScale, spinRate, spinCos, ternary, spinOff, t4, t5, t9, t13, t17, t18, t19, t26;
	int inst, thrown;
	glm::vec3 throwVel, throwFlick, asThrown, throwVelUnits, handNow, origin, throwRot, revAt, carriedAt, v4, v10, v27, v30;
	// if(VRIsHandWeaponless(ent, xHand))
	t5 = E(ent)->weapon2 * (xHand == G->cVR_OffHand);
	if ((((E(ent)->weapon * (xHand != G->cVR_OffHand)) + t5) == 0.0f) != 0.0f)
	{
		// return;
		return;
	}
	// entity inst = VRGetEntWeaponInst(ent, xHand);
	inst = qc::VRGetEntWeaponInst(ent, xHand);
	// float throwHands = 1;
	throwHands = 1.0f;
	// if(self.last_2h_time > 0 && time - self.last_2h_time < 1)
	if (self->last_2h_time > 0.0f && (G->time - self->last_2h_time) < 1.0f)
	{
		// dprint(sprintf("throw: a weapon held in both hands until %.3f s ago\n", time - self.last_2h_time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57256, "throw: a weapon held in both hands until %.3f s ago\n"), G->time - self->last_2h_time));
	}
	// if(VR_Throw_2hRecent(self.last_2h_time)) // (its foregrip let go of within vr_throw_2h_window: vr_carry.qc)
	t4 = qc::VR_Throw_2hRecent(self->last_2h_time) != 0.0f;
	if (QI(t4))
	{
		// twoHThrowVelMult = cvar_hget(cvarh_vr_2h_throw_velocity_mult);
		twoHThrowVelMult = qbi::cvar_hget(G->cvarh_vr_2h_throw_velocity_mult);
		// throwVel = VRGetHandThrowVel(xHand) + VRGetHandThrowVel(VRGetOtherHand(xHand));
		v4 = (self->handthrowvel * float(xHand != G->cVR_OffHand)) + (self->offhandthrowvel * float(xHand == G->cVR_OffHand));
		t9 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		throwVel = v4 + ((self->handthrowvel * float(t9 != G->cVR_OffHand)) + (self->offhandthrowvel * float(t9 == G->cVR_OffHand)));
		// throwVel /= 2.0;
		throwVel = throwVel * 0.5f;
		// throwVel *= twoHThrowVelMult;
		throwVel = throwVel * twoHThrowVelMult;
		// throwFlick = (VRGetHandThrowFlick(xHand) + VRGetHandThrowFlick(VRGetOtherHand(xHand))) * 0.5 * twoHThrowVelMult;
		v10 = (self->handthrowflick * float(xHand != G->cVR_OffHand)) + (self->offhandthrowflick * float(xHand == G->cVR_OffHand));
		t13 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		throwFlick = ((v10 + ((self->handthrowflick * float(t13 != G->cVR_OffHand)) + (self->offhandthrowflick * float(t13 == G->cVR_OffHand)))) * 0.5f) * twoHThrowVelMult;
		// throwHands = 2;
		throwHands = 2.0f;
		// else
		// twoHThrowVelMult = 1.0;
	}
	else
	{
		twoHThrowVelMult = 1.0f;
		// throwVel = VRGetHandThrowVel(xHand);
		throwVel = (self->handthrowvel * float(xHand != G->cVR_OffHand)) + (self->offhandthrowvel * float(xHand == G->cVR_OffHand));
		// throwFlick = VRGetHandThrowFlick(xHand);
		throwFlick = (self->handthrowflick * float(xHand != G->cVR_OffHand)) + (self->offhandthrowflick * float(xHand == G->cVR_OffHand));
		// float throwMass = weaponvalue(WeaponIdToModel(xWeapon, xWeaponFlags), "w_mass");
	}
	throwMass = QBUILTINF(qb::weaponvalue, QF(qc::WeaponIdToModel(xWeapon, xWeaponFlags)), QSTR(54222, "w_mass"));
	// vector asThrown = VR_Throw_WeaponVel(xWeapon, xWeaponFlags, throwVel, throwFlick, throwHands);
	asThrown = qc::VR_Throw_WeaponVel(xWeapon, xWeaponFlags, throwVel, throwFlick, throwHands);
	// vector throwVelUnits = asThrown * xVelScale;
	throwVelUnits = asThrown * xVelScale;
	// float throwGravity = VR_Throw_Gravity();
	throwGravity = qc::VR_Throw_Gravity();
	// vector handNow = VRGetHandPos(xHand);
	handNow = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	// vector origin = VR_Throw_BackProject(ent, xHand, handNow, handNow, throwVelUnits, '0 0 0', '0 0 0', throwGravity);
	origin = qc::VR_Throw_BackProject(ent, xHand, handNow, handNow, throwVelUnits, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), throwGravity);
	// throwVelUnits = vr_throw_vel;
	throwVelUnits = G->vr_throw_vel;
	// float age = vr_throw_age;
	age = G->vr_throw_age;
	// vector throwRot = VRGetHandRot(xHand);
	throwRot = (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand));
	// if((xWeaponFlags & QVR_WPNFLAG_REVGRIP) && !(xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED))
	t17 = (float)((int)xWeaponFlags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	t18 = t17 != 0.0f;
	if (QI(t18))
	{
		t18 = !(float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	}
	if (t17 && t18)
	{
		// vector revAt = origin + weapondrawnpose(ent, xHand, 50);
		revAt = origin + QBUILTINV(qb::weapondrawnpose, ent, xHand, 50.0f);
		// traceline(origin, revAt, TRUE, ent); // never inside a wall
		QBUILTIN(qb::traceline, origin, revAt, G->TRUE_, ent);
		// origin = trace_endpos;
		origin = G->trace_endpos;
		// throwRot = weapondrawnpose(ent, xHand, 49);
		throwRot = QBUILTINV(qb::weapondrawnpose, ent, xHand, 49.0f);
		// dprint(sprintf("thrown: held reversed, angles %v (the hand's %v)\n", throwRot, VRGetHandRot(xHand)));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57257, "thrown: held reversed, angles %v (the hand's %v)\n"), throwRot, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand))));
	}
	// if((xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED) && weapondrawnpose(ent, xHand, 2) != '0 0 0')
	t18 = (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	t19 = t18 != 0.0f;
	if (QI(t19))
	{
		t19 = qvne(QBUILTINV(qb::weapondrawnpose, ent, xHand, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t18 && t19)
	{
		// vector carriedAt = origin + (weapondrawnpose(ent, xHand, 0) - handNow);
		v27 = QBUILTINV(qb::weapondrawnpose, ent, xHand, 0.0f) - handNow;
		carriedAt = origin + v27;
		// traceline(origin, carriedAt, TRUE, ent); // never inside a wall
		QBUILTIN(qb::traceline, origin, carriedAt, G->TRUE_, ent);
		// origin = trace_endpos;
		origin = G->trace_endpos;
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// origin = origin - normalize(carriedAt - handNow) * 2;
			v27 = qbi::normalize(carriedAt - handNow) * 2.0f;
			origin = origin - v27;
		}
		// throwRot = weapondrawnpose(ent, xHand, 1);
		throwRot = QBUILTINV(qb::weapondrawnpose, ent, xHand, 1.0f);
		// dprint(sprintf("thrown: carried off its handle, from %v (the hand at %v), angles %v\n", origin, handNow, throwRot));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57258, "thrown: carried off its handle, from %v (the hand at %v), an..."), origin, handNow, throwRot));
	}
	// if(xVelScale == 1)
	if (xVelScale == 1.0f)
	{
		// throwVelUnits = VRThrowAssist(ent, origin, throwVelUnits, throwGravity);
		throwVelUnits = qc::VRThrowAssist(ent, origin, throwVelUnits, throwGravity);
	}
	// float sawRuns = xWeapon == WID_CHAINSAW && (xWeaponFlags & QVR_WPNFLAG_SAW_RUNNING) && inst.wi_clip > 0 &&
	t19 = (float)((int)xWeaponFlags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t18 = (xWeapon == 14.0f) && t19;
	if (QI(t18))
	{
		t19 = E(inst)->wi_clip > 0.0f;
	}
	t18 = t18 && t19;
	if (QI(t18))
	{
		// cvar_hget(cvarh_vr_chainsaw_drop_run) > 0;
		t19 = qbi::cvar_hget(G->cvarh_vr_chainsaw_drop_run) > 0.0f;
	}
	sawRuns = t18 && t19;
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED); // a hand's state, not the weapon's
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_SAW_STATE); // (the hand's chainsaw's engine stops)
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->IID_EMPATHY_SHIELDS_);
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// sound(ent, VRGetGunChannel(xHand), "misc/null.wav", 1, ATTN_NORM);
		qc::sound(ent, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	}
	// WeaponIdToThrowDamage(xWeapon));
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWeapon);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->TRUE_;
	F(54605) = F(OFS_RETURN);
	thrown = QCALLI(qc::CreateThrownWeapon, ent, xWeapon, xWeaponFlags, inst, origin, throwRot, throwVelUnits, glm::vec3(0.0f, 0.0f, 0.0f));
	// vr_wpn_dropped = thrown;
	G->vr_wpn_dropped = Ent (thrown);
	// if(thrown != world)
	if (thrown != G->world.ofs ())
	{
		// if(ent.flags & FL_CLIENT)
		if ((float)((int)E(ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// thrown.vr_wpn_from = ent; // (taken back: a regrip, not a pickup: wpnthrow_handtouch_impl)
			Ent (thrown).set (&qfields::vr_wpn_from, Ent (ent));
		}
		// if(sawRuns)
		if (sawRuns != 0.0f)
		{
			// VR_Saw_PropRuns(thrown);
			qc::VR_Saw_PropRuns(thrown);
		}
		// thrown.throwdmgspeed = VR_Throw_DmgSpeed();
		F(OFS_RETURN) = qc::VR_Throw_DmgSpeed();
		Ent (thrown).set (&qfields::throwdmgspeed, F(OFS_RETURN));
		// float gravityScale = VR_Throw_GravityScale();
		gravityScale = qc::VR_Throw_GravityScale();
		// if(gravityScale)
		if (gravityScale != 0.0f)
		{
			// thrown.gravity = gravityScale;
			Ent (thrown).set (&qfields::gravity, gravityScale);
		}
		// if(throwHands == 2 && xVelScale == 1)
		if ((throwHands == 2.0f) && (xVelScale == 1.0f))
		{
			// thrown.vr_throw_2h = 1; // (its hits hurt vr_throw_2h_damage times more: VR_Thrown_Damage)
			Ent (thrown).set (&qfields::vr_throw_2h, 1.0f);
			// VR_Throw_TwoHanded(ent, thrown); // (neither hand strikes in its follow-through)
			qc::VR_Throw_TwoHanded(ent, thrown);
		}
		// thrown.vr_rigid = 1;
		Ent (thrown).set (&qfields::vr_rigid, 1.0f);
		// thrown.vr_spin = VR_Throw_Spin(VRThrowSpinCapped(VRGetHandAVel(xHand)), throwMass, throwHands) * xVelScale;
		v30 = qc::VR_Throw_Spin(qc::VRThrowSpinCapped((self->handavel * float(xHand != G->cVR_OffHand)) + (self->offhandavel * float(xHand == G->cVR_OffHand))), throwMass, throwHands) * xVelScale;
		Ent (thrown).set (&qfields::vr_spin, v30);
		// thrown.velocity, thrown.gravity, thrown.vr_spin, age, VRGetHandThrowAge(xHand), xVelScale, asThrown));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57259, "thrown: velocity %v gravity %.2f spin %v age %.3f released %..."), E(thrown)->velocity, E(thrown)->gravity, E(thrown)->vr_spin, age, (self->handthrowage * (xHand != G->cVR_OffHand)) + (self->offhandthrowage * (xHand == G->cVR_OffHand)), xVelScale, asThrown));
		// makevectors(VRGetHandRot(xHand));
		QBUILTIN(qb::makevectors, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)));
		// float spinRate = vlen(thrown.vr_spin);
		spinRate = qbi::vlen(E(thrown)->vr_spin);
		// float spinCos = spinRate > 0.01 ? max(-1, min(1, normalize(thrown.vr_spin) * -v_right)) : 1;
		if (spinRate > 0.00999999978f)
		{
			QSETV(OFS_RETURN, qbi::normalize(E(thrown)->vr_spin));
			t26 = qbi::max_(-1.0f, qbi::min_(1.0f, qdot(QV(OFS_RETURN), glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right)));
			ternary = t26;
		}
		else
		{
			ternary = 1.0f;
		}
		spinCos = ternary;
		// float spinOff = atan2(sqrt(1 - spinCos * spinCos), spinCos) * 57.29578;
		spinOff = QBUILTINF(qb::atan2, qbi::sqrt(1.0f - (spinCos * spinCos)), spinCos) * 57.2957802f;
		// VRGetHandRot(xHand), thrown.angles));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57260, "thrown spin: %.2f rad/s, %.1f deg off end over end; hand %v,..."), spinRate, spinOff, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)), E(thrown)->angles));
	}
	// VR_SoundVaried(ent, VRGetHandChannel(xHand), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried(ent, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54237, "knight/sword2.wav"), 0.699999988f, G->TRUE_);
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty(ent, xHand);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// }
}

// vr_wpnholster.qc:1200
void DropWeaponInHand (int ent, float xHand, float xWeapon, float xWeaponFlags)
{
	const FnFrame frame (fnum::DropWeaponInHand, 6);
	// DropWeaponInHandScaled(ent, xHand, xWeapon, xWeaponFlags, 1);
	qc::DropWeaponInHandScaled(ent, xHand, xWeapon, xWeaponFlags, 1.0f);
	// }
}

// vr_wpnholster.qc:1207
void VRPutWeaponInHolster (int entPlayer, float xHand, float xHotspot, float xWeapon, float xWeaponFlags, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRPutWeaponInHolster, 11);
	// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), "weapons/holster1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(entPlayer, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(56979, "weapons/holster1.wav"), 1.0f, G->TRUE_);
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED); // a hand's state, not the weapon's
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	// xWeaponFlags = xWeaponFlags - (xWeaponFlags & QVR_WPNFLAG_SAW_STATE); // a chainsaw's engine stops
	xWeaponFlags = xWeaponFlags - (float)((int)xWeaponFlags & (int)G->IID_EMPATHY_SHIELDS_);
	// setHolsterWeapon(xHotspot, xWeapon);
	qc::setHolsterWeapon(xHotspot, xWeapon);
	// setHolsterWeaponModel(xHotspot, AD_WeaponModel(xWeapon, xWeaponFlags, xInst)); // (AD support: an upgraded one's own)
	I(OFS_RETURN) = qc::AD_WeaponModel(xWeapon, xWeaponFlags, xInst);
	qc::setHolsterWeaponModel(xHotspot, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(xHotspot, xWeaponFlags);
	qc::setHolsterWeaponFlags(xHotspot, xWeaponFlags);
	// VRSetEntHolsterWeaponInst(self, xHotspot, xInst);
	qc::VRSetEntHolsterWeaponInst(G->self.ofs (), xHotspot, xInst);
	// }
}

// vr_wpnholster.qc:1221
void VRReloadWeapon (int entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRReloadWeapon, 3);
	float clip, ammoId, missingAmmo, remainingAmmo, clampedMissingAmmo, ternary, t3, t4;
	int oself;
	// float clip = VRGetEntWeaponClip(entPlayer, xHand);
	clip = qc::VRGetEntWeaponClip(entPlayer, xHand);
	// VRGunHaptic(xHand, 0.25, 70, 1.0);
	qc::VRGunHaptic(xHand, 0.25f, 70.0f, 1.0f);
	// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), "reload1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(entPlayer, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(57261, "reload1.wav"), 1.0f, G->TRUE_);
	// float ammoId = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	ammoId = qc::WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	// float missingAmmo = VR_ClipSizeIn(entPlayer, xHand) - clip;
	missingAmmo = qc::VR_ClipSizeIn(entPlayer, xHand) - clip;
	// float remainingAmmo = VR_AmmoUtil_GetAmmoCountByAmmoId(entPlayer, ammoId);
	remainingAmmo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(entPlayer, ammoId);
	// float clampedMissingAmmo = clamp(missingAmmo, 0, remainingAmmo);
	clampedMissingAmmo = qc::clamp(missingAmmo, 0.0f, remainingAmmo);
	// delAmmoAndUpdateCounter(xHand, ammoId, clampedMissingAmmo);
	qc::delAmmoAndUpdateCounter(xHand, ammoId, clampedMissingAmmo);
	// VRSetEntWeaponClip(entPlayer, xHand, clip + clampedMissingAmmo);
	qc::VRSetEntWeaponClip(entPlayer, xHand, clip + clampedMissingAmmo);
	// if(xWeapon == WID_SUPER_SHOTGUN && missingAmmo > 0 && !AD_WidowmakerIn(entPlayer, xHand) && // (the Widowmaker's go as it fires)
	t4 = missingAmmo > 0.0f;
	t3 = (xWeapon == 5.0f) && t4;
	if (QI(t3))
	{
		t4 = !qc::AD_WidowmakerIn(entPlayer, xHand);
	}
	t3 = t3 && t4;
	if (QI(t3))
	{
		// !VR_FlatReload_SsgBreaks(entPlayer, xHand))
		t4 = !qc::VR_FlatReload_SsgBreaks(entPlayer, xHand);
	}
	if (t3 && t4)
	{
		// entity oself = self;
		oself = G->self.ofs ();
		// self = entPlayer;
		G->self = Ent (entPlayer);
		// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, clamp(missingAmmo, 1, 2), 0,
		// VR_HandGrabUtil_IsHandReloadFlicking(entPlayer, xHand) ? QVR_EJECT_FLICK : 0);
		t3 = qc::clamp(missingAmmo, 1.0f, 2.0f);
		if ((((!(!(float)((int)E(entPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(entPlayer)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))) * (xHand == G->cVR_OffHand))) != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = 0.0f;
		}
		QBUILTIN(qb::ejectcasings, xHand, G->cVR_OffHand, t3, 0.0f, ternary);
		// self = oself;
		G->self = Ent (oself);
	}
	// }
}

// vr_wpnholster.qc:1249
void VRUnloadWeapon (int entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRUnloadWeapon, 3);
	float clip, ammoId;
	// float clip = VRGetEntWeaponClip(entPlayer, xHand);
	clip = qc::VRGetEntWeaponClip(entPlayer, xHand);
	// VRGunHaptic(xHand, 0.25, 70, 1.0);
	qc::VRGunHaptic(xHand, 0.25f, 70.0f, 1.0f);
	// VR_SoundVaried(entPlayer, VRGetHandChannel(xHand), "reload1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(entPlayer, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(57261, "reload1.wav"), 1.0f, G->TRUE_);
	// float ammoId = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	ammoId = qc::WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	// addAmmoAndUpdateCounter(xHand, ammoId, clip);
	qc::addAmmoAndUpdateCounter(xHand, ammoId, clip);
	// VRSetEntWeaponClip(entPlayer, xHand, 0);
	qc::VRSetEntWeaponClip(entPlayer, xHand, 0.0f);
	// }
}

// vr_wpnholster.qc:1268
void VRTryReloadWeapon (int entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTryReloadWeapon, 2);
	float t0, t1;
	bool t2;
	// if(VR_FlatPlay(entPlayer) && !vr_flatreload_go)
	t0 = qc::VR_FlatPlay(entPlayer);
	if (t0 && (!G->vr_flatreload_go))
	{
		// return;
		return;
	}
	// if(VRIsWeaponReloadingEnabledFor(entPlayer, xHand) &&
	t0 = qc::VRIsWeaponReloadingEnabledFor(entPlayer, xHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// (VR_FlatPlay(entPlayer) || !VR_Reload_ManualForInst(xWeapon, VRGetEntWeaponInst(entPlayer, xHand))) &&
		t1 = qc::VR_FlatPlay(entPlayer);
		t2 = t1 != 0.0f;
		if (!t2)
		{
			I(OFS_RETURN) = qc::VRGetEntWeaponInst(entPlayer, xHand);
			t2 = !qc::VR_Reload_ManualForInst(xWeapon, QI(F(OFS_RETURN)));
		}
		t1 = t1 || t2;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (VRGetEntWeaponClip(entPlayer, xHand) < VR_ClipSizeIn(entPlayer, xHand)) &&
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(entPlayer, xHand);
		t1 = F(OFS_RETURN);
		t1 = t1 < qc::VR_ClipSizeIn(entPlayer, xHand);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// PlayerHasAmmoForWeapon(entPlayer, xWeapon, xWeaponFlags))
		F(OFS_RETURN) = qc::PlayerHasAmmoForWeapon(entPlayer, xWeapon, xWeaponFlags);
	}
	if (t0 && F(OFS_RETURN))
	{
		// VRReloadWeapon(entPlayer, xHand, xWeapon, xWeaponFlags);
		qc::VRReloadWeapon(entPlayer, xHand, xWeapon, xWeaponFlags);
	}
	// }
}

// vr_wpnholster.qc:1284
void VRTryUnloadWeapon (int entPlayer, float xHand, float xWeapon, float xWeaponFlags)
{
	const FnFrame frame (fnum::VRTryUnloadWeapon, 3);
	float t0;
	bool t1;
	// if(VRIsWeaponReloadingEnabledFor(entPlayer, xHand) && VRGetEntWeaponClip(entPlayer, xHand) > 0)
	t0 = qc::VRIsWeaponReloadingEnabledFor(entPlayer, xHand);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qc::VRGetEntWeaponClip(entPlayer, xHand) > 0.0f;
	}
	if (t0 && t1)
	{
		// VRUnloadWeapon(entPlayer, xHand, xWeapon, xWeaponFlags);
		qc::VRUnloadWeapon(entPlayer, xHand, xWeapon, xWeaponFlags);
	}
	// }
}

// vr_wpnholster.qc:1293
float VRWeaponLoadProtected (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLoadProtected, 2);
	float t0;
	int restored, ternary;
	bool t1;
	// entity restored = VR_HAND_FIELD(ent, xHand, vr_weapon_load_main, vr_weapon_load_off);
	if (xHand == G->TRUE_)
	{
		ternary = E(ent)->vr_weapon_load_main.ofs ();
	}
	else
	{
		ternary = E(ent)->vr_weapon_load_off.ofs ();
	}
	restored = ternary;
	// return time < ent.vr_weapon_load_until && restored != world && restored == VRGetEntWeaponInst(ent, xHand);
	t1 = restored != G->world.ofs ();
	t0 = (G->time < E(ent)->vr_weapon_load_until) && t1;
	if (QI(t0))
	{
		t1 = restored == qc::VRGetEntWeaponInst(ent, xHand);
	}
	return t0 && t1;
}

// vr_wpnholster.qc:1302
float VRWeaponGivenHeld (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponGivenHeld, 2);
	float t0;
	int given, ternary;
	// entity given = VR_HAND_FIELD(ent, xHand, vr_weapon_given_main, vr_weapon_given_off);
	if (xHand == G->TRUE_)
	{
		ternary = E(ent)->vr_weapon_given_main.ofs ();
	}
	else
	{
		ternary = E(ent)->vr_weapon_given_off.ofs ();
	}
	given = ternary;
	// if(given == world)
	if (given == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(given != VRGetEntWeaponInst(ent, xHand) || VR_HandGrabUtil_IsHandGrabbing(ent, xHand))
	if (given != qc::VRGetEntWeaponInst(ent, xHand) || ((!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)))
	{
		// if(xHand == cVR_MainHand)
		if (xHand == G->TRUE_)
		{
			// ent.vr_weapon_given_main = world;
			Ent (ent).set (&qfields::vr_weapon_given_main, G->world);
			// return FALSE;
			return 0.0f;
		}
		// ent.vr_weapon_given_off = world;
		Ent (ent).set (&qfields::vr_weapon_given_off, G->world);
		// return FALSE;
		return 0.0f;
	}
	// return clientpref(ent, cvarh_vr_weapon_grip_mode) != 1 && !vr_grip_sticky_test;
	t0 = QBUILTINF(qb::clientpref, ent, G->cvarh_vr_weapon_grip_mode) != 1.0f;
	return t0 && (!G->vr_grip_sticky_test);
}

// vr_wpnholster.qc:1326
void VR_Scene_HoldGiven (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_HoldGiven, 2);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_weapon_given_main = VRGetEntWeaponInst(p, cVR_MainHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->TRUE_);
		Ent (p).set (&qfields::vr_weapon_given_main, Ent (I(OFS_RETURN)));
		// }
		return;
	}
	// p.vr_weapon_given_off = VRGetEntWeaponInst(p, cVR_OffHand);
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->cVR_OffHand);
	Ent (p).set (&qfields::vr_weapon_given_off, Ent (I(OFS_RETURN)));
	// }
}

// vr_wpnholster.qc:1341
float VRWeaponLetGo (int ent, float xHand, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLetGo, 3);
	float grabbing, bit, lastWeapon, t0, t4, t5, t7, t17;
	// if(VRWeaponLoadProtected(ent, xHand) || VRWeaponGivenHeld(ent, xHand))
	t0 = qc::VRWeaponLoadProtected(ent, xHand);
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::VRWeaponGivenHeld(ent, xHand);
	}
	if (t0 || F(OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// float grabbing = VR_HandGrabUtil_IsHandGrabbing(ent, xHand);
	grabbing = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// if(clientpref(ent, cvarh_vr_weapon_grip_mode) != 1)
	t0 = QBUILTINF(qb::clientpref, ent, G->cvarh_vr_weapon_grip_mode) != 1.0f;
	if (QI(t0))
	{
		// return !grabbing;
		return !grabbing;
	}
	// float bit = 1;
	bit = 1.0f;
	// float lastWeapon = ent.stickyweaponoff;
	lastWeapon = E(ent)->stickyweaponoff;
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// bit = 2;
		bit = 2.0f;
		// lastWeapon = ent.stickyweaponmain;
		lastWeapon = E(ent)->stickyweaponmain;
		// ent.stickyweaponmain = xWeapon;
		Ent (ent).set (&qfields::stickyweaponmain, xWeapon);
		// else
		// ent.stickyweaponoff = xWeapon;
	}
	else
	{
		Ent (ent).set (&qfields::stickyweaponoff, xWeapon);
		// if(VRIsHandWeaponless(ent, xHand) || xWeapon != lastWeapon)
	}
	t7 = ((E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	if (t7 || (xWeapon != lastWeapon))
	{
		// ent.stickyarmed &= ~bit;
		t4 = (float)((int)E(ent)->stickyarmed & (int)(-1.0f - bit));
		Ent (ent).set (&qfields::stickyarmed, t4);
		// ent.stickypending &= ~bit;
		t4 = (float)((int)E(ent)->stickypending & (int)(-1.0f - bit));
		Ent (ent).set (&qfields::stickypending, t4);
	}
	// if(grabbing)
	if (grabbing != 0.0f)
	{
		// ent.stickypending &= ~bit;
		t4 = (float)((int)E(ent)->stickypending & (int)(-1.0f - bit));
		t5 = QF(QCPP_ADDRESS(ent, fld::stickypending, 208320));
		QCPP_STOREP(QI(t5), QI(t4));
		// else
		// if(VR_HandGrabUtil_IsHandPrevGrabbing(ent, xHand) && (ent.stickyarmed & bit))
	}
	else
	{
		t17 = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand));
		t4 = t17 != 0.0f;
		if (QI(t4))
		{
			t4 = (float)((int)E(ent)->stickyarmed & (int)bit);
		}
		if (t17 && t4)
		{
			// ent.stickypending |= bit;
			Ent (ent).set (&qfields::stickypending, (float)((int)E(ent)->stickypending | (int)bit));
		}
		// ent.stickyarmed |= bit;
		t5 = QF(QCPP_ADDRESS(ent, fld::stickyarmed, 208348));
		QCPP_STOREP(QI(t5), QI((float)((int)E(ent)->stickyarmed | (int)bit)));
		// return !grabbing && (ent.stickypending & bit);
	}
	t4 = !grabbing;
	if (QI(t4))
	{
		t5 = (float)((int)E(ent)->stickypending & (int)bit);
	}
	return t4 && t5;
}

// vr_wpnholster.qc:1393
float VRLetGoDropsAt (float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRLetGoDropsAt, 12);
	float t0;
	// return xHotspot == QVR_HS_NONE ||
	// xHotspot == QVR_HS_OFFHAND_2H_GRAB ||
	t0 = (xHotspot == G->cVR_OffHand) || (xHotspot == G->TRUE_);
	// xHotspot == QVR_HS_MAINHAND_2H_GRAB ||
	t0 = t0 || (xHotspot == G->VR_ATT_DAGGER_);
	// xHotspot == QVR_HS_CARRIED_GRIP ||
	t0 = t0 || (xHotspot == G->MOVETYPE_BOUNCE_);
	// xHotspot == QVR_HS_GRENADE_POUCH ||
	t0 = t0 || (xHotspot == G->IID_WETSUIT_);
	// xHotspot == QVR_HS_AMMO_POUCH;
	return t0 || (xHotspot == G->IID_EMPATHY_SHIELDS_);
}

// vr_wpnholster.qc:1406
float VRWeaponLeavingHand (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLeavingHand, 10);
	float t13 = F(77521); // (read before written on a path: the VM's slot)
	float t18 = F(81645); // (read before written on a path: the VM's slot)
	float bit, ternary, lastWeapon, ternary_77504, armedNow, hotspot, ternary_77507, t4, t7, t10, t14, t17;
	// if(VRIsHandWeaponless(ent, xHand) || VR_HandGrabUtil_IsHandGrabbing(ent, xHand) || VRWeaponLoadProtected(ent, xHand) ||
	t7 = ((E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	if (!(t7 != 0.0f))
	{
		t13 = (float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_);
		t18 = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!t13)) * (xHand == G->cVR_OffHand));
	}
	t4 = (t7 || t18) || qc::VRWeaponLoadProtected(ent, xHand);
	if (!QI(t4))
	{
		// VRWeaponGivenHeld(ent, xHand))
		F(OFS_RETURN) = qc::VRWeaponGivenHeld(ent, xHand);
	}
	if (t4 || F(OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(clientpref(ent, cvarh_vr_weapon_grip_mode) == 1)
	t4 = QBUILTINF(qb::clientpref, ent, G->cvarh_vr_weapon_grip_mode) == 1.0f;
	if (QI(t4))
	{
		// float bit = xHand == cVR_MainHand ? 2 : 1;
		if (xHand == G->TRUE_)
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		bit = ternary;
		// float lastWeapon = VR_HAND_FIELD(ent, xHand, stickyweaponmain, stickyweaponoff);
		if (xHand == G->TRUE_)
		{
			ternary_77504 = E(ent)->stickyweaponmain;
		}
		else
		{
			ternary_77504 = E(ent)->stickyweaponoff;
		}
		lastWeapon = ternary_77504;
		// float armedNow = VR_HandGrabUtil_IsHandPrevGrabbing(ent, xHand) && (ent.stickyarmed & bit) &&
		t10 = (!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand);
		t13 = !(float)((int)E(ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t17 = t10 + ((!t13) * (xHand == G->cVR_OffHand));
		t4 = t17 != 0.0f;
		if (QI(t4))
		{
			t4 = (float)((int)E(ent)->stickyarmed & (int)bit);
		}
		t4 = t17 && t4;
		if (QI(t4))
		{
			// VRGetEntWeapon(ent, xHand) == lastWeapon;
			t10 = ((E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand))) == lastWeapon;
		}
		armedNow = t4 && t10;
		// if(!(ent.stickypending & bit) && !armedNow)
		if ((!(float)((int)E(ent)->stickypending & (int)bit)) && (!armedNow))
		{
			// return FALSE;
			return 0.0f;
		}
		// float hotspot = VR_HAND_FIELD(ent, xHand, mainhand_hotspot, offhand_hotspot);
	}
	if (xHand == G->TRUE_)
	{
		ternary_77507 = E(ent)->mainhand_hotspot;
	}
	else
	{
		ternary_77507 = E(ent)->offhand_hotspot;
	}
	hotspot = ternary_77507;
	// return VRLetGoDropsAt(hotspot) ||
	t4 = qc::VRLetGoDropsAt(hotspot);
	if (!(t4 != 0.0f))
	{
		// (isHolsterHotspot(hotspot) && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE &&
		t14 = ((hotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (hotspot != G->AID_PLASMA_);
		t13 = t14 != 0.0f;
		if (QI(t13))
		{
			F(OFS_RETURN) = qc::getWeaponMode();
			t13 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		t13 = t14 && t13;
		if (QI(t13))
		{
			// getHolsterWeapon(hotspot) == WID_FIST);
			t14 = qc::getHolsterWeapon(hotspot) == 0.0f;
		}
		t13 = t13 && t14;
	}
	return t4 || t13;
}

// vr_wpnholster.qc:1434
void VRHandStopFiring (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHandStopFiring, 4);
	int oself;
	// entity oself = self;
	oself = G->self.ofs ();
	// self = ent;
	G->self = Ent (ent);
	// player_run(xHand);
	qc::player_run(xHand);
	// self = oself;
	G->self = Ent (oself);
	// }
}

// vr_wpnholster.qc:1453
void VRHandOffWeapon (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHandOffWeapon, 22);
	float other, wflags;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float wflags = VRGetEntWeaponFlags(ent, xHand);
	wflags = (E(ent)->weaponflags * (xHand != G->cVR_OffHand)) + (E(ent)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VRPassEntWeapon(ent, other, VRGetEntWeapon(ent, xHand));
	qc::VRPassEntWeapon(ent, other, (E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand)));
	// VRSetEntWeaponFlags(ent, other, (wflags - (wflags & QVR_WPNFLAG_FOREGRIP_CARRIED)) | QVR_WPNFLAG_FOREGRIP_CARRIED);
	qc::VRSetEntWeaponFlags(ent, other, (float)((int)(wflags - (float)((int)wflags & (int)G->VR_ATT_DAGGER_)) | (int)G->VR_ATT_DAGGER_));
	// VRMoveEntWeaponInst(ent, xHand, other);
	qc::VRMoveEntWeaponInst(ent, xHand, other);
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty(ent, xHand);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// VR_SoundVaried(ent, VRGetHandChannel(other), "weapons/holster0.wav", 0.5, ATTN_NORM);
	qc::VR_SoundVaried(ent, (G->FL_CLIENT_ * (other != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (other == G->cVR_OffHand)), QSTR(56978, "weapons/holster0.wav"), 0.5f, G->TRUE_);
	// VRGunHaptic(other, 0.08, 75, 0.6);
	qc::VRGunHaptic(other, 0.0799999982f, 75.0f, 0.600000024f);
	// };
}

// vr_wpnholster.qc:1467
float VRTryHandOff (int ent, float xHand, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTryHandOff, 7);
	float t3 = F(77510); // (read before written on a path: the VM's slot)
	float t6 = F(81658); // (read before written on a path: the VM's slot)
	float other, anywhere, t2, t7;
	int ternary, ternary_77506;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float anywhere = weaponanygrip(ent, other) == 2;
	anywhere = QBUILTINF(qb::weaponanygrip, ent, other) == 2.0f;
	// if(!clientpref(ent, cvarh_vr_2h_handoff) ||
	t2 = !QBUILTINF(qb::clientpref, ent, G->cvarh_vr_2h_handoff);
	if (!QI(t2))
	{
		// ((xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED) && !anywhere) ||
		t3 = (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
		t3 = t3 && (!anywhere);
	}
	t2 = t2 || t3;
	if (!QI(t2))
	{
		// !(VRGet2HAiming(ent) || time - ent.last_2h_time < 0.1 || anywhere) ||
		t6 = !(!(float)((int)E(ent)->vrbits0 & (int)G->FL_MONSTER_));
		t7 = t6 != 0.0f;
		if (!QI(t7))
		{
			t7 = (G->time - E(ent)->last_2h_time) < 0.100000001f;
		}
		t6 = !((t6 || t7) || anywhere);
	}
	t2 = t2 || t6;
	if (!QI(t2))
	{
		// !VR_HandGrabUtil_IsHandGrabbing(ent, other) ||
		t6 = !(((!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand)));
	}
	t2 = t2 || t6;
	if (!QI(t2))
	{
		// !VR_Hand_Free(ent, other, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED)) // (on this gun's fore-end: yes; the flashlight's: no)
		t6 = !qc::VR_Hand_Free(ent, other, 12.0f);
	}
	if (t2 || t6)
	{
		// return FALSE;
		return 0.0f;
	}
	// dprint(sprintf("weapon: %g handed off to the %s hand%s\n", xWeapon, other == cVR_MainHand ? "main" : "off",
	if (other == G->TRUE_)
	{
		ternary = QSTR(53500, "main");
	}
	else
	{
		ternary = QSTR(53501, "off");
		// anywhere ? ", held anywhere" : ""));
	}
	if (anywhere != 0.0f)
	{
		ternary_77506 = QSTR(57263, ", held anywhere");
	}
	else
	{
		ternary_77506 = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57262, "weapon: %g handed off to the %s hand%s\n"), xWeapon, ternary, ternary_77506));
	// VRHandOffWeapon(ent, xHand);
	qc::VRHandOffWeapon(ent, xHand);
	// return TRUE;
	return G->TRUE_;
}

// vr_wpnholster.qc:1488
void VRTakeCarriedWeapon (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRTakeCarriedWeapon, 17);
	float other, flags;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float flags = VRGetEntWeaponFlags(ent, other);
	flags = (E(ent)->weaponflags * (other != G->cVR_OffHand)) + (E(ent)->weaponflags2 * (other == G->cVR_OffHand));
	// flags = VR_RevGrip_TakeCarried(ent, xHand, flags - (flags & QVR_WPNFLAG_FOREGRIP_CARRIED));
	flags = qc::VR_RevGrip_TakeCarried(ent, xHand, flags - (float)((int)flags & (int)G->VR_ATT_DAGGER_));
	// VRPassEntWeapon(ent, xHand, VRGetEntWeapon(ent, other));
	qc::VRPassEntWeapon(ent, xHand, (E(ent)->weapon * (other != G->cVR_OffHand)) + (E(ent)->weapon2 * (other == G->cVR_OffHand)));
	// VRSetEntWeaponFlags(ent, xHand, flags);
	qc::VRSetEntWeaponFlags(ent, xHand, flags);
	// VRMoveEntWeaponInst(ent, other, xHand); // (its magazine, its id)
	qc::VRMoveEntWeaponInst(ent, other, xHand);
	// VRSetHandEmpty(ent, other);
	qc::VRSetHandEmpty(ent, other);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// VR_SoundVaried(ent, VRGetHandChannel(xHand), "weapons/holster0.wav", 0.5, ATTN_NORM);
	qc::VR_SoundVaried(ent, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(56978, "weapons/holster0.wav"), 0.5f, G->TRUE_);
	// VRGunHaptic(xHand, 0.08, 75, 0.6);
	qc::VRGunHaptic(xHand, 0.0799999982f, 75.0f, 0.600000024f);
	// }
}

// vr_wpnholster.qc:1509
void VRWeightWrenchFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeightWrenchFrame, 2);
	const Ent self = game::self ();
	float t1 = F(77505); // (read before written on a path: the VM's slot)
	float bit, ternary, wid, flags, t0, t13;
	// float bit = xHand == cVR_MainHand ? VR_HANDDROP_MAIN : VR_HANDDROP_OFF;
	if (xHand == G->TRUE_)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	bit = ternary;
	// if(!(self.handdrop & bit) || self.health <= 0 || VRIsHandWeaponless(self, xHand))
	t0 = !(float)((int)self->handdrop & (int)bit);
	if (!QI(t0))
	{
		t1 = self->health <= 0.0f;
	}
	if ((t0 || t1) || ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f)
	{
		// return;
		return;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(!VRTryHandOff(self, xHand, wid, flags))
	t13 = qc::VRTryHandOff(G->self.ofs (), xHand, wid, flags);
	if (!QI(t13))
	{
		// DropWeaponInHandScaled(self, xHand, wid, flags, max(0, cvar_hget(cvarh_vr_weight_drop_velocity)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_weight_drop_velocity);
		F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
		qc::DropWeaponInHandScaled(G->self.ofs (), xHand, wid, flags, F(OFS_RETURN));
	}
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring(G->self.ofs (), xHand);
	// VRGunHaptic(xHand, 0.15, 60, 1);
	qc::VRGunHaptic(xHand, 0.150000006f, 60.0f, 1.0f);
	// sprint(self, "Too heavy for that: it is wrenched out of your hand!\n");
	qc::sprint(G->self.ofs (), QSTR(57264, "Too heavy for that: it is wrenched out of your hand!\n"));
	// dprint(sprintf("weight drop: weapon %g wrenched out of hand %g\n", wid, xHand));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57265, "weight drop: weapon %g wrenched out of hand %g\n"), wid, xHand));
	// };
}

// vr_wpnholster.qc:1533
void VRHolsterRefused (int ent, float xHand, float xHotspot, float xWeapon, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterRefused, 4);
	// vr_holster_refused++;
	G->vr_holster_refused = G->vr_holster_refused + 1.0f;
	// sprint(ent, sprintf("The %s is too big for a holster.\n", WeaponNameOf(xWeapon, xWeaponFlags)));
	I(OFS_RETURN) = qc::WeaponNameOf(xWeapon, xWeaponFlags);
	QBUILTIN(qb::sprintf, QSTR(57266, "The %s is too big for a holster.\n"), F(OFS_RETURN));
	qc::sprint(ent, QI(F(OFS_RETURN)));
	// VRHolsterHapticBuzz(ent, xHand, xHotspot);
	qc::VRHolsterHapticBuzz(ent, xHand, xHotspot);
	// dprint(sprintf("holster: weapon %g (flags %g) refused by holster %g: not holsterable\n", xWeapon, xWeaponFlags, xHotspot));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57267, "holster: weapon %g (flags %g) refused by holster %g: not hol..."), xWeapon, xWeaponFlags, xHotspot));
	// };
}

// vr_wpnholster.qc:1543
void VRHolsterHandWeapon (int ent, float xHand, float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRHolsterHandWeapon, 17);
	float t6, t9;
	// VRPutWeaponInHolster(ent, xHand, xHotspot, VRGetEntWeapon(ent, xHand), VRGetEntWeaponFlags(ent, xHand),
	t6 = (E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand));
	t9 = (E(ent)->weaponflags * (xHand != G->cVR_OffHand)) + (E(ent)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VRGetEntWeaponInst(ent, xHand));
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(ent, xHand);
	qc::VRPutWeaponInHolster(ent, xHand, xHotspot, t6, t9, QI(F(OFS_RETURN)));
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty(ent, xHand);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// };
}

// vr_wpnholster.qc:1552
void VRSwitchWeaponHands (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRSwitchWeaponHands, 22);
	float other, wflags;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float wflags = VRGetEntWeaponFlags(ent, xHand);
	wflags = (E(ent)->weaponflags * (xHand != G->cVR_OffHand)) + (E(ent)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VR_SoundVaried(ent, VRGetHandChannel(other), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried(ent, (G->FL_CLIENT_ * (other != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (other == G->cVR_OffHand)), QSTR(54237, "knight/sword2.wav"), 0.699999988f, G->TRUE_);
	// VRPassEntWeapon(ent, other, VRGetEntWeapon(ent, xHand));
	qc::VRPassEntWeapon(ent, other, (E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand)));
	// VRSetEntWeaponFlags(ent, other, wflags - (wflags & QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponFlags(ent, other, wflags - (float)((int)wflags & (int)G->VR_ATT_DAGGER_));
	// VRMoveEntWeaponInst(ent, xHand, other); // (its magazine, its id)
	qc::VRMoveEntWeaponInst(ent, xHand, other);
	// VRSetHandEmpty(ent, xHand);
	qc::VRSetHandEmpty(ent, xHand);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// };
}

// vr_wpnholster.qc:1575
float VR_FlatSwap_Passable (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwap_Passable, 2);
	float k, ternary, t0;
	bool t1;
	// float k = VR_Hand_Kind(ent, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(ent)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(ent)->vr_hold_kind_main;
	}
	k = ternary;
	// return k == VR_HOLD_NONE || k == VR_HOLD_PROP || k == VR_HOLD_TORCH || k == VR_HOLD_GRENADE || k == VR_HOLD_RAGDOLL ||
	t0 = (k == G->cVR_OffHand) || (k == G->TRUE_);
	t0 = t0 || (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (k == G->AID_LAVA_NAILS_);
	t1 = k == G->VR_ATT_DAGGER_;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (k == VR_HOLD_ROUND && VR_Carry_Held(ent, xHand).vr_hgren);
		t1 = k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ && E(qc::VR_Carry_Held(ent, xHand))->vr_hgren;
	}
	return t0 || t1;
}

// vr_wpnholster.qc:1586
float VR_FlatSwap_Give (int ent, float xHand, float xFrom, int xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwap_Give, 3);
	int t0;
	// if(xBox.carry_player == ent)
	if (E(xBox)->carry_player.ofs () == ent)
	{
		// VR_Hand_Take(ent, xHand, xBox);
		qc::VR_Hand_Take(ent, xHand, xBox);
		// portal_carry(xBox, ent, xHand, FALSE);
		QBUILTIN(qb::portal_carry, xBox, ent, xHand, G->cVR_OffHand);
		// VR_Carry_FitToHand(ent, xHand, xBox);
		qc::VR_Carry_FitToHand(ent, xHand, xBox);
		// return TRUE;
		return G->TRUE_;
	}
	// if(isragdoll(xBox))
	t0 = QI(QBUILTINF(qb::isragdoll, xBox) != 0.0f);
	if (t0)
	{
		// if(ragdollgrab(xBox, ent, xHand) == 1)
		t0 = QI(QBUILTINF(qb::ragdollgrab, xBox, ent, xHand) == 1.0f);
		if (t0)
		{
			// VR_Hand_Take(ent, xHand, xBox);
			qc::VR_Hand_Take(ent, xHand, xBox);
			// return TRUE;
			return G->TRUE_;
		}
		// if(ragdollgrab(xBox, ent, xFrom) == 1)
		t0 = QI(QBUILTINF(qb::ragdollgrab, xBox, ent, xFrom) == 1.0f);
		if (t0)
		{
			// VR_Hand_Take(ent, xFrom, xBox);
			qc::VR_Hand_Take(ent, xFrom, xBox);
			// dprint("flat swap: the limb out of the other hand's reach: kept\n");
			QBUILTIN(qb::dprint, QSTR(57268, "flat swap: the limb out of the other hand's reach: kept\n"));
			// return TRUE;
			return G->TRUE_;
		}
		// dprint(sprintf("flat swap: %s lost on the way\n", xBox.classname));
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57269, "flat swap: %s lost on the way\n"), E(xBox)->classname.bits ()));
	// return FALSE;
	return 0.0f;
}

// vr_wpnholster.qc:1616
void VR_FlatSwapHands (int ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatSwapHands, 2);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float ternary, ternary_77503, wm, wo, fm, fo, am, t0, t4, t9;
	int tm, to, im, io, oself, t5;
	// if(VR_FlatGrenade_SwapBusy(ent))
	t0 = qc::VR_FlatGrenade_SwapBusy(ent) != 0.0f;
	if (QI(t0))
	{
		// dprint("flat swap: a quick grenade on its way (to the pouch, wound up, thrown): nothing swapped\n");
		QBUILTIN(qb::dprint, QSTR(57270, "flat swap: a quick grenade on its way (to the pouch, wound u..."));
		// return;
		return;
	}
	// entity tm = VR_Carry_Held(ent, cVR_MainHand);
	tm = qc::VR_Carry_Held(ent, G->TRUE_);
	// entity to = VR_Carry_Held(ent, cVR_OffHand);
	to = qc::VR_Carry_Held(ent, G->cVR_OffHand);
	// if(!cvar_hget(cvarh_vr_flat_swap_things) && (tm != world || to != world))
	if (!qbi::cvar_hget(G->cvarh_vr_flat_swap_things) && ((tm != G->world.ofs ()) || (to != G->world.ofs ())))
	{
		// dprint("flat swap: a hand carries something: nothing swapped\n");
		QBUILTIN(qb::dprint, QSTR(57271, "flat swap: a hand carries something: nothing swapped\n"));
		// return;
		return;
	}
	// if(tm != world && tm == to)
	t1 = tm == to;
	if ((tm != G->world.ofs ()) && t1)
	{
		// dprint("flat swap: one thing in both hands: nothing swapped\n");
		QBUILTIN(qb::dprint, QSTR(57272, "flat swap: one thing in both hands: nothing swapped\n"));
		// return;
		return;
	}
	// if(!VR_FlatSwap_Passable(ent, cVR_MainHand) || !VR_FlatSwap_Passable(ent, cVR_OffHand))
	if (!qc::VR_FlatSwap_Passable(ent, G->TRUE_) || !qc::VR_FlatSwap_Passable(ent, G->cVR_OffHand))
	{
		// dprint(sprintf("flat swap: a hand is busy (main %g, off %g): nothing swapped\n", VR_Hand_Kind(ent, cVR_MainHand),
		if (I(616))
		{
			ternary = E(ent)->vr_hold_kind_off;
		}
		else
		{
			ternary = E(ent)->vr_hold_kind_main;
			// VR_Hand_Kind(ent, cVR_OffHand)));
		}
		if (I(617))
		{
			ternary_77503 = E(ent)->vr_hold_kind_off;
		}
		else
		{
			ternary_77503 = E(ent)->vr_hold_kind_main;
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57273, "flat swap: a hand is busy (main %g, off %g): nothing swapped..."), ternary, ternary_77503));
		// return;
		return;
	}
	// float wm = VRGetEntWeapon(ent, cVR_MainHand);
	t0 = E(ent)->weapon;
	wm = t0 + (E(ent)->weapon2 * 0.0f);
	// float wo = VRGetEntWeapon(ent, cVR_OffHand);
	t4 = E(ent)->weapon2;
	wo = (E(ent)->weapon * 0.0f) + t4;
	// if(wm == WID_FIST && wo == WID_FIST && tm == world && to == world)
	t5 = QI((wm == 0.0f) && (wo == 0.0f));
	t5 = QI(QF(t5) && (tm == G->world.ofs ()));
	if (QF(t5) && (to == G->world.ofs ()))
	{
		// dprint("flat swap: both hands empty\n");
		QBUILTIN(qb::dprint, QSTR(57274, "flat swap: both hands empty\n"));
		// return;
		return;
	}
	// if(tm != world)
	if (tm != G->world.ofs ())
	{
		// VR_Hand_Release(ent, cVR_MainHand, "swap");
		qc::VR_Hand_Release(ent, G->TRUE_, QSTR(57275, "swap"));
		// if(tm.carry_player != ent && isragdoll(tm))
		t5 = QI(E(tm)->carry_player.ofs () != ent);
		if (t5)
		{
			QBUILTIN(qb::isragdoll, tm);
		}
		if (QF(t5) && F(OFS_RETURN))
		{
			// ragdollrelease(ent, cVR_MainHand, '0 0 0');
			QBUILTIN(qb::ragdollrelease, ent, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// if(to != world)
	}
	if (to != G->world.ofs ())
	{
		// VR_Hand_Release(ent, cVR_OffHand, "swap");
		qc::VR_Hand_Release(ent, G->cVR_OffHand, QSTR(57275, "swap"));
		// if(to.carry_player != ent && isragdoll(to))
		t5 = QI(E(to)->carry_player.ofs () != ent);
		if (t5)
		{
			QBUILTIN(qb::isragdoll, to);
		}
		if (QF(t5) && F(OFS_RETURN))
		{
			// ragdollrelease(ent, cVR_OffHand, '0 0 0');
			QBUILTIN(qb::ragdollrelease, ent, G->cVR_OffHand, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// if(tm != world)
	}
	if (tm != G->world.ofs ())
	{
		// VR_FlatSwap_Give(ent, cVR_OffHand, cVR_MainHand, tm);
		qc::VR_FlatSwap_Give(ent, G->cVR_OffHand, G->TRUE_, tm);
	}
	// if(to != world)
	if (to != G->world.ofs ())
	{
		// VR_FlatSwap_Give(ent, cVR_MainHand, cVR_OffHand, to);
		qc::VR_FlatSwap_Give(ent, G->TRUE_, G->cVR_OffHand, to);
	}
	// if(tm != world || to != world)
	if ((tm != G->world.ofs ()) || (to != G->world.ofs ()))
	{
		// VR_FlatGrenade_HandsSwapped(ent); // (a held quick grenade's state goes with it: flatmenu4)
		qc::VR_FlatGrenade_HandsSwapped(ent);
		// VR_Carry_Held(ent, cVR_MainHand).classname, to.classname, VR_Carry_Held(ent, cVR_OffHand).classname));
		I(OFS_RETURN) = qc::VR_Carry_Held(ent, G->TRUE_);
		t5 = QI(F(OFS_RETURN));
		I(OFS_RETURN) = qc::VR_Carry_Held(ent, G->cVR_OffHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57276, "flat swap: carried main %s -> %s, off %s -> %s\n"), E(tm)->classname.bits (), E(t5)->classname.bits (), E(to)->classname.bits (), E(I(OFS_RETURN))->classname.bits ()));
	}
	// if(wm == WID_FIST && wo == WID_FIST)
	if ((wm == 0.0f) && (wo == 0.0f))
	{
		// VR_SoundVaried(ent, VRGetHandChannel(cVR_OffHand), "knight/sword2.wav", 0.4, ATTN_NORM);
		qc::VR_SoundVaried(ent, 9.0f, QSTR(54237, "knight/sword2.wav"), 0.400000006f, G->TRUE_);
		// return;
		return;
	}
	// float fm = VRGetEntWeaponFlags(ent, cVR_MainHand);
	t5 = QI(E(ent)->weaponflags);
	fm = QF(t5) + (E(ent)->weaponflags2 * 0.0f);
	// float fo = VRGetEntWeaponFlags(ent, cVR_OffHand);
	t9 = E(ent)->weaponflags2;
	fo = (E(ent)->weaponflags * 0.0f) + t9;
	// entity im = VRGetEntWeaponInst(ent, cVR_MainHand);
	im = qc::VRGetEntWeaponInst(ent, G->TRUE_);
	// entity io = VRGetEntWeaponInst(ent, cVR_OffHand);
	io = qc::VRGetEntWeaponInst(ent, G->cVR_OffHand);
	// float am = ent.attack_finished;
	am = E(ent)->attack_finished;
	// VRHandStopFiring(ent, cVR_MainHand);
	qc::VRHandStopFiring(ent, G->TRUE_);
	// VRHandStopFiring(ent, cVR_OffHand);
	qc::VRHandStopFiring(ent, G->cVR_OffHand);
	// VRPassEntWeapon(ent, cVR_MainHand, wo);
	qc::VRPassEntWeapon(ent, G->TRUE_, wo);
	// VRSetEntWeaponFlags(ent, cVR_MainHand, fo - (fo & QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponFlags(ent, G->TRUE_, fo - (float)((int)fo & (int)G->VR_ATT_DAGGER_));
	// VRSetEntWeaponInst(ent, cVR_MainHand, io);
	qc::VRSetEntWeaponInst(ent, G->TRUE_, io);
	// VRPassEntWeapon(ent, cVR_OffHand, wm);
	qc::VRPassEntWeapon(ent, G->cVR_OffHand, wm);
	// VRSetEntWeaponFlags(ent, cVR_OffHand, fm - (fm & QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::VRSetEntWeaponFlags(ent, G->cVR_OffHand, fm - (float)((int)fm & (int)G->VR_ATT_DAGGER_));
	// VRSetEntWeaponInst(ent, cVR_OffHand, im);
	qc::VRSetEntWeaponInst(ent, G->cVR_OffHand, im);
	// ent.attack_finished = ent.offhand_attack_finished;
	Ent (ent).set (&qfields::attack_finished, E(ent)->offhand_attack_finished);
	// ent.offhand_attack_finished = am;
	Ent (ent).set (&qfields::offhand_attack_finished, am);
	// VR_SoundVaried(ent, VRGetHandChannel(cVR_OffHand), "knight/sword2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried(ent, 9.0f, QSTR(54237, "knight/sword2.wav"), 0.699999988f, G->TRUE_);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = ent;
	G->self = Ent (ent);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// self = oself;
	G->self = Ent (oself);
	// dprint(sprintf("flat swap: main hand %g -> %g, off hand %g -> %g\n", wm, wo, wo, wm));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57277, "flat swap: main hand %g -> %g, off hand %g -> %g\n"), wm, wo, wo, wm));
	// };
}

// vr_wpnholster.qc:1712
void VRDrawHolsterWeapon (int ent, float xHand, float xHotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRDrawHolsterWeapon, 2);
	float wid;
	int holstered;
	// float wid = getHolsterWeapon(xHotspot);
	wid = qc::getHolsterWeapon(xHotspot);
	// entity holstered = VRGetEntHolsterWeaponInst(ent, xHotspot);
	holstered = qc::VRGetEntHolsterWeaponInst(ent, xHotspot);
	// VR_SoundVaried(ent, VRGetHandChannel(xHand), "weapons/holster0.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(ent, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(56978, "weapons/holster0.wav"), 1.0f, G->TRUE_);
	// VR_MagHolster_DrawSound(ent, xHand, xHotspot, holstered); // (bound: the chain heard too)
	qc::VR_MagHolster_DrawSound(ent, xHand, xHotspot, holstered);
	// VRPassEntWeapon(ent, xHand, wid);
	qc::VRPassEntWeapon(ent, xHand, wid);
	// VRSetEntWeaponFlags(ent, xHand, getHolsterWeaponFlags(xHotspot));
	F(OFS_RETURN) = qc::getHolsterWeaponFlags(xHotspot);
	qc::VRSetEntWeaponFlags(ent, xHand, F(OFS_RETURN));
	// if(getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE)
	F(OFS_RETURN) = qc::getWeaponMode();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// VRSetEntWeaponInst(ent, xHand, WeaponInst_Ensure(ent, holstered, wid, 0));
		I(OFS_RETURN) = qc::WeaponInst_Ensure(ent, holstered, wid, 0.0f);
		qc::VRSetEntWeaponInst(ent, xHand, QI(F(OFS_RETURN)));
		// setHolsterWeapon(xHotspot, WID_FIST);
		qc::setHolsterWeapon(xHotspot, 0.0f);
		// setHolsterWeaponModel(xHotspot, WeaponIdToModel(WID_FIST, 0 /* weaponflags ./));
		I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
		qc::setHolsterWeaponModel(xHotspot, QI(F(OFS_RETURN)));
		// setHolsterWeaponFlags(xHotspot, 0);
		qc::setHolsterWeaponFlags(xHotspot, 0.0f);
		// VRSetEntHolsterWeaponInst(ent, xHotspot, world);
		qc::VRSetEntHolsterWeaponInst(ent, xHotspot, G->world.ofs ());
		// else
		// VRSetEntWeaponInst(ent, xHand, WeaponInst_Owned(ent, wid, WeaponInst_Clone(holstered)));
	}
	else
	{
		I(OFS_RETURN) = qc::WeaponInst_Clone(holstered);
		I(OFS_RETURN) = qc::WeaponInst_Owned(ent, wid, QI(F(OFS_RETURN)));
		qc::VRSetEntWeaponInst(ent, xHand, QI(F(OFS_RETURN)));
		// W_SetCurrentAmmoFor(xHand);
	}
	qc::W_SetCurrentAmmoFor(xHand);
	// };
}

// vr_wpnholster.qc:1738
void VRLetGoAtHolster (int ent, float xHand, float xHotspot, float xWeapon, float xWeaponFlags, float xPrevGrabbing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRLetGoAtHolster, 3);
	float t0;
	// if(!WeaponIdToHolsterable(xWeapon, xWeaponFlags))
	t0 = qc::WeaponIdToHolsterable(xWeapon, xWeaponFlags);
	if (!QI(t0))
	{
		// VRHolsterRefused(ent, xHand, xHotspot, xWeapon, xWeaponFlags);
		qc::VRHolsterRefused(ent, xHand, xHotspot, xWeapon, xWeaponFlags);
		// if(getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE)
		F(OFS_RETURN) = qc::getWeaponMode();
		if (F(OFS_RETURN) == G->cVR_OffHand)
		{
			// DropWeaponInHand(ent, xHand, xWeapon, xWeaponFlags);
			qc::DropWeaponInHand(ent, xHand, xWeapon, xWeaponFlags);
		}
		// return;
		return;
	}
	// if(getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE)
	F(OFS_RETURN) = qc::getWeaponMode();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// if(getHolsterWeapon(xHotspot) == WID_FIST)
		t0 = qc::getHolsterWeapon(xHotspot) == 0.0f;
		if (QI(t0))
		{
			// VRHolsterHandWeapon(ent, xHand, xHotspot);
			qc::VRHolsterHandWeapon(ent, xHand, xHotspot);
			// else if(xPrevGrabbing)
			goto s209310;
		}
		if (!(xPrevGrabbing != 0.0f)) goto s209310;
		// sprint(ent, VRGetHolsterName(xHotspot));
		I(OFS_RETURN) = qc::VRGetHolsterName(xHotspot);
		qc::sprint(ent, QI(F(OFS_RETURN)));
		// sprint(ent, " holster is not empty.\n");
		qc::sprint(ent, QSTR(57278, " holster is not empty.\n"));
		// VRHolsterHapticBuzz(ent, xHand, xHotspot);
		qc::VRHolsterHapticBuzz(ent, xHand, xHotspot);
		// };
		return;
	}
	// else if(getWeaponMode() == QVR_WEAPONMODE_CYCLEQUICKSLOT)
	F(OFS_RETURN) = qc::getWeaponMode();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		// if(getHolsterWeapon(xHotspot) != xWeapon)
		t0 = qc::getHolsterWeapon(xHotspot) != xWeapon;
		if (QI(t0))
		{
			// WeaponInst_Clone(VRGetEntWeaponInst(ent, xHand)));
			I(OFS_RETURN) = qc::WeaponInst_Clone(QI(QF(qc::VRGetEntWeaponInst(ent, xHand))));
			qc::VRPutWeaponInHolster(ent, xHand, xHotspot, xWeapon, xWeaponFlags, QI(F(OFS_RETURN)));
		}
		// };
	}
s209310:
}

// vr_wpnholster.qc:1780
void VRWeaponLetGoDone (int ent, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRWeaponLetGoDone, 2);
	// if(xHand == cVR_MainHand) ent.stickypending &= ~2;
	if (xHand == G->TRUE_)
	{
		Ent (ent).set (&qfields::stickypending, (float)((int)E(ent)->stickypending & (int)-3.0f));
		// }
		return;
	}
	// else                      ent.stickypending &= ~1;
	Ent (ent).set (&qfields::stickypending, (float)((int)E(ent)->stickypending & (int)-2.0f));
	// }
}

// vr_wpnholster.qc:1791
void DoHandImpl (int ent, float xHand, float xWeapon, float xWeaponFlags, float xAttackFinished, float xHotspot, float xOtherAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoHandImpl, 4);
	float t58 = F(77575); // (read before written on a path: the VM's slot)
	float letGo, handGrabbing, handPrevGrabbing, otherHandGrabbing, handWeaponless, handEmpty, otherHandEmpty, triggerPressed, startedHandGrabbing, handReloadFlicking, carried, t3, t13, t14, t25, t26, t36, t40, t53, t59;
	// float letGo = VRWeaponLetGo(ent, xHand, xWeapon);
	letGo = qc::VRWeaponLetGo(ent, xHand, xWeapon);
	// float handGrabbing = VR_HandGrabUtil_IsHandGrabbing(ent, xHand);
	handGrabbing = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// float handPrevGrabbing = VR_HandGrabUtil_IsHandPrevGrabbing(ent, xHand);
	handPrevGrabbing = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand));
	// float otherHandGrabbing = VR_HandGrabUtil_IsHandGrabbing(ent, VRGetOtherHand(xHand));
	t3 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	otherHandGrabbing = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->FL_CLIENT_))) * (t3 != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (t3 == G->cVR_OffHand));
	// float handWeaponless = VRIsHandWeaponless(ent, xHand);
	handWeaponless = ((E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	// float handEmpty = VR_Hand_Free(ent, xHand, VR_HANDFREE_LOCKED);
	handEmpty = qc::VR_Hand_Free(ent, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// float otherHandEmpty = VRIsHandEmpty(ent, VRGetOtherHand(xHand));
	otherHandEmpty = qc::VRIsHandEmpty(ent, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	// float triggerPressed = VRGetEntFireButtonPressed(ent, xHand);
	triggerPressed = (E(ent)->button0 * (xHand != G->cVR_OffHand)) + (E(ent)->button3 * (xHand == G->cVR_OffHand));
	// float startedHandGrabbing = VR_HandGrabUtil_StartedHandGrabbing(ent, xHand);
	startedHandGrabbing = qc::VR_HandGrabUtil_StartedHandGrabbing(ent, xHand);
	// float handReloadFlicking = VR_HandGrabUtil_IsHandReloadFlicking(ent, xHand);
	t14 = (float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	handReloadFlicking = ((!(!t14)) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))) * (xHand == G->cVR_OffHand));
	// if(!deathmatch && time < ent.vr_readytime)
	t13 = !G->deathmatch;
	if (QI(t13))
	{
		t14 = G->time < E(ent)->vr_readytime;
	}
	if (t13 && t14)
	{
		// return;
		return;
	}
	// float carried = !handWeaponless && (xWeaponFlags & QVR_WPNFLAG_FOREGRIP_CARRIED);
	carried = (!handWeaponless) && (float)((int)xWeaponFlags & (int)G->VR_ATT_DAGGER_);
	// if(VRIsEntHandReloadingBit(ent, xHand) && !carried)
	t25 = ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(ent)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))) * (xHand == G->cVR_OffHand));
	if (t25 && (!carried))
	{
		// VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
		qc::VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
	}
	// if(isHolsterHotspot(xHotspot))
	if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (xHotspot != G->AID_PLASMA_)) != 0.0f)
	{
		// VRSetHolsterHovered(ent, xHotspot, TRUE);
		qc::VRSetHolsterHovered(ent, xHotspot, G->TRUE_);
	}
	// if(!handWeaponless && letGo)
	if ((!handWeaponless) && letGo)
	{
		// VRWeaponLetGoDone(ent, xHand);
		qc::VRWeaponLetGoDone(ent, xHand);
		// if(VRTryHandOff(ent, xHand, xWeapon, xWeaponFlags))
		t26 = qc::VRTryHandOff(ent, xHand, xWeapon, xWeaponFlags) != 0.0f;
		if (QI(t26))
		{
			// else if(VRLetGoDropsAt(xHotspot))
		}
		else
		{
			t26 = qc::VRLetGoDropsAt(xHotspot) != 0.0f;
			if (QI(t26))
			{
				// DropWeaponInHand(ent, xHand, xWeapon, xWeaponFlags);
				qc::DropWeaponInHand(ent, xHand, xWeapon, xWeaponFlags);
				// else if(isHolsterHotspot(xHotspot))
			}
			else if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (xHotspot != G->AID_PLASMA_)) != 0.0f)
			{
				// VRLetGoAtHolster(ent, xHand, xHotspot, xWeapon, xWeaponFlags, handPrevGrabbing);
				qc::VRLetGoAtHolster(ent, xHand, xHotspot, xWeapon, xWeaponFlags, handPrevGrabbing);
				// else if(xHotspot == QVR_HS_HAND_SWITCH)
			}
			else if (xHotspot == G->AID_PLASMA_)
			{
				// if(otherHandGrabbing && otherHandEmpty && time >= xOtherAttackFinished)
				if ((otherHandGrabbing && otherHandEmpty) && (G->time >= xOtherAttackFinished))
				{
					// VRSwitchWeaponHands(ent, xHand);
					qc::VRSwitchWeaponHands(ent, xHand);
				}
				// if(VRGetEntWeapon(ent, xHand) != xWeapon)
			}
		}
		if (!(((E(ent)->weapon * (xHand != G->cVR_OffHand)) + (E(ent)->weapon2 * (xHand == G->cVR_OffHand))) != xWeapon)) goto s209677;
		// VRHandStopFiring(ent, xHand);
		qc::VRHandStopFiring(ent, xHand);
		// }
		return;
	}
	// else if(!handWeaponless && !letGo) // holding it: gripping, or (vr_weapon_grip_mode 1) not let go of
	if ((!handWeaponless) && (!letGo))
	{
		// if(isHolsterHotspot(xHotspot))
		if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (xHotspot != G->AID_PLASMA_)) != 0.0f)
		{
			// if(getHolsterWeapon(xHotspot) == WID_FIST && time >= xAttackFinished)
			t36 = qc::getHolsterWeapon(xHotspot) == 0.0f;
			if (t36 && (G->time >= xAttackFinished))
			{
				// VRHolsterHaptic(ent, xHand, xHotspot);
				qc::VRHolsterHaptic(ent, xHand, xHotspot);
			}
			// if(VRIsWeaponReloadingEnabledFor(ent, xHand) && isReloadHolsterHotspot(xHotspot, xWeapon, VRGetEntWeaponInst(ent, xHand)) && !carried)
			t36 = qc::VRIsWeaponReloadingEnabledFor(ent, xHand);
			if (t36 != 0.0f)
			{
				I(OFS_RETURN) = qc::VRGetEntWeaponInst(ent, xHand);
				F(OFS_RETURN) = qc::isReloadHolsterHotspot(xHotspot, xWeapon, QI(F(OFS_RETURN)));
			}
			if (!((t36 && F(OFS_RETURN)) && (!carried))) goto s209677;
			// VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
			qc::VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
			// else if(handReloadFlicking && !carried)
			goto s209677;
		}
		if (!(handReloadFlicking && (!carried))) goto s209677;
		// if(VRIsWeaponReloadingEnabledFor(ent, xHand) && VRIsWeaponReloadFlickingEnabledFor(ent, xHand))
		t36 = qc::VRIsWeaponReloadingEnabledFor(ent, xHand);
		if (t36 != 0.0f)
		{
			F(OFS_RETURN) = qc::VRIsWeaponReloadFlickingEnabledFor(ent, xHand);
		}
		if (!(t36 && F(OFS_RETURN))) goto s209677;
		// VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
		qc::VRTryReloadWeapon(ent, xHand, xWeapon, xWeaponFlags);
		// }
		return;
	}
	// else if(handEmpty && startedHandGrabbing && xHotspot == QVR_HS_CARRIED_GRIP &&
	t36 = (handEmpty && startedHandGrabbing) && (xHotspot == G->MOVETYPE_BOUNCE_);
	if (QI(t36))
	{
		// VRIsHandCarryingByForegrip(ent, VRGetOtherHand(xHand)))
		t40 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		t58 = (((E(ent)->weapon * (t40 != G->cVR_OffHand)) + (E(ent)->weapon2 * (t40 == G->cVR_OffHand))) != 0.0f) * (!(!(float)((int)((E(ent)->weaponflags * (t40 != G->cVR_OffHand)) + (E(ent)->weaponflags2 * (t40 == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_)));
	}
	if (t36 && t58)
	{
		// VRTakeCarriedWeapon(ent, xHand);
		qc::VRTakeCarriedWeapon(ent, xHand);
		// }
		return;
	}
	// else if(handEmpty && triggerPressed)
	if (handEmpty && triggerPressed)
	{
		// }
		return;
	}
	// else if(handEmpty && !handGrabbing)
	if (handEmpty && (!handGrabbing))
	{
		// if(isHolsterHotspot(xHotspot))
		if (!((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (xHotspot != G->AID_PLASMA_)) != 0.0f)) goto s209677;
		// if(getHolsterWeapon(xHotspot) != WID_FIST)
		t53 = qc::getHolsterWeapon(xHotspot) != 0.0f;
		if (!QI(t53)) goto s209677;
		// VRHolsterHaptic(ent, xHand, xHotspot);
		qc::VRHolsterHaptic(ent, xHand, xHotspot);
		// }
		return;
	}
	// else if(handEmpty && startedHandGrabbing)
	if (handEmpty && startedHandGrabbing)
	{
		// if(xHotspot == QVR_HS_NONE ||
		// xHotspot == QVR_HS_CARRIED_GRIP ||
		t53 = (xHotspot == G->cVR_OffHand) || (xHotspot == G->MOVETYPE_BOUNCE_);
		// xHotspot == QVR_HS_OFFHAND_2H_GRAB ||
		t53 = t53 || (xHotspot == G->TRUE_);
		// xHotspot == QVR_HS_MAINHAND_2H_GRAB ||
		t53 = t53 || (xHotspot == G->VR_ATT_DAGGER_);
		// xHotspot == QVR_HS_HAND_SWITCH ||
		t53 = t53 || (xHotspot == G->AID_PLASMA_);
		// xHotspot == QVR_HS_GRENADE_POUCH || // (a grenade from the pouch: VR_HandGrenade_HandFrame)
		t53 = t53 || (xHotspot == G->IID_WETSUIT_);
		// xHotspot == QVR_HS_AMMO_POUCH)      // (a round from the ammo pouch: VR_Reload_HandFrame)
		if (t53 || (xHotspot == G->IID_EMPATHY_SHIELDS_))
		{
			// }
			return;
		}
		// else if(isHolsterHotspot(xHotspot))
		if ((((xHotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (xHotspot <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) * (xHotspot != G->AID_PLASMA_)) != 0.0f)
		{
			// if(getHolsterWeapon(xHotspot) != WID_FIST)
			t59 = qc::getHolsterWeapon(xHotspot) != 0.0f;
			if (QI(t59))
			{
				// VRDrawHolsterWeapon(ent, xHand, xHotspot);
				qc::VRDrawHolsterWeapon(ent, xHand, xHotspot);
			}
			// }
		}
	}
s209677:
}

// vr_wpnholster.qc:1939
void W_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Frame, 3);
	// if(self.impulse)
	if (E(G->self)->impulse != 0.0f)
	{
		// ImpulseCommands();
		qc::ImpulseCommands();
	}
	// VR_Skewer_Frame(); // (the gibs on the hands' blades: vr_skewer.qc)
	qc::VR_Skewer_Frame();
	// VR_Carry_TwoHandFrame();
	qc::VR_Carry_TwoHandFrame();
	// VR_Carry_HandFrame(cVR_MainHand);
	qc::VR_Carry_HandFrame(G->TRUE_);
	// VR_Carry_HandFrame(cVR_OffHand);
	qc::VR_Carry_HandFrame(G->cVR_OffHand);
	// VR_Carry_ItemsFrame(); // (the hands carrying a thing to put away: their zones larger, STAT_QVR_CARRYITEM)
	qc::VR_Carry_ItemsFrame();
	// VR_WallTorch_HandFrame(cVR_MainHand); // a torch gripped on its wall pulled out (vr_walltorch.qc)
	qc::VR_WallTorch_HandFrame(G->TRUE_);
	// VR_WallTorch_HandFrame(cVR_OffHand);
	qc::VR_WallTorch_HandFrame(G->cVR_OffHand);
#ifdef QVR_TESTS
	// VR_AI_TestFrame();
	qc::VR_AI_TestFrame();
	// VR_WallTorch_TestShot(); // vr_test_walltorch_shot: a wall torch shot off its wall (vr_walltorch.qc)
	qc::VR_WallTorch_TestShot();
#endif
	// VR_HandGrenade_HandFrame(cVR_MainHand); // a grenade taken from the pouch at the small of the back (vr_grenade.qc)
	qc::VR_HandGrenade_HandFrame(G->TRUE_);
	// VR_HandGrenade_HandFrame(cVR_OffHand);
	qc::VR_HandGrenade_HandFrame(G->cVR_OffHand);
	// VR_Reload_PlayerFrame(); // what the ammo pouch gives and shows (vr_reload.qc)
	qc::VR_Reload_PlayerFrame();
	// VR_Reload_HandFrame(cVR_MainHand); // a round taken from the ammo pouch on the belt (vr_reload.qc)
	qc::VR_Reload_HandFrame(G->TRUE_);
	// VR_Reload_HandFrame(cVR_OffHand);
	qc::VR_Reload_HandFrame(G->cVR_OffHand);
	// VR_RevGrip_HandFrame(cVR_MainHand); // a sword's or dagger's eject button flips its grip, blade down (vr_revgrip.qc)
	qc::VR_RevGrip_HandFrame(G->TRUE_);
	// VR_RevGrip_HandFrame(cVR_OffHand);
	qc::VR_RevGrip_HandFrame(G->cVR_OffHand);
	// VR_FlatDual_Frame(); // flat-screen play's dual reload: one gun holstered while the free hand reloads the other (vr_flatdualreload.qc)
	qc::VR_FlatDual_Frame();
	// VR_FlatReload_HandFrame(cVR_MainHand); // flat-screen play's reload: R, the empty clip, the trip to the hip (vr_flatreload.qc)
	qc::VR_FlatReload_HandFrame(G->TRUE_);
	// VR_FlatReload_HandFrame(cVR_OffHand);
	qc::VR_FlatReload_HandFrame(G->cVR_OffHand);
	// VR_FlatGrenade_Frame(); // flat-screen play's quick grenade: G, the pouch, the arming, the wind-up and the throw (vr_flatgrenade.qc)
	qc::VR_FlatGrenade_Frame();
	// VR_FlatThrow_Frame(); // flat-screen play's throw/drop key: B's tap-drop and wind-up throw (vr_flatgrenade.qc)
	qc::VR_FlatThrow_Frame();
	// VR_FlatGrab_Frame();  // flat-screen play's Grab / Pull key: H's carried/ragdoll hold sync (vr_flatgrab.qc)
	qc::VR_FlatGrab_Frame();
	// UpdateHolsterHover(self);
	qc::UpdateHolsterHover(G->self.ofs ());
	// if(VRGet2HAiming(self))
	if (!((!(float)((int)E(G->self)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
	{
		// self.last_2h_time = time;
		game::self ().set (&qfields::last_2h_time, G->time);
	}
	// VRWeightWrenchFrame(cVR_MainHand);
	qc::VRWeightWrenchFrame(G->TRUE_);
	// VRWeightWrenchFrame(cVR_OffHand);
	qc::VRWeightWrenchFrame(G->cVR_OffHand);
	// self.offhand_attack_finished, self.offhand_hotspot, self.attack_finished);
	qc::DoHandImpl(G->self.ofs (), G->cVR_OffHand, E(G->self)->weapon2, E(G->self)->weaponflags2, E(G->self)->offhand_attack_finished, E(G->self)->offhand_hotspot, E(G->self)->attack_finished);
	// self.attack_finished, self.mainhand_hotspot, self.offhand_attack_finished);
	qc::DoHandImpl(G->self.ofs (), G->TRUE_, E(G->self)->weapon, E(G->self)->weaponflags, E(G->self)->attack_finished, E(G->self)->mainhand_hotspot, E(G->self)->offhand_attack_finished);
	// W_Frame_Forcegrab();
	qc::W_Frame_Forcegrab();
	// VR_MagHolster_Frame(); // magnetic holsters: binds, and the bound weapons' way home (vr_magholster.qc)
	qc::VR_MagHolster_Frame();
	// }
}

// vr_wpnholster.qc:2001
void SuperDamageSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SuperDamageSound, 3);
	// VR_QuadSound(self, "a shot");
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = QSTR(57279, "a shot");
	QCPP_CALL(209750, 2, qct::VR_QuadSound);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void getHolsterWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::getHolsterWeapon (F(OFS_PARM0));
}
void setHolsterWeapon ()
{
	float *const qg = qcvm->globals;
	qc::setHolsterWeapon (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void setHolsterWeaponModel ()
{
	float *const qg = qcvm->globals;
	qc::setHolsterWeaponModel (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void getHolsterWeaponFlags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::getHolsterWeaponFlags (F(OFS_PARM0));
}
void setHolsterWeaponFlags ()
{
	float *const qg = qcvm->globals;
	qc::setHolsterWeaponFlags (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void isReloadHolsterHotspot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::isReloadHolsterHotspot (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void forcegrabbable_think_impl ()
{
	float *const qg = qcvm->globals;
	qc::forcegrabbable_think_impl ();
	QCPP_DONEG();
}
void forcegrabbable_think ()
{
	float *const qg = qcvm->globals;
	qc::forcegrabbable_think ();
	QCPP_DONEG();
}
void wpnthrow_think ()
{
	float *const qg = qcvm->globals;
	qc::wpnthrow_think ();
	QCPP_DONEG();
}
void forcegrabbable_touch ()
{
	float *const qg = qcvm->globals;
	qc::forcegrabbable_touch ();
	QCPP_DONEG();
}
void wpnthrow_touch ()
{
	float *const qg = qcvm->globals;
	qc::wpnthrow_touch ();
	QCPP_DONEG();
}
void wpnthrow_handtouch_impl ()
{
	float *const qg = qcvm->globals;
	qc::wpnthrow_handtouch_impl (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void wpnthrow_midair_catch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::wpnthrow_midair_catch (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void wpnthrow_handtouch_ent_hand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::wpnthrow_handtouch_ent_hand (I(OFS_PARM0), F(OFS_PARM1));
}
void wpnthrow_handtouch_ent ()
{
	float *const qg = qcvm->globals;
	qc::wpnthrow_handtouch_ent (I(OFS_PARM0));
	QCPP_DONEG();
}
void wpnthrow_handtouch ()
{
	float *const qg = qcvm->globals;
	qc::wpnthrow_handtouch ();
	QCPP_DONEG();
}
void VRGetHolsterName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VRGetHolsterName (F(OFS_PARM0));
}
void VRIsHolsterHovered ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsHolsterHovered (I(OFS_PARM0), F(OFS_PARM1));
}
void VRSetHolsterHovered ()
{
	float *const qg = qcvm->globals;
	qc::VRSetHolsterHovered (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRIsHolsterPrevHovered ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRIsHolsterPrevHovered (I(OFS_PARM0), F(OFS_PARM1));
}
void UpdateHolsterHover ()
{
	float *const qg = qcvm->globals;
	qc::UpdateHolsterHover (I(OFS_PARM0));
	QCPP_DONEG();
}
void VRHolsterHaptic ()
{
	float *const qg = qcvm->globals;
	qc::VRHolsterHaptic (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRHolsterHapticBuzz ()
{
	float *const qg = qcvm->globals;
	qc::VRHolsterHapticBuzz (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void SetThrownWeaponMetalNoiseOnTouch ()
{
	float *const qg = qcvm->globals;
	qc::SetThrownWeaponMetalNoiseOnTouch (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void GetThrownWeaponMetalNoiseOnTouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::GetThrownWeaponMetalNoiseOnTouch (I(OFS_PARM0));
}
void SetThrownWeaponDisappearOnHit ()
{
	float *const qg = qcvm->globals;
	qc::SetThrownWeaponDisappearOnHit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void GetThrownWeaponDisappearOnHit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::GetThrownWeaponDisappearOnHit (I(OFS_PARM0));
}
void SetThrownWeaponDealDamage ()
{
	float *const qg = qcvm->globals;
	qc::SetThrownWeaponDealDamage (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void GetThrownWeaponDealDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::GetThrownWeaponDealDamage (I(OFS_PARM0));
}
void SetThrownWeaponBaseDamage ()
{
	float *const qg = qcvm->globals;
	qc::SetThrownWeaponBaseDamage (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void GetThrownWeaponBaseDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::GetThrownWeaponBaseDamage (I(OFS_PARM0));
}
void SetThrownWeaponTimeout ()
{
	float *const qg = qcvm->globals;
	qc::SetThrownWeaponTimeout (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void GetThrownWeaponTimeout ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::GetThrownWeaponTimeout (I(OFS_PARM0));
}
void MakeGrabbable ()
{
	float *const qg = qcvm->globals;
	qc::MakeGrabbable (I(OFS_PARM0));
	QCPP_DONEG();
}
void LegacyThrowVelocity ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::LegacyThrowVelocity (F(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void LegacyThrowSpin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::LegacyThrowSpin (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VRMetersToUnits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRMetersToUnits ();
}
void VR_Throw_Gravity ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_Gravity ();
}
void VR_Throw_GravityScale ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_GravityScale ();
}
void VR_Throw_DmgSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_DmgSpeed ();
}
void randomVec ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::randomVec (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void CreateWeaponDrop ()
{
	float *const qg = qcvm->globals;
	qc::CreateWeaponDrop (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void VR_DeathDropOf ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DeathDropOf (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), F(OFS_PARM4));
}
void VR_DeathDrops ()
{
	float *const qg = qcvm->globals;
	qc::VR_DeathDrops (I(OFS_PARM0));
	QCPP_DONEG();
}
void CreateAmmoBoxWeaponDrop ()
{
	float *const qg = qcvm->globals;
	qc::CreateAmmoBoxWeaponDrop (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void getWeaponMode ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::getWeaponMode ();
}
void VRAngleBetween ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRAngleBetween (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VRThrowAssist ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRThrowAssist (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void VRThrowSpinCapped ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VRThrowSpinCapped (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Throw_WeaponVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_WeaponVel (F(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4));
	QSETV(OFS_RETURN, r);
}
void DropWeaponInHandScaled ()
{
	float *const qg = qcvm->globals;
	qc::DropWeaponInHandScaled (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void DropWeaponInHand ()
{
	float *const qg = qcvm->globals;
	qc::DropWeaponInHand (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VRPutWeaponInHolster ()
{
	float *const qg = qcvm->globals;
	qc::VRPutWeaponInHolster (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void VRReloadWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRReloadWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VRUnloadWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRUnloadWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VRTryReloadWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRTryReloadWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VRTryUnloadWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRTryUnloadWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VRWeaponLoadProtected ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRWeaponLoadProtected (I(OFS_PARM0), F(OFS_PARM1));
}
void VRWeaponGivenHeld ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRWeaponGivenHeld (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Scene_HoldGiven ()
{
	float *const qg = qcvm->globals;
	qc::VR_Scene_HoldGiven (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRWeaponLetGo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRWeaponLetGo (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VRLetGoDropsAt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRLetGoDropsAt (F(OFS_PARM0));
}
void VRWeaponLeavingHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRWeaponLeavingHand (I(OFS_PARM0), F(OFS_PARM1));
}
void VRHandStopFiring ()
{
	float *const qg = qcvm->globals;
	qc::VRHandStopFiring (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRHandOffWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRHandOffWeapon (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRTryHandOff ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRTryHandOff (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VRTakeCarriedWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRTakeCarriedWeapon (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VRWeightWrenchFrame ()
{
	float *const qg = qcvm->globals;
	qc::VRWeightWrenchFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VRHolsterRefused ()
{
	float *const qg = qcvm->globals;
	qc::VRHolsterRefused (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VRHolsterHandWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRHolsterHandWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRSwitchWeaponHands ()
{
	float *const qg = qcvm->globals;
	qc::VRSwitchWeaponHands (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlatSwap_Passable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatSwap_Passable (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FlatSwap_Give ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlatSwap_Give (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
}
void VR_FlatSwapHands ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatSwapHands (I(OFS_PARM0));
	QCPP_DONEG();
}
void VRDrawHolsterWeapon ()
{
	float *const qg = qcvm->globals;
	qc::VRDrawHolsterWeapon (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VRLetGoAtHolster ()
{
	float *const qg = qcvm->globals;
	qc::VRLetGoAtHolster (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void VRWeaponLetGoDone ()
{
	float *const qg = qcvm->globals;
	qc::VRWeaponLetGoDone (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DoHandImpl ()
{
	float *const qg = qcvm->globals;
	qc::DoHandImpl (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	QCPP_DONEG();
}
void W_Frame ()
{
	float *const qg = qcvm->globals;
	qc::W_Frame ();
	QCPP_DONEG();
}
void SuperDamageSound ()
{
	float *const qg = qcvm->globals;
	qc::SuperDamageSound ();
	QCPP_DONEG();
}
} // namespace qct
