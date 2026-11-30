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
constexpr int portal_ai_map = 323;
constexpr int portal_ai_sight = 322;
constexpr int WriteVec3 = 273;
constexpr int traceline = 15;
constexpr int portal_crossings = 251;
constexpr int portal_entry = 252;
constexpr int portal_exit = 253;
constexpr int portal_turn = 254;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_portal_ai.qc:6
float VR_AI_PortalEligible ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_PortalEligible, 3);
	const Ent self = game::self ();
	float t1 = F(77998); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.vr_ag) { return VR_WP_CarriesRanged(self) || VR_AM_HasSpell(self); }
	if (self->vr_ag != 0.0f)
	{
		t0 = qc::VR_WP_CarriesRanged(G->self.ofs ());
		if (!(t0 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_AM_HasSpell(G->self.ofs ());
		}
		return t0 || F(OFS_RETURN);
	}
	// if((!self.th_missile && self.classname != "monster_boss") ||
	t0 = !(self->th_missile);
	if (QI(t0))
	{
		t1 = QCPP_SNE(self->classname, QSTR(53517, "monster_boss"));
	}
	t0 = t0 && t1;
	if (!QI(t0))
	{
		// (self.classname == "monster_gremlin" && (!self.stoleweapon || self.weapon == WID_AXE))) { return FALSE; }
		t1 = QCPP_SEQ(self->classname, QSTR(53518, "monster_gremlin")) && (!self->stoleweapon || self->weapon == 2.0f);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	// return self.classname != "monster_dog" && self.classname != "monster_demon1" &&
	t0 = QCPP_SNE(self->classname, QSTR(53519, "monster_dog"));
	if (QI(t0))
	{
		t1 = QCPP_SNE(self->classname, QSTR(53520, "monster_demon1"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// self.classname != "monster_tarbaby" && self.classname != "monster_eel" &&
		t1 = QCPP_SNE(self->classname, QSTR(53521, "monster_tarbaby"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QCPP_SNE(self->classname, QSTR(53522, "monster_eel"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// self.classname != "monster_fish" && self.classname != "monster_knight";
		t1 = QCPP_SNE(self->classname, QSTR(53523, "monster_fish"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QCPP_SNE(self->classname, QSTR(53524, "monster_knight"));
	}
	return t0 && t1;
}

// vr_portal_ai.qc:23
glm::vec3 VR_AI_AimOrigin (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_AimOrigin, 4);
	float t0, t2;
	glm::vec3 o;
	// vector o = targ.origin;
	o = E(targ)->origin;
	// if(targ.vr_prone && targ.classname == "player")
	t0 = E(targ)->vr_prone;
	t2 = t0 != 0.0f;
	if (QI(t2))
	{
		t2 = QCPP_SEQ(E(targ)->classname, QSTR(53483, "player"));
	}
	if (t0 && t2)
	{
		// o_z = min(o_z, targ.origin_z + targ.mins_z + 0.5 * min(32, max(12, cvar_hget(cvarh_vr_prone_height))));
		t0 = E(targ)->origin.z + E(targ)->mins.z;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prone_height);
		t2 = 0.5f * qbi::min_(32.0f, qbi::max_(12.0f, F(OFS_RETURN)));
		o.z = qbi::min_(o.z, t0 + t2);
	}
	// return o;
	return o;
}

// vr_portal_ai.qc:33
glm::vec3 VR_AI_Origin (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Origin, 3);
	const Ent self = game::self ();
	float t1 = F(77998); // (read before written on a path: the VM's slot)
	int t0;
	// if(targ == self.vr_ai_target && self.vr_ai_gate > 0)
	t0 = QI(targ == self->vr_ai_target.ofs ());
	if (t0)
	{
		t1 = self->vr_ai_gate > 0.0f;
	}
	if (QF(t0) && t1)
	{
		// return portal_ai_map(self.vr_ai_gate, VR_AI_AimOrigin(targ), FALSE);
		QSETV(OFS_RETURN, qc::VR_AI_AimOrigin(targ));
		return QBUILTINV(qb::portal_ai_map, self->vr_ai_gate, QV(OFS_RETURN), G->cVR_OffHand);
	}
	// return VR_AI_AimOrigin(targ);
	return qc::VR_AI_AimOrigin(targ);
}

// vr_portal_ai.qc:38
glm::vec3 VR_AI_Point (glm::vec3 point)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Point, 4);
	const Ent self = game::self ();
	// vector(vector point) VR_AI_Point = { return portal_ai_map(self.vr_ai_gate, point, FALSE); };
	return QBUILTINV(qb::portal_ai_map, self->vr_ai_gate, point, G->cVR_OffHand);
}

// vr_portal_ai.qc:39
glm::vec3 VR_AI_Vector (glm::vec3 velocity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Vector, 4);
	const Ent self = game::self ();
	// vector(vector velocity) VR_AI_Vector = { return portal_ai_map(self.vr_ai_gate, velocity, TRUE); };
	return QBUILTINV(qb::portal_ai_map, self->vr_ai_gate, velocity, G->TRUE_);
}

// vr_portal_ai.qc:44
float VR_AI_ShotReady (glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_ShotReady, 3);
	const Ent self = game::self ();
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
	if (!QI(t0))
	{
		t1 = QI(E(self->enemy)->health <= 0.0f);
	}
	if (t0 || QF(t1))
	{
		return 0.0f;
	}
	// return portal_ai_sight(self, self.enemy, from, self.enemy.origin + self.enemy.view_ofs, self.vr_ai_gate) > 0;
	v0 = E(self->enemy)->origin;
	t0 = QBUILTINF(qb::portal_ai_sight, G->self, self->enemy.bits (), from, v0 + E(self->enemy)->view_ofs, self->vr_ai_gate) > 0.0f;
	return t0;
}

// vr_portal_ai.qc:51
void VR_AI_Beam (float type, glm::vec3 from, glm::vec3 to, float part)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Beam, 3);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, type);
	qc::WriteByte(G->cVR_OffHand, type);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	// WriteByte(MSG_BROADCAST, part);
	qc::WriteByte(G->cVR_OffHand, part);
	// WriteVec3(MSG_BROADCAST, from);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, from);
	// WriteVec3(MSG_BROADCAST, to);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, to);
	// };
}

