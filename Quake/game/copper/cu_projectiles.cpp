// cu_projectiles.cpp -- the game code of QuakeC's copper/cu_projectiles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int dprint = 22;
constexpr int traceline = 15;
constexpr int ftos = 23;
constexpr int vtos = 24;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setsize = 5;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_projectiles.qc:24
void cu_traceline2 (glm::vec3 cu_start, glm::vec3 cu_end, int cu_ignore, float cu_traceflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_traceline2, 8);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_traces, cu_nomonsters, cu_t_allsolid, cu_t_startsolid, cu_t_inopen, cu_t_inwater, cu_lastfrac, t0;
	int cu_ig, cu_lastent;
	glm::vec3 cu_src, cu_lastend;
	// entity cu_ig = cu_ignore;
	cu_ig = cu_ignore;
	// vector cu_src = cu_start;
	cu_src = cu_start;
	// vector cu_lastend = cu_start;
	cu_lastend = cu_start;
	// float cu_traces = 0;
	cu_traces = 0.0f;
	// float cu_nomonsters = 0;
	cu_nomonsters = 0.0f;
	// if (cu_traceflags & cu_TRACE_NOMONSTERS) cu_nomonsters = cu_TRUE;
	if ((float)((int)cu_traceflags & (int)G->TRUE_) != 0.0f)
	{
		cu_nomonsters = G->TRUE_;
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
		QBUILTIN(qb::dprint, QSTR(75774, "tracing from "));
		// cu_dprint_vector(cu_src);
		qc::cu_dprint_vector(cu_src);
		// dprint( " to ");
		QBUILTIN(qb::dprint, QSTR(75775, " to "));
		// cu_dprint_vector(cu_end);
		qc::cu_dprint_vector(cu_end);
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	}
	// if (cu_trace_debug)
