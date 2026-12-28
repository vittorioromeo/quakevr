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
	// entity cu_ig = cu_ignore;
	cu_ig = cu_ignore.ofs ();
	// vector cu_src = cu_start;
	cu_src = cu_start;
	// vector cu_lastend = cu_start;
	cu_lastend = cu_start;
	// float cu_traces = 0;
	cu_traces = 0.0f;
	// float cu_nomonsters = 0;
	cu_nomonsters = 0.0f;
	// if (cu_traceflags & cu_TRACE_NOMONSTERS) cu_nomonsters = cu_TRUE;
	if ((float)((int)cu_traceflags & (int)qk::cu_TRACE_NOMONSTERS) != 0.0f)
	{
		cu_nomonsters = 1.0f;
	}
	// float cu_t_allsolid = 2;
	cu_t_allsolid = 2.0f;
	// float cu_t_startsolid = -1;
	cu_t_startsolid = -1.0f;
	// float cu_t_inopen = -1;
	cu_t_inopen = -1.0f;
	// float cu_t_inwater = -1;
	cu_t_inwater = -1.0f;
	// if (cu_trace_debug)
	if (G->cu_trace_debug != 0.0f)
	{
		// dprint("tracing from ");
		bi::dprint (qstr::tracing_from);
		// cu_dprint_vector(cu_src);
		qc::cu_dprint_vector (cu_src);
		// dprint( " to ");
		bi::dprint (qstr::to);
		// cu_dprint_vector(cu_end);
		qc::cu_dprint_vector (cu_end);
		// dprint("\n");
		bi::dprint (qstr::nl);
	}
	// if (cu_trace_debug)
	do
	{
		frame.loop ();
		if (G->cu_trace_debug != 0.0f)
		{
			// dprint("  trace ");
			bi::dprint (qstr::trace);
			// cu_dprint_vector(cu_src);
			qc::cu_dprint_vector (cu_src);
			// dprint( " to ");
			bi::dprint (qstr::to);
			// cu_dprint_vector(cu_end);
			qc::cu_dprint_vector (cu_end);
			// dprint("\n");
			bi::dprint (qstr::nl);
		}
		// traceline (cu_src, cu_end, cu_nomonsters, cu_ig);
		bi::traceline (cu_src, cu_end, cu_nomonsters, Ent (cu_ig));
		// if (cu_traces == 0)
		if (cu_traces == 0.0f)
		{
			// if ((cu_traceflags & cu_TRACE_WATER) == 0 && (trace_fraction == 1.0 || trace_ent == world))
			t0 = (float)((int)cu_traceflags & (int)qk::cu_TRACE_WATER) == 0.0f;
			if (QI (t0))
			{
				t1 = (G->trace_fraction == 1.0f) || (G->trace_ent == G->world);
			}
			if (t0 && t1)
			{
				// return;
				return;
			}
			// if (cu_t_startsolid == -1) cu_t_startsolid = trace_startsolid;
		}
		if (cu_t_startsolid == -1.0f)
		{
			cu_t_startsolid = G->trace_startsolid;
		}
		// if (!trace_startsolid)
		if (!QI (G->trace_startsolid))
		{
			// cu_t_allsolid = cu_min(cu_t_allsolid, trace_allsolid);
			cu_t_allsolid = qc::cu_min (cu_t_allsolid, G->trace_allsolid);
			// cu_t_inopen = cu_max(cu_t_inopen, trace_inopen);
			cu_t_inopen = qc::cu_max (cu_t_inopen, G->trace_inopen);
			// cu_t_inwater = cu_max(cu_t_inwater, trace_inwater);
			cu_t_inwater = qc::cu_max (cu_t_inwater, G->trace_inwater);
			// if ( trace_ent.deadflag == cu_DEAD_DYING ||  // don't let guys in death frames who aren't nonsolid yet act like solid walls to bullets
			// trace_ent == cu_ignore ||      // always ignore the original ignore ent on future loops
			t1 = G->trace_ent == cu_ignore;
			t0 = (E (G->trace_ent)->deadflag == qk::DEAD_DYING) || t1;
			if (!QI (t0))
			{
				// trace_ent.movetype == cu_MOVETYPE_NOCLIP || // don't shoot noclipping players
				t1 = E (G->trace_ent)->movetype == qk::MOVETYPE_NOCLIP;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				// cu_invis_miss_check(trace_ent, cu_start, cu_end - cu_start) ||
				F (OFS_RETURN) = qc::cu_invis_miss_check (G->trace_ent, cu_start, cu_end - cu_start);
			}
			// trace_ent.cu_notrace)      // flag to make things game-functionally nonsolid (monsterclip/etc)
			t1 = E (G->trace_ent)->cu_notrace;
			if ((t0 || F (OFS_RETURN)) || t1)
			{
				// cu_lastend = trace_endpos;
				cu_lastend = G->trace_endpos;
				// cu_src = trace_endpos + normalize(cu_end - cu_start);
				QSETV (OFS_RETURN, qbi::normalize (cu_end - cu_start));
				cu_src = G->trace_endpos + QV (OFS_RETURN);
				// cu_ig = trace_ent;
				cu_ig = G->trace_ent.ofs ();
				// if (cu_trace_debug) cu_dprint3("    hit ", trace_ent.classname, ", trying again\n");
				if (G->cu_trace_debug != 0.0f)
				{
					qc::cu_dprint3 (qstr::hit, game::Str (QI (E (G->trace_ent)->classname.bits ())), qstr::trying_again_nl);
				}
				// else cu_ig = world;
			}
			else
			{
				cu_ig = G->world.ofs ();
				// else
				// if (cu_trace_debug) dprint("  trace started solid!\n");
			}
		}
		else
		{
			if (G->cu_trace_debug != 0.0f)
			{
				bi::dprint (qstr::trace_started_solid_nl);
			}
			// trace_endpos = cu_lastend;
			G->trace_endpos = cu_lastend;
			// cu_ig = world;
			cu_ig = G->world.ofs ();
			// cu_traces++;
		}
		cu_traces = cu_traces + 1.0f;
		// } while (cu_ig != world); // true if we hit a wall or hit nothing
	} while (cu_ig != G->world.ofs ());
	// if (cu_trace_debug) cu_dprint3("trace complete after ", ftos(cu_traces), " traces \n");
	if (G->cu_trace_debug != 0.0f)
	{
		qc::cu_dprint3 (qstr::trace_complete_after, game::Str (QI (bi::ftos (cu_traces).bits ())), qstr::traces_nl);
	}
	// float cu_lastfrac = vlen(cu_start - trace_endpos) / vlen(cu_start - cu_end);
	t0 = qbi::vlen (cu_start - G->trace_endpos);
	cu_lastfrac = t0 / qbi::vlen (cu_start - cu_end);
	// entity cu_lastent = trace_ent;
	cu_lastent = G->trace_ent.ofs ();
	// if ((cu_traceflags & (cu_TRACE_NOMONSTERS|cu_TRACE_WATER)) == cu_TRACE_WATER)
	if ((float)((int)cu_traceflags & (int)3.0f) == qk::cu_TRACE_WATER)
	{
		// cu_traceline2(cu_start, trace_endpos, cu_ignore, cu_TRACE_NOMONSTERS);
		qc::cu_traceline2 (cu_start, G->trace_endpos, cu_ignore, qk::cu_TRACE_NOMONSTERS);
		// else
		// trace_startsolid = cu_t_startsolid;
	}
	else
	{
		G->trace_startsolid = cu_t_startsolid;
		// trace_allsolid = cu_t_allsolid;
		G->trace_allsolid = cu_t_allsolid;
		// trace_inopen = cu_t_inopen;
		G->trace_inopen = cu_t_inopen;
		// trace_inwater = cu_t_inwater;
		G->trace_inwater = cu_t_inwater;
		// trace_fraction = cu_lastfrac;
	}
	G->trace_fraction = cu_lastfrac;
	// trace_ent = cu_lastent;
	G->trace_ent = Ent (cu_lastent);
	// if (cu_trace_debug) {
	if (G->cu_trace_debug != 0.0f)
	{
		// if (trace_ent)
		if (G->trace_ent)
		{
			// cu_dprint3("  entity: ", trace_ent.classname, "\n");
			qc::cu_dprint3 (qstr::entity, game::Str (QI (E (G->trace_ent)->classname.bits ())), qstr::nl);
		}
		// cu_dprint3("  end: ", vtos(trace_endpos), "\n");
		qc::cu_dprint3 (qstr::end, game::Str (QI (bi::vtos (G->trace_endpos).bits ())), qstr::nl);
		// cu_dprint3("  fraction: ", ftos(trace_fraction*100), "%\n");
		qc::cu_dprint3 (qstr::fraction, game::Str (QI (bi::ftos (G->trace_fraction * 100.0f).bits ())), qstr::nl_2);
		// cu_dprint3("  startsolid: ", ftos(trace_startsolid), "\n");
		qc::cu_dprint3 (qstr::startsolid, game::Str (QI (bi::ftos (G->trace_startsolid).bits ())), qstr::nl);
		// cu_dprint3("  allsolid: ", ftos(trace_allsolid), "\n");
		qc::cu_dprint3 (qstr::allsolid, game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), qstr::nl);
		// cu_dprint3("  inopen: ", ftos(trace_inopen), "\n");
		qc::cu_dprint3 (qstr::inopen, game::Str (QI (bi::ftos (G->trace_inopen).bits ())), qstr::nl);
		// dprint("----------\n");
		bi::dprint (qstr::nl_3);
	}
	// }
}

