// ad_mon_bossfiretop.cpp -- the game code of QuakeC's ad/ad_mon_bossfiretop.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int nextthink = 46;
constexpr int ad_walkframe = 3033;
constexpr int think = 44;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int state = 529;
constexpr int frame = 30;
constexpr int ad_attack_speed = 3422;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pain_finished = 3035;
constexpr int use = 43;
constexpr int deadflag = 61;
constexpr int targetname = 91;
constexpr int ad_movetarget2 = 3313;
constexpr int ad_movetarget3 = 3314;
constexpr int ad_attack_finished = 3034;
constexpr int lip = 528;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_run = 3025;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int skin = 31;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int ad_traileffectnum = 3660;
constexpr int mdl = 496;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bboxtype = 3202;
constexpr int ad_bossflag = 3374;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_lastorigin = 3091;
constexpr int max_health = 79;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_infightextra = 3529;
constexpr int ad_pain_ignore = 3494;
constexpr int yaw_speed = 86;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_bouncegrenade = 3406;
constexpr int ad_reflectnails = 3409;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int particleeffectnum = 9676;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossfiretop.qc:37
void ad_ftop_track ()
{
	QCPP_ENTERF(18918, 3);
	int t0;
	glm::vec3 v0;
	// if (self.enemy == world) {
	if (E(G->self)->enemy == G->world)
	{
		// self.enemy = find(world, classname, "player");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		QSETI(G->self, fld::enemy, 606891, I(OFS_RETURN));
		// if (!self.enemy) self.enemy = world;
		if (!E(G->self)->enemy)
		{
			QSETI(G->self, fld::enemy, 606895, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 606902, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		QSETI(G->self, fld::enemy, 606907, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		QSETI(G->self, fld::enemy, 606912, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E(E(G->self)->enemy)->health < 1.0f)
	{
		QSETI(G->self, fld::enemy, 606919, G->world);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_particle_debuff(self.origin+v_forward*32, 96, rint(10+random()*40), ad_PARTICLE_BURST_FIRE);
	v0 = E(G->self)->origin + (G->v_forward * 32.0f);
	t0 = QI(qbi::random() * 40.0f);
	F(OFS_RETURN) = qbi::rint(10.0f + QF(t0));
	qc::ad_particle_debuff(v0, 96.0f, F(OFS_RETURN), G->FL_MONSTER_);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606936, G->time + 0.100000001f);
	// if (self.enemy == world) {
	if (E(G->self)->enemy == G->world)
	{
		// if (self.state == ad_FTOP_ATTACK) self.ad_walkframe = 0;
		if (E(G->self)->state == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_walkframe, 606944, 0.0f);
		}
		// self.think = self.ad_th_stand;
		QSETI(G->self, fld::think, 606947, E(G->self)->ad_th_stand);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_FTOP_IDLE) self.ad_walkframe = 0;
	if (E(G->self)->state == G->TRUE_)
	{
		QSETF(G->self, fld::ad_walkframe, 606953, 0.0f);
	}
	// self.think = self.ad_th_run;
	QSETI(G->self, fld::think, 606956, E(G->self)->ad_th_run);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:72
void ad_ftop_idleframe ()
{
	QCPP_ENTERF(18919, 3);
	// if (self.deadflag > ad_DEAD_NO) return;
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 606964, E(G->self)->max_health);
	// self.takedamage = ad_DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 606966, G->TRUE_);
	// self.state = ad_FTOP_IDLE;
	QSETF(G->self, fld::state, 606968, G->TRUE_);
	// self.frame = $walk1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 606972, 17.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 606976, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 30) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 30.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 606981, 0.0f);
	}
	// ad_ftop_track();
	qc::ad_ftop_track();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:94
void ad_ftop_attackframe ()
{
	QCPP_ENTERF(18920, 3);
	// if (self.deadflag > ad_DEAD_NO) return;
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 606990, E(G->self)->max_health);
	// if (self.ad_pain_finished < time) self.takedamage = ad_DAMAGE_YES;
	if (E(G->self)->ad_pain_finished < G->time)
	{
		QSETF(G->self, fld::takedamage, 606995, G->TRUE_);
	}
	// self.state = ad_FTOP_ATTACK;
	QSETF(G->self, fld::state, 606997, G->VR_ATT_DAGGER_);
	// self.frame = $attack1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 607001, 57.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 607005, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 22) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 22.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 607010, 0.0f);
	}
	// if (self.ad_walkframe == 8) ad_ftop_fire('100 50 250');
	if (E(G->self)->ad_walkframe == 8.0f)
	{
		qc::ad_ftop_fire(glm::vec3(100.0f, 50.0f, 250.0f));
		// else if (self.ad_walkframe == 19) ad_ftop_fire('100 -50 250');
	}
	else if (E(G->self)->ad_walkframe == 19.0f)
	{
		qc::ad_ftop_fire(glm::vec3(100.0f, -50.0f, 250.0f));
	}
	// ad_ftop_track();
	qc::ad_ftop_track();
	// if (self.enemy) ad_ai_face();
	if (E(G->self)->enemy)
	{
		qc::ad_ai_face();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:122
void ad_ftop_fire (glm::vec3 ad_orgofs)
{
	QCPP_ENTERF(18921, 2);
	float ad_projlen;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.deadflag > ad_DEAD_NO) return;
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_WEAPON, "chthon/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69985, "chthon/attack1.wav"), 1.0f, G->TRUE_);
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = QBUILTINV(qb::vectoangles, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// makevectors (ad_offang);
	QBUILTIN(qb::makevectors, ad_offang);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// self.ad_attack_speed = ad_SPEED_LAVABALL + (ad_skill*ad_SPEED_LAVASKILL);
	QSETF(G->self, fld::ad_attack_speed, 607055, G->VR_THROW_MISSILE_SPEED_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// if (ad_skill > ad_SKILL_NORMAL) {
	if (G->ad_skill > G->TRUE_)
	{
		// ad_projlen = vlen(self.enemy.origin - ad_org) / self.ad_attack_speed;
		ad_projlen = qbi::vlen(E(E(G->self)->enemy)->origin - ad_org) / E(G->self)->ad_attack_speed;
		// ad_vec = self.enemy.velocity;
		ad_vec = E(E(G->self)->enemy)->velocity;
		// ad_vec_z = 0;
		ad_vec.z = 0.0f;
		// ad_mdest = self.enemy.origin + ad_projlen * ad_vec;
		ad_mdest = E(E(G->self)->enemy)->origin + (ad_projlen * ad_vec);
		// else ad_mdest = self.enemy.origin;
	}
	else
	{
		ad_mdest = E(E(G->self)->enemy)->origin;
		// ad_dir = normalize (ad_mdest - ad_org);
	}
	ad_dir = qbi::normalize(ad_mdest - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_FIRETOP, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_FIRETOP, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:156
void ad_ftop_lightning ()
{
	QCPP_ENTERF(18922, 2);
	glm::vec3 v0, v1;
	// if (!self.ad_movetarget2) return;
	if (!E(G->self)->ad_movetarget2)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_movetarget3) return;
	if (!E(G->self)->ad_movetarget3)
	{
		QCPP_LEAVE(); return;
	}
	// self.pos1 = self.ad_movetarget2.origin;
	v0 = E(E(G->self)->ad_movetarget2)->origin;
	QSETV3(G->self, fld::pos1, 607098, v0);
	// self.pos2 = self.ad_movetarget3.origin;
	v0 = E(E(G->self)->ad_movetarget3)->origin;
	QSETV3(G->self, fld::pos2, 607102, v0);
	// self.pos2 = self.pos2 - normalize(self.pos2 - self.pos1) * 100;
	v0 = E(G->self)->pos2;
	v1 = qbi::normalize(E(G->self)->pos2 - E(G->self)->pos1) * 100.0f;
	QSETV3(G->self, fld::pos2, 607111, v0 - v1);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING3);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, self.pos1_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos1.x);
	// WriteCoord (ad_MSG_BROADCAST, self.pos1_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos1.y);
	// WriteCoord (ad_MSG_BROADCAST, self.pos1_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos1.z);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos2.x);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos2.y);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos2.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:179
void ad_ftop_pain (int, int, float)
{
	QCPP_ENTERF(18923, 6);
	// self.ad_pain_finished = time + 3;
	QSETF(G->self, fld::ad_pain_finished, 607145, G->time + 3.0f);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 607147, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:186
void ad_ftop_death1 ()
{
	QCPP_ENTERF(18924, 2);
	// void() ad_ftop_death1 = [$death1, ad_ftop_death2] {
	QCPP_STATE(48.0f, G->ad_ftop_death2);
	// ad_ftop_lightning();
	qc::ad_ftop_lightning();
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
	// if (self.noise3 != "") ad_trigger_strs(self.noise3, self);
	if (QI(QCPP_SNE(E(G->self)->noise3, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->noise3)), G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:191
void ad_ftop_death2 ()
{
	QCPP_ENTERF(18925, 2);
	// void() ad_ftop_death2 = [$death2, ad_ftop_death3] {ad_ftop_lightning();};
	QCPP_STATE(49.0f, G->ad_ftop_death3);
	QCPP_CALL(607166, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:192
void ad_ftop_death3 ()
{
	QCPP_ENTERF(18926, 2);
	// void() ad_ftop_death3 = [$death3, ad_ftop_death4] {ad_ftop_lightning();};
	QCPP_STATE(50.0f, G->ad_ftop_death4);
	QCPP_CALL(607169, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:193
void ad_ftop_death4 ()
{
	QCPP_ENTERF(18927, 2);
	// void() ad_ftop_death4 = [$death4, ad_ftop_death5] {};
	QCPP_STATE(51.0f, G->ad_ftop_death5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:194
void ad_ftop_death5 ()
{
	QCPP_ENTERF(18928, 2);
	// void() ad_ftop_death5 = [$death5, ad_ftop_death6] {};
	QCPP_STATE(52.0f, G->ad_ftop_death6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:195
void ad_ftop_death6 ()
{
	QCPP_ENTERF(18929, 2);
	// void() ad_ftop_death6 = [$death6, ad_ftop_death7] {};
	QCPP_STATE(53.0f, G->ad_ftop_death7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:196
void ad_ftop_death7 ()
{
	QCPP_ENTERF(18930, 2);
	// void() ad_ftop_death7 = [$death7, ad_ftop_death8] {};
	QCPP_STATE(54.0f, G->ad_ftop_death8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:197
void ad_ftop_death8 ()
{
	QCPP_ENTERF(18931, 2);
	// void() ad_ftop_death8 = [$death8, ad_ftop_death9] {};
	QCPP_STATE(55.0f, G->ad_ftop_death9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:198
void ad_ftop_death9 ()
{
	QCPP_ENTERF(18932, 7);
	// void() ad_ftop_death9 = [$death9, ad_ftop_death10] {
	QCPP_STATE(56.0f, G->ad_ftop_death10);
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69986, "chthon/lavasplash.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(607187, 5, qct::sound);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->SVC_TEMPENTITY_;
	QCPP_CALL(607190, 2, qct::WriteByte);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->MOVETYPE_BOUNCE_;
	QCPP_CALL(607193, 2, qct::WriteByte);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	F(OFS_PARM1) = E(G->self)->origin.x;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(607196, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	F(OFS_PARM1) = E(G->self)->origin.y;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(607199, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	F(OFS_PARM1) = E(G->self)->origin.z;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(607202, 2, qct::WriteCoord);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:206
void ad_ftop_death10 ()
{
	QCPP_ENTERF(18933, 5);
	// void() ad_ftop_death10 = [$death9, ad_ftop_death11] {
	QCPP_STATE(56.0f, G->ad_ftop_death11);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// self.health = -1;
	QSETF(G->self, fld::health, 607209, -1.0f);
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:212
void ad_ftop_death11 ()
{
	QCPP_ENTERF(18934, 2);
	// void() ad_ftop_death11 = { remove(self); };
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(607215, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:215
void ad_ftop_shocka1 ()
{
	QCPP_ENTERF(18935, 2);
	// void() ad_ftop_shocka1 =[ $shocka1, ad_ftop_shocka2 ] {ad_ftop_lightning();};
	QCPP_STATE(80.0f, G->ad_ftop_shocka2);
	QCPP_CALL(607218, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:216
void ad_ftop_shocka2 ()
{
	QCPP_ENTERF(18936, 2);
	// void() ad_ftop_shocka2 =[ $shocka2, ad_ftop_shocka3 ] {ad_ftop_lightning();};
	QCPP_STATE(81.0f, G->ad_ftop_shocka3);
	QCPP_CALL(607221, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:217
void ad_ftop_shocka3 ()
{
	QCPP_ENTERF(18937, 2);
	// void() ad_ftop_shocka3 =[ $shocka3, ad_ftop_shocka4 ] {ad_ftop_lightning();};
	QCPP_STATE(82.0f, G->ad_ftop_shocka4);
	QCPP_CALL(607224, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:218
void ad_ftop_shocka4 ()
{
	QCPP_ENTERF(18938, 2);
	// void() ad_ftop_shocka4 =[ $shocka4, ad_ftop_shocka5 ] {ad_ftop_lightning();};
	QCPP_STATE(83.0f, G->ad_ftop_shocka5);
	QCPP_CALL(607227, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:219
void ad_ftop_shocka5 ()
{
	QCPP_ENTERF(18939, 2);
	// void() ad_ftop_shocka5 =[ $shocka5, ad_ftop_shocka6 ] {ad_ftop_lightning();};
	QCPP_STATE(84.0f, G->ad_ftop_shocka6);
	QCPP_CALL(607230, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:220
void ad_ftop_shocka6 ()
{
	QCPP_ENTERF(18940, 2);
	// void() ad_ftop_shocka6 =[ $shocka6, ad_ftop_shocka7 ] {ad_ftop_lightning();};
	QCPP_STATE(85.0f, G->ad_ftop_shocka7);
	QCPP_CALL(607233, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:221
void ad_ftop_shocka7 ()
{
	QCPP_ENTERF(18941, 2);
	// void() ad_ftop_shocka7 =[ $shocka7, ad_ftop_shocka8 ] {ad_ftop_lightning();};
	QCPP_STATE(86.0f, G->ad_ftop_shocka8);
	QCPP_CALL(607236, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:222
void ad_ftop_shocka8 ()
{
	QCPP_ENTERF(18942, 2);
	// void() ad_ftop_shocka8 =[ $shocka8, ad_ftop_shocka9 ] {ad_ftop_lightning();};
	QCPP_STATE(87.0f, G->ad_ftop_shocka9);
	QCPP_CALL(607239, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:223
void ad_ftop_shocka9 ()
{
	QCPP_ENTERF(18943, 2);
	// void() ad_ftop_shocka9 =[ $shocka9, ad_ftop_shocka10 ] {ad_ftop_lightning();};
	QCPP_STATE(88.0f, G->ad_ftop_shocka10);
	QCPP_CALL(607242, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:224
void ad_ftop_shocka10 ()
{
	QCPP_ENTERF(18944, 2);
	// void() ad_ftop_shocka10 =[ $shocka10, ad_ftop_death1 ] {ad_ftop_lightning();
	QCPP_STATE(89.0f, G->ad_ftop_death1);
	qc::ad_ftop_lightning();
	// if (self.ad_attack_finished > time) self.think = ad_ftop_shocka1;};
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QSETI(G->self, fld::think, 607249, G->ad_ftop_shocka1);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:228
void ad_ftop_shockb1 ()
{
	QCPP_ENTERF(18945, 2);
	// void() ad_ftop_shockb1 =[ $shockb1, ad_ftop_shockb2 ] {ad_ftop_lightning();};
	QCPP_STATE(90.0f, G->ad_ftop_shockb2);
	QCPP_CALL(607253, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:229
void ad_ftop_shockb2 ()
{
	QCPP_ENTERF(18946, 2);
	// void() ad_ftop_shockb2 =[ $shockb2, ad_ftop_shockb3 ] {ad_ftop_lightning();};
	QCPP_STATE(91.0f, G->ad_ftop_shockb3);
	QCPP_CALL(607256, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:230
void ad_ftop_shockb3 ()
{
	QCPP_ENTERF(18947, 2);
	// void() ad_ftop_shockb3 =[ $shockb3, ad_ftop_shockb4 ] {ad_ftop_lightning();};
	QCPP_STATE(92.0f, G->ad_ftop_shockb4);
	QCPP_CALL(607259, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:231
void ad_ftop_shockb4 ()
{
	QCPP_ENTERF(18948, 2);
	// void() ad_ftop_shockb4 =[ $shockb4, ad_ftop_shockb5 ] {ad_ftop_lightning();};
	QCPP_STATE(93.0f, G->ad_ftop_shockb5);
	QCPP_CALL(607262, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:232
void ad_ftop_shockb5 ()
{
	QCPP_ENTERF(18949, 2);
	// void() ad_ftop_shockb5 =[ $shockb5, ad_ftop_shockb6 ] {ad_ftop_lightning();};
	QCPP_STATE(94.0f, G->ad_ftop_shockb6);
	QCPP_CALL(607265, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:233
void ad_ftop_shockb6 ()
{
	QCPP_ENTERF(18950, 2);
	// void() ad_ftop_shockb6 =[ $shockb6, ad_ftop_shockb7 ] {ad_ftop_lightning();};
	QCPP_STATE(95.0f, G->ad_ftop_shockb7);
	QCPP_CALL(607268, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:234
void ad_ftop_shockb7 ()
{
	QCPP_ENTERF(18951, 2);
	// void() ad_ftop_shockb7 =[ $shockb1, ad_ftop_shockb8 ] {ad_ftop_lightning();};
	QCPP_STATE(90.0f, G->ad_ftop_shockb8);
	QCPP_CALL(607271, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:235
void ad_ftop_shockb8 ()
{
	QCPP_ENTERF(18952, 2);
	// void() ad_ftop_shockb8 =[ $shockb2, ad_ftop_shockb9 ] {ad_ftop_lightning();};
	QCPP_STATE(91.0f, G->ad_ftop_shockb9);
	QCPP_CALL(607274, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:236
void ad_ftop_shockb9 ()
{
	QCPP_ENTERF(18953, 2);
	// void() ad_ftop_shockb9 =[ $shockb3, ad_ftop_shockb10 ] {ad_ftop_lightning();};
	QCPP_STATE(92.0f, G->ad_ftop_shockb10);
	QCPP_CALL(607277, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:237
void ad_ftop_shockb10 ()
{
	QCPP_ENTERF(18954, 2);
	// void() ad_ftop_shockb10 =[ $shockb4, ad_ftop_death1 ] {ad_ftop_lightning();
	QCPP_STATE(93.0f, G->ad_ftop_death1);
	qc::ad_ftop_lightning();
	// if (self.ad_attack_finished > time) self.think = ad_ftop_shockb1;};
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QSETI(G->self, fld::think, 607284, G->ad_ftop_shockb1);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:241
void ad_ftop_shockc1 ()
{
	QCPP_ENTERF(18955, 2);
	// void() ad_ftop_shockc1 =[ $shockc1, ad_ftop_shockc2 ] {ad_ftop_lightning();};
	QCPP_STATE(96.0f, G->ad_ftop_shockc2);
	QCPP_CALL(607288, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:242
void ad_ftop_shockc2 ()
{
	QCPP_ENTERF(18956, 2);
	// void() ad_ftop_shockc2 =[ $shockc2, ad_ftop_shockc3 ] {ad_ftop_lightning();};
	QCPP_STATE(97.0f, G->ad_ftop_shockc3);
	QCPP_CALL(607291, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:243
void ad_ftop_shockc3 ()
{
	QCPP_ENTERF(18957, 2);
	// void() ad_ftop_shockc3 =[ $shockc3, ad_ftop_shockc4 ] {ad_ftop_lightning();};
	QCPP_STATE(98.0f, G->ad_ftop_shockc4);
	QCPP_CALL(607294, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:244
void ad_ftop_shockc4 ()
{
	QCPP_ENTERF(18958, 2);
	// void() ad_ftop_shockc4 =[ $shockc4, ad_ftop_shockc5 ] {ad_ftop_lightning();};
	QCPP_STATE(99.0f, G->ad_ftop_shockc5);
	QCPP_CALL(607297, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:245
void ad_ftop_shockc5 ()
{
	QCPP_ENTERF(18959, 2);
	// void() ad_ftop_shockc5 =[ $shockc5, ad_ftop_shockc6 ] {ad_ftop_lightning();};
	QCPP_STATE(100.0f, G->ad_ftop_shockc6);
	QCPP_CALL(607300, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:246
void ad_ftop_shockc6 ()
{
	QCPP_ENTERF(18960, 2);
	// void() ad_ftop_shockc6 =[ $shockc6, ad_ftop_shockc7 ] {ad_ftop_lightning();};
	QCPP_STATE(101.0f, G->ad_ftop_shockc7);
	QCPP_CALL(607303, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:247
void ad_ftop_shockc7 ()
{
	QCPP_ENTERF(18961, 2);
	// void() ad_ftop_shockc7 =[ $shockc7, ad_ftop_shockc8 ] {ad_ftop_lightning();};
	QCPP_STATE(102.0f, G->ad_ftop_shockc8);
	QCPP_CALL(607306, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:248
void ad_ftop_shockc8 ()
{
	QCPP_ENTERF(18962, 2);
	// void() ad_ftop_shockc8 =[ $shockc8, ad_ftop_shockc9 ] {ad_ftop_lightning();};
	QCPP_STATE(103.0f, G->ad_ftop_shockc9);
	QCPP_CALL(607309, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:249
void ad_ftop_shockc9 ()
{
	QCPP_ENTERF(18963, 2);
	// void() ad_ftop_shockc9 =[ $shockc9, ad_ftop_shockc10 ] {ad_ftop_lightning();};
	QCPP_STATE(104.0f, G->ad_ftop_shockc10);
	QCPP_CALL(607312, 0, qct::ad_ftop_lightning);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:250
void ad_ftop_shockc10 ()
{
	QCPP_ENTERF(18964, 2);
	// void() ad_ftop_shockc10 =[ $shockc10, ad_ftop_death1 ] {ad_ftop_lightning();
	QCPP_STATE(105.0f, G->ad_ftop_death1);
	qc::ad_ftop_lightning();
	// if (self.ad_attack_finished > time) self.think = ad_ftop_shockc1;};
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QSETI(G->self, fld::think, 607319, G->ad_ftop_shockc1);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:255
void ad_ftop_deathsequence ()
{
	QCPP_ENTERF(18965, 11);
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 607322, G->ad_SUB_Null);
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 607324, G->world);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 607326, 0.0f);
	// self.deadflag = ad_DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 607328, G->VR_ATT_DAGGER_);
	// if (self.noise1 != "")
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		// self.ad_movetarget2 = find(world, targetname, self.noise1);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->noise1));
		QSETI(G->self, fld::ad_movetarget2, 607337, I(OFS_RETURN));
	}
	// if (self.noise2 != "")
	if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
	{
		// self.ad_movetarget3 = find(world, targetname, self.noise2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->noise2));
		QSETI(G->self, fld::ad_movetarget3, 607346, I(OFS_RETURN));
	}
	// sound (self, ad_CHAN_WEAPON, "misc/power.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55499, "misc/power.wav"), 1.0f, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
	// self.ad_attack_finished = time + 1.5;
	QSETF(G->self, fld::ad_attack_finished, 607361, G->time + 1.5f);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 607364, F(OFS_RETURN));
	// if (self.lip < 0.3) ad_ftop_shocka1();
	if (E(G->self)->lip < 0.300000012f)
	{
		qc::ad_ftop_shocka1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.6) ad_ftop_shockb1();
	if (E(G->self)->lip < 0.600000024f)
	{
		qc::ad_ftop_shockb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ftop_shockc1();
	qc::ad_ftop_shockc1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:278
void ad_ftop_rise1 ()
{
	QCPP_ENTERF(18966, 7);
	// void() ad_ftop_rise1 =[ $rise1, ad_ftop_rise2 ] {
	QCPP_STATE(0.0f, G->ad_ftop_rise2);
	// sound (self, ad_CHAN_WEAPON, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69986, "chthon/lavasplash.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(607384, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:280
void ad_ftop_rise2 ()
{
	QCPP_ENTERF(18967, 7);
	// void() ad_ftop_rise2 =[ $rise2, ad_ftop_rise3 ] {
	QCPP_STATE(1.0f, G->ad_ftop_rise3);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F(OFS_PARM2) = QF(E(G->self)->ad_sight_sound);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(607392, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:282
void ad_ftop_rise3 ()
{
	QCPP_ENTERF(18968, 2);
	// void() ad_ftop_rise3 =[ $rise3, ad_ftop_rise4 ] {};
	QCPP_STATE(2.0f, G->ad_ftop_rise4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:283
void ad_ftop_rise4 ()
{
	QCPP_ENTERF(18969, 2);
	// void() ad_ftop_rise4 =[ $rise4, ad_ftop_rise5 ] {};
	QCPP_STATE(3.0f, G->ad_ftop_rise5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:284
void ad_ftop_rise5 ()
{
	QCPP_ENTERF(18970, 2);
	// void() ad_ftop_rise5 =[ $rise5, ad_ftop_rise6 ] {};
	QCPP_STATE(4.0f, G->ad_ftop_rise6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:285
void ad_ftop_rise6 ()
{
	QCPP_ENTERF(18971, 2);
	// void() ad_ftop_rise6 =[ $rise6, ad_ftop_rise7 ] {};
	QCPP_STATE(5.0f, G->ad_ftop_rise7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:286
void ad_ftop_rise7 ()
{
	QCPP_ENTERF(18972, 2);
	// void() ad_ftop_rise7 =[ $rise7, ad_ftop_rise8 ] {};
	QCPP_STATE(6.0f, G->ad_ftop_rise8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:287
void ad_ftop_rise8 ()
{
	QCPP_ENTERF(18973, 2);
	// void() ad_ftop_rise8 =[ $rise8, ad_ftop_rise9 ] {};
	QCPP_STATE(7.0f, G->ad_ftop_rise9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:288
void ad_ftop_rise9 ()
{
	QCPP_ENTERF(18974, 2);
	// void() ad_ftop_rise9 =[ $rise9, ad_ftop_rise10 ] {};
	QCPP_STATE(8.0f, G->ad_ftop_rise10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:289
void ad_ftop_rise10 ()
{
	QCPP_ENTERF(18975, 2);
	// void() ad_ftop_rise10 =[ $rise10, ad_ftop_rise11 ] {};
	QCPP_STATE(9.0f, G->ad_ftop_rise11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:290
void ad_ftop_rise11 ()
{
	QCPP_ENTERF(18976, 2);
	// void() ad_ftop_rise11 =[ $rise11, ad_ftop_rise12 ] {};
	QCPP_STATE(10.0f, G->ad_ftop_rise12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:291
void ad_ftop_rise12 ()
{
	QCPP_ENTERF(18977, 2);
	// void() ad_ftop_rise12 =[ $rise12, ad_ftop_rise13 ] {};
	QCPP_STATE(11.0f, G->ad_ftop_rise13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:292
void ad_ftop_rise13 ()
{
	QCPP_ENTERF(18978, 2);
	// void() ad_ftop_rise13 =[ $rise13, ad_ftop_rise14 ] {};
	QCPP_STATE(12.0f, G->ad_ftop_rise14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:293
void ad_ftop_rise14 ()
{
	QCPP_ENTERF(18979, 2);
	// void() ad_ftop_rise14 =[ $rise14, ad_ftop_rise15 ] {};
	QCPP_STATE(13.0f, G->ad_ftop_rise15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:294
void ad_ftop_rise15 ()
{
	QCPP_ENTERF(18980, 2);
	// void() ad_ftop_rise15 =[ $rise15, ad_ftop_rise16 ] {};
	QCPP_STATE(14.0f, G->ad_ftop_rise16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:295
void ad_ftop_rise16 ()
{
	QCPP_ENTERF(18981, 2);
	// void() ad_ftop_rise16 =[ $rise16, ad_ftop_rise17 ] {};
	QCPP_STATE(15.0f, G->ad_ftop_rise17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:296
void ad_ftop_rise17 ()
{
	QCPP_ENTERF(18982, 14);
	// void() ad_ftop_rise17 =[ $rise17, ad_ftop_idleframe ] {
	QCPP_STATE(16.0f, G->ad_ftop_idleframe);
	// self.state = ad_FTOP_IDLE;
	QSETF(G->self, fld::state, 607423, G->TRUE_);
	// self.takedamage = ad_DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 607425, G->TRUE_);
	// self.ad_th_stand = ad_ftop_idleframe;
	QSETI(G->self, fld::ad_th_stand, 607427, G->ad_ftop_idleframe);
	// self.ad_th_run = ad_ftop_attackframe;
	QSETI(G->self, fld::ad_th_run, 607429, G->ad_ftop_attackframe);
	// self.ad_th_pain = ad_ftop_pain;
	QSETI(G->self, fld::ad_th_pain, 607431, G->ad_ftop_pain);
	// self.ad_th_die = ad_ftop_deathsequence;
	QSETI(G->self, fld::ad_th_die, 607433, G->ad_ftop_deathsequence);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:307
void ad_ftop_wakeup ()
{
	QCPP_ENTERF(18983, 13);
	// self.skin = 1;  // Dark lava skin
	QSETF(G->self, fld::skin, 607436, 1.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 607438, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 607440, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 607442, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 607444, G->FL_MONSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.enemy = ad_activator;   // Setup trigger enemy
	QSETI(G->self, fld::enemy, 607453, G->ad_activator);
	// self.use = ad_ftop_deathsequence; // Final death trigger event
	QSETI(G->self, fld::use, 607455, G->ad_ftop_deathsequence);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum("TR_BOSSCHTHON");
	if (G->ad_ext_dppart != 0.0f)
	{
		QBUILTIN(qb::particleeffectnum, QSTR(69998, "TR_BOSSCHTHON"));
		QSETF(G->self, fld::ad_traileffectnum, 607461, F(OFS_RETURN));
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// ad_ftop_rise1 ();
	qc::ad_ftop_rise1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossfiretop.qc:335
void ad_monster_firetopboss ()
{
	QCPP_ENTERF(18984, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	QSETI(G->self, fld::mdl, 607484, QSTR(69988, "progs/mon_bosschthon.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_PROJ_LAVA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LAVA);
	// precache_sound ("chthon/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69985, "chthon/attack1.wav"));
	// precache_sound ("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound ("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// self.ad_pain_sound = "chthon/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 607496, QSTR(69989, "chthon/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "chthon/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 607500, QSTR(69990, "chthon/death1.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_sight_sound = "chthon/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 607504, QSTR(69991, "chthon/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("chthon/lavasplash.wav");
	QBUILTIN(qb::precache_sound, QSTR(69986, "chthon/lavasplash.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 607510, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 607512, 0.0f);
	// self.ad_bbmins = '-128 -128 -24';  // has own entity setup
	QSETV3(G->self, fld::ad_bbmins, 607514, glm::vec3(-128.0f, -128.0f, -24.0f));
	// self.ad_bbmaxs = '128 128 256';
	QSETV3(G->self, fld::ad_bbmaxs, 607516, glm::vec3(128.0f, 128.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	QSETF(G->self, fld::ad_bboxtype, 607518, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 607520, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 607522, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	QSETF(G->self, fld::ad_poisonous, 607524, 0.0f);
	// self.ad_deathstring = " was destroyed by the Firetop Guardian\n";
	QSETI(G->self, fld::ad_deathstring, 607526, QSTR(70224, " was destroyed by the Firetop Guardian\n"));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	QSETV3(G->self, fld::ad_lastorigin, 607529, E(G->self)->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// self.health = self.max_health = ad_MEGADEATH;
	QSETF(G->self, fld::max_health, 607533, G->ad_MEGADEATH);
	QSETF(G->self, fld::health, 607535, G->ad_MEGADEATH);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 607537, 0.0f);
	// self.ad_classtype = ad_CT_MONFIRETOP;
	QSETF(G->self, fld::ad_classtype, 607539, G->ad_CT_MONFIRETOP);
	// self.ad_classgroup = ad_CG_BOSS;
	QSETF(G->self, fld::ad_classgroup, 607541, G->ad_CG_BOSS);
	// self.ad_infightextra = 8;
	QSETF(G->self, fld::ad_infightextra, 607543, 8.0f);
	// self.ad_pain_ignore = 1;
	QSETF(G->self, fld::ad_pain_ignore, 607545, 1.0f);
	// self.yaw_speed = 20;   // Fast turner
	QSETF(G->self, fld::yaw_speed, 607547, 20.0f);
	// self.deadflag = ad_DEAD_NO;
	QSETF(G->self, fld::deadflag, 607549, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	QSETF(G->self, fld::ad_resist_nails, 607551, 1.0f);
	QSETF(G->self, fld::ad_resist_shells, 607553, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.9;
	QSETF(G->self, fld::ad_resist_cells, 607555, 0.899999976f);
	QSETF(G->self, fld::ad_resist_rockets, 607557, 0.899999976f);
	// self.ad_reflectnails = self.ad_bouncegrenade = ad_TRUE;
	QSETF(G->self, fld::ad_bouncegrenade, 607559, G->TRUE_);
	QSETF(G->self, fld::ad_reflectnails, 607561, G->TRUE_);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_ftop_wakeup;
	QSETI(G->self, fld::use, 607564, G->ad_ftop_wakeup);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ftop_track ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_track ();
	QCPP_DONEG();
}
void ad_ftop_idleframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_idleframe ();
	QCPP_DONEG();
}
void ad_ftop_attackframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_attackframe ();
	QCPP_DONEG();
}
void ad_ftop_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_fire (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ftop_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_lightning ();
	QCPP_DONEG();
}
void ad_ftop_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_ftop_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death1 ();
	QCPP_DONEG();
}
void ad_ftop_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death2 ();
	QCPP_DONEG();
}
void ad_ftop_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death3 ();
	QCPP_DONEG();
}
void ad_ftop_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death4 ();
	QCPP_DONEG();
}
void ad_ftop_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death5 ();
	QCPP_DONEG();
}
void ad_ftop_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death6 ();
	QCPP_DONEG();
}
void ad_ftop_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death7 ();
	QCPP_DONEG();
}
void ad_ftop_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death8 ();
	QCPP_DONEG();
}
void ad_ftop_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death9 ();
	QCPP_DONEG();
}
void ad_ftop_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death10 ();
	QCPP_DONEG();
}
void ad_ftop_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_death11 ();
	QCPP_DONEG();
}
void ad_ftop_shocka1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka1 ();
	QCPP_DONEG();
}
void ad_ftop_shocka2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka2 ();
	QCPP_DONEG();
}
void ad_ftop_shocka3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka3 ();
	QCPP_DONEG();
}
void ad_ftop_shocka4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka4 ();
	QCPP_DONEG();
}
void ad_ftop_shocka5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka5 ();
	QCPP_DONEG();
}
void ad_ftop_shocka6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka6 ();
	QCPP_DONEG();
}
void ad_ftop_shocka7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka7 ();
	QCPP_DONEG();
}
void ad_ftop_shocka8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka8 ();
	QCPP_DONEG();
}
void ad_ftop_shocka9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka9 ();
	QCPP_DONEG();
}
void ad_ftop_shocka10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shocka10 ();
	QCPP_DONEG();
}
void ad_ftop_shockb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb1 ();
	QCPP_DONEG();
}
void ad_ftop_shockb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb2 ();
	QCPP_DONEG();
}
void ad_ftop_shockb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb3 ();
	QCPP_DONEG();
}
void ad_ftop_shockb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb4 ();
	QCPP_DONEG();
}
void ad_ftop_shockb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb5 ();
	QCPP_DONEG();
}
void ad_ftop_shockb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb6 ();
	QCPP_DONEG();
}
void ad_ftop_shockb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb7 ();
	QCPP_DONEG();
}
void ad_ftop_shockb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb8 ();
	QCPP_DONEG();
}
void ad_ftop_shockb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb9 ();
	QCPP_DONEG();
}
void ad_ftop_shockb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockb10 ();
	QCPP_DONEG();
}
void ad_ftop_shockc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc1 ();
	QCPP_DONEG();
}
void ad_ftop_shockc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc2 ();
	QCPP_DONEG();
}
void ad_ftop_shockc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc3 ();
	QCPP_DONEG();
}
void ad_ftop_shockc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc4 ();
	QCPP_DONEG();
}
void ad_ftop_shockc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc5 ();
	QCPP_DONEG();
}
void ad_ftop_shockc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc6 ();
	QCPP_DONEG();
}
void ad_ftop_shockc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc7 ();
	QCPP_DONEG();
}
void ad_ftop_shockc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc8 ();
	QCPP_DONEG();
}
void ad_ftop_shockc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc9 ();
	QCPP_DONEG();
}
void ad_ftop_shockc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_shockc10 ();
	QCPP_DONEG();
}
void ad_ftop_deathsequence ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_deathsequence ();
	QCPP_DONEG();
}
void ad_ftop_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise1 ();
	QCPP_DONEG();
}
void ad_ftop_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise2 ();
	QCPP_DONEG();
}
void ad_ftop_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise3 ();
	QCPP_DONEG();
}
void ad_ftop_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise4 ();
	QCPP_DONEG();
}
void ad_ftop_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise5 ();
	QCPP_DONEG();
}
void ad_ftop_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise6 ();
	QCPP_DONEG();
}
void ad_ftop_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise7 ();
	QCPP_DONEG();
}
void ad_ftop_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise8 ();
	QCPP_DONEG();
}
void ad_ftop_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise9 ();
	QCPP_DONEG();
}
void ad_ftop_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise10 ();
	QCPP_DONEG();
}
void ad_ftop_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise11 ();
	QCPP_DONEG();
}
void ad_ftop_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise12 ();
	QCPP_DONEG();
}
void ad_ftop_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise13 ();
	QCPP_DONEG();
}
void ad_ftop_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise14 ();
	QCPP_DONEG();
}
void ad_ftop_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise15 ();
	QCPP_DONEG();
}
void ad_ftop_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise16 ();
	QCPP_DONEG();
}
void ad_ftop_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_rise17 ();
	QCPP_DONEG();
}
void ad_ftop_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_ftop_wakeup ();
	QCPP_DONEG();
}
void ad_monster_firetopboss ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_firetopboss ();
	QCPP_DONEG();
}
} // namespace qct