// vr_portal_ai.qc:62
void VR_AI_Lightning (glm::vec3 from, glm::vec3 dir, float reach, float type, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Lightning, 2);
	float ternary_77514, t0;
	glm::vec3 end, ternary, finish, entry, exit, turned, ternary_77527, v0, v1;
	// if(!VR_AI_ShotReady(from)) { return; }
	t0 = qc::VR_AI_ShotReady(from);
	if (!QI(t0))
	{
		return;
	}
	// vector end = self.vr_ai_gate > 0 ? from + normalize(dir) * reach : self.origin + normalize(dir) * reach;
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		v0 = qbi::normalize(dir) * reach;
		ternary = from + v0;
	}
	else
	{
		v0 = E(G->self)->origin;
		v1 = qbi::normalize(dir) * reach;
		ternary = v0 + v1;
	}
	end = ternary;
	// traceline(from, end, TRUE | (self.vr_ai_gate > 0 ? MOVE_PORTALS : 0), self);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary_77514 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	QBUILTIN(qb::traceline, from, end, (float)((int)G->TRUE_ | (int)ternary_77514), G->self);
	// vector finish = trace_endpos;
	finish = G->trace_endpos;
	// if(portal_crossings() > 0)
	t0 = QBUILTINF(qb::portal_crossings) > 0.0f;
	if (QI(t0))
	{
		// vector entry = portal_entry(0);
		entry = QBUILTINV(qb::portal_entry, 0.0f);
		// vector exit = portal_exit(portal_crossings() - 1);
		exit = QBUILTINV(qb::portal_exit, QBUILTINF(qb::portal_crossings) - 1.0f);
		// vector turned = portal_turn(normalize(dir));
		turned = QBUILTINV(qb::portal_turn, qbi::normalize(dir));
		// VR_AI_Beam(type, from, entry, 0);
		qc::VR_AI_Beam(type, from, entry, 0.0f);
		// VR_AI_Beam(type, exit, finish, 1);
		qc::VR_AI_Beam(type, exit, finish, 1.0f);
		// LightningDamage(from, entry, self, damage);
		qc::LightningDamage(from, entry, G->self.ofs (), damage);
		// LightningDamage(exit, finish + turned * 4, self, damage);
		qc::LightningDamage(exit, finish + (turned * 4.0f), G->self.ofs (), damage);
		// };
		return;
	}
	// VR_AI_Beam(type, from, finish, 0);
	qc::VR_AI_Beam(type, from, finish, 0.0f);
	// LightningDamage(from, finish + (type == TE_LIGHTNING2 ? normalize(dir) * 4 : VEC_ORIGIN), self, damage);
	if (type == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		ternary_77527 = qbi::normalize(dir) * 4.0f;
	}
	else
	{
		ternary_77527 = G->VEC_ORIGIN_;
	}
	qc::LightningDamage(from, finish + ternary_77527, G->self.ofs (), damage);
	// VR_LGWater_Beam(from, finish); // (into a liquid it conducts as the player's beam does: one conduction for all)
	qc::VR_LGWater_Beam(from, finish);
	// };
}

// vr_portal_ai.qc:86
glm::vec3 VR_AI_HomePoint (glm::vec3 point)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_HomePoint, 5);
	const Ent self = game::self ();
	int t0;
	// self.vr_ai_gate = 0;
	self.set (&qfields::vr_ai_gate, 0.0f);
	// if(!point_visible(self.origin, point))
	t0 = QI(qc::point_visible(self->origin, point));
	if (!t0)
	{
		// self.vr_ai_gate = portal_ai_sight(self, self.enemy, self.origin, point, 0);
		QBUILTIN(qb::portal_ai_sight, G->self, self->enemy.bits (), self->origin, point, 0.0f);
		self.set (&qfields::vr_ai_gate, F(OFS_RETURN));
	}
	// return portal_ai_map(self.vr_ai_gate, point, FALSE);
	return QBUILTINV(qb::portal_ai_map, self->vr_ai_gate, point, G->cVR_OffHand);
}

// vr_portal_ai.qc:94
void VR_AI_Tag (int projectile)
{
	const FnFrame frame (fnum::VR_AI_Tag, 7);
	const Ent self = game::self ();
	// projectile.vr_ai_target = self.enemy;
	Ent (projectile).set (&qfields::vr_ai_target, self->enemy);
	// projectile.vr_ai_gate = self.vr_ai_gate;
	Ent (projectile).set (&qfields::vr_ai_gate, self->vr_ai_gate);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AI_PortalEligible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AI_PortalEligible ();
}
void VR_AI_AimOrigin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_AimOrigin (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AI_Origin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Origin (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AI_Point ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Point (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AI_Vector ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Vector (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AI_ShotReady ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AI_ShotReady (QV(OFS_PARM0));
}
void VR_AI_Beam ()
{
	float *const qg = qcvm->globals;
	qc::VR_AI_Beam (F(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_AI_Lightning ()
{
	float *const qg = qcvm->globals;
	qc::VR_AI_Lightning (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_AI_HomePoint ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_HomePoint (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_AI_Tag ()
{
	float *const qg = qcvm->globals;
	qc::VR_AI_Tag (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
