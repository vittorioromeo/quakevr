// vr_wpnforcegrab.cpp -- the game code of QuakeC's vr_wpnforcegrab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_wpnforcegrab.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int movetype = 8;
constexpr int avelocity = 22;
constexpr int velocity_z = 18;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
namespace qb
{
constexpr int modelcentre = 206;
constexpr int forcegrabpoint = 74;
constexpr int isragdoll = 149;
constexpr int propvalue = 118;
constexpr int makeforward = 200;
constexpr int findportalcone = 256;
constexpr int portal_pullimage = 257;
constexpr int traceline = 15;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int setorigin = 3;
constexpr int ftos = 23;
constexpr int catchblend = 73;
constexpr int tracebox = 208;
constexpr int portal_pulltarget = 258;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Forcegrab_GetTarget = 955;
constexpr int VR_Forcegrab_Set = 956;
constexpr int VR_Forcegrab_IsHandBusy = 957;
constexpr int VR_Hand_Free = 958;
constexpr int VR_Forcegrab_IsPulling = 959;
constexpr int VR_Forcegrab_WaitsForRelease = 960;
constexpr int VR_Forcegrab_SetPulled = 961;
constexpr int VR_Forcegrab_Reset = 962;
constexpr int VR_Forcegrab_Centre = 963;
constexpr int VR_Forcegrab_GrabPoint = 964;
constexpr int VR_Weapon_Spent = 965;
constexpr int VR_EnemyGun_DepletedSkipped = 966;
constexpr int VR_Forcegrab_IsEligible = 967;
constexpr int VR_Forcegrab_FindTarget = 968;
constexpr int VR_Forcegrab_FindTargetAlong = 969;
constexpr int VR_Forcegrab_Flicked = 970;
constexpr int VR_Forcegrab_Restore = 971;
constexpr int VR_Forcegrab_FlatFree = 972;
constexpr int VR_Forcegrab_FlatGrab = 973;
constexpr int VR_Forcegrab_FlatPreview = 974;
constexpr int VR_Forcegrab_FlatDropHand = 975;
constexpr int VR_Forcegrab_FlatDrop = 976;
constexpr int VR_Forcegrab_CanCatch = 977;
constexpr int VR_Forcegrab_Distances = 978;
constexpr int VR_Forcegrab_Catch = 979;
constexpr int VR_Forcegrab_Miss = 980;
constexpr int VR_Forcegrab_FlightThink = 981;
constexpr int VR_Forcegrab_Launch = 982;
constexpr int VR_Forcegrab_PortalTest = 983;
constexpr int VR_Forcegrab_HandFrame = 984;
constexpr int W_Frame_Forcegrab = 985;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_wpnforcegrab.qc:42
int VR_Forcegrab_GetTarget (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_GetTarget, 2);
	const Ent self = game::self ();
	// if(xHand == cVR_OffHand) return self.offhand_fgtarget;
	if (xHand == G->cVR_OffHand)
	{
		return self->offhand_fgtarget.ofs ();
	}
	// return self.mainhand_fgtarget;
	return self->mainhand_fgtarget.ofs ();
}

// vr_wpnforcegrab.qc:48
void VR_Forcegrab_Set (float xHand, int xTarget, float xLocked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Set, 2);
	const Ent self = game::self ();
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhand_fgtarget = xTarget;
		self.set (&qfields::offhand_fgtarget, Ent (xTarget));
		// self.offhand_fglocked = xLocked;
		self.set (&qfields::offhand_fglocked, xLocked);
		// }
		return;
	}
	// self.mainhand_fgtarget = xTarget;
	self.set (&qfields::mainhand_fgtarget, Ent (xTarget));
	// self.mainhand_fglocked = xLocked;
	self.set (&qfields::mainhand_fglocked, xLocked);
	// }
}

// vr_wpnforcegrab.qc:63
float VR_Forcegrab_IsHandBusy (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsHandBusy, 2);
	// if(xHand == cVR_OffHand) return xPlayer.offhand_fglocked;
	if (xHand == G->cVR_OffHand)
	{
		return E(xPlayer)->offhand_fglocked;
	}
	// return xPlayer.mainhand_fglocked;
	return E(xPlayer)->mainhand_fglocked;
}

// vr_wpnforcegrab.qc:78
float VR_Hand_Free (int xPlayer, float xHand, float xAllow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Free, 3);
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float k, ternary, t0;
	bool t2;
	// if(!VRIsHandEmpty(xPlayer, xHand))
	t0 = qc::VRIsHandEmpty(xPlayer, xHand);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float k = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(xPlayer)->vr_hold_kind_main;
	}
	k = ternary;
	// if(k != VR_HOLD_NONE && !(xAllow & VR_HANDFREE_BUSY) && !((xAllow & VR_HANDFREE_FOE) && k == VR_HOLD_FOE) &&
	t0 = k != G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = !(float)((int)xAllow & (int)G->TRUE_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)xAllow & (int)G->VR_ATT_DAGGER_);
		t1 = !(t1 && (k == G->QVR_HS_RIGHT_HIP_HOLSTER_));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// !((xAllow & VR_HANDFREE_GUNGRIP) && (k == VR_HOLD_SSGGRIP || k == VR_HOLD_MAGREHOLD)))
		t1 = (float)((int)xAllow & (int)G->FL_CLIENT_);
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = (k == G->FL_CLIENT_) || (k == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return (xAllow & VR_HANDFREE_LOCKED) || !VR_Forcegrab_IsHandBusy(xPlayer, xHand);
	t0 = (float)((int)xAllow & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = !qc::VR_Forcegrab_IsHandBusy(xPlayer, xHand);
	}
	return t0 || t1;
}

// vr_wpnforcegrab.qc:95
float VR_Forcegrab_IsPulling (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsPulling, 3);
	const Ent self = game::self ();
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float t0;
	int pulled;
	// entity pulled = self.mainhand_fgpulled;
	pulled = self->mainhand_fgpulled.ofs ();
	// if(xHand == cVR_OffHand) pulled = self.offhand_fgpulled;
	if (xHand == G->cVR_OffHand)
	{
		pulled = self->offhand_fgpulled.ofs ();
	}
	// return pulled != world && pulled.fg_state == 1 && pulled.fg_player == self && pulled.fg_hand == xHand;
	t0 = pulled != G->world.ofs ();
	if (QI(t0))
	{
		t1 = E(pulled)->fg_state == 1.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(pulled)->fg_player == G->self;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(pulled)->fg_hand == xHand;
	}
	return t0 && t1;
}

// vr_wpnforcegrab.qc:102
float VR_Forcegrab_WaitsForRelease (float xHand, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_WaitsForRelease, 3);
	const Ent self = game::self ();
	float wait;
	// float wait = self.mainhand_fgrearm;
	wait = self->mainhand_fgrearm;
	// if(xHand == cVR_OffHand) wait = self.offhand_fgrearm;
	if (xHand == G->cVR_OffHand)
	{
		wait = self->offhand_fgrearm;
	}
	// if(wait && !xTrigger)
	if (wait && (!xTrigger))
	{
		// wait = FALSE;
		wait = G->cVR_OffHand;
		// if(xHand == cVR_OffHand) self.offhand_fgrearm = FALSE;
		if (xHand == G->cVR_OffHand)
		{
			self.set (&qfields::offhand_fgrearm, 0.0f);
			// return wait;
			return wait;
		}
		// else                     self.mainhand_fgrearm = FALSE;
		self.set (&qfields::mainhand_fgrearm, 0.0f);
	}
	// return wait;
	return wait;
}

// vr_wpnforcegrab.qc:115
void VR_Forcegrab_SetPulled (float xHand, int xPulled)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_SetPulled, 2);
	const Ent self = game::self ();
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhand_fgpulled = xPulled;
		self.set (&qfields::offhand_fgpulled, Ent (xPulled));
		// self.offhand_fgrearm = TRUE;
		self.set (&qfields::offhand_fgrearm, G->TRUE_);
		// }
		return;
	}
	// self.mainhand_fgpulled = xPulled;
	self.set (&qfields::mainhand_fgpulled, Ent (xPulled));
	// self.mainhand_fgrearm = TRUE;
	self.set (&qfields::mainhand_fgrearm, G->TRUE_);
	// }
}

