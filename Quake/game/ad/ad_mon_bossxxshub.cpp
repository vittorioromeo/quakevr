// ad_mon_bossxxshub.cpp -- the game code of QuakeC's ad/ad_mon_bossxxshub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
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
constexpr int goalentity = 88;
constexpr int health = 48;
constexpr int ad_bosswavetrig = 3576;
constexpr int noise = 101;
constexpr int ad_bosswave = 3573;
constexpr int style = 461;
constexpr int ad_walkframe = 3033;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int count = 527;
constexpr int ad_attack_finished = 3034;
constexpr int ad_pain_finished = 3035;
constexpr int ad_pos3 = 3075;
constexpr int ad_pos3_z = 3077;
constexpr int deadflag = 61;
constexpr int solid = 9;
constexpr int max_health = 79;
constexpr int use = 43;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int flags = 76;
constexpr int movetype = 8;
constexpr int yaw_speed = 86;
constexpr int velocity = 16;
constexpr int ad_liquidcheck = 3396;
constexpr int ad_liquidbase = 3395;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int ad_pain_longanim = 3490;
constexpr int takedamage = 59;
constexpr int ad_movespeed = 3089;
constexpr int ad_noinfighting = 3530;
constexpr int ad_gibhealth = 3231;
constexpr int ad_bosswavetotal = 3574;
constexpr int ad_bosswaveqty = 3575;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int mdl = 496;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1frame = 3791;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bboxtype = 3202;
constexpr int ad_bossflag = 3374;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_idlemoreoften = 3506;
constexpr int ad_gibbed = 3232;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_lastorigin = 3091;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int checkclient = 16;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossxxshub.qc:30
float ad_xxshub_FindTarget ()
{
	QCPP_ENTERF(18766, 3);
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
	// self.enemy = ad_client;
	QSETI(G->self, fld::enemy, 603000, ad_client);
	// self.goalentity = self.enemy;
	QSETI(G->self, fld::goalentity, 603003, E(G->self)->enemy);
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossxxshub.qc:63
void ad_xxshub_WaveSetupHP ()
{
	QCPP_ENTERF(18767, 4);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (E(G->self)->ad_bosswave >= E(G->self)->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		QSETF(G->self, fld::health, 603011, E(G->self)->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		QSETF(G->self, fld::ad_bosswavetrig, 603013, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (E(G->self)->ad_bosswavetotal - E(G->self)->ad_bosswave) + 1.0f;
		t0 = t0 * E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::health, 603022, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = E(G->self)->health - E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::ad_bosswavetrig, 603027, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	QBUILTIN(qb::dprint, QSTR(69810, "...... Wave ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswave));
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	QBUILTIN(qb::dprint, QSTR(66989, " / "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	QBUILTIN(qb::dprint, QSTR(67603, ") HP ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	QBUILTIN(qb::dprint, QSTR(67605, ") Trig ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_bosswavetrig));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62824, ")\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:89
float ad_xxshub_WaveCheck ()
{
	QCPP_ENTERF(18768, 3);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		QSETI(G->self, fld::noise, 603064, QSTR(53418, ""));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			QSETI(G->self, fld::noise, 603070, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			QSETI(G->self, fld::noise, 603077, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			QSETI(G->self, fld::noise, 603084, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			QSETI(G->self, fld::noise, 603091, E(G->self)->noise4);
			break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53418, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise)), G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		QSETF(G->self, fld::ad_bosswave, 603101, E(G->self)->ad_bosswave + 1.0f);
		// ad_xxshub_WaveSetupHP();  // Reset trigger/hp
		qc::ad_xxshub_WaveSetupHP();
		// self.style = ad_SHUB_PHASE3; // Frenzy mode
		QSETF(G->self, fld::style, 603104, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bossxxshub.qc:115
void ad_xxshub_idleframe ()
{
	QCPP_ENTERF(18769, 3);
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
		// else if (self.ad_walkframe == 12) ad_monster_idle_sound();
		break;
	case 12:
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 24) ad_monster_idle_sound();
		break;
	case 24:
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 36) ad_monster_idle_sound();
		break;
	case 36:
		qc::ad_monster_idle_sound();
		break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 603133, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 45) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 45.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 603138, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 603141, G->time + 0.100000001f);
	// self.think = ad_xxshub_idleframe;
	QSETI(G->self, fld::think, 603143, G->ad_xxshub_idleframe);
	// self.frame = $idle1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 603146, E(G->self)->ad_walkframe);
	// if (ad_xxshub_WaveCheck() == ad_TRUE) self.ad_th_missile();
	F(OFS_RETURN) = qc::ad_xxshub_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_missile);
	}
	// if (self.style == ad_SHUB_PHASE2) {
	if (E(G->self)->style == G->VR_ATT_DAGGER_)
	{
		// if (self.enemy.health < 1) self.enemy = world;
		if (E(E(G->self)->enemy)->health < 1.0f)
		{
			QSETI(G->self, fld::enemy, 603160, G->world);
			// else if (ad_intermission_running > 0) self.enemy = world;
		}
		else if (G->ad_intermission_running > 0.0f)
		{
			QSETI(G->self, fld::enemy, 603165, G->world);
			// else if (ad_cinematic_running > 0) self.enemy = world;
		}
		else if (G->ad_cinematic_running > 0.0f)
		{
			QSETI(G->self, fld::enemy, 603170, G->world);
			// else if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
		}
		else if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			QSETI(G->self, fld::enemy, 603178, G->world);
			// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
		}
		else if ((float)((int)E(E(G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			QSETI(G->self, fld::enemy, 603186, G->world);
		}
		// if (!self.enemy) ad_xxshub_FindTarget();
		if (!E(G->self)->enemy)
		{
			qc::ad_xxshub_FindTarget();
		}
		// if (self.enemy) self.ad_th_melee();
		if (E(G->self)->enemy)
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:154
void ad_xxshub_idle ()
{
	QCPP_ENTERF(18770, 3);
	// void() ad_xxshub_idle ={ self.ad_walkframe = 0; ad_xxshub_idleframe(); };
	QSETF(G->self, fld::ad_walkframe, 603196, 0.0f);
	qc::ad_xxshub_idleframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:160
void ad_xxshub_attack1 ()
{
	QCPP_ENTERF(18771, 2);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 603215, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "shub/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(70026, "shub/attack1.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = self.pos1_x + (ad_skill*self.pos1_y);
	t0 = E(G->self)->pos1.x + (G->ad_skill * E(G->self)->pos1.y);
	QSETF(G->self, fld::ad_attack_speed, 603227, t0);
	// ad_Launch_HomingMissile (self.dest1, '0 0 10', ad_CT_PROJ_SHUB1, self.ad_attack_speed);
	qc::ad_Launch_HomingMissile(E(G->self)->dest1, glm::vec3(0.0f, 0.0f, 10.0f), G->ad_CT_PROJ_SHUB1, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:179
void ad_xxshub_shakeattack ()
{
	QCPP_ENTERF(18772, 5);
	glm::vec3 ad_org, ad_dir, ad_ang, ad_avel, v0;
	// self.ad_attack_speed = self.ad_pos3_x;
	QSETF(G->self, fld::ad_attack_speed, 603236, E(G->self)->ad_pos3.x);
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
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SHUB2);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SHUB2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:203
void ad_xxshub_shakeframe ()
{
	QCPP_ENTERF(18773, 1);
	float t0;
	int t1;
	// if (random() < 0.5) ad_xxshub_shakeattack();
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::ad_xxshub_shakeattack();
	}
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "shub/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70027, "shub/attack2.wav"), 1.0f, G->TRUE_);
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		QSETF(G->self, fld::effects, 603280, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 603283, G->time + 0.100000001f);
	// self.think = ad_xxshub_shakeframe;
	QSETI(G->self, fld::think, 603285, G->ad_xxshub_shakeframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 603289, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 14) {
	if (E(G->self)->ad_walkframe > 14.0f)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 603294, 0.0f);
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 603298, E(G->self)->count + 1.0f);
		// if (self.count > 2) {
		if (!(E(G->self)->count > 2.0f)) goto s603322;
		// self.ad_attack_finished = time + 2 + 2*random();
		t0 = G->time + 2.0f;
		t1 = QI(2.0f * qbi::random());
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::ad_attack_finished, 603307, t0);
		// ad_Resist_ChangeType(self, ad_FALSE);
		qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
		// self.style = ad_SHUB_PHASE2;
		QSETF(G->self, fld::style, 603312, G->VR_ATT_DAGGER_);
		// self.think = self.ad_th_stand;
		QSETI(G->self, fld::think, 603315, E(G->self)->ad_th_stand);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.frame = $shake1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 603320, 46.0f + E(G->self)->ad_walkframe);
	// };
s603322:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:238
void ad_xxshub_attack2 ()
{
	QCPP_ENTERF(18774, 3);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.ad_walkframe = self.count = 0;
	QSETF(G->self, fld::count, 603326, 0.0f);
	QSETF(G->self, fld::ad_walkframe, 603328, 0.0f);
	// ad_xxshub_shakeframe();
	qc::ad_xxshub_shakeframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:248
void ad_xxshub_pain (int ad_inflictor, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18775, 3);
	float t0, t1;
	// if (self.style == ad_SHUB_PHASE1) {self.use(); return;}
	if (E(G->self)->style == G->TRUE_)
	{
		QCALLD(E(G->self)->use);
		QCPP_LEAVE(); return;
	}
	// self.ad_pain_finished = time + 2 + random()*2;
	t0 = G->time + 2.0f;
	t1 = qbi::random() * 2.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::ad_pain_finished, 603342, t0);
	// if (ad_xxshub_WaveCheck() == ad_TRUE) {self.ad_th_missile(); return;}
	F(OFS_RETURN) = qc::ad_xxshub_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_missile);
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 200.0f, 50.0f, 150.0f);
		// if (ad_damage > 30) ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 250);
		if (ad_damage > 30.0f)
		{
			qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 200.0f, 50.0f, 250.0f);
		}
		// if (random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:275
void ad_xxshub_explode ()
{
	QCPP_ENTERF(18776, 2);
	float t0;
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// WriteByte (ad_MSG_BROADCAST, 35);
	qc::WriteByte(G->cVR_OffHand, 35.0f);
	// WriteByte (ad_MSG_BROADCAST, 8);
	qc::WriteByte(G->cVR_OffHand, 8.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "shub/explode_death.wav");
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QSTR(70028, "shub/explode_death.wav"));
	// ad_ThrowGib(11, 10 + rint(random()*10)); // large blobs
	t0 = 10.0f + qbi::rint(qbi::random() * 10.0f);
	qc::ad_ThrowGib(11.0f, t0);
	// ad_ThrowGib(4, 5 + rint(random()*3));  // Some flesh bits
	t0 = 5.0f + qbi::rint(qbi::random() * 3.0f);
	qc::ad_ThrowGib(4.0f, t0);
	// ad_ThrowGib(5, 10 + rint(random()*3));
	t0 = 10.0f + qbi::rint(qbi::random() * 3.0f);
	qc::ad_ThrowGib(5.0f, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:299
void ad_xxshub_deathframe ()
{
	QCPP_ENTERF(18777, 4);
	int t0, t1;
	// self.ad_pos3 = ad_vecrand(100,100,ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 100.0f, G->TRUE_));
	QSETV3(G->self, fld::ad_pos3, 603438, QV(OFS_RETURN));
	// self.ad_pos3_z = 128 + random()*128;
	t0 = QI(qbi::random() * 128.0f);
	QSETF(G->self, fld::ad_pos3_z, 603443, 128.0f + QF(t0));
	// ad_SpawnProjectileSmoke(self.origin+self.ad_pos3, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin + E(G->self)->ad_pos3, 200.0f, 50.0f, 150.0f);
	// if (random() < 0.25)
	t0 = QI(qbi::random() < 0.25f);
	if (t0)
	{
		// ad_SpawnExplosion(ad_EXPLODE_MED, self.origin+self.ad_pos3, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->VR_ATT_DAGGER_, E(G->self)->origin + E(G->self)->ad_pos3, G->ad_SOUND_REXP3);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 603464);
	QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
	// if (self.ad_walkframe > 15 && self.count < 3) {
	t0 = QI(E(G->self)->ad_walkframe > 15.0f);
	if (t0)
	{
		t1 = QI(E(G->self)->count < 3.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 603473, 0.0f);
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 603477, E(G->self)->count + 1.0f);
	}
	// if (self.ad_walkframe > 19) ad_xxshub_explode();
	if (E(G->self)->ad_walkframe > 19.0f)
	{
		qc::ad_xxshub_explode();
		// };
		QCPP_LEAVE(); return;
	}
	// self.frame = $shake1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 603486, 46.0f + E(G->self)->ad_walkframe);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 603489, G->time + 0.100000001f);
	// self.think = ad_xxshub_deathframe;
	QSETI(G->self, fld::think, 603491, G->ad_xxshub_deathframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:327
void ad_xxshub_die ()
{
	QCPP_ENTERF(18778, 16);
	// self.style = ad_SHUB_PHASE4;  // Game Over for Shub!
	QSETF(G->self, fld::style, 603494, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.deadflag = ad_DEAD_DEAD;  // the rock finally crashed
	QSETF(G->self, fld::deadflag, 603496, G->VR_ATT_DAGGER_);
	// self.effects = 0;    // Remove effects on death
	QSETF(G->self, fld::effects, 603498, 0.0f);
	// self.solid = ad_SOLID_NOT;   // no longer need to block
	QSETF(G->self, fld::solid, 603500, 0.0f);
	// self.max_health = ad_MON_GIBEXPLOSION;
	QSETF(G->self, fld::max_health, 603502, G->CONTENT_SLIME_);
	// sound (self, ad_CHAN_VOICE, "shub/death1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70029, "shub/death1.wav"), 1.0f, G->TRUE_);
	// self.ad_walkframe = self.count = 0;
	QSETF(G->self, fld::count, 603510, 0.0f);
	QSETF(G->self, fld::ad_walkframe, 603512, 0.0f);
	// ad_xxshub_deathframe();
	qc::ad_xxshub_deathframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:343
void ad_xxshub_wakeup ()
{
	QCPP_ENTERF(18779, 7);
	float t1;
	int t0;
	// self.use = ad_SUB_Null;   // No more triggers
	QSETI(G->self, fld::use, 603516, G->ad_SUB_Null);
	// self.style = ad_SHUB_PHASE2;  // Start fighting
	QSETF(G->self, fld::style, 603518, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self, ad_FALSE); // Default resistance
	qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_sight_sound)), 1.0f, G->TRUE_);
	// self.ad_pain_flinch = 400;   // Shambler level
	QSETF(G->self, fld::ad_pain_flinch, 603529, 400.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	QSETF(G->self, fld::ad_pain_timeout, 603531, 2.0f);
	// self.ad_pain_finished = time + 2 + random()*2;
	t0 = QI(G->time + 2.0f);
	t1 = qbi::random() * 2.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::ad_pain_finished, 603537, QF(t0));
	// self.ad_attack_finished = time + 2;
	QSETF(G->self, fld::ad_attack_finished, 603540, G->time + 2.0f);
	// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 603546, G->ad_activator);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:369
void ad_xxshub_start ()
{
	QCPP_ENTERF(18780, 10);
	int t0;
	// self.use = ad_SUB_Null;   // Suppress trigger events
	QSETI(G->self, fld::use, 603549, G->ad_SUB_Null);
	// self.style = ad_SHUB_PHASE1;  // Waiting for combat trigger
	QSETF(G->self, fld::style, 603551, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 603553, G->FL_MONSTER_);
	// if (self.spawnflags & ad_MON_SHUB_UPSIDE) self.flags = self.flags | ad_FL_FLY;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::flags, 603561, (float)((int)E(G->self)->flags | (int)G->TRUE_));
		// else self.flags = self.flags | ad_FL_ONGROUND;
	}
	else
	{
		QSETF(G->self, fld::flags, 603566, (float)((int)E(G->self)->flags | (int)G->FL_ONGROUND_));
		// self.solid = ad_SOLID_SLIDEBOX;
	}
	QSETF(G->self, fld::solid, 603568, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 603570, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.yaw_speed = 0;    // No turning speed
	QSETF(G->self, fld::yaw_speed, 603579, 0.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity, 603581, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 603583, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	QSETF(G->self, fld::ad_liquidcheck, 603585, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 603587, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	QSETF(G->self, fld::ad_dmgtimeframe, 603589, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 603591, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 603593, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM; // Can receive damage
	QSETF(G->self, fld::takedamage, 603595, G->VR_ATT_DAGGER_);
	// self.ad_pain_flinch = 1;   // Pain is a start trigger
	QSETF(G->self, fld::ad_pain_flinch, 603597, 1.0f);
	// self.ad_movespeed = 1;    // Shub does not move!
	QSETF(G->self, fld::ad_movespeed, 603599, 1.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	QSETF(G->self, fld::ad_noinfighting, 603601, G->TRUE_);
	// self.ad_gibhealth = -1000;   // Special death sequence
	QSETF(G->self, fld::ad_gibhealth, 603603, -1000.0f);
	// self.ad_pain_finished = self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 603605, 0.0f);
	QSETF(G->self, fld::ad_pain_finished, 603607, 0.0f);
	// ad_Resist_CheckRange(self);  // Double check values
	qc::ad_Resist_CheckRange(G->self);
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save(G->self);
	// if (!(self.spawnflags & ad_MON_SHUB_DMGTRIG))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// ad_Resist_ChangeType(self, ad_TRUE);
		qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	}
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 5;
	if (E(G->self)->ad_bosswave < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswavetotal, 603622, 5.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		QSETF(G->self, fld::ad_bosswavetotal, 603626, E(G->self)->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	QSETF(G->self, fld::ad_bosswave, 603628, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (E(G->self)->ad_bosswaveqty < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswaveqty, 603633, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI(E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty);
	QSETF(G->self, fld::max_health, 603638, QF(t0));
	// ad_xxshub_WaveSetupHP();
	qc::ad_xxshub_WaveSetupHP();
	// self.ad_th_stand = ad_xxshub_idle;
	QSETI(G->self, fld::ad_th_stand, 603641, G->ad_xxshub_idle);
	// self.ad_th_walk = ad_xxshub_idle;
	QSETI(G->self, fld::ad_th_walk, 603643, G->ad_xxshub_idle);
	// self.ad_th_run = ad_xxshub_idle;
	QSETI(G->self, fld::ad_th_run, 603645, G->ad_xxshub_idle);
	// self.ad_th_melee = ad_xxshub_attack1;
	QSETI(G->self, fld::ad_th_melee, 603647, G->ad_xxshub_attack1);
	// self.ad_th_missile = ad_xxshub_attack2;
	QSETI(G->self, fld::ad_th_missile, 603649, G->ad_xxshub_attack2);
	// self.ad_th_pain = ad_xxshub_pain;
	QSETI(G->self, fld::ad_th_pain, 603651, G->ad_xxshub_pain);
	// self.ad_th_die = ad_xxshub_die;
	QSETI(G->self, fld::ad_th_die, 603653, G->ad_xxshub_die);
	// self.use = ad_xxshub_wakeup;
	QSETI(G->self, fld::use, 603655, G->ad_xxshub_wakeup);
	// self.ad_th_stand();
	QCALLD(E(G->self)->ad_th_stand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:430
void ad_monster_shub ()
{
	QCPP_ENTERF(18781, 1);
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/oldone.mdl";
	QSETI(G->self, fld::mdl, 603664, QSTR(62013, "progs/oldone.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_PROJ_SHUB1);  // Large Homing Missile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHUB1);
	// precache_model (ad_MODEL_PROJ_SHUB2);  // Large blob of blood
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SHUB2);
	// self.ad_gib1mdl = ad_MODEL_PROJ_SHUB2;
	QSETI(G->self, fld::ad_gib1mdl, 603672, G->ad_MODEL_PROJ_SHUB2);
	// self.ad_gib1frame = 9;
	QSETF(G->self, fld::ad_gib1frame, 603674, 9.0f);
	// self.ad_idle_sound = "shub/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 603676, QSTR(70030, "shub/idle1.wav"));
	// self.ad_idle_sound2 = "shub/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 603678, QSTR(70031, "shub/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound ("shub/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70026, "shub/attack1.wav"));
	// precache_sound ("shub/attack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70027, "shub/attack2.wav"));
	// precache_sound ("shub/bounce.wav");
	QBUILTIN(qb::precache_sound, QSTR(67660, "shub/bounce.wav"));
	// self.ad_pain_sound = "shub/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 603690, QSTR(70032, "shub/pain1.wav"));
	// self.ad_pain_sound2 = "shub/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 603692, QSTR(70033, "shub/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("shub/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70029, "shub/death1.wav"));
	// precache_sound ("shub/explode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70028, "shub/explode_death.wav"));
	// self.ad_sight_sound = "shub/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 603702, QSTR(70034, "shub/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 603706, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 603708, 0.0f);
	// self.ad_bbmins = '-96 -96 -24'; // has own entity setup
	QSETV3(G->self, fld::ad_bbmins, 603710, glm::vec3(-96.0f, -96.0f, -24.0f));
	// self.ad_bbmaxs = '96 96 192';
	QSETV3(G->self, fld::ad_bbmaxs, 603712, glm::vec3(96.0f, 96.0f, 192.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM; // Custom BBox size
	QSETF(G->self, fld::ad_bboxtype, 603714, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 603716, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 603718, G->TRUE_);
	// self.health = self.max_health = ad_MEGADEATH;
	QSETF(G->self, fld::max_health, 603720, G->ad_MEGADEATH);
	QSETF(G->self, fld::health, 603722, G->ad_MEGADEATH);
	// self.ad_pain_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_pain_finished, 603724, G->ad_LARGE_TIMER);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 603726, G->TRUE_);
	// self.ad_idlemoreoften = ad_TRUE;  // More frequent idle sounds
	QSETF(G->self, fld::ad_idlemoreoften, 603728, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 603730, 0.0f);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	QSETF(G->self, fld::ad_poisonous, 603732, 0.0f);
	// self.ad_deathstring = " became one with Shub-Niggurath\n";
	QSETI(G->self, fld::ad_deathstring, 603734, QSTR(56654, " became one with Shub-Niggurath\n"));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	QSETV3(G->self, fld::ad_lastorigin, 603737, E(G->self)->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// self.deadflag = ad_DEAD_NO;     // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 603741, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	QSETF(G->self, fld::ad_liquidcheck, 603743, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 603745, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	QSETF(G->self, fld::ad_dmgtimeframe, 603747, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 603749, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;    // Immune to damage
	QSETF(G->self, fld::takedamage, 603751, 0.0f);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '200 20 0';
	t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::pos1, 603757, glm::vec3(200.0f, 20.0f, 0.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = ad_DAMAGE_HMSHUB;
	t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::pos2, 603763, G->ad_DAMAGE_HMSHAL);
	}
	// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '300 500 40';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_pos3) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_pos3, 603769, glm::vec3(300.0f, 500.0f, 40.0f));
	}
	// if (ad_CheckZeroVector(self.dest1)) self.dest1 = '0 0 128';
	t0 = qc::ad_CheckZeroVector(E(G->self)->dest1) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::dest1, 603775, glm::vec3(0.0f, 0.0f, 128.0f));
	}
	// if (ad_CheckZeroVector(self.dest2)) self.dest2 = '0 0 128';
	t0 = qc::ad_CheckZeroVector(E(G->self)->dest2) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::dest2, 603781, glm::vec3(0.0f, 0.0f, 128.0f));
	}
	// if (self.spawnflags & ad_MON_SHUB_UPSIDE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_bbmins = '-96 -96 -192'; // up side down version
		QSETV3(G->self, fld::ad_bbmins, 603787, glm::vec3(-96.0f, -96.0f, -192.0f));
		// self.ad_bbmaxs = '96 96 24';
		QSETV3(G->self, fld::ad_bbmaxs, 603789, glm::vec3(96.0f, 96.0f, 24.0f));
	}
	// self.ad_classtype = ad_CT_MONXXSHUB;
	QSETF(G->self, fld::ad_classtype, 603791, G->ad_CT_MONXXSHUB);
	// self.ad_classgroup = ad_CG_BOSS;
	QSETF(G->self, fld::ad_classgroup, 603793, G->ad_CG_BOSS);
	// self.style = 0;
	QSETF(G->self, fld::style, 603795, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53418, "")))
	{
		// dprint("\b[SHUB]\b Missing trigger name!\n");
		QBUILTIN(qb::dprint, QSTR(70044, "...... Missing trigger name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// if (!(self.spawnflags & ad_MON_SPAWN_DELAY)) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		// self.nextthink = time + 0.1 + random()*0.4;
		t0 = G->time + 0.100000001f;
		t1 = qbi::random() * 0.400000006f;
		t0 = t0 + t1;
		QSETF(G->self, fld::nextthink, 603814, t0);
		// self.think = ad_xxshub_start;
		QSETI(G->self, fld::think, 603816, G->ad_xxshub_start);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.use = ad_xxshub_start;
	QSETI(G->self, fld::use, 603819, G->ad_xxshub_start);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossxxshub.qc:533
void ad_monster_shubupsd ()
{
	QCPP_ENTERF(18782, 2);
	float t0;
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '600 0 40';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_pos3) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_pos3, 603831, glm::vec3(600.0f, 0.0f, 40.0f));
	}
	// self.angles_x = 180;
	QSETF(G->self, fld::angles_x, 603833, 180.0f);
	// self.angles_y = ad_anglemod(self.angles_y + 180);
	F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->angles.y + 180.0f);
	QSETF(G->self, fld::angles_y, 603838, F(OFS_RETURN));
	// self.spawnflags = self.spawnflags | ad_MON_SHUB_UPSIDE;
	QSETF(G->self, fld::spawnflags, 603842, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// ad_monster_shub();
	qc::ad_monster_shub();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_xxshub_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_xxshub_FindTarget ();
}
void ad_xxshub_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_xxshub_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_xxshub_WaveCheck ();
}
void ad_xxshub_idleframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_idleframe ();
	QCPP_DONEG();
}
void ad_xxshub_idle ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_idle ();
	QCPP_DONEG();
}
void ad_xxshub_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_attack1 ();
	QCPP_DONEG();
}
void ad_xxshub_shakeattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_shakeattack ();
	QCPP_DONEG();
}
void ad_xxshub_shakeframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_shakeframe ();
	QCPP_DONEG();
}
void ad_xxshub_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_attack2 ();
	QCPP_DONEG();
}
void ad_xxshub_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_xxshub_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_explode ();
	QCPP_DONEG();
}
void ad_xxshub_deathframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_deathframe ();
	QCPP_DONEG();
}
void ad_xxshub_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_die ();
	QCPP_DONEG();
}
void ad_xxshub_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_wakeup ();
	QCPP_DONEG();
}
void ad_xxshub_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_xxshub_start ();
	QCPP_DONEG();
}
void ad_monster_shub ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shub ();
	QCPP_DONEG();
}
void ad_monster_shubupsd ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shubupsd ();
	QCPP_DONEG();
}
} // namespace qct
