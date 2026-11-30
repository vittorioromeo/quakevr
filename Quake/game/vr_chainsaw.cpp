// vr_chainsaw.cpp -- the game code of QuakeC's vr_chainsaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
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
constexpr int vr_saw_loop2 = 2210;
constexpr int vr_saw_loop = 2209;
constexpr int classname = 28;
constexpr int weaponflags = 124;
constexpr int vr_saw_prop_on = 2228;
constexpr int vr_saw_smoke_last = 2230;
constexpr int vr_saw_smoke_due = 2229;
constexpr int vr_saw_kick_next = 2231;
constexpr int vr_saw_kicks = 2232;
constexpr int vr_depleted = 1095;
constexpr int vr_saw_kick_from = 2233;
constexpr int vr_saw_victim = 2222;
constexpr int vr_saw_at = 2223;
constexpr int vr_saw_pulls2 = 2219;
constexpr int vr_saw_fails2 = 2221;
constexpr int vr_saw_pulls = 2218;
constexpr int vr_saw_fails = 2220;
constexpr int vr_saw_cord_prev = 2217;
constexpr int vr_saw_click_next2 = 2227;
constexpr int vr_saw_click_next = 2226;
constexpr int vr_saw_cut_next2 = 2212;
constexpr int vr_saw_cut_last2 = 2214;
constexpr int vr_saw_cut_next = 2211;
constexpr int vr_saw_cut_last = 2213;
constexpr int vr_saw_buzz_next2 = 2216;
constexpr int vr_saw_buzz_next = 2215;
constexpr int touchinghand = 344;
constexpr int handtouch_hand = 345;
constexpr int handtouch_ent = 346;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int sprintf = 65;
constexpr int modelpoint = 147;
constexpr int particle2 = 67;
constexpr int traceline = 15;
constexpr int physicspush = 148;
constexpr int makevectors = 2;
constexpr int findradius = 20;
constexpr int hitmodel_segment = 210;
constexpr int bprint = 21;
} // namespace qb
} // namespace