// vr_wpnforcegrab.qc:129
void VR_Forcegrab_Reset (int xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Reset, 17);
	// xPlayer.offhand_fgtarget = world;
	Ent (xPlayer).set (&qfields::offhand_fgtarget, G->world);
	// xPlayer.offhand_fglocked = FALSE;
	Ent (xPlayer).set (&qfields::offhand_fglocked, 0.0f);
	// xPlayer.mainhand_fgtarget = world;
	Ent (xPlayer).set (&qfields::mainhand_fgtarget, G->world);
	// xPlayer.mainhand_fglocked = FALSE;
	Ent (xPlayer).set (&qfields::mainhand_fglocked, 0.0f);
	// xPlayer.offhand_fgpulled = world;
	Ent (xPlayer).set (&qfields::offhand_fgpulled, G->world);
	// xPlayer.mainhand_fgpulled = world;
	Ent (xPlayer).set (&qfields::mainhand_fgpulled, G->world);
	// xPlayer.offhand_fgrearm = FALSE;
	Ent (xPlayer).set (&qfields::offhand_fgrearm, 0.0f);
	// xPlayer.mainhand_fgrearm = FALSE;
	Ent (xPlayer).set (&qfields::mainhand_fgrearm, 0.0f);
	// }
}

// vr_wpnforcegrab.qc:147
glm::vec3 VR_Forcegrab_Centre (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Centre, 2);
	// return modelcentre(e);
	return QBUILTINV(qb::modelcentre, e);
}

// vr_wpnforcegrab.qc:154
glm::vec3 VR_Forcegrab_GrabPoint (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_GrabPoint, 2);
	// return forcegrabpoint(e);
	return QBUILTINV(qb::forcegrabpoint, e);
}

// vr_wpnforcegrab.qc:169
float VR_Weapon_Spent (float xWid, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weapon_Spent, 2);
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float t0;
	// if(xInst == world || !(VR_IsEnemyGun(xWid) || xWid == WID_CHAINSAW || xWid == WID_FLAREGUN)) // (the flare gun: both flares out)
	t0 = xInst == G->world.ofs ();
	if (!QI(t0))
	{
		t1 = qc::VR_IsEnemyGun(xWid);
		t1 = t1 || (xWid == 14.0f);
		t1 = !(t1 || (xWid == 30.0f));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xInst.wi_clip <= 0;
	return E(xInst)->wi_clip <= 0.0f;
}

// vr_wpnforcegrab.qc:183
float VR_EnemyGun_DepletedSkipped (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_DepletedSkipped, 3);
	float t0;
	bool t1;
	// return (e.vr_depleted || VR_Reload_MagEmpty(e)) && !cvar_hget(cvarh_vr_enemy_weapon_depleted_loot);
	t0 = E(e)->vr_depleted;
	t1 = t0 != 0.0f;
	if (!t1)
	{
		F(OFS_RETURN) = qc::VR_Reload_MagEmpty(e);
	}
	t0 = t0 || F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_enemy_weapon_depleted_loot);
	}
	return t0 && t1;
}

// vr_wpnforcegrab.qc:188
float VR_Forcegrab_IsEligible (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsEligible, 3);
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float dropped;
	int t2 = I(78244); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.model == string_null || e.fg_state != 0 || e == world || VR_AxeStick_Tugging(e) || VR_Embed_Held(e))
	t0 = QI(QCPP_SEQ(E(e)->model, G->string_null));
	if (!t0)
	{
		t1 = E(e)->fg_state != 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	t0 = QI(QF(t0) || (e == G->world.ofs ()));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_AxeStick_Tugging(e);
	}
	t0 = QI(QF(t0) || F(OFS_RETURN));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_Embed_Held(e);
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.classname == "vr_ag_weapon")
	if (QCPP_SEQ(E(e)->classname, QSTR(54163, "vr_ag_weapon")))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(isragdoll(e))
	t0 = QI(QBUILTINF(qb::isragdoll, e) != 0.0f);
	if (t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_WallTorch_IsTorch(e))
	t0 = QI(qc::VR_WallTorch_IsTorch(e) != 0.0f);
	if (t0)
	{
		// return VR_WallTorch_ForceGrabbable(e);
		return qc::VR_WallTorch_ForceGrabbable(e);
	}
	// float dropped = (e.flags & FL_FORCEGRABBABLE) || e.classname == "thrown_weapon";
	t0 = QI((float)((int)E(e)->flags & (int)G->FL_FORCEGRABBABLE_));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon"));
	}
	dropped = QF(t0) || t1;
	// if((!dropped && (deathmatch || coop || e.handtouch != weapon_touch)) || e.solid == SOLID_NOT)
	t0 = QI(!dropped);
	if (t0)
	{
		t1 = G->deathmatch || G->coop;
		if (!QI(t1))
		{
			t2 = QI(E(e)->handtouch != G->weapon_touch);
		}
		t1 = t1 || QF(t2);
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		t1 = E(e)->solid == G->cVR_OffHand;
	}
	if (QF(t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!propvalue(e, "forcegrab") || VR_EnemyGun_DepletedSkipped(e) || VR_Run_RefusesEnt(e))
	t0 = QI(!QBUILTINF(qb::propvalue, e, QSTR(54164, "forcegrab")));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped(e);
	}
	t0 = QI(QF(t0) || F(OFS_RETURN));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_Run_RefusesEnt(e);
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.vr_gib && vr_grab_gibs_level < 2) // (vr_cvars.qc, once a frame)
	t0 = QI(E(e)->vr_gib);
	t1 = G->vr_grab_gibs_level < 2.0f;
	if (QF(t0) && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return !dropped || (e.flags & FL_ONGROUND) || vlen(e.velocity) < 300 || e.vr_grenade;
	t0 = QI(!dropped);
	if (!t0)
	{
		t1 = (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = qbi::vlen(E(e)->velocity) < 300.0f;
	}
	t0 = QI(QF(t0) || t1);
	return QF(t0) || E(e)->vr_grenade;
}

// vr_wpnforcegrab.qc:238
int VR_Forcegrab_FindTarget (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FindTarget, 8);
	const Ent self = game::self ();
	// makeforward(VRGetHandRot(xHand));
	QBUILTIN(qb::makeforward, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)));
	// return VR_Forcegrab_FindTargetAlong(VRGetHandPos(xHand), v_forward);
	return qc::VR_Forcegrab_FindTargetAlong((self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand)), G->v_forward);
}

// vr_wpnforcegrab.qc:245
int VR_Forcegrab_FindTargetAlong (glm::vec3 handPos, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FindTargetAlong, 2);
	float t1 = F(77517); // (read before written on a path: the VM's slot)
	float t2 = F(78264); // (read before written on a path: the VM's slot)
	float range, minCos, bestScore, dist, cosAngle, score;
	int best, e, t0;
	glm::vec3 c;
	// float range = cvar_hget(cvarh_vr_forcegrab_distance);
	range = qbi::cvar_hget(G->cvarh_vr_forcegrab_distance);
	// float minCos = cos(cvar_hget(cvarh_vr_forcegrab_cone) * 0.0174533);
	minCos = qbi::cos(qbi::cvar_hget(G->cvarh_vr_forcegrab_cone) * 0.0174532998f);
	// entity best = world;
	best = G->world.ofs ();
	// float bestScore = 0;
	bestScore = 0.0f;
	// for(entity e = findportalcone(handPos, range, aim, minCos); e; e = e.chain)
	e = QBUILTINI(qb::findportalcone, handPos, range, aim, minCos);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.model == string_null) // (spares most a call: triggers)
		if (QCPP_SEQ(E(e)->model, G->string_null))
		{
			// continue;
			// vector c = portal_pullimage(handPos, VR_Forcegrab_Centre(e));
		}
		else
		{
			QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(e));
			c = QBUILTINV(qb::portal_pullimage, handPos, QV(OFS_RETURN));
			// float dist = vlen(c - handPos);
			dist = qbi::vlen(c - handPos);
			// if(dist < 1)
			if (dist < 1.0f)
			{
				// continue;
				// float cosAngle = ((c - handPos) * aim) / dist;
			}
			else
			{
				cosAngle = qdot(c - handPos, aim) / dist;
				// if(cosAngle < minCos || !VR_Forcegrab_IsEligible(e))
				t0 = QI(cosAngle < minCos);
				if (!t0)
				{
					t1 = !qc::VR_Forcegrab_IsEligible(e);
				}
				if (QF(t0) || t1)
				{
					// continue;
					// traceline(handPos, c, TRUE | MOVE_PORTALS, self);
				}
				else
				{
					QBUILTIN(qb::traceline, handPos, c, 4097.0f, G->self);
					// if(vlen(trace_endpos - VR_Forcegrab_Centre(e)) > 8)
					QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(e));
					t0 = QI(qbi::vlen(G->trace_endpos - QV(OFS_RETURN)) > 8.0f);
					if (t0)
					{
						// continue;
						// if(cvar_hget(cvarh_vr_forcegrab_bodies_block))
					}
					else
					{
						t0 = QI(qbi::cvar_hget(G->cvarh_vr_forcegrab_bodies_block) != 0.0f);
						if (t0)
						{
							// traceline(handPos, c, MOVE_PORTALS, self);
							QBUILTIN(qb::traceline, handPos, c, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->self);
							// if(trace_ent != world && trace_ent != e && ((trace_ent.flags & FL_MONSTER) || isragdoll(trace_ent)) &&
							t1 = G->trace_ent.ofs () != e;
							t0 = QI((G->trace_ent != G->world) && t1);
							if (t0)
							{
								t1 = (float)((int)E(G->trace_ent)->flags & (int)G->FL_MONSTER_);
								t2 = t1 != 0.0f;
								if (!QI(t2))
								{
									QBUILTIN(qb::isragdoll, G->trace_ent);
								}
								t1 = t1 || F(OFS_RETURN);
							}
							t0 = QI(QF(t0) && t1);
							if (t0)
							{
								// !(trace_ent == e.vr_stick_ent && (e.vr_stick_kind == 3 || e.vr_stick_kind == 4))) // (a monster's model or box)
								t1 = G->trace_ent == E(e)->vr_stick_ent;
								if (QI(t1))
								{
									t2 = E(e)->vr_stick_kind == 3.0f || E(e)->vr_stick_kind == 4.0f;
								}
								t1 = !(t1 && t2);
							}
							if (QF(t0) && t1)
							{
								// if(cvar_hget(cvarh_developer) >= 2) // (every frame an open hand points at it)
								t0 = QI(qbi::cvar_hget(G->cvarh_developer) >= 2.0f);
								if (!t0) goto s103002;
								// dprint(sprintf("forcegrab: %s behind %s, skipped\n", e.classname, trace_ent.classname));
								QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54166, "forcegrab: %s behind %s, skipped\n"), E(e)->classname.bits (), E(G->trace_ent)->classname.bits ()));
								// continue;
								goto s103002;
							}
							// float score = cosAngle - dist * 0.0002;
						}
						score = cosAngle - (dist * 0.000199999995f);
						// if(best == world || score > bestScore)
						t1 = score > bestScore;
						if ((best == G->world.ofs ()) || t1)
						{
							// best = e;
							best = e;
							// bestScore = score;
							bestScore = score;
						}
						// }
					}
				}
			}
		}
