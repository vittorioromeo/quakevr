// vr_ogre_friends.cpp -- the game code of QuakeC's vr_ogre_friends.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_ogre_friends.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Ogre_FriendOnLob = 20064;
constexpr int VR_Ogre_FriendInWay = 20065;
constexpr int VR_Ogre_FriendHold = 20066;
constexpr int VR_Ogre_FriendStepOver = 20067;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ogre_friends.qc:17
Ent VR_Ogre_FriendOnLob (Ent self, float deg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendOnLob);
	float ternary, ternary_77509;
	glm::vec3 ternary_77506;
	int probe = bi::spawn ().ofs ();
	qc::OgreGrenadeAim (self, Ent (probe), self->origin);
	glm::vec3 vel = E (probe)->velocity;
	bi::remove (Ent (probe));
	float i = 0.0f;
	while (frame.turn ())
	{
		if (deg > 0.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		if (!(i < ternary))
			break;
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
			ternary_77506 = qc::VR_AG_Rotate (vel, glm::vec3 (0.0f, 0.0f, 1.0f), ternary_77509);
		}
		qc::VR_AG_ArcBurst (self, self->origin, ternary_77506, 0.0f);
		if (qc::VR_AI_IsFriend (self, G->vr_ag_arc_hit) != 0.0f)
		{
			return G->vr_ag_arc_hit;
		}
		i = i + 1.0f;
	}
	return G->world;
}

// vr_ogre_friends.qc:36
Ent VR_Ogre_FriendInWay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendInWay);
	float ternary;
	if (QCPP_ENOT (self->enemy) || (self->vr_ai_gate > 0.0f))
	{
		return G->world;
	}
	float deg = qbi::cvar_hget (G->cvarh_vr_ogre_friendly_spread);
	if (!QI (self->vr_mg3_mon))
	{
		return qc::VR_Ogre_FriendOnLob (self, deg);
	}
	float d = qbi::vlen (E (self->enemy)->origin - self->origin);
	glm::vec3 v0 = self->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	if (d > 1.0f)
	{
		ternary = ((64.0f * self->vr_mg3_volley) / d) * 57.295826f;
	}
	else
	{
		ternary = 0.0f;
	}
	return qc::VR_AG_FriendInLine (self, v0, qbi::max_ (deg, ternary));
}

// vr_ogre_friends.qc:53
float VR_Ogre_FriendHold (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendHold);
	float care = qbi::cvar_hget (G->cvarh_vr_ogre_friendly_care);
	if (care <= 0.0f)
	{
		G->vr_ogre_ff_shots = G->vr_ogre_ff_shots + 1.0f;
		return 0.0f;
	}
	float giveup = qbi::cvar_hget (G->cvarh_vr_ogre_friendly_giveup);
	float t0 = qc::VR_Ogre_FriendInWay (self).bits ();
	if (!QI (qc::VR_AI_FriendCare (self,
	                               Ent (QI (t0)),
	                               care,
	                               giveup,
	                               qbi::cvar_hget (G->cvarh_vr_ogre_friendly_step),
	                               qbi::max_ (2.0f, giveup))))
	{
		G->vr_ogre_ff_shots = G->vr_ogre_ff_shots + 1.0f;
		return 0.0f;
	}
	G->vr_ogre_ff_held = G->vr_ogre_ff_held + 1.0f;
	// (a rocket ogre's: a new one next time)
	self.set (&qfields::vr_mg3_volley, 0.0f);
	// (no shot went: its next try when the step is done, not its next attack's time)
	self.set (&qfields::attack_finished, self->vr_ag_ff_until);
	self.set (&qfields::attack_state, qk::AS_SLIDING);
	self.set (&qfields::think, self->th_run);
	return 1.0f;
}

// vr_ogre_friends.qc:76
void VR_Ogre_FriendStepOver (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ogre_FriendStepOver);
	if (((self->vr_ag_ff_until > 0.0f) && (G->time >= self->vr_ag_ff_until)) && self->attack_state == qk::AS_SLIDING)
	{
		self.set (&qfields::attack_state, qk::AS_STRAIGHT);
		self.set (&qfields::vr_ag_ff_until, 0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
