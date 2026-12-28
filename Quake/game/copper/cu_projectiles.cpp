// cu_projectiles.cpp -- the game code of QuakeC's copper/cu_projectiles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "gview/copper/cu_projectiles.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_traceline2 = 22046;
constexpr int cu_projectile_passthru_think = 22047;
constexpr int cu_projectile_toss_think = 22048;
constexpr int cu_projectile_valid_passthru = 22049;
constexpr int cu_projectile_passthru = 22050;
constexpr int cu_CheckProjectilePassthru = 22051;
constexpr int cu_projectile_touch_null = 22052;
constexpr int cu_invis_miss_check = 22053;
constexpr int cu_launch_projectile = 22054;
constexpr int cu_toss_projectile = 22055;
constexpr int cu_launch_nail = 22056;
constexpr int cu_launch_laser = 22057;
constexpr int cu_launch_rocket = 22058;
constexpr int cu_launch_lavamissile = 22059;
constexpr int cu_launch_grenade = 22060;
constexpr int cu_GrenadeHandlePhysics = 22061;
constexpr int cu_GrenadeForceBounceThink = 22062;
constexpr int cu_GrenadeForceBounce = 22063;
constexpr int cu_SUB_Null = 21828;
constexpr int cu_SUB_Remove = 21829;
constexpr int cu_T_MissileTouch = 22104;
constexpr int cu_spike_touch = 22117;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm allsolid {75787}; // "  allsolid: "
constexpr game::StrImm end {75783}; // "  end: "
constexpr game::StrImm entity {75782}; // "  entity: "
constexpr game::StrImm fraction {75784}; // "  fraction: "
constexpr game::StrImm func_void {75708}; // "func_void"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm hit {75777}; // "    hit "
constexpr game::StrImm inopen {75788}; // "  inopen: "
constexpr game::StrImm laser {55220}; // "laser"
constexpr game::StrImm lavaball {56733}; // "lavaball"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {75785}; // "%\n"
constexpr game::StrImm nl_3 {75789}; // "----------\n"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm startsolid {75786}; // "  startsolid: "
constexpr game::StrImm to {75775}; // " to "
constexpr game::StrImm trace {75776}; // "  trace "
constexpr game::StrImm trace_complete_after {75780}; // "trace complete after "
constexpr game::StrImm trace_started_solid_nl {75779}; // "  trace started solid!\n"
constexpr game::StrImm traces_nl {75781}; // " traces \n"
constexpr game::StrImm tracing_from {75774}; // "tracing from "
constexpr game::StrImm trying_again_nl {75778}; // ", trying again\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_projectiles.qc:24
void cu_traceline2 (glm::vec3 cu_start, glm::vec3 cu_end, Ent cu_ignore, float cu_traceflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_traceline2);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_traces, cu_nomonsters, cu_t_allsolid, cu_t_startsolid, cu_t_inopen, cu_t_inwater, cu_lastfrac, t0;
	int cu_ig, cu_lastent;
	glm::vec3 cu_src, cu_lastend;
	cu_ig = cu_ignore.ofs ();
	cu_src = cu_start;
	cu_lastend = cu_start;
	cu_traces = 0.0f;
	cu_nomonsters = 0.0f;
	if ((float)((int)cu_traceflags & (int)qk::cu_TRACE_NOMONSTERS) != 0.0f)
	{
		cu_nomonsters = 1.0f;
	}
	cu_t_allsolid = 2.0f;
	cu_t_startsolid = -1.0f;
	cu_t_inopen = -1.0f;
	cu_t_inwater = -1.0f;
	if (G->cu_trace_debug != 0.0f)
	{
		bi::dprint (qstr::tracing_from);
		qc::cu_dprint_vector (cu_src);
		bi::dprint (qstr::to);
		qc::cu_dprint_vector (cu_end);
		bi::dprint (qstr::nl);
	}
	do
	{
		frame.loop ();
		if (G->cu_trace_debug != 0.0f)
		{
			bi::dprint (qstr::trace);
			qc::cu_dprint_vector (cu_src);
			bi::dprint (qstr::to);
			qc::cu_dprint_vector (cu_end);
			bi::dprint (qstr::nl);
		}
		bi::traceline (cu_src, cu_end, cu_nomonsters, Ent (cu_ig));
		if (cu_traces == 0.0f)
		{
			t0 = (float)((int)cu_traceflags & (int)qk::cu_TRACE_WATER) == 0.0f;
			if (QI (t0))
			{
				t1 = (G->trace_fraction == 1.0f) || (G->trace_ent == G->world);
			}
			if (t0 && t1)
			{
				return;
			}
		}
		if (cu_t_startsolid == -1.0f)
		{
			cu_t_startsolid = G->trace_startsolid;
		}
		if (!QI (G->trace_startsolid))
		{
			cu_t_allsolid = qc::cu_min (cu_t_allsolid, G->trace_allsolid);
			cu_t_inopen = qc::cu_max (cu_t_inopen, G->trace_inopen);
			cu_t_inwater = qc::cu_max (cu_t_inwater, G->trace_inwater);
			// don't let guys in death frames who aren't nonsolid yet act like solid walls to bullets
			// always ignore the original ignore ent on future loops
			t1 = G->trace_ent == cu_ignore;
			t0 = (E (G->trace_ent)->deadflag == qk::DEAD_DYING) || t1;
			if (!QI (t0))
			{
				// don't shoot noclipping players
				t1 = E (G->trace_ent)->movetype == qk::MOVETYPE_NOCLIP;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				F (OFS_RETURN) = qc::cu_invis_miss_check (G->trace_ent, cu_start, cu_end - cu_start);
			}
			// flag to make things game-functionally nonsolid (monsterclip/etc)
			t1 = E (G->trace_ent)->cu_notrace;
			if ((t0 || F (OFS_RETURN)) || t1)
			{
				cu_lastend = G->trace_endpos;
				QSETV (OFS_RETURN, qbi::normalize (cu_end - cu_start));
				cu_src = G->trace_endpos + QV (OFS_RETURN);
				cu_ig = G->trace_ent.ofs ();
				if (G->cu_trace_debug != 0.0f)
				{
					qc::cu_dprint3 (qstr::hit, game::Str (QI (E (G->trace_ent)->classname.bits ())), qstr::trying_again_nl);
				}
			}
			else
			{
				cu_ig = G->world.ofs ();
			}
		}
		else
		{
			if (G->cu_trace_debug != 0.0f)
			{
				bi::dprint (qstr::trace_started_solid_nl);
			}
			G->trace_endpos = cu_lastend;
			cu_ig = G->world.ofs ();
		}
		cu_traces = cu_traces + 1.0f;
		// true if we hit a wall or hit nothing
	} while (cu_ig != G->world.ofs ());
	if (G->cu_trace_debug != 0.0f)
	{
		qc::cu_dprint3 (qstr::trace_complete_after, game::Str (QI (bi::ftos (cu_traces).bits ())), qstr::traces_nl);
	}
	t0 = qbi::vlen (cu_start - G->trace_endpos);
	cu_lastfrac = t0 / qbi::vlen (cu_start - cu_end);
	cu_lastent = G->trace_ent.ofs ();
	// if ((cu_traceflags & (cu_TRACE_NOMONSTERS|cu_TRACE_WATER)) == cu_TRACE_WATER)
	if ((float)((int)cu_traceflags & (int)3.0f) == qk::cu_TRACE_WATER)
	{
		qc::cu_traceline2 (cu_start, G->trace_endpos, cu_ignore, qk::cu_TRACE_NOMONSTERS);
	}
	else
	{
		G->trace_startsolid = cu_t_startsolid;
		G->trace_allsolid = cu_t_allsolid;
		G->trace_inopen = cu_t_inopen;
		G->trace_inwater = cu_t_inwater;
	}
	G->trace_fraction = cu_lastfrac;
	G->trace_ent = Ent (cu_lastent);
	if (G->cu_trace_debug != 0.0f)
	{
		if (G->trace_ent)
		{
			qc::cu_dprint3 (qstr::entity, game::Str (QI (E (G->trace_ent)->classname.bits ())), qstr::nl);
		}
		qc::cu_dprint3 (qstr::end, game::Str (QI (bi::vtos (G->trace_endpos).bits ())), qstr::nl);
		qc::cu_dprint3 (qstr::fraction, game::Str (QI (bi::ftos (G->trace_fraction * 100.0f).bits ())), qstr::nl_2);
		qc::cu_dprint3 (qstr::startsolid, game::Str (QI (bi::ftos (G->trace_startsolid).bits ())), qstr::nl);
		qc::cu_dprint3 (qstr::allsolid, game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), qstr::nl);
		qc::cu_dprint3 (qstr::inopen, game::Str (QI (bi::ftos (G->trace_inopen).bits ())), qstr::nl);
		bi::dprint (qstr::nl_3);
	}
}