s103002:
		e = E(e)->chain.ofs ();
	}
	// return best;
	return best;
}

// vr_wpnforcegrab.qc:312
float VR_Forcegrab_Flicked (float xHand, int xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Flicked, 16);
	const Ent self = game::self ();
	float t3, t5;
	glm::vec3 back, pull, w, f, tip, v4, v8;
	// vector back = VRGetHandPos(xHand) - portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(xTarget));
	v4 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	v8 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(xTarget));
	back = v4 - QBUILTINV(qb::portal_pullimage, v8, QV(OFS_RETURN));
	// back_z = 0;
	back.z = 0.0f;
	// vector pull = normalize(normalize(back) + '0 0 1');
	pull = qbi::normalize(qbi::normalize(back) + glm::vec3(0.0f, 0.0f, 1.0f));
	// if(VRGetHandVel(xHand) * pull >= cvar_hget(cvarh_vr_forcegrab_flick_speed))
	t3 = qdot((self->handvel * float(xHand != G->cVR_OffHand)) + (self->offhandvel * float(xHand == G->cVR_OffHand)), pull);
	t3 = t3 >= qbi::cvar_hget(G->cvarh_vr_forcegrab_flick_speed);
	if (QI(t3))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// makeforward(VRGetHandRot(xHand));
	QBUILTIN(qb::makeforward, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)));
	// vector w = VRGetHandAVel(xHand);
	w = (self->handavel * float(xHand != G->cVR_OffHand)) + (self->offhandavel * float(xHand == G->cVR_OffHand));
	// vector f = v_forward;
	f = G->v_forward;
	// tip_x = w_y * f_z - w_z * f_y;
	tip.x = (w.y * f.z) - (w.z * f.y);
	// tip_y = w_z * f_x - w_x * f_z;
	tip.y = (w.z * f.x) - (w.x * f.z);
	// tip_z = w_x * f_y - w_y * f_x;
	tip.z = (w.x * f.y) - (w.y * f.x);
	// return (tip * pull) * 57.29578 >= cvar_hget(cvarh_vr_forcegrab_flick_turn);
	t5 = qdot(tip, pull) * 57.2957802f;
	t5 = t5 >= qbi::cvar_hget(G->cvarh_vr_forcegrab_flick_turn);
	return t5;
}

// vr_wpnforcegrab.qc:340
void VR_Forcegrab_Restore (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Restore, 11);
	float ternary;
	// e.movetype = e.fg_movetype;
	Ent (e).set (&qfields::movetype, E(e)->fg_movetype);
	// e.solid = e.fg_solid;
	Ent (e).set (&qfields::solid, E(e)->fg_solid);
	// e.think = e.fg_think;
	Ent (e).set (&qfields::think, E(e)->fg_think);
	// e.nextthink = e.fg_think ? time + 0.02 : 0;
	if (E(e)->fg_think)
	{
		ternary = G->time + 0.0199999996f;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (e).set (&qfields::nextthink, ternary);
	// e.fg_state = 0;
	Ent (e).set (&qfields::fg_state, 0.0f);
	// e.fg_portal = 0;
	Ent (e).set (&qfields::fg_portal, 0.0f);
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// }
}

// vr_wpnforcegrab.qc:354
float VR_Forcegrab_FlatFree (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatFree, 4);
	float t0;
	bool t1;
	// return VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED) && !VR_Forcegrab_IsPulling(xHand);
	t0 = qc::VR_Hand_Free(G->self.ofs (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Forcegrab_IsPulling(xHand);
	}
	return t0 && t1;
}

// vr_wpnforcegrab.qc:364
void VR_Forcegrab_FlatGrab (float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatGrab, 2);
	const Ent self = game::self ();
	float t1 = F(78307); // (read before written on a path: the VM's slot)
	float xHand, t0;
	int g_;
	// if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0)
	t0 = !qbi::cvar_hget(G->cvarh_vr_forcegrab_mode);
	if (!QI(t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || self->health <= 0.0f)
	{
		// return;
		return;
	}
	// float xHand = cVR_MainHand;
	xHand = G->TRUE_;
	// if(xWant >= 0 && VR_Forcegrab_FlatFree(xWant))
	t0 = xWant >= 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Forcegrab_FlatFree(xWant);
	}
	if (t0 && F(OFS_RETURN))
	{
		// xHand = xWant;
		xHand = xWant;
		// else if(!VR_Forcegrab_FlatFree(xHand))
	}
	else
	{
		t0 = qc::VR_Forcegrab_FlatFree(xHand);
		if (!QI(t0))
		{
			// xHand = cVR_OffHand;
			xHand = G->cVR_OffHand;
			// if(!VR_Forcegrab_FlatFree(xHand))
			t0 = qc::VR_Forcegrab_FlatFree(xHand);
			if (!QI(t0))
			{
				// dprint("flat grab: neither hand is free\n");
				QBUILTIN(qb::dprint, QSTR(54168, "flat grab: neither hand is free\n"));
				// return;
				return;
			}
			// makeforward(self.v_angle);
		}
	}
	QBUILTIN(qb::makeforward, self->v_angle);
	// entity g = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(self), v_forward);
	QSETV(OFS_PARM0, qc::VRGetHeadPos(G->self.ofs ()));
	QSETV(OFS_PARM1, G->v_forward);
	QCPP_CALL(103151, 2, qct::VR_Forcegrab_FindTargetAlong);
	g_ = I(OFS_RETURN);
	// if(g == world || !VR_Forcegrab_IsEligible(g))
	if (g_ == G->world.ofs () || !qc::VR_Forcegrab_IsEligible(g_))
	{
		// dprint("flat grab: nothing to take where you look\n");
		QBUILTIN(qb::dprint, QSTR(54169, "flat grab: nothing to take where you look\n"));
		// return;
		return;
	}
	// if(VR_AxeStick_IsStuck(g))
	t0 = qc::VR_AxeStick_IsStuck(g_) != 0.0f;
	if (QI(t0))
	{
		// VR_AxeStick_Tug(g, self, xHand);
		qc::VR_AxeStick_Tug(g_, G->self.ofs (), xHand);
		// return;
		return;
	}
	// particle2(VR_Forcegrab_GrabPoint(g), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
	QSETV(OFS_PARM0, qc::VR_Forcegrab_GrabPoint(g_));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	F(OFS_PARM3) = 1.0f;
	QCPP_BUILTIN(103178, 4, 67); // particle2
	// VR_Forcegrab_Launch(g, xHand);
	qc::VR_Forcegrab_Launch(g_, xHand);
	// VR_Forcegrab_SetPulled(xHand, g);
	qc::VR_Forcegrab_SetPulled(xHand, g_);
	// };
}

