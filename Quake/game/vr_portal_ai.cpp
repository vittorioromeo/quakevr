// vr_portal_ai.cpp -- the game code of QuakeC's vr_portal_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/weapons.h"
#include "gview/vr_portal_ai.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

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
} // namespace qb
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
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.vr_ag) { return VR_WP_CarriesRanged(self) || VR_AM_HasSpell(self); }
	if (self->vr_ag != 0.0f)
	{
		t0 = qc::VR_WP_CarriesRanged (self);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_AM_HasSpell (self);
		}
		return t0 || F (OFS_RETURN);
	}
	// if((!self.th_missile && self.classname != "monster_boss") ||
	t0 = !(self->th_missile);
	if (QI (t0))
	{
		t1 = QCPP_SNE (self->classname, qstr::monster_boss);
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		// (self.classname == "monster_gremlin" && (!self.stoleweapon || self.weapon == WID_AXE))) { return FALSE; }
		t1 = QCPP_SEQ (self->classname, qstr::monster_gremlin) && (!self->stoleweapon || self->weapon == 2.0f);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	// return self.classname != "monster_dog" && self.classname != "monster_demon1" &&
	t0 = QCPP_SNE (self->classname, qstr::monster_dog);
	if (QI (t0))
	{
		t1 = QCPP_SNE (self->classname, qstr::monster_demon1);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// self.classname != "monster_tarbaby" && self.classname != "monster_eel" &&
		t1 = QCPP_SNE (self->classname, qstr::monster_tarbaby);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SNE (self->classname, qstr::monster_eel);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// self.classname != "monster_fish" && self.classname != "monster_knight";
		t1 = QCPP_SNE (self->classname, qstr::monster_fish);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SNE (self->classname, qstr::monster_knight);
	}
	return t0 && t1;
}

// vr_portal_ai.qc:23
glm::vec3 VR_AI_AimOrigin (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_AimOrigin);
	float t0, t2;
	glm::vec3 o;
	// vector o = targ.origin;
	o = E (targ)->origin;
	// if(targ.vr_prone && targ.classname == "player")
	t0 = E (targ)->vr_prone;
	t2 = t0 != 0.0f;
	if (QI (t2))
	{
		t2 = QCPP_SEQ (E (targ)->classname, qstr::player);
	}
	if (t0 && t2)
	{
		// o_z = min(o_z, targ.origin_z + targ.mins_z + 0.5 * min(32, max(12, cvar_hget(cvarh_vr_prone_height))));
		t0 = E (targ)->origin.z + E (targ)->mins.z;
		t2 = 0.5f * qbi::min_ (32.0f, qbi::max_ (12.0f, qbi::cvar_hget (G->cvarh_vr_prone_height)));
		o.z = qbi::min_ (o.z, t0 + t2);
	}
	// return o;
	return o;
}

// vr_portal_ai.qc:33
glm::vec3 VR_AI_Origin (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Origin);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	int t0;
	// if(targ == self.vr_ai_target && self.vr_ai_gate > 0)
	t0 = QI (targ == self->vr_ai_target);
	if (t0)
	{
		t1 = self->vr_ai_gate > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// return portal_ai_map(self.vr_ai_gate, VR_AI_AimOrigin(targ), FALSE);
		QSETV (OFS_RETURN, qc::VR_AI_AimOrigin (targ));
		return bi::portal_ai_map (self->vr_ai_gate, QV (OFS_RETURN), G->cVR_OffHand);
	}
	// return VR_AI_AimOrigin(targ);
	return qc::VR_AI_AimOrigin (targ);
}

// vr_portal_ai.qc:38
glm::vec3 VR_AI_Point (Ent self, glm::vec3 point)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Point);
	// vector(vector point) VR_AI_Point = { return portal_ai_map(self.vr_ai_gate, point, FALSE); };
	return bi::portal_ai_map (self->vr_ai_gate, point, G->cVR_OffHand);
}

// vr_portal_ai.qc:39
glm::vec3 VR_AI_Vector (Ent self, glm::vec3 velocity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Vector);
	// vector(vector velocity) VR_AI_Vector = { return portal_ai_map(self.vr_ai_gate, velocity, TRUE); };
	return bi::portal_ai_map (self->vr_ai_gate, velocity, G->TRUE_);
}

// vr_portal_ai.qc:44
float VR_AI_ShotReady (Ent self, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_ShotReady);
	float t0;
	int t1;
	glm::vec3 v0;
	// if(self.vr_ai_gate <= 0) { return TRUE; }
	if (self->vr_ai_gate <= 0.0f)
	{
		return G->TRUE_;
	}
	// if(self.enemy != self.vr_ai_target || self.enemy.health <= 0) { return FALSE; }
	t1 = self->vr_ai_target.ofs ();
	t0 = self->enemy.ofs () != t1;
	if (!QI (t0))
	{
		t1 = QI (E (self->enemy)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		return 0.0f;
	}
	// return portal_ai_sight(self, self.enemy, from, self.enemy.origin + self.enemy.view_ofs, self.vr_ai_gate) > 0;
	v0 = E (self->enemy)->origin;
	t0 = bi::portal_ai_sight (self, self->enemy, from, v0 + E (self->enemy)->view_ofs, self->vr_ai_gate) > 0.0f;
	return t0;
}

