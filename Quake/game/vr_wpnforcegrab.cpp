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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int offhand_fgtarget = 586;
constexpr int offhand_fglocked = 588;
constexpr int mainhand_fgtarget = 587;
constexpr int mainhand_fglocked = 589;
constexpr int offhand_fgrearm = 593;
constexpr int mainhand_fgrearm = 594;
constexpr int offhand_fgpulled = 591;
constexpr int mainhand_fgpulled = 592;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int fg_state = 599;
constexpr int fg_portal = 600;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int vr_spin = 351;
constexpr int angles = 19;
constexpr int touchinghand = 344;
constexpr int handtouch_hand = 345;
constexpr int handtouch_ent = 346;
constexpr int fg_movetype = 603;
constexpr int vr_rigid = 348;
constexpr int flags = 76;
constexpr int velocity_z = 18;
constexpr int fg_origin = 604;
constexpr int fg_angles = 607;
constexpr int fg_solid = 610;
constexpr int fg_think = 611;
constexpr int fg_player = 597;
constexpr int fg_hand = 598;
constexpr int fg_arrive = 601;
constexpr int fg_gravity = 602;
constexpr int throwhit = 612;
constexpr int owner = 95;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int offhand_fgheldfoe = 595;
constexpr int mainhand_fgheldfoe = 596;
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
} // namespace

namespace qc
{

// vr_wpnforcegrab.qc:42
int VR_Forcegrab_GetTarget (float xHand)
{
	QCPP_ENTERF(955, 2);
	// if(xHand == cVR_OffHand) return self.offhand_fgtarget;
	if (xHand == G->cVR_OffHand)
	{
		return QRET(E(G->self)->offhand_fgtarget);
	}
	// return self.mainhand_fgtarget;
	return QRET(E(G->self)->mainhand_fgtarget);
}

// vr_wpnforcegrab.qc:48
void VR_Forcegrab_Set (float xHand, int xTarget, float xLocked)
{
	QCPP_ENTERF(956, 2);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhand_fgtarget = xTarget;
		QSETI(G->self, fld::offhand_fgtarget, 102625, xTarget);
		// self.offhand_fglocked = xLocked;
		QSETF(G->self, fld::offhand_fglocked, 102627, xLocked);
		// }
		QCPP_LEAVE(); return;
	}
	// self.mainhand_fgtarget = xTarget;
	QSETI(G->self, fld::mainhand_fgtarget, 102630, xTarget);
	// self.mainhand_fglocked = xLocked;
	QSETF(G->self, fld::mainhand_fglocked, 102632, xLocked);
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:63
float VR_Forcegrab_IsHandBusy (int xPlayer, float xHand)
{
	QCPP_ENTERF(957, 2);
	// if(xHand == cVR_OffHand) return xPlayer.offhand_fglocked;
	if (xHand == G->cVR_OffHand)
	{
		return QRET(E(xPlayer)->offhand_fglocked);
	}
	// return xPlayer.mainhand_fglocked;
	return QRET(E(xPlayer)->mainhand_fglocked);
}

// vr_wpnforcegrab.qc:78
float VR_Hand_Free (int xPlayer, float xHand, float xAllow)
{
	QCPP_ENTERF(958, 3);
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float k, ternary, t0;
	bool t2;
	// if(!VRIsHandEmpty(xPlayer, xHand))
	t0 = qc::VRIsHandEmpty(xPlayer, xHand);
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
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
		return QRET(0.0f);
	}
	// return (xAllow & VR_HANDFREE_LOCKED) || !VR_Forcegrab_IsHandBusy(xPlayer, xHand);
	t0 = (float)((int)xAllow & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = !qc::VR_Forcegrab_IsHandBusy(xPlayer, xHand);
	}
	return QRET(t0 || t1);
}

// vr_wpnforcegrab.qc:95
float VR_Forcegrab_IsPulling (float xHand)
{
	QCPP_ENTERF(959, 3);
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float t0;
	int pulled;
	// entity pulled = self.mainhand_fgpulled;
	pulled = E(G->self)->mainhand_fgpulled;
	// if(xHand == cVR_OffHand) pulled = self.offhand_fgpulled;
	if (xHand == G->cVR_OffHand)
	{
		pulled = E(G->self)->offhand_fgpulled;
	}
	// return pulled != world && pulled.fg_state == 1 && pulled.fg_player == self && pulled.fg_hand == xHand;
	t0 = pulled != G->world;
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
	return QRET(t0 && t1);
}

// vr_wpnforcegrab.qc:102
float VR_Forcegrab_WaitsForRelease (float xHand, float xTrigger)
{
	QCPP_ENTERF(960, 3);
	float wait;
	// float wait = self.mainhand_fgrearm;
	wait = E(G->self)->mainhand_fgrearm;
	// if(xHand == cVR_OffHand) wait = self.offhand_fgrearm;
	if (xHand == G->cVR_OffHand)
	{
		wait = E(G->self)->offhand_fgrearm;
	}
	// if(wait && !xTrigger)
	if (wait && (!xTrigger))
	{
		// wait = FALSE;
		wait = G->cVR_OffHand;
		// if(xHand == cVR_OffHand) self.offhand_fgrearm = FALSE;
		if (xHand == G->cVR_OffHand)
		{
			QSETF(G->self, fld::offhand_fgrearm, 102715, 0.0f);
			// return wait;
			return QRET(wait);
		}
		// else                     self.mainhand_fgrearm = FALSE;
		QSETF(G->self, fld::mainhand_fgrearm, 102718, 0.0f);
	}
	// return wait;
	return QRET(wait);
}