// copper/cu_projectiles.qc:186
void cu_projectile_passthru_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_passthru_think);
	glm::vec3 v0, v1;
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	self.set (&qfields::flags, qc::cu_not (self->flags, qk::FL_ONGROUND));
	// self.velocity = self.cu_oldvelocity;
	self.set (&qfields::velocity, self->cu_oldvelocity);
	// self.think = self.cu_think1;
	self.set (&qfields::think, self->cu_think1);
	// self.nextthink = self.cu_pain_finished;
	self.set (&qfields::nextthink, self->cu_pain_finished);
	// setorigin(self, self.origin + normalize(self.velocity) * 0.1);
	v0 = self->origin;
	v1 = qbi::normalize (self->velocity) * 0.100000001f;
	bi::setorigin (self, v0 + v1);
	// }
}

// copper/cu_projectiles.qc:210
void cu_projectile_toss_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_toss_think);
	// if (time > self.cu_lifetime_finished)
	if (G->time > E (G->self)->cu_lifetime_finished)
	{
		// self.cu_th_die();
		QCALLD (E (G->self)->cu_th_die);
		// return;
		return;
	}
	// if (self.velocity == cu_VEC_ORIGIN) // stopped on the ground
	if (qveq (E (G->self)->velocity, qk::VEC_ORIGIN))
	{
		// self.think = self.cu_th_die;
		game::self ().set (&qfields::think, E (G->self)->cu_th_die);
		// self.nextthink = self.cu_lifetime_finished;
		game::self ().set (&qfields::nextthink, E (G->self)->cu_lifetime_finished);
		// self.cu_th_die = cu_SUB_Null;
		game::self ().set (&qfields::cu_th_die, G->cu_SUB_Null);
		// self.cu_lifetime_finished = 0;
		game::self ().set (&qfields::cu_lifetime_finished, 0.0f);
		// self.solid = cu_SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// return;
		return;
	}
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F (OFS_RETURN) = qc::cu_not (E (G->self)->flags, qk::FL_ONGROUND);
	game::self ().set (&qfields::flags, F (OFS_RETURN));
	// self.cu_oldvelocity = self.velocity;
	game::self ().set (&qfields::cu_oldvelocity, E (G->self)->velocity);
	// self.nextthink = time + 0.05; // 10hz is probably enough, but 20hz is surely twice as good
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// copper/cu_projectiles.qc:240
float cu_projectile_valid_passthru (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_valid_passthru);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.cu_type == "gib")
	if (QCPP_SEQ (self->cu_type, qstr::gib))
	{
		// if (other.movetype == cu_MOVETYPE_PUSH || other.solid == cu_SOLID_BSP)
		t0 = QI (E (G->other)->movetype == qk::MOVETYPE_PUSH);
		if (!t0)
		{
			t1 = E (G->other)->solid == qk::SOLID_BSP;
		}
		if (QF (t0) || t1)
		{
			// return other.cu_notrace;
			return E (G->other)->cu_notrace;
		}
		// return cu_TRUE;
		return 1.0f;
	}
	// if (other.deadflag == cu_DEAD_DYING || // corpses not yet on the ground
	// other.cu_notrace  ||     // specially marked (monsterclip)
	t1 = E (G->other)->cu_notrace;
	t0 = QI ((E (G->other)->deadflag == qk::DEAD_DYING) || t1);
	if (!t0)
	{
		// cu_invis_miss_check(other,self.origin,self.velocity) ||
		F (OFS_RETURN) = qc::cu_invis_miss_check (G->other, self->origin, self->velocity);
	}
	t0 = QI (QF (t0) || F (OFS_RETURN));
	if (!t0)
	{
		// other.movetype == cu_MOVETYPE_NOCLIP || // ignore noclipping players
		t1 = E (G->other)->movetype == qk::MOVETYPE_NOCLIP;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// other == self.cu_trueowner )  // still track the original owner - there are cases when monsters
		t1 = G->other == self->cu_trueowner;
	}
	if (QF (t0) || t1)
	{
		// return cu_TRUE;
		return 1.0f;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_projectiles.qc:273
void cu_projectile_passthru (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_passthru);
	// self.owner = other;
	self.set (&qfields::owner, G->other);
	// self.cu_think1 = self.think;
	self.set (&qfields::cu_think1, self->think);
	// self.cu_pain_finished = self.nextthink;
	self.set (&qfields::cu_pain_finished, self->nextthink);
	// self.think = cu_projectile_passthru_think;
	self.set (&qfields::think, G->cu_projectile_passthru_think);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// }
}