s791679:
	frame.loop (2);
	if (G->cu_trace_debug != 0.0f)
	{
		// dprint("  trace ");
		QBUILTIN(qb::dprint, QSTR(75776, "  trace "));
		// cu_dprint_vector(cu_src);
		qc::cu_dprint_vector(cu_src);
		// dprint( " to ");
		QBUILTIN(qb::dprint, QSTR(75775, " to "));
		// cu_dprint_vector(cu_end);
		qc::cu_dprint_vector(cu_end);
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	}
	// traceline (cu_src, cu_end, cu_nomonsters, cu_ig);
	QBUILTIN(qb::traceline, cu_src, cu_end, cu_nomonsters, cu_ig);
	// if (cu_traces == 0)
	if (cu_traces == 0.0f)
	{
		// if ((cu_traceflags & cu_TRACE_WATER) == 0 && (trace_fraction == 1.0 || trace_ent == world))
		t0 = (float)((int)cu_traceflags & (int)G->VR_ATT_DAGGER_) == 0.0f;
		if (QI(t0))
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
	if (!QI(G->trace_startsolid))
	{
		// cu_t_allsolid = cu_min(cu_t_allsolid, trace_allsolid);
		cu_t_allsolid = qc::cu_min(cu_t_allsolid, G->trace_allsolid);
		// cu_t_inopen = cu_max(cu_t_inopen, trace_inopen);
		cu_t_inopen = qc::cu_max(cu_t_inopen, G->trace_inopen);
		// cu_t_inwater = cu_max(cu_t_inwater, trace_inwater);
		cu_t_inwater = qc::cu_max(cu_t_inwater, G->trace_inwater);
		// if ( trace_ent.deadflag == cu_DEAD_DYING ||  // don't let guys in death frames who aren't nonsolid yet act like solid walls to bullets
		// trace_ent == cu_ignore ||      // always ignore the original ignore ent on future loops
		t1 = G->trace_ent.ofs () == cu_ignore;
		t0 = (E(G->trace_ent)->deadflag == G->TRUE_) || t1;
		if (!QI(t0))
		{
			// trace_ent.movetype == cu_MOVETYPE_NOCLIP || // don't shoot noclipping players
			t1 = E(G->trace_ent)->movetype == G->FL_CLIENT_;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// cu_invis_miss_check(trace_ent, cu_start, cu_end - cu_start) ||
			F(OFS_RETURN) = qc::cu_invis_miss_check(G->trace_ent.ofs (), cu_start, cu_end - cu_start);
		}
		// trace_ent.cu_notrace)      // flag to make things game-functionally nonsolid (monsterclip/etc)
		t1 = E(G->trace_ent)->cu_notrace;
		if ((t0 || F(OFS_RETURN)) || t1)
		{
			// cu_lastend = trace_endpos;
			cu_lastend = G->trace_endpos;
			// cu_src = trace_endpos + normalize(cu_end - cu_start);
			QSETV(OFS_RETURN, qbi::normalize(cu_end - cu_start));
			cu_src = G->trace_endpos + QV(OFS_RETURN);
			// cu_ig = trace_ent;
			cu_ig = G->trace_ent.ofs ();
			// if (cu_trace_debug) cu_dprint3("    hit ", trace_ent.classname, ", trying again\n");
			if (G->cu_trace_debug != 0.0f)
			{
				qc::cu_dprint3(QSTR(75777, "    hit "), QI(E(G->trace_ent)->classname.bits ()), QSTR(75778, ", trying again\n"));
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
			QBUILTIN(qb::dprint, QSTR(75779, "  trace started solid!\n"));
		}
		// trace_endpos = cu_lastend;
		G->trace_endpos = cu_lastend;
		// cu_ig = world;
		cu_ig = G->world.ofs ();
		// cu_traces++;
	}
	cu_traces = cu_traces + 1.0f;
	// } while (cu_ig != world); // true if we hit a wall or hit nothing
	if (cu_ig != G->world.ofs ()) goto s791679;
	// if (cu_trace_debug) cu_dprint3("trace complete after ", ftos(cu_traces), " traces \n");
	if (G->cu_trace_debug != 0.0f)
	{
		QBUILTIN(qb::ftos, cu_traces);
		qc::cu_dprint3(QSTR(75780, "trace complete after "), QI(F(OFS_RETURN)), QSTR(75781, " traces \n"));
	}
	// float cu_lastfrac = vlen(cu_start - trace_endpos) / vlen(cu_start - cu_end);
	t0 = qbi::vlen(cu_start - G->trace_endpos);
	cu_lastfrac = t0 / qbi::vlen(cu_start - cu_end);
	// entity cu_lastent = trace_ent;
	cu_lastent = G->trace_ent.ofs ();
	// if ((cu_traceflags & (cu_TRACE_NOMONSTERS|cu_TRACE_WATER)) == cu_TRACE_WATER)
	if ((float)((int)cu_traceflags & (int)3.0f) == G->VR_ATT_DAGGER_)
	{
		// cu_traceline2(cu_start, trace_endpos, cu_ignore, cu_TRACE_NOMONSTERS);
		qc::cu_traceline2(cu_start, G->trace_endpos, cu_ignore, G->TRUE_);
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
			qc::cu_dprint3(QSTR(75782, "  entity: "), QI(E(G->trace_ent)->classname.bits ()), QSTR(53510, "\n"));
		}
		// cu_dprint3("  end: ", vtos(trace_endpos), "\n");
		QBUILTIN(qb::vtos, G->trace_endpos);
		qc::cu_dprint3(QSTR(75783, "  end: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// cu_dprint3("  fraction: ", ftos(trace_fraction*100), "%\n");
		QBUILTIN(qb::ftos, G->trace_fraction * 100.0f);
		qc::cu_dprint3(QSTR(75784, "  fraction: "), QI(F(OFS_RETURN)), QSTR(75785, "%\n"));
		// cu_dprint3("  startsolid: ", ftos(trace_startsolid), "\n");
		QBUILTIN(qb::ftos, G->trace_startsolid);
		qc::cu_dprint3(QSTR(75786, "  startsolid: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// cu_dprint3("  allsolid: ", ftos(trace_allsolid), "\n");
		QBUILTIN(qb::ftos, G->trace_allsolid);
		qc::cu_dprint3(QSTR(75787, "  allsolid: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// cu_dprint3("  inopen: ", ftos(trace_inopen), "\n");
		QBUILTIN(qb::ftos, G->trace_inopen);
		qc::cu_dprint3(QSTR(75788, "  inopen: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// dprint("----------\n");
		QBUILTIN(qb::dprint, QSTR(75789, "----------\n"));
	}
	// }
}

// copper/cu_projectiles.qc:186
void cu_projectile_passthru_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_passthru_think, 3);
	const Ent self = game::self ();
	glm::vec3 v0, v1;
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(self->flags, G->FL_ONGROUND_);
	self.set (&qfields::flags, F(OFS_RETURN));
	// self.velocity = self.cu_oldvelocity;
	self.set (&qfields::velocity, self->cu_oldvelocity);
	// self.think = self.cu_think1;
	self.set (&qfields::think, self->cu_think1);
	// self.nextthink = self.cu_pain_finished;
	self.set (&qfields::nextthink, self->cu_pain_finished);
	// setorigin(self, self.origin + normalize(self.velocity) * 0.1);
	v0 = self->origin;
	v1 = qbi::normalize(self->velocity) * 0.100000001f;
	QBUILTIN(qb::setorigin, G->self, v0 + v1);
	// }
}

// copper/cu_projectiles.qc:210
void cu_projectile_toss_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_toss_think, 3);
	// if (time > self.cu_lifetime_finished)
	if (G->time > E(G->self)->cu_lifetime_finished)
	{
		// self.cu_th_die();
		QCALLD(E(G->self)->cu_th_die);
		// return;
		return;
	}
	// if (self.velocity == cu_VEC_ORIGIN) // stopped on the ground
	if (qveq(E(G->self)->velocity, G->VEC_ORIGIN_))
	{
		// self.think = self.cu_th_die;
		game::self ().set (&qfields::think, E(G->self)->cu_th_die);
		// self.nextthink = self.cu_lifetime_finished;
		game::self ().set (&qfields::nextthink, E(G->self)->cu_lifetime_finished);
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
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	game::self ().set (&qfields::flags, F(OFS_RETURN));
	// self.cu_oldvelocity = self.velocity;
	game::self ().set (&qfields::cu_oldvelocity, E(G->self)->velocity);
	// self.nextthink = time + 0.05; // 10hz is probably enough, but 20hz is surely twice as good
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// copper/cu_projectiles.qc:240
float cu_projectile_valid_passthru ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_valid_passthru, 3);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.cu_type == "gib")
	if (QCPP_SEQ(self->cu_type, QSTR(54301, "gib")))
	{
		// if (other.movetype == cu_MOVETYPE_PUSH || other.solid == cu_SOLID_BSP)
		t0 = QI(E(G->other)->movetype == G->AID_PLASMA_);
		if (!t0)
		{
			t1 = E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		if (QF(t0) || t1)
		{
			// return other.cu_notrace;
			return E(G->other)->cu_notrace;
		}
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (other.deadflag == cu_DEAD_DYING || // corpses not yet on the ground
	// other.cu_notrace  ||     // specially marked (monsterclip)
	t1 = E(G->other)->cu_notrace;
	t0 = QI((E(G->other)->deadflag == G->TRUE_) || t1);
	if (!t0)
	{
		// cu_invis_miss_check(other,self.origin,self.velocity) ||
		F(OFS_RETURN) = qc::cu_invis_miss_check(G->other.ofs (), self->origin, self->velocity);
	}
	t0 = QI(QF(t0) || F(OFS_RETURN));
	if (!t0)
	{
		// other.movetype == cu_MOVETYPE_NOCLIP || // ignore noclipping players
		t1 = E(G->other)->movetype == G->FL_CLIENT_;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// other == self.cu_trueowner )  // still track the original owner - there are cases when monsters
		t1 = G->other == self->cu_trueowner;
	}
	if (QF(t0) || t1)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_projectiles.qc:273
void cu_projectile_passthru ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_passthru, 13);
	const Ent self = game::self ();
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
float cu_CheckProjectilePassthru ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckProjectilePassthru, 1);
	const Ent self = game::self ();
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
	if (QCPP_SEQ(E(G->other)->classname, QSTR(75708, "func_void")))
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_projectile_valid_passthru())
	t0 = QI(qc::cu_projectile_valid_passthru() != 0.0f);
	if (t0)
	{
		// cu_projectile_passthru();
		qc::cu_projectile_passthru();
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_projectiles.qc:313
void cu_projectile_touch_null ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_projectile_touch_null, 1);
	// void() cu_projectile_touch_null = { cu_CheckProjectilePassthru(); }
	QCPP_CALL(791955, 0, qct::cu_CheckProjectilePassthru);
}

// copper/cu_projectiles.qc:326
float cu_invis_miss_check (int cu_tgt, glm::vec3 cu_start, glm::vec3 cu_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_invis_miss_check, 2);
	float cu_d, t0;
	glm::vec3 cu_p;
	// if (!cu_has_invis(cu_tgt))
	t0 = qc::cu_has_invis(cu_tgt);
	if (!QI(t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// vector cu_p = cu_CrossProduct('0 0 1', normalize(cu_dir));
	QSETV(OFS_RETURN, qbi::normalize(cu_dir));
	cu_p = qc::cu_CrossProduct(glm::vec3(0.0f, 0.0f, 1.0f), QV(OFS_RETURN));
	// float cu_d = (cu_start - cu_tgt.origin) * cu_p;
	cu_d = qdot(cu_start - E(cu_tgt)->origin, cu_p);
	// return (fabs(cu_d) >= 10);
	t0 = qbi::fabs(cu_d) >= 10.0f;
	return t0;
}

// copper/cu_projectiles.qc:361
int cu_launch_projectile (glm::vec3 cu_org, glm::vec3 cu_vel, int cu_cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_projectile, 1);
	int cu_prj;
	// cu_prj = spawn();
	cu_prj = QBUILTINI(qb::spawn);
	// cu_prj.owner = cu_prj.cu_trueowner = self;
	Ent (cu_prj).set (&qfields::cu_trueowner, G->self);
	Ent (cu_prj).set (&qfields::owner, G->self);
	// cu_prj.movetype = cu_MOVETYPE_FLYMISSILE;
	Ent (cu_prj).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// cu_prj.solid = cu_SOLID_BBOX;
	Ent (cu_prj).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// cu_prj.angles = vectoangles(cu_vel);
	QBUILTIN(qb::vectoangles, cu_vel);
	Ent (cu_prj).set (&qfields::angles, QV(OFS_RETURN));
	// cu_prj.cu_type = "spike";
	Ent (cu_prj).set (&qfields::cu_type, game::Str (QSTR(55218, "spike")));
	// cu_prj.touch = cu_projectile_touch_null;
	Ent (cu_prj).set (&qfields::touch, G->cu_projectile_touch_null);
	// cu_prj.cu_th_die = cu_SUB_Remove;
	Ent (cu_prj).set (&qfields::cu_th_die, G->cu_SUB_Remove);
	// cu_prj.think = cu_SUB_Remove;
	Ent (cu_prj).set (&qfields::think, G->cu_SUB_Remove);
	// cu_prj.nextthink = time + 6;
	Ent (cu_prj).set (&qfields::nextthink, G->time + 6.0f);
	// setsize (cu_prj, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	QBUILTIN(qb::setsize, cu_prj, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (cu_prj, cu_org);
	QBUILTIN(qb::setorigin, cu_prj, cu_org);
	// cu_prj.velocity = cu_prj.cu_oldvelocity = cu_vel;
	Ent (cu_prj).set (&qfields::cu_oldvelocity, cu_vel);
	Ent (cu_prj).set (&qfields::velocity, cu_vel);
	// cu_prj.classname = cu_cname;
	Ent (cu_prj).set (&qfields::classname, game::Str (cu_cname));
	// return cu_prj;
	return cu_prj;
}

// copper/cu_projectiles.qc:396
int cu_toss_projectile (glm::vec3 cu_org, glm::vec3 cu_vel, int cu_cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_toss_projectile, 4);
	int cu_g;
	// cu_g = cu_launch_projectile(cu_org, cu_vel, cu_cname);
	cu_g = qc::cu_launch_projectile(cu_org, cu_vel, cu_cname);
	// cu_g.movetype = cu_MOVETYPE_BOUNCE;
	Ent (cu_g).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// cu_g.cu_type = "grenade";
	Ent (cu_g).set (&qfields::cu_type, game::Str (QSTR(53559, "grenade")));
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
	return cu_g;
}

// copper/cu_projectiles.qc:424
int cu_launch_nail (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_nail, 4);
	int cu_spike;
	// cu_spike = cu_launch_projectile(cu_org, cu_vel, "spike");
	cu_spike = qc::cu_launch_projectile(cu_org, cu_vel, QSTR(55218, "spike"));
	// cu_spike.touch = cu_spike_touch;
	Ent (cu_spike).set (&qfields::touch, G->cu_spike_touch);
	// cu_SUB_ChangeModel (cu_spike, "progs/spike.mdl");
	qc::cu_SUB_ChangeModel(cu_spike, QSTR(57017, "progs/spike.mdl"));
	// cu_spike.dmg = 9;
	Ent (cu_spike).set (&qfields::dmg, 9.0f);
	// return cu_spike;
	return cu_spike;
}

// copper/cu_projectiles.qc:443
int cu_launch_laser (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_laser, 4);
	int cu_spike;
	// cu_spike = cu_launch_projectile(cu_org, cu_vel, "laser");
	cu_spike = qc::cu_launch_projectile(cu_org, cu_vel, QSTR(55220, "laser"));
	// cu_spike.touch = cu_spike_touch;
	Ent (cu_spike).set (&qfields::touch, G->cu_spike_touch);
	// cu_spike.effects = cu_EF_DIMLIGHT;
	Ent (cu_spike).set (&qfields::effects, G->FL_CLIENT_);
	// cu_spike.movetype = cu_MOVETYPE_FLY; // enforcer lasers aren't FLYMISSILE in id106
	Ent (cu_spike).set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// cu_SUB_ChangeModel (cu_spike, "progs/laser.mdl");
	qc::cu_SUB_ChangeModel(cu_spike, QSTR(55587, "progs/laser.mdl"));
	// cu_spike.dmg = 12;
	Ent (cu_spike).set (&qfields::dmg, 12.0f);
	// return cu_spike;
	return cu_spike;
}

