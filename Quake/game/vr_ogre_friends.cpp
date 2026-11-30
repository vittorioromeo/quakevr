// vr_ogre_friends.cpp -- the game code of QuakeC's vr_ogre_friends.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_armedgrunt.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_mg3_volley = 2892;
constexpr int attack_finished = 475;
constexpr int attack_state = 473;
constexpr int think = 44;
constexpr int vr_ag_ff_until = 885;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// vr_ogre_friends.qc:17
int VR_Ogre_FriendOnLob (float deg)
{
	QCPP_ENTERF(20064, 1);
	float i, ternary, ternary_77509;
	int probe;
	glm::vec3 vel, ternary_77506;
	bool t0;
	// entity probe = spawn();
	probe = QBUILTINI(qb::spawn);
	// OgreGrenadeAim(probe);
	qc::OgreGrenadeAim(probe);
	// vector vel = probe.velocity;
	vel = E(probe)->velocity;
	// remove(probe);
	QBUILTIN(qb::remove, probe);
	// for(i = 0; i < (deg > 0 ? 3 : 1); i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (deg > 0.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		if (!(i < ternary)) break;
		// VR_AG_ArcBurst(self.origin, i == 0 ? vel : VR_AG_Rotate(vel, '0 0 1', i == 1 ? deg : -deg), FALSE);
		if (i == 0.0f)
		{
			ternary_77506 = vel;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77509 = deg;
			}
			else
			{
				ternary_77509 = 0.0f - deg;
			}
			ternary_77506 = qc::VR_AG_Rotate(vel, glm::vec3(0.0f, 0.0f, 1.0f), ternary_77509);
		}
		qc::VR_AG_ArcBurst(E(G->self)->origin, ternary_77506, G->cVR_OffHand);
		// if(VR_AI_IsFriend(vr_ag_arc_hit))
		t0 = qc::VR_AI_IsFriend(G->vr_ag_arc_hit) != 0.0f;
		if (t0)
		{
			// return vr_ag_arc_hit;
			return QRET(G->vr_ag_arc_hit);
		}
		// }
		i = i + 1.0f;
	}
	// return world;
	return QRET(G->world);
}

// vr_ogre_friends.qc:36
int VR_Ogre_FriendInWay ()
{
	QCPP_ENTERF(20065, 3);
	float t1 = F(87042); // (read before written on a path: the VM's slot)
	float deg, d, ternary;
	int t0;
	glm::vec3 v0;
	// if(!self.enemy || self.vr_ai_gate > 0)
	t0 = QI(QCPP_ENOT(E(G->self)->enemy));
	if (!t0)
	{
		t1 = E(G->self)->vr_ai_gate > 0.0f;
	}
	if (QF(t0) || t1)
	{
		// return world;
		return QRET(G->world);
	}
	// float deg = cvar_hget(cvarh_vr_ogre_friendly_spread);
	deg = qbi::cvar_hget(G->cvarh_vr_ogre_friendly_spread);
	// if(!self.vr_mg3_mon)
	if (!QI(E(G->self)->vr_mg3_mon))
	{
		// return VR_Ogre_FriendOnLob(deg);
		return QRET(qc::VR_Ogre_FriendOnLob(deg));
	}
	// float d = vlen(self.enemy.origin - self.origin);
	d = qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// return VR_AG_FriendInLine(self.origin + '0 0 16', max(deg, d > 1 ? (64 * self.vr_mg3_volley / d) * (180 / 3.14159) : 0));
	v0 = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	if (d > 1.0f)
	{
		ternary = ((64.0f * E(G->self)->vr_mg3_volley) / d) * 57.295826f;
	}
	else
	{
		ternary = 0.0f;
	}
	F(OFS_RETURN) = qbi::max_(deg, ternary);
	return QRET(qc::VR_AG_FriendInLine(v0, F(OFS_RETURN)));
}

// vr_ogre_friends.qc:53
float VR_Ogre_FriendHold ()
{
	QCPP_ENTERF(20066, 2);
	float care, giveup, t0, t1;
	// float care = cvar_hget(cvarh_vr_ogre_friendly_care);
	care = qbi::cvar_hget(G->cvarh_vr_ogre_friendly_care);
	// if(care <= 0)
	if (care <= 0.0f)
	{
		// vr_ogre_ff_shots = vr_ogre_ff_shots + 1;
		G->vr_ogre_ff_shots = G->vr_ogre_ff_shots + 1.0f;
		// return FALSE;
		return QRET(0.0f);
	}
	// float giveup = cvar_hget(cvarh_vr_ogre_friendly_giveup);
	giveup = qbi::cvar_hget(G->cvarh_vr_ogre_friendly_giveup);
	// if(!VR_AI_FriendCare(VR_Ogre_FriendInWay(), care, giveup, cvar_hget(cvarh_vr_ogre_friendly_step), max(2, giveup)))
	I(OFS_RETURN) = qc::VR_Ogre_FriendInWay();
	t0 = F(OFS_RETURN);
	t1 = qbi::cvar_hget(G->cvarh_vr_ogre_friendly_step);
	F(OFS_RETURN) = qbi::max_(2.0f, giveup);
	t0 = qc::VR_AI_FriendCare(QI(t0), care, giveup, t1, F(OFS_RETURN));
	if (!QI(t0))
	{
		// vr_ogre_ff_shots = vr_ogre_ff_shots + 1;
		G->vr_ogre_ff_shots = G->vr_ogre_ff_shots + 1.0f;
		// return FALSE;
		return QRET(0.0f);
	}
	// vr_ogre_ff_held = vr_ogre_ff_held + 1;
	G->vr_ogre_ff_held = G->vr_ogre_ff_held + 1.0f;
	// self.vr_mg3_volley = 0; // (a rocket ogre's: a new one next time)
	QSETF(G->self, fld::vr_mg3_volley, 657718, 0.0f);
	// self.attack_finished = self.vr_ag_ff_until; // (no shot went: its next try when the step is done, not its next attack's time)
	QSETF(G->self, fld::attack_finished, 657721, E(G->self)->vr_ag_ff_until);
	// self.attack_state = AS_SLIDING;
	QSETF(G->self, fld::attack_state, 657723, G->VR_ATT_DAGGER_);
	// self.think = self.th_run;
	QSETI(G->self, fld::think, 657726, E(G->self)->th_run);
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_ogre_friends.qc:76
void VR_Ogre_FriendStepOver ()
{
	QCPP_ENTERF(20067, 3);
	float t1 = F(87042); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.vr_ag_ff_until > 0 && time >= self.vr_ag_ff_until && self.attack_state == AS_SLIDING)
	t0 = E(G->self)->vr_ag_ff_until > 0.0f;
	if (QI(t0))
	{
		t1 = G->time >= E(G->self)->vr_ag_ff_until;
	}
	if ((t0 && t1) && E(G->self)->attack_state == G->VR_ATT_DAGGER_)
	{
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 657740, G->TRUE_);
		// self.vr_ag_ff_until = 0;
		QSETF(G->self, fld::vr_ag_ff_until, 657742, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Ogre_FriendOnLob ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Ogre_FriendOnLob (F(OFS_PARM0));
}
void VR_Ogre_FriendInWay ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Ogre_FriendInWay ();
}
void VR_Ogre_FriendHold ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Ogre_FriendHold ();
}
void VR_Ogre_FriendStepOver ()
{
	float *const qg = qcvm->globals;
	qc::VR_Ogre_FriendStepOver ();
	QCPP_DONEG();
}
} // namespace qct