// copper/cu_projectiles.qc:292
float cu_CheckProjectilePassthru (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckProjectilePassthru);
	int t0;
	// if (!other) return cu_FALSE; // always collide with world
	if (!G->other)
	{
		return 0.0f;
	}
	// if (other == self.owner) return cu_FALSE; // this actually shouldn't have been called, but: don't touch owner
	if (G->other == self->owner)
	{
		return 0.0f;
	}
	// if (other.classname == "func_void")
	if (QCPP_SEQ (E (G->other)->classname, qstr::func_void))
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon (self);
		// return cu_TRUE;
		return 1.0f;
	}
	// if (cu_projectile_valid_passthru())
	t0 = QI (qc::cu_projectile_valid_passthru (self) != 0.0f);
	if (t0)
	{
		// cu_projectile_passthru();
		qc::cu_projectile_passthru (self);
		// return cu_TRUE;
		return 1.0f;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_projectiles.qc:313
void cu_projectile_touch_null (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_touch_null);
	// void() cu_projectile_touch_null = { cu_CheckProjectilePassthru(); }
	qc::cu_CheckProjectilePassthru (self);
}

// copper/cu_projectiles.qc:326
float cu_invis_miss_check (Ent cu_tgt, glm::vec3 cu_start, glm::vec3 cu_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_invis_miss_check);
	float cu_d, t0;
	glm::vec3 cu_p;
	// if (!cu_has_invis(cu_tgt))
	t0 = qc::cu_has_invis (cu_tgt);
	if (!QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// vector cu_p = cu_CrossProduct('0 0 1', normalize(cu_dir));
	cu_p = qc::cu_CrossProduct (glm::vec3 (0.0f, 0.0f, 1.0f), qbi::normalize (cu_dir));
	// float cu_d = (cu_start - cu_tgt.origin) * cu_p;
	cu_d = qdot (cu_start - E (cu_tgt)->origin, cu_p);
	// return (fabs(cu_d) >= 10);
	t0 = qbi::fabs (cu_d) >= 10.0f;
	return t0;
}

