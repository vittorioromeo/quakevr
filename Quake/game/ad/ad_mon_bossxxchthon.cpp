// ad_mon_bossxxchthon.cpp -- the game code of QuakeC's ad/ad_mon_bossxxchthon.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int enemy = 75;
constexpr int oldorigin = 13;
constexpr int goalentity = 88;
constexpr int ideal_yaw = 85;
constexpr int health = 48;
constexpr int ad_bosswavetrig = 3576;
constexpr int noise = 101;
constexpr int ad_bosswave = 3573;
constexpr int style = 461;
constexpr int ad_walkframe = 3033;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int ad_sight_nofront = 3517;
constexpr int ad_attack_speed = 3422;
constexpr int count = 527;
constexpr int ad_inpain = 3065;
constexpr int ad_pain_finished = 3035;
constexpr int max_health = 79;
constexpr int oldorigin_z = 15;
constexpr int lip = 528;
constexpr int deadflag = 61;
constexpr int effects = 32;
constexpr int solid = 9;
constexpr int use = 43;
constexpr int takedamage = 59;
constexpr int flags = 76;
constexpr int movetype = 8;
constexpr int skin = 31;
constexpr int yaw_speed = 86;
constexpr int velocity = 16;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_noinfighting = 3530;
constexpr int ad_delaymonstercount = 3532;
constexpr int ad_nomonstercount = 3531;
constexpr int ad_bosswavetotal = 3574;
constexpr int ad_bosswaveqty = 3575;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_attack_finished = 3034;
constexpr int ad_gibhealth = 3231;
constexpr int ad_traileffectnum = 3660;
constexpr int mdl = 496;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1frame = 3791;
constexpr int ad_gib1skin = 3786;
constexpr int ad_dpp_name = 3714;
constexpr int ad_gibtype = 3819;
constexpr int ad_poisonous = 3098;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bboxtype = 3202;
constexpr int ad_bossflag = 3374;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_gibbed = 3232;
constexpr int ad_deathstring = 3500;
constexpr int ad_lastorigin = 3091;
constexpr int ad_exactskin = 3383;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_liquidcheck = 3396;
constexpr int ad_liquidbase = 3395;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int dest2 = 508;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
} // namespace fld
namespace qb
{
constexpr int checkclient = 16;
constexpr int vectoyaw = 12;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int ChangeYaw = 43;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossxxchthon.qc:42
float ad_xxchthon_FindTarget ()
{
	QCPP_ENTERF(18721, 3);
	int ad_client;
	// if (self.health < 1) return ad_FALSE;
	if (E(G->self)->health < 1.0f)
	{
		return QRET(0.0f);
	}
	// if (ad_intermission_running > 0) return ad_FALSE;
	if (G->ad_intermission_running > 0.0f)
	{
		return QRET(0.0f);
	}
	// if (ad_cinematic_running > 0) return ad_FALSE;
	if (G->ad_cinematic_running > 0.0f)
	{
		return QRET(0.0f);
	}
	// ad_client = checkclient ();
	ad_client = QBUILTINI(qb::checkclient);
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		return QRET(0.0f);
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return ad_FALSE;
	if (!QI((float)((int)E(ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		return QRET(0.0f);
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E(ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return QRET(0.0f);
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return ad_FALSE;
	if ((float)((int)E(ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return QRET(0.0f);
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible(ad_client);
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI(G->ad_enemy_vis))
	{
		return QRET(0.0f);
	}
	// if (self.ad_sight_nofront == ad_FALSE && !ad_infront(ad_client)) return ad_FALSE;
	if (E(G->self)->ad_sight_nofront == G->cVR_OffHand && !qc::ad_infront(ad_client))
	{
		return QRET(0.0f);
	}
	// self.enemy = ad_client;
	QSETI(G->self, fld::enemy, 602019, ad_client);
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 602022, E(G->self)->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	QSETI(G->self, fld::goalentity, 602025, E(G->self)->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 602032, F(OFS_RETURN));
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossxxchthon.qc:79
void ad_xxchthon_WaveSetupHP ()
{
	QCPP_ENTERF(18722, 4);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (E(G->self)->ad_bosswave >= E(G->self)->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		QSETF(G->self, fld::health, 602040, E(G->self)->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		QSETF(G->self, fld::ad_bosswavetrig, 602042, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (E(G->self)->ad_bosswavetotal - E(G->self)->ad_bosswave) + 1.0f;
		t0 = t0 * E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::health, 602051, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = E(G->self)->health - E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::ad_bosswavetrig, 602056, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	QBUILTIN(qb::dprint, QSTR(69817, "...... Wave ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswave));
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	QBUILTIN(qb::dprint, QSTR(66996, " / "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	QBUILTIN(qb::dprint, QSTR(67610, ") HP ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	QBUILTIN(qb::dprint, QSTR(67612, ") Trig ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswavetrig));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:105
float ad_xxchthon_WaveCheck ()
{
	QCPP_ENTERF(18723, 3);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		QSETI(G->self, fld::noise, 602093, QSTR(53425, ""));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			QSETI(G->self, fld::noise, 602099, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			QSETI(G->self, fld::noise, 602106, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			QSETI(G->self, fld::noise, 602113, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			QSETI(G->self, fld::noise, 602120, E(G->self)->noise4);
			break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise)), G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		QSETF(G->self, fld::ad_bosswave, 602130, E(G->self)->ad_bosswave + 1.0f);
		// ad_xxchthon_WaveSetupHP();
		qc::ad_xxchthon_WaveSetupHP();
		// self.style = ad_CHTHON_PHASE3; // Frenzy mode
		QSETF(G->self, fld::style, 602133, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bossxxchthon.qc:130
void ad_xxchthon_WaveTrigger ()
{
	QCPP_ENTERF(18724, 10);
	// ad_T_Damage (self, self, self, (self.health-self.ad_bosswavetrig)+1, ad_NOARMOR);
	qc::ad_T_Damage(G->self, G->self, G->self, (E(G->self)->health - E(G->self)->ad_bosswavetrig) + 1.0f, G->VR_ATT_DAGGER_);
	// dprint("\b[BOSS]\b Force Wave HP ("); dprint(ftos(self.health));
	QBUILTIN(qb::dprint, QSTR(70020, "...... Force Wave HP ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	QBUILTIN(qb::dprint, QSTR(67612, ") Trig ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswavetrig));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:144
void ad_xxchthon_idleframe ()
{
	QCPP_ENTERF(18725, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 602172, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 30) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 30.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 602177, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 602180, G->time + 0.100000001f);
	// self.think = ad_xxchthon_idleframe;
	QSETI(G->self, fld::think, 602182, G->ad_xxchthon_idleframe);
	// self.frame = $walk1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 602186, 17.0f + E(G->self)->ad_walkframe);
	// if (ad_xxchthon_WaveCheck() == ad_TRUE) self.ad_th_jump();
	F(OFS_RETURN) = qc::ad_xxchthon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_jump);
		// else if (ad_xxchthon_FindTarget()) self.ad_th_missile();
	}
	else
	{
		t0 = qc::ad_xxchthon_FindTarget() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_missile);
		}
		// if (random() < 0.1) {
	}
	t0 = qbi::random() < 0.100000001f;
	if (QI(t0))
	{
		// self.ad_sight_nofront = ad_TRUE;
		QSETF(G->self, fld::ad_sight_nofront, 602202, G->TRUE_);
		// self.ideal_yaw = ad_anglemod(self.angles_y + 45 + (random()*90));
		t0 = E(G->self)->angles.y + 45.0f;
		t1 = QI(qbi::random() * 90.0f);
		F(OFS_RETURN) = qc::ad_anglemod(t0 + QF(t1));
		QSETF(G->self, fld::ideal_yaw, 602210, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:176
void ad_xxchthon_idle ()
{
	QCPP_ENTERF(18726, 3);
	// void() ad_xxchthon_idle ={ self.ad_walkframe = 0; ad_xxchthon_idleframe(); };
	QSETF(G->self, fld::ad_walkframe, 602214, 0.0f);
	qc::ad_xxchthon_idleframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:182
void ad_xxchthon_missile (glm::vec3 ad_orgofs)
{
	QCPP_ENTERF(18727, 2);
	float ad_projlen;
	int t1;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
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
	// self.ad_attack_speed = self.pos1_x + (ad_skill*self.pos1_y);
	t1 = QI(E(G->self)->pos1.x + (G->ad_skill * E(G->self)->pos1.y));
	QSETF(G->self, fld::ad_attack_speed, 602243, QF(t1));
	// if (ad_skill > ad_SKILL_HARD) {
	if (G->ad_skill > G->VR_ATT_DAGGER_)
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
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_CHTHON, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_CHTHON, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:215
void ad_xxchthon_attackframe ()
{
	QCPP_ENTERF(18728, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 0:
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 7) ad_xxchthon_missile('100 100 200');
		break;
	case 7:
		qc::ad_xxchthon_missile(glm::vec3(100.0f, 100.0f, 200.0f));
		// else if (self.ad_walkframe == 18) ad_xxchthon_missile('100 -100 200');
		break;
	case 18:
		qc::ad_xxchthon_missile(glm::vec3(100.0f, -100.0f, 200.0f));
		break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 602300, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 22) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 22.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 602305, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 602308, G->time + 0.100000001f);
	// self.think = ad_xxchthon_attackframe;
	QSETI(G->self, fld::think, 602310, G->ad_xxchthon_attackframe);
	// self.ad_sight_nofront = ad_FALSE;
	QSETF(G->self, fld::ad_sight_nofront, 602312, 0.0f);
	// self.frame = $attack1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 602316, 57.0f + E(G->self)->ad_walkframe);
	// if (ad_xxchthon_WaveCheck() == ad_TRUE) self.ad_th_jump();
	F(OFS_RETURN) = qc::ad_xxchthon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_jump);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.health < 1) self.enemy = world;
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		QSETI(G->self, fld::enemy, 602328, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		QSETI(G->self, fld::enemy, 602333, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		QSETI(G->self, fld::enemy, 602338, G->world);
		// else if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	else if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 602346, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E(E(G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 602354, G->world);
	}
	// if (!self.enemy) self.ad_th_stand();
	if (!E(G->self)->enemy)
	{
		QCALLD(E(G->self)->ad_th_stand);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_face();
	qc::ad_ai_face();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:254
void ad_xxchthon_attack ()
{
	QCPP_ENTERF(18729, 3);
	// void() ad_xxchthon_attack ={ self.ad_walkframe = 0; ad_xxchthon_attackframe(); };
	QSETF(G->self, fld::ad_walkframe, 602363, 0.0f);
	qc::ad_xxchthon_attackframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:260
void ad_xxchthon_shakeattack ()
{
	QCPP_ENTERF(18730, 5);
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
	// self.ad_attack_speed = self.ad_pos3_x;
	QSETF(G->self, fld::ad_attack_speed, 602368, E(G->self)->ad_pos3.x);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.dest2);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->dest2);
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_ang_y = rint(random()*360);
	ad_ang.y = qbi::rint(qbi::random() * 360.0f);
	// makevectors(ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * E(G->self)->ad_attack_speed;
	// ad_dir_z = self.ad_pos3_y;
	ad_dir.z = E(G->self)->ad_pos3.y;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_CHTHON2);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_CHTHON2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:285
void ad_xxchthon_shakeframe ()
{
	QCPP_ENTERF(18731, 1);
	float t0;
	// if (random() < 0.75) ad_xxchthon_shakeattack();
	t0 = qbi::random() < 0.75f;
	if (QI(t0))
	{
		qc::ad_xxchthon_shakeattack();
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 602402, G->time + 0.100000001f);
	// self.think = ad_xxchthon_shakeframe;
	QSETI(G->self, fld::think, 602404, G->ad_xxchthon_shakeframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 602408, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) {
	if (E(G->self)->ad_walkframe > 9.0f)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 602413, 0.0f);
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 602417, E(G->self)->count + 1.0f);
		// self.ad_inpain = self.ad_inpain + 1;
		QSETF(G->self, fld::ad_inpain, 602421, E(G->self)->ad_inpain + 1.0f);
		// if (self.count > 1) {
		if (E(G->self)->count > 1.0f)
		{
			// ad_Resist_ChangeType(self, ad_FALSE);
			qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
			// self.style = ad_CHTHON_PHASE2;
			QSETF(G->self, fld::style, 602429, G->VR_ATT_DAGGER_);
			// self.think = self.ad_th_missile;
			QSETI(G->self, fld::think, 602432, E(G->self)->ad_th_missile);
		}
		// if (self.ad_inpain == 0) self.frame = $shocka1 + self.ad_walkframe;
	}
	if (E(G->self)->ad_inpain == 0.0f)
	{
		QSETF(G->self, fld::frame, 602439, 80.0f + E(G->self)->ad_walkframe);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.frame = $shockc1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 602444, 96.0f + E(G->self)->ad_walkframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:316
void ad_xxchthon_shake ()
{
	QCPP_ENTERF(18732, 6);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_sight_sound)), 1.0f, G->TRUE_);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.ad_walkframe = self.count = self.ad_inpain = 0;
	QSETF(G->self, fld::ad_inpain, 602456, 0.0f);
	QSETF(G->self, fld::count, 602458, 0.0f);
	QSETF(G->self, fld::ad_walkframe, 602460, 0.0f);
	// ad_xxchthon_shakeframe();
	qc::ad_xxchthon_shakeframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:328
void ad_xxchthon_pain (int ad_inflictor, int, float ad_damage)
{
	QCPP_ENTERF(18733, 1);
	float t0, t1;
	// if (ad_xxchthon_WaveCheck() == ad_TRUE) {self.ad_th_jump(); return;}
	F(OFS_RETURN) = qc::ad_xxchthon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_jump);
		QCPP_LEAVE(); return;
	}
	// self.ad_pain_finished = time + 2 + random()*2;
	t0 = G->time + 2.0f;
	t1 = qbi::random() * 2.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::ad_pain_finished, 602474, t0);
	// ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 200.0f, 50.0f, 150.0f);
	// if (ad_damage > 30) ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 250);
	if (ad_damage > 30.0f)
	{
		qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 200.0f, 50.0f, 250.0f);
	}
	// if (random() < 0.2 && ad_damage > 30)
	t0 = qbi::random() < 0.200000003f;
	if (t0 && (ad_damage > 30.0f))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:345
void ad_xxchthon_lavasplash ()
{
	QCPP_ENTERF(18734, 6);
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69986, "chthon/lavasplash.wav"), 1.0f, G->TRUE_);
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (self.spawnflags & ad_MON_CHTHON_GREEN)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// pointparticles(particleeffectnum("TE_SLIMESPLASH"), self.origin, '0 0 0', 1);
			QBUILTIN(qb::particleeffectnum, QSTR(70021, "TE_SLIMESPLASH"));
			QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else
			goto s602543;
		}
		// pointparticles(particleeffectnum("TE_LAVASPLASH"), self.origin, '0 0 0', 1);
		QBUILTIN(qb::particleeffectnum, QSTR(70022, "TE_LAVASPLASH"));
		QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
		// };
		QCPP_LEAVE(); return;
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
	// };
s602543:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:366
void ad_xxchthon_explode ()
{
	QCPP_ENTERF(18735, 2);
	int t0;
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// self.max_health = ad_MON_GIBEXPLOSION;
	QSETF(G->self, fld::max_health, 602546, G->CONTENT_SLIME_);
	// ad_ThrowGib(11, 15 + rint(random()*10)); // lava explosions
	t0 = QI(15.0f + qbi::rint(qbi::random() * 10.0f));
	qc::ad_ThrowGib(11.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:377
void ad_xxchthon_explosion ()
{
	QCPP_ENTERF(18736, 5);
	float t1;
	int t0;
	glm::vec3 v0;
	// self.oldorigin = self.origin + ad_vecrand(0,100,ad_TRUE);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_vecrand(0.0f, 100.0f, G->TRUE_);
	QSETV3(G->self, fld::oldorigin, 602562, v0);
	// self.oldorigin_z = self.origin_z + 50 + random()*100;
	t0 = QI(E(G->self)->origin.z + 50.0f);
	t1 = qbi::random() * 100.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::oldorigin_z, 602569, QF(t0));
	// ad_SpawnProjectileSmoke(self.oldorigin, 100, 400, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->oldorigin, 100.0f, 400.0f, 100.0f);
	// if (random() < 0.5) self.lip = ad_EXPLODE_MED;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETF(G->self, fld::lip, 602579, G->VR_ATT_DAGGER_);
		// else self.lip = ad_EXPLODE_BIG;
	}
	else
	{
		QSETF(G->self, fld::lip, 602582, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_SpawnExplosion(self.lip, self.oldorigin, "");
	}
	qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->oldorigin, QSTR(53425, ""));
	// ad_ThrowGib(11, 1);
	qc::ad_ThrowGib(11.0f, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:391
void ad_xxchthon_death1 ()
{
	QCPP_ENTERF(18737, 2);
	// void() ad_xxchthon_death1 = [$death1, ad_xxchthon_death2] {};
	QCPP_STATE(48.0f, G->ad_xxchthon_death2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:392
void ad_xxchthon_death2 ()
{
	QCPP_ENTERF(18738, 2);
	// void() ad_xxchthon_death2 = [$death2, ad_xxchthon_death3] {ad_xxchthon_explosion();};
	QCPP_STATE(49.0f, G->ad_xxchthon_death3);
	QCPP_CALL(602595, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:393
void ad_xxchthon_death3 ()
{
	QCPP_ENTERF(18739, 2);
	// void() ad_xxchthon_death3 = [$death3, ad_xxchthon_death4] {ad_xxchthon_explosion();};
	QCPP_STATE(50.0f, G->ad_xxchthon_death4);
	QCPP_CALL(602598, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:394
void ad_xxchthon_death4 ()
{
	QCPP_ENTERF(18740, 2);
	// void() ad_xxchthon_death4 = [$death4, ad_xxchthon_death5] {ad_xxchthon_explosion();};
	QCPP_STATE(51.0f, G->ad_xxchthon_death5);
	QCPP_CALL(602601, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:395
void ad_xxchthon_death5 ()
{
	QCPP_ENTERF(18741, 2);
	// void() ad_xxchthon_death5 = [$death5, ad_xxchthon_death6] {ad_xxchthon_explosion();};
	QCPP_STATE(52.0f, G->ad_xxchthon_death6);
	QCPP_CALL(602604, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:396
void ad_xxchthon_death6 ()
{
	QCPP_ENTERF(18742, 2);
	// void() ad_xxchthon_death6 = [$death6, ad_xxchthon_death7] {ad_xxchthon_explosion();};
	QCPP_STATE(53.0f, G->ad_xxchthon_death7);
	QCPP_CALL(602607, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:397
void ad_xxchthon_death7 ()
{
	QCPP_ENTERF(18743, 2);
	// void() ad_xxchthon_death7 = [$death7, ad_xxchthon_death8] {ad_xxchthon_explosion();};
	QCPP_STATE(54.0f, G->ad_xxchthon_death8);
	QCPP_CALL(602610, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:398
void ad_xxchthon_death8 ()
{
	QCPP_ENTERF(18744, 2);
	// void() ad_xxchthon_death8 = [$death8, ad_xxchthon_death9] {ad_xxchthon_explosion();};
	QCPP_STATE(55.0f, G->ad_xxchthon_death9);
	QCPP_CALL(602613, 0, qct::ad_xxchthon_explosion);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:399
void ad_xxchthon_death9 ()
{
	QCPP_ENTERF(18745, 2);
	// void() ad_xxchthon_death9 = [$death9, ad_xxchthon_explode] {ad_xxchthon_lavasplash();};
	QCPP_STATE(56.0f, G->ad_xxchthon_explode);
	QCPP_CALL(602616, 0, qct::ad_xxchthon_lavasplash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:403
void ad_xxchthon_die ()
{
	QCPP_ENTERF(18746, 16);
	// self.style = ad_CHTHON_PHASE4;  // Game Over for Chthon!
	QSETF(G->self, fld::style, 602618, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.deadflag = ad_DEAD_DEAD;  // the rock finally crashed
	QSETF(G->self, fld::deadflag, 602620, G->VR_ATT_DAGGER_);
	// self.effects = 0;    // Remove effects on death
	QSETF(G->self, fld::effects, 602622, 0.0f);
	// self.solid = ad_SOLID_NOT;   // no longer need to block
	QSETF(G->self, fld::solid, 602624, 0.0f);
	// self.max_health = ad_MON_GIBEXPLOSION;
	QSETF(G->self, fld::max_health, 602626, G->CONTENT_SLIME_);
	// sound (self, ad_CHAN_VOICE, "chthon/death1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69990, "chthon/death1.wav"), 1.0f, G->TRUE_);
	// ad_xxchthon_death1 ();
	qc::ad_xxchthon_death1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:417
void ad_xxchthon_rise1 ()
{
	QCPP_ENTERF(18747, 2);
	// void() ad_xxchthon_rise1 =[ $rise1, ad_xxchthon_rise2 ] {ad_xxchthon_lavasplash();};
	QCPP_STATE(0.0f, G->ad_xxchthon_rise2);
	QCPP_CALL(602637, 0, qct::ad_xxchthon_lavasplash);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:418
void ad_xxchthon_rise2 ()
{
	QCPP_ENTERF(18748, 7);
	// void() ad_xxchthon_rise2 =[ $rise2, ad_xxchthon_rise3 ] {
	QCPP_STATE(1.0f, G->ad_xxchthon_rise3);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F(OFS_PARM2) = QF(E(G->self)->ad_sight_sound);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(602645, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:420
void ad_xxchthon_rise3 ()
{
	QCPP_ENTERF(18749, 2);
	// void() ad_xxchthon_rise3 =[ $rise3, ad_xxchthon_rise4 ] {};
	QCPP_STATE(2.0f, G->ad_xxchthon_rise4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:421
void ad_xxchthon_rise4 ()
{
	QCPP_ENTERF(18750, 2);
	// void() ad_xxchthon_rise4 =[ $rise4, ad_xxchthon_rise5 ] {ad_ai_face();};
	QCPP_STATE(3.0f, G->ad_xxchthon_rise5);
	QCPP_CALL(602650, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:422
void ad_xxchthon_rise5 ()
{
	QCPP_ENTERF(18751, 2);
	// void() ad_xxchthon_rise5 =[ $rise5, ad_xxchthon_rise6 ] {};
	QCPP_STATE(4.0f, G->ad_xxchthon_rise6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:423
void ad_xxchthon_rise6 ()
{
	QCPP_ENTERF(18752, 2);
	// void() ad_xxchthon_rise6 =[ $rise6, ad_xxchthon_rise7 ] {ad_ai_face();};
	QCPP_STATE(5.0f, G->ad_xxchthon_rise7);
	QCPP_CALL(602655, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:424
void ad_xxchthon_rise7 ()
{
	QCPP_ENTERF(18753, 2);
	// void() ad_xxchthon_rise7 =[ $rise7, ad_xxchthon_rise8 ] {};
	QCPP_STATE(6.0f, G->ad_xxchthon_rise8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:425
void ad_xxchthon_rise8 ()
{
	QCPP_ENTERF(18754, 2);
	// void() ad_xxchthon_rise8 =[ $rise8, ad_xxchthon_rise9 ] {ad_ai_face();};
	QCPP_STATE(7.0f, G->ad_xxchthon_rise9);
	QCPP_CALL(602660, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:426
void ad_xxchthon_rise9 ()
{
	QCPP_ENTERF(18755, 2);
	// void() ad_xxchthon_rise9 =[ $rise9, ad_xxchthon_rise10 ] {};
	QCPP_STATE(8.0f, G->ad_xxchthon_rise10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:427
void ad_xxchthon_rise10 ()
{
	QCPP_ENTERF(18756, 2);
	// void() ad_xxchthon_rise10 =[ $rise10, ad_xxchthon_rise11 ] {ad_ai_face();};
	QCPP_STATE(9.0f, G->ad_xxchthon_rise11);
	QCPP_CALL(602665, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:428
void ad_xxchthon_rise11 ()
{
	QCPP_ENTERF(18757, 2);
	// void() ad_xxchthon_rise11 =[ $rise11, ad_xxchthon_rise12 ] {};
	QCPP_STATE(10.0f, G->ad_xxchthon_rise12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:429
void ad_xxchthon_rise12 ()
{
	QCPP_ENTERF(18758, 2);
	// void() ad_xxchthon_rise12 =[ $rise12, ad_xxchthon_rise13 ] {ad_ai_face();};
	QCPP_STATE(11.0f, G->ad_xxchthon_rise13);
	QCPP_CALL(602670, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:430
void ad_xxchthon_rise13 ()
{
	QCPP_ENTERF(18759, 2);
	// void() ad_xxchthon_rise13 =[ $rise13, ad_xxchthon_rise14 ] {};
	QCPP_STATE(12.0f, G->ad_xxchthon_rise14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:431
void ad_xxchthon_rise14 ()
{
	QCPP_ENTERF(18760, 2);
	// void() ad_xxchthon_rise14 =[ $rise14, ad_xxchthon_rise15 ] {ad_ai_face();};
	QCPP_STATE(13.0f, G->ad_xxchthon_rise15);
	QCPP_CALL(602675, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:432
void ad_xxchthon_rise15 ()
{
	QCPP_ENTERF(18761, 2);
	// void() ad_xxchthon_rise15 =[ $rise15, ad_xxchthon_rise16 ] {};
	QCPP_STATE(14.0f, G->ad_xxchthon_rise16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:433
void ad_xxchthon_rise16 ()
{
	QCPP_ENTERF(18762, 2);
	// void() ad_xxchthon_rise16 =[ $rise16, ad_xxchthon_rise17 ] {ad_ai_face();};
	QCPP_STATE(15.0f, G->ad_xxchthon_rise17);
	QCPP_CALL(602680, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:434
void ad_xxchthon_rise17 ()
{
	QCPP_ENTERF(18763, 4);
	// void() ad_xxchthon_rise17 =[ $rise17, ad_xxchthon_attack ] {
	QCPP_STATE(16.0f, G->ad_xxchthon_attack);
	// if (self.ad_bosswaveuse > 0) self.use = ad_xxchthon_WaveTrigger;
	if (E(G->self)->ad_bosswaveuse > 0.0f)
	{
		QSETI(G->self, fld::use, 602686, G->ad_xxchthon_WaveTrigger);
	}
	// self.style = ad_CHTHON_PHASE2;  // Start fighting
	QSETF(G->self, fld::style, 602688, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 602690, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:445
void ad_xxchthon_awake ()
{
	QCPP_ENTERF(18764, 18);
	int t0;
	// self.use = ad_SUB_Null;   // No more triggers
	QSETI(G->self, fld::use, 602693, G->ad_SUB_Null);
	// self.style = ad_CHTHON_PHASE1;  // Rising from Lava
	QSETF(G->self, fld::style, 602695, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 602697, G->FL_MONSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 602699, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 602701, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.frame = 0; self.skin = self.ad_exactskin;
	QSETF(G->self, fld::frame, 602703, 0.0f);
	QSETF(G->self, fld::skin, 602706, E(G->self)->ad_exactskin);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.takedamage = ad_DAMAGE_NO; // Still immune to damage
	QSETF(G->self, fld::takedamage, 602715, 0.0f);
	// self.yaw_speed = 20;   // Average Speed
	QSETF(G->self, fld::yaw_speed, 602717, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity, 602719, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 602721, 0.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	QSETF(G->self, fld::ad_noinfighting, 602723, G->TRUE_);
	// if (self.ad_delaymonstercount) {
	if (E(G->self)->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		QSETF(G->self, fld::ad_delaymonstercount, 602728, 0.0f);
		QSETF(G->self, fld::ad_nomonstercount, 602730, 0.0f);
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_Resist_CheckRange(self);  // Double check values
	qc::ad_Resist_CheckRange(G->self);
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save(G->self);
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 5;
	if (E(G->self)->ad_bosswave < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswavetotal, 602742, 5.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		QSETF(G->self, fld::ad_bosswavetotal, 602746, E(G->self)->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	QSETF(G->self, fld::ad_bosswave, 602748, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (E(G->self)->ad_bosswaveqty < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswaveqty, 602753, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI(E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty);
	QSETF(G->self, fld::max_health, 602758, QF(t0));
	// ad_xxchthon_WaveSetupHP();
	qc::ad_xxchthon_WaveSetupHP();
	// self.ad_th_stand = ad_xxchthon_idle;
	QSETI(G->self, fld::ad_th_stand, 602761, G->ad_xxchthon_idle);
	// self.ad_th_walk = ad_xxchthon_idle;
	QSETI(G->self, fld::ad_th_walk, 602763, G->ad_xxchthon_idle);
	// self.ad_th_run = ad_xxchthon_idle;
	QSETI(G->self, fld::ad_th_run, 602765, G->ad_xxchthon_idle);
	// self.ad_th_missile = ad_xxchthon_attack;
	QSETI(G->self, fld::ad_th_missile, 602767, G->ad_xxchthon_attack);
	// self.ad_th_jump = ad_xxchthon_shake;
	QSETI(G->self, fld::ad_th_jump, 602769, G->ad_xxchthon_shake);
	// self.ad_th_pain = ad_xxchthon_pain;
	QSETI(G->self, fld::ad_th_pain, 602771, G->ad_xxchthon_pain);
	// self.ad_th_die = ad_xxchthon_die;
	QSETI(G->self, fld::ad_th_die, 602773, G->ad_xxchthon_die);
	// self.ad_pain_finished = time + 3;  // Make pain go away
	QSETF(G->self, fld::ad_pain_finished, 602776, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	QSETF(G->self, fld::ad_attack_finished, 602779, G->time + 2.0f);
	// self.ad_gibhealth = -1000;    // Special death sequence
	QSETF(G->self, fld::ad_gibhealth, 602781, -1000.0f);
	// self.enemy = ad_activator;
	QSETI(G->self, fld::enemy, 602783, G->ad_activator);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
	if (G->ad_ext_dppart != 0.0f)
	{
		QBUILTIN(qb::particleeffectnum, QF(E(G->self)->ad_dpp_name));
		QSETF(G->self, fld::ad_traileffectnum, 602789, F(OFS_RETURN));
	}
	// ad_xxchthon_rise1 ();
	qc::ad_xxchthon_rise1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxchthon.qc:510
void ad_monster_chthon ()
{
	QCPP_ENTERF(18765, 1);
	float t0;
	int t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	QSETI(G->self, fld::mdl, 602797, QSTR(69988, "progs/mon_bosschthon.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model(ad_MODEL_PROJ_CHTHON1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_CHTHON1);
	// self.ad_gib1mdl = ad_MODEL_PROJ_CHTHON1;
	QSETI(G->self, fld::ad_gib1mdl, 602803, G->ad_MODEL_PROJ_CHTHON1);
	// self.ad_gib1frame = 9;
	QSETF(G->self, fld::ad_gib1frame, 602805, 9.0f);
	// if (self.spawnflags & ad_MON_CHTHON_GREEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.skin = self.ad_gib1skin = 2;
		QSETF(G->self, fld::ad_gib1skin, 602811, 2.0f);
		QSETF(G->self, fld::skin, 602813, 2.0f);
		// precache_model (ad_MODEL_PROJ_SLIME);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SLIME);
		// self.ad_dpp_name = "TR_BOSSCHTHONGRN";
		QSETI(G->self, fld::ad_dpp_name, 602817, QSTR(70023, "TR_BOSSCHTHONGRN"));
		// self.ad_gibtype = ad_GIBTYPE_POISON;
		QSETF(G->self, fld::ad_gibtype, 602819, G->MOVETYPE_BOUNCE_);
		// self.ad_poisonous = ad_TRUE;
		QSETF(G->self, fld::ad_poisonous, 602821, G->TRUE_);
		// else {
		// if (self.spawnflags & ad_MON_CHTHON_RED) {
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.skin = self.ad_gib1skin = 1;
			QSETF(G->self, fld::ad_gib1skin, 602828, 1.0f);
			QSETF(G->self, fld::skin, 602830, 1.0f);
		}
		// precache_model (ad_MODEL_PROJ_LAVA);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LAVA);
		// self.ad_dpp_name = "TR_BOSSCHTHON";
		QSETI(G->self, fld::ad_dpp_name, 602834, QSTR(69998, "TR_BOSSCHTHON"));
		// self.ad_poisonous = ad_FALSE;
		QSETF(G->self, fld::ad_poisonous, 602836, 0.0f);
		// self.ad_idle_sound = "chthon/idle1.wav";
	}
	QSETI(G->self, fld::ad_idle_sound, 602838, QSTR(70024, "chthon/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("chthon/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69985, "chthon/attack1.wav"));
	// precache_sound ("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound ("chthon/bounce.wav");
	QBUILTIN(qb::precache_sound, QSTR(67666, "chthon/bounce.wav"));
	// self.ad_pain_sound = "chthon/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 602848, QSTR(69989, "chthon/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("chthon/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69990, "chthon/death1.wav"));
	// self.ad_sight_sound = "chthon/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 602854, QSTR(69991, "chthon/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("chthon/lavasplash.wav");
	QBUILTIN(qb::precache_sound, QSTR(69986, "chthon/lavasplash.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 602860, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 602862, 0.0f);
	// self.ad_bbmins = '-80 -80 -24'; // has own entity setup
	QSETV3(G->self, fld::ad_bbmins, 602864, glm::vec3(-80.0f, -80.0f, -24.0f));
	// self.ad_bbmaxs = '80 80 256';
	QSETV3(G->self, fld::ad_bbmaxs, 602866, glm::vec3(80.0f, 80.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	QSETF(G->self, fld::ad_bboxtype, 602868, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 602870, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 602872, G->TRUE_);
	// self.health = self.max_health = ad_MEGADEATH;
	QSETF(G->self, fld::max_health, 602874, G->ad_MEGADEATH);
	QSETF(G->self, fld::health, 602876, G->ad_MEGADEATH);
	// self.ad_pain_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_pain_finished, 602878, G->ad_LARGE_TIMER);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 602880, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 602882, 0.0f);
	// self.ad_deathstring = " was blown apart by Chthon\n";
	QSETI(G->self, fld::ad_deathstring, 602884, QSTR(69999, " was blown apart by Chthon\n"));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	QSETV3(G->self, fld::ad_lastorigin, 602887, E(G->self)->origin);
	// self.frame = 0; self.ad_exactskin = self.skin;
	QSETF(G->self, fld::frame, 602889, 0.0f);
	t1 = QCPP_ADDRESS(G->self, fld::ad_exactskin, 602892);
	QCPP_STOREP(t1, QI(E(G->self)->skin));
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// self.ad_pain_flinch = 400;   // Shambler level
	QSETF(G->self, fld::ad_pain_flinch, 602896, 400.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	QSETF(G->self, fld::ad_pain_timeout, 602898, 2.0f);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	QSETF(G->self, fld::takedamage, 602900, 0.0f);
	// self.ad_sight_nofront = ad_TRUE;  // 360 degree wakeup
	QSETF(G->self, fld::ad_sight_nofront, 602902, G->TRUE_);
	// self.deadflag = ad_DEAD_NO;     // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 602904, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	QSETF(G->self, fld::ad_liquidcheck, 602906, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 602908, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	QSETF(G->self, fld::ad_dmgtimeframe, 602910, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 602912, 0.0f);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '250 50 0';
	t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::pos1, 602918, glm::vec3(250.0f, 50.0f, 0.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = ad_DAMAGE_RLPLAYER;
	t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::pos2, 602924, G->ad_DAMAGE_RLPLAYER);
	}
	// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '300 500 40';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_pos3) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_pos3, 602930, glm::vec3(300.0f, 500.0f, 40.0f));
	}
	// if (ad_CheckZeroVector(self.dest2)) self.dest2 = '0 0 96';
	t0 = qc::ad_CheckZeroVector(E(G->self)->dest2) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::dest2, 602936, glm::vec3(0.0f, 0.0f, 96.0f));
	}
	// self.ad_classtype = ad_CT_MONXXCHTHON;
	QSETF(G->self, fld::ad_classtype, 602938, G->ad_CT_MONXXCHTHON);
	// self.ad_classgroup = ad_CG_BOSS;
	QSETF(G->self, fld::ad_classgroup, 602940, G->ad_CG_BOSS);
	// self.style = 0;
	QSETF(G->self, fld::style, 602942, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[CHTHON]\b Missing trigger name!\n");
		QBUILTIN(qb::dprint, QSTR(70031, "........ Missing trigger name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0) {
	t0 = E(G->self)->ad_nomonstercount > 0.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_delaymonstercount > 0.0f);
	}
	if (t0 || QF(t1))
	{
		// if (world.ad_no_moncountdevmsg <= 0) {
		if (E(G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			// dprint("\b[CHTHON]\b ("); dprint(self.targetname);
			QBUILTIN(qb::dprint, QSTR(70032, "........ ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->targetname));
			// dprint(") - no monster count\n");
			QBUILTIN(qb::dprint, QSTR(68090, ") - no monster count\n"));
		}
		// else total_monsters = total_monsters + 1;
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_monster_devmarker(self);
	}
	qc::ad_monster_devmarker(G->self);
	// self.use = ad_xxchthon_awake;
	QSETI(G->self, fld::use, 602973, G->ad_xxchthon_awake);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_xxchthon_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_xxchthon_FindTarget ();
}
void ad_xxchthon_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_xxchthon_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_xxchthon_WaveCheck ();
}
void ad_xxchthon_WaveTrigger ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_WaveTrigger ();
	QCPP_DONEG();
}
void ad_xxchthon_idleframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_idleframe ();
	QCPP_DONEG();
}
void ad_xxchthon_idle ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_idle ();
	QCPP_DONEG();
}
void ad_xxchthon_missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_missile (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_xxchthon_attackframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_attackframe ();
	QCPP_DONEG();
}
void ad_xxchthon_attack ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_attack ();
	QCPP_DONEG();
}
void ad_xxchthon_shakeattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_shakeattack ();
	QCPP_DONEG();
}
void ad_xxchthon_shakeframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_shakeframe ();
	QCPP_DONEG();
}
void ad_xxchthon_shake ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_shake ();
	QCPP_DONEG();
}
void ad_xxchthon_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_xxchthon_lavasplash ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_lavasplash ();
	QCPP_DONEG();
}
void ad_xxchthon_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_explode ();
	QCPP_DONEG();
}
void ad_xxchthon_explosion ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_explosion ();
	QCPP_DONEG();
}
void ad_xxchthon_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death1 ();
	QCPP_DONEG();
}
void ad_xxchthon_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death2 ();
	QCPP_DONEG();
}
void ad_xxchthon_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death3 ();
	QCPP_DONEG();
}
void ad_xxchthon_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death4 ();
	QCPP_DONEG();
}
void ad_xxchthon_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death5 ();
	QCPP_DONEG();
}
void ad_xxchthon_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death6 ();
	QCPP_DONEG();
}
void ad_xxchthon_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death7 ();
	QCPP_DONEG();
}
void ad_xxchthon_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death8 ();
	QCPP_DONEG();
}
void ad_xxchthon_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_death9 ();
	QCPP_DONEG();
}
void ad_xxchthon_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_die ();
	QCPP_DONEG();
}
void ad_xxchthon_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise1 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise2 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise3 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise4 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise5 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise6 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise7 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise8 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise9 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise10 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise11 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise12 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise13 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise14 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise15 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise16 ();
	QCPP_DONEG();
}
void ad_xxchthon_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_rise17 ();
	QCPP_DONEG();
}
void ad_xxchthon_awake ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxchthon_awake ();
	QCPP_DONEG();
}
void ad_monster_chthon ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_chthon ();
	QCPP_DONEG();
}
} // namespace qct
