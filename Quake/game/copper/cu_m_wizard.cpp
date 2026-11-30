// cu_m_wizard.cpp -- the game code of QuakeC's copper/cu_m_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_wizard.h"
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
constexpr int cu_attack_state = 4293;
constexpr int dmg = 518;
constexpr int touch = 42;
constexpr int effects = 32;
constexpr int cu_trueowner = 4347;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int movedir = 96;
constexpr int v_angle = 70;
constexpr int wait = 511;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int cu_th_stand = 4281;
constexpr int cu_th_walk = 4282;
constexpr int cu_th_run = 4283;
constexpr int cu_th_missile = 4284;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_die = 4287;
constexpr int cu_th_checkattack = 4288;
constexpr int deathtype = 495;
constexpr int height = 536;
constexpr int cu_jump_flag = 4308;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_m_wizard.qc:37
float cu_WizardCheckAttack ()
{
	QCPP_ENTERF(23338, 3);
	float cu_chance, t0;
	glm::vec3 cu_spot1, cu_spot2, v0;
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (!cu_enemy_vis)
	if (!QI(G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_enemy_range >= cu_RANGE_FAR)
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		QSETF(G->self, fld::cu_attack_state, 819110, G->TRUE_);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (!cu_has_invis(self.enemy)) // but not if we can't see him
	t0 = qc::cu_has_invis(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		// cu_spot1 = self.origin + self.view_ofs;
		cu_spot1 = E(G->self)->origin + E(G->self)->view_ofs;
		// cu_spot2 = self.enemy.origin + self.enemy.view_ofs;
		v0 = E(E(G->self)->enemy)->origin;
		cu_spot2 = v0 + E(E(G->self)->enemy)->view_ofs;
		// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_WATER);
		qc::cu_traceline2(cu_spot1, cu_spot2, G->self, G->VR_ATT_DAGGER_);
		// if (trace_ent != self.enemy)
		if (G->trace_ent != E(G->self)->enemy)
		{
			// self.cu_attack_state = cu_AS_STRAIGHT;
			QSETF(G->self, fld::cu_attack_state, 819133, G->TRUE_);
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (cu_enemy_range == cu_RANGE_MELEE)
	}
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == G->TRUE_)
	{
		// cu_chance = 0.6;
		cu_chance = 0.600000024f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// cu_chance = 0.2;
		cu_chance = 0.200000003f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random () < cu_chance)
	}
	t0 = qbi::random() < cu_chance;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		QSETF(G->self, fld::cu_attack_state, 819152, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// if (cu_enemy_range == cu_RANGE_MID)
	if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		QSETF(G->self, fld::cu_attack_state, 819157, G->TRUE_);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// self.cu_attack_state = cu_AS_SLIDING;
	QSETF(G->self, fld::cu_attack_state, 819160, G->VR_ATT_DAGGER_);
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_m_wizard.qc:97
void cu_WizardAttackFinished ()
{
	QCPP_ENTERF(23339, 2);
	bool t1;
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range(QI(QF(E(G->self)->enemy)));
	// cu_enemy_vis = cu_visible(self.enemy);
	G->cu_enemy_vis = qc::cu_visible(QI(QF(E(G->self)->enemy)));
	// if (cu_enemy_range != cu_RANGE_NEAR || !cu_enemy_vis || random() < 0.5)
	t1 = !G->cu_enemy_vis;
	if (((G->cu_enemy_range != G->TRUE_) || t1) || qbi::random() < 0.5f)
	{
		// self.cu_attack_state = cu_AS_STRAIGHT;
		QSETF(G->self, fld::cu_attack_state, 819177, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_state = cu_AS_SLIDING;
	QSETF(G->self, fld::cu_attack_state, 819180, G->VR_ATT_DAGGER_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:116
int cu_launch_wizspike (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(23340, 2);
	int cu_spike;
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_spike = cu_launch_projectile(cu_org, cu_vel*720, "wizspike"); // FLYMISSILE
		cu_spike = qc::cu_launch_projectile(cu_org, cu_vel * 720.0f, QSTR(55223, "wizspike"));
		// cu_spike.dmg = 20;
		QSETF(cu_spike, fld::dmg, 819191, 20.0f);
		// cu_SUB_ChangeModel (cu_spike, VR_ModelOr("progs/w_spike2.mdl", "progs/w_spike.mdl"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76057, "progs/w_spike2.mdl"), QSTR(53531, "progs/w_spike.mdl"));
		qc::cu_SUB_ChangeModel(cu_spike, QI(F(OFS_RETURN)));
		// else
		// cu_spike = cu_launch_projectile(cu_org, cu_vel*600, "wizspike"); // FLYMISSILE
	}
	else
	{
		cu_spike = qc::cu_launch_projectile(cu_org, cu_vel * 600.0f, QSTR(55223, "wizspike"));
		// cu_spike.dmg = 9;
		QSETF(cu_spike, fld::dmg, 819206, 9.0f);
		// cu_SUB_ChangeModel (cu_spike, "progs/w_spike.mdl");
		qc::cu_SUB_ChangeModel(cu_spike, QSTR(53531, "progs/w_spike.mdl"));
		// cu_spike.touch = cu_spike_touch;
	}
	QSETI(cu_spike, fld::touch, 819211, G->cu_spike_touch);
	// return cu_spike;
	return QRET(cu_spike);
}

// copper/cu_m_wizard.qc:137
void cu_Wiz_FastFire ()
{
	QCPP_ENTERF(23341, 4);
	int cu_wsp, t0;
	glm::vec3 cu_vec, cu_dst;
	// if (self.owner.health > 0)
	if (E(E(G->self)->owner)->health > 0.0f)
	{
		// self.owner.effects = self.owner.effects | cu_EF_MUZZLEFLASH;
		QSETF(E(G->self)->owner, fld::effects, 819222, (float)((int)E(E(G->self)->owner)->effects | (int)G->VR_ATT_DAGGER_));
		// cu_dst = cu_enemy_vispos() - self.movedir;
		QSETV(OFS_RETURN, qc::cu_enemy_vispos());
		cu_dst = QV(OFS_RETURN) - E(G->self)->movedir;
		// cu_vec = normalize(cu_dst - self.origin);
		cu_vec = qbi::normalize(cu_dst - E(G->self)->origin);
		// sound (self, cu_CHAN_WEAPON, "wizard/wattack.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(53532, "wizard/wattack.wav"), 1.0f, G->TRUE_);
		// cu_wsp = cu_launch_wizspike (self.origin, cu_vec);
		cu_wsp = qc::cu_launch_wizspike(E(G->self)->origin, cu_vec);
		// cu_wsp.owner = cu_wsp.cu_trueowner = self.owner;
		t0 = E(G->self)->owner;
		QSETI(cu_wsp, fld::cu_trueowner, 819242, t0);
		QSETI(cu_wsp, fld::owner, 819244, t0);
	}
	// remove (self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:158
void cu_Wiz_Shot (float cu_when, float cu_where)
{
	QCPP_ENTERF(23342, 1);
	int cu_missile;
	glm::vec3 v0;
	// cu_missile = spawn ();
	cu_missile = QBUILTINI(qb::spawn);
	// cu_missile.owner = self;
	QSETI(cu_missile, fld::owner, 819251, G->self);
	// setsize (cu_missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, cu_missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin (cu_missile, self.origin + '0 0 24' + v_forward * 14 + v_right * cu_where);
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 24.0f)) + (G->v_forward * 14.0f);
	QBUILTIN(qb::setorigin, cu_missile, v0 + (G->v_right * cu_where));
	// cu_missile.enemy = self.enemy;
	QSETI(cu_missile, fld::enemy, 819267, E(G->self)->enemy);
	// cu_missile.nextthink = time + cu_when;
	QSETF(cu_missile, fld::nextthink, 819270, G->time + cu_when);
	// cu_missile.think = cu_Wiz_FastFire;
	QSETI(cu_missile, fld::think, 819272, G->cu_Wiz_FastFire);
	// cu_missile.movedir = v_right * cu_where;
	QSETV3(cu_missile, fld::movedir, 819275, G->v_right * cu_where);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:172
void cu_Wiz_StartFast ()
{
	QCPP_ENTERF(23343, 5);
	// self.v_angle = self.angles;
	QSETV3(G->self, fld::v_angle, 819279, E(G->self)->angles);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_Wiz_Shot(0.3, -13);
	qc::cu_Wiz_Shot(0.300000012f, -13.0f);
	// cu_Wiz_Shot(0.8, 13);
	qc::cu_Wiz_Shot(0.800000012f, 13.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:184
void cu_Wiz_idlesound ()
{
	QCPP_ENTERF(23344, 3);
	float cu_wr;
	// if (self.cu_show_hostile > time) return;
	if (E(G->self)->cu_show_hostile > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// cu_wr = random() * 5;
	cu_wr = qbi::random() * 5.0f;
	// if (self.wait < time)
	if (E(G->self)->wait < G->time)
	{
		// self.wait = time + 2;
		QSETF(G->self, fld::wait, 819300, G->time + 2.0f);
		// if (cu_wr > 4.5)
		if (cu_wr > 4.5f)
		{
			// sound (self, cu_CHAN_VOICE, "wizard/widle1.wav", 1,  cu_ATTN_IDLE);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55612, "wizard/widle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (cu_wr < 1.5)
		if (cu_wr < 1.5f)
		{
			// sound (self, cu_CHAN_VOICE, "wizard/widle2.wav", 1, cu_ATTN_IDLE);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55613, "wizard/widle2.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// return;
	}
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:200
void cu_wiz_stand1 ()
{
	QCPP_ENTERF(23345, 2);
	// void() cu_wiz_stand1 =[ $hover1, cu_wiz_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_wiz_stand2);
	QCPP_CALL(819320, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:201
void cu_wiz_stand2 ()
{
	QCPP_ENTERF(23346, 2);
	// void() cu_wiz_stand2 =[ $hover2, cu_wiz_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_wiz_stand3);
	QCPP_CALL(819323, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:202
void cu_wiz_stand3 ()
{
	QCPP_ENTERF(23347, 2);
	// void() cu_wiz_stand3 =[ $hover3, cu_wiz_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_wiz_stand4);
	QCPP_CALL(819326, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:203
void cu_wiz_stand4 ()
{
	QCPP_ENTERF(23348, 2);
	// void() cu_wiz_stand4 =[ $hover4, cu_wiz_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_wiz_stand5);
	QCPP_CALL(819329, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:204
void cu_wiz_stand5 ()
{
	QCPP_ENTERF(23349, 2);
	// void() cu_wiz_stand5 =[ $hover5, cu_wiz_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_wiz_stand6);
	QCPP_CALL(819332, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:205
void cu_wiz_stand6 ()
{
	QCPP_ENTERF(23350, 2);
	// void() cu_wiz_stand6 =[ $hover6, cu_wiz_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_wiz_stand7);
	QCPP_CALL(819335, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:206
void cu_wiz_stand7 ()
{
	QCPP_ENTERF(23351, 2);
	// void() cu_wiz_stand7 =[ $hover7, cu_wiz_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_wiz_stand8);
	QCPP_CALL(819338, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:207
void cu_wiz_stand8 ()
{
	QCPP_ENTERF(23352, 2);
	// void() cu_wiz_stand8 =[ $hover8, cu_wiz_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_wiz_stand9);
	QCPP_CALL(819341, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:208
void cu_wiz_stand9 ()
{
	QCPP_ENTERF(23353, 2);
	// void() cu_wiz_stand9 =[ $hover9, cu_wiz_stand10 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_wiz_stand10);
	QCPP_CALL(819344, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:209
void cu_wiz_stand10 ()
{
	QCPP_ENTERF(23354, 2);
	// void() cu_wiz_stand10 =[ $hover10, cu_wiz_stand11 ] {cu_ai_stand();}
	QCPP_STATE(9.0f, G->cu_wiz_stand11);
	QCPP_CALL(819347, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:210
void cu_wiz_stand11 ()
{
	QCPP_ENTERF(23355, 2);
	// void() cu_wiz_stand11 =[ $hover11, cu_wiz_stand12 ] {cu_ai_stand();}
	QCPP_STATE(10.0f, G->cu_wiz_stand12);
	QCPP_CALL(819350, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:211
void cu_wiz_stand12 ()
{
	QCPP_ENTERF(23356, 2);
	// void() cu_wiz_stand12 =[ $hover12, cu_wiz_stand13 ] {cu_ai_stand();}
	QCPP_STATE(11.0f, G->cu_wiz_stand13);
	QCPP_CALL(819353, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:212
void cu_wiz_stand13 ()
{
	QCPP_ENTERF(23357, 2);
	// void() cu_wiz_stand13 =[ $hover13, cu_wiz_stand14 ] {cu_ai_stand();}
	QCPP_STATE(12.0f, G->cu_wiz_stand14);
	QCPP_CALL(819356, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:213
void cu_wiz_stand14 ()
{
	QCPP_ENTERF(23358, 2);
	// void() cu_wiz_stand14 =[ $hover14, cu_wiz_stand15 ] {cu_ai_stand();}
	QCPP_STATE(13.0f, G->cu_wiz_stand15);
	QCPP_CALL(819359, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:214
void cu_wiz_stand15 ()
{
	QCPP_ENTERF(23359, 2);
	// void() cu_wiz_stand15 =[ $hover15, cu_wiz_stand1 ] {cu_ai_stand();}
	QCPP_STATE(14.0f, G->cu_wiz_stand1);
	QCPP_CALL(819362, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:216
void cu_wiz_walk1 ()
{
	QCPP_ENTERF(23360, 3);
	// void() cu_wiz_walk1 =[ $hover1, cu_wiz_walk2 ] {cu_ai_walk(8);cu_Wiz_idlesound();}
	QCPP_STATE(0.0f, G->cu_wiz_walk2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819366, 1, qct::cu_ai_walk);
	QCPP_CALL(819367, 0, qct::cu_Wiz_idlesound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:217
void cu_wiz_walk2 ()
{
	QCPP_ENTERF(23361, 3);
	// void() cu_wiz_walk2 =[ $hover2, cu_wiz_walk3 ] {cu_ai_walk(8);}
	QCPP_STATE(1.0f, G->cu_wiz_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819371, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:218
void cu_wiz_walk3 ()
{
	QCPP_ENTERF(23362, 3);
	// void() cu_wiz_walk3 =[ $hover3, cu_wiz_walk4 ] {cu_ai_walk(8);}
	QCPP_STATE(2.0f, G->cu_wiz_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819375, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:219
void cu_wiz_walk4 ()
{
	QCPP_ENTERF(23363, 3);
	// void() cu_wiz_walk4 =[ $hover4, cu_wiz_walk5 ] {cu_ai_walk(8);}
	QCPP_STATE(3.0f, G->cu_wiz_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819379, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:220
void cu_wiz_walk5 ()
{
	QCPP_ENTERF(23364, 3);
	// void() cu_wiz_walk5 =[ $hover5, cu_wiz_walk6 ] {cu_ai_walk(8);}
	QCPP_STATE(4.0f, G->cu_wiz_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819383, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:221
void cu_wiz_walk6 ()
{
	QCPP_ENTERF(23365, 3);
	// void() cu_wiz_walk6 =[ $hover6, cu_wiz_walk7 ] {cu_ai_walk(8);}
	QCPP_STATE(5.0f, G->cu_wiz_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819387, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:222
void cu_wiz_walk7 ()
{
	QCPP_ENTERF(23366, 3);
	// void() cu_wiz_walk7 =[ $hover7, cu_wiz_walk8 ] {cu_ai_walk(8);}
	QCPP_STATE(6.0f, G->cu_wiz_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819391, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:223
void cu_wiz_walk8 ()
{
	QCPP_ENTERF(23367, 3);
	// void() cu_wiz_walk8 =[ $hover8, cu_wiz_walk9 ] {cu_ai_walk(8);}
	QCPP_STATE(7.0f, G->cu_wiz_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819395, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:224
void cu_wiz_walk9 ()
{
	QCPP_ENTERF(23368, 3);
	// void() cu_wiz_walk9 =[ $hover9, cu_wiz_walk10 ] {cu_ai_walk(8);cu_Wiz_idlesound();}
	QCPP_STATE(8.0f, G->cu_wiz_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819399, 1, qct::cu_ai_walk);
	QCPP_CALL(819400, 0, qct::cu_Wiz_idlesound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:225
void cu_wiz_walk10 ()
{
	QCPP_ENTERF(23369, 3);
	// void() cu_wiz_walk10 =[ $hover10, cu_wiz_walk11 ] {cu_ai_walk(8);}
	QCPP_STATE(9.0f, G->cu_wiz_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819404, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:226
void cu_wiz_walk11 ()
{
	QCPP_ENTERF(23370, 3);
	// void() cu_wiz_walk11 =[ $hover11, cu_wiz_walk12 ] {cu_ai_walk(8);}
	QCPP_STATE(10.0f, G->cu_wiz_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819408, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:227
void cu_wiz_walk12 ()
{
	QCPP_ENTERF(23371, 3);
	// void() cu_wiz_walk12 =[ $hover12, cu_wiz_walk13 ] {cu_ai_walk(8);}
	QCPP_STATE(11.0f, G->cu_wiz_walk13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819412, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:228
void cu_wiz_walk13 ()
{
	QCPP_ENTERF(23372, 3);
	// void() cu_wiz_walk13 =[ $hover13, cu_wiz_walk14 ] {cu_ai_walk(8);}
	QCPP_STATE(12.0f, G->cu_wiz_walk14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819416, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:229
void cu_wiz_walk14 ()
{
	QCPP_ENTERF(23373, 3);
	// void() cu_wiz_walk14 =[ $hover14, cu_wiz_walk15 ] {cu_ai_walk(8);}
	QCPP_STATE(13.0f, G->cu_wiz_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819420, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:230
void cu_wiz_walk15 ()
{
	QCPP_ENTERF(23374, 3);
	// void() cu_wiz_walk15 =[ $hover15, cu_wiz_walk1 ] {cu_ai_walk(8);}
	QCPP_STATE(14.0f, G->cu_wiz_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819424, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:232
void cu_wiz_side1 ()
{
	QCPP_ENTERF(23375, 4);
	// void() cu_wiz_side1 =[ $hover1, cu_wiz_side2 ] {
	QCPP_STATE(0.0f, G->cu_wiz_side2);
	// if (self.cu_attack_state == cu_AS_STRAIGHT)
	if (E(G->self)->cu_attack_state == G->TRUE_)
	{
		// cu_wiz_run1();
		qc::cu_wiz_run1();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ai_run(8);
	qc::cu_ai_run(8.0f);
	// cu_Wiz_idlesound();
	qc::cu_Wiz_idlesound();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:241
void cu_wiz_side2 ()
{
	QCPP_ENTERF(23376, 3);
	// void() cu_wiz_side2 =[ $hover2, cu_wiz_side3 ] {cu_ai_run(8);}
	QCPP_STATE(1.0f, G->cu_wiz_side3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819438, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:242
void cu_wiz_side3 ()
{
	QCPP_ENTERF(23377, 3);
	// void() cu_wiz_side3 =[ $hover3, cu_wiz_side4 ] {cu_ai_run(8);}
	QCPP_STATE(2.0f, G->cu_wiz_side4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819442, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:243
void cu_wiz_side4 ()
{
	QCPP_ENTERF(23378, 3);
	// void() cu_wiz_side4 =[ $hover4, cu_wiz_side5 ] {cu_ai_run(8);}
	QCPP_STATE(3.0f, G->cu_wiz_side5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819446, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:244
void cu_wiz_side5 ()
{
	QCPP_ENTERF(23379, 3);
	// void() cu_wiz_side5 =[ $hover5, cu_wiz_side6 ] {cu_ai_run(8);}
	QCPP_STATE(4.0f, G->cu_wiz_side6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819450, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:245
void cu_wiz_side6 ()
{
	QCPP_ENTERF(23380, 3);
	// void() cu_wiz_side6 =[ $hover6, cu_wiz_side7 ] {cu_ai_run(8);}
	QCPP_STATE(5.0f, G->cu_wiz_side7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819454, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:246
void cu_wiz_side7 ()
{
	QCPP_ENTERF(23381, 3);
	// void() cu_wiz_side7 =[ $hover7, cu_wiz_side8 ] {cu_ai_run(8);}
	QCPP_STATE(6.0f, G->cu_wiz_side8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819458, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:247
void cu_wiz_side8 ()
{
	QCPP_ENTERF(23382, 3);
	// void() cu_wiz_side8 =[ $hover8, cu_wiz_side9 ] {cu_ai_run(8);}
	QCPP_STATE(7.0f, G->cu_wiz_side9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819462, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:248
void cu_wiz_side9 ()
{
	QCPP_ENTERF(23383, 3);
	// void() cu_wiz_side9 =[ $hover9, cu_wiz_side10 ] {cu_ai_run(8);cu_Wiz_idlesound();}
	QCPP_STATE(8.0f, G->cu_wiz_side10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819466, 1, qct::cu_ai_run);
	QCPP_CALL(819467, 0, qct::cu_Wiz_idlesound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:249
void cu_wiz_side10 ()
{
	QCPP_ENTERF(23384, 3);
	// void() cu_wiz_side10 =[ $hover10, cu_wiz_side11 ] {cu_ai_run(8);}
	QCPP_STATE(9.0f, G->cu_wiz_side11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819471, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:250
void cu_wiz_side11 ()
{
	QCPP_ENTERF(23385, 3);
	// void() cu_wiz_side11 =[ $hover11, cu_wiz_side12 ] {cu_ai_run(8);}
	QCPP_STATE(10.0f, G->cu_wiz_side12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819475, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:251
void cu_wiz_side12 ()
{
	QCPP_ENTERF(23386, 3);
	// void() cu_wiz_side12 =[ $hover12, cu_wiz_side13 ] {cu_ai_run(8);}
	QCPP_STATE(11.0f, G->cu_wiz_side13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819479, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:252
void cu_wiz_side13 ()
{
	QCPP_ENTERF(23387, 3);
	// void() cu_wiz_side13 =[ $hover13, cu_wiz_side14 ] {cu_ai_run(8);}
	QCPP_STATE(12.0f, G->cu_wiz_side14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819483, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:253
void cu_wiz_side14 ()
{
	QCPP_ENTERF(23388, 3);
	// void() cu_wiz_side14 =[ $hover14, cu_wiz_side15 ] {cu_ai_run(8);}
	QCPP_STATE(13.0f, G->cu_wiz_side15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819487, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:254
void cu_wiz_side15 ()
{
	QCPP_ENTERF(23389, 3);
	// void() cu_wiz_side15 =[ $hover15, cu_wiz_side1 ] {cu_ai_run(8);
	QCPP_STATE(14.0f, G->cu_wiz_side1);
	qc::cu_ai_run(8.0f);
	// if (!cu_enemy_vis)
	if (!QI(G->cu_enemy_vis))
	{
		// self.cu_attack_state = cu_AS_STRAIGHT; // we've casually strafed out of view like an idiot
		QSETF(G->self, fld::cu_attack_state, 819493, G->TRUE_);
		// self.think = cu_wiz_run1;
		QSETI(G->self, fld::think, 819495, G->cu_wiz_run1);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:262
void cu_wiz_run1 ()
{
	QCPP_ENTERF(23390, 4);
	// void() cu_wiz_run1 =[ $fly1,  cu_wiz_run2 ] {
	QCPP_STATE(15.0f, G->cu_wiz_run2);
	// if (self.cu_attack_state == cu_AS_SLIDING)
	if (E(G->self)->cu_attack_state == G->VR_ATT_DAGGER_)
	{
		// cu_wiz_side1();
		qc::cu_wiz_side1();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ai_run(16);
	qc::cu_ai_run(16.0f);
	// cu_Wiz_idlesound();
	qc::cu_Wiz_idlesound();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:271
void cu_wiz_run2 ()
{
	QCPP_ENTERF(23391, 3);
	// void() cu_wiz_run2 =[ $fly2,  cu_wiz_run3 ] {cu_ai_run(16);}
	QCPP_STATE(16.0f, G->cu_wiz_run3);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819510, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:272
void cu_wiz_run3 ()
{
	QCPP_ENTERF(23392, 3);
	// void() cu_wiz_run3 =[ $fly3,  cu_wiz_run4 ] {cu_ai_run(16);}
	QCPP_STATE(17.0f, G->cu_wiz_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819514, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:273
void cu_wiz_run4 ()
{
	QCPP_ENTERF(23393, 3);
	// void() cu_wiz_run4 =[ $fly4,  cu_wiz_run5 ] {cu_ai_run(16);}
	QCPP_STATE(18.0f, G->cu_wiz_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819518, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:274
void cu_wiz_run5 ()
{
	QCPP_ENTERF(23394, 3);
	// void() cu_wiz_run5 =[ $fly5,  cu_wiz_run6 ] {cu_ai_run(16);}
	QCPP_STATE(19.0f, G->cu_wiz_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819522, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:275
void cu_wiz_run6 ()
{
	QCPP_ENTERF(23395, 3);
	// void() cu_wiz_run6 =[ $fly6,  cu_wiz_run7 ] {cu_ai_run(16);}
	QCPP_STATE(20.0f, G->cu_wiz_run7);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819526, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:276
void cu_wiz_run7 ()
{
	QCPP_ENTERF(23396, 3);
	// void() cu_wiz_run7 =[ $fly7,  cu_wiz_run8 ] {cu_ai_run(16);}
	QCPP_STATE(21.0f, G->cu_wiz_run8);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819530, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:277
void cu_wiz_run8 ()
{
	QCPP_ENTERF(23397, 3);
	// void() cu_wiz_run8 =[ $fly8,  cu_wiz_run9 ] {cu_ai_run(16);}
	QCPP_STATE(22.0f, G->cu_wiz_run9);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819534, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:278
void cu_wiz_run9 ()
{
	QCPP_ENTERF(23398, 3);
	// void() cu_wiz_run9 =[ $fly9,  cu_wiz_run10 ] {cu_ai_run(16);}
	QCPP_STATE(23.0f, G->cu_wiz_run10);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819538, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:279
void cu_wiz_run10 ()
{
	QCPP_ENTERF(23399, 3);
	// void() cu_wiz_run10 =[ $fly10,  cu_wiz_run11 ] {cu_ai_run(16);}
	QCPP_STATE(24.0f, G->cu_wiz_run11);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819542, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:280
void cu_wiz_run11 ()
{
	QCPP_ENTERF(23400, 3);
	// void() cu_wiz_run11 =[ $fly11,  cu_wiz_run12 ] {cu_ai_run(16);}
	QCPP_STATE(25.0f, G->cu_wiz_run12);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819546, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:281
void cu_wiz_run12 ()
{
	QCPP_ENTERF(23401, 3);
	// void() cu_wiz_run12 =[ $fly12,  cu_wiz_run13 ] {cu_ai_run(16);}
	QCPP_STATE(26.0f, G->cu_wiz_run13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819550, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:282
void cu_wiz_run13 ()
{
	QCPP_ENTERF(23402, 3);
	// void() cu_wiz_run13 =[ $fly13,  cu_wiz_run14 ] {cu_ai_run(16);}
	QCPP_STATE(27.0f, G->cu_wiz_run14);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819554, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:283
void cu_wiz_run14 ()
{
	QCPP_ENTERF(23403, 3);
	// void() cu_wiz_run14 =[ $fly14,  cu_wiz_run1 ] {cu_ai_run(16);}
	QCPP_STATE(28.0f, G->cu_wiz_run1);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(819558, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:285
void cu_wiz_fast1 ()
{
	QCPP_ENTERF(23404, 2);
	// void() cu_wiz_fast1 =[ $magatt1,  cu_wiz_fast2 ] {cu_ai_face();cu_Wiz_StartFast();}
	QCPP_STATE(29.0f, G->cu_wiz_fast2);
	QCPP_CALL(819561, 0, qct::cu_ai_face);
	QCPP_CALL(819562, 0, qct::cu_Wiz_StartFast);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:286
void cu_wiz_fast2 ()
{
	QCPP_ENTERF(23405, 2);
	// void() cu_wiz_fast2 =[ $magatt2,  cu_wiz_fast3 ] {cu_ai_face();}
	QCPP_STATE(30.0f, G->cu_wiz_fast3);
	QCPP_CALL(819565, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:287
void cu_wiz_fast3 ()
{
	QCPP_ENTERF(23406, 2);
	// void() cu_wiz_fast3 =[ $magatt3,  cu_wiz_fast4 ] {cu_ai_face();}
	QCPP_STATE(31.0f, G->cu_wiz_fast4);
	QCPP_CALL(819568, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:288
void cu_wiz_fast4 ()
{
	QCPP_ENTERF(23407, 2);
	// void() cu_wiz_fast4 =[ $magatt4,  cu_wiz_fast5 ] {cu_ai_face();}
	QCPP_STATE(32.0f, G->cu_wiz_fast5);
	QCPP_CALL(819571, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:289
void cu_wiz_fast5 ()
{
	QCPP_ENTERF(23408, 2);
	// void() cu_wiz_fast5 =[ $magatt5,  cu_wiz_fast6 ] {cu_ai_face();}
	QCPP_STATE(33.0f, G->cu_wiz_fast6);
	QCPP_CALL(819574, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:290
void cu_wiz_fast6 ()
{
	QCPP_ENTERF(23409, 2);
	// void() cu_wiz_fast6 =[ $magatt6,  cu_wiz_fast7 ] {cu_ai_face();}
	QCPP_STATE(34.0f, G->cu_wiz_fast7);
	QCPP_CALL(819577, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:291
void cu_wiz_fast7 ()
{
	QCPP_ENTERF(23410, 2);
	// void() cu_wiz_fast7 =[ $magatt7,  cu_wiz_fast8 ] {cu_ai_face();}
	QCPP_STATE(35.0f, G->cu_wiz_fast8);
	QCPP_CALL(819580, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:292
void cu_wiz_fast8 ()
{
	QCPP_ENTERF(23411, 2);
	// void() cu_wiz_fast8 =[ $magatt8,  cu_wiz_fast9 ] {cu_ai_face();}
	QCPP_STATE(36.0f, G->cu_wiz_fast9);
	QCPP_CALL(819583, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:293
void cu_wiz_fast9 ()
{
	QCPP_ENTERF(23412, 2);
	// void() cu_wiz_fast9 =[ $magatt10,  cu_wiz_fast10 ] {cu_ai_face();}
	QCPP_STATE(38.0f, G->cu_wiz_fast10);
	QCPP_CALL(819586, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:294
void cu_wiz_fast10 ()
{
	QCPP_ENTERF(23413, 2);
	// void() cu_wiz_fast10 =[ $magatt12,  cu_wiz_run1 ] {cu_ai_face();
	QCPP_STATE(40.0f, G->cu_wiz_run1);
	qc::cu_ai_face();
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_ai_attack_finished(3 * random());
		qc::cu_ai_attack_finished(3.0f * qbi::random());
		// else
		// cu_ai_attack_finished(1.5 + random());
	}
	else
	{
		qc::cu_ai_attack_finished(1.5f + qbi::random());
		// cu_WizardAttackFinished();
	}
	qc::cu_WizardAttackFinished();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:302
void cu_wiz_pain1 ()
{
	QCPP_ENTERF(23414, 2);
	// void() cu_wiz_pain1 =[ $pain1,  cu_wiz_pain2 ] {cu_ai_nop();cu_PainFinished(0.2);}
	QCPP_STATE(42.0f, G->cu_wiz_pain2);
	QCPP_CALL(819602, 0, qct::cu_ai_nop);
	F(OFS_PARM0) = 0.200000003f;
	QCPP_CALL(819604, 1, qct::cu_PainFinished);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:303
void cu_wiz_pain2 ()
{
	QCPP_ENTERF(23415, 2);
	// void() cu_wiz_pain2 =[ $pain2,  cu_wiz_pain3 ] {cu_ai_nop();}
	QCPP_STATE(43.0f, G->cu_wiz_pain3);
	QCPP_CALL(819607, 0, qct::cu_ai_nop);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:304
void cu_wiz_pain3 ()
{
	QCPP_ENTERF(23416, 2);
	// void() cu_wiz_pain3 =[ $pain3,  cu_wiz_pain4 ] {cu_ai_nop();}
	QCPP_STATE(44.0f, G->cu_wiz_pain4);
	QCPP_CALL(819610, 0, qct::cu_ai_nop);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:305
void cu_wiz_pain4 ()
{
	QCPP_ENTERF(23417, 2);
	// void() cu_wiz_pain4 =[ $pain4,  cu_wiz_run1 ] {cu_ai_nop();}
	QCPP_STATE(45.0f, G->cu_wiz_run1);
	QCPP_CALL(819613, 0, qct::cu_ai_nop);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:307
void cu_wiz_death1 ()
{
	QCPP_ENTERF(23418, 2);
	float t0;
	// void() cu_wiz_death1 =[ $death1,  cu_wiz_death2 ] {
	QCPP_STATE(46.0f, G->cu_wiz_death2);
	// self.velocity_x = -200 + 400*random();
	t0 = 400.0f * qbi::random();
	QSETF(G->self, fld::velocity_x, 819619, -200.0f + t0);
	// self.velocity_y = -200 + 400*random();
	t0 = 400.0f * qbi::random();
	QSETF(G->self, fld::velocity_y, 819624, -200.0f + t0);
	// self.velocity_z = 100 + 100*random();
	t0 = 100.0f * qbi::random();
	QSETF(G->self, fld::velocity_z, 819629, 100.0f + t0);
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 819634, F(OFS_RETURN));
	// sound (self, cu_CHAN_VOICE, "wizard/wdeath.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55611, "wizard/wdeath.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:314
void cu_wiz_death2 ()
{
	QCPP_ENTERF(23419, 2);
	// void() cu_wiz_death2 =[ $death2,  cu_wiz_death3 ] {}
	QCPP_STATE(47.0f, G->cu_wiz_death3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:315
void cu_wiz_death3 ()
{
	QCPP_ENTERF(23420, 6);
	// void() cu_wiz_death3 =[ $death3,  cu_wiz_death4 ] {self.solid = cu_SOLID_NOT; self.flags = cu_not(self.flags, cu_FL_ONGROUND);}
	QCPP_STATE(48.0f, G->cu_wiz_death4);
	QSETF(G->self, fld::solid, 819646, 0.0f);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 819651, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:316
void cu_wiz_death4 ()
{
	QCPP_ENTERF(23421, 2);
	// void() cu_wiz_death4 =[ $death4,  cu_wiz_death5 ] {}
	QCPP_STATE(49.0f, G->cu_wiz_death5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:317
void cu_wiz_death5 ()
{
	QCPP_ENTERF(23422, 2);
	// void() cu_wiz_death5 =[ $death5,  cu_wiz_death6 ] {}
	QCPP_STATE(50.0f, G->cu_wiz_death6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:320
void cu_wiz_death6 ()
{
	QCPP_ENTERF(23423, 2);
	// void() cu_wiz_death6 =[ $death6,  cu_wiz_death7 ] {}
	QCPP_STATE(51.0f, G->cu_wiz_death7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:321
void cu_wiz_death7 ()
{
	QCPP_ENTERF(23424, 2);
	// void() cu_wiz_death7 =[ $death7,  cu_wiz_death8 ] {}
	QCPP_STATE(52.0f, G->cu_wiz_death8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:322
void cu_wiz_death8 ()
{
	QCPP_ENTERF(23425, 2);
	// void() cu_wiz_death8 =[ $death8,  cu_SUB_Null ] {}// deathvoidcheck(); }
	QCPP_STATE(53.0f, G->cu_SUB_Null);
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:325
void cu_wiz_die ()
{
	QCPP_ENTERF(23426, 3);
	// if (self.health < -40)
	if (E(G->self)->health < -40.0f)
	{
		// cu_Gib ("progs/h_wizard.mdl", self.health);
		qc::cu_Gib(QSTR(53717, "progs/h_wizard.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_wiz_death1 ();
	qc::cu_wiz_death1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:338
void cu_Wiz_Pain (int, float cu_damage)
{
	QCPP_ENTERF(23427, 6);
	float t0;
	// sound (self, cu_CHAN_VOICE, "wizard/wpain.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55614, "wizard/wpain.wav"), 1.0f, G->TRUE_);
	// if (random()*70 > cu_damage)
	t0 = qbi::random() * 70.0f;
	if (t0 > cu_damage)
	{
		// return;  // didn't flinch
		QCPP_LEAVE(); return;
	}
	// cu_wiz_pain1 ();
	qc::cu_wiz_pain1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:348
void cu_monster_wizard_spawn ()
{
	QCPP_ENTERF(23428, 7);
	// self.classname = "monster_wizard";
	QSETI(G->self, fld::classname, 819686, QSTR(53633, "monster_wizard"));
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 819688, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/wizard.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55481, "progs/wizard.mdl"));
	// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 80;
	QSETF(G->self, fld::health, 819697, 80.0f);
	// self.cu_th_stand = cu_wiz_stand1;
	QSETI(G->self, fld::cu_th_stand, 819699, G->cu_wiz_stand1);
	// self.cu_th_walk = cu_wiz_walk1;
	QSETI(G->self, fld::cu_th_walk, 819701, G->cu_wiz_walk1);
	// self.cu_th_run = cu_wiz_run1;
	QSETI(G->self, fld::cu_th_run, 819703, G->cu_wiz_run1);
	// self.cu_th_missile = cu_wiz_fast1;
	QSETI(G->self, fld::cu_th_missile, 819705, G->cu_wiz_fast1);
	// self.cu_th_pain = cu_Wiz_Pain;
	QSETI(G->self, fld::cu_th_pain, 819707, G->cu_Wiz_Pain);
	// self.cu_th_die = cu_wiz_die;
	QSETI(G->self, fld::cu_th_die, 819709, G->cu_wiz_die);
	// self.cu_th_checkattack = cu_WizardCheckAttack;
	QSETI(G->self, fld::cu_th_checkattack, 819711, G->cu_WizardCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was scragged by a Scrag";
		QSETI(G->self, fld::deathtype, 819716, QSTR(76059, "was scragged by a Scrag"));
	}
	// self.height = cu_zeroconvertdefault(self.height, 35);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->height, 35.0f);
	QSETF(G->self, fld::height, 819721, F(OFS_RETURN));
	// self.cu_jump_flag = self.height; // remember original value for short term nav tweaking
	QSETF(G->self, fld::cu_jump_flag, 819724, E(G->self)->height);
	// cu_flymonster_start();
	qc::cu_flymonster_start();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_wizard.qc:375
void cu_monster_wizard_spawner ()
{
	QCPP_ENTERF(23429, 2);
	// void() cu_monster_wizard_spawner = {cu_mon_spawner_use(cu_monster_wizard_spawn);}
	I(OFS_PARM0) = G->cu_monster_wizard_spawn;
	QCPP_CALL(819729, 1, qct::cu_mon_spawner_use);
	QCPP_LEAVE(); return;
}

/*cu:QUAKED monster_wizard (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Scrag (the WIZARD), 80 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
*/
// copper/cu_m_wizard.qc:396
void cu_monster_wizard ()
{
	QCPP_ENTERF(23430, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model ("progs/wizard.mdl");
	QBUILTIN(qb::precache_model, QSTR(55481, "progs/wizard.mdl"));
	// precache_model ("progs/h_wizard.mdl");
	QBUILTIN(qb::precache_model, QSTR(53717, "progs/h_wizard.mdl"));
	// precache_model ("progs/w_spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(53531, "progs/w_spike.mdl"));
	// precache_model (VR_ModelOr("progs/w_spike2.mdl", "progs/w_spike.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76057, "progs/w_spike2.mdl"), QSTR(53531, "progs/w_spike.mdl"))));
	// precache_sound ("wizard/hit.wav");  // used by c code
	QBUILTIN(qb::precache_sound, QSTR(55610, "wizard/hit.wav"));
	// precache_sound ("wizard/wattack.wav");
	QBUILTIN(qb::precache_sound, QSTR(53532, "wizard/wattack.wav"));
	// precache_sound ("wizard/wdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55611, "wizard/wdeath.wav"));
	// precache_sound ("wizard/widle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55612, "wizard/widle1.wav"));
	// precache_sound ("wizard/widle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55613, "wizard/widle2.wav"));
	// precache_sound ("wizard/wpain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55614, "wizard/wpain.wav"));
	// precache_sound ("wizard/wsight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53634, "wizard/wsight.wav"));
	// self.health = 80;
	QSETF(G->self, fld::health, 819769, 80.0f);
	// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// if ( cu_monster_spawnsetup( cu_monster_wizard_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_wizard_spawner) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_wizard_spawn();
	qc::cu_monster_wizard_spawn();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_WizardCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_WizardCheckAttack ();
}
void cu_WizardAttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::cu_WizardAttackFinished ();
	QCPP_DONEG();
}
void cu_launch_wizspike ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_launch_wizspike (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_Wiz_FastFire ()
{
	float *const qg = qcvm->globals;
	qc::cu_Wiz_FastFire ();
	QCPP_DONEG();
}
void cu_Wiz_Shot ()
{
	float *const qg = qcvm->globals;
	qc::cu_Wiz_Shot (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_Wiz_StartFast ()
{
	float *const qg = qcvm->globals;
	qc::cu_Wiz_StartFast ();
	QCPP_DONEG();
}
void cu_Wiz_idlesound ()
{
	float *const qg = qcvm->globals;
	qc::cu_Wiz_idlesound ();
	QCPP_DONEG();
}
void cu_wiz_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand1 ();
	QCPP_DONEG();
}
void cu_wiz_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand2 ();
	QCPP_DONEG();
}
void cu_wiz_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand3 ();
	QCPP_DONEG();
}
void cu_wiz_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand4 ();
	QCPP_DONEG();
}
void cu_wiz_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand5 ();
	QCPP_DONEG();
}
void cu_wiz_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand6 ();
	QCPP_DONEG();
}
void cu_wiz_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand7 ();
	QCPP_DONEG();
}
void cu_wiz_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand8 ();
	QCPP_DONEG();
}
void cu_wiz_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand9 ();
	QCPP_DONEG();
}
void cu_wiz_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand10 ();
	QCPP_DONEG();
}
void cu_wiz_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand11 ();
	QCPP_DONEG();
}
void cu_wiz_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand12 ();
	QCPP_DONEG();
}
void cu_wiz_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand13 ();
	QCPP_DONEG();
}
void cu_wiz_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand14 ();
	QCPP_DONEG();
}
void cu_wiz_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_stand15 ();
	QCPP_DONEG();
}
void cu_wiz_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk1 ();
	QCPP_DONEG();
}
void cu_wiz_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk2 ();
	QCPP_DONEG();
}
void cu_wiz_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk3 ();
	QCPP_DONEG();
}
void cu_wiz_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk4 ();
	QCPP_DONEG();
}
void cu_wiz_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk5 ();
	QCPP_DONEG();
}
void cu_wiz_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk6 ();
	QCPP_DONEG();
}
void cu_wiz_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk7 ();
	QCPP_DONEG();
}
void cu_wiz_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk8 ();
	QCPP_DONEG();
}
void cu_wiz_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk9 ();
	QCPP_DONEG();
}
void cu_wiz_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk10 ();
	QCPP_DONEG();
}
void cu_wiz_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk11 ();
	QCPP_DONEG();
}
void cu_wiz_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk12 ();
	QCPP_DONEG();
}
void cu_wiz_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk13 ();
	QCPP_DONEG();
}
void cu_wiz_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk14 ();
	QCPP_DONEG();
}
void cu_wiz_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_walk15 ();
	QCPP_DONEG();
}
void cu_wiz_side1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side1 ();
	QCPP_DONEG();
}
void cu_wiz_side2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side2 ();
	QCPP_DONEG();
}
void cu_wiz_side3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side3 ();
	QCPP_DONEG();
}
void cu_wiz_side4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side4 ();
	QCPP_DONEG();
}
void cu_wiz_side5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side5 ();
	QCPP_DONEG();
}
void cu_wiz_side6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side6 ();
	QCPP_DONEG();
}
void cu_wiz_side7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side7 ();
	QCPP_DONEG();
}
void cu_wiz_side8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side8 ();
	QCPP_DONEG();
}
void cu_wiz_side9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side9 ();
	QCPP_DONEG();
}
void cu_wiz_side10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side10 ();
	QCPP_DONEG();
}
void cu_wiz_side11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side11 ();
	QCPP_DONEG();
}
void cu_wiz_side12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side12 ();
	QCPP_DONEG();
}
void cu_wiz_side13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side13 ();
	QCPP_DONEG();
}
void cu_wiz_side14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side14 ();
	QCPP_DONEG();
}
void cu_wiz_side15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_side15 ();
	QCPP_DONEG();
}
void cu_wiz_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run1 ();
	QCPP_DONEG();
}
void cu_wiz_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run2 ();
	QCPP_DONEG();
}
void cu_wiz_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run3 ();
	QCPP_DONEG();
}
void cu_wiz_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run4 ();
	QCPP_DONEG();
}
void cu_wiz_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run5 ();
	QCPP_DONEG();
}
void cu_wiz_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run6 ();
	QCPP_DONEG();
}
void cu_wiz_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run7 ();
	QCPP_DONEG();
}
void cu_wiz_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run8 ();
	QCPP_DONEG();
}
void cu_wiz_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run9 ();
	QCPP_DONEG();
}
void cu_wiz_run10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run10 ();
	QCPP_DONEG();
}
void cu_wiz_run11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run11 ();
	QCPP_DONEG();
}
void cu_wiz_run12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run12 ();
	QCPP_DONEG();
}
void cu_wiz_run13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run13 ();
	QCPP_DONEG();
}
void cu_wiz_run14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_run14 ();
	QCPP_DONEG();
}
void cu_wiz_fast1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast1 ();
	QCPP_DONEG();
}
void cu_wiz_fast2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast2 ();
	QCPP_DONEG();
}
void cu_wiz_fast3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast3 ();
	QCPP_DONEG();
}
void cu_wiz_fast4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast4 ();
	QCPP_DONEG();
}
void cu_wiz_fast5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast5 ();
	QCPP_DONEG();
}
void cu_wiz_fast6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast6 ();
	QCPP_DONEG();
}
void cu_wiz_fast7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast7 ();
	QCPP_DONEG();
}
void cu_wiz_fast8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast8 ();
	QCPP_DONEG();
}
void cu_wiz_fast9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast9 ();
	QCPP_DONEG();
}
void cu_wiz_fast10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_fast10 ();
	QCPP_DONEG();
}
void cu_wiz_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_pain1 ();
	QCPP_DONEG();
}
void cu_wiz_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_pain2 ();
	QCPP_DONEG();
}
void cu_wiz_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_pain3 ();
	QCPP_DONEG();
}
void cu_wiz_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_pain4 ();
	QCPP_DONEG();
}
void cu_wiz_death1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death1 ();
	QCPP_DONEG();
}
void cu_wiz_death2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death2 ();
	QCPP_DONEG();
}
void cu_wiz_death3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death3 ();
	QCPP_DONEG();
}
void cu_wiz_death4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death4 ();
	QCPP_DONEG();
}
void cu_wiz_death5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death5 ();
	QCPP_DONEG();
}
void cu_wiz_death6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death6 ();
	QCPP_DONEG();
}
void cu_wiz_death7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death7 ();
	QCPP_DONEG();
}
void cu_wiz_death8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_death8 ();
	QCPP_DONEG();
}
void cu_wiz_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_wiz_die ();
	QCPP_DONEG();
}
void cu_Wiz_Pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_Wiz_Pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_monster_wizard_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_wizard_spawn ();
	QCPP_DONEG();
}
void cu_monster_wizard_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_wizard_spawner ();
	QCPP_DONEG();
}
void cu_monster_wizard ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_wizard ();
	QCPP_DONEG();
}
} // namespace qct