// copper/cu_projectiles.qc:361
Ent cu_launch_projectile (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel, game::Str cu_cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_projectile);
	int cu_prj;
	// cu_prj = spawn();
	cu_prj = bi::spawn ().ofs ();
	// cu_prj.owner = cu_prj.cu_trueowner = self;
	Ent (cu_prj).set (&qfields::cu_trueowner, self);
	Ent (cu_prj).set (&qfields::owner, self);
	// cu_prj.movetype = cu_MOVETYPE_FLYMISSILE;
	Ent (cu_prj).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// cu_prj.solid = cu_SOLID_BBOX;
	Ent (cu_prj).set (&qfields::solid, qk::SOLID_BBOX);
	// cu_prj.angles = vectoangles(cu_vel);
	Ent (cu_prj).set (&qfields::angles, bi::vectoangles (cu_vel));
	// cu_prj.cu_type = "spike";
	Ent (cu_prj).set (&qfields::cu_type, qstr::spike);
	// cu_prj.touch = cu_projectile_touch_null;
	Ent (cu_prj).set (&qfields::touch, G->cu_projectile_touch_null);
	// cu_prj.cu_th_die = cu_SUB_Remove;
	Ent (cu_prj).set (&qfields::cu_th_die, G->cu_SUB_Remove);
	// cu_prj.think = cu_SUB_Remove;
	Ent (cu_prj).set (&qfields::think, G->cu_SUB_Remove);
	// cu_prj.nextthink = time + 6;
	Ent (cu_prj).set (&qfields::nextthink, G->time + 6.0f);
	// setsize (cu_prj, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	bi::setsize (Ent (cu_prj), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// setorigin (cu_prj, cu_org);
	bi::setorigin (Ent (cu_prj), cu_org);
	// cu_prj.velocity = cu_prj.cu_oldvelocity = cu_vel;
	Ent (cu_prj).set (&qfields::cu_oldvelocity, cu_vel);
	Ent (cu_prj).set (&qfields::velocity, cu_vel);
	// cu_prj.classname = cu_cname;
	Ent (cu_prj).set (&qfields::classname, cu_cname);
	// return cu_prj;
	return Ent (cu_prj);
}