// copper/cu_projectiles.qc:186
void cu_projectile_passthru_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_passthru_think);
	self.set (&qfields::flags, qc::cu_not (self->flags, qk::FL_ONGROUND));
	self.set (&qfields::velocity, self->cu_oldvelocity);
	self.set (&qfields::think, self->cu_think1);
	self.set (&qfields::nextthink, self->cu_pain_finished);
	glm::vec3 v0 = self->origin;
	glm::vec3 v1 = qbi::normalize (self->velocity) * 0.100000001f;
	bi::setorigin (self, v0 + v1);
}

// copper/cu_projectiles.qc:210
void cu_projectile_toss_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_toss_think);
	if (G->time > E (G->self)->cu_lifetime_finished)
	{
		QCALLD (E (G->self)->cu_th_die);
		return;
	}
	// stopped on the ground
	if (qveq (E (G->self)->velocity, qk::VEC_ORIGIN))
	{
		game::self ().set (&qfields::think, E (G->self)->cu_th_die);
		game::self ().set (&qfields::nextthink, E (G->self)->cu_lifetime_finished);
		game::self ().set (&qfields::cu_th_die, game::Fn (fnum::cu_SUB_Null));
		game::self ().set (&qfields::cu_lifetime_finished, 0.0f);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		return;
	}
	float t90 = qc::cu_not (E (G->self)->flags, qk::FL_ONGROUND);
	game::self ().set (&qfields::flags, t90);
	game::self ().set (&qfields::cu_oldvelocity, E (G->self)->velocity);
	// 10hz is probably enough, but 20hz is surely twice as good
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// copper/cu_projectiles.qc:240
float cu_projectile_valid_passthru (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_valid_passthru);
	if (QCPP_SEQ (self->cu_type, qstr::gib))
	{
		if ((E (G->other)->movetype == qk::MOVETYPE_PUSH) || (E (G->other)->solid == qk::SOLID_BSP))
		{
			return E (G->other)->cu_notrace;
		}
		return 1.0f;
	}
	// if (other.deadflag == cu_DEAD_DYING || // corpses not yet on the ground
	// specially marked (monsterclip)
	float t1 = E (G->other)->cu_notrace;
	// ignore noclipping players
	// still track the original owner - there are cases when monsters
	if ((E (G->other)->deadflag == qk::DEAD_DYING) || t1 ||
	    qc::cu_invis_miss_check (G->other, self->origin, self->velocity) ||
	    (E (G->other)->movetype == qk::MOVETYPE_NOCLIP) || (G->other == self->cu_trueowner))
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_projectiles.qc:273
void cu_projectile_passthru (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_passthru);
	self.set (&qfields::owner, G->other);
	self.set (&qfields::cu_think1, self->think);
	self.set (&qfields::cu_pain_finished, self->nextthink);
	self.set (&qfields::think, game::Fn (fnum::cu_projectile_passthru_think));
	self.set (&qfields::nextthink, G->time);
}