// vr_wpnforcegrab.qc:115
void VR_Forcegrab_SetPulled (float xHand, int xPulled)
{
	QCPP_ENTERF(961, 2);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhand_fgpulled = xPulled;
		QSETI(G->self, fld::offhand_fgpulled, 102723, xPulled);
		// self.offhand_fgrearm = TRUE;
		QSETF(G->self, fld::offhand_fgrearm, 102725, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// self.mainhand_fgpulled = xPulled;
	QSETI(G->self, fld::mainhand_fgpulled, 102728, xPulled);
	// self.mainhand_fgrearm = TRUE;
	QSETF(G->self, fld::mainhand_fgrearm, 102730, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:129
void VR_Forcegrab_Reset (int xPlayer)
{
	QCPP_ENTERF(962, 17);
	// xPlayer.offhand_fgtarget = world;
	QSETI(xPlayer, fld::offhand_fgtarget, 102733, G->world);
	// xPlayer.offhand_fglocked = FALSE;
	QSETF(xPlayer, fld::offhand_fglocked, 102735, 0.0f);
	// xPlayer.mainhand_fgtarget = world;
	QSETI(xPlayer, fld::mainhand_fgtarget, 102737, G->world);
	// xPlayer.mainhand_fglocked = FALSE;
	QSETF(xPlayer, fld::mainhand_fglocked, 102739, 0.0f);
	// xPlayer.offhand_fgpulled = world;
	QSETI(xPlayer, fld::offhand_fgpulled, 102741, G->world);
	// xPlayer.mainhand_fgpulled = world;
	QSETI(xPlayer, fld::mainhand_fgpulled, 102743, G->world);
	// xPlayer.offhand_fgrearm = FALSE;
	QSETF(xPlayer, fld::offhand_fgrearm, 102745, 0.0f);
	// xPlayer.mainhand_fgrearm = FALSE;
	QSETF(xPlayer, fld::mainhand_fgrearm, 102747, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:147
glm::vec3 VR_Forcegrab_Centre (int e)
{
	QCPP_ENTERF(963, 2);
	// return modelcentre(e);
	return QRET(QBUILTINV(qb::modelcentre, e));
}

// vr_wpnforcegrab.qc:154
glm::vec3 VR_Forcegrab_GrabPoint (int e)
{
	QCPP_ENTERF(964, 2);
	// return forcegrabpoint(e);
	return QRET(QBUILTINV(qb::forcegrabpoint, e));
}

// vr_wpnforcegrab.qc:169
float VR_Weapon_Spent (float xWid, int xInst)
{
	QCPP_ENTERF(965, 2);
	float t1 = F(78243); // (read before written on a path: the VM's slot)
	float t0;
	// if(xInst == world || !(VR_IsEnemyGun(xWid) || xWid == WID_CHAINSAW || xWid == WID_FLAREGUN)) // (the flare gun: both flares out)
	t0 = xInst == G->world;
	if (!QI(t0))
	{
		t1 = qc::VR_IsEnemyGun(xWid);
		t1 = t1 || (xWid == 14.0f);
		t1 = !(t1 || (xWid == 30.0f));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return xInst.wi_clip <= 0;
	return QRET(E(xInst)->wi_clip <= 0.0f);
}

// vr_wpnforcegrab.qc:183
float VR_EnemyGun_DepletedSkipped (int e)
{
	QCPP_ENTERF(966, 3);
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
	return QRET(t0 && t1);
}

// vr_wpnforcegrab.qc:188
float VR_Forcegrab_IsEligible (int e)
{
	QCPP_ENTERF(967, 3);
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
	t0 = QI(QF(t0) || (e == G->world));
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
		return QRET(0.0f);
	}
	// if(e.classname == "vr_ag_weapon")
	if (QCPP_SEQ(E(e)->classname, QSTR(54163, "vr_ag_weapon")))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(isragdoll(e))
	t0 = QI(QBUILTINF(qb::isragdoll, e) != 0.0f);
	if (t0)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(VR_WallTorch_IsTorch(e))
	t0 = QI(qc::VR_WallTorch_IsTorch(e) != 0.0f);
	if (t0)
	{
		// return VR_WallTorch_ForceGrabbable(e);
		return QRET(qc::VR_WallTorch_ForceGrabbable(e));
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
		return QRET(0.0f);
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
		return QRET(0.0f);
	}
	// if(e.vr_gib && vr_grab_gibs_level < 2) // (vr_cvars.qc, once a frame)
	t0 = QI(E(e)->vr_gib);
	t1 = G->vr_grab_gibs_level < 2.0f;
	if (QF(t0) && t1)
	{
		// return FALSE;
		return QRET(0.0f);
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
	return QRET(QF(t0) || E(e)->vr_grenade);
}

// vr_wpnforcegrab.qc:238
int VR_Forcegrab_FindTarget (float xHand)
{
	QCPP_ENTERF(968, 8);
	// makeforward(VRGetHandRot(xHand));
	QBUILTIN(qb::makeforward, (E(G->self)->handrot * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(xHand == G->cVR_OffHand)));
	// return VR_Forcegrab_FindTargetAlong(VRGetHandPos(xHand), v_forward);
	return QRET(qc::VR_Forcegrab_FindTargetAlong((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)), G->v_forward));
}

// vr_wpnforcegrab.qc:245
int VR_Forcegrab_FindTargetAlong (glm::vec3 handPos, glm::vec3 aim)
{
	QCPP_ENTERF(969, 2);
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
	best = G->world;
	// float bestScore = 0;
	bestScore = 0.0f;
	// for(entity e = findportalcone(handPos, range, aim, minCos); e; e = e.chain)
	e = QBUILTINI(qb::findportalcone, handPos, range, aim, minCos);
	for (;;)
	{
		QCPP_LOOP(1);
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
							t1 = G->trace_ent != e;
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
								QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54166, "forcegrab: %s behind %s, skipped\n"), QF(E(e)->classname), QF(E(G->trace_ent)->classname)));
								// continue;
								goto s103002;
							}
							// float score = cosAngle - dist * 0.0002;
						}
						score = cosAngle - (dist * 0.000199999995f);
						// if(best == world || score > bestScore)
						t1 = score > bestScore;
						if ((best == G->world) || t1)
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
		e = E(e)->chain;
	}
	// return best;
	return QRET(best);
}