// vr_wpnforcegrab.qc:411
void VR_Forcegrab_FlatPreview (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatPreview, 3);
	const Ent self = game::self ();
	float t0;
	int best;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// if(cvar_hget(cvarh_vr_flat_grab_preview) && !VR_Forcegrab_IsPulling(xHand) &&
	t0 = qbi::cvar_hget(G->cvarh_vr_flat_grab_preview);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Forcegrab_IsPulling(xHand);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (xHand == cVR_MainHand || !VR_Forcegrab_FlatFree(cVR_MainHand)))
		t1 = xHand == G->TRUE_ || !qc::VR_Forcegrab_FlatFree(G->TRUE_);
	}
	if (t0 && t1)
	{
		// makeforward(self.v_angle);
		QBUILTIN(qb::makeforward, self->v_angle);
		// best = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(self), v_forward);
		QSETV(OFS_PARM0, qc::VRGetHeadPos(G->self.ofs ()));
		QSETV(OFS_PARM1, G->v_forward);
		QCPP_CALL(103211, 2, qct::VR_Forcegrab_FindTargetAlong);
		best = I(OFS_RETURN);
	}
	// VR_Forcegrab_Set(xHand, best, FALSE);
	qc::VR_Forcegrab_Set(xHand, best, G->cVR_OffHand);
	// };
}

// vr_wpnforcegrab.qc:433
float VR_Forcegrab_FlatDropHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatDropHand, 9);
	const Ent self = game::self ();
	float t16 = F(77527); // (read before written on a path: the VM's slot)
	float wid, flags, ternary, otherEmbed, ternary_77506, other, t15, t17;
	int blade, ternary_77504, ternary_77507, box, ternary_77510;
	bool t18;
	// if(!VRIsHandWeaponless(self, xHand))
	if (!(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// float wid = VRGetEntWeapon(self, xHand);
		wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		// float flags = VRGetEntWeaponFlags(self, xHand);
		flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
		// DropWeaponInHand(self, xHand, wid, flags);
		qc::DropWeaponInHand(G->self.ofs (), xHand, wid, flags);
		// VRHandStopFiring(self, xHand);
		qc::VRHandStopFiring(G->self.ofs (), xHand);
		// dprint(sprintf("flat drop: weapon %g out of hand %g\n", wid, xHand));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54170, "flat drop: weapon %g out of hand %g\n"), wid, xHand));
		// return TRUE;
		return G->TRUE_;
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_EMBED)
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		// entity blade = VR_Hand_BusyEnt(self, xHand);
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = self->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77504 = self->vr_hold_ent_main.ofs ();
		}
		blade = ternary_77504;
		// float otherEmbed = VRGetOtherHand(xHand);
		otherEmbed = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// if(VR_Hand_Kind(self, otherEmbed) == VR_HOLD_EMBED && VR_Hand_BusyEnt(self, otherEmbed) == blade)
		if (otherEmbed == G->cVR_OffHand)
		{
			ternary_77506 = self->vr_hold_kind_off;
		}
		else
		{
			ternary_77506 = self->vr_hold_kind_main;
		}
		t15 = ternary_77506 == G->IID_WETSUIT_;
		if (QI(t15))
		{
			if (otherEmbed == G->cVR_OffHand)
			{
				ternary_77507 = self->vr_hold_ent_off.ofs ();
			}
			else
			{
				ternary_77507 = self->vr_hold_ent_main.ofs ();
			}
			t16 = ternary_77507 == blade;
		}
		if (t15 && t16)
		{
			// VR_Embed_DropHand(blade, otherEmbed, "flat drop");
			qc::VR_Embed_DropHand(blade, otherEmbed, QSTR(54171, "flat drop"));
		}
		// VR_Embed_DropHand(blade, xHand, "flat drop");
		qc::VR_Embed_DropHand(blade, xHand, QSTR(54171, "flat drop"));
		// dprint(sprintf("flat drop: hand %g let go of its stuck blade\n", xHand));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54172, "flat drop: hand %g let go of its stuck blade\n"), xHand));
		// return TRUE;
		return G->TRUE_;
	}
	// entity box = VR_Carry_Held(self, xHand);
	box = qc::VR_Carry_Held(G->self.ofs (), xHand);
	// if(box == world)
	if (box == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(box.carry_2h && box == VR_Carry_Held(self, other))
	t17 = E(box)->carry_2h;
	t18 = t17 != 0.0f;
	if (t18)
	{
		t18 = box == qc::VR_Carry_Held(G->self.ofs (), other);
	}
	if (t17 && t18)
	{
		// VR_Hand_Release(self, other, "drop");
		qc::VR_Hand_Release(G->self.ofs (), other, QSTR(54173, "drop"));
	}
	// VR_Hand_Release(self, xHand, "drop");
	qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54173, "drop"));
	// VR_Carry_Loose(box);
	qc::VR_Carry_Loose(box);
	// dprint(sprintf("flat drop: %s let go by hand %g%s\n", box.classname, xHand, box.carry_2h ? " (it was held in both)" : ""));
	if (E(box)->carry_2h != 0.0f)
	{
		ternary_77510 = QSTR(54175, " (it was held in both)");
	}
	else
	{
		ternary_77510 = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54174, "flat drop: %s let go by hand %g%s\n"), E(box)->classname.bits (), xHand, ternary_77510));
	// return TRUE;
	return G->TRUE_;
}

// vr_wpnforcegrab.qc:480
void VR_Forcegrab_FlatDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatDrop, 2);
	// if(!VR_Forcegrab_FlatDropHand(cVR_OffHand) && !VR_Forcegrab_FlatDropHand(cVR_MainHand))
	if (!qc::VR_Forcegrab_FlatDropHand(G->cVR_OffHand) && !qc::VR_Forcegrab_FlatDropHand(G->TRUE_))
	{
		// dprint("flat drop: neither hand holds anything\n");
		QBUILTIN(qb::dprint, QSTR(54176, "flat drop: neither hand holds anything\n"));
	}
	// };
}