// copper/cu_projectiles.qc:292
float cu_CheckProjectilePassthru (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckProjectilePassthru);
	// always collide with world
	if (!G->other)
	{
		return 0.0f;
	}
	// this actually shouldn't have been called, but: don't touch owner
	if (G->other == self->owner)
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::func_void))
	{
		qc::cu_SUB_RemoveSoon (self);
		return 1.0f;
	}
	if (qc::cu_projectile_valid_passthru (self) != 0.0f)
	{
		qc::cu_projectile_passthru (self);
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_projectiles.qc:313
void cu_projectile_touch_null (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_touch_null);
	qc::cu_CheckProjectilePassthru (self);
}

// copper/cu_projectiles.qc:326
float cu_invis_miss_check (Ent cu_tgt, glm::vec3 cu_start, glm::vec3 cu_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_invis_miss_check);
	if (!QI (qc::cu_has_invis (cu_tgt)))
	{
		return 0.0f;
	}
	glm::vec3 cu_p = qc::cu_CrossProduct (glm::vec3 (0.0f, 0.0f, 1.0f), qbi::normalize (cu_dir));
	float cu_d = qdot (cu_start - E (cu_tgt)->origin, cu_p);
	return float (qbi::fabs (cu_d) >= 10.0f);
}

// copper/cu_projectiles.qc:361
Ent cu_launch_projectile (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel, game::Str cu_cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_projectile);
	int cu_prj = bi::spawn ().ofs ();
	Ent (cu_prj).set (&qfields::cu_trueowner, self);
	Ent (cu_prj).set (&qfields::owner, self);
	Ent (cu_prj).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (cu_prj).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (cu_prj).set (&qfields::angles, bi::vectoangles (cu_vel));
	Ent (cu_prj).set (&qfields::cu_type, qstr::spike);
	Ent (cu_prj).set (&qfields::touch, game::Fn (fnum::cu_projectile_touch_null));
	Ent (cu_prj).set (&qfields::cu_th_die, game::Fn (fnum::cu_SUB_Remove));
	Ent (cu_prj).set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
	Ent (cu_prj).set (&qfields::nextthink, G->time + 6.0f);
	bi::setsize (Ent (cu_prj), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (Ent (cu_prj), cu_org);
	Ent (cu_prj).set (&qfields::cu_oldvelocity, cu_vel);
	Ent (cu_prj).set (&qfields::velocity, cu_vel);
	Ent (cu_prj).set (&qfields::classname, cu_cname);
	return Ent (cu_prj);
}

