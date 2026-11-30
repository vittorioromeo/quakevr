// cu_ai.cpp -- the game code of QuakeC's copper/cu_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_oldenemy = 4289;
constexpr int enemy = 75;
constexpr int goalentity = 88;
constexpr int cu_search_time = 4292;
constexpr int cu_show_hostile = 4307;
constexpr int cu_attack_finished = 4290;
constexpr int cu_cnt = 4334;
constexpr int think = 44;
constexpr int cu_walkframe = 4294;
constexpr int nextthink = 46;
constexpr int cu_attack_state = 4293;
constexpr int ideal_yaw = 85;
constexpr int cu_dmgtime = 4336;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int movedir = 96;
constexpr int button0 = 65;
constexpr int button1 = 66;
constexpr int button2 = 67;
constexpr int oldorigin = 13;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int targetname = 91;
constexpr int pausetime = 515;
constexpr int wait = 511;
constexpr int touch = 42;
constexpr int classname = 28;
constexpr int cu_lifetime_finished = 4342;
constexpr int cu_customflags = 4335;
constexpr int height = 536;
constexpr int frags = 49;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoyaw = 12;
constexpr int nextent = 41;
constexpr int checkclient = 16;
constexpr int error = 9;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int ChangeYaw = 43;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int movetogoal = 45;
constexpr int walkmove = 29;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_ai.qc:24
glm::vec3 cu_eyeline (int cu_targ)
{
	QCPP_ENTERF(21869, 8);
	glm::vec3 cu_spot1, cu_spot2;
	// cu_spot1 = self.origin + self.view_ofs;
	cu_spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// cu_spot2 = cu_targ.origin + cu_targ.view_ofs;
	cu_spot2 = E(cu_targ)->origin + E(cu_targ)->view_ofs;
	// return (cu_spot2 - cu_spot1);
	return QRET(cu_spot2 - cu_spot1);
}