// copper/cu_projectiles.qc:396
Ent cu_toss_projectile (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel, game::Str cu_cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_toss_projectile);
	int cu_g;
	// cu_g = cu_launch_projectile(cu_org, cu_vel, cu_cname);
	cu_g = qc::cu_launch_projectile (self, cu_org, cu_vel, cu_cname).ofs ();
	// cu_g.movetype = cu_MOVETYPE_BOUNCE;
	Ent (cu_g).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// cu_g.cu_type = "grenade";
	Ent (cu_g).set (&qfields::cu_type, qstr::grenade);
	// cu_g.think = cu_projectile_toss_think;
	Ent (cu_g).set (&qfields::think, G->cu_projectile_toss_think);
	// cu_g.nextthink = time;
	Ent (cu_g).set (&qfields::nextthink, G->time);
	// cu_g.touch = cu_projectile_touch_null;
	Ent (cu_g).set (&qfields::touch, G->cu_projectile_touch_null);
	// cu_g.cu_th_die = cu_SUB_Remove;
	Ent (cu_g).set (&qfields::cu_th_die, G->cu_SUB_Remove);
	// cu_g.cu_lifetime_finished = time + 6;
	Ent (cu_g).set (&qfields::cu_lifetime_finished, G->time + 6.0f);
	// return cu_g;
	return Ent (cu_g);
}

// copper/cu_projectiles.qc:424
Ent cu_launch_nail (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_nail);
	int cu_spike;
	// cu_spike = cu_launch_projectile(cu_org, cu_vel, "spike");
	cu_spike = qc::cu_launch_projectile (self, cu_org, cu_vel, qstr::spike).ofs ();
	// cu_spike.touch = cu_spike_touch;
	Ent (cu_spike).set (&qfields::touch, G->cu_spike_touch);
	// cu_SUB_ChangeModel (cu_spike, "progs/spike.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_spike), qstr::progs_spike_mdl);
	// cu_spike.dmg = 9;
	Ent (cu_spike).set (&qfields::dmg, 9.0f);
	// return cu_spike;
	return Ent (cu_spike);
}

// copper/cu_projectiles.qc:443
Ent cu_launch_laser (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_laser);
	int cu_spike;
	// cu_spike = cu_launch_projectile(cu_org, cu_vel, "laser");
	cu_spike = qc::cu_launch_projectile (self, cu_org, cu_vel, qstr::laser).ofs ();
	// cu_spike.touch = cu_spike_touch;
	Ent (cu_spike).set (&qfields::touch, G->cu_spike_touch);
	// cu_spike.effects = cu_EF_DIMLIGHT;
	Ent (cu_spike).set (&qfields::effects, qk::EF_DIMLIGHT);
	// cu_spike.movetype = cu_MOVETYPE_FLY; // enforcer lasers aren't FLYMISSILE in id106
	Ent (cu_spike).set (&qfields::movetype, qk::MOVETYPE_FLY);
	// cu_SUB_ChangeModel (cu_spike, "progs/laser.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_spike), qstr::progs_laser_mdl);
	// cu_spike.dmg = 12;
	Ent (cu_spike).set (&qfields::dmg, 12.0f);
	// return cu_spike;
	return Ent (cu_spike);
}

