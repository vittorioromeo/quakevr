// vr_portal_ai.cpp -- the game code of QuakeC's vr_portal_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/weapons.h"
#include "gview/vr_portal_ai.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AI_PortalEligible = 565;
constexpr int VR_AI_AimOrigin = 566;
constexpr int VR_AI_Origin = 567;
constexpr int VR_AI_Point = 568;
constexpr int VR_AI_Vector = 569;
constexpr int VR_AI_ShotReady = 570;
constexpr int VR_AI_Beam = 571;
constexpr int VR_AI_Lightning = 572;
constexpr int VR_AI_HomePoint = 573;
constexpr int VR_AI_Tag = 574;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_portal_ai.qc:6
float VR_AI_PortalEligible (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_PortalEligible);
	if (self->vr_ag != 0.0f)
	{
		float t0 = qc::VR_WP_CarriesRanged (self);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_AM_HasSpell (self);
		}
		return t0 || F (OFS_RETURN);
	}
	if ((!(self->th_missile) && QCPP_SNE (self->classname, qstr::monster_boss)) ||
	    (QCPP_SEQ (self->classname, qstr::monster_gremlin) && (!self->stoleweapon || self->weapon == WID_AXE)))
	{
		return 0.0f;
	}
	return QCPP_SNE (self->classname, qstr::monster_dog) && QCPP_SNE (self->classname, qstr::monster_demon1) &&
	       QCPP_SNE (self->classname, qstr::monster_tarbaby) && QCPP_SNE (self->classname, qstr::monster_eel) &&
	       QCPP_SNE (self->classname, qstr::monster_fish) && QCPP_SNE (self->classname, qstr::monster_knight);
}

// vr_portal_ai.qc:23
glm::vec3 VR_AI_AimOrigin (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_AimOrigin);
	glm::vec3 o = E (targ)->origin;
	if (E (targ)->vr_prone && QCPP_SEQ (E (targ)->classname, qstr::player))
	{
		o.z = qbi::min_ (o.z,
		                 (E (targ)->origin.z + E (targ)->mins.z) +
		                     (0.5f * qbi::min_ (32.0f, qbi::max_ (12.0f, qbi::cvar_hget (G->cvarh_vr_prone_height)))));
	}
	return o;
}

// vr_portal_ai.qc:33
glm::vec3 VR_AI_Origin (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Origin);
	if ((targ == self->vr_ai_target) && (self->vr_ai_gate > 0.0f))
	{
		QSETV (OFS_RETURN, qc::VR_AI_AimOrigin (targ));
		return bi::portal_ai_map (self->vr_ai_gate, QV (OFS_RETURN), 0.0f);
	}
	return qc::VR_AI_AimOrigin (targ);
}

// vr_portal_ai.qc:38
glm::vec3 VR_AI_Point (Ent self, glm::vec3 point)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Point);
	// vector(vector point) VR_AI_Point = { return portal_ai_map(self.vr_ai_gate, point, FALSE); };
	return bi::portal_ai_map (self->vr_ai_gate, point, 0.0f);
}

// vr_portal_ai.qc:39
glm::vec3 VR_AI_Vector (Ent self, glm::vec3 velocity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Vector);
	// vector(vector velocity) VR_AI_Vector = { return portal_ai_map(self.vr_ai_gate, velocity, TRUE); };
	return bi::portal_ai_map (self->vr_ai_gate, velocity, 1.0f);
}

// vr_portal_ai.qc:44
float VR_AI_ShotReady (Ent self, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_ShotReady);
	if (self->vr_ai_gate <= 0.0f)
	{
		return 1.0f;
	}
	if ((self->enemy.ofs () != self->vr_ai_target.ofs ()) || (E (self->enemy)->health <= 0.0f))
	{
		return 0.0f;
	}
	return float (
	    bi::portal_ai_sight (self, self->enemy, from, E (self->enemy)->origin + E (self->enemy)->view_ofs, self->vr_ai_gate) >
	    0.0f);
}

// vr_portal_ai.qc:51
void VR_AI_Beam (Ent self, float type, glm::vec3 from, glm::vec3 to, float part)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Beam);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), type);
	qc::WriteEntity (to::everyoneLossy (), self);
	qc::WriteByte (to::everyoneLossy (), part);
	qc::WriteVec3 (to::everyoneLossy (), from);
	qc::WriteVec3 (to::everyoneLossy (), to);
}

// vr_portal_ai.qc:62
void VR_AI_Lightning (glm::vec3 from, glm::vec3 dir, float reach, float type, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Lightning);
	float ternary_77514;
	glm::vec3 ternary, ternary_77527, v0;
	if (!QI (qc::VR_AI_ShotReady (game::self (), from)))
	{
		return;
	}
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		v0 = qbi::normalize (dir) * reach;
		ternary = from + v0;
	}
	else
	{
		v0 = E (G->self)->origin;
		glm::vec3 v1 = qbi::normalize (dir) * reach;
		ternary = v0 + v1;
	}
	glm::vec3 end = ternary;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary_77514 = MOVE_PORTALS;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	bi::traceline (from, end, (float)(1 | (int)ternary_77514), G->self);
	glm::vec3 finish = G->trace_endpos;
	if (bi::portal_crossings () > 0.0f)
	{
		glm::vec3 entry = bi::portal_entry (0.0f);
		glm::vec3 exit = bi::portal_exit (bi::portal_crossings () - 1.0f);
		glm::vec3 turned = bi::portal_turn (qbi::normalize (dir));
		qc::VR_AI_Beam (game::self (), type, from, entry, 0.0f);
		qc::VR_AI_Beam (game::self (), type, exit, finish, 1.0f);
		qc::LightningDamage (from, entry, G->self, damage);
		qc::LightningDamage (exit, finish + (turned * 4.0f), G->self, damage);
		return;
	}
	qc::VR_AI_Beam (game::self (), type, from, finish, 0.0f);
	if (type == TE_LIGHTNING2)
	{
		ternary_77527 = qbi::normalize (dir) * 4.0f;
	}
	else
	{
		ternary_77527 = qk::VEC_ORIGIN;
	}
	qc::LightningDamage (from, finish + ternary_77527, G->self, damage);
	// (into a liquid it conducts as the player's beam does: one conduction for all)
	qc::VR_LGWater_Beam (from, finish);
}

// vr_portal_ai.qc:86
glm::vec3 VR_AI_HomePoint (Ent self, glm::vec3 point)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_HomePoint);
	self.set (&qfields::vr_ai_gate, 0.0f);
	if (!QI (qc::point_visible (self, self->origin, point)))
	{
		self.set (&qfields::vr_ai_gate, bi::portal_ai_sight (self, self->enemy, self->origin, point, 0.0f));
	}
	return bi::portal_ai_map (self->vr_ai_gate, point, 0.0f);
}

// vr_portal_ai.qc:94
void VR_AI_Tag (Ent self, Ent projectile)
{
	const FnFrame frame (fnum::VR_AI_Tag);
	projectile.set (&qfields::vr_ai_target, self->enemy);
	projectile.set (&qfields::vr_ai_gate, self->vr_ai_gate);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