// copper/cu_ai.qc:40
float cu_range (int cu_targ)
{
	QCPP_ENTERF(21870, 3);
	float cu_r;
	glm::vec3 cu_d;
	bool t0;
	// if (cu_EntitiesTouching(self, cu_targ)) // always melee someone standing on your head
	t0 = qc::cu_EntitiesTouching(G->self, cu_targ) != 0.0f;
	if (t0)
	{
		// return cu_RANGE_MELEE;
		return QRET(0.0f);
	}
	// cu_d = cu_eyeline(cu_targ);
	cu_d = qc::cu_eyeline(cu_targ);
	// cu_r = vlen(cu_d);
	cu_r = qbi::vlen(cu_d);
	// if (cu_r < 120)
	if (cu_r < 120.0f)
	{
		// return cu_RANGE_MELEE;
		return QRET(0.0f);
	}
	// if (cu_r < 500)
	if (cu_r < 500.0f)
	{
		// return cu_RANGE_NEAR;
		return QRET(G->TRUE_);
	}
	// if (cu_r < 900)
	if (cu_r < 900.0f)
	{
		// return cu_RANGE_MID;
		return QRET(G->VR_ATT_DAGGER_);
	}
	// if (cu_r < 1250)
	if (cu_r < 1250.0f)
	{
		// return cu_RANGE_FAR;
		return QRET(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// return cu_RANGE_TOOFAR;
	return QRET(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// copper/cu_ai.qc:71
float cu_visible (int cu_targ)
{
	QCPP_ENTERF(21871, 11);
	glm::vec3 cu_spot1, cu_spot2;
	// cu_spot1 = self.origin + self.view_ofs;
	cu_spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// cu_spot2 = cu_targ.origin + cu_targ.view_ofs;
	cu_spot2 = E(cu_targ)->origin + E(cu_targ)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_NOMONSTERS|cu_TRACE_WATER); // see through other monsters
	qc::cu_traceline2(cu_spot1, cu_spot2, G->self, 3.0f);
	// if (trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return cu_FALSE;   // sight line crossed contents
		return QRET(0.0f);
	}
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_ai.qc:95
float cu_infront (int cu_targ)
{
	QCPP_ENTERF(21872, 4);
	float cu_dot;
	glm::vec3 cu_vec;
	// if (self.cu_customflags & cu_CFL_OMNIVISION)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_vec = normalize (cu_targ.origin - self.origin);
	cu_vec = qbi::normalize(E(cu_targ)->origin - E(G->self)->origin);
	// cu_dot = cu_vec * v_forward;
	cu_dot = qdot(cu_vec, G->v_forward);
	// if ( cu_dot > 0.3)
	if (cu_dot > 0.300000012f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_ai.qc:124
float cu_z_overlap (int cu_targ)
{
	QCPP_ENTERF(21873, 4);
	float t0, t1;
	// return (self.absmin_z < cu_targ.absmax_z && cu_targ.absmin_z < self.absmax_z);
	t1 = E(cu_targ)->absmax.z;
	t0 = E(G->self)->absmin.z < t1;
	if (QI(t0))
	{
		t1 = E(cu_targ)->absmin.z < E(G->self)->absmax.z;
	}
	return QRET(t0 && t1);
}

// copper/cu_ai.qc:137
glm::vec3 cu_enemy_vispos ()
{
	QCPP_ENTERF(21874, 2);
	float cu_hadjust, t2;
	int t3 = I(87872); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir, cu_visOrg, v0;
	// if (!cu_has_invis(self.enemy) || self.classname == "monster_dog" )
	t2 = !qc::cu_has_invis(QI(QF(E(G->self)->enemy)));
	if (!QI(t2))
	{
		t3 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53519, "monster_dog")));
	}
	if (t2 || QF(t3))
	{
		// return self.enemy.origin;
		return QRET(E(E(G->self)->enemy)->origin);
	}
	// if ( time < self.cu_dmgtime + 1 ) // shooting right at a monster gives you away for a moment
	if (G->time < (E(G->self)->cu_dmgtime + 1.0f))
	{
		// return self.enemy.origin;
		return QRET(E(E(G->self)->enemy)->origin);
	}
	// cu_dir = self.enemy.origin - self.origin;
	cu_dir = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// cu_visOrg = cu_SinCos(time * 121 - self.origin_x - self.origin_y) * (vlen(cu_dir) * 0.8 - 64);// * 0.4 + 64);
	t2 = (G->time * 121.0f) - E(G->self)->origin.x;
	QSETV(OFS_RETURN, qc::cu_SinCos(t2 - E(G->self)->origin.y));
	v0 = QV(OFS_RETURN);
	t2 = qbi::vlen(cu_dir) * 0.800000012f;
	cu_visOrg = v0 * (t2 - 64.0f);
	// cu_hadjust = normalize(cu_dir) * normalize(cu_visOrg);
	QSETV(OFS_RETURN, qbi::normalize(cu_dir));
	v0 = QV(OFS_RETURN);
	cu_hadjust = qdot(v0, qbi::normalize(cu_visOrg));
	// cu_visOrg_z = cu_dir_z * cu_hadjust * 0.5;
	cu_visOrg.z = (cu_dir.z * cu_hadjust) * 0.5f;
	// cu_visOrg += self.enemy.origin;
	cu_visOrg = cu_visOrg + E(E(G->self)->enemy)->origin;
	// return cu_visOrg;
	return QRET(cu_visOrg);
}

// copper/cu_ai.qc:167
float cu_alive (int cu_e)
{
	QCPP_ENTERF(21875, 3);
	// if (cu_e.health <= 0) return cu_FALSE;
	if (E(cu_e)->health <= 0.0f)
	{
		return QRET(0.0f);
	}
	// if (cu_e.cu_customflags & (cu_CFL_KNOCKEDDOWN)) return cu_FALSE;
	if ((float)((int)E(cu_e)->cu_customflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		return QRET(0.0f);
	}
	// if (cu_e.deadflag) return cu_FALSE;
	if (E(cu_e)->deadflag != 0.0f)
	{
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:182
float cu_enemy_yaw ()
{
	QCPP_ENTERF(21876, 2);
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return self.ideal_yaw;
		return QRET(E(G->self)->ideal_yaw);
	}
	// return vectoyaw(cu_enemy_vispos() - self.origin);
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	return QRET(QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin));
}

// copper/cu_ai.qc:195
float cu_FacingIdeal ()
{
	QCPP_ENTERF(21877, 3);
	float t0;
	// return (cu_angledif(self.angles_y,self.ideal_yaw) < 45);
	t0 = qc::cu_angledif(E(G->self)->angles.y, E(G->self)->ideal_yaw) < 45.0f;
	return QRET(t0);
}

// copper/cu_ai.qc:207
glm::vec3 cu_enemy_aim_vertical ()
{
	QCPP_ENTERF(21878, 8);
	float cu_up;
	glm::vec3 cu_dir;
	// float cu_up = self.enemy.maxs_z * 1.6;
	cu_up = E(E(G->self)->enemy)->maxs.z * 1.60000002f;
	// vector cu_dir = normalize(self.enemy.origin - self.origin);
	cu_dir = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// cu_up *= cu_max(0, cu_dir_z);
	cu_up = cu_up * qc::cu_max(0.0f, cu_dir.z);
	// return cu_Vector(0,0,cu_up);
	return QRET(qc::cu_Vector(0.0f, 0.0f, cu_up));
}

// copper/cu_ai.qc:228
glm::vec3 cu_LeadTarget (glm::vec3 cu_source, float cu_misvel, float cu_degree)
{
	QCPP_ENTERF(21879, 1);
	float t2 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 cu_vel, cu_lead_offset, cu_evel;
	// cu_vel = cu_enemy_vispos() - cu_source;
	cu_vel = qc::cu_enemy_vispos() - cu_source;
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		// return cu_vel;
		return QRET(cu_vel);
	}
	// cu_evel = self.enemy.velocity;
	cu_evel = E(E(G->self)->enemy)->velocity;
	// if( !(self.enemy.flags & cu_FL_ONGROUND) && fabs(cu_evel_z) < 275 )
	t0 = !(float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_ONGROUND_);
	if (QI(t0))
	{
		t2 = qbi::fabs(cu_evel.z) < 275.0f;
	}
	if (t0 && t2)
	{
		// cu_evel_z = 0; // ignore if the player is jumping around
		cu_evel.z = 0.0f;
	}
	// cu_lead_offset = (vlen(cu_vel) / cu_misvel) * cu_evel * cu_degree;
	t0 = qbi::vlen(cu_vel) / cu_misvel;
	cu_lead_offset = (t0 * cu_evel) * cu_degree;
	// return cu_vel + cu_lead_offset;
	return QRET(cu_vel + cu_lead_offset);
}

// copper/cu_ai.qc:245
glm::vec3 cu_LeadTargetBySkill (glm::vec3 cu_source, float cu_misvel)
{
	QCPP_ENTERF(21880, 4);
	// return cu_LeadTarget(cu_source, cu_misvel, cu_min(0.5, cu_skill * 0.25));
	F(OFS_RETURN) = qc::cu_min(0.5f, G->cu_skill * 0.25f);
	return QRET(qc::cu_LeadTarget(cu_source, cu_misvel, F(OFS_RETURN)));
}

// copper/cu_ai.qc:275
float cu_enemy_priority (int cu_targ)
{
	QCPP_ENTERF(21881, 2);
	float cu_r, cu_d, cu_p, t1;
	glm::vec3 cu_vec;
	// cu_r = cu_RANGE_TOOFAR - cu_range(cu_targ); // melee = 4, near = 3 ...
	F(OFS_RETURN) = qc::cu_range(cu_targ);
	cu_r = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ - F(OFS_RETURN);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_vec = cu_targ.origin - self.origin;
	cu_vec = E(cu_targ)->origin - E(G->self)->origin;
	// cu_vec_z *= 2;
	cu_vec.z = cu_vec.z * 2.0f;
	// cu_vec = normalize(cu_vec);
	cu_vec = qbi::normalize(cu_vec);
	// cu_d = (cu_vec * v_forward + 2) / 2; // 0.5=behind, 1.5=dead ahead
	cu_d = (qdot(cu_vec, G->v_forward) + 2.0f) / 2.0f;
	// cu_p = cu_r * cu_d;
	cu_p = cu_r * cu_d;
	// if (!cu_visible(cu_targ))
	t1 = qc::cu_visible(cu_targ);
	if (!QI(t1))
	{
		// cu_p *= 0.5; // no LOS
		cu_p = cu_p * 0.5f;
	}
	// if (cu_has_invis(cu_targ))
	t1 = qc::cu_has_invis(cu_targ) != 0.0f;
	if (QI(t1))
	{
		// cu_p *= 0.25; // under the radar
		cu_p = cu_p * 0.25f;
	}
	// if (cu_has_quad(cu_targ))
	t1 = qc::cu_has_quad(cu_targ) != 0.0f;
	if (QI(t1))
	{
		// cu_p *= 4;  // way over the radar
		cu_p = cu_p * 4.0f;
	}
	// return cu_p;
	return QRET(cu_p);
}

// copper/cu_ai.qc:321
float cu_ReprioritizeEnemy ()
{
	QCPP_ENTERF(21882, 4);
	float cu_priority, cu_bestp;
	int cu_pl, cu_best, t0;
	// if (self.enemy.classname != "player") return cu_FALSE;
	if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
	{
		return QRET(0.0f);
	}
	// cu_bestp = -1;
	cu_bestp = -1.0f;
	// cu_best = world;
	cu_best = G->world;
	// cu_pl = nextent(world);
	cu_pl = QBUILTINI(qb::nextent, G->world);
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		QCPP_LOOP(4);
		t0 = QI((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f);
		if (!t0) break;
		// if (cu_FilterTarget(cu_pl))
		t0 = QI(qc::cu_FilterTarget(cu_pl) != 0.0f);
		if (t0)
		{
			// cu_priority = cu_enemy_priority(cu_pl);
			cu_priority = qc::cu_enemy_priority(cu_pl);
			// if (cu_priority > cu_bestp)
			if (cu_priority > cu_bestp)
			{
				// cu_bestp = cu_priority;
				cu_bestp = cu_priority;
				// cu_best = cu_pl;
				cu_best = cu_pl;
			}
			// cu_pl = nextent(cu_pl);
		}
		cu_pl = QBUILTINI(qb::nextent, cu_pl);
	}
	// }
	// if (cu_best && cu_best != self.enemy)
	if (cu_best)
	{
		t0 = QI(cu_best != E(G->self)->enemy);
	}
	if (QF(cu_best) && QF(t0))
	{
		// self.cu_oldenemy = self.enemy;
		QSETI(G->self, fld::cu_oldenemy, 785188, E(G->self)->enemy);
		// self.enemy = cu_best;
		QSETI(G->self, fld::enemy, 785190, cu_best);
		// self.goalentity = cu_best;
		QSETI(G->self, fld::goalentity, 785192, cu_best);
		// self.cu_search_time = time + 1;
		QSETF(G->self, fld::cu_search_time, 785195, G->time + 1.0f);
		// cu_sight_entity = self;
		G->cu_sight_entity = G->self;
		// cu_sight_entity_time = time;
		G->cu_sight_entity_time = G->time;
		// self.cu_show_hostile = time + 1;
		QSETF(G->self, fld::cu_show_hostile, 785200, G->time + 1.0f);
		// cu_ai_attack_finished(1);
		qc::cu_ai_attack_finished(1.0f);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_ai.qc:371
float cu_CheckClearAttack ()
{
	QCPP_ENTERF(21883, 5);
	float t1;
	int t0;
	glm::vec3 cu_spot1, cu_spot2;
	// if (self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO) || self.enemy.deadflag == cu_DEAD_SPECTATING)
	t0 = QI((float)((int)E(E(G->self)->enemy)->cu_customflags & (int)2112.0f));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = E(E(G->self)->enemy)->deadflag == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_has_invis(self.enemy))
	t0 = QI(qc::cu_has_invis(QI(QF(E(G->self)->enemy))) != 0.0f);
	if (t0)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_spot1 = self.origin + self.view_ofs;
	cu_spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// cu_spot2 = cu_enemy_vispos() + self.enemy.view_ofs;
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	cu_spot2 = QV(OFS_RETURN) + E(E(G->self)->enemy)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_WATER);
	qc::cu_traceline2(cu_spot1, cu_spot2, G->self, G->VR_ATT_DAGGER_);
	// if (trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return cu_FALSE; // sight line crossed contents
		return QRET(0.0f);
	}
	// if (trace_ent != self.enemy)
	if (G->trace_ent != E(G->self)->enemy)
	{
		// if (trace_ent.classname == "player")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53483, "player")))
		{
			// return cu_TRUE; // go ahead and hit a player
			return QRET(G->TRUE_);
		}
		// return cu_FALSE; // don't have a clear shot
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:408
void cu_ai_attack_finished (float cu_t)
{
	QCPP_ENTERF(21884, 4);
	// self.cu_attack_finished = time + cu_t;
	QSETF(G->self, fld::cu_attack_finished, 785248, G->time + cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:420
void cu_ai_check_refire (int cu_th)
{
	QCPP_ENTERF(21885, 2);
	float cu_r, t0;
	// if (cu_skill != 3)
	if (G->cu_skill != 3.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_alive(self.enemy))
	t0 = qc::cu_alive(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		// return; // let the ring buy breathing room on nightmare
		QCPP_LEAVE(); return;
	}
	// cu_enemy_range == cu_range(self.enemy);
	F(OFS_RETURN) = qc::cu_range(QI(QF(E(G->self)->enemy)));
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// self.cu_attack_finished = 0;
		QSETF(G->self, fld::cu_attack_finished, 785269, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (cu_enemy_range >= cu_RANGE_FAR)
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_CheckClearAttack())
	t0 = qc::cu_CheckClearAttack();
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float cu_r = random() * 4;
	cu_r = qbi::random() * 4.0f;
	// if ( cu_r > self.cu_cnt + 0.5 )
	if (cu_r > (E(G->self)->cu_cnt + 0.5f))
	{
		// self.cu_cnt += 1;
		QSETF(G->self, fld::cu_cnt, 785287, E(G->self)->cu_cnt + 1.0f);
		// self.think = cu_th;
		QSETI(G->self, fld::think, 785289, cu_th);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_cnt = 0;
	QSETF(G->self, fld::cu_cnt, 785292, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:453
void cu_nmspeed (float cu_rate)
{
	QCPP_ENTERF(21886, 2);
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// self.cu_walkframe = cu_rate;
		QSETF(G->self, fld::cu_walkframe, 785297, cu_rate);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_walkframe = 0.1;
	QSETF(G->self, fld::cu_walkframe, 785300, 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:460
void cu_nmfast ()
{
	QCPP_ENTERF(21887, 3);
	// if (self.health > 0 && self.nextthink > 0)
	if (E(G->self)->health > 0.0f && E(G->self)->nextthink > 0.0f)
	{
		// self.nextthink = time + self.cu_walkframe;
		QSETF(G->self, fld::nextthink, 785312, G->time + E(G->self)->cu_walkframe);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:474
float cu_CheckAttack ()
{
	QCPP_ENTERF(21888, 1);
	float cu_chance = F(77324); // (read before written on a path: the VM's slot)
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	bool t2;
	// if (!cu_CheckClearAttack()) return cu_FALSE;
	t0 = qc::cu_CheckClearAttack();
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if ((cu_enemy_range == cu_RANGE_MELEE  && cu_z_overlap(self.enemy)) ||
	t0 = G->cu_enemy_range == G->cVR_OffHand && qc::cu_z_overlap(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		// (cu_has_invis(self.enemy) && random() < 0.1) ) // wave arms randomly now and then if target is invisible
		t1 = qc::cu_has_invis(QI(QF(E(G->self)->enemy)));
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = qbi::random() < 0.100000001f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// if (self.cu_th_melee)
		if (E(G->self)->cu_th_melee)
		{
			// self.cu_attack_state = cu_AS_MELEE;
			QSETF(G->self, fld::cu_attack_state, 785337, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return QRET(G->TRUE_);
		}
		// if (!self.cu_th_missile) return cu_FALSE;
	}
	if (!E(G->self)->cu_th_missile)
	{
		return QRET(0.0f);
	}
	// if (cu_enemy_range >= cu_RANGE_FAR) return cu_FALSE;
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(0.0f);
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// self.cu_attack_finished = 0;
		QSETF(G->self, fld::cu_attack_finished, 785349, 0.0f);
	}
	// if (time < self.cu_attack_finished) return cu_FALSE; // after melee check
	if (G->time < E(G->self)->cu_attack_finished)
	{
		return QRET(0.0f);
	}
	// if (cu_enemy_range == cu_RANGE_NEAR)
	if (G->cu_enemy_range == G->TRUE_)
	{
		// if (self.cu_th_melee)
		if (E(G->self)->cu_th_melee)
		{
			// cu_chance = 0.2;
			cu_chance = 0.200000003f;
			// else
			// cu_chance = 0.4;
		}
		else
		{
			cu_chance = 0.400000006f;
			// else if (cu_enemy_range == cu_RANGE_MID)
		}
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.cu_th_melee)
		if (E(G->self)->cu_th_melee)
		{
			// cu_chance = 0.05;
			cu_chance = 0.0500000007f;
			// else
			// cu_chance = 0.1;
		}
		else
		{
			cu_chance = 0.100000001f;
			// else if (cu_enemy_range >= cu_RANGE_FAR)
		}
	}
	else if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// cu_chance = 0;
		cu_chance = 0.0f;
	}
	// if (random() < cu_chance)
	t0 = qbi::random() < cu_chance;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		QSETF(G->self, fld::cu_attack_state, 785377, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// cu_ai_attack_finished (2*random());
		qc::cu_ai_attack_finished(2.0f * qbi::random());
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_ai.qc:535
void cu_HuntTarget ()
{
	QCPP_ENTERF(21889, 4);
	int t0, t1;
	// self.goalentity = self.enemy;
	QSETI(G->self, fld::goalentity, 785385, E(G->self)->enemy);
	// self.ideal_yaw = cu_enemy_yaw();
	F(OFS_RETURN) = qc::cu_enemy_yaw();
	QSETF(G->self, fld::ideal_yaw, 785388, F(OFS_RETURN));
	// self.think = self.cu_th_run;
	QSETI(G->self, fld::think, 785391, E(G->self)->cu_th_run);
	// self.nextthink = time + 0.05;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 785394);
	QCPP_STOREP(t1, QI(G->time + 0.0500000007f));
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// if (self.classname == "monster_tarbaby" || self.classname == "monster_army")
		t0 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53521, "monster_tarbaby")));
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53651, "monster_army")));
		}
		if (QF(t0) || QF(t1))
		{
			// cu_ai_attack_finished(0.3);
			qc::cu_ai_attack_finished(0.300000012f);
			// else
			goto s785413;
		}
		// cu_ai_attack_finished(0.7);
		qc::cu_ai_attack_finished(0.699999988f);
		// }
		QCPP_LEAVE(); return;
	}
	// else cu_ai_attack_finished (1);
	qc::cu_ai_attack_finished(1.0f);
	// }
s785413:
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:553
void cu_SightSound ()
{
	QCPP_ENTERF(21890, 3);
	float cu_rsnd;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.classname == "monster_ogre" )
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53624, "monster_ogre")))
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogwake.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53628, "ogre/ogwake.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_knight" || self.classname == "monster_axegrunt")
	t0 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53524, "monster_knight")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(75684, "monster_axegrunt")));
	}
	if (QF(t0) || QF(t1))
	{
		// sound (self, cu_CHAN_VOICE, "knight/ksight.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53629, "knight/ksight.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_shambler")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53630, "monster_shambler")))
	{
		// sound (self, cu_CHAN_VOICE, "shambler/ssight.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53631, "shambler/ssight.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_demon1")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53520, "monster_demon1")))
	{
		// sound (self, cu_CHAN_VOICE, "demon/sight2.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53632, "demon/sight2.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_wizard")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53633, "monster_wizard")))
	{
		// sound (self, cu_CHAN_VOICE, "wizard/wsight.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53634, "wizard/wsight.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_zombie")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53635, "monster_zombie")))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_dog")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53519, "monster_dog")))
	{
		// sound (self, cu_CHAN_VOICE, "dog/dsight.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53637, "dog/dsight.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_hell_knight" )
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53638, "monster_hell_knight")))
	{
		// sound (self, cu_CHAN_VOICE, "hknight/sight1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53639, "hknight/sight1.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_tarbaby")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53521, "monster_tarbaby")))
	{
		// sound (self, cu_CHAN_VOICE, "blob/sight1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53641, "blob/sight1.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_enforcer")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53646, "monster_enforcer")))
	{
		// cu_rsnd = random();
		cu_rsnd = qbi::random();
		// if (cu_rsnd < 0.25)
		if (cu_rsnd < 0.25f)
		{
			// sound (self, cu_CHAN_VOICE, "enforcer/sight1.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53647, "enforcer/sight1.wav"), 1.0f, G->TRUE_);
			// else if (cu_rsnd < 0.5)
			goto s785566;
		}
		if (cu_rsnd < 0.5f)
		{
			// sound (self, cu_CHAN_VOICE, "enforcer/sight2.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53648, "enforcer/sight2.wav"), 1.0f, G->TRUE_);
			// else if (cu_rsnd < 0.75)
			goto s785566;
		}
		if (cu_rsnd < 0.75f)
		{
			// sound (self, cu_CHAN_VOICE, "enforcer/sight3.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53649, "enforcer/sight3.wav"), 1.0f, G->TRUE_);
			// else
			goto s785566;
		}
		// sound (self, cu_CHAN_VOICE, "enforcer/sight4.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53650, "enforcer/sight4.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_army")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53651, "monster_army")))
	{
		// sound (self, cu_CHAN_VOICE, "soldier/sight1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53652, "soldier/sight1.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.classname == "monster_shalrath")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53653, "monster_shalrath")))
	{
		// sound (self, cu_CHAN_VOICE, "shalrath/sight.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53654, "shalrath/sight.wav"), 1.0f, G->TRUE_);
	}
	// }
s785566:
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:592
void cu_FoundTarget ()
{
	QCPP_ENTERF(21891, 2);
	float t0;
	int t1;
	// while(!cu_alive(self.enemy))
	for (;;)
	{
		QCPP_LOOP(2);
		t0 = qc::cu_alive(QI(QF(E(G->self)->enemy)));
		if (QI(t0)) goto s785589;
		// if (self.cu_oldenemy && cu_alive(self.cu_oldenemy))
		t0 = QF(E(G->self)->cu_oldenemy);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::cu_alive(QI(QF(E(G->self)->cu_oldenemy)));
		}
		if (!(t0 && F(OFS_RETURN))) break;
		// self.enemy = self.cu_oldenemy;
		QSETI(G->self, fld::enemy, 785578, E(G->self)->cu_oldenemy);
		// self.cu_oldenemy = world;
		QSETI(G->self, fld::cu_oldenemy, 785580, G->world);
	}
	// else
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 785583, G->world);
	// self.cu_th_stand();
	QCALLD(E(G->self)->cu_th_stand);
	// return;
	QCPP_LEAVE(); return;
	// cu_monster_alt_use(cu_TRUE, cu_FALSE, cu_FALSE, cu_FALSE); // fire wake target if applicable
s785589:
	qc::cu_monster_alt_use(G->TRUE_, G->cVR_OffHand, G->cVR_OffHand, G->cVR_OffHand);
	// if (self.enemy.classname == "player")
	if (QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player")))
	{
		// cu_sight_entity = self;
		G->cu_sight_entity = G->self;
		// cu_sight_entity_time = time;
		G->cu_sight_entity_time = G->time;
	}
	// self.cu_show_hostile = time + 1; // wake up other monsters
	QSETF(G->self, fld::cu_show_hostile, 785601, G->time + 1.0f);
	// self.cu_dmgtime = time + 1;  // aggro timer
	QSETF(G->self, fld::cu_dmgtime, 785604, G->time + 1.0f);
	// self.cu_search_time = time + 3; // aggro timer
	t1 = QCPP_ADDRESS(G->self, fld::cu_search_time, 785607);
	QCPP_STOREP(t1, QI(G->time + 3.0f));
	// cu_SightSound ();
	qc::cu_SightSound();
	// if (self.movetype == cu_MOVETYPE_STEP && self.movedir != '0 0 0')
	t0 = E(G->self)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = QI(qvne(E(G->self)->movedir, glm::vec3(0.0f, 0.0f, 0.0f)));
	}
	if (t0 && QF(t1))
	{
		// self.velocity = self.movedir;
		QSETV3(G->self, fld::velocity, 785618, E(G->self)->movedir);
		// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
		F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 785623, F(OFS_RETURN));
		// self.movedir = '0 0 0'; // don't leap again if an infight starts
		QSETV3(G->self, fld::movedir, 785625, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// cu_HuntTarget ();
	qc::cu_HuntTarget();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:634
float cu_FilterTarget (int cu_client)
{
	QCPP_ENTERF(21892, 4);
	float t0, t1;
	// if (cu_client.flags & cu_FL_NOTARGET || cu_client.movetype == cu_MOVETYPE_NOCLIP)
	t0 = (float)((int)E(cu_client)->flags & (int)G->VR_HANDGUARD_MAIN_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(cu_client)->movetype == G->FL_CLIENT_;
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_client.health <= 0 || cu_client.deadflag)
	if ((E(cu_client)->health <= 0.0f) || E(cu_client)->deadflag)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_client.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO))
	if ((float)((int)E(cu_client)->cu_customflags & (int)2112.0f) != 0.0f)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_range(cu_client) == cu_RANGE_TOOFAR)
	F(OFS_RETURN) = qc::cu_range(cu_client);
	if (F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:661
float cu_FindTarget ()
{
	QCPP_ENTERF(21893, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_r, t0;
	int cu_client;
	// if ( cu_sight_entity_time >= time - 0.1 && ( !(self.spawnflags & cu_SPAWN_AMBUSH ) ) )
	t0 = G->cu_sight_entity_time >= (G->time - 0.100000001f);
	if (QI(t0))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	}
	if (t0 && t1)
	{
		// cu_client = cu_sight_entity;
		cu_client = G->cu_sight_entity;
		// if (cu_client.enemy == self.enemy)
		t1 = QF(E(G->self)->enemy);
		if (!(E(cu_client)->enemy == QI(t1))) goto s785674;
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_client = checkclient();
	cu_client = QBUILTINI(qb::checkclient);
	// if (!cu_client)
	if (!cu_client)
	{
		// return cu_FALSE; // no check entities in PVS
		return QRET(0.0f);
	}
	// if (cu_client == self.enemy)
s785674:
	if (cu_client == E(G->self)->enemy)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (!cu_FilterTarget(cu_client))
	t0 = qc::cu_FilterTarget(cu_client);
	if (!QI(t0))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_client.classname != "player" && !cu_FilterTarget(cu_client.enemy))
	t0 = QCPP_SNE(E(cu_client)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = !qc::cu_FilterTarget(QI(QF(E(cu_client)->enemy)));
	}
	if (t0 && t1)
	{
		// return cu_FALSE; // don't wake up other monsters in notarget mode
		return QRET(0.0f);
	}
	// if (!cu_visible (cu_client))
	t0 = qc::cu_visible(cu_client);
	if (!QI(t0))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_r = cu_range(cu_client);
	cu_r = qc::cu_range(cu_client);
	// if (cu_r == cu_RANGE_NEAR)
	if (cu_r == G->TRUE_)
	{
		// if (cu_client.cu_show_hostile < time && !cu_infront(cu_client))
		t0 = E(cu_client)->cu_show_hostile < G->time;
		if (QI(t0))
		{
			t1 = !qc::cu_infront(cu_client);
		}
		if (!(t0 && t1)) goto s785721;
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// else if (cu_r == cu_RANGE_MID || cu_r == cu_RANGE_FAR)
	t1 = cu_r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if ((cu_r == G->VR_ATT_DAGGER_) || t1)
	{
		// if ( !cu_infront(cu_client) )
		t0 = qc::cu_infront(cu_client);
		if (!QI(t0))
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (cu_has_invis(cu_client))
	}
s785721:
	t0 = qc::cu_has_invis(cu_client) != 0.0f;
	if (QI(t0))
	{
		// if (!(cu_r == cu_RANGE_MELEE && self.classname == "monster_dog" && cu_client.classname == "player"))
		t0 = cu_r == G->cVR_OffHand;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(G->self)->classname, QSTR(53519, "monster_dog"));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(cu_client)->classname, QSTR(53483, "player"));
		}
		if (!(t0 && t1))
		{
			// if (cu_client.cu_show_hostile < time)
			if (E(cu_client)->cu_show_hostile < G->time)
			{
				// return cu_FALSE;
				return QRET(0.0f);
			}
			// if (cu_r == cu_RANGE_FAR)
			if (cu_r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// return cu_FALSE;
				return QRET(0.0f);
			}
			// self.enemy = cu_client;
		}
	}
	QSETI(G->self, fld::enemy, 785742, cu_client);
	// if (self.enemy.classname != "player")
	if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
	{
		// self.enemy = self.enemy.enemy; // angered by a monster angering, use its enemy
		QSETI(G->self, fld::enemy, 785750, E(E(G->self)->enemy)->enemy);
		// if (self.enemy.classname != "player")
		if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
		{
			// self.enemy = world;
			QSETI(G->self, fld::enemy, 785756, G->world);
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// cu_FoundTarget();
	}
	qc::cu_FoundTarget();
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:740
void cu_ai_freeze_monster (int cu_m)
{
	QCPP_ENTERF(21894, 2);
	float t1;
	// if (cu_m == world)
	if (cu_m == G->world)
	{
		// error("tried to freeze the world");
		QBUILTIN(qb::error, QSTR(75685, "tried to freeze the world"));
	}
	// if (cu_m.nextthink > time + 0.11 || cu_m.nextthink < time)
	t1 = G->time + 0.109999999f;
	if (E(cu_m)->nextthink > t1 || E(cu_m)->nextthink < G->time)
	{
		// return; // don't mess with what isn't active anyway
		QCPP_LEAVE(); return;
	}
	// cu_m.nextthink = time + cu_A_SHITLOAD;
	QSETF(cu_m, fld::nextthink, 785775, G->time + G->cu_A_SHITLOAD);
	// cu_m.button0 = cu_m.movetype;
	QSETF(cu_m, fld::button0, 785778, E(cu_m)->movetype);
	// cu_m.button1 = cu_m.solid;
	QSETF(cu_m, fld::button1, 785781, E(cu_m)->solid);
	// cu_m.button2 = cu_m.takedamage;
	QSETF(cu_m, fld::button2, 785784, E(cu_m)->takedamage);
	// cu_m.oldorigin = cu_m.velocity;
	QSETV3(cu_m, fld::oldorigin, 785787, E(cu_m)->velocity);
	// cu_m.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_m, fld::movetype, 785789, 0.0f);
	// cu_m.solid = cu_SOLID_NOT;
	QSETF(cu_m, fld::solid, 785791, 0.0f);
	// cu_m.takedamage = cu_DAMAGE_NO;
	QSETF(cu_m, fld::takedamage, 785793, 0.0f);
	// cu_m.velocity = cu_VEC_ORIGIN;
	QSETV3(cu_m, fld::velocity, 785795, G->VEC_ORIGIN_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:761
void cu_ai_unfreeze_monster (int cu_m)
{
	QCPP_ENTERF(21895, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (cu_m == world)
	if (cu_m == G->world)
	{
		// error("tried to unfreeze the world");
		QBUILTIN(qb::error, QSTR(75686, "tried to unfreeze the world"));
	}
	// if (!cu_m.button0 && !cu_m.button1 && !cu_m.button2)
	t0 = !E(cu_m)->button0;
	if (QI(t0))
	{
		t1 = !E(cu_m)->button1;
	}
	if ((t0 && t1) && !E(cu_m)->button2)
	{
		// return; // never frozen
		QCPP_LEAVE(); return;
	}
	// cu_m.nextthink = time + random() * 0.1 + 0.01;
	t0 = qbi::random() * 0.100000001f;
	QSETF(cu_m, fld::nextthink, 785818, (G->time + t0) + 0.00999999978f);
	// cu_m.movetype = cu_m.button0;
	QSETF(cu_m, fld::movetype, 785821, E(cu_m)->button0);
	// cu_m.solid = cu_m.button1;
	QSETF(cu_m, fld::solid, 785824, E(cu_m)->button1);
	// cu_m.takedamage = cu_m.button2;
	QSETF(cu_m, fld::takedamage, 785827, E(cu_m)->button2);
	// cu_m.velocity = cu_m.oldorigin;
	QSETV3(cu_m, fld::velocity, 785830, E(cu_m)->oldorigin);
	// cu_m.button0 = cu_m.button1 = cu_m.button2 = 0;
	QSETF(cu_m, fld::button2, 785832, 0.0f);
	QSETF(cu_m, fld::button1, 785834, 0.0f);
	QSETF(cu_m, fld::button0, 785836, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:787
void cu_path_corner_touch ()
{
	QCPP_ENTERF(21896, 1);
	float t0;
	// if (VR_Rules_PathCornerTouch()) return; // QVR: our monsters follow it as ours (vr_rules_monsters.qc)
	t0 = qc::VR_Rules_PathCornerTouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.goalentity != self) return;
	if (E(G->other)->goalentity != G->self)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.enemy) return;  // fighting, not following a path
	if (E(G->other)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// other.goalentity = cu_findunlocked(world, targetname, self.target);
		I(OFS_RETURN) = qc::cu_findunlocked(G->world, fld::targetname, QI(QF(E(G->self)->target)));
		QSETI(G->other, fld::goalentity, 785857, I(OFS_RETURN));
		// else
		// other.goalentity = world;
	}
	else
	{
		QSETI(G->other, fld::goalentity, 785860, G->world);
		// if (!other.goalentity)
	}
	if (!E(G->other)->goalentity)
	{
		// other.pausetime = time + cu_A_SHITLOAD;
		QSETF(G->other, fld::pausetime, 785865, G->time + G->cu_A_SHITLOAD);
		// other.think = other.cu_th_stand;
		QSETI(G->other, fld::think, 785868, E(G->other)->cu_th_stand);
		// if (self.angles_y)
		if (E(G->self)->angles.y != 0.0f)
		{
			// other.ideal_yaw = self.angles_y;
			QSETF(G->other, fld::ideal_yaw, 785874, E(G->self)->angles.y);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (other.classname == "monster_ogre")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53624, "monster_ogre")))
	{
		// sound (other, cu_CHAN_VOICE, "ogre/ogdrag.wav", 1, cu_ATTN_IDLE);// play chainsaw drag sound
		qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// if (self.wait)
	if (E(G->self)->wait != 0.0f)
	{
		// other.pausetime = time + self.wait;
		QSETF(G->other, fld::pausetime, 785891, G->time + E(G->self)->wait);
		// other.think = other.cu_th_stand;
		QSETI(G->other, fld::think, 785894, E(G->other)->cu_th_stand);
		// if (self.angles_y)
		if (E(G->self)->angles.y != 0.0f)
		{
			// other.ideal_yaw = self.angles_y;
			QSETF(G->other, fld::ideal_yaw, 785900, E(G->self)->angles.y);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// other.ideal_yaw = vectoyaw(other.goalentity.origin - other.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->other)->goalentity)->origin - E(G->other)->origin);
	QSETF(G->other, fld::ideal_yaw, 785908, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED path_corner (0.5 0.3 0) (-8 -8 -8) (8 8 8) - - - - BEZIER
Waypoint for platforms and monsters. Will stop here for good if no path_corner is targeted by this entity.
Monsters who wait here will turn to face 'angle'.

Keys:
"targetname" must be present.  The name of this pathcorner.
"target" the next spot to move to.  If not present, stop here for good.
"wait" The number of seconds to spend standing here
"angle" direction to face while standing here
"speed" tell a visiting func_train to change its speed. If a path_corner's speed is -1, the func_train's move when LEAVING that corner will be to snap instantly to the next corner.

Spawnflags:
BEZIER	Act as a bilinear control point between the previous and next pathcorner in the chain (train only, no monster patrols)
	"count"	override number of steps of interpolation along the curve the train will make
*/
// copper/cu_ai.qc:864
void cu_path_corner ()
{
	QCPP_ENTERF(21897, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ(E(G->self)->targetname, G->cu_string_null))
	{
		// cu_dprint3("path_corner with no targetname at ", vtos(self.origin), "\n");
		QBUILTIN(qb::vtos, E(G->self)->origin);
		qc::cu_dprint3(QSTR(75687, "path_corner with no targetname at "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// if (self.pausetime)
		if (E(G->self)->pausetime != 0.0f)
		{
			// self.wait = self.pausetime;
			QSETF(G->self, fld::wait, 785933, E(G->self)->pausetime);
		}
		// self.solid = cu_SOLID_TRIGGER;
	}
	QSETF(G->self, fld::solid, 785935, G->TRUE_);
	// self.touch = cu_path_corner_touch;
	QSETI(G->self, fld::touch, 785937, G->cu_path_corner_touch);
	// setsize (self, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:897
void cu_victim_path_expand ()
{
	QCPP_ENTERF(21898, 7);
	glm::vec3 v0;
	// self.cu_cnt += 1;
	QSETF(G->self, fld::cu_cnt, 785946, E(G->self)->cu_cnt + 1.0f);
	// if (self.cu_cnt > 4)
	if (E(G->self)->cu_cnt > 4.0f)
	{
		// setsize(self, self.mins - '512 512 0', self.maxs + '512 512 0');
		QBUILTIN(qb::setsize, G->self, E(G->self)->mins - glm::vec3(512.0f, 512.0f, 0.0f), E(G->self)->maxs + glm::vec3(512.0f, 512.0f, 0.0f));
		// self.think = cu_SUB_Remove;
		QSETI(G->self, fld::think, 785959, G->cu_SUB_Remove);
		// self.nextthink = time + 0.2;
		QSETF(G->self, fld::nextthink, 785962, G->time + 0.200000003f);
		// force_retouch = 2;
		G->force_retouch = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// setsize(self, self.mins - '64 64 0' * self.cu_cnt, self.maxs + '64 64 0' * self.cu_cnt);
	v0 = E(G->self)->mins - (glm::vec3(64.0f, 64.0f, 0.0f) * E(G->self)->cu_cnt);
	QBUILTIN(qb::setsize, G->self, v0, E(G->self)->maxs + (glm::vec3(64.0f, 64.0f, 0.0f) * E(G->self)->cu_cnt));
	// self.nextthink = time + 2 * (5-self.cu_cnt);
	QSETF(G->self, fld::nextthink, 785982, G->time + (2.0f * (5.0f - E(G->self)->cu_cnt)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:920
void cu_ai_approach_victim (int cu_vic)
{
	QCPP_ENTERF(21899, 2);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_targ, t0;
	// if (cu_vic.enemy && cu_vic.enemy.classname == "victim_path")
	t0 = E(cu_vic)->enemy;
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(E(cu_vic)->enemy)->classname, QSTR(75691, "victim_path")));
	}
	if (QF(t0) && QF(t1))
	{
		// cu_targ = cu_vic.enemy;
		cu_targ = E(cu_vic)->enemy;
		// else
		// cu_targ = spawn();
	}
	else
	{
		cu_targ = QBUILTINI(qb::spawn);
		// cu_targ.classname = "victim_path";
		QSETI(cu_targ, fld::classname, 785996, QSTR(75691, "victim_path"));
		// cu_targ.solid = cu_SOLID_TRIGGER;
		QSETF(cu_targ, fld::solid, 785998, G->TRUE_);
		// setorigin(cu_targ, self.goalentity.origin);
		QBUILTIN(qb::setorigin, cu_targ, E(E(G->self)->goalentity)->origin);
		// setsize (cu_targ, '-64 -64 -512', '64 64 1024');
		QBUILTIN(qb::setsize, cu_targ, glm::vec3(-64.0f, -64.0f, -512.0f), glm::vec3(64.0f, 64.0f, 1024.0f));
		// cu_targ.touch = cu_path_corner_touch;
		QSETI(cu_targ, fld::touch, 786008, G->cu_path_corner_touch);
		// cu_targ.think = cu_victim_path_expand;
		QSETI(cu_targ, fld::think, 786010, G->cu_victim_path_expand);
		// cu_targ.nextthink = time + 5;
		QSETF(cu_targ, fld::nextthink, 786013, G->time + 5.0f);
		// cu_targ.cu_lifetime_finished = time + 10;
		QSETF(cu_targ, fld::cu_lifetime_finished, 786016, G->time + 10.0f);
		// cu_vic.enemy = cu_targ;
		QSETI(cu_vic, fld::enemy, 786018, cu_targ);
		// self.goalentity = cu_targ;
	}
	QSETI(G->self, fld::goalentity, 786020, cu_targ);
	// self.cu_th_walk ();
	QCALLD(E(G->self)->cu_th_walk);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:954
float cu_ai_check_liquid ()
{
	QCPP_ENTERF(21900, 3);
	float cu_wl, cu_wt;
	int t3 = I(87872); // (read before written on a path: the VM's slot)
	int t2;
	glm::vec3 cu_wtt;
	// if (self.cu_type == "boss" || self.classname == "monster_rotfish")
	t2 = QI(QCPP_SEQ(E(G->self)->cu_type, QSTR(61606, "boss")));
	if (!t2)
	{
		t3 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(75698, "monster_rotfish")));
	}
	if (QF(t2) || QF(t3))
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_wtt = cu_WaterTest();
	cu_wtt = qc::cu_WaterTest();
	// cu_wl = cu_wtt_x;
	cu_wl = cu_wtt.x;
	// cu_wt = cu_wtt_y;
	cu_wt = cu_wtt.y;
	// if (cu_wl < 3)
	if (cu_wl < 3.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (!cu_wl)
	if (!QI(cu_wl))
	{
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_LIQUID_IMMUNE);
		F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, G->FL_ONGROUND_);
		QSETF(G->self, fld::cu_customflags, 786044, F(OFS_RETURN));
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (self.cu_customflags & cu_CFL_LIQUID_IMMUNE)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_wt == cu_CONTENT_LAVA)
	if (cu_wt == G->CONTENT_LAVA_)
	{
		// cu_T_Damage(self, world, world, cu_wl * 10, cu_DMGTYPE_LAVA);
		qc::cu_T_Damage(G->self, G->world, G->world, cu_wl * 10.0f, G->QVR_VRBITS0_MAINHAND_RELOADING_);
		// else if (cu_wt == cu_CONTENT_SLIME)
	}
	else if (cu_wt == G->CONTENT_SLIME_)
	{
		// cu_T_Damage(self, world, world, cu_wl * 5, cu_DMGTYPE_SLIME);
		qc::cu_T_Damage(G->self, G->world, G->world, cu_wl * 5.0f, G->FL_ONGROUND_);
	}
	// return self.health > 0;
	return QRET(E(G->self)->health > 0.0f);
}

// copper/cu_ai.qc:1007
void cu_ai_face ()
{
	QCPP_ENTERF(21901, 4);
	// if (self.flags & (cu_FL_FLY|cu_FL_SWIM))
	if ((float)((int)E(G->self)->flags & (int)3.0f) != 0.0f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 786078, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.ideal_yaw = cu_enemy_yaw();
	F(OFS_RETURN) = qc::cu_enemy_yaw();
	QSETF(G->self, fld::ideal_yaw, 786081, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1024
void cu_ai_floatmove_start ()
{
	QCPP_ENTERF(21902, 4);
	// if ((self.flags & (cu_FL_FLY|cu_FL_SWIM)) == 0)
	if ((float)((int)E(G->self)->flags & (int)3.0f) == 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 786090, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = cu_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 786092, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 786095, E(G->self)->origin);
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 786100, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1035
float cu_ai_floatmove_ceiltrace (glm::vec3 cu_mask)
{
	QCPP_ENTERF(21903, 4);
	glm::vec3 cu_start, cu_end, v0;
	// cu_start = self.origin + cu_vec_scale(self.maxs, cu_mask);
	v0 = E(G->self)->origin;
	cu_start = v0 + qc::cu_vec_scale(E(G->self)->maxs, cu_mask);
	// cu_end = self.origin + cu_vec_scale(cu_VEC_HULL_MAX, cu_mask);
	v0 = E(G->self)->origin;
	cu_end = v0 + qc::cu_vec_scale(G->VEC_HULL_MAX_, cu_mask);
	// traceline(cu_start, cu_end, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_start, cu_end, G->cVR_OffHand, G->self);
	// if (trace_fraction < 1.0 || trace_startsolid || trace_allsolid)
	if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:1047
float cu_ai_floatmove_ceilcheck ()
{
	QCPP_ENTERF(21904, 2);
	float t0;
	// if (!cu_ai_floatmove_ceiltrace('0 0 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace(glm::vec3(0.0f, 0.0f, 1.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if (!cu_ai_floatmove_ceiltrace('1 1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace(glm::vec3(1.0f, 1.0f, 1.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if (!cu_ai_floatmove_ceiltrace('-1 1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace(glm::vec3(-1.0f, 1.0f, 1.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if (!cu_ai_floatmove_ceiltrace('1 -1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace(glm::vec3(1.0f, -1.0f, 1.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if (!cu_ai_floatmove_ceiltrace('-1 -1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace(glm::vec3(-1.0f, -1.0f, 1.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:1057
float cu_ai_fishmovecheck ()
{
	QCPP_ENTERF(21905, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_opc;
	bool t0;
	// cu_opc = pointcontents(self.oldorigin);
	cu_opc = QBUILTINF(qb::pointcontents, E(G->self)->oldorigin);
	// if ( pointcontents(self.origin) != cu_opc ||
	t0 = QBUILTINF(qb::pointcontents, E(G->self)->origin) != cu_opc;
	if (!t0)
	{
		// pointcontents(self.origin + '0 0 16') != cu_opc ||
		t1 = QBUILTINF(qb::pointcontents, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) != cu_opc;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// !cu_ai_floatmove_ceilcheck()) // goddamn fish noclipping through ceilings
		t1 = !qc::cu_ai_floatmove_ceilcheck();
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:1070
float cu_ai_floatmove_vertical_nav ()
{
	QCPP_ENTERF(21906, 3);
	float cu_bl_high = F(77326); // (read before written on a path: the VM's slot)
	float cu_bl_low = F(77327); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 cu_dir, cu_org;
	// if (!(self.flags & cu_FL_FLY))
	if (!QI((float)((int)E(G->self)->flags & (int)G->TRUE_)))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_dir_z = self.enemy.origin_z + self.height - self.origin_z;
	t1 = E(E(G->self)->enemy)->origin.z + E(G->self)->height;
	cu_dir.z = t1 - E(G->self)->origin.z;
	// if (fabs(cu_dir_z) > self.size_z) return cu_FALSE; // we're still approaching vertically
	if (qbi::fabs(cu_dir.z) > E(G->self)->size.z)
	{
		return QRET(0.0f);
	}
	// makevectors('0 1 0' * self.ideal_yaw);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->ideal_yaw);
	// cu_dir = v_forward * 80;
	cu_dir = G->v_forward * 80.0f;
	// cu_org = self.origin + '0 0 1' * self.mins_z;
	cu_org = E(G->self)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->mins.z);
	// traceline(cu_org, cu_org + cu_dir, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_org, cu_org + cu_dir, G->cVR_OffHand, G->self);
	// if (trace_ent == self.enemy) return cu_FALSE;
	if (G->trace_ent == E(G->self)->enemy)
	{
		return QRET(0.0f);
	}
	// if (trace_fraction < 1.0) cu_bl_low = cu_TRUE;
	if (G->trace_fraction < 1.0f)
	{
		cu_bl_low = G->TRUE_;
	}
	// cu_org = self.origin + '0 0 1' * self.maxs_z;
	cu_org = E(G->self)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->maxs.z);
	// traceline(cu_org, cu_org + cu_dir, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_org, cu_org + cu_dir, G->cVR_OffHand, G->self);
	// if (trace_ent == self.enemy) return cu_FALSE;
	if (G->trace_ent == E(G->self)->enemy)
	{
		return QRET(0.0f);
	}
	// if (trace_fraction < 1.0) cu_bl_high = cu_TRUE;
	if (G->trace_fraction < 1.0f)
	{
		cu_bl_high = G->TRUE_;
	}
	// if (cu_bl_low == cu_bl_high) // either free to move, or totally blocked
	if (cu_bl_low == cu_bl_high)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_bl_low)
	if (cu_bl_low != 0.0f)
	{
		// self.height += 16;
		QSETF(G->self, fld::height, 786230, E(G->self)->height + 16.0f);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// else if (cu_bl_high)
	if (cu_bl_high != 0.0f)
	{
		// self.height -= 16;
		QSETF(G->self, fld::height, 786237, E(G->self)->height - 16.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:1106
void cu_ai_floatmove_finish (float cu_dist)
{
	QCPP_ENTERF(21907, 4);
	float cu_interv, cu_delta, cu_amt, cu_engine_rise_to, cu_engine_sink_to, cu_desired_h, t2;
	int t3;
	glm::vec3 cu_move, cu_dst, v0;
	// if ((self.flags & (cu_FL_FLY|cu_FL_SWIM)) == 0)
	if ((float)((int)E(G->self)->flags & (int)3.0f) == 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.movetype = cu_MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 786245, G->AID_LAVA_NAILS_);
	// cu_move = self.origin - self.oldorigin;
	cu_move = E(G->self)->origin - E(G->self)->oldorigin;
	// if (pointcontents(self.origin) == cu_CONTENT_SOLID)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// setorigin(self, self.oldorigin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 786257, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (vlen(cu_move) > cu_dist + 16)
	if (qbi::vlen(cu_move) > (cu_dist + 16.0f))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 786265, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_interv = cu_max(0.01, self.nextthink - time);
	cu_interv = qc::cu_max(0.00999999978f, E(G->self)->nextthink - G->time);
	// if (self.goalentity.classname == "path_corner")
	if (QCPP_SEQ(E(E(G->self)->goalentity)->classname, QSTR(55363, "path_corner")))
	{
		// cu_dst = self.goalentity.origin - self.origin;
		cu_dst = E(E(G->self)->goalentity)->origin - E(G->self)->origin;
		// if (fabs(cu_dst_z) > 16)
		t2 = qbi::fabs(cu_dst.z) > 16.0f;
		if (QI(t2))
		{
			// cu_delta = vlen(cu_move);
			cu_delta = qbi::vlen(cu_move);
			// cu_amt = cu_delta / vlen(cu_dst);
			cu_amt = cu_delta / qbi::vlen(cu_dst);
			// cu_move_z = cu_amt * (cu_dst_z);
			cu_move.z = cu_amt * cu_dst.z;
		}
		// else if (self.goalentity == self.enemy)
	}
	else if (E(G->self)->goalentity == E(G->self)->enemy)
	{
		// if (!cu_ai_floatmove_vertical_nav())
		t2 = qc::cu_ai_floatmove_vertical_nav();
		if (!QI(t2))
		{
			// if (self.height > self.cu_jump_flag)
			if (E(G->self)->height > E(G->self)->cu_jump_flag)
			{
				// self.height -= cu_min(4, self.height - self.cu_jump_flag);
				F(OFS_RETURN) = qc::cu_min(4.0f, E(G->self)->height - E(G->self)->cu_jump_flag);
				QSETF(G->self, fld::height, 786313, E(G->self)->height - F(OFS_RETURN));
				// else
				// self.height += cu_min(4, self.cu_jump_flag - self.height);
			}
			else
			{
				F(OFS_RETURN) = qc::cu_min(4.0f, E(G->self)->cu_jump_flag - E(G->self)->height);
				QSETF(G->self, fld::height, 786324, E(G->self)->height + F(OFS_RETURN));
				// float cu_engine_rise_to = self.enemy.origin_z + 30;
			}
		}
		cu_engine_rise_to = E(E(G->self)->enemy)->origin.z + 30.0f;
		// float cu_engine_sink_to = self.enemy.origin_z + 40;
		cu_engine_sink_to = E(E(G->self)->enemy)->origin.z + 40.0f;
		// float cu_desired_h = self.enemy.origin_z + self.height;
		t3 = QI(E(G->self)->height);
		cu_desired_h = E(E(G->self)->enemy)->origin.z + QF(t3);
		// if (self.height < 40 && self.origin_z < cu_engine_sink_to && self.origin_z > cu_desired_h)
		t2 = E(G->self)->height < 40.0f;
		if (QI(t2))
		{
			t3 = QI(E(G->self)->origin.z < cu_engine_sink_to);
		}
		t2 = t2 && QF(t3);
		if (QI(t2))
		{
			t3 = QI(E(G->self)->origin.z > cu_desired_h);
		}
		if (t2 && QF(t3))
		{
			// cu_move_z = cu_max(-8, cu_desired_h - self.oldorigin_z);
			cu_move.z = qc::cu_max(-8.0f, cu_desired_h - E(G->self)->oldorigin.z);
			// else if (self.height > 30 && self.origin_z > cu_engine_rise_to && self.origin_z < cu_desired_h)
		}
		else
		{
			t2 = E(G->self)->height > 30.0f;
			if (QI(t2))
			{
				t3 = QI(E(G->self)->origin.z > cu_engine_rise_to);
			}
			t2 = t2 && QF(t3);
			if (QI(t2))
			{
				t3 = QI(E(G->self)->origin.z < cu_desired_h);
			}
			if (t2 && QF(t3))
			{
				// cu_move_z = cu_min(8, cu_desired_h - self.oldorigin_z);
				cu_move.z = qc::cu_min(8.0f, cu_desired_h - E(G->self)->oldorigin.z);
			}
			// if (self.flags & cu_FL_SWIM)
		}
	}
	if ((float)((int)E(G->self)->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!cu_ai_fishmovecheck())
		t2 = qc::cu_ai_fishmovecheck();
		if (!QI(t2))
		{
			// cu_move_z = -1;
			cu_move.z = -1.0f;
		}
		// setorigin(self, self.oldorigin);
	}
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// self.velocity = cu_move / cu_interv;
	v0 = cu_move * (1.0f / cu_interv);
	QSETV3(G->self, fld::velocity, 786384, v0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1201
void cu_movetogoalplus (float cu_dist)
{
	QCPP_ENTERF(21908, 1);
	// cu_ai_floatmove_start();
	qc::cu_ai_floatmove_start();
	// movetogoal(cu_dist);
	QBUILTIN(qb::movetogoal, cu_dist);
	// cu_ai_floatmove_finish(cu_dist);
	qc::cu_ai_floatmove_finish(cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1208
float cu_walkmoveplus (float cu_yaw, float cu_dist)
{
	QCPP_ENTERF(21909, 1);
	float cu_result;
	glm::vec3 cu_oldorg;
	// cu_ai_floatmove_start();
	qc::cu_ai_floatmove_start();
	// cu_oldorg = self.origin;
	cu_oldorg = E(G->self)->origin;
	// cu_result = walkmove(cu_yaw, cu_dist);
	cu_result = QBUILTINF(qb::walkmove, cu_yaw, cu_dist);
	// if (cu_oldorg == self.origin || !cu_result)
	if (qveq(cu_oldorg, E(G->self)->origin) || (!cu_result))
	{
		// cu_ai_floatmove_finish(0);
		qc::cu_ai_floatmove_finish(0.0f);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_ai_floatmove_finish(cu_dist);
	qc::cu_ai_floatmove_finish(cu_dist);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_ai.qc:1231
float cu_walkmove_jitter (float cu_yaw, float cu_dist)
{
	QCPP_ENTERF(21910, 3);
	float cu_yd;
	bool t0;
	// if (cu_walkmoveplus(cu_yaw, cu_dist)) return cu_TRUE;
	t0 = qc::cu_walkmoveplus(cu_yaw, cu_dist) != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	// if (random() < 0.5) cu_yd = -15;
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		cu_yd = -15.0f;
		// else cu_yd = 15;
	}
	else
	{
		cu_yd = 15.0f;
		// if (cu_walkmoveplus(cu_yaw + cu_yd, cu_dist)) return cu_TRUE;
	}
	t0 = qc::cu_walkmoveplus(cu_yaw + cu_yd, cu_dist) != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	// if (cu_walkmoveplus(cu_yaw - cu_yd, cu_dist)) return cu_TRUE;
	t0 = qc::cu_walkmoveplus(cu_yaw - cu_yd, cu_dist) != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_ai.qc:1257
void cu_ai_rush (float cu_d)
{
	QCPP_ENTERF(21911, 1);
	float t0, t1;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_ai_face();
	qc::cu_ai_face();
	// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d) )
	t0 = qc::cu_walkmove_jitter(E(G->self)->ideal_yaw, cu_d);
	if (!QI(t0))
	{
		// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d * 0.5) )
		t0 = qc::cu_walkmove_jitter(E(G->self)->ideal_yaw, cu_d * 0.5f);
		if (!QI(t0))
		{
			// if (!cu_walkmove_jitter(self.ideal_yaw, 1))
			t0 = qc::cu_walkmove_jitter(E(G->self)->ideal_yaw, 1.0f);
			if (!QI(t0))
			{
				// if (self.oldorigin == self.origin && cu_d > 0)
				t1 = cu_d > 0.0f;
				if (qveq(E(G->self)->oldorigin, E(G->self)->origin) && t1)
				{
					// if (cu_range(self.enemy) != cu_RANGE_MELEE || !cu_visible(self.enemy))
					F(OFS_RETURN) = qc::cu_range(QI(QF(E(G->self)->enemy)));
					if (F(OFS_RETURN) != G->cVR_OffHand || !qc::cu_visible(QI(QF(E(G->self)->enemy))))
					{
						// self.think = self.cu_th_run;
						QSETI(G->self, fld::think, 786472, E(G->self)->cu_th_run);
						// cu_ai_attack_finished(0.4); // take a half second to get around the obstacle
						qc::cu_ai_attack_finished(0.400000006f);
						// return;
						QCPP_LEAVE(); return;
					}
					// self.oldorigin = self.origin;
				}
			}
		}
	}
	QSETV3(G->self, fld::oldorigin, 786478, E(G->self)->origin);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1296
float cu_ai_charge (float cu_d)
{
	QCPP_ENTERF(21912, 1);
	float t0;
	// if (!cu_ai_check_liquid()) return cu_FALSE;
	t0 = qc::cu_ai_check_liquid();
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// cu_ai_face();
	qc::cu_ai_face();
	// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d) )
	t0 = qc::cu_walkmove_jitter(E(G->self)->ideal_yaw, cu_d);
	if (!QI(t0))
	{
		// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d * 0.5) )
		t0 = qc::cu_walkmove_jitter(E(G->self)->ideal_yaw, cu_d * 0.5f);
		if (!QI(t0))
		{
			// if (cu_walkmove_jitter(self.ideal_yaw, 1))
			t0 = qc::cu_walkmove_jitter(E(G->self)->ideal_yaw, 1.0f) != 0.0f;
			if (!QI(t0)) goto s786507;
			// return cu_TRUE;
			return QRET(G->TRUE_);
		}
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
	// return cu_FALSE;
s786507:
	return QRET(0.0f);
}

// copper/cu_ai.qc:1325
void cu_ai_charge_side ()
{
	QCPP_ENTERF(21913, 1);
	float cu_heading, t0;
	glm::vec3 cu_dtemp;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ideal_yaw = cu_enemy_yaw();
	F(OFS_RETURN) = qc::cu_enemy_yaw();
	QSETF(G->self, fld::ideal_yaw, 786513, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_dtemp = self.enemy.origin - 30*v_right;
	cu_dtemp = E(E(G->self)->enemy)->origin - (30.0f * G->v_right);
	// cu_heading = vectoyaw(cu_dtemp - self.origin);
	cu_heading = QBUILTINF(qb::vectoyaw, cu_dtemp - E(G->self)->origin);
	// cu_walkmove_jitter(cu_heading, 20);
	qc::cu_walkmove_jitter(cu_heading, 20.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1351
void cu_ai_melee ()
{
	QCPP_ENTERF(21914, 2);
	float cu_ldmg;
	int t0;
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;  // removed before stroke
		QCPP_LEAVE(); return;
	}
	// if (vlen(self.enemy.origin - self.origin) <= 60 || cu_EntitiesTouching(self, self.enemy))
	t0 = QI(qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin) <= 60.0f);
	if (!t0)
	{
		F(OFS_RETURN) = qc::cu_EntitiesTouching(G->self, QI(QF(E(G->self)->enemy)));
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// cu_ldmg = 3 + random() * 2; //(random() + random() + random()) * 3;
		t0 = QI(qbi::random() * 2.0f);
		cu_ldmg = 3.0f + QF(t0);
		// cu_T_Damage(self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
		qc::cu_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1366
void cu_ai_melee_side ()
{
	QCPP_ENTERF(21915, 2);
	float cu_ldmg;
	int t0;
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;  // removed before stroke
		QCPP_LEAVE(); return;
	}
	// cu_ai_charge_side();
	qc::cu_ai_charge_side();
	// if (vlen(self.enemy.origin - self.origin) > 60)
	t0 = QI(qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin) > 60.0f);
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI(qc::cu_CanDamage(QI(QF(E(G->self)->enemy)), E(G->self)->origin));
	if (!t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	cu_ldmg = QF(t0) * 3.0f;
	// cu_T_Damage(self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1392
void cu_ai_forward (float cu_dist)
{
	QCPP_ENTERF(21916, 3);
	// cu_walkmove_jitter (self.angles_y, cu_dist);
	qc::cu_walkmove_jitter(E(G->self)->angles.y, cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1397
void cu_ai_back (float cu_dist)
{
	QCPP_ENTERF(21917, 4);
	// cu_walkmove_jitter ( (self.angles_y+180), cu_dist);
	qc::cu_walkmove_jitter(E(G->self)->angles.y + 180.0f, cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1410
void cu_ai_pain (float cu_dist)
{
	QCPP_ENTERF(21918, 2);
	// cu_ai_back (cu_dist);
	qc::cu_ai_back(cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1422
void cu_ai_painforward (float cu_dist)
{
	QCPP_ENTERF(21919, 2);
	// cu_ai_forward (cu_dist);
	qc::cu_ai_forward(cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1435
void cu_ai_walk (float cu_dist)
{
	QCPP_ENTERF(21920, 1);
	float t0;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_FindTarget ())
	t0 = qc::cu_FindTarget() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_movetogoalplus(cu_dist); // wraps movetogoal
	qc::cu_movetogoalplus(cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1455
void cu_ai_stand ()
{
	QCPP_ENTERF(21921, 1);
	float t0;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.flags & (cu_FL_FLY|cu_FL_SWIM))
	if ((float)((int)E(G->self)->flags & (int)3.0f) != 0.0f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 786621, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (cu_FindTarget ())
	t0 = qc::cu_FindTarget() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time > self.pausetime && self.goalentity)
	if ((G->time > E(G->self)->pausetime) && QF(E(G->self)->goalentity))
	{
		// self.cu_th_walk ();
		QCALLD(E(G->self)->cu_th_walk);
		// return;
		QCPP_LEAVE(); return;
	}
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1481
void cu_ai_turn ()
{
	QCPP_ENTERF(21922, 1);
	bool t0;
	// if (cu_FindTarget ())
	t0 = qc::cu_FindTarget() != 0.0f;
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1500
void cu_ai_run_melee ()
{
	QCPP_ENTERF(21923, 1);
	int t0;
	// self.ideal_yaw = cu_enemy_yaw();
	F(OFS_RETURN) = qc::cu_enemy_yaw();
	QSETF(G->self, fld::ideal_yaw, 786644, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// if (cu_FacingIdeal())
	t0 = QI(qc::cu_FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.cu_th_melee ();
		QCALLD(E(G->self)->cu_th_melee);
		// self.cu_attack_state = cu_AS_STRAIGHT;
		QSETF(G->self, fld::cu_attack_state, 786652, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1520
void cu_ai_run_missile ()
{
	QCPP_ENTERF(21924, 1);
	int t0;
	// self.ideal_yaw = cu_enemy_yaw();
	F(OFS_RETURN) = qc::cu_enemy_yaw();
	QSETF(G->self, fld::ideal_yaw, 786656, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// if (cu_FacingIdeal())
	t0 = QI(qc::cu_FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.cu_th_missile ();
		QCALLD(E(G->self)->cu_th_missile);
		// self.cu_attack_state = cu_AS_STRAIGHT;
		QSETF(G->self, fld::cu_attack_state, 786664, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = 0;
	QSETF(G->self, fld::cu_attack_finished, 786667, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1549
void cu_ai_run_slide (float cu_dist)
{
	QCPP_ENTERF(21925, 1);
	float cu_ofs;
	int t0;
	// self.ideal_yaw = cu_enemy_yaw();
	F(OFS_RETURN) = qc::cu_enemy_yaw();
	QSETF(G->self, fld::ideal_yaw, 786671, F(OFS_RETURN));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// if (self.cu_customflags & cu_CFL_LEFTY)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_ofs = 90;
		cu_ofs = 90.0f;
		// else
		// cu_ofs = -90;
	}
	else
	{
		cu_ofs = -90.0f;
		// if (cu_walkmoveplus (self.ideal_yaw + cu_ofs, cu_dist))
	}
	t0 = QI(qc::cu_walkmoveplus(E(G->self)->ideal_yaw + cu_ofs, cu_dist) != 0.0f);
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_customflags = cu_xor(self.cu_customflags, cu_CFL_LEFTY);
	F(OFS_RETURN) = qc::cu_xor(E(G->self)->cu_customflags, G->TRUE_);
	QSETF(G->self, fld::cu_customflags, 786691, F(OFS_RETURN));
	// cu_walkmoveplus (self.ideal_yaw - cu_ofs, cu_dist);
	qc::cu_walkmoveplus(E(G->self)->ideal_yaw - cu_ofs, cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1577
void cu_ai_run (float cu_dist)
{
	QCPP_ENTERF(21926, 1);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_e;
	// if (!cu_ai_check_liquid()) return; // died in slime/lava already
	t0 = qc::cu_ai_check_liquid();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.classname != "player" && self.cu_oldenemy.classname == "player")
	t0 = QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(E(G->self)->cu_oldenemy)->classname, QSTR(53483, "player")));
	}
	if (t0 && QF(t1))
	{
		// self.frags += 1;
		QSETF(G->self, fld::frags, 786713, E(G->self)->frags + 1.0f);
		// if (((self.cu_customflags & cu_CFL_MELEEONLY) && self.frags > 100) || self.frags > 150)
		t0 = (float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->frags > 100.0f);
		}
		t0 = t0 && QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->frags > 150.0f);
		}
		if (t0 || QF(t1))
		{
			// self.frags = 0;
			QSETF(G->self, fld::frags, 786727, 0.0f);
			// self.enemy = self.cu_oldenemy;
			t1 = QCPP_ADDRESS(G->self, fld::enemy, 786730);
			QCPP_STOREP(t1, E(G->self)->cu_oldenemy);
			// cu_FoundTarget();
			qc::cu_FoundTarget();
		}
		// if (!cu_alive(self.enemy))
	}
	t0 = qc::cu_alive(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		// cu_e = self.enemy;
		cu_e = E(G->self)->enemy;
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 786738, G->world);
		// self.frags = 0;
		QSETF(G->self, fld::frags, 786740, 0.0f);
		// if (cu_alive(self.cu_oldenemy))
		t0 = qc::cu_alive(QI(QF(E(G->self)->cu_oldenemy))) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.cu_oldenemy;
			QSETI(G->self, fld::enemy, 786747, E(G->self)->cu_oldenemy);
			// cu_HuntTarget();
			qc::cu_HuntTarget();
			// else
			// if (cu_e.classname == "player")
		}
		else
		{
			if (QCPP_SEQ(E(cu_e)->classname, QSTR(53483, "player")))
			{
				// if (!coop || !(cu_ReprioritizeEnemy()))
				t0 = !G->coop;
				if (!QI(t0))
				{
					t1 = QI(!qc::cu_ReprioritizeEnemy());
				}
				if (!(t0 || QF(t1))) goto s786767;
				// cu_ai_approach_victim(cu_e);
				qc::cu_ai_approach_victim(cu_e);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.goalentity = world;
			QSETI(G->self, fld::goalentity, 786763, G->world);
			// self.cu_th_stand ();
			QCALLD(E(G->self)->cu_th_stand);
			// return;
s786767:
			QCPP_LEAVE(); return;
			// cu_enemy_vis = cu_visible(self.enemy);
		}
	}
	G->cu_enemy_vis = qc::cu_visible(QI(QF(E(G->self)->enemy)));
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range(QI(QF(E(G->self)->enemy)));
	// if (coop && self.cu_search_time < time)
	t0 = G->coop != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->cu_search_time < G->time;
	}
	if (G->coop && t0)
	{
		// cu_ReprioritizeEnemy();
		qc::cu_ReprioritizeEnemy();
	}
	// if (cu_enemy_vis && !(self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	t0 = G->cu_enemy_vis != 0.0f;
	if (QI(t0))
	{
		t0 = !(float)((int)E(E(G->self)->enemy)->cu_customflags & (int)2112.0f);
	}
	if (G->cu_enemy_vis && t0)
	{
		// if (self.cu_th_checkattack())
		t0 = QCALLDF(E(G->self)->cu_th_checkattack) != 0.0f;
		if (QI(t0))
		{
			// if (self.cu_attack_state == cu_AS_MISSILE)
			if (E(G->self)->cu_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// cu_ai_run_missile ();
				qc::cu_ai_run_missile();
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (self.cu_attack_state == cu_AS_MELEE)
			if (E(G->self)->cu_attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.cu_attack_finished = 0;
				QSETF(G->self, fld::cu_attack_finished, 786801, 0.0f);
				// cu_ai_run_melee ();
				qc::cu_ai_run_melee();
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (self.cu_attack_state == cu_AS_SLIDING)
			if (E(G->self)->cu_attack_state == G->VR_ATT_DAGGER_)
			{
				// cu_ai_run_slide (cu_dist);
				qc::cu_ai_run_slide(cu_dist);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.cu_attack_state == cu_AS_SLIDING)
	}
	if (E(G->self)->cu_attack_state == G->VR_ATT_DAGGER_)
	{
		// cu_ai_run_slide (cu_dist);
		qc::cu_ai_run_slide(cu_dist);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_movetogoalplus(cu_dist); // wraps movetogoal()
	qc::cu_movetogoalplus(cu_dist);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_ai.qc:1676
void cu_ai_nop ()
{
	QCPP_ENTERF(21927, 4);
	// if (self.flags & (cu_FL_FLY | cu_FL_SWIM))
	if ((float)((int)E(G->self)->flags & (int)3.0f) != 0.0f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 786824, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_eyeline ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_eyeline (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_range ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_range (I(OFS_PARM0));
}
void cu_visible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_visible (I(OFS_PARM0));
}
void cu_infront ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_infront (I(OFS_PARM0));
}
void cu_z_overlap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_z_overlap (I(OFS_PARM0));
}
void cu_enemy_vispos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_enemy_vispos ();
	QSETV(OFS_RETURN, r);
}
void cu_alive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_alive (I(OFS_PARM0));
}
void cu_enemy_yaw ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_enemy_yaw ();
}
void cu_FacingIdeal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_FacingIdeal ();
}
void cu_enemy_aim_vertical ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_enemy_aim_vertical ();
	QSETV(OFS_RETURN, r);
}
void cu_LeadTarget ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_LeadTarget (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void cu_LeadTargetBySkill ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_LeadTargetBySkill (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void cu_enemy_priority ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_enemy_priority (I(OFS_PARM0));
}
void cu_ReprioritizeEnemy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ReprioritizeEnemy ();
}
void cu_CheckClearAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckClearAttack ();
}
void cu_ai_attack_finished ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_attack_finished (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_check_refire ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_check_refire (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_nmspeed ()
{
	float *const qg = qcvm->globals;
	qc::cu_nmspeed (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_nmfast ()
{
	float *const qg = qcvm->globals;
	qc::cu_nmfast ();
	QCPP_DONEG();
}
void cu_CheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckAttack ();
}
void cu_HuntTarget ()
{
	float *const qg = qcvm->globals;
	qc::cu_HuntTarget ();
	QCPP_DONEG();
}
void cu_SightSound ()
{
	float *const qg = qcvm->globals;
	qc::cu_SightSound ();
	QCPP_DONEG();
}
void cu_FoundTarget ()
{
	float *const qg = qcvm->globals;
	qc::cu_FoundTarget ();
	QCPP_DONEG();
}
void cu_FilterTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_FilterTarget (I(OFS_PARM0));
}
void cu_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_FindTarget ();
}
void cu_ai_freeze_monster ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_freeze_monster (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_unfreeze_monster ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_unfreeze_monster (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_path_corner_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_path_corner_touch ();
	QCPP_DONEG();
}
void cu_path_corner ()
{
	float *const qg = qcvm->globals;
	qc::cu_path_corner ();
	QCPP_DONEG();
}
void cu_victim_path_expand ()
{
	float *const qg = qcvm->globals;
	qc::cu_victim_path_expand ();
	QCPP_DONEG();
}
void cu_ai_approach_victim ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_approach_victim (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_check_liquid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ai_check_liquid ();
}
void cu_ai_face ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_face ();
	QCPP_DONEG();
}
void cu_ai_floatmove_start ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_floatmove_start ();
	QCPP_DONEG();
}
void cu_ai_floatmove_ceiltrace ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ai_floatmove_ceiltrace (QV(OFS_PARM0));
}
void cu_ai_floatmove_ceilcheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ai_floatmove_ceilcheck ();
}
void cu_ai_fishmovecheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ai_fishmovecheck ();
}
void cu_ai_floatmove_vertical_nav ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ai_floatmove_vertical_nav ();
}
void cu_ai_floatmove_finish ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_floatmove_finish (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_movetogoalplus ()
{
	float *const qg = qcvm->globals;
	qc::cu_movetogoalplus (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_walkmoveplus ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_walkmoveplus (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_walkmove_jitter ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_walkmove_jitter (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_ai_rush ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_rush (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_charge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ai_charge (F(OFS_PARM0));
}
void cu_ai_charge_side ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_charge_side ();
	QCPP_DONEG();
}
void cu_ai_melee ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_melee ();
	QCPP_DONEG();
}
void cu_ai_melee_side ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_melee_side ();
	QCPP_DONEG();
}
void cu_ai_forward ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_forward (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_back ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_back (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_pain (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_painforward ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_painforward (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_walk ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_walk (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_stand ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_stand ();
	QCPP_DONEG();
}
void cu_ai_turn ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_turn ();
	QCPP_DONEG();
}
void cu_ai_run_melee ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_run_melee ();
	QCPP_DONEG();
}
void cu_ai_run_missile ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_run_missile ();
	QCPP_DONEG();
}
void cu_ai_run_slide ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_run_slide (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_run ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_run (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_ai_nop ()
{
	float *const qg = qcvm->globals;
	qc::cu_ai_nop ();
	QCPP_DONEG();
}
} // namespace qct