// copper/cu_projectiles.qc:466
int cu_launch_rocket (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_rocket, 4);
	int cu_missile;
	// cu_missile = cu_launch_projectile(cu_org, cu_vel, "rocket"); // FLYMISSILE
	cu_missile = qc::cu_launch_projectile(cu_org, cu_vel, QSTR(53558, "rocket"));
	// cu_missile.dmg = 100;
	Ent (cu_missile).set (&qfields::dmg, 100.0f);
	// cu_missile.touch = cu_T_MissileTouch;
	Ent (cu_missile).set (&qfields::touch, G->cu_T_MissileTouch);
	// cu_missile.cu_type = "missile";
	Ent (cu_missile).set (&qfields::cu_type, game::Str (QSTR(55215, "missile")));
	// cu_SUB_ChangeModel (cu_missile, "progs/missile.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(56739, "progs/missile.mdl"));
	// return cu_missile;
	return cu_missile;
}

// copper/cu_projectiles.qc:486
int cu_launch_lavamissile (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_lavamissile, 3);
	int cu_missile;
	// cu_missile = cu_launch_rocket(cu_org, cu_vel); // FLYMISSILE
	cu_missile = qc::cu_launch_rocket(cu_org, cu_vel);
	// cu_missile.classname = "lavaball";
	Ent (cu_missile).set (&qfields::classname, game::Str (QSTR(56733, "lavaball")));
	// cu_missile.avelocity = '200 200 200';
	Ent (cu_missile).set (&qfields::avelocity, glm::vec3(200.0f, 200.0f, 200.0f));
	// cu_SUB_ChangeModel (cu_missile, "progs/lavaball.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(56721, "progs/lavaball.mdl"));
	// return cu_missile;
	return cu_missile;
}

