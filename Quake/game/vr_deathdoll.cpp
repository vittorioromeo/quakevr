// vr_deathdoll.cpp -- the game code of QuakeC's vr_deathdoll.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_deathdoll.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DeathDoll_Precache = 2301;
constexpr int VR_DeathDoll_Avatar = 2302;
constexpr int VR_DeathDoll_Has = 2303;
constexpr int VR_DeathDoll_InUse = 2304;
constexpr int VR_DeathDoll_Anim = 2305;
constexpr int VR_DeathDoll_Make = 2306;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm deathdoll_s_s_body_made_moving {56497}; // "deathdoll: %s's body made, moving %v\n"
constexpr game::StrImm player_body {56494}; // "player_body"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_vrdoll_brawny_mdl {56492}; // "progs/vrdoll_brawny.mdl"
constexpr game::StrImm progs_vrdoll_fem_mdl {56493}; // "progs/vrdoll_fem.mdl"
constexpr game::StrImm progs_vrdoll_lean_mdl {56490}; // "progs/vrdoll_lean.mdl"
constexpr game::StrImm progs_vrdoll_mdl {56491}; // "progs/vrdoll.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_deathdoll.qc:23
void VR_DeathDoll_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDoll_Precache);
	float t0;
	// if(fileexists("progs/vrdoll_lean.mdl") && fileexists("progs/vrdoll.mdl") && fileexists("progs/vrdoll_brawny.mdl") &&
	t0 = bi::fileexists (qstr::progs_vrdoll_lean_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::progs_vrdoll_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (qstr::progs_vrdoll_brawny_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// fileexists("progs/vrdoll_fem.mdl"))
		bi::fileexists (qstr::progs_vrdoll_fem_mdl);
	}
	if (t0 && F (OFS_RETURN))
	{
		// precache_model("progs/vrdoll_lean.mdl");
		bi::precache_model (qstr::progs_vrdoll_lean_mdl);
		// precache_model("progs/vrdoll.mdl");
		bi::precache_model (qstr::progs_vrdoll_mdl);
		// precache_model("progs/vrdoll_brawny.mdl");
		bi::precache_model (qstr::progs_vrdoll_brawny_mdl);
		// precache_model("progs/vrdoll_fem.mdl");
		bi::precache_model (qstr::progs_vrdoll_fem_mdl);
		// vr_deathdoll_models = TRUE;
		G->vr_deathdoll_models = 1.0f;
	}
	// };
}

// vr_deathdoll.qc:37
float VR_DeathDoll_Avatar (Ent b, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDoll_Avatar);
	glm::vec3 ab, v0;
	// if(!vr_deathdoll_models)
	if (!QI (G->vr_deathdoll_models))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector ab = avatarbody(p);
	ab = bi::avatarbody (p);
	// if(ab_x < 0 || ab_y <= 0)
	if ((ab.x < 0.0f) || (ab.y <= 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(ab_x < 1)      { setmodel(b, "progs/vrdoll_lean.mdl"); }
	if (ab.x < 1.0f)
	{
		bi::setmodel (b, qstr::progs_vrdoll_lean_mdl);
		// else if(ab_x < 2) { setmodel(b, "progs/vrdoll.mdl"); }
	}
	else if (ab.x < 2.0f)
	{
		bi::setmodel (b, qstr::progs_vrdoll_mdl);
		// else if(ab_x < 3) { setmodel(b, "progs/vrdoll_brawny.mdl"); }
	}
	else if (ab.x < 3.0f)
	{
		bi::setmodel (b, qstr::progs_vrdoll_brawny_mdl);
		// else              { setmodel(b, "progs/vrdoll_fem.mdl"); }
	}
	else
	{
		bi::setmodel (b, qstr::progs_vrdoll_fem_mdl);
		// setsize(b, VEC_HULL_MIN, VEC_HULL_MAX);
	}
	bi::setsize (b, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// b.model_scale = '1 1 1' * (ab_y - 1); // (an offset from 1: the engine's ragdoll and drawing scale)
	v0 = glm::vec3 (1.0f, 1.0f, 1.0f) * (ab.y - 1.0f);
	b.set (&qfields::model_scale, v0);
	// b.frame = 0;
	b.set (&qfields::frame, 0.0f);
	// if(ab_y > 1)
	if (ab.y > 1.0f)
	{
		// setorigin(b, b.origin + '0 0 24' * (ab_y - 1)); // (the feet, at -24 * size, on the floor)
		bi::setorigin (b, E (b)->origin + (glm::vec3 (0.0f, 0.0f, 24.0f) * (ab.y - 1.0f)));
	}
	// return TRUE;
	return 1.0f;
}

// vr_deathdoll.qc:63
float VR_DeathDoll_Has (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDoll_Has);
	int t1 = I (80717); // (read before written on a path: the VM's slot)
	int t0;
	// return p.vr_deathdoll_body != world && p.vr_deathdoll_body.vr_deathdoll == p;
	t0 = QI (E (p)->vr_deathdoll_body != G->world);
	if (t0)
	{
		t1 = QI (E (E (p)->vr_deathdoll_body)->vr_deathdoll == p);
	}
	return QF (t0) && QF (t1);
}

// vr_deathdoll.qc:69
float VR_DeathDoll_InUse (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDoll_InUse);
	int t1 = I (80717); // (read before written on a path: the VM's slot)
	int t0;
	// return b.vr_deathdoll != world && b.vr_deathdoll.health <= 0 && b.vr_deathdoll.vr_deathdoll_body == b;
	t0 = QI (E (b)->vr_deathdoll != G->world);
	if (t0)
	{
		t1 = QI (E (E (b)->vr_deathdoll)->health <= 0.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (E (b)->vr_deathdoll)->vr_deathdoll_body == b);
	}
	return QF (t0) && QF (t1);
}