// vr_wpnforcegrab.qc:312
float VR_Forcegrab_Flicked (float xHand, int xTarget)
{
	QCPP_ENTERF(970, 16);
	float t3, t5;
	glm::vec3 back, pull, w, f, tip, v4, v8;
	// vector back = VRGetHandPos(xHand) - portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(xTarget));
	v4 = (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand));
	v8 = (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand));
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(xTarget));
	back = v4 - QBUILTINV(qb::portal_pullimage, v8, QV(OFS_RETURN));
	// back_z = 0;
	back.z = 0.0f;
	// vector pull = normalize(normalize(back) + '0 0 1');
	pull = qbi::normalize(qbi::normalize(back) + glm::vec3(0.0f, 0.0f, 1.0f));
	// if(VRGetHandVel(xHand) * pull >= cvar_hget(cvarh_vr_forcegrab_flick_speed))
	t3 = qdot((E(G->self)->handvel * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandvel * float(xHand == G->cVR_OffHand)), pull);
	t3 = t3 >= qbi::cvar_hget(G->cvarh_vr_forcegrab_flick_speed);
	if (QI(t3))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// makeforward(VRGetHandRot(xHand));
	QBUILTIN(qb::makeforward, (E(G->self)->handrot * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(xHand == G->cVR_OffHand)));
	// vector w = VRGetHandAVel(xHand);
	w = (E(G->self)->handavel * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandavel * float(xHand == G->cVR_OffHand));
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
	return QRET(t5);
}