// copper/cu_projectiles.qc:504
int cu_launch_grenade (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_launch_grenade, 4);
	int cu_grenade;
	// cu_grenade = cu_toss_projectile(cu_org, cu_vel, "grenade");
	cu_grenade = qc::cu_toss_projectile(cu_org, cu_vel, QSTR(53559, "grenade"));
	// cu_grenade.cu_lifetime_finished = time + 2.5;
	Ent (cu_grenade).set (&qfields::cu_lifetime_finished, G->time + 2.5f);
	// cu_grenade.avelocity = '300 300 300';
	Ent (cu_grenade).set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
	// cu_SUB_ChangeModel (cu_grenade, "progs/grenade.mdl");
	qc::cu_SUB_ChangeModel(cu_grenade, QSTR(54214, "progs/grenade.mdl"));
	// return cu_grenade;
	return cu_grenade;
}

// copper/cu_projectiles.qc:523
void cu_GrenadeHandlePhysics ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeHandlePhysics, 3);
	const Ent self = game::self ();
	float cu_dot, t2;
	glm::vec3 cu_horiz_vel, cu_horiz_normal;
	// if (self.count == cu_framecount) {
	if (self->count == G->cu_framecount)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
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
	if (qveq(self->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// self.origin + self.velocity,
	// self);
	QBUILTIN(qb::traceline, self->origin, self->origin + self->velocity, 1.0f, G->self);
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
	cu_dot = qdot(cu_horiz_vel, cu_horiz_normal);
	// if (cu_dot > 0) {
	if (cu_dot > 0.0f)
	{
		// cu_GrenadeForceBounce(trace_plane_normal);
		qc::cu_GrenadeForceBounce(G->trace_plane_normal);
		// };
		return;
	}
	// } else if (trace_plane_normal_z < 2*vlen(cu_horiz_normal)) {
	t2 = 2.0f * qbi::vlen(cu_horiz_normal);
	if (G->trace_plane_normal.z < t2)
	{
		// cu_GrenadeForceBounce(trace_plane_normal);
		qc::cu_GrenadeForceBounce(G->trace_plane_normal);
	}
	// };
}

// copper/cu_projectiles.qc:568
void cu_GrenadeForceBounceThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeForceBounceThink, 3);
	// if (time >= self.pausetime) {
	if (G->time >= E(G->self)->pausetime)
	{
		// self.cu_think1();
		QCALLD(E(G->self)->cu_think1);
		// };
		return;
	}
	// self.think = self.cu_think1;
	game::self ().set (&qfields::think, E(G->self)->cu_think1);
	// self.nextthink = self.pausetime;
	game::self ().set (&qfields::nextthink, E(G->self)->pausetime);
	// self.velocity = self.pos1;
	game::self ().set (&qfields::velocity, E(G->self)->pos1);
	// self.avelocity = '300 300 300';
	game::self ().set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
	// self.flags = self.flags & (-1 - cu_FL_ONGROUND);
	game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags & (int)-513.0f));
	// self.count = cu_framecount;
	game::self ().set (&qfields::count, G->cu_framecount);
	// };
}