namespace qc
{

// vr_chainsaw.qc:77
void VR_Chainsaw_Precache ()
{
	QCPP_ENTERF(3321, 2);
	// precache_model("progs/v_chainsaw.mdl");
	I(OFS_PARM0) = QSTR(54129, "progs/v_chainsaw.mdl");
	QCPP_BUILTIN(225700, 1, 19); // precache_model
	// precache_sound("vr/saw_pull_weak.wav"); // the cord pulled, the engine turned over and not firing
	I(OFS_PARM0) = QSTR(57683, "vr/saw_pull_weak.wav");
	QCPP_BUILTIN(225702, 1, 18); // precache_sound
	// precache_sound("vr/saw_pull.wav");      // a strong pull: its zip, the engine firing a moment and dying
	I(OFS_PARM0) = QSTR(57684, "vr/saw_pull.wav");
	QCPP_BUILTIN(225704, 1, 18); // precache_sound
	// precache_sound("vr/saw_start.wav");     // the cord pulled and the engine catching, then idling (its loop)
	I(OFS_PARM0) = QSTR(57685, "vr/saw_start.wav");
	QCPP_BUILTIN(225706, 1, 18); // precache_sound
	// precache_sound("vr/saw_idle.wav");      // idling (a loop)
	I(OFS_PARM0) = QSTR(57686, "vr/saw_idle.wav");
	QCPP_BUILTIN(225708, 1, 18); // precache_sound
	// precache_sound("vr/saw_run.wav");       // the chain running (a loop)
	I(OFS_PARM0) = QSTR(57687, "vr/saw_run.wav");
	QCPP_BUILTIN(225710, 1, 18); // precache_sound
	// precache_sound("vr/saw_cut.wav");       // and cutting (a loop)
	I(OFS_PARM0) = QSTR(57688, "vr/saw_cut.wav");
	QCPP_BUILTIN(225712, 1, 18); // precache_sound
	// precache_sound("vr/saw_stall.wav"); // out of fuel
	I(OFS_PARM0) = QSTR(57689, "vr/saw_stall.wav");
	QCPP_BUILTIN(225714, 1, 18); // precache_sound
	// precache_sound("misc/null.wav");
	I(OFS_PARM0) = QSTR(54326, "misc/null.wav");
	QCPP_BUILTIN(225716, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:91
float VR_Saw_Loop (float xHand)
{
	QCPP_ENTERF(3322, 2);
	float ternary;
	// float(float xHand) VR_Saw_Loop = { return xHand == cVR_OffHand ? self.vr_saw_loop2 : self.vr_saw_loop; };
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(G->self)->vr_saw_loop2;
		return QRET(ternary);
	}
	ternary = E(G->self)->vr_saw_loop;
	return QRET(ternary);
}

// vr_chainsaw.qc:94
void VR_Saw_SetLoop (float xHand, float xLoop)
{
	QCPP_ENTERF(3323, 2);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_saw_loop2 = xLoop;
		QSETF(G->self, fld::vr_saw_loop2, 225726, xLoop);
		// };
		QCPP_LEAVE(); return;
	}
	// self.vr_saw_loop = xLoop;
	QSETF(G->self, fld::vr_saw_loop, 225729, xLoop);
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:108
void VR_Saw_SoundsLive ()
{
	QCPP_ENTERF(3324, 1);
	int e;
	// if(!vr_saw_sounds_live)
	if (!QI(G->vr_saw_sounds_live))
	{
		// vr_saw_sounds_live = TRUE;
		G->vr_saw_sounds_live = G->TRUE_;
		// vr_saw_replay_at = time + 0.5;
		G->vr_saw_replay_at = G->time + 0.5f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!vr_saw_replay_at || time < vr_saw_replay_at)
	if ((!G->vr_saw_replay_at) || (G->time < G->vr_saw_replay_at))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_saw_replay_at = 0;
	G->vr_saw_replay_at = 0.0f;
	// VR_Saw_Debug("chainsaw: loops played again (a new map or a loaded game)\n");
	qc::VR_Saw_Debug(QSTR(57690, "chainsaw: loops played again (a new map or a loaded game)\n"));
	// entity e = VR_Player();
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// e.vr_saw_loop = VR_SAW_LOOP_NONE;
		QSETF(e, fld::vr_saw_loop, 225750, 0.0f);
		// e.vr_saw_loop2 = VR_SAW_LOOP_NONE;
		QSETF(e, fld::vr_saw_loop2, 225752, 0.0f);
		// e = VR_NextPlayer(e);
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:132
void VR_Saw_Silence (float xHand)
{
	QCPP_ENTERF(3325, 2);
	// if(VR_Saw_Loop(xHand) != VR_SAW_LOOP_NONE)
	F(OFS_RETURN) = qc::VR_Saw_Loop(xHand);
	if (F(OFS_RETURN) != G->cVR_OffHand)
	{
		// sound(self, VRGetGunChannel(xHand), "misc/null.wav", 1, ATTN_NORM);
		qc::sound(G->self, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
		// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_NONE);
		qc::VR_Saw_SetLoop(xHand, G->cVR_OffHand);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:142
void VR_Chainsaw_Silence ()
{
	QCPP_ENTERF(3326, 1);
	// VR_Saw_SoundsLive();
	QCPP_CALL(225779, 0, qct::VR_Saw_SoundsLive);
	// VR_Saw_Silence(cVR_MainHand);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(225781, 1, qct::VR_Saw_Silence);
	// VR_Saw_Silence(cVR_OffHand);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(225783, 1, qct::VR_Saw_Silence);
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:149
void VR_Saw_Debug (int xWhat)
{
	QCPP_ENTERF(3327, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_debug_chainsaw))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_chainsaw) != 0.0f;
	if (t0)
	{
		// dprint(xWhat);
		QBUILTIN(qb::dprint, xWhat);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:156
int VR_Saw_HandName (float xHand)
{
	QCPP_ENTERF(3328, 2);
	int ternary;
	// string(float xHand) VR_Saw_HandName = { return xHand == cVR_OffHand ? "off" : "main"; };
	if (xHand == G->cVR_OffHand)
	{
		ternary = QSTR(53501, "off");
		return QRET(ternary);
	}
	ternary = QSTR(53500, "main");
	return QRET(ternary);
}

// vr_chainsaw.qc:175
void VR_Saw_PropRuns (int xProp)
{
	QCPP_ENTERF(3329, 20);
	// xProp.weaponflags = xProp.weaponflags | QVR_WPNFLAG_SAW_RUNNING;
	QSETF(xProp, fld::weaponflags, 225800, (float)((int)E(xProp)->weaponflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// xProp.vr_saw_prop_on = time;
	QSETF(xProp, fld::vr_saw_prop_on, 225802, G->time);
	// xProp.vr_saw_smoke_last = 0; // (its smoke and its kicks from now: VR_Saw_PropEngine)
	QSETF(xProp, fld::vr_saw_smoke_last, 225804, 0.0f);
	// xProp.vr_saw_smoke_due = 0;
	QSETF(xProp, fld::vr_saw_smoke_due, 225806, 0.0f);
	// xProp.vr_saw_kick_next = 0;
	QSETF(xProp, fld::vr_saw_kick_next, 225808, 0.0f);
	// xProp.vr_saw_kicks = 0;
	QSETF(xProp, fld::vr_saw_kicks, 225810, 0.0f);
	// sound(xProp, CHAN_WEAPON, "vr/saw_idle.wav", 1, ATTN_NORM);
	qc::sound(xProp, G->TRUE_, QSTR(57686, "vr/saw_idle.wav"), 1.0f, G->TRUE_);
	// VR_Saw_Debug(sprintf("chainsaw: let go running: runs on %g s, fuel %g\n", cvar_hget(cvarh_vr_chainsaw_drop_run),
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_chainsaw_drop_run);
	// xProp.weaponinst.wi_clip));
	qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57691, "chainsaw: let go running: runs on %g s, fuel %g\n"), F(OFS_RETURN), E(E(xProp)->weaponinst)->wi_clip)));
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:189
void VR_Saw_PropSettle (int xProp, float xStop)
{
	QCPP_ENTERF(3330, 6);
	float t1;
	int t0;
	// max(0, xProp.weaponinst.wi_clip - (time - xProp.vr_saw_prop_on) * cvar_hget(cvarh_vr_chainsaw_idle_fuel_use)));
	t0 = QI(E(E(xProp)->weaponinst)->wi_clip);
	t1 = G->time - E(xProp)->vr_saw_prop_on;
	t1 = t1 * qbi::cvar_hget(G->cvarh_vr_chainsaw_idle_fuel_use);
	F(OFS_RETURN) = qbi::max_(0.0f, QF(t0) - t1);
	qc::WeaponInst_SetClip(QI(QF(E(xProp)->weaponinst)), F(OFS_RETURN));
	// xProp.vr_depleted = VR_Weapon_Spent(xProp.weapon, xProp.weaponinst); // (its last fuel burnt lying: spent)
	F(OFS_RETURN) = qc::VR_Weapon_Spent(E(xProp)->weapon, QI(QF(E(xProp)->weaponinst)));
	QSETF(xProp, fld::vr_depleted, 225845, F(OFS_RETURN));
	// if(xStop)
	if (xStop != 0.0f)
	{
		// xProp.vr_saw_prop_on = 0;
		QSETF(xProp, fld::vr_saw_prop_on, 225849, 0.0f);
		// xProp.weaponflags = xProp.weaponflags - (xProp.weaponflags & QVR_WPNFLAG_SAW_STATE);
		t0 = QI(E(xProp)->weaponflags - (float)((int)E(xProp)->weaponflags & (int)G->IID_EMPATHY_SHIELDS_));
		QSETF(xProp, fld::weaponflags, 225855, QF(t0));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:202
void VR_Saw_PropStop (int xProp)
{
	QCPP_ENTERF(3331, 3);
	// if(xProp.vr_saw_prop_on)
	if (E(xProp)->vr_saw_prop_on != 0.0f)
	{
		// VR_Saw_PropSettle(xProp, TRUE);
		qc::VR_Saw_PropSettle(xProp, G->TRUE_);
		// sound(xProp, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM);
		qc::sound(xProp, G->TRUE_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:212
void VR_Saw_PropTaken (int xProp)
{
	QCPP_ENTERF(3332, 3);
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float t0;
	int ternary;
	// if(xProp.vr_saw_prop_on)
	if (E(xProp)->vr_saw_prop_on != 0.0f)
	{
		// VR_Saw_PropSettle(xProp, xProp.weaponinst.wi_clip <= 0 || time >= xProp.vr_saw_prop_on + cvar_hget(cvarh_vr_chainsaw_drop_run));
		t0 = E(E(xProp)->weaponinst)->wi_clip <= 0.0f;
		if (!QI(t0))
		{
			t1 = E(xProp)->vr_saw_prop_on;
			t1 = t1 + qbi::cvar_hget(G->cvarh_vr_chainsaw_drop_run);
			t1 = G->time >= t1;
		}
		qc::VR_Saw_PropSettle(xProp, float(t0 || t1));
		// if(xProp.weaponflags & QVR_WPNFLAG_SAW_RUNNING)
		if ((float)((int)E(xProp)->weaponflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// xProp.vr_saw_prop_on = 0; // (the hand runs it now)
			QSETF(xProp, fld::vr_saw_prop_on, 225891, 0.0f);
		}
		// sound(xProp, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM);
		qc::sound(xProp, G->TRUE_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
		// (xProp.weaponflags & QVR_WPNFLAG_SAW_RUNNING) ? "running" : "stopped", xProp.weaponinst.wi_clip));
		if ((float)((int)E(xProp)->weaponflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ternary = QSTR(57693, "running");
		}
		else
		{
			ternary = QSTR(57694, "stopped");
		}
		qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57692, "chainsaw: taken back %s, fuel %g\n"), ternary, E(E(xProp)->weaponinst)->wi_clip)));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:232
void VR_Saw_PropEngine ()
{
	QCPP_ENTERF(3333, 3);
	float dt, ternary, n, kick, t0, t5;
	glm::vec3 at, out, spot, dir, v0, v1;
	// float dt = self.vr_saw_smoke_last ? min(max(0, time - self.vr_saw_smoke_last), 0.1) : 0;
	if (E(G->self)->vr_saw_smoke_last != 0.0f)
	{
		t0 = qbi::min_(qbi::max_(0.0f, G->time - E(G->self)->vr_saw_smoke_last), 0.100000001f);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	dt = ternary;
	// self.vr_saw_smoke_last = time;
	QSETF(G->self, fld::vr_saw_smoke_last, 225930, G->time);
	// self.vr_saw_smoke_due = self.vr_saw_smoke_due + max(0, cvar_hget(cvarh_vr_chainsaw_smoke)) * dt;
	t0 = E(G->self)->vr_saw_smoke_due;
	t5 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_chainsaw_smoke)) * dt;
	t0 = t0 + t5;
	t5 = QF(QCPP_ADDRESS(G->self, fld::vr_saw_smoke_due, 225940));
	QCPP_STOREP(QI(t5), QI(t0));
	// if(self.vr_saw_smoke_due >= 1)
	if (E(G->self)->vr_saw_smoke_due >= 1.0f)
	{
		// float n = floor(self.vr_saw_smoke_due);
		n = qbi::floor(E(G->self)->vr_saw_smoke_due);
		// self.vr_saw_smoke_due = self.vr_saw_smoke_due - n;
		t5 = QF(QCPP_ADDRESS(G->self, fld::vr_saw_smoke_due, 225950));
		QCPP_STOREP(QI(t5), QI(E(G->self)->vr_saw_smoke_due - n));
		// vector at = modelpoint(self, self.angles, VR_SAW_EXHAUST);
		at = QBUILTINV(qb::modelpoint, G->self, E(G->self)->angles, G->VR_SAW_EXHAUST_);
		// vector out = normalize(modelpoint(self, self.angles, VR_SAW_EXHAUST + VR_SAW_EXHAUST_OUT) - at);
		out = qbi::normalize(QBUILTINV(qb::modelpoint, G->self, E(G->self)->angles, glm::vec3(25.0f, -10.0f, 2.4000001f)) - at);
		// particle2(self.origin + at, out, QVR_PARTICLE_PRESET_SAWSMOKE, n);
		QBUILTIN(qb::particle2, E(G->self)->origin + at, out, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, n);
	}
	// float kick = cvar_hget(cvarh_vr_chainsaw_shake_ground);
	kick = qbi::cvar_hget(G->cvarh_vr_chainsaw_shake_ground);
	// if(kick <= 0 || time < self.vr_saw_kick_next)
	if (kick <= 0.0f || G->time < E(G->self)->vr_saw_kick_next)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.vr_saw_kick_next = time + VR_SAW_KICK_TICK;
	t5 = QF(QCPP_ADDRESS(G->self, fld::vr_saw_kick_next, 225981));
	QCPP_STOREP(QI(t5), QI(G->time + G->VR_MELEE_FREE_GRIP_));
	// traceline(self.origin, self.origin - '0 0 24', TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 24.0f), G->TRUE_, G->self);
	// if(trace_fraction == 1 || vlen(self.velocity) > 40)
	if (G->trace_fraction == 1.0f || qbi::vlen(E(G->self)->velocity) > 40.0f)
	{
		// return; // (still in the air, or bouncing, rolling)
		QCPP_LEAVE(); return;
	}
	// if(self.vr_saw_kicks == 20) // (settled by then: what the kicks themselves walk it)
	if (E(G->self)->vr_saw_kicks == 20.0f)
	{
		// self.vr_saw_kick_from = self.origin;
		QSETV3(G->self, fld::vr_saw_kick_from, 226002, E(G->self)->origin);
	}
	// vector spot = VR_SAW_BLOCK;
	spot = G->VR_SAW_BLOCK_;
	// spot_x = spot_x + crandom() * 10;
	t0 = qc::crandom() * 10.0f;
	spot.x = spot.x + t0;
	// spot_y = spot_y + crandom() * 8;
	t0 = qc::crandom() * 8.0f;
	spot.y = spot.y + t0;
	// vector dir = '0 0 1';
	dir = glm::vec3(0.0f, 0.0f, 1.0f);
	// dir_x = crandom() * 0.35;
	dir.x = qc::crandom() * 0.349999994f;
	// dir_y = crandom() * 0.35;
	dir.y = qc::crandom() * 0.349999994f;
	// if(physicspush(self, self.origin + modelpoint(self, self.angles, spot), normalize(dir) * kick * VRMetersToUnits()))
	v0 = E(G->self)->origin;
	v0 = v0 + QBUILTINV(qb::modelpoint, G->self, E(G->self)->angles, spot);
	v1 = qbi::normalize(dir) * kick;
	v1 = v1 * qc::VRMetersToUnits();
	t0 = QBUILTINF(qb::physicspush, G->self, v0, v1) != 0.0f;
	if (QI(t0))
	{
		// self.vr_saw_kicks = self.vr_saw_kicks + 1;
		QSETF(G->self, fld::vr_saw_kicks, 226035, E(G->self)->vr_saw_kicks + 1.0f);
	}
	// if(!(self.vr_saw_kicks & 7))
	if (!QI((float)((int)E(G->self)->vr_saw_kicks & (int)7.0f)))
	{
		// vlen(self.velocity)));
		F(OFS_RETURN) = qbi::vlen(E(G->self)->velocity);
		qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57698, "chainsaw: lying running: kick %g at %v, velocity %g\n"), E(G->self)->vr_saw_kicks, E(G->self)->origin, F(OFS_RETURN))));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:279
void VR_Saw_PropThink ()
{
	QCPP_ENTERF(3334, 2);
	float left, t0, t1;
	// if(!self.vr_saw_prop_on)
	if (!QI(E(G->self)->vr_saw_prop_on))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float left = self.weaponinst.wi_clip - (time - self.vr_saw_prop_on) * cvar_hget(cvarh_vr_chainsaw_idle_fuel_use);
	t0 = E(E(G->self)->weaponinst)->wi_clip;
	t1 = G->time - E(G->self)->vr_saw_prop_on;
	t1 = t1 * qbi::cvar_hget(G->cvarh_vr_chainsaw_idle_fuel_use);
	left = t0 - t1;
	// if(left > 0 && time < self.vr_saw_prop_on + cvar_hget(cvarh_vr_chainsaw_drop_run))
	t0 = left > 0.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->vr_saw_prop_on;
		t1 = t1 + qbi::cvar_hget(G->cvarh_vr_chainsaw_drop_run);
		t1 = G->time < t1;
	}
	if (t0 && t1)
	{
		// VR_Saw_PropEngine();
		qc::VR_Saw_PropEngine();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_saw_kicks)
	if (E(G->self)->vr_saw_kicks != 0.0f)
	{
		// vlen(self.origin - self.vr_saw_kick_from)));
		F(OFS_RETURN) = qbi::vlen(E(G->self)->origin - E(G->self)->vr_saw_kick_from);
		qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57699, "chainsaw: let go: %g kicks on the ground walked it %g units ..."), E(G->self)->vr_saw_kicks, F(OFS_RETURN))));
	}
	// self.vr_saw_kicks = 0;
	QSETF(G->self, fld::vr_saw_kicks, 226085, 0.0f);
	// self.vr_saw_smoke_last = 0;
	QSETF(G->self, fld::vr_saw_smoke_last, 226087, 0.0f);
	// self.vr_saw_smoke_due = 0;
	QSETF(G->self, fld::vr_saw_smoke_due, 226089, 0.0f);
	// VR_Saw_PropSettle(self, TRUE);
	qc::VR_Saw_PropSettle(G->self, G->TRUE_);
	// sound(self, CHAN_WEAPON, "vr/saw_stall.wav", 1, ATTN_NORM); // (the engine dying: replaces the idle's loop)
	qc::sound(G->self, G->TRUE_, QSTR(57689, "vr/saw_stall.wav"), 1.0f, G->TRUE_);
	// VR_Saw_Debug(sprintf("chainsaw: let go: its engine stopped, fuel %g\n", self.weaponinst.wi_clip));
	qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57700, "chainsaw: let go: its engine stopped, fuel %g\n"), E(E(G->self)->weaponinst)->wi_clip)));
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:305
void VR_DropOgreChainsaw ()
{
	QCPP_ENTERF(3335, 2);
	float least, t0;
	glm::vec3 from, at, vel, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// vector from = self.origin + '0 0 8';
	from = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f);
	// vector at = self.origin - v_forward * 12 - v_right * 16 + '0 0 8';
	v0 = E(G->self)->origin - (G->v_forward * 12.0f);
	at = (v0 - (G->v_right * 16.0f)) + glm::vec3(0.0f, 0.0f, 8.0f);
	// traceline(from, at, TRUE, self);
	QBUILTIN(qb::traceline, from, at, G->TRUE_, G->self);
	// at = trace_endpos + (from - trace_endpos) * 0.2 * (trace_fraction < 1);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float(G->trace_fraction < 1.0f));
	// vector vel = v_forward * -15 - v_right * 20 + v_right * (crandom() * 15) + '0 0 60';
	v0 = (G->v_forward * -15.0f) - (G->v_right * 20.0f);
	t0 = qc::crandom() * 15.0f;
	vel = (v0 + (G->v_right * t0)) + glm::vec3(0.0f, 0.0f, 60.0f);
	// float least = min(max(0, cvar_hget(cvarh_vr_chainsaw_drop_fuel_min)), VR_CHAINSAW_TANK); // Enemy Weapons: Fuel When Dropped
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_chainsaw_drop_fuel_min);
	F(OFS_PARM0) = qbi::max_(0.0f, F(OFS_RETURN));
	F(OFS_PARM1) = G->VR_SHOVE_MINSPEED_;
	QCPP_BUILTIN(226142, 2, 57); // min
	least = F(OFS_RETURN);
	// WeaponInst_New(floor(least + random() * (VR_CHAINSAW_TANK - least))) /* its fuel ./,
	F(OFS_RETURN) = qbi::random();
	I(OFS_RETURN) = qc::WeaponInst_New(qbi::floor(least + (F(OFS_RETURN) * (G->VR_SHOVE_MINSPEED_ - least))));
	// at, self.angles, vel, randomVec(40),
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(40.0f));
	// WeaponIdToThrowDamage(WID_CHAINSAW))); // (scenery at vr_enemy_held_drops 0)
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(14.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	qc::VR_EnemyHeld_Scenery(QI(QCALLF(qc::CreateThrownWeapon, G->self, 14.0f, 0.0f, t0, at, E(G->self)->angles, vel, v0)));
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:327
void VR_Saw_HitFx (int e, float m, glm::vec3 at, float dmg, float bleed)
{
	QCPP_ENTERF(3336, 2);
	glm::vec3 spray;
	// if(bleed <= 0)
	if (bleed <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector spray = crandom() * v_right + v_up; // (metal's row ignores it)
	F(OFS_RETURN) = qc::crandom();
	spray = (F(OFS_RETURN) * G->v_right) + G->v_up;
	// VR_ImpactFx(m, VR_HIT_SAW, e, at, spray, dmg * 2 * bleed);
	qc::VR_ImpactFx(m, 8.0f, e, at, spray, (dmg * 2.0f) * bleed);
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:338
float VR_Chainsaw_Cut (float xHand)
{
	QCPP_ENTERF(3337, 19);
	float t4 = F(82633); // (read before written on a path: the VM's slot)
	float from, along, ternary, lying, dmg, alive, m, hurt, decap, bleed, cut, t2, t3;
	int list, e;
	glm::vec3 hand, tip, root, mid, gmid, greach, dir, at, v6;
	// vector hand = VRGetHandPos(xHand);
	hand = (E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand));
	// vector tip = VRGetMuzzlePos(xHand);
	tip = (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand));
	// float from = VR_BLADE_FROM_SAW;
	from = G->VR_BLADE_FROM_SAW_;
	// if(VR_Melee_Line(self, xHand, VR_MTHING_SAW) && !vr_mline_free)
	t2 = qc::VR_Melee_Line(G->self, xHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t2 && (!G->vr_mline_free))
	{
		// hand = vr_mline_grip;
		hand = G->vr_mline_grip;
		// tip = vr_mline_far;
		tip = G->vr_mline_far;
		// from = VR_Blade_From(VR_MTHING_SAW, vr_mline_from_x);
		from = qc::VR_Blade_From(G->QVR_HS_RIGHT_HIP_HOLSTER_, G->vr_mline_from.x);
	}
	// vector root = hand + (tip - hand) * from;
	root = hand + ((tip - hand) * from);
	// vector mid = (root + tip) * 0.5;
	mid = (root + tip) * 0.5f;
	// entity list = world;
	list = G->world;
	// entity e = findradius(mid, vlen(tip - root) * 0.5 + VR_HITMODEL_REACH);
	t2 = qbi::vlen(tip - root) * 0.5f;
	e = QBUILTINI(qb::findradius, mid, t2 + G->HIT_NEAR_);
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e != self && e.takedamage && (!(e.flags & FL_CLIENT) || deathmatch || teamplay || (self.flags & FL_MONSTER)))
		t3 = E(e)->takedamage;
		t2 = (e != G->self) && t3;
		if (QI(t2))
		{
			t3 = ((!(float)((int)E(e)->flags & (int)G->FL_CLIENT_)) || G->deathmatch) || G->teamplay;
			if (!QI(t3))
			{
				t4 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
			}
			t3 = t3 || t4;
		}
		if (t2 && t3)
		{
			// float along = hitmodel_segment(e, root, tip, 1, HITCLASS_MELEE);
			along = QBUILTINF(qb::hitmodel_segment, e, root, tip, 1.0f, G->VR_ATT_DAGGER_);
			// if(along == -2 && e.vr_gib)
			t3 = E(e)->vr_gib;
			if ((along == -2.0f) && t3)
			{
				// along = -1;
				along = -1.0f;
				// if(e.solid == SOLID_NOT_BUT_TOUCHABLE && e.carry_player == world)
				t2 = E(e)->solid == G->AID_LAVA_NAILS_;
				if (QI(t2))
				{
					t3 = E(e)->carry_player == G->world;
				}
				if (t2 && t3)
				{
					// along = VR_SegmentBox(root, tip, e.origin + e.mins - '1 1 1' * VR_SAW_BAR_HALF,
					v6 = (E(e)->origin + E(e)->mins) - glm::vec3(3.0f, 3.0f, 3.0f);
					// e.origin + e.maxs + '1 1 1' * VR_SAW_BAR_HALF);
					along = qc::VR_SegmentBox(root, tip, v6, (E(e)->origin + E(e)->maxs) + glm::vec3(3.0f, 3.0f, 3.0f));
				}
				// else if(along == -2 && e.vr_shootnade && e.vr_shot_radius > 0)
			}
			else
			{
				t3 = E(e)->vr_shootnade;
				t2 = (along == -2.0f) && t3;
				if (QI(t2))
				{
					t3 = E(e)->vr_shot_radius > 0.0f;
				}
				if (t2 && t3)
				{
					// vector gmid = e.origin + (e.mins + e.maxs) * 0.5;
					gmid = E(e)->origin + ((E(e)->mins + E(e)->maxs) * 0.5f);
					// vector greach = '1 1 1' * (e.vr_shot_radius + VR_SAW_BAR_HALF);
					greach = glm::vec3(1.0f, 1.0f, 1.0f) * (E(e)->vr_shot_radius + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// along = VR_SegmentBox(root, tip, gmid - greach, gmid + greach);
					along = qc::VR_SegmentBox(root, tip, gmid - greach, gmid + greach);
					// else if(along == -2)
				}
				else if (along == -2.0f)
				{
					// traceline(root, tip, FALSE, self);
					QBUILTIN(qb::traceline, root, tip, G->cVR_OffHand, G->self);
					// along = trace_ent == e ? trace_fraction : -1;
					if (G->trace_ent == e)
					{
						ternary = G->trace_fraction;
					}
					else
					{
						ternary = -1.0f;
					}
					along = ternary;
				}
				// if(cvar_hget(cvarh_vr_debug_chainsaw) >= 2)
			}
			t2 = qbi::cvar_hget(G->cvarh_vr_debug_chainsaw) >= 2.0f;
			if (QI(t2))
			{
				// dprint(sprintf("chainsaw: bar %v .. %v near %s at %v: %g\n", root, tip, e.classname, e.origin, along));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57701, "chainsaw: bar %v .. %v near %s at %v: %g\n"), root, tip, QF(E(e)->classname), E(e)->origin, along));
			}
			// if(along >= 0)
			if (along >= 0.0f)
			{
				// e.vr_saw_victim = list;
				QSETI(e, fld::vr_saw_victim, 226336, list);
				// e.vr_saw_at = root + (tip - root) * along;
				QSETV3(e, fld::vr_saw_at, 226341, root + ((tip - root) * along));
				// list = e;
				list = e;
			}
			// e = e.chain;
		}
		e = E(e)->chain;
	}
	// }
	// e = find(world, classname, "monster_zombie");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.solid == SOLID_NOT && e.takedamage && VR_Zombie_SawDown(e) &&
		t3 = E(e)->takedamage;
		t2 = ((E(e)->solid == G->cVR_OffHand) && t3) && qc::VR_Zombie_SawDown(e);
		if (QI(t2))
		{
			// vlen(e.origin - mid) < vlen(tip - root) * 0.5 + VR_HITMODEL_REACH)
			t3 = qbi::vlen(E(e)->origin - mid);
			t4 = qbi::vlen(tip - root) * 0.5f;
			t3 = t3 < (t4 + G->HIT_NEAR_);
		}
		if (t2 && t3)
		{
			// float lying = hitmodel_segment(e, root, tip, 1, HITCLASS_MELEE);
			lying = QBUILTINF(qb::hitmodel_segment, e, root, tip, 1.0f, G->VR_ATT_DAGGER_);
			// if(lying == -2)
			if (lying == -2.0f)
			{
				// lying = VR_SegmentBox(root, tip, e.origin + e.mins - '1 1 1' * VR_SAW_BAR_HALF,
				v6 = (E(e)->origin + E(e)->mins) - glm::vec3(3.0f, 3.0f, 3.0f);
				// e.origin + e.maxs + '1 1 1' * VR_SAW_BAR_HALF);
				lying = qc::VR_SegmentBox(root, tip, v6, (E(e)->origin + E(e)->maxs) + glm::vec3(3.0f, 3.0f, 3.0f));
			}
			// if(cvar_hget(cvarh_vr_debug_chainsaw) >= 2)
			t2 = qbi::cvar_hget(G->cvarh_vr_debug_chainsaw) >= 2.0f;
			if (QI(t2))
			{
				// dprint(sprintf("chainsaw: bar %v .. %v near a zombie lying at %v: %g\n", root, tip, e.origin, lying));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57702, "chainsaw: bar %v .. %v near a zombie lying at %v: %g\n"), root, tip, E(e)->origin, lying));
			}
			// if(lying >= 0)
			if (lying >= 0.0f)
			{
				// e.vr_saw_victim = list;
				QSETI(e, fld::vr_saw_victim, 226409, list);
				// e.vr_saw_at = root + (tip - root) * lying;
				QSETV3(e, fld::vr_saw_at, 226414, root + ((tip - root) * lying));
				// list = e;
				list = e;
			}
			// e = find(e, classname, "monster_zombie");
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53635, "monster_zombie"));
	}
	// }
	// if(list == world)
	if (list == G->world)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float dmg = cvar_hget(cvarh_vr_chainsaw_damage) * VR_SAW_TICK;
	dmg = qbi::cvar_hget(G->cvarh_vr_chainsaw_damage) * G->VR_MELEE_RELOAD_FROM_;
	// vector dir = normalize(tip - root);
	dir = qbi::normalize(tip - root);
	// while(list != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(list != G->world)) break;
		// e = list;
		e = list;
		// list = e.vr_saw_victim;
		list = E(e)->vr_saw_victim;
		// e.vr_saw_victim = world;
		QSETI(e, fld::vr_saw_victim, 226436, G->world);
		// vector at = e.vr_saw_at;
		at = E(e)->vr_saw_at;
		// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, at, dir);
		qc::VR_Hit_Begin(G->TRUE_, xHand, at, dir);
		// VR_DamageCredit_SetWeapon(self, WID_CHAINSAW);
		qc::VR_DamageCredit_SetWeapon(G->self, 14.0f);
		// float alive = e.health > 0;
		alive = E(e)->health > 0.0f;
		// float m = VR_MaterialOf(e); // (before the damage: a gib may be gone after it)
		m = qc::VR_MaterialOf(e);
		// float hurt = dmg;
		hurt = dmg;
		// if(e.vr_gib)
		if (E(e)->vr_gib != 0.0f)
		{
			// hurt = max(dmg, e.vr_gib_hp);
			hurt = qbi::max_(dmg, E(e)->vr_gib_hp);
		}
		// hurt = hurt * VR_Melee_Positional(e, at, dir);
		hurt = hurt * qc::VR_Melee_Positional(e, at, dir);
		// hurt = VR_Zombie_SawHurt(e, hurt);
		hurt = qc::VR_Zombie_SawHurt(e, hurt);
		// float decap = VR_Decap_Saw(e, xHand, at);
		decap = qc::VR_Decap_Saw(e, xHand, at);
		// if(self.vr_ag && (self.flags & FL_MONSTER) && (e.flags & FL_CLIENT) && decap != 2)
		t2 = E(G->self)->vr_ag;
		t3 = t2 != 0.0f;
		if (QI(t3))
		{
			t3 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
		}
		t2 = t2 && t3;
		if (QI(t2))
		{
			t3 = (float)((int)E(e)->flags & (int)G->FL_CLIENT_);
		}
		t2 = t2 && t3;
		if (t2 && (decap != 2.0f))
		{
			// hurt = VR_Parry(e, self, self, hurt);
			hurt = qc::VR_Parry(e, G->self, G->self, hurt);
		}
		// float bleed = 1; // (an armed humanoid's unbroken plate: sparks, blood only for what it lets through)
		bleed = 1.0f;
		// if(VR_Material_Fleshy(m) && decap != 2)
		t2 = qc::VR_Material_Fleshy(m);
		if (t2 && (decap != 2.0f))
		{
			// bleed = VR_AgArmor_HitFx(e, at, '0 0 0', hurt);
			bleed = qc::VR_AgArmor_HitFx(e, at, glm::vec3(0.0f, 0.0f, 0.0f), hurt);
		}
		// vr_grenshot_saw = TRUE; // (a grenade: the running chain always sets it off, VR_GrenShot_BlowSetsOff)
		G->vr_grenshot_saw = G->TRUE_;
		// float cut = decap == 2;
		cut = decap == 2.0f;
		// if(!cut && hurt > 0)
		if ((!cut) && (hurt > 0.0f))
		{
			// vr_dmg_dealonly = TRUE; // (parried, beheaded and pushed above, as the chain's own)
			G->vr_dmg_dealonly = G->TRUE_;
			// cut = T_Damage(e, self, self, hurt);
			cut = qc::T_Damage(e, G->self, G->self, hurt);
		}
		// vr_grenshot_saw = FALSE;
		G->vr_grenshot_saw = G->cVR_OffHand;
		// if(decap == 1)
		if (decap == 1.0f)
		{
			// VR_Decap_After(e);
			qc::VR_Decap_After(e);
		}
		// if(cut && alive)
		if (cut && alive)
		{
			// VR_QuadSound(self, "the chainsaw cut");
			qc::VR_QuadSound(G->self, QSTR(57703, "the chainsaw cut"));
		}
		// if(hurt > 0 && e.takedamage)
		if ((hurt > 0.0f) && E(e)->takedamage)
		{
			// VR_HotBlade_Struck(self, xHand, e, alive, at, dir); // an incandescent bar sets it on fire (vr_hotblade.qc)
			qc::VR_HotBlade_Struck(G->self, xHand, e, alive, at, dir);
		}
		// VR_Hit_End();
		qc::VR_Hit_End();
		// VR_Saw_HitFx(e, m, at, dmg, bleed);
		qc::VR_Saw_HitFx(e, m, at, dmg, bleed);
		// if(cvar_hget(cvarh_vr_debug_chainsaw))
		t2 = qbi::cvar_hget(G->cvarh_vr_debug_chainsaw) != 0.0f;
		if (!QI(t2)) continue;
		// dprint(sprintf("chainsaw: %s hand cuts %s: %g damage, health %g\n", VR_Saw_HandName(xHand), e.classname, hurt,
		I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
		// e.health));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57704, "chainsaw: %s hand cuts %s: %g damage, health %g\n"), F(OFS_RETURN), QF(E(e)->classname), hurt, E(e)->health));
	}
	// }
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_chainsaw.qc:500
float VR_Saw_ForcedFail (float xHand)
{
	QCPP_ENTERF(3338, 2);
	float pulls, ternary, fails, ternary_77503, lo, hi;
	// float pulls = xHand == cVR_OffHand ? self.vr_saw_pulls2 : self.vr_saw_pulls;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(G->self)->vr_saw_pulls2;
	}
	else
	{
		ternary = E(G->self)->vr_saw_pulls;
	}
	pulls = ternary;
	// float fails = xHand == cVR_OffHand ? self.vr_saw_fails2 : self.vr_saw_fails;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77503 = E(G->self)->vr_saw_fails2;
	}
	else
	{
		ternary_77503 = E(G->self)->vr_saw_fails;
	}
	fails = ternary_77503;
	// if(pulls <= 0)
	if (pulls <= 0.0f)
	{
		// float lo = max(0, floor(cvar_hget(cvarh_vr_chainsaw_fail_pulls_min)));
		lo = qbi::max_(0.0f, qbi::floor(qbi::cvar_hget(G->cvarh_vr_chainsaw_fail_pulls_min)));
		// float hi = max(lo, floor(cvar_hget(cvarh_vr_chainsaw_fail_pulls_max)));
		hi = qbi::max_(lo, qbi::floor(qbi::cvar_hget(G->cvarh_vr_chainsaw_fail_pulls_max)));
		// fails = min(lo + floor(random() * (hi - lo + 1)), hi);
		F(OFS_RETURN) = qbi::random();
		fails = qbi::min_(lo + qbi::floor(F(OFS_RETURN) * ((hi - lo) + 1.0f)), hi);
	}
	// pulls = pulls + 1;
	pulls = pulls + 1.0f;
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_saw_pulls2 = pulls;
		QSETF(G->self, fld::vr_saw_pulls2, 226607, pulls);
		// self.vr_saw_fails2 = fails;
		QSETF(G->self, fld::vr_saw_fails2, 226609, fails);
		// else
		// self.vr_saw_pulls = pulls;
	}
	else
	{
		QSETF(G->self, fld::vr_saw_pulls, 226612, pulls);
		// self.vr_saw_fails = fails;
		QSETF(G->self, fld::vr_saw_fails, 226614, fails);
		// VR_Saw_Debug(sprintf("chainsaw: %s hand's pull %g of the start (%g always fail)\n", VR_Saw_HandName(xHand), pulls, fails));
	}
	I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
	qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57705, "chainsaw: %s hand's pull %g of the start (%g always fail)\n"), F(OFS_RETURN), pulls, fails)));
	// return pulls <= fails;
	return QRET(pulls <= fails);
}

