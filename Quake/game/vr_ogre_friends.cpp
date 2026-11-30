// vr_ogre_friends.cpp -- the game code of QuakeC's vr_ogre_friends.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_ogre_friends.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Ogre_FriendOnLob = 20064;
constexpr int VR_Ogre_FriendInWay = 20065;
constexpr int VR_Ogre_FriendHold = 20066;
constexpr int VR_Ogre_FriendStepOver = 20067;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ogre_friends.qc:17
int VR_Ogre_FriendOnLob (float deg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendOnLob, 1);
	const Ent self = game::self ();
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
		frame.loop (2);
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
		qc::VR_AG_ArcBurst(self->origin, ternary_77506, G->cVR_OffHand);
		// if(VR_AI_IsFriend(vr_ag_arc_hit))
		t0 = qc::VR_AI_IsFriend(G->vr_ag_arc_hit.ofs ()) != 0.0f;
		if (t0)
		{
			// return vr_ag_arc_hit;
			return G->vr_ag_arc_hit.ofs ();
		}
		// }
		i = i + 1.0f;
	}
	// return world;
	return G->world.ofs ();
}

// vr_ogre_friends.qc:36
int VR_Ogre_FriendInWay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendInWay, 3);
	const Ent self = game::self ();
	float t1 = F(87042); // (read before written on a path: the VM's slot)
	float deg, d, ternary;
	int t0;
	glm::vec3 v0;
	// if(!self.enemy || self.vr_ai_gate > 0)
	t0 = QI(QCPP_ENOT(self->enemy));
	if (!t0)
	{
		t1 = self->vr_ai_gate > 0.0f;
	}
	if (QF(t0) || t1)
	{
		// return world;
		return G->world.ofs ();
	}
	// float deg = cvar_hget(cvarh_vr_ogre_friendly_spread);
	deg = qbi::cvar_hget(G->cvarh_vr_ogre_friendly_spread);
	// if(!self.vr_mg3_mon)
	if (!QI(self->vr_mg3_mon))
	{
		// return VR_Ogre_FriendOnLob(deg);
		return qc::VR_Ogre_FriendOnLob(deg);
	}
	// float d = vlen(self.enemy.origin - self.origin);
	d = qbi::vlen(E(self->enemy)->origin - self->origin);
	// return VR_AG_FriendInLine(self.origin + '0 0 16', max(deg, d > 1 ? (64 * self.vr_mg3_volley / d) * (180 / 3.14159) : 0));
	v0 = self->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	if (d > 1.0f)
	{
		ternary = ((64.0f * self->vr_mg3_volley) / d) * 57.295826f;
	}
	else
	{
		ternary = 0.0f;
	}
	F(OFS_RETURN) = qbi::max_(deg, ternary);
	return qc::VR_AG_FriendInLine(v0, F(OFS_RETURN));
}

// vr_ogre_friends.qc:53
float VR_Ogre_FriendHold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendHold, 2);
	const Ent self = game::self ();
	float care, giveup, t0, t1;
	// float care = cvar_hget(cvarh_vr_ogre_friendly_care);
	care = qbi::cvar_hget(G->cvarh_vr_ogre_friendly_care);
	// if(care <= 0)
	if (care <= 0.0f)
	{
		// vr_ogre_ff_shots = vr_ogre_ff_shots + 1;
		G->vr_ogre_ff_shots = G->vr_ogre_ff_shots + 1.0f;
		// return FALSE;
		return 0.0f;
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
		return 0.0f;
	}
	// vr_ogre_ff_held = vr_ogre_ff_held + 1;
	G->vr_ogre_ff_held = G->vr_ogre_ff_held + 1.0f;
	// self.vr_mg3_volley = 0; // (a rocket ogre's: a new one next time)
	self.set (&qfields::vr_mg3_volley, 0.0f);
	// self.attack_finished = self.vr_ag_ff_until; // (no shot went: its next try when the step is done, not its next attack's time)
	self.set (&qfields::attack_finished, self->vr_ag_ff_until);
	// self.attack_state = AS_SLIDING;
	self.set (&qfields::attack_state, G->VR_ATT_DAGGER_);
	// self.think = self.th_run;
	self.set (&qfields::think, self->th_run);
	// return TRUE;
	return G->TRUE_;
}

// vr_ogre_friends.qc:76
void VR_Ogre_FriendStepOver ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendStepOver, 3);
	const Ent self = game::self ();
	float t1 = F(87042); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.vr_ag_ff_until > 0 && time >= self.vr_ag_ff_until && self.attack_state == AS_SLIDING)
	t0 = self->vr_ag_ff_until > 0.0f;
	if (QI(t0))
	{
		t1 = G->time >= self->vr_ag_ff_until;
	}
	if ((t0 && t1) && self->attack_state == G->VR_ATT_DAGGER_)
	{
		// self.attack_state = AS_STRAIGHT;
		self.set (&qfields::attack_state, G->TRUE_);
		// self.vr_ag_ff_until = 0;
		self.set (&qfields::vr_ag_ff_until, 0.0f);
	}
	// };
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