// copper/cu_projectiles.qc:396
Ent cu_toss_projectile (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel, game::Str cu_cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_toss_projectile);
	int cu_g = qc::cu_launch_projectile (self, cu_org, cu_vel, cu_cname).ofs ();
	Ent (cu_g).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (cu_g).set (&qfields::cu_type, qstr::grenade);
	Ent (cu_g).set (&qfields::think, game::Fn (fnum::cu_projectile_toss_think));
	Ent (cu_g).set (&qfields::nextthink, G->time);
	Ent (cu_g).set (&qfields::touch, game::Fn (fnum::cu_projectile_touch_null));
	Ent (cu_g).set (&qfields::cu_th_die, game::Fn (fnum::cu_SUB_Remove));
	Ent (cu_g).set (&qfields::cu_lifetime_finished, G->time + 6.0f);
	return Ent (cu_g);
}

// copper/cu_projectiles.qc:424
Ent cu_launch_nail (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_nail);
	int cu_spike = qc::cu_launch_projectile (self, cu_org, cu_vel, qstr::spike).ofs ();
	Ent (cu_spike).set (&qfields::touch, game::Fn (fnum::cu_spike_touch));
	qc::cu_SUB_ChangeModel (Ent (cu_spike), qstr::progs_spike_mdl);
	Ent (cu_spike).set (&qfields::dmg, 9.0f);
	return Ent (cu_spike);
}

// copper/cu_projectiles.qc:443
Ent cu_launch_laser (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_laser);
	int cu_spike = qc::cu_launch_projectile (self, cu_org, cu_vel, qstr::laser).ofs ();
	Ent (cu_spike).set (&qfields::touch, game::Fn (fnum::cu_spike_touch));
	Ent (cu_spike).set (&qfields::effects, qk::EF_DIMLIGHT);
	// enforcer lasers aren't FLYMISSILE in id106
	Ent (cu_spike).set (&qfields::movetype, qk::MOVETYPE_FLY);
	qc::cu_SUB_ChangeModel (Ent (cu_spike), qstr::progs_laser_mdl);
	Ent (cu_spike).set (&qfields::dmg, 12.0f);
	return Ent (cu_spike);
}