// vr_wpnforcegrab.qc:340
void VR_Forcegrab_Restore (int e)
{
	QCPP_ENTERF(971, 11);
	float ternary;
	// e.movetype = e.fg_movetype;
	QSETF(e, fld::movetype, 103076, E(e)->fg_movetype);
	// e.solid = e.fg_solid;
	QSETF(e, fld::solid, 103079, E(e)->fg_solid);
	// e.think = e.fg_think;
	QSETI(e, fld::think, 103082, E(e)->fg_think);
	// e.nextthink = e.fg_think ? time + 0.02 : 0;
	if (E(e)->fg_think)
	{
		ternary = G->time + 0.0199999996f;
	}
	else
	{
		ternary = 0.0f;
	}
	QSETF(e, fld::nextthink, 103089, ternary);
	// e.fg_state = 0;
	QSETF(e, fld::fg_state, 103091, 0.0f);
	// e.fg_portal = 0;
	QSETF(e, fld::fg_portal, 103093, 0.0f);
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:354
float VR_Forcegrab_FlatFree (float xHand)
{
	QCPP_ENTERF(972, 4);
	float t0;
	bool t1;
	// return VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED) && !VR_Forcegrab_IsPulling(xHand);
	t0 = qc::VR_Hand_Free(G->self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Forcegrab_IsPulling(xHand);
	}
	return QRET(t0 && t1);
}

// vr_wpnforcegrab.qc:364
void VR_Forcegrab_FlatGrab (float xWant)
{
	QCPP_ENTERF(973, 2);
	float t1 = F(78307); // (read before written on a path: the VM's slot)
	float xHand, t0;
	int g_;
	// if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0)
	t0 = !qbi::cvar_hget(G->cvarh_vr_forcegrab_mode);
	if (!QI(t0))
	{
		t1 = !E(G->self)->ishuman;
	}
	if ((t0 || t1) || E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
			}
			// makeforward(self.v_angle);
		}
	}
	QBUILTIN(qb::makeforward, E(G->self)->v_angle);
	// entity g = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(self), v_forward);
	QSETV(OFS_PARM0, qc::VRGetHeadPos(G->self));
	QSETV(OFS_PARM1, G->v_forward);
	QCPP_CALL(103151, 2, qct::VR_Forcegrab_FindTargetAlong);
	g_ = I(OFS_RETURN);
	// if(g == world || !VR_Forcegrab_IsEligible(g))
	if (g_ == G->world || !qc::VR_Forcegrab_IsEligible(g_))
	{
		// dprint("flat grab: nothing to take where you look\n");
		QBUILTIN(qb::dprint, QSTR(54169, "flat grab: nothing to take where you look\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_AxeStick_IsStuck(g))
	t0 = qc::VR_AxeStick_IsStuck(g_) != 0.0f;
	if (QI(t0))
	{
		// VR_AxeStick_Tug(g, self, xHand);
		qc::VR_AxeStick_Tug(g_, G->self, xHand);
		// return;
		QCPP_LEAVE(); return;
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
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:411
void VR_Forcegrab_FlatPreview (float xHand)
{
	QCPP_ENTERF(974, 3);
	float t0;
	int best;
	bool t1;
	// entity best = world;
	best = G->world;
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
		QBUILTIN(qb::makeforward, E(G->self)->v_angle);
		// best = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(self), v_forward);
		QSETV(OFS_PARM0, qc::VRGetHeadPos(G->self));
		QSETV(OFS_PARM1, G->v_forward);
		QCPP_CALL(103211, 2, qct::VR_Forcegrab_FindTargetAlong);
		best = I(OFS_RETURN);
	}
	// VR_Forcegrab_Set(xHand, best, FALSE);
	qc::VR_Forcegrab_Set(xHand, best, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:433
float VR_Forcegrab_FlatDropHand (float xHand)
{
	QCPP_ENTERF(975, 9);
	float t16 = F(77527); // (read before written on a path: the VM's slot)
	float wid, flags, ternary, otherEmbed, ternary_77506, other, t15, t17;
	int blade, ternary_77504, ternary_77507, box, ternary_77510;
	bool t18;
	// if(!VRIsHandWeaponless(self, xHand))
	if (!(((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// float wid = VRGetEntWeapon(self, xHand);
		wid = (E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand));
		// float flags = VRGetEntWeaponFlags(self, xHand);
		flags = (E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand));
		// DropWeaponInHand(self, xHand, wid, flags);
		qc::DropWeaponInHand(G->self, xHand, wid, flags);
		// VRHandStopFiring(self, xHand);
		qc::VRHandStopFiring(G->self, xHand);
		// dprint(sprintf("flat drop: weapon %g out of hand %g\n", wid, xHand));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54170, "flat drop: weapon %g out of hand %g\n"), wid, xHand));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_EMBED)
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(G->self)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(G->self)->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		// entity blade = VR_Hand_BusyEnt(self, xHand);
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = E(G->self)->vr_hold_ent_off;
		}
		else
		{
			ternary_77504 = E(G->self)->vr_hold_ent_main;
		}
		blade = ternary_77504;
		// float otherEmbed = VRGetOtherHand(xHand);
		otherEmbed = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// if(VR_Hand_Kind(self, otherEmbed) == VR_HOLD_EMBED && VR_Hand_BusyEnt(self, otherEmbed) == blade)
		if (otherEmbed == G->cVR_OffHand)
		{
			ternary_77506 = E(G->self)->vr_hold_kind_off;
		}
		else
		{
			ternary_77506 = E(G->self)->vr_hold_kind_main;
		}
		t15 = ternary_77506 == G->IID_WETSUIT_;
		if (QI(t15))
		{
			if (otherEmbed == G->cVR_OffHand)
			{
				ternary_77507 = E(G->self)->vr_hold_ent_off;
			}
			else
			{
				ternary_77507 = E(G->self)->vr_hold_ent_main;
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
		return QRET(G->TRUE_);
	}
	// entity box = VR_Carry_Held(self, xHand);
	box = qc::VR_Carry_Held(G->self, xHand);
	// if(box == world)
	if (box == G->world)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(box.carry_2h && box == VR_Carry_Held(self, other))
	t17 = E(box)->carry_2h;
	t18 = t17 != 0.0f;
	if (t18)
	{
		t18 = box == qc::VR_Carry_Held(G->self, other);
	}
	if (t17 && t18)
	{
		// VR_Hand_Release(self, other, "drop");
		qc::VR_Hand_Release(G->self, other, QSTR(54173, "drop"));
	}
	// VR_Hand_Release(self, xHand, "drop");
	qc::VR_Hand_Release(G->self, xHand, QSTR(54173, "drop"));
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
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54174, "flat drop: %s let go by hand %g%s\n"), QF(E(box)->classname), xHand, ternary_77510));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_wpnforcegrab.qc:480
void VR_Forcegrab_FlatDrop ()
{
	QCPP_ENTERF(976, 2);
	// if(!VR_Forcegrab_FlatDropHand(cVR_OffHand) && !VR_Forcegrab_FlatDropHand(cVR_MainHand))
	if (!qc::VR_Forcegrab_FlatDropHand(G->cVR_OffHand) && !qc::VR_Forcegrab_FlatDropHand(G->TRUE_))
	{
		// dprint("flat drop: neither hand holds anything\n");
		QBUILTIN(qb::dprint, QSTR(54176, "flat drop: neither hand holds anything\n"));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:490
float VR_Forcegrab_CanCatch (int xPlayer, float xHand, float xArrive)
{
	QCPP_ENTERF(977, 2);
	float t0, t4, t5;
	// if(VR_FlatPlay(xPlayer))
	t0 = qc::VR_FlatPlay(xPlayer) != 0.0f;
	if (QI(t0))
	{
		// return VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED);
		return QRET(qc::VR_Hand_Free(xPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if(!VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED) || !VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
	if (!qc::VR_Hand_Free(xPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || !(((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) >=
	t4 = (E(xPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// xArrive - cvar_hget(cvarh_vr_forcegrab_catch_early);
	t5 = xArrive - qbi::cvar_hget(G->cvarh_vr_forcegrab_catch_early);
	return QRET(t4 >= t5);
}

// vr_wpnforcegrab.qc:509
void VR_Forcegrab_Distances (int e, glm::vec3 xHandPos)
{
	QCPP_ENTERF(978, 2);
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
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:520
void VR_Forcegrab_Catch (int e, int xPlayer, float xHand)
{
	QCPP_ENTERF(979, 9);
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
	QBUILTIN(qb::dprint, QF(E(e)->classname));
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
	QSETV3(e, fld::velocity, 103464, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.avelocity = '0 0 0';
	QSETV3(e, fld::avelocity, 103466, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_spin = '0 0 0';
	QSETV3(e, fld::vr_spin, 103468, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(cvar_hget(cvarh_vr_forcegrab_settle) > 0)
	t1 = qbi::cvar_hget(G->cvarh_vr_forcegrab_settle) > 0.0f;
	if (QI(t1))
	{
		// e.angles = e.fg_angles;
		QSETV3(e, fld::angles, 103475, E(e)->fg_angles);
		// grabPoint = VR_Forcegrab_GrabPoint(e);
		grabPoint = qc::VR_Forcegrab_GrabPoint(e);
	}
	// setorigin(e, handPos - (grabPoint - e.origin));
	QBUILTIN(qb::setorigin, e, handPos - (grabPoint - E(e)->origin));
	// entity oldSelf = self;
	oldSelf = G->self;
	// entity oldOther = other;
	oldOther = G->other;
	// xPlayer.touchinghand = xHand;
	QSETF(xPlayer, fld::touchinghand, 103488, xHand);
	// e.handtouch_hand = xHand;
	QSETF(e, fld::handtouch_hand, 103490, xHand);
	// e.handtouch_ent = xPlayer;
	QSETI(e, fld::handtouch_ent, 103492, xPlayer);
	// self = e;
	G->self = e;
	// other = xPlayer;
	G->other = xPlayer;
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
		G->self = xPlayer;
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
	G->self = oldSelf;
	// other = oldOther;
	G->other = oldOther;
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:580
void VR_Forcegrab_Miss (int e)
{
	QCPP_ENTERF(980, 2);
	float placed, t2;
	int p, t1;
	glm::vec3 v, v0;
	// dprint("force grab: missed ");
	QBUILTIN(qb::dprint, QSTR(54184, "force grab: missed "));
	// dprint(e.classname);
	QBUILTIN(qb::dprint, QF(E(e)->classname));
	// dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// entity p = e.fg_player;
	p = E(e)->fg_player;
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
	QSETV3(e, fld::velocity, 103595, v);
	// e.avelocity = e.avelocity * 0.5;
	QSETV3(e, fld::avelocity, 103599, E(e)->avelocity * 0.5f);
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
		QSETF(e, fld::movetype, 103611, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if(e.vr_pickup_obj)
	if (E(e)->vr_pickup_obj != 0.0f)
	{
		// e.fg_movetype = MOVETYPE_TOSS;
		QSETF(e, fld::fg_movetype, 103616, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// e.vr_rigid = 1;
		QSETF(e, fld::vr_rigid, 103618, 1.0f);
	}
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t1 = QI(E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_));
	QSETF(e, fld::flags, 103624, QF(t1));
	// e.fg_state = 2;
	QSETF(e, fld::fg_state, 103626, 2.0f);
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:643
void VR_Forcegrab_FlightThink ()
{
	QCPP_ENTERF(981, 7);
	float t1 = F(77518); // (read before written on a path: the VM's slot)
	float t2 = F(77519); // (read before written on a path: the VM's slot)
	float hand, reach, catchRadius, remaining, settle, t17;
	int p, t0;
	glm::vec3 handPos, grabOffset, target, turn, v3;
	// self.nextthink = time; // every frame
	QSETF(G->self, fld::nextthink, 103632, G->time);
	// entity p = self.fg_player;
	p = E(G->self)->fg_player;
	// float hand = self.fg_hand;
	hand = E(G->self)->fg_hand;
	// if(p.classname != "player" || p.health <= 0)
	t0 = QI(QCPP_SNE(E(p)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(p)->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// if(self.fg_state == 1)
		if (E(G->self)->fg_state == 1.0f)
		{
			// VR_Forcegrab_Miss(self);
			qc::VR_Forcegrab_Miss(G->self);
		}
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector handPos = portal_pulltarget(self, VRGetEntHandPos(p, hand), FALSE);
	handPos = QBUILTINV(qb::portal_pulltarget, G->self, (E(p)->handpos * float(hand != G->cVR_OffHand)) + (E(p)->offhandpos * float(hand == G->cVR_OffHand)), G->cVR_OffHand);
	// if(self.fg_portal < 0)
	if (E(G->self)->fg_portal < 0.0f)
	{
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore(G->self);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 103668, glm::vec3(0.0f, 0.0f, 0.0f));
		// dprint("force grab: portal pull cancelled, object dropped in its room\n");
		QBUILTIN(qb::dprint, QSTR(54185, "force grab: portal pull cancelled, object dropped in its roo..."));
		// return;
		QCPP_LEAVE(); return;
	}
	// vector grabOffset = VR_Forcegrab_GrabPoint(self) - self.origin;
	QSETV(OFS_RETURN, qc::VR_Forcegrab_GrabPoint(G->self));
	grabOffset = QV(OFS_RETURN) - E(G->self)->origin;
	// float reach = vlen(handPos - (self.origin + grabOffset));
	reach = qbi::vlen(handPos - (E(G->self)->origin + grabOffset));
	// float catchRadius = cvar_hget(cvarh_vr_forcegrab_catch_radius);
	catchRadius = qbi::cvar_hget(G->cvarh_vr_forcegrab_catch_radius);
	// if(self.fg_state == 1)
	if (E(G->self)->fg_state == 1.0f)
	{
		// if(!self.fg_portal && reach < catchRadius && VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
		t1 = (!E(G->self)->fg_portal) && (reach < catchRadius);
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Forcegrab_CanCatch(p, hand, E(G->self)->fg_arrive);
		}
		if (t1 && F(OFS_RETURN))
		{
			// VR_Forcegrab_Catch(self, p, hand);
			qc::VR_Forcegrab_Catch(G->self, p, hand);
			// return;
			QCPP_LEAVE(); return;
		}
		// float remaining = self.fg_arrive - time;
		remaining = E(G->self)->fg_arrive - G->time;
		// if(remaining <= 0.001)
		if (remaining <= 0.00100000005f)
		{
			// dprint("force grab: arrived, ");
			QBUILTIN(qb::dprint, QSTR(54187, "force grab: arrived, "));
			// VR_Forcegrab_Distances(self, handPos);
			qc::VR_Forcegrab_Distances(G->self, handPos);
			// VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED), VR_HandGrabUtil_IsHandGrabbing(p, hand),
			t1 = qc::VR_Hand_Free(p, hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t17 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (hand != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (hand == G->cVR_OffHand));
			// self.fg_arrive - VR_HandGrabUtil_Impl_GetLastGrabTime(p, hand)));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54188, "force grab: hand %g free %g, gripping %g, grip pressed %.3f ..."), hand, t1, t17, E(G->self)->fg_arrive - ((E(p)->mainhand_lastgrabtime * (hand != G->cVR_OffHand)) + (E(p)->offhand_lastgrabtime * (hand == G->cVR_OffHand)))));
			// VR_Forcegrab_Miss(self);
			qc::VR_Forcegrab_Miss(G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// vector target = handPos - grabOffset;
		target = handPos - grabOffset;
		// self.velocity = (target - self.origin) * (1 / remaining);
		v3 = (target - E(G->self)->origin) * (1.0f / remaining);
		QSETV3(G->self, fld::velocity, 103756, v3);
		// self.velocity_z = self.velocity_z + 0.5 * self.fg_gravity * remaining;
		t1 = E(G->self)->velocity.z + ((0.5f * E(G->self)->fg_gravity) * remaining);
		QSETF(G->self, fld::velocity_z, 103763, t1);
		// float settle = cvar_hget(cvarh_vr_forcegrab_settle);
		settle = qbi::cvar_hget(G->cvarh_vr_forcegrab_settle);
		// if(settle > 0 && remaining < settle)
		if ((settle > 0.0f) && (remaining < settle))
		{
			// vector turn = self.fg_angles - self.angles;
			turn = E(G->self)->fg_angles - E(G->self)->angles;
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
			QSETV3(G->self, fld::avelocity, 103789, v3);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.fg_portal && time < self.fg_arrive + cvar_hget(cvarh_vr_forcegrab_catch_late) && reach < catchRadius * 1.5 &&
	t1 = !E(G->self)->fg_portal;
	if (QI(t1))
	{
		t2 = E(G->self)->fg_arrive;
		t2 = t2 + qbi::cvar_hget(G->cvarh_vr_forcegrab_catch_late);
		t2 = G->time < t2;
	}
	t1 = (t1 && t2) && reach < (catchRadius * 1.5f);
	if (QI(t1))
	{
		// VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
		F(OFS_RETURN) = qc::VR_Forcegrab_CanCatch(p, hand, E(G->self)->fg_arrive);
	}
	if (t1 && F(OFS_RETURN))
	{
		// VR_Forcegrab_Catch(self, p, hand);
		qc::VR_Forcegrab_Catch(G->self, p, hand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time >= self.fg_arrive + 0.4)
	if (G->time >= (E(G->self)->fg_arrive + 0.400000006f))
	{
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore(G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:728
void VR_Forcegrab_Launch (int e, float xHand)
{
	QCPP_ENTERF(982, 2);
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
	handPos = QBUILTINV(qb::portal_pulltarget, e, (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)), G->TRUE_);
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
	QSETF(e, fld::fg_movetype, 103883, E(e)->movetype);
	// e.fg_origin = e.origin;
	QSETV3(e, fld::fg_origin, 103886, E(e)->origin);
	// e.fg_angles = e.angles;
	QSETV3(e, fld::fg_angles, 103889, E(e)->angles);
	// e.fg_solid = e.solid;
	QSETF(e, fld::fg_solid, 103892, E(e)->solid);
	// e.fg_think = e.think;
	QSETI(e, fld::fg_think, 103895, E(e)->think);
	// e.fg_player = self;
	QSETI(e, fld::fg_player, 103897, G->self);
	// e.fg_hand = xHand;
	QSETF(e, fld::fg_hand, 103899, xHand);
	// e.fg_state = 1;
	QSETF(e, fld::fg_state, 103901, 1.0f);
	// e.fg_arrive = time + flight;
	QSETF(e, fld::fg_arrive, 103904, G->time + flight);
	// e.fg_gravity = 8 * arc / (flight * flight);
	t1 = (8.0f * arc) / (flight * flight);
	QSETF(e, fld::fg_gravity, 103909, t1);
	// if(e.throwhit == QVR_THROWHIT_NEVER_HIT)
	if (E(e)->throwhit == G->cVR_OffHand)
	{
		// e.throwhit = QVR_THROWHIT_HIT;
		QSETF(e, fld::throwhit, 103914, G->TRUE_);
	}
	// e.owner = self; // does not land on the player's head
	QSETI(e, fld::owner, 103916, G->self);
	// e.movetype = MOVETYPE_NOCLIP;
	QSETF(e, fld::movetype, 103918, G->FL_CLIENT_);
	// e.solid = SOLID_NOT;
	QSETF(e, fld::solid, 103920, 0.0f);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t1 = E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
	QSETF(e, fld::flags, 103926, t1);
	// e.vr_spin = '0 0 0';
	QSETV3(e, fld::vr_spin, 103928, glm::vec3(0.0f, 0.0f, 0.0f));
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
	QSETI(e, fld::think, 103942, G->VR_Forcegrab_FlightThink);
	// e.nextthink = time;
	QSETF(e, fld::nextthink, 103944, G->time);
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// sound(e, CHAN_AUTO, "forcegrab.wav", 0.65, ATTN_NORM);
	qc::sound(e, G->cVR_OffHand, QSTR(54190, "forcegrab.wav"), 0.649999976f, G->TRUE_);
	// VR_Haptic_ForceLaunch(xHand);
	qc::VR_Haptic_ForceLaunch(xHand);
	// dprint("force grab: ");
	QBUILTIN(qb::dprint, QSTR(54191, "force grab: "));
	// dprint(e.classname);
	QBUILTIN(qb::dprint, QF(E(e)->classname));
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
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:792
void VR_Forcegrab_PortalTest (glm::vec3 at)
{
	QCPP_ENTERF(983, 1);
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
	QSETF(g_, fld::movetype, 103985, G->MOVETYPE_BOUNCE_);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable(g_);
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable(g_, 1.0f);
	// setorigin(g, at);
	QBUILTIN(qb::setorigin, g_, at);
	// g.velocity = '0 0 0';
	QSETV3(g_, fld::velocity, 103995, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.owner = world;
	QSETI(g_, fld::owner, 103997, G->world);
	// g.flags = g.flags | FL_ONGROUND;
	QSETF(g_, fld::flags, 104001, (float)((int)E(g_)->flags | (int)G->FL_ONGROUND_));
	// makeforward(VRGetHandRot(cVR_MainHand));
	QBUILTIN(qb::makeforward, (E(G->self)->handrot * 1.0f) + (E(G->self)->offhandrot * 0.0f));
	// vector image = portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g));
	v7 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(g_));
	image = QBUILTINV(qb::portal_pullimage, v7, QV(OFS_RETURN));
	// vector delta = image - VRGetHandPos(cVR_MainHand);
	delta = image - ((E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f));
	// float eligible = VR_Forcegrab_IsEligible(g);
	eligible = qc::VR_Forcegrab_IsEligible(g_);
	// normalize(delta) * v_forward, cvar_hget(cvarh_vr_forcegrab_cone), VRGetHandPos(cVR_MainHand), v_forward));
	QSETV(OFS_RETURN, qbi::normalize(delta));
	t0 = QI(qdot(QV(OFS_RETURN), G->v_forward));
	t1 = QI(qbi::cvar_hget(G->cvarh_vr_forcegrab_cone));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54195, "portalpulltest: eligible=%g cos=%g cone=%g hand=%v aim=%v\n"), eligible, t0, t1, (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f), G->v_forward));
	// entity selected = VR_Forcegrab_FindTarget(cVR_MainHand);
	selected = qc::VR_Forcegrab_FindTarget(G->TRUE_);
	// bprint(sprintf("portalpulltest: selected=%g image=%v point=%v\n", selected == g,
	t0 = QI(selected == g_);
	// portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g)), VR_Forcegrab_Centre(g)));
	v16 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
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
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:821
void VR_Forcegrab_HandFrame (float xHand)
{
	QCPP_ENTERF(984, 3);
	float t10 = F(77523); // (read before written on a path: the VM's slot)
	float t13 = F(77526); // (read before written on a path: the VM's slot)
	float t19 = F(77532); // (read before written on a path: the VM's slot)
	float ternary, trigger, t0, t7, t12, t14, t16, t17, t20;
	int target, best;
	glm::vec3 v3, v6;
	// if(VR_FoeGrab_HandHolds(self, xHand))
	t0 = qc::VR_FoeGrab_HandHolds(G->self, xHand) != 0.0f;
	if (QI(t0))
	{
		// if(xHand == cVR_OffHand) { self.offhand_fgheldfoe = time; self.offhand_fgrearm = TRUE; }
		if (xHand == G->cVR_OffHand)
		{
			QSETF(G->self, fld::offhand_fgheldfoe, 104092, G->time);
			QSETF(G->self, fld::offhand_fgrearm, 104094, G->TRUE_);
			// else                     { self.mainhand_fgheldfoe = time; self.mainhand_fgrearm = TRUE; }
		}
		else
		{
			QSETF(G->self, fld::mainhand_fgheldfoe, 104097, G->time);
			QSETF(G->self, fld::mainhand_fgrearm, 104099, G->TRUE_);
			// if(time < (xHand == cVR_OffHand ? self.offhand_fgheldfoe : self.mainhand_fgheldfoe) + cVR_Forcegrab_AfterFoe)
		}
	}
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(G->self)->offhand_fgheldfoe;
	}
	else
	{
		ternary = E(G->self)->mainhand_fgheldfoe;
	}
	if (G->time < (ternary + G->cVR_Forcegrab_AfterFoe))
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
		// VR_Forcegrab_WaitsForRelease(xHand, VRGetFireButtonPressed(xHand)); // (the trigger let go meanwhile counts)
		qc::VR_Forcegrab_WaitsForRelease(xHand, (E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VRHasBit(self.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING) || VRHasBit(self.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING))
	t7 = !(!(float)((int)E(G->self)->vrbits0 & (int)32768.0f));
	if (!(t7 != 0.0f))
	{
		t10 = !(!(float)((int)E(G->self)->vrbits0 & (int)65536.0f));
	}
	if (t7 || t10)
	{
		// if(VRGetFireButtonPressed(xHand) && cvar_hget(cvarh_developer) >= 2)
		t14 = (E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand));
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
		qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0 ||
	t12 = !qbi::cvar_hget(G->cvarh_vr_forcegrab_mode);
	if (!QI(t12))
	{
		t13 = !E(G->self)->ishuman;
	}
	t12 = t12 || t13;
	if (!QI(t12))
	{
		t13 = E(G->self)->health <= 0.0f;
	}
	t12 = t12 || t13;
	if (!QI(t12))
	{
		// !VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED))
		t13 = !qc::VR_Hand_Free(G->self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t12 || t13)
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_FlatPlay(self))
	t12 = qc::VR_FlatPlay(G->self) != 0.0f;
	if (QI(t12))
	{
		// VR_Forcegrab_FlatPreview(xHand);
		qc::VR_Forcegrab_FlatPreview(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity target = VR_Forcegrab_GetTarget(xHand);
	target = qc::VR_Forcegrab_GetTarget(xHand);
	// float trigger = VRGetFireButtonPressed(xHand);
	trigger = (E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand));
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
		qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_Forcegrab_IsHandBusy(self, xHand))
	t16 = qc::VR_Forcegrab_IsHandBusy(G->self, xHand) != 0.0f;
	if (QI(t16))
	{
		// if(!trigger || !VR_Forcegrab_IsEligible(target) ||
		t16 = !trigger || !qc::VR_Forcegrab_IsEligible(target);
		if (!QI(t16))
		{
			// vlen(portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(target)) - VRGetHandPos(xHand)) >
			v3 = (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand));
			QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(target));
			v6 = QBUILTINV(qb::portal_pullimage, v3, QV(OFS_RETURN));
			F(OFS_RETURN) = qbi::vlen(v6 - ((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand))));
			// cvar_hget(cvarh_vr_forcegrab_distance) * 1.25)
			t19 = F(OFS_RETURN);
			t20 = qbi::cvar_hget(G->cvarh_vr_forcegrab_distance) * 1.25f;
			t19 = t19 > t20;
		}
		if (t16 || t19)
		{
			// VR_Forcegrab_Set(xHand, world, FALSE);
			qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
			// return;
			QCPP_LEAVE(); return;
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
				qc::VR_AxeStick_Tug(target, G->self, xHand);
				// VR_Forcegrab_Set(xHand, world, FALSE);
				qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
				// return;
				QCPP_LEAVE(); return;
			}
			// VR_Forcegrab_Launch(target, xHand);
			qc::VR_Forcegrab_Launch(target, xHand);
			// VR_Forcegrab_Set(xHand, world, FALSE);
			qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
			// VR_Forcegrab_SetPulled(xHand, target);
			qc::VR_Forcegrab_SetPulled(xHand, target);
			// return;
			QCPP_LEAVE(); return;
		}
		// particle2(VR_Forcegrab_GrabPoint(target), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
		QSETV(OFS_PARM0, qc::VR_Forcegrab_GrabPoint(target));
		QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
		F(OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		F(OFS_PARM3) = 1.0f;
		QCPP_BUILTIN(104294, 4, 67); // particle2
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if ((((!(!(float)((int)E(G->self)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(G->self)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))) != 0.0f)
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity best = VR_Forcegrab_FindTarget(xHand);
	best = qc::VR_Forcegrab_FindTarget(xHand);
	// if(best != target && best != world && cvar_hget(cvarh_vr_forcegrab_eligible_haptics))
	if (((best != target) && (best != G->world)) && qbi::cvar_hget(G->cvarh_vr_forcegrab_eligible_haptics))
	{
		// VR_Haptic_ForceEligible(xHand);
		qc::VR_Haptic_ForceEligible(xHand);
	}
	// if(best == world)
	if (best == G->world)
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set(xHand, G->world, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(trigger)
	if (trigger != 0.0f)
	{
		// VR_Forcegrab_Set(xHand, best, TRUE);
		qc::VR_Forcegrab_Set(xHand, best, G->TRUE_);
		// VR_Haptic_ForceTarget(xHand);
		qc::VR_Haptic_ForceTarget(xHand);
		// return;
		QCPP_LEAVE(); return;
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
	QCPP_LEAVE(); return;
}

// vr_wpnforcegrab.qc:937
void W_Frame_Forcegrab ()
{
	QCPP_ENTERF(985, 2);
	// VR_Forcegrab_HandFrame(cVR_MainHand);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(104367, 1, qct::VR_Forcegrab_HandFrame);
	// VR_Forcegrab_HandFrame(cVR_OffHand);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(104369, 1, qct::VR_Forcegrab_HandFrame);
	// }
	QCPP_LEAVE(); return;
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