// vr_portal_ai.qc:51
void VR_AI_Beam (Ent self, float type, glm::vec3 from, glm::vec3 to, float part)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Beam);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, type);
	qc::WriteByte (to::everyoneLossy (), type);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity (to::everyoneLossy (), self);
	// WriteByte(MSG_BROADCAST, part);
	qc::WriteByte (to::everyoneLossy (), part);
	// WriteVec3(MSG_BROADCAST, from);
	qc::WriteVec3 (to::everyoneLossy (), from);
	// WriteVec3(MSG_BROADCAST, to);
	qc::WriteVec3 (to::everyoneLossy (), to);
	// };
}

// vr_portal_ai.qc:62
void VR_AI_Lightning (glm::vec3 from, glm::vec3 dir, float reach, float type, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Lightning);
	float ternary_77514, t0;
	glm::vec3 end, ternary, finish, entry, exit, turned, ternary_77527, v0, v1;
	// if(!VR_AI_ShotReady(from)) { return; }
	t0 = qc::VR_AI_ShotReady (game::self (), from);
	if (!QI (t0))
	{
		return;
	}
	// vector end = self.vr_ai_gate > 0 ? from + normalize(dir) * reach : self.origin + normalize(dir) * reach;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		v0 = qbi::normalize (dir) * reach;
		ternary = from + v0;
	}
	else
	{
		v0 = E (G->self)->origin;
		v1 = qbi::normalize (dir) * reach;
		ternary = v0 + v1;
	}
	end = ternary;
	// traceline(from, end, TRUE | (self.vr_ai_gate > 0 ? MOVE_PORTALS : 0), self);
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary_77514 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	bi::traceline (from, end, (float)((int)G->TRUE_ | (int)ternary_77514), G->self);
	// vector finish = trace_endpos;
	finish = G->trace_endpos;
	// if(portal_crossings() > 0)
	t0 = bi::portal_crossings () > 0.0f;
	if (QI (t0))
	{
		// vector entry = portal_entry(0);
		entry = bi::portal_entry (0.0f);
		// vector exit = portal_exit(portal_crossings() - 1);
		exit = bi::portal_exit (bi::portal_crossings () - 1.0f);
		// vector turned = portal_turn(normalize(dir));
		turned = bi::portal_turn (qbi::normalize (dir));
		// VR_AI_Beam(type, from, entry, 0);
		qc::VR_AI_Beam (game::self (), type, from, entry, 0.0f);
		// VR_AI_Beam(type, exit, finish, 1);
		qc::VR_AI_Beam (game::self (), type, exit, finish, 1.0f);
		// LightningDamage(from, entry, self, damage);
		qc::LightningDamage (from, entry, G->self, damage);
		// LightningDamage(exit, finish + turned * 4, self, damage);
		qc::LightningDamage (exit, finish + (turned * 4.0f), G->self, damage);
		// };
		return;
	}
	// VR_AI_Beam(type, from, finish, 0);
	qc::VR_AI_Beam (game::self (), type, from, finish, 0.0f);
	// LightningDamage(from, finish + (type == TE_LIGHTNING2 ? normalize(dir) * 4 : VEC_ORIGIN), self, damage);
	if (type == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		ternary_77527 = qbi::normalize (dir) * 4.0f;
	}
	else
	{
		ternary_77527 = G->VEC_ORIGIN_;
	}
	qc::LightningDamage (from, finish + ternary_77527, G->self, damage);
	// VR_LGWater_Beam(from, finish); // (into a liquid it conducts as the player's beam does: one conduction for all)
	qc::VR_LGWater_Beam (from, finish);
	// };
}

// vr_portal_ai.qc:86
glm::vec3 VR_AI_HomePoint (Ent self, glm::vec3 point)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_HomePoint);
	int t0;
	// self.vr_ai_gate = 0;
	self.set (&qfields::vr_ai_gate, 0.0f);
	// if(!point_visible(self.origin, point))
	t0 = QI (qc::point_visible (self, self->origin, point));
	if (!t0)
	{
		// self.vr_ai_gate = portal_ai_sight(self, self.enemy, self.origin, point, 0);
		self.set (&qfields::vr_ai_gate, bi::portal_ai_sight (self, self->enemy, self->origin, point, 0.0f));
	}
	// return portal_ai_map(self.vr_ai_gate, point, FALSE);
	return bi::portal_ai_map (self->vr_ai_gate, point, G->cVR_OffHand);
}

// vr_portal_ai.qc:94
void VR_AI_Tag (Ent self, Ent projectile)
{
	const FnFrame frame (fnum::VR_AI_Tag);
	// projectile.vr_ai_target = self.enemy;
	projectile.set (&qfields::vr_ai_target, self->enemy);
	// projectile.vr_ai_gate = self.vr_ai_gate;
	projectile.set (&qfields::vr_ai_gate, self->vr_ai_gate);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AI_PortalEligible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_PortalEligible (game::self ());
}
void VR_AI_AimOrigin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_AimOrigin (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AI_Origin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Origin (game::self (), Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AI_Point ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Point (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AI_Vector ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Vector (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AI_ShotReady ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_ShotReady (game::self (), QV (OFS_PARM0));
}
void VR_AI_Beam ()
{
	float* const qg = qcvm->globals;
	qc::VR_AI_Beam (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AI_Lightning ()
{
	float* const qg = qcvm->globals;
	qc::VR_AI_Lightning (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AI_HomePoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_HomePoint (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AI_Tag ()
{
	float* const qg = qcvm->globals;
	qc::VR_AI_Tag (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