// vr_wpnforcegrab.qc:490
float VR_Forcegrab_CanCatch (int xPlayer, float xHand, float xArrive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_CanCatch, 2);
	float t0, t4, t5;
	// if(VR_FlatPlay(xPlayer))
	t0 = qc::VR_FlatPlay(xPlayer) != 0.0f;
	if (QI(t0))
	{
		// return VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED);
		return qc::VR_Hand_Free(xPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if(!VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED) || !VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
	if (!qc::VR_Hand_Free(xPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || !(((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) >=
	t4 = (E(xPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// xArrive - cvar_hget(cvarh_vr_forcegrab_catch_early);
	t5 = xArrive - qbi::cvar_hget(G->cvarh_vr_forcegrab_catch_early);
	return t4 >= t5;
}

// vr_wpnforcegrab.qc:509
void VR_Forcegrab_Distances (int e, glm::vec3 xHandPos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Distances, 2);
	// dprint("grab point ");
	QBUILTIN(qb::dprint, QSTR(54177, "grab point "));
	// dprint(ftos(vlen(VR_Forcegrab_GrabPoint(e) - xHandPos)));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::vlen(qc::VR_Forcegrab_GrabPoint(e) - xHandPos)));
	// dprint(", handle ");
	QBUILTIN(qb::dprint, QSTR(54178, ", handle "));
	// dprint(ftos(vlen(e.origin - xHandPos)));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::vlen(E(e)->origin - xHandPos)));
	// dprint(", middle ");
	QBUILTIN(qb::dprint, QSTR(54179, ", middle "));
	// dprint(ftos(vlen(VR_Forcegrab_Centre(e) - xHandPos)));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::vlen(qc::VR_Forcegrab_Centre(e) - xHandPos)));
	// dprint(" from the hand\n");
	QBUILTIN(qb::dprint, QSTR(54180, " from the hand\n"));
	// }
}

// vr_wpnforcegrab.qc:520
void VR_Forcegrab_Catch (int e, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Catch, 9);
	float t1;
	int oldSelf, oldOther;
	glm::vec3 handPos, grabPoint, flewAt, flewAngles;
	// vector handPos = VRGetEntHandPos(xPlayer, xHand);
	handPos = (E(xPlayer)->handpos * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandpos * float(xHand == G->cVR_OffHand));
	// vector grabPoint = VR_Forcegrab_GrabPoint(e);
	grabPoint = qc::VR_Forcegrab_GrabPoint(e);
	// dprint("force grab: caught ");
	QBUILTIN(qb::dprint, QSTR(54181, "force grab: caught "));
	// dprint(e.classname);
	QBUILTIN(qb::dprint, E(e)->classname.bits ());
	// dprint(" at ");
	QBUILTIN(qb::dprint, QSTR(53810, " at "));
	// dprint(ftos(time - e.fg_arrive));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->time - E(e)->fg_arrive));
	// dprint(" s: ");
	QBUILTIN(qb::dprint, QSTR(54182, " s: "));
	// VR_Forcegrab_Distances(e, handPos);
	qc::VR_Forcegrab_Distances(e, handPos);
	// vector flewAt = e.origin;
	flewAt = E(e)->origin;
	// vector flewAngles = e.angles;
	flewAngles = E(e)->angles;
	// VR_Forcegrab_Restore(e);
	qc::VR_Forcegrab_Restore(e);
	// e.velocity = '0 0 0';
	Ent (e).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.avelocity = '0 0 0';
	Ent (e).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_spin = '0 0 0';
	Ent (e).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(cvar_hget(cvarh_vr_forcegrab_settle) > 0)
	t1 = qbi::cvar_hget(G->cvarh_vr_forcegrab_settle) > 0.0f;
	if (QI(t1))
	{
		// e.angles = e.fg_angles;
		Ent (e).set (&qfields::angles, E(e)->fg_angles);
		// grabPoint = VR_Forcegrab_GrabPoint(e);
		grabPoint = qc::VR_Forcegrab_GrabPoint(e);
	}
	// setorigin(e, handPos - (grabPoint - e.origin));
	QBUILTIN(qb::setorigin, e, handPos - (grabPoint - E(e)->origin));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// xPlayer.touchinghand = xHand;
	Ent (xPlayer).set (&qfields::touchinghand, xHand);
	// e.handtouch_hand = xHand;
	Ent (e).set (&qfields::handtouch_hand, xHand);
	// e.handtouch_ent = xPlayer;
	Ent (e).set (&qfields::handtouch_ent, Ent (xPlayer));
	// self = e;
	G->self = Ent (e);
	// other = xPlayer;
	G->other = Ent (xPlayer);
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// self.handtouch();
	QCALLD(E(G->self)->handtouch);
	// forcegrabCatching = FALSE;
	G->forcegrabCatching = G->cVR_OffHand;
	// if(xPlayer.ishuman)
	if (E(xPlayer)->ishuman != 0.0f)
	{
		// self = xPlayer;
		G->self = Ent (xPlayer);
		// if(!VRIsHandEmpty(xPlayer, xHand))
		t1 = qc::VRIsHandEmpty(xPlayer, xHand);
		if (!QI(t1))
		{
			// catchblend(xHand, e, flewAt, flewAngles);
			QBUILTIN(qb::catchblend, xHand, e, flewAt, flewAngles);
		}
		// VR_Haptic_ForceCatch(xHand);
		qc::VR_Haptic_ForceCatch(xHand);
		// dprint("force grab: catch haptic, hand "); dprint(ftos(xHand)); dprint("\n");
		QBUILTIN(qb::dprint, QSTR(54183, "force grab: catch haptic, hand "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, xHand));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	}
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// }
}

// vr_wpnforcegrab.qc:580
void VR_Forcegrab_Miss (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Miss, 2);
	float placed, t2;
	int p, t1;
	glm::vec3 v, v0;
	// dprint("force grab: missed ");
	QBUILTIN(qb::dprint, QSTR(54184, "force grab: missed "));
	// dprint(e.classname);
	QBUILTIN(qb::dprint, E(e)->classname.bits ());
	// dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// entity p = e.fg_player;
	p = E(e)->fg_player.ofs ();
	// float placed = FALSE;
	placed = 0.0f;
	// if(p.classname == "player")
	if (QCPP_SEQ(E(p)->classname, QSTR(53483, "player")))
	{
		// tracebox(p.origin + p.mins - e.mins, e.mins, e.maxs, e.origin, TRUE, p);
		v0 = E(p)->origin + E(p)->mins;
		QBUILTIN(qb::tracebox, v0 - E(e)->mins, E(e)->mins, E(e)->maxs, E(e)->origin, G->TRUE_, p);
		// if(trace_startsolid || trace_allsolid)
		if (G->trace_startsolid || G->trace_allsolid)
		{
			// tracebox(p.origin, e.mins, e.maxs, e.origin, TRUE, p);
			QBUILTIN(qb::tracebox, E(p)->origin, E(e)->mins, E(e)->maxs, E(e)->origin, G->TRUE_, p);
		}
		// if(!trace_startsolid && !trace_allsolid)
		if ((!G->trace_startsolid) && (!G->trace_allsolid))
		{
			// setorigin(e, trace_endpos);
			QBUILTIN(qb::setorigin, e, G->trace_endpos);
			// placed = TRUE;
			placed = G->TRUE_;
			// else
			// tracebox(e.origin, e.mins, e.maxs, e.origin, TRUE, p);
		}
		else
		{
			QBUILTIN(qb::tracebox, E(e)->origin, E(e)->mins, E(e)->maxs, E(e)->origin, G->TRUE_, p);
			// if(!trace_startsolid && !trace_allsolid)
			if ((!G->trace_startsolid) && (!G->trace_allsolid))
			{
				// traceline(p.origin, e.origin, TRUE, p);
				QBUILTIN(qb::traceline, E(p)->origin, E(e)->origin, G->TRUE_, p);
				// placed = trace_fraction == 1;
				placed = G->trace_fraction == 1.0f;
			}
			// if(!placed)
		}
	}
	if (!QI(placed))
	{
		// setorigin(e, e.fg_origin);
		QBUILTIN(qb::setorigin, e, E(e)->fg_origin);
	}
	// vector v = e.velocity * cvar_hget(cvarh_vr_forcegrab_miss_speed);
	v0 = E(e)->velocity;
	v = v0 * qbi::cvar_hget(G->cvarh_vr_forcegrab_miss_speed);
	// v_z = 0;
	v.z = 0.0f;
	// e.velocity = v;
	Ent (e).set (&qfields::velocity, v);
	// e.avelocity = e.avelocity * 0.5;
	Ent (e).set (&qfields::avelocity, E(e)->avelocity * 0.5f);
	// e.movetype = e.fg_movetype;
	t2 = QF(QCPP_ADDRESS(e, fld::movetype, 103602));
	QCPP_STOREP(QI(t2), QI(E(e)->fg_movetype));
	// if(e.movetype == MOVETYPE_NONE || e.movetype == MOVETYPE_NOCLIP)
	t1 = QI(E(e)->movetype == G->cVR_OffHand);
	if (!t1)
	{
		t2 = E(e)->movetype == G->FL_CLIENT_;
	}
	if (QF(t1) || t2)
	{
		// e.movetype = MOVETYPE_TOSS;
		Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if(e.vr_pickup_obj)
	if (E(e)->vr_pickup_obj != 0.0f)
	{
		// e.fg_movetype = MOVETYPE_TOSS;
		Ent (e).set (&qfields::fg_movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// e.vr_rigid = 1;
		Ent (e).set (&qfields::vr_rigid, 1.0f);
	}
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t1 = QI(E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_));
	Ent (e).set (&qfields::flags, QF(t1));
	// e.fg_state = 2;
	Ent (e).set (&qfields::fg_state, 2.0f);
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// }
}

// vr_wpnforcegrab.qc:643
void VR_Forcegrab_FlightThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlightThink, 7);
	const Ent self = game::self ();
	float t1 = F(77518); // (read before written on a path: the VM's slot)
	float t2 = F(77519); // (read before written on a path: the VM's slot)
	float hand, reach, catchRadius, remaining, settle, t17;
	int p, t0;
	glm::vec3 handPos, grabOffset, target, turn, v3;
	// self.nextthink = time; // every frame
	self.set (&qfields::nextthink, G->time);
	// entity p = self.fg_player;
	p = self->fg_player.ofs ();
	// float hand = self.fg_hand;
	hand = self->fg_hand;
	// if(p.classname != "player" || p.health <= 0)
	t0 = QI(QCPP_SNE(E(p)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(p)->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// if(self.fg_state == 1)
		if (self->fg_state == 1.0f)
		{
			// VR_Forcegrab_Miss(self);
			qc::VR_Forcegrab_Miss(G->self.ofs ());
		}
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore(G->self.ofs ());
		// return;
		return;
	}
	// vector handPos = portal_pulltarget(self, VRGetEntHandPos(p, hand), FALSE);
	handPos = QBUILTINV(qb::portal_pulltarget, G->self, (E(p)->handpos * float(hand != G->cVR_OffHand)) + (E(p)->offhandpos * float(hand == G->cVR_OffHand)), G->cVR_OffHand);
	// if(self.fg_portal < 0)
	if (self->fg_portal < 0.0f)
	{
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore(G->self.ofs ());
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// dprint("force grab: portal pull cancelled, object dropped in its room\n");
		QBUILTIN(qb::dprint, QSTR(54185, "force grab: portal pull cancelled, object dropped in its roo..."));
		// return;
		return;
	}
	// vector grabOffset = VR_Forcegrab_GrabPoint(self) - self.origin;
	QSETV(OFS_RETURN, qc::VR_Forcegrab_GrabPoint(G->self.ofs ()));
	grabOffset = QV(OFS_RETURN) - self->origin;
	// float reach = vlen(handPos - (self.origin + grabOffset));
	reach = qbi::vlen(handPos - (self->origin + grabOffset));
	// float catchRadius = cvar_hget(cvarh_vr_forcegrab_catch_radius);
	catchRadius = qbi::cvar_hget(G->cvarh_vr_forcegrab_catch_radius);
	// if(self.fg_state == 1)
	if (self->fg_state == 1.0f)
	{
		// if(!self.fg_portal && reach < catchRadius && VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
		t1 = (!self->fg_portal) && (reach < catchRadius);
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Forcegrab_CanCatch(p, hand, self->fg_arrive);
		}
		if (t1 && F(OFS_RETURN))
		{
			// VR_Forcegrab_Catch(self, p, hand);
			qc::VR_Forcegrab_Catch(G->self.ofs (), p, hand);
			// return;
			return;
		}
		// float remaining = self.fg_arrive - time;
		remaining = self->fg_arrive - G->time;
		// if(remaining <= 0.001)
		if (remaining <= 0.00100000005f)
		{
			// dprint("force grab: arrived, ");
			QBUILTIN(qb::dprint, QSTR(54187, "force grab: arrived, "));
			// VR_Forcegrab_Distances(self, handPos);
			qc::VR_Forcegrab_Distances(G->self.ofs (), handPos);
			// VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED), VR_HandGrabUtil_IsHandGrabbing(p, hand),
			t1 = qc::VR_Hand_Free(p, hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t17 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (hand != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (hand == G->cVR_OffHand));
			// self.fg_arrive - VR_HandGrabUtil_Impl_GetLastGrabTime(p, hand)));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54188, "force grab: hand %g free %g, gripping %g, grip pressed %.3f ..."), hand, t1, t17, self->fg_arrive - ((E(p)->mainhand_lastgrabtime * (hand != G->cVR_OffHand)) + (E(p)->offhand_lastgrabtime * (hand == G->cVR_OffHand)))));
			// VR_Forcegrab_Miss(self);
			qc::VR_Forcegrab_Miss(G->self.ofs ());
			// return;
			return;
		}
		// vector target = handPos - grabOffset;
		target = handPos - grabOffset;
		// self.velocity = (target - self.origin) * (1 / remaining);
		v3 = (target - self->origin) * (1.0f / remaining);
		self.set (&qfields::velocity, v3);
		// self.velocity_z = self.velocity_z + 0.5 * self.fg_gravity * remaining;
		t1 = self->velocity.z + ((0.5f * self->fg_gravity) * remaining);
		QSETF(G->self, fld::velocity_z, 103763, t1);
		// float settle = cvar_hget(cvarh_vr_forcegrab_settle);
		settle = qbi::cvar_hget(G->cvarh_vr_forcegrab_settle);
		// if(settle > 0 && remaining < settle)
		if ((settle > 0.0f) && (remaining < settle))
		{
			// vector turn = self.fg_angles - self.angles;
			turn = self->fg_angles - self->angles;
			// turn_x = turn_x - 360 * rint(turn_x / 360);
			t1 = 360.0f * qbi::rint(turn.x / 360.0f);
			turn.x = turn.x - t1;
			// turn_y = turn_y - 360 * rint(turn_y / 360);
			t1 = 360.0f * qbi::rint(turn.y / 360.0f);
			turn.y = turn.y - t1;
			// turn_z = turn_z - 360 * rint(turn_z / 360);
			t1 = 360.0f * qbi::rint(turn.z / 360.0f);
			turn.z = turn.z - t1;
			// self.avelocity = turn * (1 / remaining);
			v3 = turn * (1.0f / remaining);
			self.set (&qfields::avelocity, v3);
		}
		// return;
		return;
	}
	// if(!self.fg_portal && time < self.fg_arrive + cvar_hget(cvarh_vr_forcegrab_catch_late) && reach < catchRadius * 1.5 &&
	t1 = !self->fg_portal;
	if (QI(t1))
	{
		t2 = self->fg_arrive;
		t2 = t2 + qbi::cvar_hget(G->cvarh_vr_forcegrab_catch_late);
		t2 = G->time < t2;
	}
	t1 = (t1 && t2) && reach < (catchRadius * 1.5f);
	if (QI(t1))
	{
		// VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
		F(OFS_RETURN) = qc::VR_Forcegrab_CanCatch(p, hand, self->fg_arrive);
	}
	if (t1 && F(OFS_RETURN))
	{
		// VR_Forcegrab_Catch(self, p, hand);
		qc::VR_Forcegrab_Catch(G->self.ofs (), p, hand);
		// return;
		return;
	}
	// if(time >= self.fg_arrive + 0.4)
	if (G->time >= (self->fg_arrive + 0.400000006f))
	{
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore(G->self.ofs ());
	}
	// }
}

// vr_wpnforcegrab.qc:728
void VR_Forcegrab_Launch (int e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Launch, 2);
	const Ent self = game::self ();
	float dist, flight, arc, t0, t1, t2;
	glm::vec3 start, handPos, mid;
	// VR_WP_Taken(e); // (a dead one's worn backpack comes off its back as it goes: vr_wornpack.qc)
	qc::VR_WP_Taken(e);
	// if(VR_WallTorch_OnWall(e))
	t0 = qc::VR_WallTorch_OnWall(e) != 0.0f;
	if (QI(t0))
	{
		// dprint("walltorch: pulled out by a force grab\n");
		QBUILTIN(qb::dprint, QSTR(54189, "walltorch: pulled out by a force grab\n"));
		// VR_WallTorch_Take(e);
		qc::VR_WallTorch_Take(e);
	}
	// vector start = VR_Forcegrab_GrabPoint(e);
	start = qc::VR_Forcegrab_GrabPoint(e);
	// vector handPos = portal_pulltarget(e, VRGetHandPos(xHand), TRUE);
	handPos = QBUILTINV(qb::portal_pulltarget, e, (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand)), G->TRUE_);
	// float dist = vlen(handPos - start);
	dist = qbi::vlen(handPos - start);
	// float flight = cvar_hget(cvarh_vr_forcegrab_time) + dist / max(1, cvar_hget(cvarh_vr_forcegrab_speed));
	t1 = qbi::cvar_hget(G->cvarh_vr_forcegrab_time);
	t2 = dist / qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_forcegrab_speed));
	flight = t1 + t2;
	// float arc = cvar_hget(cvarh_vr_forcegrab_arc) * dist;
	arc = qbi::cvar_hget(G->cvarh_vr_forcegrab_arc) * dist;
	// vector mid = (start + handPos) * 0.5;
	mid = (start + handPos) * 0.5f;
	// traceline(mid, mid + '0 0 1' * (arc + 8), TRUE, e);
	QBUILTIN(qb::traceline, mid, mid + (glm::vec3(0.0f, 0.0f, 1.0f) * (arc + 8.0f)), G->TRUE_, e);
	// arc = max(0, (arc + 8) * trace_fraction - 8);
	arc = qbi::max_(0.0f, ((arc + 8.0f) * G->trace_fraction) - 8.0f);
	// e.fg_movetype = e.movetype;
	Ent (e).set (&qfields::fg_movetype, E(e)->movetype);
	// e.fg_origin = e.origin;
	Ent (e).set (&qfields::fg_origin, E(e)->origin);
	// e.fg_angles = e.angles;
	Ent (e).set (&qfields::fg_angles, E(e)->angles);
	// e.fg_solid = e.solid;
	Ent (e).set (&qfields::fg_solid, E(e)->solid);
	// e.fg_think = e.think;
	Ent (e).set (&qfields::fg_think, E(e)->think);
	// e.fg_player = self;
	Ent (e).set (&qfields::fg_player, G->self);
	// e.fg_hand = xHand;
	Ent (e).set (&qfields::fg_hand, xHand);
	// e.fg_state = 1;
	Ent (e).set (&qfields::fg_state, 1.0f);
	// e.fg_arrive = time + flight;
	Ent (e).set (&qfields::fg_arrive, G->time + flight);
	// e.fg_gravity = 8 * arc / (flight * flight);
	t1 = (8.0f * arc) / (flight * flight);
	Ent (e).set (&qfields::fg_gravity, t1);
	// if(e.throwhit == QVR_THROWHIT_NEVER_HIT)
	if (E(e)->throwhit == G->cVR_OffHand)
	{
		// e.throwhit = QVR_THROWHIT_HIT;
		Ent (e).set (&qfields::throwhit, G->TRUE_);
	}
	// e.owner = self; // does not land on the player's head
	Ent (e).set (&qfields::owner, G->self);
	// e.movetype = MOVETYPE_NOCLIP;
	Ent (e).set (&qfields::movetype, G->FL_CLIENT_);
	// e.solid = SOLID_NOT;
	Ent (e).set (&qfields::solid, 0.0f);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t1 = E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
	Ent (e).set (&qfields::flags, t1);
	// e.vr_spin = '0 0 0';
	Ent (e).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.avelocity_x = crandom() * 60;
	t1 = qc::crandom() * 60.0f;
	QSETF(e, fld::avelocity, 103932, t1);
	// e.avelocity_y = crandom() * 180;
	t1 = qc::crandom() * 180.0f;
	QSETF(e, fld::avelocity_y, 103936, t1);
	// e.avelocity_z = crandom() * 60;
	t1 = qc::crandom() * 60.0f;
	QSETF(e, fld::avelocity_z, 103940, t1);
	// e.think = VR_Forcegrab_FlightThink;
	Ent (e).set (&qfields::think, G->VR_Forcegrab_FlightThink);
	// e.nextthink = time;
	Ent (e).set (&qfields::nextthink, G->time);
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// sound(e, CHAN_AUTO, "forcegrab.wav", 0.65, ATTN_NORM);
	qc::sound(e, G->cVR_OffHand, QSTR(54190, "forcegrab.wav"), 0.649999976f, G->TRUE_);
	// VR_Haptic_ForceLaunch(xHand);
	qc::VR_Haptic_ForceLaunch(xHand);
	// dprint("force grab: ");
	QBUILTIN(qb::dprint, QSTR(54191, "force grab: "));
	// dprint(e.classname);
	QBUILTIN(qb::dprint, E(e)->classname.bits ());
	// dprint(" flies ");
	QBUILTIN(qb::dprint, QSTR(54192, " flies "));
	// dprint(ftos(dist));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, dist));
	// dprint(" units in ");
	QBUILTIN(qb::dprint, QSTR(54193, " units in "));
	// dprint(ftos(flight));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, flight));
	// dprint(" s\n");
	QBUILTIN(qb::dprint, QSTR(54194, " s\n"));
	// }
}