// copper/cu_projectiles.qc:466
Ent cu_launch_rocket (Ent self, glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_rocket);
	int cu_missile;
	// cu_missile = cu_launch_projectile(cu_org, cu_vel, "rocket"); // FLYMISSILE
	cu_missile = qc::cu_launch_projectile (self, cu_org, cu_vel, qstr::rocket).ofs ();
	// cu_missile.dmg = 100;
	Ent (cu_missile).set (&qfields::dmg, 100.0f);
	// cu_missile.touch = cu_T_MissileTouch;
	Ent (cu_missile).set (&qfields::touch, G->cu_T_MissileTouch);
	// cu_missile.cu_type = "missile";
	Ent (cu_missile).set (&qfields::cu_type, qstr::missile);
	// cu_SUB_ChangeModel (cu_missile, "progs/missile.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_missile), qstr::progs_missile_mdl);
	// return cu_missile;
	return Ent (cu_missile);
}

// copper/cu_projectiles.qc:486
Ent cu_launch_lavamissile (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_lavamissile);
	int cu_missile;
	// cu_missile = cu_launch_rocket(cu_org, cu_vel); // FLYMISSILE
	cu_missile = qc::cu_launch_rocket (game::self (), cu_org, cu_vel).ofs ();
	// cu_missile.classname = "lavaball";
	Ent (cu_missile).set (&qfields::classname, qstr::lavaball);
	// cu_missile.avelocity = '200 200 200';
	Ent (cu_missile).set (&qfields::avelocity, glm::vec3 (200.0f, 200.0f, 200.0f));
	// cu_SUB_ChangeModel (cu_missile, "progs/lavaball.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_missile), qstr::progs_lavaball_mdl);
	// return cu_missile;
	return Ent (cu_missile);
}

// copper/cu_projectiles.qc:504
Ent cu_launch_grenade (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_grenade);
	int cu_grenade;
	// cu_grenade = cu_toss_projectile(cu_org, cu_vel, "grenade");
	cu_grenade = qc::cu_toss_projectile (game::self (), cu_org, cu_vel, qstr::grenade).ofs ();
	// cu_grenade.cu_lifetime_finished = time + 2.5;
	Ent (cu_grenade).set (&qfields::cu_lifetime_finished, G->time + 2.5f);
	// cu_grenade.avelocity = '300 300 300';
	Ent (cu_grenade).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// cu_SUB_ChangeModel (cu_grenade, "progs/grenade.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_grenade), qstr::progs_grenade_mdl);
	// return cu_grenade;
	return Ent (cu_grenade);
}

