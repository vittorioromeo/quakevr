// cu_plats.cpp -- the game code of QuakeC's copper/cu_plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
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
constexpr int targetname = 91;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int movetype = 8;
constexpr int enemy = 75;
constexpr int cu_trigger_field = 4333;
constexpr int target = 90;
constexpr int solid = 9;
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int cu_target2 = 4275;
constexpr int cu_target4 = 4277;
constexpr int cu_target3 = 4276;
constexpr int cu_attack_finished = 4290;
constexpr int classname = 28;
constexpr int use = 43;
constexpr int cu_customflags = 4335;
constexpr int sounds = 100;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int dmg = 518;
constexpr int height = 536;
constexpr int lip = 528;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int blocked = 45;
constexpr int cu_lock = 4348;
constexpr int velocity = 16;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int teleport_time = 80;
constexpr int pos1_z = 532;
constexpr int cu_buddy = 4340;
constexpr int spawnflags = 89;
constexpr int cu_dmgtime = 4336;
constexpr int pausetime = 515;
constexpr int owner = 95;
constexpr int cu_th_stand = 4281;
constexpr int cu_th_melee = 4285;
constexpr int cu_width = 4331;
constexpr int max_health = 79;
constexpr int cu_th_die = 4287;
constexpr int dest_x = 502;
constexpr int dest_y = 503;
constexpr int dest_z = 504;
constexpr int speed2 = 1983;
constexpr int movedir = 96;
constexpr int aiment = 87;
constexpr int cu_oldenemy = 4289;
constexpr int delay = 512;
constexpr int cu_search_time = 4292;
constexpr int distance = 539;
constexpr int cu_length = 4330;
constexpr int avelocity = 22;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int vtos = 24;
constexpr int objerror = 10;
constexpr int precache_model2 = 51;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_plats.qc:16
float cu_plat_try_find_trigger ()
{
	QCPP_ENTERF(22515, 4);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_t, t0;
	// cu_t = find (world, targetname, self.target);
	cu_t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// if (!cu_t)
	if (!cu_t)
	{
		// dprint("plat with unmatched target\n");
		QBUILTIN(qb::dprint, QSTR(75976, "plat with unmatched target\n"));
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// else if ( (cu_t.classname != "trigger_once") && (cu_t.classname != "trigger_multiple") && (cu_t.classname != "trigger_multiple_box") )
	t0 = QI(QCPP_SNE(E(cu_t)->classname, QSTR(55124, "trigger_once")));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(cu_t)->classname, QSTR(55123, "trigger_multiple")));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(cu_t)->classname, QSTR(75977, "trigger_multiple_box")));
	}
	if (QF(t0) && QF(t1))
	{
		// dprint("plat targets a non-trigger\n");
		QBUILTIN(qb::dprint, QSTR(75978, "plat targets a non-trigger\n"));
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_dprint3("plat trigger found, ", cu_t.classname, "\n");
	qc::cu_dprint3(QSTR(75979, "plat trigger found, "), QI(QF(E(cu_t)->classname)), QSTR(53510, "\n"));
	// cu_t.touch = cu_plat_center_touch;
	QSETI(cu_t, fld::touch, 805702, G->cu_plat_center_touch);
	// cu_t.think = cu_SUB_Null;
	QSETI(cu_t, fld::think, 805704, G->cu_SUB_Null);
	// cu_t.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_t, fld::movetype, 805706, 0.0f);
	// cu_t.enemy = self;
	QSETI(cu_t, fld::enemy, 805708, G->self);
	// self.cu_trigger_field = cu_t;
	QSETI(G->self, fld::cu_trigger_field, 805710, cu_t);
	// self.target = "";
	QSETI(G->self, fld::target, 805712, QSTR(53425, ""));
	// self.think = cu_SUB_Null;
	QSETI(G->self, fld::think, 805714, G->cu_SUB_Null);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_plats.qc:44
void cu_plat_spawn_inside_trigger ()
{
	QCPP_ENTERF(22516, 3);
	float cu_high, cu_low;
	int cu_t, t6;
	glm::vec3 cu_tmin, cu_tmax;
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// dprint("overriding plat trigger\n");
		QBUILTIN(qb::dprint, QSTR(75980, "overriding plat trigger\n"));
		// if (cu_plat_try_find_trigger())
		t6 = QI(qc::cu_plat_try_find_trigger() != 0.0f);
		if (t6)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_t = spawn();
	}
	cu_t = QBUILTINI(qb::spawn);
	// cu_high = cu_max(self.pos1_z, self.pos2_z) + self.maxs_z;
	F(OFS_RETURN) = qc::cu_max(E(G->self)->pos1.z, E(G->self)->pos2.z);
	cu_high = F(OFS_RETURN) + E(G->self)->maxs.z;
	// cu_low = cu_min(self.pos1_z, self.pos2_z) + self.maxs_z;
	F(OFS_RETURN) = qc::cu_min(E(G->self)->pos1.z, E(G->self)->pos2.z);
	cu_low = F(OFS_RETURN) + E(G->self)->maxs.z;
	// cu_tmin = self.mins + '25 25 0';
	cu_tmin = E(G->self)->mins + glm::vec3(25.0f, 25.0f, 0.0f);
	// cu_tmax = self.maxs - '25 25 0';
	cu_tmax = E(G->self)->maxs - glm::vec3(25.0f, 25.0f, 0.0f);
	// if (self.size_x <= 50)
	if (E(G->self)->size.x <= 50.0f)
	{
		// cu_tmin_x = (self.mins_x + self.maxs_x) / 2;
		cu_tmin.x = (E(G->self)->mins.x + E(G->self)->maxs.x) / 2.0f;
		// cu_tmax_x = cu_tmin_x + 1;
		cu_tmax.x = cu_tmin.x + 1.0f;
	}
	// if (self.size_y <= 50)
	if (E(G->self)->size.y <= 50.0f)
	{
		// cu_tmin_y = (self.mins_y + self.maxs_y) / 2;
		cu_tmin.y = (E(G->self)->mins.y + E(G->self)->maxs.y) / 2.0f;
		// cu_tmax_y = cu_tmin_y + 1;
		cu_tmax.y = cu_tmin.y + 1.0f;
	}
	// cu_tmin_z = cu_low;
	cu_tmin.z = cu_low;
	// if (self.spawnflags & cu_PLAT_LOW_TRIGGER)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_tmax_z = cu_low + 8;
		cu_tmax.z = cu_low + 8.0f;
		// else
		// cu_tmax_z = cu_high + 8;
	}
	else
	{
		cu_tmax.z = cu_high + 8.0f;
		// cu_t.solid = cu_SOLID_TRIGGER;
	}
	QSETF(cu_t, fld::solid, 805766, G->TRUE_);
	// setsize (cu_t, cu_tmin, cu_tmax);
	QBUILTIN(qb::setsize, cu_t, cu_tmin, cu_tmax);
	// cu_t.touch = cu_plat_center_touch;
	QSETI(cu_t, fld::touch, 805772, G->cu_plat_center_touch);
	// cu_t.think = cu_SUB_Null;
	QSETI(cu_t, fld::think, 805774, G->cu_SUB_Null);
	// cu_t.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_t, fld::movetype, 805776, 0.0f);
	// cu_t.enemy = self;
	QSETI(cu_t, fld::enemy, 805778, G->self);
	// self.cu_trigger_field = cu_t;
	QSETI(G->self, fld::cu_trigger_field, 805780, cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:95
void cu_plat_hit_top ()
{
	QCPP_ENTERF(22517, 6);
	int t0;
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 805789, 0.0f);
	// self.think = cu_plat_go_down;
	QSETI(G->self, fld::think, 805791, G->cu_plat_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 805796, QF(t0));
	// cu_SUB_UseTargetsAlt(cu_target2);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target2);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:104
void cu_plat_hit_bottom ()
{
	QCPP_ENTERF(22518, 6);
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 805807, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:111
void cu_plat_go_down ()
{
	QCPP_ENTERF(22519, 6);
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = cu_STATE_DOWN;
	QSETF(G->self, fld::state, 805818, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_SUB_CalcMove (self.pos2, self.speed, cu_plat_hit_bottom);
	qc::cu_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->cu_plat_hit_bottom);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:119
void cu_plat_go_up ()
{
	QCPP_ENTERF(22520, 6);
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.state = cu_STATE_UP;
	QSETF(G->self, fld::state, 805833, G->VR_ATT_DAGGER_);
	// cu_SUB_CalcMove (self.pos1, self.speed, cu_plat_hit_top);
	qc::cu_SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->cu_plat_hit_top);
	// cu_SUB_UseTargetsAlt(target);
	qc::cu_SUB_UseTargetsAlt(fld::target);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:137
float cu_plat_can_go ()
{
	QCPP_ENTERF(22521, 1);
	float t0;
	// if (!coop) return cu_TRUE;
	if (!QI(G->coop))
	{
		return QRET(G->TRUE_);
	}
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (self.cu_attack_finished > 0)
	if (E(G->self)->cu_attack_finished > 0.0f)
	{
		// self.cu_attack_finished = 0;
		QSETF(G->self, fld::cu_attack_finished, 805851, 0.0f);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_plat_check_other_clients())
	t0 = qc::cu_plat_check_other_clients() != 0.0f;
	if (QI(t0))
	{
		// sound (self.enemy, cu_CHAN_VOICE, self.enemy.noise1, 1, cu_ATTN_NORM);
		qc::sound(QI(QF(E(G->self)->enemy)), G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->enemy)->noise1)), 1.0f, G->TRUE_);
		// self.cu_attack_finished = time + 1.2;
		QSETF(G->self, fld::cu_attack_finished, 805865, G->time + 1.20000005f);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_plats.qc:162
float cu_plat_check_other_clients ()
{
	QCPP_ENTERF(22522, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_cl;
	int cu_pl, cu_oself;
	bool t0;
	// float cu_cl = 0;
	cu_cl = 0.0f;
	// entity cu_pl = world;
	cu_pl = G->world;
	// while (cu_cl < cu_clients)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_cl < G->cu_clients)) break;
		// cu_pl = find(cu_pl, classname, "player");
		cu_pl = QBUILTINI(qb::find, cu_pl, fld::classname, QSTR(53483, "player"));
		// if (!cu_pl) break;
		if (!cu_pl)
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (cu_pl != self && // players can't block themselves
		t0 = cu_pl != G->self;
		if (t0)
		{
			// vlen(other.origin - cu_pl.origin) < 192 && // within 192u
			t1 = qbi::vlen(E(G->other)->origin - E(cu_pl)->origin) < 192.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			// !cu_EntitiesTouching(cu_pl,self) && // not already aboard
			t1 = !qc::cu_EntitiesTouching(cu_pl, G->self);
		}
		t0 = t0 && t1;
		if (t0)
		{
			// normalize(other.origin - cu_pl.origin) * cu_pl.velocity > -100 ) // not moving away
			QSETV(OFS_RETURN, qbi::normalize(E(G->other)->origin - E(cu_pl)->origin));
			t1 = qdot(QV(OFS_RETURN), E(cu_pl)->velocity) > -100.0f;
		}
		if (t0 && t1)
		{
			// cu_oself = self;
			cu_oself = G->self;
			// self = other;
			G->self = G->other;
			// if (cu_visible(cu_pl)) // visible to the first player
			t0 = qc::cu_visible(cu_pl) != 0.0f;
			if (t0)
			{
				// self = cu_oself;
				G->self = cu_oself;
				// return cu_TRUE;
				return QRET(G->TRUE_);
			}
			// self = cu_oself;
			G->self = cu_oself;
		}
		// cu_cl++;
		cu_cl = cu_cl + 1.0f;
	}
	// }
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_plats.qc:192
void cu_plat_center_touch ()
{
	QCPP_ENTERF(22523, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.state == cu_STATE_BOTTOM)
	if (E(E(G->self)->enemy)->state == G->TRUE_)
	{
		// if (cu_plat_can_go())
		t0 = qc::cu_plat_can_go() != 0.0f;
		if (!QI(t0)) goto s805945;
		// cu_SUB_CallAsSelf(cu_plat_go_up, self.enemy);
		qc::cu_SUB_CallAsSelf(G->cu_plat_go_up, QI(QF(E(G->self)->enemy)));
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.enemy.state == cu_STATE_TOP)
	if (E(E(G->self)->enemy)->state == G->cVR_OffHand)
	{
		// self.enemy.nextthink = cu_max(self.enemy.nextthink, self.enemy.ltime + 1); // delay going down
		t0 = QF(E(G->self)->enemy);
		F(OFS_RETURN) = qc::cu_max(E(E(G->self)->enemy)->nextthink, E(E(G->self)->enemy)->ltime + 1.0f);
		QSETF(QI(t0), fld::nextthink, 805943, F(OFS_RETURN));
	}
	// }
s805945:
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:215
void cu_plat_trigger_use ()
{
	QCPP_ENTERF(22524, 2);
	// if (self.think)
	if (E(G->self)->think)
	{
		// return;  // already activated
		QCPP_LEAVE(); return;
	}
	// cu_plat_go_down();
	qc::cu_plat_go_down();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:223
void cu_plat_crush ()
{
	QCPP_ENTERF(22525, 2);
	// VR_CU_ShaftBlocked(other); // QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked(G->other);
	// if (self.dmg)
	if (E(G->self)->dmg != 0.0f)
	{
		// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
		qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	}
	// if (self.state == cu_STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// cu_plat_go_down ();
		qc::cu_plat_go_down();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.state == cu_STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// cu_plat_go_up ();
		qc::cu_plat_go_up();
		// }
		QCPP_LEAVE(); return;
	}
	// dprint("plat_crush: bad self.state\n");
	QBUILTIN(qb::dprint, QSTR(56759, "plat_crush: bad self.state\n"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:238
void cu_plat_force (int cu_p)
{
	QCPP_ENTERF(22526, 4);
	// if (cu_p.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(cu_p)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_p.state == cu_STATE_TOP || cu_p.state == cu_STATE_UP)
	if (E(cu_p)->state == G->cVR_OffHand || E(cu_p)->state == G->VR_ATT_DAGGER_)
	{
		// cu_SUB_CallAsSelf(cu_plat_go_down, cu_p);
		qc::cu_SUB_CallAsSelf(G->cu_plat_go_down, cu_p);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_SUB_CallAsSelf(cu_plat_go_up, cu_p);
	qc::cu_SUB_CallAsSelf(G->cu_plat_go_up, cu_p);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:247
void cu_plat_use ()
{
	QCPP_ENTERF(22527, 5);
	// self.use = cu_SUB_Null;
	QSETI(G->self, fld::use, 805995, G->cu_SUB_Null);
	// if (self.state != cu_STATE_UP)
	if (E(G->self)->state != G->VR_ATT_DAGGER_)
	{
		// dprint("plat_use: not in up state\n");
		QBUILTIN(qb::dprint, QSTR(75981, "plat_use: not in up state\n"));
	}
	// cu_plat_go_down();
	qc::cu_plat_go_down();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:255
void cu_plat_lock (float cu_unlock)
{
	QCPP_ENTERF(22528, 2);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.cu_trigger_field.touch = cu_plat_center_touch;
		QSETI(E(G->self)->cu_trigger_field, fld::touch, 806007, G->cu_plat_center_touch);
		// if (self.targetname != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null)))
		{
			// self.use = cu_plat_use;
			QSETI(G->self, fld::use, 806012, G->cu_plat_use);
		}
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_LOCKED);
		F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		QSETF(G->self, fld::cu_customflags, 806017, F(OFS_RETURN));
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_trigger_field.touch = cu_SUB_Null;
	QSETI(E(G->self)->cu_trigger_field, fld::touch, 806021, G->cu_SUB_Null);
	// self.use = cu_SUB_Null;
	QSETI(G->self, fld::use, 806023, G->cu_SUB_Null);
	// self.cu_customflags |= cu_CFL_LOCKED;
	QSETF(G->self, fld::cu_customflags, 806027, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:272
void cu_plat_finalize ()
{
	QCPP_ENTERF(22529, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_plat_spawn_inside_trigger (); // the "start moving" trigger
	qc::cu_plat_spawn_inside_trigger();
	// if (self.targetname != cu_string_null && !cu_door_getslocked(self))
	t0 = QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null));
	if (t0)
	{
		t1 = !qc::cu_door_getslocked(G->self);
	}
	if (QF(t0) && t1)
	{
		// setorigin (self, self.pos1);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
		// self.state = cu_STATE_UP;
		QSETF(G->self, fld::state, 806042, G->VR_ATT_DAGGER_);
		// self.use = cu_plat_use;
		QSETI(G->self, fld::use, 806044, G->cu_plat_use);
		// }
		QCPP_LEAVE(); return;
	}
	// setorigin (self, self.pos2);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 806050, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_plat (0 .5 .8) ? PLAT_LOW_TRIGGER
Plats are always drawn in the extended position, so they will light correctly.
If the plat is the target of another trigger or button, it will start out disabled in the top position until it is triggered, when it will lower and become a normal plat.
If the plat targets a trigger once/multiple/multiple_box, it will override the plat's default activation zone (consuming the trigger).

"PLAT_LOW_TRIGGER" activation zone will only be at the bottom of the movement course, instead of the whole vertical

"speed"		default 150
"lip"		implicitly determine the distance the plat moves
"height"	explicitly determine the distance the plat moves
"pos1"&"pos2"	directly override top and bottom positions - plat can be built anywhere else in the map
"wait"		time to pause at apex in seconds, default 3
"sounds"
	1: base fast
	2: chain slow (default if 0)
	-1: silent

Alt Target Pattern: 'target' upon rising, 'target2' upon reaching top, 'target3' upon descending, 'target4' upon reaching bottom.
*/
// copper/cu_plats.qc:342
void cu_func_plat ()
{
	QCPP_ENTERF(22530, 1);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// if (self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// self.sounds = 2;
		QSETF(G->self, fld::sounds, 806062, 2.0f);
	}
	// if (self.sounds == -1)
	if (E(G->self)->sounds == -1.0f)
	{
		// if (!self.noise)
		if (QCPP_SNOT(E(G->self)->noise))
		{
			// self.noise = ("misc/null.wav");
			QSETI(G->self, fld::noise, 806070, QSTR(54326, "misc/null.wav"));
		}
		// if (!self.noise1)
		if (QCPP_SNOT(E(G->self)->noise1))
		{
			// self.noise1 = ("misc/null.wav");
			QSETI(G->self, fld::noise1, 806075, QSTR(54326, "misc/null.wav"));
		}
		// cu_precache_sound_safe(self.noise);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
		// cu_precache_sound_safe(self.noise1);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise1)));
	}
	// if (self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// cu_precache_sound_safe ("plats/plat1.wav");
		qc::cu_precache_sound_safe(QSTR(56761, "plats/plat1.wav"));
		// cu_precache_sound_safe ("plats/plat2.wav");
		qc::cu_precache_sound_safe(QSTR(56762, "plats/plat2.wav"));
		// self.noise = "plats/plat1.wav";
		QSETI(G->self, fld::noise, 806088, QSTR(56761, "plats/plat1.wav"));
		// self.noise1 = "plats/plat2.wav";
		QSETI(G->self, fld::noise1, 806090, QSTR(56762, "plats/plat2.wav"));
	}
	// if (self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// cu_precache_sound_safe ("plats/medplat1.wav");
		qc::cu_precache_sound_safe(QSTR(56763, "plats/medplat1.wav"));
		// cu_precache_sound_safe ("plats/medplat2.wav");
		qc::cu_precache_sound_safe(QSTR(56764, "plats/medplat2.wav"));
		// self.noise = "plats/medplat1.wav";
		QSETI(G->self, fld::noise, 806099, QSTR(56763, "plats/medplat1.wav"));
		// self.noise1 = "plats/medplat2.wav";
		QSETI(G->self, fld::noise1, 806101, QSTR(56764, "plats/medplat2.wav"));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 806104, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 806106, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 806108, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 806110, G->AID_PLASMA_);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 150;
		QSETF(G->self, fld::speed, 806124, 150.0f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 3;
		QSETF(G->self, fld::wait, 806128, 3.0f);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 1.0f);
	QSETF(G->self, fld::dmg, 806133, F(OFS_RETURN));
	// if (!self.height)
	if (!QI(E(G->self)->height))
	{
		// if (self.distance)
		if (E(G->self)->distance != 0.0f)
		{
			// self.height = self.distance;
			t1 = QCPP_ADDRESS(G->self, fld::height, 806141);
			QCPP_STOREP(t1, QI(E(G->self)->distance));
			// else
			// if (!self.lip) self.lip = 8;
		}
		else
		{
			if (!QI(E(G->self)->lip))
			{
				QSETF(G->self, fld::lip, 806146, 8.0f);
			}
			// self.height = self.size_z - self.lip;
			t0 = E(G->self)->size.z - E(G->self)->lip;
			t1 = QCPP_ADDRESS(G->self, fld::height, 806151);
			QCPP_STOREP(t1, QI(t0));
			// if (!self.height)
		}
	}
	if (!QI(E(G->self)->height))
	{
		// dprint("\bwarning:\b func_plat had 0 height - are you using lip correctly?");
		QBUILTIN(qb::dprint, QSTR(75982, "........ func_plat had 0 height - are you using lip correctl..."));
		// self.height = self.size_z;
		t1 = QCPP_ADDRESS(G->self, fld::height, 806158);
		QCPP_STOREP(t1, QI(E(G->self)->size.z));
	}
	// if (!self.pos1 && !self.pos2)
	t0 = qvnot(E(G->self)->pos1);
	if (QI(t0))
	{
		t1 = QI(qvnot(E(G->self)->pos2));
	}
	if (t0 && QF(t1))
	{
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 806168, E(G->self)->origin);
		// self.pos2 = self.origin;
		QSETV3(G->self, fld::pos2, 806171, E(G->self)->origin);
		// if (self.height)
		if (E(G->self)->height != 0.0f)
		{
			// self.pos2_z = self.origin_z - self.height;
			t0 = E(G->self)->origin.z - E(G->self)->height;
			QSETF(G->self, fld::pos2_z, 806179, t0);
		}
		// self.blocked = cu_plat_crush;
	}
	QSETI(G->self, fld::blocked, 806181, G->cu_plat_crush);
	// self.use = cu_plat_trigger_use;
	QSETI(G->self, fld::use, 806183, G->cu_plat_trigger_use);
	// self.cu_lock = cu_plat_lock;
	QSETI(G->self, fld::cu_lock, 806185, G->cu_plat_lock);
	// self.think = cu_plat_finalize;
	QSETI(G->self, fld::think, 806187, G->cu_plat_finalize);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 806191, E(G->self)->ltime + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:432
void cu_train_sounds ()
{
	QCPP_ENTERF(22531, 3);
	// if (self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// if (!self.noise)
		if (QCPP_SNOT(E(G->self)->noise))
		{
			// self.noise = ("misc/null.wav");
			QSETI(G->self, fld::noise, 806200, QSTR(54326, "misc/null.wav"));
		}
		// if (!self.noise1)
		if (QCPP_SNOT(E(G->self)->noise1))
		{
			// self.noise1 = ("misc/null.wav");
			QSETI(G->self, fld::noise1, 806205, QSTR(54326, "misc/null.wav"));
		}
		// cu_precache_sound_safe(self.noise);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
		// cu_precache_sound_safe(self.noise1);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise1)));
	}
	// if (self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise = ("plats/train2.wav");
		QSETI(G->self, fld::noise, 806214, QSTR(56767, "plats/train2.wav"));
		// cu_precache_sound_safe ("plats/train2.wav");
		qc::cu_precache_sound_safe(QSTR(56767, "plats/train2.wav"));
		// self.noise1 = ("plats/train1.wav");
		QSETI(G->self, fld::noise1, 806218, QSTR(56768, "plats/train1.wav"));
		// cu_precache_sound_safe ("plats/train1.wav");
		qc::cu_precache_sound_safe(QSTR(56768, "plats/train1.wav"));
	}
	// if (self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// cu_precache_sound_safe ("plats/plat1.wav");
		qc::cu_precache_sound_safe(QSTR(56761, "plats/plat1.wav"));
		// cu_precache_sound_safe ("plats/plat2.wav");
		qc::cu_precache_sound_safe(QSTR(56762, "plats/plat2.wav"));
		// self.noise1 = "plats/plat1.wav";
		QSETI(G->self, fld::noise1, 806229, QSTR(56761, "plats/plat1.wav"));
		// self.noise = "plats/plat2.wav";
		QSETI(G->self, fld::noise, 806231, QSTR(56762, "plats/plat2.wav"));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:480
void cu_flytrain_ghost_die ()
{
	QCPP_ENTERF(22532, 3);
	// if (self.owner.cu_th_melee)
	if (E(E(G->self)->owner)->cu_th_melee)
	{
		// cu_SUB_CallAsSelf(self.owner.cu_th_melee, self.owner);
		qc::cu_SUB_CallAsSelf(QI(QF(E(E(G->self)->owner)->cu_th_melee)), QI(QF(E(G->self)->owner)));
		// else
		// remove(self.owner);
	}
	else
	{
		QBUILTIN(qb::remove, QF(E(G->self)->owner));
		// remove(self);
	}
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:489
void cu_flytrain_ghost_resume ()
{
	QCPP_ENTERF(22533, 3);
	// if (self.state == cu_STATE_OFF) // already deactivated
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.pos2)
	if (!qvnot(E(G->self)->pos2))
	{
		// cu_SUB_CalcMoveCurveSeg();
		qc::cu_SUB_CalcMoveCurveSeg();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_SUB_CalcMove (self.enemy.origin - self.movedir, self.speed, self.cu_th_stand);
	qc::cu_SUB_CalcMove(E(E(G->self)->enemy)->origin - E(G->self)->movedir, E(G->self)->speed, QI(QF(E(G->self)->cu_th_stand)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:500
void cu_flytrain_ghost_blocked ()
{
	QCPP_ENTERF(22534, 3);
	float t0;
	// if (self.state == cu_STATE_OFF) // already deactivated
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.velocity = cu_VEC_ORIGIN;
	QSETV3(G->self, fld::velocity, 806269, G->VEC_ORIGIN_);
	// self.think = cu_flytrain_ghost_resume;
	QSETI(G->self, fld::think, 806271, G->cu_flytrain_ghost_resume);
	// self.nextthink = cu_localtime(self) + 0.05;
	t0 = qc::cu_localtime(G->self) + 0.0500000007f;
	QSETF(G->self, fld::nextthink, 806276, t0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:510
void cu_flytrain_blocked ()
{
	QCPP_ENTERF(22535, 4);
	// if (self.cu_buddy.state == cu_STATE_ON)
	if (E(E(G->self)->cu_buddy)->state == G->TRUE_)
	{
		// cu_SUB_CallAsSelf(cu_flytrain_ghost_blocked, self.cu_buddy);
		qc::cu_SUB_CallAsSelf(G->cu_flytrain_ghost_blocked, QI(QF(E(G->self)->cu_buddy)));
	}
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + self.cu_dmgtime;
	QSETF(G->self, fld::cu_attack_finished, 806292, G->time + E(G->self)->cu_dmgtime);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:521
void cu_flytrain_killed ()
{
	QCPP_ENTERF(22536, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// cu_activator = cu_damage_attacker;
	G->cu_activator = G->cu_damage_attacker;
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 806308, E(G->self)->max_health);
	// cu_SUB_CallAsSelf(cu_train_use, self.cu_buddy);
	qc::cu_SUB_CallAsSelf(G->cu_train_use, QI(QF(E(G->self)->cu_buddy)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:529
void cu_flytrain_think ()
{
	QCPP_ENTERF(22537, 8);
	float cu_d, cu_t;
	int t0;
	glm::vec3 cu_ang = QV(77400); // (read before written on a path: the VM's slot)
	glm::vec3 cu_delta, cu_wishvel, v0;
	// self.takedamage = self.cu_buddy.takedamage;
	QSETF(G->self, fld::takedamage, 806316, E(E(G->self)->cu_buddy)->takedamage);
	// if (self.cu_buddy.teleport_time)
	if (E(E(G->self)->cu_buddy)->teleport_time != 0.0f)
	{
		// self.cu_buddy.teleport_time = 0;
		QSETF(E(G->self)->cu_buddy, fld::teleport_time, 806323, 0.0f);
		// setorigin(self, self.cu_buddy.origin - self.movedir);
		QBUILTIN(qb::setorigin, G->self, E(E(G->self)->cu_buddy)->origin - E(G->self)->movedir);
		// self.velocity = self.cu_buddy.velocity;
		v0 = E(E(G->self)->cu_buddy)->velocity;
		QSETV3(G->self, fld::velocity, 806334, v0);
		// else
		// cu_t = cu_localtime(self) + self.lip;
	}
	else
	{
		F(OFS_RETURN) = qc::cu_localtime(G->self);
		cu_t = F(OFS_RETURN) + E(G->self)->lip;
		// cu_ang_y = (cu_sin(self.dest_x * cu_t) + cu_cos(self.dest_y * cu_t)) * 90 + cu_t;
		F(OFS_RETURN) = qc::cu_sin(E(G->self)->dest.x * cu_t);
		F(OFS_PARM0) = E(G->self)->dest.y * cu_t;
		t0 = QI(F(OFS_RETURN));
		QCPP_CALL(806347, 1, qct::cu_cos);
		cu_ang.y = ((QF(t0) + F(OFS_RETURN)) * 90.0f) + cu_t;
		// cu_d = cu_cos(cu_t * self.dest_z);
		cu_d = qc::cu_cos(cu_t * E(G->self)->dest.z);
		// cu_ang_z = cu_d * 180;
		cu_ang.z = cu_d * 180.0f;
		// makevectors(cu_ang);
		QBUILTIN(qb::makevectors, cu_ang);
		// self.pos1 = v_forward * self.cu_width * cu_d;
		v0 = (G->v_forward * E(G->self)->cu_width) * cu_d;
		QSETV3(G->self, fld::pos1, 806361, v0);
		// self.pos1_z = v_right_z * self.height;
		QSETF(G->self, fld::pos1_z, 806365, G->v_right.z * E(G->self)->height);
		// cu_delta = (self.cu_buddy.origin + self.pos1) - self.origin - self.movedir;
		v0 = E(E(G->self)->cu_buddy)->origin + E(G->self)->pos1;
		v0 = v0 - E(G->self)->origin;
		cu_delta = v0 - E(G->self)->movedir;
		// cu_wishvel = self.cu_buddy.velocity + cu_delta;
		cu_wishvel = E(E(G->self)->cu_buddy)->velocity + cu_delta;
		// self.velocity = (self.velocity * 4 + cu_wishvel) * 0.2;
		QSETV3(G->self, fld::velocity, 806382, ((E(G->self)->velocity * 4.0f) + cu_wishvel) * 0.200000003f);
		// self.nextthink = cu_localtime(self) + 0.05;
	}
	t0 = QI(qc::cu_localtime(G->self) + 0.0500000007f);
	QSETF(G->self, fld::nextthink, 806387, QF(t0));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:563
void cu_flytrain_init ()
{
	QCPP_ENTERF(22538, 7);
	// setorigin (self, self.cu_buddy.origin - self.movedir);
	QBUILTIN(qb::setorigin, G->self, E(E(G->self)->cu_buddy)->origin - E(G->self)->movedir);
	// self.think = cu_flytrain_think;
	QSETI(G->self, fld::think, 806397, G->cu_flytrain_think);
	// cu_flytrain_think();
	qc::cu_flytrain_think();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:570
void cu_flytrain_setup ()
{
	QCPP_ENTERF(22539, 1);
	int t0;
	glm::vec3 v0;
	// self.cu_buddy = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::cu_buddy, 806402, I(OFS_RETURN));
	// self.cu_buddy.spawnflags = self.spawnflags | cu_TRAIN_INHERIT | cu_TRAIN_SMOOTHSPEED; // flytrains always inherit speed
	QSETF(E(G->self)->cu_buddy, fld::spawnflags, 806408, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->TRUE_) | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// self.cu_buddy.speed = self.speed;
	QSETF(E(G->self)->cu_buddy, fld::speed, 806412, E(G->self)->speed);
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 2.0f);
	QSETF(G->self, fld::dmg, 806417, F(OFS_RETURN));
	// if (!self.cu_dmgtime)
	if (!QI(E(G->self)->cu_dmgtime))
	{
		// self.cu_dmgtime = 0.5;
		QSETF(G->self, fld::cu_dmgtime, 806421, 0.5f);
	}
	// self.cu_buddy.pausetime = self.pausetime;
	QSETF(E(G->self)->cu_buddy, fld::pausetime, 806425, E(G->self)->pausetime);
	// self.cu_buddy.health = self.health;
	QSETF(E(G->self)->cu_buddy, fld::health, 806429, E(G->self)->health);
	// self.cu_buddy.sounds = self.sounds;
	QSETF(E(G->self)->cu_buddy, fld::sounds, 806433, E(G->self)->sounds);
	// self.cu_buddy.solid = -1;
	QSETF(E(G->self)->cu_buddy, fld::solid, 806436, -1.0f);
	// if (!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// cu_dprint3("flytrain without a target at ", vtos(self.origin + self.movedir), " will hover in place\n");
		QBUILTIN(qb::vtos, E(G->self)->origin + E(G->self)->movedir);
		qc::cu_dprint3(QSTR(75983, "flytrain without a target at "), QI(F(OFS_RETURN)), QSTR(75984, " will hover in place\n"));
		// self.cu_buddy.enemy = spawn();
		t0 = E(G->self)->cu_buddy;
		QBUILTIN(qb::spawn);
		QSETI(t0, fld::enemy, 806451, I(OFS_RETURN));
		// setorigin(self.cu_buddy.enemy, self.origin + self.movedir);
		QBUILTIN(qb::setorigin, QF(E(E(G->self)->cu_buddy)->enemy), E(G->self)->origin + E(G->self)->movedir);
		// self.cu_buddy.enemy.classname = "path_corner";
		QSETI(E(E(G->self)->cu_buddy)->enemy, fld::classname, 806462, QSTR(55363, "path_corner"));
		// self.cu_buddy.enemy.wait = -1;
		QSETF(E(E(G->self)->cu_buddy)->enemy, fld::wait, 806466, -1.0f);
	}
	// cu_SUB_CopyTargets(self.cu_buddy);
	qc::cu_SUB_CopyTargets(QI(QF(E(G->self)->cu_buddy)));
	// self.cu_buddy.targetname = self.targetname;
	QSETI(E(G->self)->cu_buddy, fld::targetname, 806472, E(G->self)->targetname);
	// self.cu_buddy.owner = self;
	QSETI(E(G->self)->cu_buddy, fld::owner, 806475, G->self);
	// cu_SUB_CallAsSelf(cu_func_train_point, self.cu_buddy);
	qc::cu_SUB_CallAsSelf(G->cu_func_train_point, QI(QF(E(G->self)->cu_buddy)));
	// self.cu_buddy.classname = "func_flytrain_ghost";
	QSETI(E(G->self)->cu_buddy, fld::classname, 806481, QSTR(75985, "func_flytrain_ghost"));
	// self.cu_buddy.cu_th_stand = cu_train_wait;
	QSETI(E(G->self)->cu_buddy, fld::cu_th_stand, 806484, G->cu_train_wait);
	// self.cu_buddy.cu_th_melee = cu_flytrain_ghost_die;
	QSETI(E(G->self)->cu_buddy, fld::cu_th_melee, 806487, G->cu_flytrain_ghost_die);
	// self.cu_width = cu_zeroconvertdefault(self.cu_width, 8);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->cu_width, 8.0f);
	QSETF(G->self, fld::cu_width, 806492, F(OFS_RETURN));
	// self.height = cu_zeroconvertdefault(self.height, 8);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->height, 8.0f);
	QSETF(G->self, fld::height, 806497, F(OFS_RETURN));
	// self.max_health = 0;
	QSETF(G->self, fld::max_health, 806499, 0.0f);
	// self.blocked = cu_flytrain_blocked;
	QSETI(G->self, fld::blocked, 806501, G->cu_flytrain_blocked);
	// self.solid = cu_zeroconvertdefault(self.solid, cu_SOLID_BSP);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::solid, 806506, F(OFS_RETURN));
	// if (!self.solid)
	if (!QI(E(G->self)->solid))
	{
		// self.movetype = cu_MOVETYPE_NOCLIP;
		QSETF(G->self, fld::movetype, 806510, G->FL_CLIENT_);
		// else
		// self.movetype = cu_MOVETYPE_PUSH;
	}
	else
	{
		QSETF(G->self, fld::movetype, 806513, G->AID_PLASMA_);
		// if (self.health)
		if (E(G->self)->health != 0.0f)
		{
			// self.max_health = self.health;
			QSETF(G->self, fld::max_health, 806519, E(G->self)->health);
			// self.cu_th_die = cu_flytrain_killed;
			QSETI(G->self, fld::cu_th_die, 806521, G->cu_flytrain_killed);
			// self.takedamage = cu_DAMAGE_YES;
			QSETF(G->self, fld::takedamage, 806523, G->TRUE_);
		}
		// self.dest_x = 3 + random();
	}
	t0 = QI(3.0f + qbi::random());
	QSETF(G->self, fld::dest_x, 806527, QF(t0));
	// self.dest_y = 1 + random();
	t0 = QI(1.0f + qbi::random());
	QSETF(G->self, fld::dest_y, 806531, QF(t0));
	// self.dest_z = 4 + random();
	t0 = QI(4.0f + qbi::random());
	QSETF(G->self, fld::dest_z, 806535, QF(t0));
	// if (self.speed2 <= 0) self.speed2 = 10;
	if (E(G->self)->speed2 <= 0.0f)
	{
		QSETF(G->self, fld::speed2, 806540, 10.0f);
	}
	// self.dest *= self.speed2;
	v0 = E(G->self)->dest * E(G->self)->speed2;
	QSETV3(G->self, fld::dest_x, 806545, v0);
	// self.lip = random() * 20;
	t0 = QI(qbi::random() * 20.0f);
	QSETF(G->self, fld::lip, 806549, QF(t0));
	// self.think = cu_flytrain_init; // wait for buddy to call train_find
	QSETI(G->self, fld::think, 806551, G->cu_flytrain_init);
	// self.nextthink = cu_localtime(self) + 0.25; // magic amount of time :|
	t0 = QI(qc::cu_localtime(G->self) + 0.25f);
	QSETF(G->self, fld::nextthink, 806556, QF(t0));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_flytrain (0 .5 .8) ? - TOGGLE
Acts as a func_train with PATH_SPEED and SMOOTH_SPEED set, with additional random motion and and gentle smoothing at stops, starts, and hard corners.

"width"		Horizontal drift range, default 8 (-1 for 0)
"height"	Vertical drift range, default 8 (-1 for 0)
"lip"		Length of 'leash', default 64 (increase if train jumps around at high speeds)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:662
void cu_func_flytrain ()
{
	QCPP_ENTERF(22540, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// dprint("in flytrain\n");
	QBUILTIN(qb::dprint, QSTR(75986, "in flytrain\n"));
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.movedir = (self.mins + self.maxs) * 0.5;
	QSETV3(G->self, fld::movedir, 806578, (E(G->self)->mins + E(G->self)->maxs) * 0.5f);
	// cu_flytrain_setup();
	qc::cu_flytrain_setup();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_flytrain_point (0 .5 .8) (-8 -8 -8) (8 8 8) - TOGGLE
Acts as a func_train with PATH_SPEED and SMOOTH_SPEED set, with additional random motion and and gentle smoothing at stops, starts, and hard corners.

"model"		model to use
"width"		Horizontal drift range, default 8 (-1 for 0)
"height"	Vertical drift range, default 8 (-1 for 0)
"lip"		Length of 'leash', default 64 (increase if train jumps around at high speeds)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:696
void cu_func_flytrain_point ()
{
	QCPP_ENTERF(22541, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.classname = "func_flytrain";
	QSETI(G->self, fld::classname, 806595, QSTR(75987, "func_flytrain"));
	// self.movedir = '0 0 0';
	QSETV3(G->self, fld::movedir, 806597, glm::vec3(0.0f, 0.0f, 0.0f));
	// cu_flytrain_setup();
	qc::cu_flytrain_setup();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:711
void cu_train_blocked ()
{
	QCPP_ENTERF(22542, 2);
	// VR_CU_ShaftBlocked(other); // QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked(G->other);
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + self.cu_dmgtime;
	QSETF(G->self, fld::cu_attack_finished, 806609, G->time + E(G->self)->cu_dmgtime);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:720
void cu_train_killed ()
{
	QCPP_ENTERF(22543, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// cu_activator = cu_damage_attacker;
	G->cu_activator = G->cu_damage_attacker;
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 806625, E(G->self)->max_health);
	// cu_train_use();
	qc::cu_train_use();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:728
void cu_train_lock (float cu_unlock)
{
	QCPP_ENTERF(22544, 2);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_LOCKED);
		F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		QSETF(G->self, fld::cu_customflags, 806634, F(OFS_RETURN));
		// if (self.max_health)
		if (!(E(G->self)->max_health != 0.0f)) goto s806651;
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 806640, E(G->self)->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 806642, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_customflags |= cu_CFL_LOCKED;
	QSETF(G->self, fld::cu_customflags, 806647, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.takedamage = cu_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 806649, 0.0f);
	// }
s806651:
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:746
void cu_train_off ()
{
	QCPP_ENTERF(22545, 6);
	// self.state = cu_STATE_OFF;
	QSETF(G->self, fld::state, 806652, 0.0f);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 806663, E(G->self)->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 806665, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:756
void cu_train_on ()
{
	QCPP_ENTERF(22546, 5);
	float t1;
	int t0;
	// self.state = cu_STATE_ON;
	QSETF(G->self, fld::state, 806668, G->TRUE_);
	// if (self.max_health && !(self.spawnflags & cu_TRAIN_TOGGLE))
	t0 = QI(E(G->self)->max_health);
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (QF(t0) && t1)
	{
		// self.takedamage = cu_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 806678, 0.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:763
void cu_train_use ()
{
	QCPP_ENTERF(22547, 6);
	float t1;
	int t0;
	glm::vec3 v0;
	// self.aiment = cu_activator; // .enemy is used so we store activating player here
	QSETI(G->self, fld::aiment, 806681, G->cu_activator);
	// if ((self.spawnflags & cu_TRAIN_TOGGLE) && (self.origin + self.movedir) != self.enemy.origin)
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		v0 = E(G->self)->origin + E(G->self)->movedir;
		t1 = qvne(v0, E(E(G->self)->enemy)->origin);
	}
	if (QF(t0) && t1)
	{
		// if (self.state == cu_STATE_ON)
		if (E(G->self)->state == G->TRUE_)
		{
			// cu_train_off();
			qc::cu_train_off();
			// self.velocity = cu_VEC_ORIGIN;
			QSETV3(G->self, fld::velocity, 806699, G->VEC_ORIGIN_);
			// self.nextthink = 0;
			QSETF(G->self, fld::nextthink, 806701, 0.0f);
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_train_on();
		qc::cu_train_on();
		// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		// if (self.pos2)
		if (!qvnot(E(G->self)->pos2))
		{
			// cu_SUB_CalcMoveCurveSeg();
			qc::cu_SUB_CalcMoveCurveSeg();
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_SUB_CalcMove (self.enemy.origin - self.movedir, self.speed, self.cu_th_stand);
		qc::cu_SUB_CalcMove(E(E(G->self)->enemy)->origin - E(G->self)->movedir, E(G->self)->speed, QI(QF(E(G->self)->cu_th_stand)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.state == cu_STATE_ON) // already activated
	if (E(G->self)->state == G->TRUE_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_train_next();
	qc::cu_train_next();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:793
void cu_train_wait ()
{
	QCPP_ENTERF(22548, 4);
	int cu_corner;
	// entity cu_corner = self.enemy;
	cu_corner = E(G->self)->enemy;
	// if (cu_corner.wait)
	if (E(cu_corner)->wait != 0.0f)
	{
		// self.wait = cu_corner.wait;
		QSETF(G->self, fld::wait, 806742, E(cu_corner)->wait);
		// else
		// self.wait = self.pausetime;
	}
	else
	{
		QSETF(G->self, fld::wait, 806746, E(G->self)->pausetime);
		// cu_activator = self.aiment;
	}
	G->cu_activator = E(G->self)->aiment;
	// if (cu_activator.classname != "player")
	if (QI(QCPP_SNE(E(G->cu_activator)->classname, QSTR(53483, "player"))))
	{
		// cu_activator = cu_get_closest_client();
		G->cu_activator = qc::cu_get_closest_client();
		// self.aiment = cu_activator;
		QSETI(G->self, fld::aiment, 806754, G->cu_activator);
	}
	// cu_SUB_UseTargetsAlt(cu_target2);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target2);
	// if (self.wait == -1)
	if (E(G->self)->wait == -1.0f)
	{
		// cu_train_off();
		qc::cu_train_off();
		// self.use = cu_train_use;
		QSETI(G->self, fld::use, 806762, G->cu_train_use);
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// else if (self.wait > 0)
	}
	else if (E(G->self)->wait > 0.0f)
	{
		// cu_train_off(); // allow triggering while waiting
		qc::cu_train_off();
		// self.think = cu_train_next;
		QSETI(G->self, fld::think, 806775, G->cu_train_next);
		// self.nextthink = cu_localtime(self) + self.wait;
		F(OFS_RETURN) = qc::cu_localtime(G->self);
		QSETF(G->self, fld::nextthink, 806781, F(OFS_RETURN) + E(G->self)->wait);
		// if (self.wait > 0.1)
		if (E(G->self)->wait > 0.100000001f)
		{
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		}
		// else  // self.wait is 0 or a garbage value
		// cu_train_next();
	}
	else
	{
		qc::cu_train_next();
		// cu_SUB_UseEntTargets(cu_corner);
	}
	qc::cu_SUB_UseEntTargets(cu_corner);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:835
void cu_train_next ()
{
	QCPP_ENTERF(22549, 3);
	float cu_dspeed, cu_segs;
	int cu_ctrl = I(77413); // (read before written on a path: the VM's slot)
	int cu_corner, t0, t1;
	glm::vec3 cu_travel, v0;
	// cu_corner = cu_findunlockedtarget(self.enemy, world);
	cu_corner = qc::cu_findunlockedtarget(QI(QF(E(G->self)->enemy)), G->world);
	// if (!cu_corner)
	if (!cu_corner)
	{
		// dprint("train_next: no next target\n");
		QBUILTIN(qb::dprint, QSTR(75988, "train_next: no next target\n"));
		// if (self.cu_th_melee)
		if (E(G->self)->cu_th_melee)
		{
			// self.cu_th_melee();
			QCALLD(E(G->self)->cu_th_melee);
			// else
			// remove(self);
		}
		else
		{
			QBUILTIN(qb::remove, G->self);
			// cu_SUB_UseTargetsAlt(cu_target4);
		}
		qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_oldenemy = self.enemy;
	t1 = QCPP_ADDRESS(G->self, fld::cu_oldenemy, 806815);
	QCPP_STOREP(t1, E(G->self)->enemy);
	// if (cu_corner.spawnflags & 16)
	if ((float)((int)E(cu_corner)->spawnflags & (int)16.0f) != 0.0f)
	{
		// cu_ctrl = cu_corner;
		cu_ctrl = cu_corner;
		// cu_corner = cu_findunlockedtarget(cu_ctrl, world);
		cu_corner = qc::cu_findunlockedtarget(cu_ctrl, G->world);
		// if (!cu_corner)
		if (!cu_corner)
		{
			// dprint("train_next: no next target after curve point\n");
			QBUILTIN(qb::dprint, QSTR(75989, "train_next: no next target after curve point\n"));
			// if (self.cu_th_melee)
			if (E(G->self)->cu_th_melee)
			{
				// self.cu_th_melee();
				QCALLD(E(G->self)->cu_th_melee);
				// else
				// remove(self);
			}
			else
			{
				QBUILTIN(qb::remove, G->self);
				// cu_SUB_UseTargetsAlt(cu_target4);
			}
			qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.enemy = cu_corner;
	}
	QSETI(G->self, fld::enemy, 806839, cu_corner);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
	// cu_train_on();
	qc::cu_train_on();
	// if (self.cu_oldenemy.speed == -1)
	if (E(E(G->self)->cu_oldenemy)->speed == -1.0f)
	{
		// setorigin(self, cu_corner.origin - self.movedir);
		QBUILTIN(qb::setorigin, G->self, E(cu_corner)->origin - E(G->self)->movedir);
		// self.teleport_time = time;
		QSETF(G->self, fld::teleport_time, 806854, G->time);
		// self.cu_th_stand();
		QCALLD(E(G->self)->cu_th_stand);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.cu_oldenemy.speed > 0 && self.spawnflags & cu_TRAIN_INHERIT)
	t0 = QI(E(E(G->self)->cu_oldenemy)->speed > 0.0f);
	if (t0)
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	}
	if (QF(t0) && QF(t1))
	{
		// self.speed = self.cu_oldenemy.speed;
		QSETF(G->self, fld::speed, 806869, E(E(G->self)->cu_oldenemy)->speed);
	}
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// if (cu_ctrl)
	if (cu_ctrl)
	{
		// if ((self.spawnflags & cu_TRAIN_INHERIT) && (self.spawnflags & cu_TRAIN_SMOOTHSPEED) && cu_corner.speed > 0)
		t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(E(cu_corner)->speed > 0.0f);
		}
		if (QF(t0) && QF(t1))
		{
			// cu_dspeed = cu_corner.speed;
			cu_dspeed = E(cu_corner)->speed;
			// else
			// cu_dspeed = self.speed;
		}
		else
		{
			cu_dspeed = E(G->self)->speed;
			// if (cu_ctrl.count)
		}
		if (E(cu_ctrl)->count != 0.0f)
		{
			// cu_segs = cu_ctrl.count;
			cu_segs = E(cu_ctrl)->count;
			// else
			// cu_segs = ceil(6 * cu_bez_lenApprox(self.origin + self.movedir, cu_ctrl.origin, cu_corner.origin) / ((self.speed + cu_dspeed) / 2));
		}
		else
		{
			t0 = QI(6.0f * qc::cu_bez_lenApprox(E(G->self)->origin + E(G->self)->movedir, E(cu_ctrl)->origin, E(cu_corner)->origin));
			cu_segs = qbi::ceil(QF(t0) / ((E(G->self)->speed + cu_dspeed) / 2.0f));
			// cu_SUB_CalcMoveCurve(cu_corner.origin - self.movedir, cu_ctrl.origin - self.movedir, cu_segs, self.speed, cu_dspeed, self.cu_th_stand);
		}
		v0 = E(cu_corner)->origin - E(G->self)->movedir;
		qc::cu_SUB_CalcMoveCurve(v0, E(cu_ctrl)->origin - E(G->self)->movedir, cu_segs, E(G->self)->speed, cu_dspeed, QI(QF(E(G->self)->cu_th_stand)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if ((self.spawnflags & cu_TRAIN_INHERIT) && (self.spawnflags & cu_TRAIN_SMOOTHSPEED) && self.enemy.speed > 0)
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(E(G->self)->enemy)->speed > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// vector cu_travel = (cu_corner.origin - self.movedir) - self.origin;
		v0 = E(cu_corner)->origin - E(G->self)->movedir;
		cu_travel = v0 - E(G->self)->origin;
		// cu_segs = cu_max( 2, floor( vlen(cu_travel) / 64 ) ); // pick an intelligent segment count
		F(OFS_RETURN) = qbi::floor(qbi::vlen(cu_travel) / 64.0f);
		cu_segs = qc::cu_max(2.0f, F(OFS_RETURN));
		// cu_SUB_CalcMoveCurve(cu_corner.origin - self.movedir, self.origin + cu_travel * 0.5, cu_segs, self.speed, self.enemy.speed, self.cu_th_stand);
		v0 = E(cu_corner)->origin - E(G->self)->movedir;
		qc::cu_SUB_CalcMoveCurve(v0, E(G->self)->origin + (cu_travel * 0.5f), cu_segs, E(G->self)->speed, E(E(G->self)->enemy)->speed, QI(QF(E(G->self)->cu_th_stand)));
		// }
		QCPP_LEAVE(); return;
	}
	// cu_SUB_CalcMove (cu_corner.origin - self.movedir, self.speed, self.cu_th_stand);
	qc::cu_SUB_CalcMove(E(cu_corner)->origin - E(G->self)->movedir, E(G->self)->speed, QI(QF(E(G->self)->cu_th_stand)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:913
void cu_func_train_find ()
{
	QCPP_ENTERF(22550, 2);
	float t1;
	int t0;
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// self.enemy = cu_findunlockedtarget(self, world);
		I(OFS_RETURN) = qc::cu_findunlockedtarget(G->self, G->world);
		QSETI(G->self, fld::enemy, 806980, I(OFS_RETURN));
	}
	// setorigin (self, self.enemy.origin - self.movedir);
	QBUILTIN(qb::setorigin, G->self, E(E(G->self)->enemy)->origin - E(G->self)->movedir);
	// if ((self.spawnflags & cu_TRAIN_INHERIT) && self.enemy.speed > 0)
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->speed > 0.0f;
	}
	if (QF(t0) && t1)
	{
		// self.speed = self.enemy.speed;
		QSETF(G->self, fld::speed, 807000, E(E(G->self)->enemy)->speed);
	}
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ(E(G->self)->targetname, G->cu_string_null))
	{
		// cu_train_wait(); // still go through wait in case we start at a wait -1 corner
		qc::cu_train_wait();
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:928
void cu_func_train_setup ()
{
	QCPP_ENTERF(22551, 2);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 807009, 100.0f);
	}
	// if (!self.target && !self.enemy)
	t0 = QCPP_SNOT(E(G->self)->target);
	if (QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(G->self)->enemy));
	}
	if (t0 && QF(t1))
	{
		// objerror("func_train without a target");
		QBUILTIN(qb::objerror, QSTR(56766, "func_train without a target"));
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 2.0f);
	QSETF(G->self, fld::dmg, 807023, F(OFS_RETURN));
	// if (!self.cu_dmgtime)
	if (!QI(E(G->self)->cu_dmgtime))
	{
		// self.cu_dmgtime = 0.5;
		QSETF(G->self, fld::cu_dmgtime, 807027, 0.5f);
	}
	// self.pausetime = cu_zeroconvertdefault(self.pausetime, 0.1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->pausetime, 0.100000001f);
	QSETF(G->self, fld::pausetime, 807032, F(OFS_RETURN));
	// self.wait = 0; // this is american mcgee's fault
	QSETF(G->self, fld::wait, 807034, 0.0f);
	// cu_train_sounds();
	qc::cu_train_sounds();
	// self.solid = cu_zeroconvertdefault(self.solid, cu_SOLID_BSP);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::solid, 807040, F(OFS_RETURN));
	// if (!self.solid)
	if (!QI(E(G->self)->solid))
	{
		// self.movetype = cu_MOVETYPE_NOCLIP;
		QSETF(G->self, fld::movetype, 807044, G->FL_CLIENT_);
		// else
		// self.movetype = cu_MOVETYPE_PUSH;
	}
	else
	{
		QSETF(G->self, fld::movetype, 807047, G->AID_PLASMA_);
		// self.blocked = cu_train_blocked;
	}
	QSETI(G->self, fld::blocked, 807049, G->cu_train_blocked);
	// self.use = cu_train_use;
	QSETI(G->self, fld::use, 807051, G->cu_train_use);
	// self.cu_lock = cu_train_lock;
	QSETI(G->self, fld::cu_lock, 807053, G->cu_train_lock);
	// self.classname = "train";
	QSETI(G->self, fld::classname, 807055, QSTR(56769, "train"));
	// self.max_health = 0;
	QSETF(G->self, fld::max_health, 807057, 0.0f);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 807063, E(G->self)->health);
		// self.cu_th_die = cu_train_killed;
		QSETI(G->self, fld::cu_th_die, 807065, G->cu_train_killed);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 807067, G->TRUE_);
	}
	// cu_train_off();
	qc::cu_train_off();
	// self.think = cu_func_train_find;
	QSETI(G->self, fld::think, 807070, G->cu_func_train_find);
	// self.nextthink = cu_localtime(self) + 0.1;
	t0 = qc::cu_localtime(G->self) + 0.100000001f;
	QSETF(G->self, fld::nextthink, 807075, t0);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_train (0 .5 .8) ? PATH_SPEED TOGGLE SMOOTHSPEED
Trains are moving platforms that players can ride. Its origin is the min corner of the train. 
The train spawns at the first target it is pointing at. If the train is the target of a button or trigger, it will not begin moving until activated.
A train will fire all targets of a pathcorner on arrival.

Keys:
"speed"	default 100
"dmg"	default	2
"sounds"
	0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
	1) ratchet metal
	2) base plat
"pausetime"	pausetime at a pathcorner that doesn't specify a wait, default 0.1, -1 for continuous motion
"health" allow the train to be shot to trigger it whenever it could normally be triggered (toggle spawnflag applies)

Spawnflags:
PATH_SPEED: train will inherit 'speed' value from path_corners as it reaches them
If a path_corner's speed is -1, the func_train's move when LEAVING that corner will be to snap instantly to the next corner.
TOGGLE: allow starting/stopping motion anywhere on its path (default is to ignore triggerings when in motion)
SMOOTH_SPEED: if PATH_SPEED, train will smoothly blend to its destination's 'speed' as it travels to it

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:1014
void cu_func_train ()
{
	QCPP_ENTERF(22552, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_func_train_setup();
	qc::cu_func_train_setup();
	// self.cu_th_stand = cu_train_wait;
	QSETI(G->self, fld::cu_th_stand, 807083, G->cu_train_wait);
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.movedir = self.mins;
	QSETV3(G->self, fld::movedir, 807098, E(G->self)->mins);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_train_point (0 .5 .8) (-8 -8 -8) (8 8 8) PATH_SPEED
Trains are moving platforms that players can ride.
The targets origin specifies the min point of the train at each corner. The train spawns at the first target it is pointing at.
If the train is the target of a button or trigger, it will not begin moving until activated.
A train will fire all targets of a pathcorner on arrival.
Keys:
"model" model to use
"speed"	default 100
"dmg"	default	2
"sounds"
	0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
	1) ratchet metal
	2) base plat
"pausetime"	pausetime at a pathcorner that doesn't specify a wait, default 0.1, -1 for continuous motion

Spawnflags:
PATH_SPEED: train will inherit 'speed' value from path_corners as it reaches them

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:1067
void cu_func_train_point ()
{
	QCPP_ENTERF(22553, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_func_train_setup();
	qc::cu_func_train_setup();
	// self.cu_th_stand = cu_train_wait;
	QSETI(G->self, fld::cu_th_stand, 807106, G->cu_train_wait);
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.movedir = cu_VEC_ORIGIN;
	QSETV3(G->self, fld::movedir, 807120, G->VEC_ORIGIN_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:1114
void cu_func_bobbing_blocked ()
{
	QCPP_ENTERF(22554, 6);
	float t0;
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// if (self.spawnflags & cu_SFLAG_BOB_CRUSHER) // don't reverse
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.delay = (self.delay * -1) + 1 + (self.cu_length / self.wait);
	t0 = ((E(G->self)->delay * -1.0f) + 1.0f) + (E(G->self)->cu_length / E(G->self)->wait);
	QSETF(G->self, fld::delay, 807141, t0);
	// self.cu_search_time = time - self.delay * self.wait - self.cu_length;
	t0 = G->time - (E(G->self)->delay * E(G->self)->wait);
	t0 = t0 - E(G->self)->cu_length;
	QSETF(G->self, fld::cu_search_time, 807149, t0);
	// cu_func_bobbing_think();
	qc::cu_func_bobbing_think();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:1135
void cu_func_bobbing_use ()
{
	QCPP_ENTERF(22555, 5);
	int t0;
	// self.think = cu_func_bobbing_think;
	QSETI(G->self, fld::think, 807153, G->cu_func_bobbing_think);
	// if (self.state == 2) // a future stop was requested but we never reached it
	if (E(G->self)->state == 2.0f)
	{
		// self.state = 1;  // go back to being plain old 'on'
		QSETF(G->self, fld::state, 807158, 1.0f);
		// else
		// self.state = !self.state;
	}
	else
	{
		QSETF(G->self, fld::state, 807163, !E(G->self)->state);
		// if (self.state) // start immediately
	}
	if (E(G->self)->state != 0.0f)
	{
		// self.cu_search_time = time - self.delay * self.wait;
		t0 = QI(G->time - (E(G->self)->delay * E(G->self)->wait));
		QSETF(G->self, fld::cu_search_time, 807172, QF(t0));
		// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM); // move
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		// self.think();
		QCALLD(E(G->self)->think);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_SFLAG_BOB_STOP) // stop at an apex, not immediately
	if ((float)((int)E(G->self)->spawnflags & (int)G->SVC_FOUNDSECRET_) != 0.0f)
	{
		// self.state = 2;
		QSETF(G->self, fld::state, 807187, 2.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM); // cut off move sound with stop sound
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 807196, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:1163
glm::vec3 cu_func_bobbing_pos (float cu_phase)
{
	QCPP_ENTERF(22556, 2);
	float cu_cosD, t0;
	glm::vec3 cu_pos;
	// cu_cosD = (1 - cu_cos(360 * cu_phase)) / 2; // flip -1/1 and scale to 0-1
	t0 = 1.0f - qc::cu_cos(360.0f * cu_phase);
	cu_cosD = t0 / 2.0f;
	// cu_pos = self.pos1 + (cu_cosD * (self.pos2 - self.pos1));
	cu_pos = E(G->self)->pos1 + (cu_cosD * (E(G->self)->pos2 - E(G->self)->pos1));
	// return cu_pos;
	return QRET(cu_pos);
}

// copper/cu_plats.qc:1173
void cu_func_bobbing_think ()
{
	QCPP_ENTERF(22557, 2);
	float cu_stop = F(77425); // (read before written on a path: the VM's slot)
	float cu_phase, cu_atLow, cu_atHigh, t0;
	glm::vec3 cu_dst, v0;
	// if (!self.state)
	if (!QI(E(G->self)->state))
	{
		// self.velocity = cu_VEC_ORIGIN;
		QSETV3(G->self, fld::velocity, 807212, G->VEC_ORIGIN_);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_phase = ((time - self.cu_search_time) / self.wait) % 1;
	cu_phase = qc::mod((G->time - E(G->self)->cu_search_time) / E(G->self)->wait, 1.0f);
	// if (cu_phase < self.delay)
	if (cu_phase < E(G->self)->delay)
	{
		// cu_phase += 1; // don't wrap yet
		cu_phase = cu_phase + 1.0f;
	}
	// cu_atLow = (self.delay < 0.5 && cu_phase >= 0.5);
	cu_atLow = (E(G->self)->delay < 0.5f) && (cu_phase >= 0.5f);
	// cu_atHigh = (self.delay < 1 && cu_phase >= 1);
	cu_atHigh = (E(G->self)->delay < 1.0f) && (cu_phase >= 1.0f);
	// if (self.state == 2) // stop at our earliest convenience
	if (E(G->self)->state == 2.0f)
	{
		// if (cu_atLow && (self.spawnflags & cu_SFLAG_BOB_STOPLOW))
		t0 = cu_atLow != 0.0f;
		if (QI(t0))
		{
			t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		if (cu_atLow && t0)
		{
			// cu_phase = 0.5;
			cu_phase = 0.5f;
			// cu_stop = cu_TRUE;
			cu_stop = G->TRUE_;
			// else if (cu_atHigh && (self.spawnflags & cu_SFLAG_BOB_STOPHI))
		}
		else
		{
			t0 = cu_atHigh != 0.0f;
			if (QI(t0))
			{
				t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			}
			if (cu_atHigh && t0)
			{
				// cu_phase = 0;
				cu_phase = 0.0f;
				// cu_stop = cu_TRUE;
				cu_stop = G->TRUE_;
				// else if (self.spawnflags & cu_SFLAG_BOB_STOPMID)
			}
			else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// if (self.delay < 0.25 && cu_phase >= 0.25)
				if ((E(G->self)->delay < 0.25f) && (cu_phase >= 0.25f))
				{
					// cu_phase = 0.25;
					cu_phase = 0.25f;
					// cu_stop = cu_TRUE;
					cu_stop = G->TRUE_;
					// else if (self.delay < 0.75 && cu_phase >= 0.75)
				}
				else if ((E(G->self)->delay < 0.75f) && (cu_phase >= 0.75f))
				{
					// cu_phase = 0.75;
					cu_phase = 0.75f;
					// cu_stop = cu_TRUE;
					cu_stop = G->TRUE_;
				}
				// else if ( cu_atLow || cu_atHigh )
			}
		}
	}
	else if (cu_atLow || cu_atHigh)
	{
		// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM); // move
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		// sound (self, cu_CHAN_BODY, self.noise, 1, cu_ATTN_NORM); // stop
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// if (cu_stop)
	if (cu_stop != 0.0f)
	{
		// self.state = 0;
		QSETF(G->self, fld::state, 807292, 0.0f);
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM); // cut off move sound with stop sound
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// self.delay = cu_phase;
	QSETF(G->self, fld::delay, 807300, cu_phase);
	// if (self.delay > 1) // now we can wrap
	if (E(G->self)->delay > 1.0f)
	{
		// self.delay -= 1;
		QSETF(G->self, fld::delay, 807307, E(G->self)->delay - 1.0f);
	}
	// cu_dst = cu_func_bobbing_pos(cu_phase);
	cu_dst = qc::cu_func_bobbing_pos(cu_phase);
	// self.velocity = (cu_dst - self.origin) / self.cu_length;
	v0 = (cu_dst - E(G->self)->origin) * (1.0f / E(G->self)->cu_length);
	QSETV3(G->self, fld::velocity, 807317, v0);
	// self.nextthink = self.ltime + self.cu_length;
	t0 = E(G->self)->ltime + E(G->self)->cu_length;
	QSETF(G->self, fld::nextthink, 807322, t0);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_bobbing (0 .5 .8) ? START_OFF CRUSHER STOP_LOW STOP_MID STOP_HIGH - - START_INVIS
Bobbing platform. Moves in a smooth sine wave. Build at the center of motion, specify 'wait' for the wavelength in seconds and 'distance' for the amplitude (distance from end to end) in units.
Trigger to freeze/reactivate.

"angle" set bob axis
"distance" total distance of bob, will move half this far in either direction
"pos1"/"pos2" ignore angle/distance and set apex offsets directly
"wait" wavelength of bob in seconds
"delay" phase offset to start at (0 = pos1, 0.5 = pos2, 1.0 = back at pos1 again)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Spawnflags
START_OFF	start off
CRUSHER		don't reverse when blocked
STOP_*		when triggered off, keep oscillating until reaching the low/high/midpoint and stop there. checking more than one adds eligible stopping places, and the bobber will stop at the first one reached.
*/
// copper/cu_plats.qc:1288
void cu_func_bobbing ()
{
	QCPP_ENTERF(22558, 1);
	float t0;
	glm::vec3 v0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// cu_train_sounds();
	qc::cu_train_sounds();
	// cu_SetMovedir();
	qc::cu_SetMovedir();
	// if (!self.distance)
	if (!QI(E(G->self)->distance))
	{
		// self.distance = 64;
		QSETF(G->self, fld::distance, 807335, 64.0f);
	}
	// if (self.wait <= 0)
	if (E(G->self)->wait <= 0.0f)
	{
		// self.wait = 4;
		QSETF(G->self, fld::wait, 807340, 4.0f);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 2.0f);
	QSETF(G->self, fld::dmg, 807345, F(OFS_RETURN));
	// if (!self.pos1 && !self.pos2)
	if (qvnot(E(G->self)->pos1) && qvnot(E(G->self)->pos2))
	{
		// self.pos1 = self.origin + self.distance * 0.5 * self.movedir;
		v0 = E(G->self)->origin + ((E(G->self)->distance * 0.5f) * E(G->self)->movedir);
		QSETV3(G->self, fld::pos1, 807360, v0);
		// self.pos2 = self.origin - self.distance * 0.5 * self.movedir;
		v0 = E(G->self)->origin - ((E(G->self)->distance * 0.5f) * E(G->self)->movedir);
		QSETV3(G->self, fld::pos2, 807368, v0);
	}
	// self.cu_length = cu_min(0.1, self.wait / 6);
	F(OFS_RETURN) = qc::cu_min(0.100000001f, E(G->self)->wait / 6.0f);
	QSETF(G->self, fld::cu_length, 807375, F(OFS_RETURN));
	// if (self.spawnflags & 128)
	if ((float)((int)E(G->self)->spawnflags & (int)128.0f) != 0.0f)
	{
		// self.use = cu_func_bobbing_spawn;
		QSETI(G->self, fld::use, 807381, G->cu_func_bobbing_spawn);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_func_bobbing_spawn();
	qc::cu_func_bobbing_spawn();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:1316
void cu_func_bobbing_spawn ()
{
	QCPP_ENTERF(22559, 3);
	// if (!(self.spawnflags & cu_START_OFF))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.think = cu_func_bobbing_use;
		QSETI(G->self, fld::think, 807389, G->cu_func_bobbing_use);
		// self.nextthink = 0.3; // wait for items and monsters to rest on it
		QSETF(G->self, fld::nextthink, 807391, 0.300000012f);
	}
	// self.use = cu_func_bobbing_use;
	QSETI(G->self, fld::use, 807393, G->cu_func_bobbing_use);
	// self.blocked = cu_func_bobbing_blocked;
	QSETI(G->self, fld::blocked, 807395, G->cu_func_bobbing_blocked);
	// self.solid = cu_zeroconvertdefault(self.solid, cu_SOLID_BSP);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::solid, 807400, F(OFS_RETURN));
	// if (!self.solid)
	if (!QI(E(G->self)->solid))
	{
		// self.movetype = cu_MOVETYPE_NOCLIP;
		QSETF(G->self, fld::movetype, 807404, G->FL_CLIENT_);
		// else
		// self.movetype = cu_MOVETYPE_PUSH;
	}
	else
	{
		QSETF(G->self, fld::movetype, 807407, G->AID_PLASMA_);
		// setmodel (self, self.model);
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize (self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// setorigin (self, cu_func_bobbing_pos(self.delay));
	QSETV(OFS_RETURN, qc::cu_func_bobbing_pos(E(G->self)->delay));
	QBUILTIN(qb::setorigin, G->self, QV(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_bobbing_point (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF CRUSHER STOP_LOW STOP_MID STOP_HIGH - - START_INVIS
Bobbing platform. Moves in a smooth sine wave. Build at the center of motion, specify 'wait' for the wavelength in seconds and 'distance' for the amplitude (distance from end to end) in units.
Trigger to freeze/reactivate.

"angle" set bobaxis
"distance" total distance of bob, will move half this far in either direction
"pos1"/"pos2" ignore angle/distance and set apex offsets directly
"wait" wavelength of bob in seconds
"delay" phase offset to start at (0 = pos1, 0.5 = pos2, 1.0 = back at pos1 again)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Spawnflags
START_OFF	start off
CRUSHER		don't reverse when blocked
STOP_*		when triggered off, keep oscillating until reaching the low/high/midpoint and stop there. checking more than one adds eligible stopping places, and the bobber will stop at the first one reached.
*/
// copper/cu_plats.qc:1365
void cu_func_bobbing_point ()
{
	QCPP_ENTERF(22560, 1);
	// void() cu_func_bobbing_point = {cu_func_bobbing();}
	QCPP_CALL(807422, 0, qct::cu_func_bobbing);
	QCPP_LEAVE(); return;
}

// copper/cu_plats.qc:1370
void cu_teleball_init ()
{
	QCPP_ENTERF(22561, 4);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.spawnflags -= 1;
		QSETF(G->self, fld::spawnflags, 807430, E(G->self)->spawnflags - 1.0f);
		// setmodel (self, "progs/teleport.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(56773, "progs/teleport.mdl"));
		// setsize (self, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// self.avelocity = 50 * cu_Vector(cu_crandom(), cu_crandom(), cu_crandom());
	t0 = qc::cu_crandom();
	t1 = QI(qc::cu_crandom());
	F(OFS_RETURN) = qc::cu_crandom();
	v0 = 50.0f * qc::cu_Vector(t0, QF(t1), F(OFS_RETURN));
	QSETV3(G->self, fld::avelocity, 807449, v0);
	// self.use = cu_SUB_Null;
	QSETI(G->self, fld::use, 807451, G->cu_SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED misc_teleporttrain (0 .5 .8) (-16 -16 -16) (16 16 16) START_INVIS
Annoying spiky ball which players who have beaten Quake understand as a moving teleport target.

Inherits movement speed from each path_corner's "speed" key. 

Spawnflags
START_INVIS	Invisible until triggered
*/
// copper/cu_plats.qc:1403
void cu_misc_teleporttrain ()
{
	QCPP_ENTERF(22562, 1);
	float t0;
	int cu_path;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_model2 ("progs/teleport.mdl");
	QBUILTIN(qb::precache_model2, QSTR(56773, "progs/teleport.mdl"));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// entity cu_path = spawn();
	cu_path = QBUILTINI(qb::spawn);
	// setorigin(cu_path, self.origin);
	QBUILTIN(qb::setorigin, cu_path, E(G->self)->origin);
	// cu_path.classname = "path_corner";
	QSETI(cu_path, fld::classname, 807468, QSTR(55363, "path_corner"));
	// cu_path.targetname = vtos(self.origin); // dumb, but unique!
	QBUILTIN(qb::vtos, E(G->self)->origin);
	QSETI(cu_path, fld::targetname, 807472, I(OFS_RETURN));
	// cu_path.target = self.target;
	QSETI(cu_path, fld::target, 807475, E(G->self)->target);
	// self.target = cu_path.targetname;
	QSETI(G->self, fld::target, 807478, E(cu_path)->targetname);
	// if (!self.speed) self.speed = 100;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 807482, 100.0f);
	}
	// self.speed2 /= 6; // old teletrains have old dumb speed2 values from old dumb fly code
	QSETF(G->self, fld::speed2, 807486, E(G->self)->speed2 / 6.0f);
	// self.pausetime = -1;
	QSETF(G->self, fld::pausetime, 807488, -1.0f);
	// self.solid = -1;
	QSETF(G->self, fld::solid, 807490, -1.0f);
	// cu_flytrain_setup();
	qc::cu_flytrain_setup();
	// self.movetype = cu_MOVETYPE_NOCLIP; // for avelocity
	QSETF(G->self, fld::movetype, 807493, G->FL_CLIENT_);
	// if (!(self.spawnflags & 1))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		// cu_teleball_init();
		qc::cu_teleball_init();
		// setmodel (self, "progs/teleport.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(56773, "progs/teleport.mdl"));
		// setsize (self, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// }
		QCPP_LEAVE(); return;
	}
	// self.use = cu_teleball_init;
	QSETI(G->self, fld::use, 807507, G->cu_teleball_init);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_plat_try_find_trigger ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_plat_try_find_trigger ();
}
void cu_plat_spawn_inside_trigger ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_spawn_inside_trigger ();
	QCPP_DONEG();
}
void cu_plat_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_hit_top ();
	QCPP_DONEG();
}
void cu_plat_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_hit_bottom ();
	QCPP_DONEG();
}
void cu_plat_go_down ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_go_down ();
	QCPP_DONEG();
}
void cu_plat_go_up ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_go_up ();
	QCPP_DONEG();
}
void cu_plat_can_go ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_plat_can_go ();
}
void cu_plat_check_other_clients ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_plat_check_other_clients ();
}
void cu_plat_center_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_center_touch ();
	QCPP_DONEG();
}
void cu_plat_trigger_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_trigger_use ();
	QCPP_DONEG();
}
void cu_plat_crush ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_crush ();
	QCPP_DONEG();
}
void cu_plat_force ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_force (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_plat_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_use ();
	QCPP_DONEG();
}
void cu_plat_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_lock (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_plat_finalize ()
{
	float *const qg = qcvm->globals;
	qc::cu_plat_finalize ();
	QCPP_DONEG();
}
void cu_func_plat ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_plat ();
	QCPP_DONEG();
}
void cu_train_sounds ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_sounds ();
	QCPP_DONEG();
}
void cu_flytrain_ghost_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_ghost_die ();
	QCPP_DONEG();
}
void cu_flytrain_ghost_resume ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_ghost_resume ();
	QCPP_DONEG();
}
void cu_flytrain_ghost_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_ghost_blocked ();
	QCPP_DONEG();
}
void cu_flytrain_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_blocked ();
	QCPP_DONEG();
}
void cu_flytrain_killed ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_killed ();
	QCPP_DONEG();
}
void cu_flytrain_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_think ();
	QCPP_DONEG();
}
void cu_flytrain_init ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_init ();
	QCPP_DONEG();
}
void cu_flytrain_setup ()
{
	float *const qg = qcvm->globals;
	qc::cu_flytrain_setup ();
	QCPP_DONEG();
}
void cu_func_flytrain ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_flytrain ();
	QCPP_DONEG();
}
void cu_func_flytrain_point ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_flytrain_point ();
	QCPP_DONEG();
}
void cu_train_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_blocked ();
	QCPP_DONEG();
}
void cu_train_killed ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_killed ();
	QCPP_DONEG();
}
void cu_train_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_lock (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_train_off ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_off ();
	QCPP_DONEG();
}
void cu_train_on ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_on ();
	QCPP_DONEG();
}
void cu_train_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_use ();
	QCPP_DONEG();
}
void cu_train_wait ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_wait ();
	QCPP_DONEG();
}
void cu_train_next ()
{
	float *const qg = qcvm->globals;
	qc::cu_train_next ();
	QCPP_DONEG();
}
void cu_func_train_find ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_train_find ();
	QCPP_DONEG();
}
void cu_func_train_setup ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_train_setup ();
	QCPP_DONEG();
}
void cu_func_train ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_train ();
	QCPP_DONEG();
}
void cu_func_train_point ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_train_point ();
	QCPP_DONEG();
}
void cu_func_bobbing_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bobbing_blocked ();
	QCPP_DONEG();
}
void cu_func_bobbing_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bobbing_use ();
	QCPP_DONEG();
}
void cu_func_bobbing_pos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_func_bobbing_pos (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_func_bobbing_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bobbing_think ();
	QCPP_DONEG();
}
void cu_func_bobbing ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bobbing ();
	QCPP_DONEG();
}
void cu_func_bobbing_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bobbing_spawn ();
	QCPP_DONEG();
}
void cu_func_bobbing_point ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_bobbing_point ();
	QCPP_DONEG();
}
void cu_teleball_init ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleball_init ();
	QCPP_DONEG();
}
void cu_misc_teleporttrain ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_teleporttrain ();
	QCPP_DONEG();
}
} // namespace qct