// vr_wpnforcegrab.qc:792
void VR_Forcegrab_PortalTest (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_PortalTest, 1);
	const Ent self = game::self ();
	float eligible;
	int g_, selected, t0, t1;
	glm::vec3 image, delta, v7, v15, v16;
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// setmodel(g, "progs/gib1.mdl");
	QBUILTIN(qb::setmodel, g_, QSTR(53702, "progs/gib1.mdl"));
	// setsize(g, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable(g_);
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable(g_, 1.0f);
	// setorigin(g, at);
	QBUILTIN(qb::setorigin, g_, at);
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.owner = world;
	Ent (g_).set (&qfields::owner, G->world);
	// g.flags = g.flags | FL_ONGROUND;
	Ent (g_).set (&qfields::flags, (float)((int)E(g_)->flags | (int)G->FL_ONGROUND_));
	// makeforward(VRGetHandRot(cVR_MainHand));
	QBUILTIN(qb::makeforward, (self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector image = portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g));
	v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(g_));
	image = QBUILTINV(qb::portal_pullimage, v7, QV(OFS_RETURN));
	// vector delta = image - VRGetHandPos(cVR_MainHand);
	delta = image - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	// float eligible = VR_Forcegrab_IsEligible(g);
	eligible = qc::VR_Forcegrab_IsEligible(g_);
	// normalize(delta) * v_forward, cvar_hget(cvarh_vr_forcegrab_cone), VRGetHandPos(cVR_MainHand), v_forward));
	QSETV(OFS_RETURN, qbi::normalize(delta));
	t0 = QI(qdot(QV(OFS_RETURN), G->v_forward));
	t1 = QI(qbi::cvar_hget(G->cvarh_vr_forcegrab_cone));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54195, "portalpulltest: eligible=%g cos=%g cone=%g hand=%v aim=%v\n"), eligible, t0, t1, (self->handpos * 1.0f) + (self->offhandpos * 0.0f), G->v_forward));
	// entity selected = VR_Forcegrab_FindTarget(cVR_MainHand);
	selected = qc::VR_Forcegrab_FindTarget(G->TRUE_);
	// bprint(sprintf("portalpulltest: selected=%g image=%v point=%v\n", selected == g,
	t0 = QI(selected == g_);
	// portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g)), VR_Forcegrab_Centre(g)));
	v16 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(g_));
	QBUILTIN(qb::portal_pullimage, v16, QV(OFS_RETURN));
	v15 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(g_));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54196, "portalpulltest: selected=%g image=%v point=%v\n"), t0, v15, QV(OFS_RETURN)));
	// VR_Forcegrab_Launch(g, cVR_MainHand);
	qc::VR_Forcegrab_Launch(g_, G->TRUE_);
	// bprint(sprintf("portalpulltest: gate=%g flight=%g\n", g.fg_portal, g.fg_arrive - time));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54197, "portalpulltest: gate=%g flight=%g\n"), E(g_)->fg_portal, E(g_)->fg_arrive - G->time));
	// };
}

