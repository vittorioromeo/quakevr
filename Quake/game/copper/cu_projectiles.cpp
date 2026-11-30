// cu_projectiles.cpp -- the game code of QuakeC's copper/cu_projectiles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int velocity = 16;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int cu_th_die = 4287;
constexpr int cu_lifetime_finished = 4342;
constexpr int solid = 9;
constexpr int cu_oldvelocity = 4344;
constexpr int owner = 95;
constexpr int cu_think1 = 4329;
constexpr int cu_pain_finished = 4291;
constexpr int cu_trueowner = 4347;
constexpr int movetype = 8;
constexpr int angles = 19;
constexpr int cu_type = 4339;
constexpr int touch = 42;
constexpr int classname = 28;
constexpr int dmg = 518;
constexpr int effects = 32;
constexpr int avelocity = 22;
constexpr int count = 527;
constexpr int pos1 = 530;
constexpr int pausetime = 515;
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
} // namespace

namespace qc
{

// copper/cu_projectiles.qc:24
void cu_traceline2 (glm::vec3 cu_start, glm::vec3 cu_end, int cu_ignore, float cu_traceflags)
{
	QCPP_ENTERF(22046, 8);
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
	QCPP_LOOP(2);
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
			QCPP_LEAVE(); return;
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
		t1 = G->trace_ent == cu_ignore;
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
			F(OFS_RETURN) = qc::cu_invis_miss_check(G->trace_ent, cu_start, cu_end - cu_start);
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
			cu_ig = G->trace_ent;
			// if (cu_trace_debug) cu_dprint3("    hit ", trace_ent.classname, ", trying again\n");
			if (G->cu_trace_debug != 0.0f)
			{
				qc::cu_dprint3(QSTR(75777, "    hit "), QI(QF(E(G->trace_ent)->classname)), QSTR(75778, ", trying again\n"));
			}
			// else cu_ig = world;
		}
		else
		{
			cu_ig = G->world;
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
		cu_ig = G->world;
		// cu_traces++;
	}
	cu_traces = cu_traces + 1.0f;
	// } while (cu_ig != world); // true if we hit a wall or hit nothing
	if (cu_ig != G->world) goto s791679;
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
	cu_lastent = G->trace_ent;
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
	G->trace_ent = cu_lastent;
	// if (cu_trace_debug) {
	if (G->cu_trace_debug != 0.0f)
	{
		// if (trace_ent)
		if (G->trace_ent)
		{
			// cu_dprint3("  entity: ", trace_ent.classname, "\n");
			qc::cu_dprint3(QSTR(75782, "  entity: "), QI(QF(E(G->trace_ent)->classname)), QSTR(53510, "\n"));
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
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:186
void cu_projectile_passthru_think ()
{
	QCPP_ENTERF(22047, 3);
	glm::vec3 v0, v1;
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 791837, F(OFS_RETURN));
	// self.velocity = self.cu_oldvelocity;
	QSETV3(G->self, fld::velocity, 791840, E(G->self)->cu_oldvelocity);
	// self.think = self.cu_think1;
	QSETI(G->self, fld::think, 791843, E(G->self)->cu_think1);
	// self.nextthink = self.cu_pain_finished;
	QSETF(G->self, fld::nextthink, 791846, E(G->self)->cu_pain_finished);
	// setorigin(self, self.origin + normalize(self.velocity) * 0.1);
	v0 = E(G->self)->origin;
	v1 = qbi::normalize(E(G->self)->velocity) * 0.100000001f;
	QBUILTIN(qb::setorigin, G->self, v0 + v1);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:210
void cu_projectile_toss_think ()
{
	QCPP_ENTERF(22048, 3);
	// if (time > self.cu_lifetime_finished)
	if (G->time > E(G->self)->cu_lifetime_finished)
	{
		// self.cu_th_die();
		QCALLD(E(G->self)->cu_th_die);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.velocity == cu_VEC_ORIGIN) // stopped on the ground
	if (qveq(E(G->self)->velocity, G->VEC_ORIGIN_))
	{
		// self.think = self.cu_th_die;
		QSETI(G->self, fld::think, 791867, E(G->self)->cu_th_die);
		// self.nextthink = self.cu_lifetime_finished;
		QSETF(G->self, fld::nextthink, 791870, E(G->self)->cu_lifetime_finished);
		// self.cu_th_die = cu_SUB_Null;
		QSETI(G->self, fld::cu_th_die, 791872, G->cu_SUB_Null);
		// self.cu_lifetime_finished = 0;
		QSETF(G->self, fld::cu_lifetime_finished, 791874, 0.0f);
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 791876, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 791882, F(OFS_RETURN));
	// self.cu_oldvelocity = self.velocity;
	QSETV3(G->self, fld::cu_oldvelocity, 791885, E(G->self)->velocity);
	// self.nextthink = time + 0.05; // 10hz is probably enough, but 20hz is surely twice as good
	QSETF(G->self, fld::nextthink, 791888, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:240
float cu_projectile_valid_passthru ()
{
	QCPP_ENTERF(22049, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.cu_type == "gib")
	if (QCPP_SEQ(E(G->self)->cu_type, QSTR(54301, "gib")))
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
			return QRET(E(G->other)->cu_notrace);
		}
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (other.deadflag == cu_DEAD_DYING || // corpses not yet on the ground
	// other.cu_notrace  ||     // specially marked (monsterclip)
	t1 = E(G->other)->cu_notrace;
	t0 = QI((E(G->other)->deadflag == G->TRUE_) || t1);
	if (!t0)
	{
		// cu_invis_miss_check(other,self.origin,self.velocity) ||
		F(OFS_RETURN) = qc::cu_invis_miss_check(G->other, E(G->self)->origin, E(G->self)->velocity);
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
		t1 = G->other == E(G->self)->cu_trueowner;
	}
	if (QF(t0) || t1)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_projectiles.qc:273
void cu_projectile_passthru ()
{
	QCPP_ENTERF(22050, 13);
	// self.owner = other;
	QSETI(G->self, fld::owner, 791925, G->other);
	// self.cu_think1 = self.think;
	QSETI(G->self, fld::cu_think1, 791928, E(G->self)->think);
	// self.cu_pain_finished = self.nextthink;
	QSETF(G->self, fld::cu_pain_finished, 791931, E(G->self)->nextthink);
	// self.think = cu_projectile_passthru_think;
	QSETI(G->self, fld::think, 791933, G->cu_projectile_passthru_think);
	// self.nextthink = time;
	QSETF(G->self, fld::nextthink, 791935, G->time);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:292
float cu_CheckProjectilePassthru ()
{
	QCPP_ENTERF(22051, 1);
	int t0;
	// if (!other) return cu_FALSE; // always collide with world
	if (!G->other)
	{
		return QRET(0.0f);
	}
	// if (other == self.owner) return cu_FALSE; // this actually shouldn't have been called, but: don't touch owner
	if (G->other == E(G->self)->owner)
	{
		return QRET(0.0f);
	}
	// if (other.classname == "func_void")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(75708, "func_void")))
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_projectile_valid_passthru())
	t0 = QI(qc::cu_projectile_valid_passthru() != 0.0f);
	if (t0)
	{
		// cu_projectile_passthru();
		qc::cu_projectile_passthru();
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_projectiles.qc:313
void cu_projectile_touch_null ()
{
	QCPP_ENTERF(22052, 1);
	// void() cu_projectile_touch_null = { cu_CheckProjectilePassthru(); }
	QCPP_CALL(791955, 0, qct::cu_CheckProjectilePassthru);
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:326
float cu_invis_miss_check (int cu_tgt, glm::vec3 cu_start, glm::vec3 cu_dir)
{
	QCPP_ENTERF(22053, 2);
	float cu_d, t0;
	glm::vec3 cu_p;
	// if (!cu_has_invis(cu_tgt))
	t0 = qc::cu_has_invis(cu_tgt);
	if (!QI(t0))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// vector cu_p = cu_CrossProduct('0 0 1', normalize(cu_dir));
	QSETV(OFS_RETURN, qbi::normalize(cu_dir));
	cu_p = qc::cu_CrossProduct(glm::vec3(0.0f, 0.0f, 1.0f), QV(OFS_RETURN));
	// float cu_d = (cu_start - cu_tgt.origin) * cu_p;
	cu_d = qdot(cu_start - E(cu_tgt)->origin, cu_p);
	// return (fabs(cu_d) >= 10);
	t0 = qbi::fabs(cu_d) >= 10.0f;
	return QRET(t0);
}

// copper/cu_projectiles.qc:361
int cu_launch_projectile (glm::vec3 cu_org, glm::vec3 cu_vel, int cu_cname)
{
	QCPP_ENTERF(22054, 1);
	int cu_prj;
	// cu_prj = spawn();
	cu_prj = QBUILTINI(qb::spawn);
	// cu_prj.owner = cu_prj.cu_trueowner = self;
	QSETI(cu_prj, fld::cu_trueowner, 791977, G->self);
	QSETI(cu_prj, fld::owner, 791979, G->self);
	// cu_prj.movetype = cu_MOVETYPE_FLYMISSILE;
	QSETF(cu_prj, fld::movetype, 791981, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// cu_prj.solid = cu_SOLID_BBOX;
	QSETF(cu_prj, fld::solid, 791983, G->VR_ATT_DAGGER_);
	// cu_prj.angles = vectoangles(cu_vel);
	QBUILTIN(qb::vectoangles, cu_vel);
	QSETV3(cu_prj, fld::angles, 791987, QV(OFS_RETURN));
	// cu_prj.cu_type = "spike";
	QSETI(cu_prj, fld::cu_type, 791989, QSTR(55218, "spike"));
	// cu_prj.touch = cu_projectile_touch_null;
	QSETI(cu_prj, fld::touch, 791991, G->cu_projectile_touch_null);
	// cu_prj.cu_th_die = cu_SUB_Remove;
	QSETI(cu_prj, fld::cu_th_die, 791993, G->cu_SUB_Remove);
	// cu_prj.think = cu_SUB_Remove;
	QSETI(cu_prj, fld::think, 791995, G->cu_SUB_Remove);
	// cu_prj.nextthink = time + 6;
	QSETF(cu_prj, fld::nextthink, 791998, G->time + 6.0f);
	// setsize (cu_prj, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	QBUILTIN(qb::setsize, cu_prj, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (cu_prj, cu_org);
	QBUILTIN(qb::setorigin, cu_prj, cu_org);
	// cu_prj.velocity = cu_prj.cu_oldvelocity = cu_vel;
	QSETV3(cu_prj, fld::cu_oldvelocity, 792007, cu_vel);
	QSETV3(cu_prj, fld::velocity, 792009, cu_vel);
	// cu_prj.classname = cu_cname;
	QSETI(cu_prj, fld::classname, 792011, cu_cname);
	// return cu_prj;
	return QRET(cu_prj);
}

// copper/cu_projectiles.qc:396
int cu_toss_projectile (glm::vec3 cu_org, glm::vec3 cu_vel, int cu_cname)
{
	QCPP_ENTERF(22055, 4);
	int cu_g;
	// cu_g = cu_launch_projectile(cu_org, cu_vel, cu_cname);
	cu_g = qc::cu_launch_projectile(cu_org, cu_vel, cu_cname);
	// cu_g.movetype = cu_MOVETYPE_BOUNCE;
	QSETF(cu_g, fld::movetype, 792019, G->MOVETYPE_BOUNCE_);
	// cu_g.cu_type = "grenade";
	QSETI(cu_g, fld::cu_type, 792021, QSTR(53559, "grenade"));
	// cu_g.think = cu_projectile_toss_think;
	QSETI(cu_g, fld::think, 792023, G->cu_projectile_toss_think);
	// cu_g.nextthink = time;
	QSETF(cu_g, fld::nextthink, 792025, G->time);
	// cu_g.touch = cu_projectile_touch_null;
	QSETI(cu_g, fld::touch, 792027, G->cu_projectile_touch_null);
	// cu_g.cu_th_die = cu_SUB_Remove;
	QSETI(cu_g, fld::cu_th_die, 792029, G->cu_SUB_Remove);
	// cu_g.cu_lifetime_finished = time + 6;
	QSETF(cu_g, fld::cu_lifetime_finished, 792032, G->time + 6.0f);
	// return cu_g;
	return QRET(cu_g);
}

// copper/cu_projectiles.qc:424
int cu_launch_nail (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(22056, 4);
	int cu_spike;
	// cu_spike = cu_launch_projectile(cu_org, cu_vel, "spike");
	cu_spike = qc::cu_launch_projectile(cu_org, cu_vel, QSTR(55218, "spike"));
	// cu_spike.touch = cu_spike_touch;
	QSETI(cu_spike, fld::touch, 792040, G->cu_spike_touch);
	// cu_SUB_ChangeModel (cu_spike, "progs/spike.mdl");
	qc::cu_SUB_ChangeModel(cu_spike, QSTR(57017, "progs/spike.mdl"));
	// cu_spike.dmg = 9;
	QSETF(cu_spike, fld::dmg, 792045, 9.0f);
	// return cu_spike;
	return QRET(cu_spike);
}

// copper/cu_projectiles.qc:443
int cu_launch_laser (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(22057, 4);
	int cu_spike;
	// cu_spike = cu_launch_projectile(cu_org, cu_vel, "laser");
	cu_spike = qc::cu_launch_projectile(cu_org, cu_vel, QSTR(55220, "laser"));
	// cu_spike.touch = cu_spike_touch;
	QSETI(cu_spike, fld::touch, 792053, G->cu_spike_touch);
	// cu_spike.effects = cu_EF_DIMLIGHT;
	QSETF(cu_spike, fld::effects, 792055, G->FL_CLIENT_);
	// cu_spike.movetype = cu_MOVETYPE_FLY; // enforcer lasers aren't FLYMISSILE in id106
	QSETF(cu_spike, fld::movetype, 792057, G->AID_LAVA_NAILS_);
	// cu_SUB_ChangeModel (cu_spike, "progs/laser.mdl");
	qc::cu_SUB_ChangeModel(cu_spike, QSTR(55587, "progs/laser.mdl"));
	// cu_spike.dmg = 12;
	QSETF(cu_spike, fld::dmg, 792062, 12.0f);
	// return cu_spike;
	return QRET(cu_spike);
}

// copper/cu_projectiles.qc:466
int cu_launch_rocket (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(22058, 4);
	int cu_missile;
	// cu_missile = cu_launch_projectile(cu_org, cu_vel, "rocket"); // FLYMISSILE
	cu_missile = qc::cu_launch_projectile(cu_org, cu_vel, QSTR(53558, "rocket"));
	// cu_missile.dmg = 100;
	QSETF(cu_missile, fld::dmg, 792070, 100.0f);
	// cu_missile.touch = cu_T_MissileTouch;
	QSETI(cu_missile, fld::touch, 792072, G->cu_T_MissileTouch);
	// cu_missile.cu_type = "missile";
	QSETI(cu_missile, fld::cu_type, 792074, QSTR(55215, "missile"));
	// cu_SUB_ChangeModel (cu_missile, "progs/missile.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(56739, "progs/missile.mdl"));
	// return cu_missile;
	return QRET(cu_missile);
}

// copper/cu_projectiles.qc:486
int cu_launch_lavamissile (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(22059, 3);
	int cu_missile;
	// cu_missile = cu_launch_rocket(cu_org, cu_vel); // FLYMISSILE
	cu_missile = qc::cu_launch_rocket(cu_org, cu_vel);
	// cu_missile.classname = "lavaball";
	QSETI(cu_missile, fld::classname, 792084, QSTR(56733, "lavaball"));
	// cu_missile.avelocity = '200 200 200';
	QSETV3(cu_missile, fld::avelocity, 792086, glm::vec3(200.0f, 200.0f, 200.0f));
	// cu_SUB_ChangeModel (cu_missile, "progs/lavaball.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(56721, "progs/lavaball.mdl"));
	// return cu_missile;
	return QRET(cu_missile);
}

// copper/cu_projectiles.qc:504
int cu_launch_grenade (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(22060, 4);
	int cu_grenade;
	// cu_grenade = cu_toss_projectile(cu_org, cu_vel, "grenade");
	cu_grenade = qc::cu_toss_projectile(cu_org, cu_vel, QSTR(53559, "grenade"));
	// cu_grenade.cu_lifetime_finished = time + 2.5;
	QSETF(cu_grenade, fld::cu_lifetime_finished, 792098, G->time + 2.5f);
	// cu_grenade.avelocity = '300 300 300';
	QSETV3(cu_grenade, fld::avelocity, 792100, glm::vec3(300.0f, 300.0f, 300.0f));
	// cu_SUB_ChangeModel (cu_grenade, "progs/grenade.mdl");
	qc::cu_SUB_ChangeModel(cu_grenade, QSTR(54214, "progs/grenade.mdl"));
	// return cu_grenade;
	return QRET(cu_grenade);
}

// copper/cu_projectiles.qc:523
void cu_GrenadeHandlePhysics ()
{
	QCPP_ENTERF(22061, 3);
	float cu_dot, t2;
	glm::vec3 cu_horiz_vel, cu_horiz_normal;
	// if (self.count == cu_framecount) {
	if (E(G->self)->count == G->cu_framecount)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 792109, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.velocity_z > 0) {
	if (E(G->self)->velocity.z > 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.velocity == '0 0 0') {
	if (qveq(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.origin + self.velocity,
	// self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + E(G->self)->velocity, 1.0f, G->self);
	// if (trace_ent != other || trace_plane_normal_z <= 0) {
	if ((G->trace_ent != G->other) || (G->trace_plane_normal.z <= 0.0f))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_horiz_vel = self.velocity;
	cu_horiz_vel = E(G->self)->velocity;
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
		QCPP_LEAVE(); return;
	}
	// } else if (trace_plane_normal_z < 2*vlen(cu_horiz_normal)) {
	t2 = 2.0f * qbi::vlen(cu_horiz_normal);
	if (G->trace_plane_normal.z < t2)
	{
		// cu_GrenadeForceBounce(trace_plane_normal);
		qc::cu_GrenadeForceBounce(G->trace_plane_normal);
	}
	// };
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:568
void cu_GrenadeForceBounceThink ()
{
	QCPP_ENTERF(22062, 3);
	// if (time >= self.pausetime) {
	if (G->time >= E(G->self)->pausetime)
	{
		// self.cu_think1();
		QCALLD(E(G->self)->cu_think1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = self.cu_think1;
	QSETI(G->self, fld::think, 792158, E(G->self)->cu_think1);
	// self.nextthink = self.pausetime;
	QSETF(G->self, fld::nextthink, 792161, E(G->self)->pausetime);
	// self.velocity = self.pos1;
	QSETV3(G->self, fld::velocity, 792164, E(G->self)->pos1);
	// self.avelocity = '300 300 300';
	QSETV3(G->self, fld::avelocity, 792166, glm::vec3(300.0f, 300.0f, 300.0f));
	// self.flags = self.flags & (-1 - cu_FL_ONGROUND);
	QSETF(G->self, fld::flags, 792170, (float)((int)E(G->self)->flags & (int)-513.0f));
	// self.count = cu_framecount;
	QSETF(G->self, fld::count, 792172, G->cu_framecount);
	// };
	QCPP_LEAVE(); return;
}

// copper/cu_projectiles.qc:582
void cu_GrenadeForceBounce (glm::vec3 cu_normal)
{
	QCPP_ENTERF(22063, 5);
	// self.velocity = cu_reflect(-self.velocity, cu_normal, 2-cu_GRENADE_BACKOFF);
	QSETV(OFS_RETURN, qc::cu_reflect(glm::vec3(0.0f, 0.0f, 0.0f) - E(G->self)->velocity, cu_normal, 0.5f));
	QSETV3(G->self, fld::velocity, 792180, QV(OFS_RETURN));
	// self.pos1 = self.velocity;
	QSETV3(G->self, fld::pos1, 792183, E(G->self)->velocity);
	// self.cu_think1 = self.think;
	QSETI(G->self, fld::cu_think1, 792186, E(G->self)->think);
	// self.pausetime = self.nextthink;
	QSETF(G->self, fld::pausetime, 792189, E(G->self)->nextthink);
	// self.think = cu_GrenadeForceBounceThink;
	QSETI(G->self, fld::think, 792191, G->cu_GrenadeForceBounceThink);
	// self.nextthink = time;
	QSETF(G->self, fld::nextthink, 792193, G->time);
	// };
	QCPP_LEAVE(); return;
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