// copper/cu_projectiles.qc:582
void cu_GrenadeForceBounce (glm::vec3 cu_normal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GrenadeForceBounce, 5);
	const Ent self = game::self ();
	// self.velocity = cu_reflect(-self.velocity, cu_normal, 2-cu_GRENADE_BACKOFF);
	QSETV(OFS_RETURN, qc::cu_reflect(glm::vec3(0.0f, 0.0f, 0.0f) - self->velocity, cu_normal, 0.5f));
	self.set (&qfields::velocity, QV(OFS_RETURN));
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
	float *const qg = qcvm->globals;
	qc::cu_traceline2 (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void cu_projectile_passthru_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_projectile_passthru_think ();
	QCPP_DONEG();
}
void cu_projectile_toss_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_projectile_toss_think ();
	QCPP_DONEG();
}
void cu_projectile_valid_passthru ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_projectile_valid_passthru ();
}
void cu_projectile_passthru ()
{
	float *const qg = qcvm->globals;
	qc::cu_projectile_passthru ();
	QCPP_DONEG();
}
void cu_CheckProjectilePassthru ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckProjectilePassthru ();
}
void cu_projectile_touch_null ()
{
	float *const qg = qcvm->globals;
	qc::cu_projectile_touch_null ();
	QCPP_DONEG();
}
void cu_invis_miss_check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_invis_miss_check (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void cu_launch_projectile ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_projectile (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2));
}
void cu_toss_projectile ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_toss_projectile (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2));
}
void cu_launch_nail ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_nail (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_launch_laser ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_laser (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_launch_rocket ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_rocket (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_launch_lavamissile ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_lavamissile (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_launch_grenade ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_grenade (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_GrenadeHandlePhysics ()
{
	float *const qg = qcvm->globals;
	qc::cu_GrenadeHandlePhysics ();
	QCPP_DONEG();
}
void cu_GrenadeForceBounceThink ()
{
	float *const qg = qcvm->globals;
	qc::cu_GrenadeForceBounceThink ();
	QCPP_DONEG();
}
void cu_GrenadeForceBounce ()
{
	float *const qg = qcvm->globals;
	qc::cu_GrenadeForceBounce (QV(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