// vr_wpnforcegrab.qc:821
void VR_Forcegrab_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_HandFrame, 3);
	const Ent self = game::self ();
	float t10 = F(77523); // (read before written on a path: the VM's slot)
	float t13 = F(77526); // (read before written on a path: the VM's slot)
	float t19 = F(77532); // (read before written on a path: the VM's slot)
	float ternary, trigger, t0, t7, t12, t14, t16, t17, t20;
	int target, best;
	glm::vec3 v3, v6;
	// if(VR_FoeGrab_HandHolds(self, xHand))
	t0 = qc::VR_FoeGrab_HandHolds(G->self.ofs (), xHand) != 0.0f;
	if (QI(t0))
	{
		// if(xHand == cVR_OffHand) { self.offhand_fgheldfoe = time; self.offhand_fgrearm = TRUE; }
		if (xHand == G->cVR_OffHand)
		{
			self.set (&qfields::offhand_fgheldfoe, G->time);
			self.set (&qfields::offhand_fgrearm, G->TRUE_);
			// else                     { self.mainhand_fgheldfoe = time; self.mainhand_fgrearm = TRUE; }
		}
		else
		{
			self.set (&qfields::mainhand_fgheldfoe, G->time);
			self.set (&qfields::mainhand_fgrearm, G->TRUE_);
			// if(time < (xHand == cVR_OffHand ? self.offhand_fgheldfoe : self.mainhand_fgheldfoe) + cVR_Forcegrab_AfterFoe)
		}
	}
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->offhand_fgheldfoe;
	}
	else
	{
		ternary = self->mainhand_fgheldfoe;
	}
	if (G->time < (ternary + G->cVR_Forcegrab_AfterFoe))
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
		// VR_Forcegrab_WaitsForRelease(xHand, VRGetFireButtonPressed(xHand)); // (the trigger let go meanwhile counts)
		qc::VR_Forcegrab_WaitsForRelease(xHand, (self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand)));
		// return;
		return;
	}
	// if(VRHasBit(self.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING) || VRHasBit(self.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING))
	t7 = !(!(float)((int)self->vrbits0 & (int)32768.0f));
	if (!(t7 != 0.0f))
	{
		t10 = !(!(float)((int)self->vrbits0 & (int)65536.0f));
	}
	if (t7 || t10)
	{
		// if(VRGetFireButtonPressed(xHand) && cvar_hget(cvarh_developer) >= 2)
		t14 = (self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand));
		t12 = t14 != 0.0f;
		if (QI(t12))
		{
			t12 = qbi::cvar_hget(G->cvarh_developer) >= 2.0f;
		}
		if (t14 && t12)
		{
			// dprint("forcegrab: off while climbing\n");
			QBUILTIN(qb::dprint, QSTR(54198, "forcegrab: off while climbing\n"));
		}
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0 ||
	t12 = !qbi::cvar_hget(G->cvarh_vr_forcegrab_mode);
	if (!QI(t12))
	{
		t13 = !self->ishuman;
	}
	t12 = t12 || t13;
	if (!QI(t12))
	{
		t13 = self->health <= 0.0f;
	}
	t12 = t12 || t13;
	if (!QI(t12))
	{
		// !VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED))
		t13 = !qc::VR_Hand_Free(G->self.ofs (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t12 || t13)
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
		// return;
		return;
	}
	// if(VR_FlatPlay(self))
	t12 = qc::VR_FlatPlay(G->self.ofs ()) != 0.0f;
	if (QI(t12))
	{
		// VR_Forcegrab_FlatPreview(xHand);
		qc::VR_Forcegrab_FlatPreview(xHand);
		// return;
		return;
	}
	// entity target = VR_Forcegrab_GetTarget(xHand);
	target = qc::VR_Forcegrab_GetTarget(xHand);
	// float trigger = VRGetFireButtonPressed(xHand);
	trigger = (self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand));
	// if(VR_Forcegrab_WaitsForRelease(xHand, trigger) || VR_Forcegrab_IsPulling(xHand))
	t16 = qc::VR_Forcegrab_WaitsForRelease(xHand, trigger);
	t17 = t16 != 0.0f;
	if (!QI(t17))
	{
		F(OFS_RETURN) = qc::VR_Forcegrab_IsPulling(xHand);
	}
	if (t16 || F(OFS_RETURN))
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
		// return;
		return;
	}
	// if(VR_Forcegrab_IsHandBusy(self, xHand))
	t16 = qc::VR_Forcegrab_IsHandBusy(G->self.ofs (), xHand) != 0.0f;
	if (QI(t16))
	{
		// if(!trigger || !VR_Forcegrab_IsEligible(target) ||
		t16 = !trigger || !qc::VR_Forcegrab_IsEligible(target);
		if (!QI(t16))
		{
			// vlen(portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(target)) - VRGetHandPos(xHand)) >
			v3 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
			QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(target));
			v6 = QBUILTINV(qb::portal_pullimage, v3, QV(OFS_RETURN));
			F(OFS_RETURN) = qbi::vlen(v6 - ((self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand))));
			// cvar_hget(cvarh_vr_forcegrab_distance) * 1.25)
			t19 = F(OFS_RETURN);
			t20 = qbi::cvar_hget(G->cvarh_vr_forcegrab_distance) * 1.25f;
			t19 = t19 > t20;
		}
		if (t16 || t19)
		{
			// VR_Forcegrab_Set(xHand, world, FALSE);
			qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
			// return;
			return;
		}
		// if(VR_Forcegrab_Flicked(xHand, target))
		t16 = qc::VR_Forcegrab_Flicked(xHand, target) != 0.0f;
		if (QI(t16))
		{
			// if(VR_AxeStick_IsStuck(target))
			t16 = qc::VR_AxeStick_IsStuck(target) != 0.0f;
			if (QI(t16))
			{
				// VR_AxeStick_Tug(target, self, xHand);
				qc::VR_AxeStick_Tug(target, G->self.ofs (), xHand);
				// VR_Forcegrab_Set(xHand, world, FALSE);
				qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
				// return;
				return;
			}
			// VR_Forcegrab_Launch(target, xHand);
			qc::VR_Forcegrab_Launch(target, xHand);
			// VR_Forcegrab_Set(xHand, world, FALSE);
			qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
			// VR_Forcegrab_SetPulled(xHand, target);
			qc::VR_Forcegrab_SetPulled(xHand, target);
			// return;
			return;
		}
		// particle2(VR_Forcegrab_GrabPoint(target), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
		QSETV(OFS_PARM0, qc::VR_Forcegrab_GrabPoint(target));
		QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
		F(OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		F(OFS_PARM3) = 1.0f;
		QCPP_BUILTIN(104294, 4, 67); // particle2
		// return;
		return;
	}
	// if(VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if ((((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))) != 0.0f)
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
		// return;
		return;
	}
	// entity best = VR_Forcegrab_FindTarget(xHand);
	best = qc::VR_Forcegrab_FindTarget(xHand);
	// if(best != target && best != world && cvar_hget(cvarh_vr_forcegrab_eligible_haptics))
	if (((best != target) && (best != G->world.ofs ())) && qbi::cvar_hget(G->cvarh_vr_forcegrab_eligible_haptics))
	{
		// VR_Haptic_ForceEligible(xHand);
		qc::VR_Haptic_ForceEligible(xHand);
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world.ofs (), G->cVR_OffHand);
		// return;
		return;
	}
	// if(trigger)
	if (trigger != 0.0f)
	{
		// VR_Forcegrab_Set(xHand, best, TRUE);
		qc::VR_Forcegrab_Set(xHand, best, G->TRUE_);
		// VR_Haptic_ForceTarget(xHand);
		qc::VR_Haptic_ForceTarget(xHand);
		// return;
		return;
	}
	// VR_Forcegrab_Set(xHand, best, FALSE);
	qc::VR_Forcegrab_Set(xHand, best, G->cVR_OffHand);
	// if(cvar_hget(cvarh_vr_forcegrab_eligible_particles) && random() < 0.12)
	t16 = qbi::cvar_hget(G->cvarh_vr_forcegrab_eligible_particles);
	t19 = t16 != 0.0f;
	if (QI(t19))
	{
		t19 = qbi::random() < 0.119999997f;
	}
	if (t16 && t19)
	{
		// particle2(VR_Forcegrab_GrabPoint(best), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
		QSETV(OFS_PARM0, qc::VR_Forcegrab_GrabPoint(best));
		QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
		F(OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		F(OFS_PARM3) = 1.0f;
		QCPP_BUILTIN(104364, 4, 67); // particle2
	}
	// }
}