// vr_deathdoll.qc:75
void VR_DeathDoll_Anim (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDoll_Anim);
	// self.frame = self.vr_deathdoll_next;
	self.set (&qfields::frame, self->vr_deathdoll_next);
	// if(self.vr_deathdoll_next >= self.vr_deathdoll_last)
	if (self->vr_deathdoll_next >= self->vr_deathdoll_last)
	{
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// return;
		return;
	}
	// self.vr_deathdoll_next = self.vr_deathdoll_next + 1;
	self.set (&qfields::vr_deathdoll_next, self->vr_deathdoll_next + 1.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_deathdoll.qc:88
float VR_DeathDoll_Make (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDoll_Make);
	float t1 = F (80717); // (read before written on a path: the VM's slot)
	float first, last, i, t0;
	int b;
	glm::vec3 v0, v1;
	// if(cvar_hget(cvarh_vr_death_view) < 1 || p.health < -40)
	if (bi::clientpref (p, G->cvarh_vr_death_view) < 1.0f || E (p)->health < -40.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "player_body";
	Ent (b).set (&qfields::classname, qstr::player_body);
	// setmodel(b, "progs/player.mdl");
	bi::setmodel (Ent (b), qstr::progs_player_mdl);
	// setsize(b, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (Ent (b), qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// setorigin(b, p.origin);
	bi::setorigin (Ent (b), E (p)->origin);
	// b.angles = '0 0 0';
	Ent (b).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// b.angles_y = p.angles_y;
	QSETF (b, fld::angles_y, 179013, E (p)->angles.y);
	// b.frame = p.frame;
	Ent (b).set (&qfields::frame, E (p)->frame);
	// if(p.modelindex != b.modelindex || b.frame > 142)
	t1 = E (b)->modelindex;
	t0 = E (p)->modelindex != t1;
	if (!QI (t0))
	{
		t1 = E (b)->frame > 142.0f;
	}
	if (t0 || t1)
	{
		// b.frame = 12; // (the eyes', the hammer's: standing)
		Ent (b).set (&qfields::frame, 12.0f);
	}
	// b.skin = p.skin;
	Ent (b).set (&qfields::skin, E (p)->skin);
	// b.colormap = p.colormap;
	Ent (b).set (&qfields::colormap, E (p)->colormap);
	// b.movetype = MOVETYPE_TOSS;
	Ent (b).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	// b.flags = FL_MONSTER; // (a dead monster's body to the engine: its ragdoll, its corpse)
	Ent (b).set (&qfields::flags, qk::FL_MONSTER);
	// b.health = -1;
	Ent (b).set (&qfields::health, -1.0f);
	// b.velocity = p.velocity;
	Ent (b).set (&qfields::velocity, E (p)->velocity);
	// if(p.vr_deathdoll_pushtime == time)
	if (E (p)->vr_deathdoll_pushtime == G->time)
	{
		// b.velocity = b.velocity + p.vr_deathdoll_push * (cvar_hget(cvarh_vr_death_ragdoll_push) - 1);
		v0 = E (b)->velocity;
		v1 = E (p)->vr_deathdoll_push;
		t0 = qbi::cvar_hget (G->cvarh_vr_death_ragdoll_push) - 1.0f;
		v0 = v0 + (v1 * t0);
		Ent (b).set (&qfields::velocity, v0);
	}
	// if(vlen(b.velocity) > VR_DEATHDOLL_MAXSPEED)
	if (qbi::vlen (E (b)->velocity) > qk::VR_DEATHDOLL_MAXSPEED)
	{
		// b.velocity = normalize(b.velocity) * VR_DEATHDOLL_MAXSPEED;
		Ent (b).set (&qfields::velocity, qbi::normalize (E (b)->velocity) * qk::VR_DEATHDOLL_MAXSPEED);
	}
	// b.vr_deathdoll = p;
	Ent (b).set (&qfields::vr_deathdoll, p);
	// b.vr_corpse_since = time;
	Ent (b).set (&qfields::vr_corpse_since, G->time);
	// b.vr_pp_type = p.vr_pp_type;
	Ent (b).set (&qfields::vr_pp_type, E (p)->vr_pp_type);
	// b.vr_pp_mask = p.vr_pp_mask;
	Ent (b).set (&qfields::vr_pp_mask, E (p)->vr_pp_mask);
	// float first = 41;
	first = 41.0f;
	// float last = 49;
	last = 49.0f;
	// if(p.weapon != WID_AXE)
	if (E (p)->weapon != 2.0f)
	{
		// float i = floor(random() * 5);
		i = qbi::floor (qbi::random () * 5.0f);
		// if(i < 1)      { first = 50; last = 60; }
		if (i < 1.0f)
		{
			first = 50.0f;
			last = 60.0f;
			// else if(i < 2) { first = 61; last = 69; }
		}
		else if (i < 2.0f)
		{
			first = 61.0f;
			last = 69.0f;
			// else if(i < 3) { first = 70; last = 84; }
		}
		else if (i < 3.0f)
		{
			first = 70.0f;
			last = 84.0f;
			// else if(i < 4) { first = 85; last = 93; }
		}
		else if (i < 4.0f)
		{
			first = 85.0f;
			last = 93.0f;
			// else           { first = 94; last = 102; }
		}
		else
		{
			first = 94.0f;
			last = 102.0f;
			// b.vr_deathdoll_next = first;
		}
	}
	Ent (b).set (&qfields::vr_deathdoll_next, first);
	// b.vr_deathdoll_last = last;
	Ent (b).set (&qfields::vr_deathdoll_last, last);
	// b.think = VR_DeathDoll_Anim;
	Ent (b).set (&qfields::think, G->VR_DeathDoll_Anim);
	// b.nextthink = time + 0.1;
	Ent (b).set (&qfields::nextthink, G->time + 0.100000001f);
	// if(VR_DeathDoll_Avatar(b, p))
	t0 = qc::VR_DeathDoll_Avatar (Ent (b), p) != 0.0f;
	if (QI (t0))
	{
		// b.think = SUB_Null; // (one frame, no death animation: a client drawing no ragdoll draws it standing)
		Ent (b).set (&qfields::think, G->SUB_Null);
		// b.nextthink = 0;
		Ent (b).set (&qfields::nextthink, 0.0f);
	}
	// VR_Corpse_Arm(b); // (a corpse lying still: the engine's ragdoll at once, gibbed by enough damage)
	qc::VR_Corpse_Arm (Ent (b));
	// b.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (b).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// setorigin(b, b.origin);
	bi::setorigin (Ent (b), E (b)->origin);
	// p.vr_deathdoll_body = b;
	p.set (&qfields::vr_deathdoll_body, Ent (b));
	// dprint(sprintf("deathdoll: %s's body made, moving %v\n", p.netname, b.velocity));
	bi::dprint (bi::sprintf (qstr::deathdoll_s_s_body_made_moving, E (p)->netname.bits (), E (b)->velocity));
	// return TRUE;
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DeathDoll_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeathDoll_Precache ();
	QCPP_DONEG ();
}
void VR_DeathDoll_Avatar ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DeathDoll_Avatar (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_DeathDoll_Has ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DeathDoll_Has (Ent (I (OFS_PARM0)));
}
void VR_DeathDoll_InUse ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DeathDoll_InUse (Ent (I (OFS_PARM0)));
}
void VR_DeathDoll_Anim ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeathDoll_Anim (game::self ());
	QCPP_DONEG ();
}
void VR_DeathDoll_Make ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DeathDoll_Make (Ent (I (OFS_PARM0)));
}
} // namespace qct
