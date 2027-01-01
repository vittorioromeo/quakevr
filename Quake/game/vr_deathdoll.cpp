// vr_deathdoll.cpp -- the game code of QuakeC's vr_deathdoll.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_deathdoll.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_deathdoll.qc:23
void VR_DeathDoll_Precache ()
{
	QCPP_FN (VR_DeathDoll_Precache);
	float t0 = bi::fileexists (QS ("progs/vrdoll_lean.mdl"));
	if (t0 != 0.0f)
	{
		bi::fileexists (QS ("progs/vrdoll.mdl"));
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (QS ("progs/vrdoll_brawny.mdl"));
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (QS ("progs/vrdoll_fem.mdl"));
	}
	if (t0 && F (OFS_RETURN))
	{
		bi::precache_model (QS ("progs/vrdoll_lean.mdl"));
		bi::precache_model (QS ("progs/vrdoll.mdl"));
		bi::precache_model (QS ("progs/vrdoll_brawny.mdl"));
		bi::precache_model (QS ("progs/vrdoll_fem.mdl"));
		G->vr_deathdoll_models = 1.0f;
	}
}

// vr_deathdoll.qc:37
float VR_DeathDoll_Avatar (Ent b, Ent p)
{
	QCPP_FN (VR_DeathDoll_Avatar);
	if (!QI (G->vr_deathdoll_models))
	{
		return 0.0f;
	}
	glm::vec3 ab = bi::avatarbody (p);
	if ((ab.x < 0.0f) || (ab.y <= 0.0f))
	{
		return 0.0f;
	}
	if (ab.x < 1.0f)
	{
		bi::setmodel (b, QS ("progs/vrdoll_lean.mdl"));
	}
	else if (ab.x < 2.0f)
	{
		bi::setmodel (b, QS ("progs/vrdoll.mdl"));
	}
	else if (ab.x < 3.0f)
	{
		bi::setmodel (b, QS ("progs/vrdoll_brawny.mdl"));
	}
	else
	{
		bi::setmodel (b, QS ("progs/vrdoll_fem.mdl"));
	}
	bi::setsize (b, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// (an offset from 1: the engine's ragdoll and drawing scale)
	glm::vec3 v0 = glm::vec3 (1.0f, 1.0f, 1.0f) * (ab.y - 1.0f);
	b.set (&qfields::model_scale, v0);
	b.set (&qfields::frame, 0.0f);
	if (ab.y > 1.0f)
	{
		// (the feet, at -24 * size, on the floor)
		bi::setorigin (b, E (b)->origin + (glm::vec3 (0.0f, 0.0f, 24.0f) * (ab.y - 1.0f)));
	}
	return 1.0f;
}

// vr_deathdoll.qc:63
float VR_DeathDoll_Has (Ent p)
{
	QCPP_FN (VR_DeathDoll_Has);
	return (E (p)->vr_deathdoll_body != G->world) && (E (E (p)->vr_deathdoll_body)->vr_deathdoll == p);
}

// vr_deathdoll.qc:69
float VR_DeathDoll_InUse (Ent b)
{
	QCPP_FN (VR_DeathDoll_InUse);
	return (E (b)->vr_deathdoll != G->world) && (E (E (b)->vr_deathdoll)->health <= 0.0f) &&
	       (E (E (b)->vr_deathdoll)->vr_deathdoll_body == b);
}

// vr_deathdoll.qc:75
void VR_DeathDoll_Anim (Ent self)
{
	QCPP_FN (VR_DeathDoll_Anim);
	self.set (&qfields::frame, self->vr_deathdoll_next);
	if (self->vr_deathdoll_next >= self->vr_deathdoll_last)
	{
		self.set (&qfields::think, game::Fn (fnum::SUB_Null));
		return;
	}
	self.set (&qfields::vr_deathdoll_next, self->vr_deathdoll_next + 1.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_deathdoll.qc:88
float VR_DeathDoll_Make (Ent p)
{
	QCPP_FN (VR_DeathDoll_Make);
	const bool down = p->vr_downed_at != 0.0f;
	if (!down && (bi::clientpref (p, qvr::vr_death_view) < 1.0f || E (p)->health < -40.0f))
	{
		return 0.0f;
	}
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, QS ("player_body"));
	bi::setmodel (Ent (b), QS ("progs/player.mdl"));
	bi::setsize (Ent (b), qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	bi::setorigin (Ent (b), E (p)->origin);
	Ent (b).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (b, fld::angles_y, 179013, E (p)->angles.y);
	Ent (b).set (&qfields::frame, E (p)->frame);
	if ((E (p)->modelindex != E (b)->modelindex) || (E (b)->frame > 142.0f))
	{
		// (the eyes', the hammer's: standing)
		Ent (b).set (&qfields::frame, 12.0f);
	}
	Ent (b).set (&qfields::skin, E (p)->skin);
	Ent (b).set (&qfields::colormap, E (p)->colormap);
	Ent (b).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	// (a dead monster's body to the engine: its ragdoll, its corpse)
	Ent (b).set (&qfields::flags, qk::FL_MONSTER);
	Ent (b).set (&qfields::health, -1.0f);
	Ent (b).set (&qfields::velocity, E (p)->velocity);
	if (E (p)->vr_deathdoll_pushtime == G->time)
	{
		Ent (b).set (&qfields::velocity,
		             E (b)->velocity + (E (p)->vr_deathdoll_push * (qvr::vr_death_ragdoll_push.value - 1.0f)));
	}
	if (qbi::vlen (E (b)->velocity) > qk::VR_DEATHDOLL_MAXSPEED)
	{
		Ent (b).set (&qfields::velocity, qbi::normalize (E (b)->velocity) * qk::VR_DEATHDOLL_MAXSPEED);
	}
	Ent (b).set (&qfields::vr_deathdoll, p);
	Ent (b).set (&qfields::vr_corpse_since, G->time);
	Ent (b).set (&qfields::vr_pp_type, E (p)->vr_pp_type);
	Ent (b).set (&qfields::vr_pp_mask, E (p)->vr_pp_mask);
	float first = 41.0f;
	float last = 49.0f;
	if (!down && E (p)->weapon != WID_AXE)
	{
		float i = qbi::floor (qbi::random () * 5.0f);
		if (i < 1.0f)
		{
			first = 50.0f;
			last = 60.0f;
		}
		else if (i < 2.0f)
		{
			first = 61.0f;
			last = 69.0f;
		}
		else if (i < 3.0f)
		{
			first = 70.0f;
			last = 84.0f;
		}
		else if (i < 4.0f)
		{
			first = 85.0f;
			last = 93.0f;
		}
		else
		{
			first = 94.0f;
			last = 102.0f;
		}
	}
	Ent (b).set (&qfields::vr_deathdoll_next, first);
	Ent (b).set (&qfields::vr_deathdoll_last, last);
	Ent (b).set (&qfields::think, game::Fn (fnum::VR_DeathDoll_Anim));
	Ent (b).set (&qfields::nextthink, G->time + 0.100000001f);
	if (qc::VR_DeathDoll_Avatar (Ent (b), p) != 0.0f)
	{
		// (one frame, no death animation: a client drawing no ragdoll draws it standing)
		Ent (b).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (b).set (&qfields::nextthink, 0.0f);
	}
	if (down)
	{
		// A temporary physical body, never a damageable corpse or a source of gibs.
		Ent (b).set (&qfields::vr_downed_at, p->vr_downed_at);
		Ent (b).set (&qfields::takedamage, qk::DAMAGE_NO);
		Ent (b).set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		qc::VR_Corpse_Arm (Ent (b));
		Ent (b).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	}
	bi::setorigin (Ent (b), E (b)->origin);
	p.set (&qfields::vr_deathdoll_body, Ent (b));
	bi::dprint (bi::sprintf (QS ("deathdoll: %s's body made, moving %v\n"), E (p)->netname.bits (), E (b)->velocity));
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