// copper/cu_projectiles.qc:466
Ent cu_launch_rocket (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_rocket);
	// FLYMISSILE
	int cu_missile = qc::cu_launch_projectile (self, cu_org, cu_vel, qstr::rocket).ofs ();
	Ent (cu_missile).set (&qfields::dmg, 100.0f);
	Ent (cu_missile).set (&qfields::touch, game::Fn (fnum::cu_T_MissileTouch));
	Ent (cu_missile).set (&qfields::cu_type, qstr::missile);
	qc::cu_SUB_ChangeModel (Ent (cu_missile), qstr::progs_missile_mdl);
	return Ent (cu_missile);
}

// copper/cu_projectiles.qc:486
Ent cu_launch_lavamissile (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_lavamissile);
	// FLYMISSILE
	int cu_missile = qc::cu_launch_rocket (game::self (), cu_org, cu_vel).ofs ();
	Ent (cu_missile).set (&qfields::classname, qstr::lavaball);
	Ent (cu_missile).set (&qfields::avelocity, glm::vec3 (200.0f, 200.0f, 200.0f));
	qc::cu_SUB_ChangeModel (Ent (cu_missile), qstr::progs_lavaball_mdl);
	return Ent (cu_missile);
}

// copper/cu_projectiles.qc:504
Ent cu_launch_grenade (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_grenade);
	int cu_grenade = qc::cu_toss_projectile (game::self (), cu_org, cu_vel, qstr::grenade).ofs ();
	Ent (cu_grenade).set (&qfields::cu_lifetime_finished, G->time + 2.5f);
	Ent (cu_grenade).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	qc::cu_SUB_ChangeModel (Ent (cu_grenade), qstr::progs_grenade_mdl);
	return Ent (cu_grenade);
}

// copper/cu_projectiles.qc:523
void cu_GrenadeHandlePhysics (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeHandlePhysics);
	if (self->count == G->cu_framecount)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	if (self->velocity.z > 0.0f)
	{
		return;
	}
	if (qveq (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	bi::traceline (self->origin, self->origin + self->velocity, 1.0f, self);
	if ((G->trace_ent != G->other) || (G->trace_plane_normal.z <= 0.0f))
	{
		return;
	}
	glm::vec3 cu_horiz_vel = self->velocity;
	cu_horiz_vel.z = 0.0f;
	glm::vec3 cu_horiz_normal = G->trace_plane_normal;
	cu_horiz_normal.z = 0.0f;
	float cu_dot = qdot (cu_horiz_vel, cu_horiz_normal);
	if (cu_dot > 0.0f)
	{
		qc::cu_GrenadeForceBounce (self, G->trace_plane_normal);
		return;
	}
	if (G->trace_plane_normal.z < (2.0f * qbi::vlen (cu_horiz_normal)))
	{
		qc::cu_GrenadeForceBounce (self, G->trace_plane_normal);
	}
}

// copper/cu_projectiles.qc:568
void cu_GrenadeForceBounceThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeForceBounceThink);
	if (G->time >= E (G->self)->pausetime)
	{
		QCALLD (E (G->self)->cu_think1);
		return;
	}
	game::self ().set (&qfields::think, E (G->self)->cu_think1);
	game::self ().set (&qfields::nextthink, E (G->self)->pausetime);
	game::self ().set (&qfields::velocity, E (G->self)->pos1);
	game::self ().set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// self.flags = self.flags & (-1 - cu_FL_ONGROUND);
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags & (int)-513.0f));
	game::self ().set (&qfields::count, G->cu_framecount);
}

// copper/cu_projectiles.qc:582
void cu_GrenadeForceBounce (Ent self, glm::vec3 cu_normal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeForceBounce);
	// self.velocity = cu_reflect(-self.velocity, cu_normal, 2-cu_GRENADE_BACKOFF);
	self.set (&qfields::velocity, qc::cu_reflect (glm::vec3 (0.0f, 0.0f, 0.0f) - self->velocity, cu_normal, 0.5f));
	self.set (&qfields::pos1, self->velocity);
	self.set (&qfields::cu_think1, self->think);
	self.set (&qfields::pausetime, self->nextthink);
	self.set (&qfields::think, game::Fn (fnum::cu_GrenadeForceBounceThink));
	self.set (&qfields::nextthink, G->time);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