// vr_wpnforcegrab.qc:937
void W_Frame_Forcegrab ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Frame_Forcegrab, 2);
	// VR_Forcegrab_HandFrame(cVR_MainHand);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(104367, 1, qct::VR_Forcegrab_HandFrame);
	// VR_Forcegrab_HandFrame(cVR_OffHand);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(104369, 1, qct::VR_Forcegrab_HandFrame);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Forcegrab_GetTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Forcegrab_GetTarget (F(OFS_PARM0));
}
void VR_Forcegrab_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Set (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Forcegrab_IsHandBusy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_IsHandBusy (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Hand_Free ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Hand_Free (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Forcegrab_IsPulling ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_IsPulling (F(OFS_PARM0));
}
void VR_Forcegrab_WaitsForRelease ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_WaitsForRelease (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Forcegrab_SetPulled ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_SetPulled (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Forcegrab_Reset ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Reset (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Forcegrab_Centre ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Forcegrab_Centre (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Forcegrab_GrabPoint ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Forcegrab_GrabPoint (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Weapon_Spent ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Weapon_Spent (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_EnemyGun_DepletedSkipped ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped (I(OFS_PARM0));
}
void VR_Forcegrab_IsEligible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_IsEligible (I(OFS_PARM0));
}
void VR_Forcegrab_FindTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Forcegrab_FindTarget (F(OFS_PARM0));
}
void VR_Forcegrab_FindTargetAlong ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Forcegrab_FindTargetAlong (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Forcegrab_Flicked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_Flicked (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Forcegrab_Restore ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Restore (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Forcegrab_FlatFree ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_FlatFree (F(OFS_PARM0));
}
void VR_Forcegrab_FlatGrab ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_FlatGrab (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Forcegrab_FlatPreview ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_FlatPreview (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Forcegrab_FlatDropHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_FlatDropHand (F(OFS_PARM0));
}
void VR_Forcegrab_FlatDrop ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_FlatDrop ();
	QCPP_DONEG();
}
void VR_Forcegrab_CanCatch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Forcegrab_CanCatch (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Forcegrab_Distances ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Distances (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Forcegrab_Catch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Catch (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Forcegrab_Miss ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Miss (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Forcegrab_FlightThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_FlightThink ();
	QCPP_DONEG();
}
void VR_Forcegrab_Launch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_Launch (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Forcegrab_PortalTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_PortalTest (QV(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Forcegrab_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Forcegrab_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void W_Frame_Forcegrab ()
{
	float *const qg = qcvm->globals;
	qc::W_Frame_Forcegrab ();
	QCPP_DONEG();
}
} // namespace qct