// vr_chainsaw.qc:526
void VR_Chainsaw_Frame (float xHand)
{
	QCPP_ENTERF(3339, 3);
	float t17 = F(77548); // (read before written on a path: the VM's slot)
	float t36 = F(77567); // (read before written on a path: the VM's slot)
	float cord, heldBit, ternary, pullBit, ternary_77504, pulled, loop, flags, fuel, running, chan, ternary_77511, chain, cutting, next, ternary_77515, last, ternary_77517, want, ternary_77519, ternary_77520, playing, ternary_77522, buzz, ternary_77524, ternary_77525, ternary_77526, ternary_77527, ternary_77528, click, ternary_77530, t0, t1, t5, t16, t25;
	// float cord = self.sawcord;
	cord = E(G->self)->sawcord;
	// float heldBit = xHand == cVR_OffHand ? VR_SAWCORD_MAIN_HOLDS : VR_SAWCORD_OFF_HOLDS;
	if (xHand == G->cVR_OffHand)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	heldBit = ternary;
	// float pullBit = xHand == cVR_OffHand ? VR_SAWCORD_MAIN_PULLED : VR_SAWCORD_OFF_PULLED;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77504 = G->FL_CLIENT_;
	}
	else
	{
		ternary_77504 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	pullBit = ternary_77504;
	// float pulled = (cord & pullBit) && !(self.vr_saw_cord_prev & pullBit);
	t0 = (float)((int)cord & (int)pullBit);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(G->self)->vr_saw_cord_prev & (int)pullBit);
	}
	pulled = t0 && t1;
	// self.vr_saw_cord_prev = (self.vr_saw_cord_prev - (self.vr_saw_cord_prev & pullBit)) | (cord & pullBit);
	t0 = E(G->self)->vr_saw_cord_prev - (float)((int)E(G->self)->vr_saw_cord_prev & (int)pullBit);
	t0 = (float)((int)t0 | (int)(float)((int)cord & (int)pullBit));
	QSETF(G->self, fld::vr_saw_cord_prev, 226653, t0);
	// VR_Saw_SoundsLive();
	qc::VR_Saw_SoundsLive();
	// if(VRGetWeapon(xHand) != WID_CHAINSAW || self.health <= 0)
	t5 = E(G->self)->weapon2 * (xHand == G->cVR_OffHand);
	if (((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + t5) != 14.0f || E(G->self)->health <= 0.0f)
	{
		// VR_Saw_Silence(xHand); // (it left the hand)
		qc::VR_Saw_Silence(xHand);
		// if(xHand == cVR_OffHand) self.vr_saw_pulls2 = 0;
		if (xHand == G->cVR_OffHand)
		{
			QSETF(G->self, fld::vr_saw_pulls2, 226673, 0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else                     self.vr_saw_pulls = 0;
		QSETF(G->self, fld::vr_saw_pulls, 226676, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// float loop = VR_Saw_Loop(xHand);
	loop = qc::VR_Saw_Loop(xHand);
	// float flags = VRGetWeaponFlags(xHand);
	flags = (E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float fuel = max(0, VRGetWeaponClip(xHand));
	F(OFS_RETURN) = qc::VRGetWeaponClip(xHand);
	fuel = qbi::max_(0.0f, F(OFS_RETURN));
	// float running = !!(flags & QVR_WPNFLAG_SAW_RUNNING);
	running = !(!(float)((int)flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// float chan = VRGetGunChannel(xHand);
	chan = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
	// VRSetWeaponFrame(xHand, (cord & heldBit) ? VR_SAW_PULLED_FRAME : 0);
	if ((float)((int)cord & (int)heldBit) != 0.0f)
	{
		ternary_77511 = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	qc::VRSetWeaponFrame(xHand, ternary_77511);
	// if(pulled)
	if (pulled != 0.0f)
	{
		// if(running)
		if (running != 0.0f)
		{
			// sound(self, VRGetHandChannel(xHand), "vr/saw_pull_weak.wav", 0.6, ATTN_NORM);
			qc::sound(G->self, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(57683, "vr/saw_pull_weak.wav"), 0.600000024f, G->TRUE_);
			// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: already running\n", VR_Saw_HandName(xHand)));
			I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
			qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57706, "chainsaw: %s hand's cord pulled: already running\n"), F(OFS_RETURN))));
			// else if(fuel <= 0)
		}
		else if (fuel <= 0.0f)
		{
			// sound(self, VRGetHandChannel(xHand), "vr/saw_pull_weak.wav", 1, ATTN_NORM);
			qc::sound(G->self, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(57683, "vr/saw_pull_weak.wav"), 1.0f, G->TRUE_);
			// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: no fuel\n", VR_Saw_HandName(xHand)));
			I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
			qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57707, "chainsaw: %s hand's cord pulled: no fuel\n"), F(OFS_RETURN))));
			// else if(!VR_Saw_ForcedFail(xHand) && random() < cvar_hget(cvarh_vr_chainsaw_start_chance))
		}
		else
		{
			t16 = !qc::VR_Saw_ForcedFail(xHand);
			if (QI(t16))
			{
				F(OFS_RETURN) = qbi::random();
				t17 = F(OFS_RETURN);
				t17 = t17 < qbi::cvar_hget(G->cvarh_vr_chainsaw_start_chance);
			}
			if (t16 && t17)
			{
				// running = TRUE;
				running = G->TRUE_;
				// if(xHand == cVR_OffHand) self.vr_saw_pulls2 = 0;
				if (xHand == G->cVR_OffHand)
				{
					QSETF(G->self, fld::vr_saw_pulls2, 226769, 0.0f);
					// else                     self.vr_saw_pulls = 0;
				}
				else
				{
					QSETF(G->self, fld::vr_saw_pulls, 226772, 0.0f);
					// sound(self, chan, "vr/saw_start.wav", 1, ATTN_NORM);
				}
				qc::sound(G->self, chan, QSTR(57685, "vr/saw_start.wav"), 1.0f, G->TRUE_);
				// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_START);
				qc::VR_Saw_SetLoop(xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// loop = VR_SAW_LOOP_START;
				loop = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				// VRGunHaptic(xHand, 0.3, 60, 0.8);
				qc::VRGunHaptic(xHand, 0.300000012f, 60.0f, 0.800000012f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: started, fuel %g\n", VR_Saw_HandName(xHand), fuel));
				I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
				qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57708, "chainsaw: %s hand's cord pulled: started, fuel %g\n"), F(OFS_RETURN), fuel)));
				// else
				// sound(self, VRGetHandChannel(xHand), "vr/saw_pull.wav", 1, ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(57684, "vr/saw_pull.wav"), 1.0f, G->TRUE_);
				// VRGunHaptic(xHand, 0.15, 40, 0.4);
				qc::VRGunHaptic(xHand, 0.150000006f, 40.0f, 0.400000006f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: it didn't catch\n", VR_Saw_HandName(xHand)));
				I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
				qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57709, "chainsaw: %s hand's cord pulled: it didn't catch\n"), F(OFS_RETURN))));
				// if(!running && fuel > 0 && VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_saw_autostart))
			}
		}
	}
	if ((((!running) && (fuel > 0.0f)) && qc::VR_FlatPlay(G->self)) && qbi::cvar_hget(G->cvarh_vr_flat_saw_autostart))
	{
		// running = TRUE;
		running = G->TRUE_;
		// if(xHand == cVR_OffHand) self.vr_saw_pulls2 = 0;
		if (xHand == G->cVR_OffHand)
		{
			QSETF(G->self, fld::vr_saw_pulls2, 226836, 0.0f);
			// else                     self.vr_saw_pulls = 0;
		}
		else
		{
			QSETF(G->self, fld::vr_saw_pulls, 226839, 0.0f);
			// sound(self, chan, "vr/saw_start.wav", 1, ATTN_NORM);
		}
		qc::sound(G->self, chan, QSTR(57685, "vr/saw_start.wav"), 1.0f, G->TRUE_);
		// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_START);
		qc::VR_Saw_SetLoop(xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// loop = VR_SAW_LOOP_START;
		loop = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// VR_Saw_Debug(sprintf("chainsaw: %s hand's started by itself (flatscreen), fuel %g\n", VR_Saw_HandName(xHand), fuel));
		I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
		qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57710, "chainsaw: %s hand's started by itself (flatscreen), fuel %g\n"), F(OFS_RETURN), fuel)));
	}
	// float chain = FALSE;
	chain = 0.0f;
	// float cutting = FALSE;
	cutting = 0.0f;
	// if(running)
	if (running != 0.0f)
	{
		// chain = (VRGetFireButtonPressed(xHand) && !VRIsHandCarryingByForegrip(self, xHand));
		t25 = (E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand));
		if (t25 != 0.0f)
		{
			t36 = !((((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) * (!(!(float)((int)((E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_))));
		}
		chain = t25 && t36;
		// fuel = fuel - frametime * (cvar_hget(cvarh_vr_chainsaw_idle_fuel_use) +
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_chainsaw_idle_fuel_use);
		// chain * cvar_hget(cvarh_vr_chainsaw_fuel_use));
		t25 = F(OFS_RETURN);
		t36 = chain * qbi::cvar_hget(G->cvarh_vr_chainsaw_fuel_use);
		fuel = fuel - (G->frametime * (t25 + t36));
		// if(fuel <= 0)
		if (fuel <= 0.0f)
		{
			// fuel = 0;
			fuel = 0.0f;
			// running = FALSE;
			running = G->cVR_OffHand;
			// chain = FALSE;
			chain = G->cVR_OffHand;
			// sound(self, chan, "vr/saw_stall.wav", 1, ATTN_NORM);
			qc::sound(G->self, chan, QSTR(57689, "vr/saw_stall.wav"), 1.0f, G->TRUE_);
			// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_NONE);
			qc::VR_Saw_SetLoop(xHand, G->cVR_OffHand);
			// loop = VR_SAW_LOOP_NONE;
			loop = G->cVR_OffHand;
			// VRGunHaptic(xHand, 0.2, 30, 0.5);
			qc::VRGunHaptic(xHand, 0.200000003f, 30.0f, 0.5f);
			// if(xHand == cVR_OffHand) self.vr_saw_click_next2 = time + 0.5;
			if (xHand == G->cVR_OffHand)
			{
				QSETF(G->self, fld::vr_saw_click_next2, 226925, G->time + 0.5f);
				// else                     self.vr_saw_click_next = time + 0.5;
			}
			else
			{
				QSETF(G->self, fld::vr_saw_click_next, 226929, G->time + 0.5f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's stalled: out of fuel\n", VR_Saw_HandName(xHand)));
			}
			I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
			qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57711, "chainsaw: %s hand's stalled: out of fuel\n"), F(OFS_RETURN))));
		}
		// if(running)
	}
	if (running != 0.0f)
	{
		// float next = xHand == cVR_OffHand ? self.vr_saw_cut_next2 : self.vr_saw_cut_next;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77515 = E(G->self)->vr_saw_cut_next2;
		}
		else
		{
			ternary_77515 = E(G->self)->vr_saw_cut_next;
		}
		next = ternary_77515;
		// float last = xHand == cVR_OffHand ? self.vr_saw_cut_last2 : self.vr_saw_cut_last;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77517 = E(G->self)->vr_saw_cut_last2;
		}
		else
		{
			ternary_77517 = E(G->self)->vr_saw_cut_last;
		}
		last = ternary_77517;
		// if(chain && time >= next)
		if (chain && (G->time >= next))
		{
			// if(VR_Chainsaw_Cut(xHand))
			t25 = qc::VR_Chainsaw_Cut(xHand) != 0.0f;
			if (QI(t25))
			{
				// last = time;
				last = G->time;
			}
			// next = max(next + VR_SAW_TICK, time);
			next = qbi::max_(next + G->VR_MELEE_RELOAD_FROM_, G->time);
			// else if(!chain)
		}
		else if (!QI(chain))
		{
			// next = time;
			next = G->time;
		}
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// self.vr_saw_cut_next2 = next;
			QSETF(G->self, fld::vr_saw_cut_next2, 226970, next);
			// self.vr_saw_cut_last2 = last;
			QSETF(G->self, fld::vr_saw_cut_last2, 226972, last);
			// else
			// self.vr_saw_cut_next = next;
		}
		else
		{
			QSETF(G->self, fld::vr_saw_cut_next, 226975, next);
			// self.vr_saw_cut_last = last;
			QSETF(G->self, fld::vr_saw_cut_last, 226977, last);
			// if(chain && time < last + 0.2)
		}
		t25 = chain != 0.0f;
		if (QI(t25))
		{
			t25 = G->time < (last + 0.200000003f);
		}
		if (chain && t25)
		{
			// cutting = TRUE;
			cutting = G->TRUE_;
		}
		// float want = cutting ? VR_SAW_LOOP_CUT : chain ? VR_SAW_LOOP_RUN : VR_SAW_LOOP_IDLE;
		if (cutting != 0.0f)
		{
			ternary_77519 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			if (chain != 0.0f)
			{
				ternary_77520 = G->VR_ATT_DAGGER_;
			}
			else
			{
				ternary_77520 = G->TRUE_;
			}
			ternary_77519 = ternary_77520;
		}
		want = ternary_77519;
		// float playing = loop == VR_SAW_LOOP_START ? VR_SAW_LOOP_IDLE : loop;
		if (loop == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77522 = G->TRUE_;
		}
		else
		{
			ternary_77522 = loop;
		}
		playing = ternary_77522;
		// if(want != playing)
		if (want != playing)
		{
			// if(want == VR_SAW_LOOP_CUT)
			if (want == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// sound(self, chan, "vr/saw_cut.wav", 1, ATTN_NORM);
				qc::sound(G->self, chan, QSTR(57688, "vr/saw_cut.wav"), 1.0f, G->TRUE_);
				// else if(want == VR_SAW_LOOP_RUN)
			}
			else if (want == G->VR_ATT_DAGGER_)
			{
				// sound(self, chan, "vr/saw_run.wav", 1, ATTN_NORM);
				qc::sound(G->self, chan, QSTR(57687, "vr/saw_run.wav"), 1.0f, G->TRUE_);
				// else
				// sound(self, chan, "vr/saw_idle.wav", 1, ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, chan, QSTR(57686, "vr/saw_idle.wav"), 1.0f, G->TRUE_);
				// VR_Saw_SetLoop(xHand, want);
			}
			qc::VR_Saw_SetLoop(xHand, want);
		}
		// float buzz = xHand == cVR_OffHand ? self.vr_saw_buzz_next2 : self.vr_saw_buzz_next;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77524 = E(G->self)->vr_saw_buzz_next2;
		}
		else
		{
			ternary_77524 = E(G->self)->vr_saw_buzz_next;
		}
		buzz = ternary_77524;
		// if(time >= buzz)
		if (G->time >= buzz)
		{
			// VRGunHaptic(xHand, 0.12, cutting ? 90 : chain ? 70 : 45, cutting ? 0.8 : chain ? 0.4 : 0.15);
			if (cutting != 0.0f)
			{
				ternary_77525 = 90.0f;
			}
			else
			{
				if (chain != 0.0f)
				{
					ternary_77526 = 70.0f;
				}
				else
				{
					ternary_77526 = 45.0f;
				}
				ternary_77525 = ternary_77526;
			}
			if (cutting != 0.0f)
			{
				ternary_77527 = 0.800000012f;
			}
			else
			{
				if (chain != 0.0f)
				{
					ternary_77528 = 0.400000006f;
				}
				else
				{
					ternary_77528 = 0.150000006f;
				}
				ternary_77527 = ternary_77528;
			}
			qc::VRGunHaptic(xHand, 0.119999997f, ternary_77525, ternary_77527);
			// if(xHand == cVR_OffHand)
			if (xHand == G->cVR_OffHand)
			{
				// self.vr_saw_buzz_next2 = time + 0.1;
				QSETF(G->self, fld::vr_saw_buzz_next2, 227068, G->time + 0.100000001f);
				// else
				// self.vr_saw_buzz_next = time + 0.1;
			}
			else
			{
				QSETF(G->self, fld::vr_saw_buzz_next, 227072, G->time + 0.100000001f);
				// else if(loop != VR_SAW_LOOP_NONE)
			}
		}
	}
	else if (loop != G->cVR_OffHand)
	{
		// VR_Saw_Silence(xHand); // (stopped some other way: its loop would play on)
		qc::VR_Saw_Silence(xHand);
	}
	// if(!running && fuel <= 0 && VRGetFireButtonPressed(xHand) && !VRIsHandCarryingByForegrip(self, xHand))
	if ((((!running) && (fuel <= 0.0f)) && (E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand))) && !((((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) * (!(!(float)((int)((E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->VR_ATT_DAGGER_)))))
	{
		// float click = xHand == cVR_OffHand ? self.vr_saw_click_next2 : self.vr_saw_click_next;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77530 = E(G->self)->vr_saw_click_next2;
		}
		else
		{
			ternary_77530 = E(G->self)->vr_saw_click_next;
		}
		click = ternary_77530;
		// if(time >= click)
		if (G->time >= click)
		{
			// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
			qc::sound(G->self, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54712, "gunclick.wav"), 1.0f, G->TRUE_);
			// if(xHand == cVR_OffHand) self.vr_saw_click_next2 = time + 0.5;
			if (xHand == G->cVR_OffHand)
			{
				QSETF(G->self, fld::vr_saw_click_next2, 227136, G->time + 0.5f);
				// else                     self.vr_saw_click_next = time + 0.5;
			}
			else
			{
				QSETF(G->self, fld::vr_saw_click_next, 227140, G->time + 0.5f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's trigger: empty click at %g\n", VR_Saw_HandName(xHand), time));
			}
			I(OFS_RETURN) = qc::VR_Saw_HandName(xHand);
			qc::VR_Saw_Debug(QI(QBUILTINF(qb::sprintf, QSTR(57712, "chainsaw: %s hand's trigger: empty click at %g\n"), F(OFS_RETURN), G->time)));
		}
		// flags = flags - (flags & QVR_WPNFLAG_SAW_STATE);
	}
	flags = flags - (float)((int)flags & (int)G->IID_EMPATHY_SHIELDS_);
	// if(running)
	if (running != 0.0f)
	{
		// flags = flags | QVR_WPNFLAG_SAW_RUNNING;
		flags = (float)((int)flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if(chain)
	if (chain != 0.0f)
	{
		// flags = flags | QVR_WPNFLAG_SAW_CHAIN;
		flags = (float)((int)flags | (int)G->FL_CLIENT_);
	}
	// VRSetWeaponFlags(xHand, flags);
	qc::VRSetWeaponFlags(xHand, flags);
	// VRSetWeaponClip(xHand, fuel);
	qc::VRSetWeaponClip(xHand, fuel);
	// VRSetAmmoCounter(xHand, ceil(fuel));
	F(OFS_RETURN) = qbi::ceil(fuel);
	qc::VRSetAmmoCounter(xHand, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:724
void VR_Chainsaw_Impulse (float xEmpty)
{
	QCPP_ENTERF(3340, 1);
	float h, hand, ternary, flags, t8;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// if(VRGetWeapon(hand) != WID_CHAINSAW)
		if (((E(G->self)->weapon * (hand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (hand == G->cVR_OffHand))) != 14.0f)
		{
			// continue;
			// if(xEmpty)
		}
		else
		{
			if (xEmpty != 0.0f)
			{
				// VRSetWeaponClip(hand, 5);
				qc::VRSetWeaponClip(hand, 5.0f);
			}
			// float flags = VRGetWeaponFlags(hand);
			flags = (E(G->self)->weaponflags * (hand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (hand == G->cVR_OffHand));
			// bprint(sprintf("chainsaw: %s hand: fuel %g, running %g, chain %g, cord %g\n", VR_Saw_HandName(hand),
			I(OFS_RETURN) = qc::VR_Saw_HandName(hand);
			// VRGetWeaponClip(hand), !!(flags & QVR_WPNFLAG_SAW_RUNNING), !!(flags & QVR_WPNFLAG_SAW_CHAIN), self.sawcord));
			t8 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VRGetWeaponClip(hand);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57713, "chainsaw: %s hand: fuel %g, running %g, chain %g, cord %g\n"), t8, F(OFS_RETURN), float(!(!(float)((int)flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))), float(!(!(float)((int)flags & (int)G->FL_CLIENT_))), E(G->self)->sawcord));
			// }
		}
		h = h + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:744
void VR_Chainsaw_StartAll ()
{
	QCPP_ENTERF(3341, 1);
	float h, hand, ternary, flags, t4, t5, t10;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// if(VRGetWeapon(hand) != WID_CHAINSAW || VRGetWeaponClip(hand) <= 0)
		t5 = E(G->self)->weapon2 * (hand == G->cVR_OffHand);
		t4 = ((E(G->self)->weapon * (hand != G->cVR_OffHand)) + t5) != 14.0f;
		if (!QI(t4))
		{
			t5 = qc::VRGetWeaponClip(hand) <= 0.0f;
		}
		if (t4 || t5)
		{
			// continue;
			// float flags = VRGetWeaponFlags(hand);
		}
		else
		{
			flags = (E(G->self)->weaponflags * (hand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (hand == G->cVR_OffHand));
			// if(!(flags & QVR_WPNFLAG_SAW_RUNNING))
			if (!QI((float)((int)flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
			{
				// VRSetWeaponFlags(hand, flags | QVR_WPNFLAG_SAW_RUNNING);
				qc::VRSetWeaponFlags(hand, (float)((int)flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
				// sound(self, VRGetGunChannel(hand), "vr/saw_start.wav", 1, ATTN_NORM);
				qc::sound(G->self, (hand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (hand == G->cVR_OffHand)), QSTR(57685, "vr/saw_start.wav"), 1.0f, G->TRUE_);
				// VR_Saw_SetLoop(hand, VR_SAW_LOOP_START);
				qc::VR_Saw_SetLoop(hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			// bprint(sprintf("chainsaw: %s hand's started (test), fuel %g\n", VR_Saw_HandName(hand), VRGetWeaponClip(hand)));
			I(OFS_RETURN) = qc::VR_Saw_HandName(hand);
			t10 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VRGetWeaponClip(hand);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57714, "chainsaw: %s hand's started (test), fuel %g\n"), t10, F(OFS_RETURN)));
			// }
		}
		h = h + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:766
void VR_Chainsaw_DropAll ()
{
	QCPP_ENTERF(3342, 1);
	float h, hand, ternary, t12;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(h < 2.0f)) break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// if(VRGetWeapon(hand) == WID_CHAINSAW)
		if (((E(G->self)->weapon * (hand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (hand == G->cVR_OffHand))) == 14.0f)
		{
			// DropWeaponInHand(self, hand, VRGetWeapon(hand), VRGetWeaponFlags(hand));
			t12 = (E(G->self)->weapon * (hand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (hand == G->cVR_OffHand));
			qc::DropWeaponInHand(G->self, hand, t12, (E(G->self)->weaponflags * (hand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (hand == G->cVR_OffHand)));
			// VR_Saw_Silence(hand); // (the hand's loop: the prop plays its own)
			qc::VR_Saw_Silence(hand);
		}
		// }
		h = h + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_chainsaw.qc:781
void VR_Chainsaw_TakeNearest ()
{
	QCPP_ENTERF(3343, 6);
	float t1 = F(82722); // (read before written on a path: the VM's slot)
	float bestDist, hand, ternary, ternary_77504, oldCatching, t0;
	int best, e, oldSelf, oldOther;
	// entity best = world;
	best = G->world;
	// float bestDist = 1000;
	bestDist = 1000.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.weapon == WID_CHAINSAW && vlen(e.origin - self.origin) < bestDist)
		t0 = E(e)->weapon == 14.0f;
		if (QI(t0))
		{
			t1 = qbi::vlen(E(e)->origin - E(G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen(E(e)->origin - E(G->self)->origin);
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	t0 = qc::VRIsHandEmpty(G->self, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		ternary = G->TRUE_;
	}
	else
	{
		t0 = qc::VRIsHandEmpty(G->self, G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			ternary_77504 = G->cVR_OffHand;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		ternary = ternary_77504;
	}
	hand = ternary;
	// if(best == world || hand < 0 || !best.handtouch)
	t1 = hand < 0.0f;
	if (((best == G->world) || t1) || !(E(best)->handtouch))
	{
		// bprint("chainsaw: none lying within 1000 units, or no empty hand\n");
		QBUILTIN(qb::bprint, QSTR(57715, "chainsaw: none lying within 1000 units, or no empty hand\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint(sprintf("chainsaw: taking the one %g units away (fuel %g) into the %s hand\n", bestDist, best.weaponinst.wi_clip,
	t0 = QF(E(best)->weaponinst);
	// VR_Saw_HandName(hand)));
	I(OFS_RETURN) = qc::VR_Saw_HandName(hand);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57716, "chainsaw: taking the one %g units away (fuel %g) into the %s..."), bestDist, E(QI(t0))->wi_clip, F(OFS_RETURN)));
	// entity oldSelf = self;
	oldSelf = G->self;
	// entity oldOther = other;
	oldOther = G->other;
	// self.touchinghand = hand;
	QSETF(G->self, fld::touchinghand, 227400, hand);
	// best.handtouch_hand = hand;
	QSETF(best, fld::handtouch_hand, 227402, hand);
	// best.handtouch_ent = self;
	QSETI(best, fld::handtouch_ent, 227404, G->self);
	// other = self;
	G->other = G->self;
	// self = best;
	G->self = best;
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// best.handtouch();
	QCALLD(E(best)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = oldSelf;
	// other = oldOther;
	G->other = oldOther;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Chainsaw_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_Precache ();
	QCPP_DONEG();
}
void VR_Saw_Loop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Saw_Loop (F(OFS_PARM0));
}
void VR_Saw_SetLoop ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_SetLoop (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Saw_SoundsLive ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_SoundsLive ();
	QCPP_DONEG();
}
void VR_Saw_Silence ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_Silence (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Chainsaw_Silence ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_Silence ();
	QCPP_DONEG();
}
void VR_Saw_Debug ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_Debug (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Saw_HandName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Saw_HandName (F(OFS_PARM0));
}
void VR_Saw_PropRuns ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_PropRuns (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Saw_PropSettle ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_PropSettle (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Saw_PropStop ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_PropStop (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Saw_PropTaken ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_PropTaken (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Saw_PropEngine ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_PropEngine ();
	QCPP_DONEG();
}
void VR_Saw_PropThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_PropThink ();
	QCPP_DONEG();
}
void VR_DropOgreChainsaw ()
{
	float *const qg = qcvm->globals;
	qc::VR_DropOgreChainsaw ();
	QCPP_DONEG();
}
void VR_Saw_HitFx ()
{
	float *const qg = qcvm->globals;
	qc::VR_Saw_HitFx (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Chainsaw_Cut ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Chainsaw_Cut (F(OFS_PARM0));
}
void VR_Saw_ForcedFail ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Saw_ForcedFail (F(OFS_PARM0));
}
void VR_Chainsaw_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Chainsaw_Impulse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_Impulse (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Chainsaw_StartAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_StartAll ();
	QCPP_DONEG();
}
void VR_Chainsaw_DropAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_DropAll ();
	QCPP_DONEG();
}
void VR_Chainsaw_TakeNearest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Chainsaw_TakeNearest ();
	QCPP_DONEG();
}
} // namespace qct