// copper/cu_projectiles.qc:523
void cu_GrenadeHandlePhysics (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeHandlePhysics);
	float cu_dot, t2;
	glm::vec3 cu_horiz_vel, cu_horiz_normal;
	// if (self.count == cu_framecount) {
	if (self->count == G->cu_framecount)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// if (self.velocity_z > 0) {
	if (self->velocity.z > 0.0f)
	{
		// return;
		return;
	}
	// if (self.velocity == '0 0 0') {
	if (qveq (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// self.origin + self.velocity,
	// self);
	bi::traceline (self->origin, self->origin + self->velocity, 1.0f, self);
	// if (trace_ent != other || trace_plane_normal_z <= 0) {
	if ((G->trace_ent != G->other) || (G->trace_plane_normal.z <= 0.0f))
	{
		// return;
		return;
	}
	// cu_horiz_vel = self.velocity;
	cu_horiz_vel = self->velocity;
	// cu_horiz_vel_z = 0;
	cu_horiz_vel.z = 0.0f;
	// cu_horiz_normal = trace_plane_normal;
	cu_horiz_normal = G->trace_plane_normal;
	// cu_horiz_normal_z = 0;
	cu_horiz_normal.z = 0.0f;
	// cu_dot = cu_horiz_vel * cu_horiz_normal;
	cu_dot = qdot (cu_horiz_vel, cu_horiz_normal);
	// if (cu_dot > 0) {
	if (cu_dot > 0.0f)
	{
		// cu_GrenadeForceBounce(trace_plane_normal);
		qc::cu_GrenadeForceBounce (self, G->trace_plane_normal);
		// };
		return;
	}
	// } else if (trace_plane_normal_z < 2*vlen(cu_horiz_normal)) {
	t2 = 2.0f * qbi::vlen (cu_horiz_normal);
	if (G->trace_plane_normal.z < t2)
	{
		// cu_GrenadeForceBounce(trace_plane_normal);
		qc::cu_GrenadeForceBounce (self, G->trace_plane_normal);
	}
	// };
}

// copper/cu_projectiles.qc:568
void cu_GrenadeForceBounceThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeForceBounceThink);
	// if (time >= self.pausetime) {
	if (G->time >= E (G->self)->pausetime)
	{
		// self.cu_think1();
		QCALLD (E (G->self)->cu_think1);
		// };
		return;
	}
	// self.think = self.cu_think1;
	game::self ().set (&qfields::think, E (G->self)->cu_think1);
	// self.nextthink = self.pausetime;
	game::self ().set (&qfields::nextthink, E (G->self)->pausetime);
	// self.velocity = self.pos1;
	game::self ().set (&qfields::velocity, E (G->self)->pos1);
	// self.avelocity = '300 300 300';
	game::self ().set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// self.flags = self.flags & (-1 - cu_FL_ONGROUND);
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags & (int)-513.0f));
	// self.count = cu_framecount;
	game::self ().set (&qfields::count, G->cu_framecount);
	// };
}

// copper/cu_projectiles.qc:582
void cu_GrenadeForceBounce (Ent self, glm::vec3 cu_normal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeForceBounce);
	// self.velocity = cu_reflect(-self.velocity, cu_normal, 2-cu_GRENADE_BACKOFF);
	self.set (&qfields::velocity, qc::cu_reflect (glm::vec3 (0.0f, 0.0f, 0.0f) - self->velocity, cu_normal, 0.5f));
	// self.pos1 = self.velocity;
	self.set (&qfields::pos1, self->velocity);
	// self.cu_think1 = self.think;
	self.set (&qfields::cu_think1, self->think);
	// self.pausetime = self.nextthink;
	self.set (&qfields::pausetime, self->nextthink);
	// self.think = cu_GrenadeForceBounceThink;
	self.set (&qfields::think, G->cu_GrenadeForceBounceThink);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_traceline2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_traceline2 (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void cu_projectile_passthru_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_projectile_passthru_think (game::self ());
	QCPP_DONEG ();
}
void cu_projectile_toss_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_projectile_toss_think ();
	QCPP_DONEG ();
}
void cu_projectile_valid_passthru ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_projectile_valid_passthru (game::self ());
}
void cu_projectile_passthru ()
{
	float* const qg = qcvm->globals;
	qc::cu_projectile_passthru (game::self ());
	QCPP_DONEG ();
}
void cu_CheckProjectilePassthru ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckProjectilePassthru (game::self ());
}
void cu_projectile_touch_null ()
{
	float* const qg = qcvm->globals;
	qc::cu_projectile_touch_null (game::self ());
	QCPP_DONEG ();
}
void cu_invis_miss_check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_invis_miss_check (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void cu_launch_projectile ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_projectile (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), game::Str (I (OFS_PARM2))).ofs ();
}
void cu_toss_projectile ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_toss_projectile (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), game::Str (I (OFS_PARM2))).ofs ();
}
void cu_launch_nail ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_nail (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_launch_laser ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_laser (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_launch_rocket ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_rocket (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_launch_lavamissile ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_lavamissile (QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_launch_grenade ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_launch_grenade (QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_GrenadeHandlePhysics ()
{
	float* const qg = qcvm->globals;
	qc::cu_GrenadeHandlePhysics (game::self ());
	QCPP_DONEG ();
}
void cu_GrenadeForceBounceThink ()
{
	float* const qg = qcvm->globals;
	qc::cu_GrenadeForceBounceThink ();
	QCPP_DONEG ();
}
void cu_GrenadeForceBounce ()
{
	float* const qg = qcvm->globals;
	qc::cu_GrenadeForceBounce (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
