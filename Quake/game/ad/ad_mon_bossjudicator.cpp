// ad_mon_bossjudicator.cpp -- the game code of QuakeC's ad/ad_mon_bossjudicator.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossjudicator.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_gaunt.h"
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
constexpr int lip = 528;
constexpr int health = 48;
constexpr int ad_bosswavetrig = 3576;
constexpr int noise = 101;
constexpr int ad_bosswave = 3573;
constexpr int style = 461;
constexpr int ad_attack_state = 3032;
constexpr int ad_attack_chance = 3421;
constexpr int ad_jumptouch = 3533;
constexpr int count = 527;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int origin = 10;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int ad_walkframe = 3033;
constexpr int ad_pausetime = 3063;
constexpr int lefty = 471;
constexpr int cnt = 519;
constexpr int ad_attack_switch = 3425;
constexpr int ad_enemydist = 3518;
constexpr int ad_attack_sidestep = 3443;
constexpr int ad_meleehitsound = 3456;
constexpr int ad_meleecontact = 3457;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_track = 3412;
constexpr int ad_proj_attarc = 3869;
constexpr int ad_part_exitpuff = 3740;
constexpr int ad_attack_rage = 3440;
constexpr int ad_attack_count = 3427;
constexpr int ad_attack_timer = 3424;
constexpr int touch = 42;
constexpr int jump_flag = 491;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int oldorigin = 13;
constexpr int ideal_yaw = 85;
constexpr int ad_attack_active = 3418;
constexpr int ad_pain_finished = 3035;
constexpr int ad_customsound = 3501;
constexpr int ad_blendstart = 3466;
constexpr int ad_blenddir = 3467;
constexpr int ad_blendsfx = 3468;
constexpr int ad_weaponstate = 3462;
constexpr int pos1 = 530;
constexpr int aflag = 517;
constexpr int ad_bossminchain = 3578;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int ad_part_exitbusy = 3743;
constexpr int pos2_z = 535;
constexpr int solid = 9;
constexpr int ad_entchain = 3703;
constexpr int ad_movelast = 3315;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int use = 43;
constexpr int yaw_speed = 86;
constexpr int ad_attack_summon = 3420;
constexpr int ad_tetherrange = 3846;
constexpr int ad_bossminbase = 3579;
constexpr int ad_bossminrnd = 3580;
constexpr int targetname = 91;
constexpr int ad_delaymonstercount = 3532;
constexpr int ad_nomonstercount = 3531;
constexpr int deadflag = 61;
constexpr int ad_liquidcheck = 3396;
constexpr int ad_liquidbase = 3395;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int ad_bosswavetotal = 3574;
constexpr int ad_bosswaveqty = 3575;
constexpr int max_health = 79;
constexpr int ad_attack_finished = 3034;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int enemy = 75;
constexpr int message = 99;
constexpr int ad_message2 = 3217;
constexpr int ad_deathtarget = 3524;
constexpr int ad_target2 = 3220;
constexpr int target = 90;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_infightextra = 3529;
constexpr int ad_steptype = 3559;
constexpr int ad_poisonous = 3098;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_move_altwalk = 3405;
constexpr int ad_meleerange = 3454;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_attack_offset = 3428;
constexpr int ad_attack_offset2 = 3431;
constexpr int ad_attack_offset3 = 3434;
constexpr int ad_attack_offset4 = 3437;
constexpr int ad_deathstring = 3500;
constexpr int ad_part_exitsound = 3742;
constexpr int ad_part_exitfade = 3741;
constexpr int ad_proj_trqty = 3872;
constexpr int ad_proj_trdist = 3873;
constexpr int ad_proj_limit = 3865;
constexpr int ad_proj_attqty = 3866;
constexpr int ad_jumpdist = 3537;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_charge = 3387;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_jumpexit = 3391;
constexpr int ad_th_summon = 3394;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_bossflag = 3374;
constexpr int ad_reflectaxe = 3410;
constexpr int ad_exactskin = 3383;
constexpr int ad_weaponglow = 3464;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int checkbottom = 35;
constexpr int traceline = 15;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossjudicator.qc:173
void ad_judge_sword_sound ()
{
	QCPP_ENTERF(19164, 1);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 609869, F(OFS_RETURN));
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.25f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.5f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (E(G->self)->lip < 0.75f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:185
void ad_judge_WaveSetupHP ()
{
	QCPP_ENTERF(19165, 4);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (E(G->self)->ad_bosswave >= E(G->self)->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		QSETF(G->self, fld::health, 609913, E(G->self)->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		QSETF(G->self, fld::ad_bosswavetrig, 609915, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (E(G->self)->ad_bosswavetotal - E(G->self)->ad_bosswave) + 1.0f;
		t0 = t0 * E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::health, 609924, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = E(G->self)->health - E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::ad_bosswavetrig, 609929, t0);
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

// ad/ad_mon_bossjudicator.qc:211
float ad_judge_WaveCheck ()
{
	QCPP_ENTERF(19166, 3);
	// if (self.style == ad_JUDGE_PHASE3) return ad_TRUE;
	if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(G->TRUE_);
	}
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		QSETI(G->self, fld::noise, 609970, QSTR(53425, ""));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			QSETI(G->self, fld::noise, 609976, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			QSETI(G->self, fld::noise, 609983, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			QSETI(G->self, fld::noise, 609990, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			QSETI(G->self, fld::noise, 609997, E(G->self)->noise4);
			break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise)), G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		QSETF(G->self, fld::ad_bosswave, 610007, E(G->self)->ad_bosswave + 1.0f);
		// ad_judge_WaveSetupHP();
		qc::ad_judge_WaveSetupHP();
		// self.style = ad_JUDGE_PHASE3; // Summon mode
		QSETF(G->self, fld::style, 610010, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bossjudicator.qc:239
float ad_judge_CheckTether ()
{
	QCPP_ENTERF(19167, 3);
	float ad_currentdist, t0;
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return ad_FALSE;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		return QRET(0.0f);
	}
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen(E(G->self)->origin - E(E(G->self)->ad_movelast)->origin);
	// if (ad_currentdist < self.ad_tetherrange) return ad_FALSE;
	if (ad_currentdist < E(G->self)->ad_tetherrange)
	{
		return QRET(0.0f);
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(ad_SUB_entEnemyTarget()) )
	t0 = qc::ad_infront(QI(QF(E(G->self)->ad_movelast)));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(qc::ad_SUB_entEnemyTarget())));
	}
	if (t0 && F(OFS_RETURN))
	{
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// else return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossjudicator.qc:260
void ad_JudgeCheckAttack ()
{
	QCPP_ENTERF(19168, 5);
	float t1;
	int t0;
	// if (self.enemy.flags & ad_FL_MONSTER) {
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_enemydist > self.ad_meleerange) self.ad_attack_state = ad_AS_MISSILE;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_meleerange)
		{
			QSETF(G->self, fld::ad_attack_state, 610049, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 610052, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.flags & ad_FL_CLIENT && self.enemy.ad_moditems & ad_IT_ARTBLASTBELT)
	t0 = QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(E(G->self)->enemy)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (QF(t0) && t1)
	{
		// self.ad_attack_chance = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_attack_chance, 610066, F(OFS_RETURN));
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 610069, 0.0f);
		// if (self.ad_enemydist < ad_MONAI_MELEEJUDGE && self.ad_attack_chance < 0.5) {
	}
	t0 = QI(E(G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_);
	if (t0)
	{
		t1 = E(G->self)->ad_attack_chance < 0.5f;
	}
	if (QF(t0) && t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 610078, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = QI(qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) ) {
	t0 = QI(E(G->self)->jump_flag < G->time);
	if (t0)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		if (E(E(G->self)->enemy)->origin.z <= E(G->self)->origin.z)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E(G->self)->ad_jumprange.x;
			t0 = QI(E(G->self)->ad_enemydist > t1);
			if (t0)
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.y;
			}
			if (QF(t0) && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished(qbi::random());
				// self.ad_jumptouch = world;  // Reset last object touched
				QSETI(G->self, fld::ad_jumptouch, 610112, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 610114, 0.0f);
				// self.ad_th_jump ();
				QCALLD(E(G->self)->ad_th_jump);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 610123, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:325
void ad_justice_create_attachment ()
{
	QCPP_ENTERF(19169, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 610132, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 610135, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 610138, G->VR_WZ_REACH_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:335
void ad_justice_finish_attachment ()
{
	QCPP_ENTERF(19170, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 610147, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:344
void ad_justice_remove_attachment ()
{
	QCPP_ENTERF(19171, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 610153, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 610157, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:353
void ad_justice_update_attachment (float ad_att_frame)
{
	QCPP_ENTERF(19172, 2);
	int t0;
	glm::vec3 v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.ad_attachment.origin = self.origin + ad_attack_vector(self.ad_meleeoffset);
	t0 = E(G->self)->ad_attachment;
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(E(G->self)->ad_meleeoffset);
	QSETV3(t0, fld::origin, 610167, v0);
	// setorigin(self.ad_attachment, self.ad_attachment.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(E(G->self)->ad_attachment)->origin);
	// self.ad_attachment.frame = ad_att_frame;
	QSETF(E(G->self)->ad_attachment, fld::frame, 610174, ad_att_frame);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:363
void ad_justice_setup_attachment ()
{
	QCPP_ENTERF(19173, 2);
	// if (!self.ad_attachment) ad_justice_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_justice_create_attachment();
	}
	// self.ad_attachment.state = ad_STATE_ON;
	QSETF(E(G->self)->ad_attachment, fld::state, 610181, G->TRUE_);
	// setmodel(self.ad_attachment, self.ad_weaponglow);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_weaponglow));
	// self.ad_attachment.skin = 0;
	QSETF(E(G->self)->ad_attachment, fld::skin, 610187, 0.0f);
	// ad_justice_update_attachment(0);
	qc::ad_justice_update_attachment(0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:377
void ad_judge_standframe ()
{
	QCPP_ENTERF(19174, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 610201, G->time + 0.100000001f);
	// self.think = ad_judge_standframe;
	QSETI(G->self, fld::think, 610203, G->ad_judge_standframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.frame = $stand1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 610215, 79.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 610219);
	QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
	// if (self.ad_walkframe > 15) {
	if (E(G->self)->ad_walkframe > 15.0f)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 610224, 0.0f);
		// if (self.goalentity && time > (self.ad_pausetime+0.5)) self.lip = 0;
		t0 = QF(E(G->self)->goalentity);
		if (QI(t0))
		{
			t1 = QI(G->time > (E(G->self)->ad_pausetime + 0.5f));
		}
		if (t0 && QF(t1))
		{
			QSETF(G->self, fld::lip, 610233, 0.0f);
			// else self.lip = random();
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::lip, 610237, F(OFS_RETURN));
			// if (self.lip < ad_MON_IDLE_ANIMATION) {
		}
		if (!(E(G->self)->lip < G->VR_CARRY_GRIP_WINDOW_)) goto s610292;
		// if (self.ad_pausetime > 0)
		if (E(G->self)->ad_pausetime > 0.0f)
		{
			// self.ad_pausetime = self.ad_pausetime + 0.5;
			QSETF(G->self, fld::ad_pausetime, 610247, E(G->self)->ad_pausetime + 0.5f);
		}
		// self.lip = self.lefty;
		QSETF(G->self, fld::lip, 610250, E(G->self)->lefty);
		// while (self.lefty == self.lip) {
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			// self.lefty = rint(random()*3); }
			F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
			QSETF(G->self, fld::lefty, 610259, F(OFS_RETURN));
		}
		// if (self.lefty <= 1) {
		if (E(G->self)->lefty <= 1.0f)
		{
			// self.state = ad_JUDGE_TAUNT;
			QSETF(G->self, fld::state, 610265, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_judge_checksword(ad_JUDGE_SWSHOULDER,ad_JUDGE_SFXSWOOSH);
			qc::ad_judge_checksword(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.lefty <= 2) {
			goto s610292;
		}
		if (E(G->self)->lefty <= 2.0f)
		{
			// self.state = ad_JUDGE_IDLEC;
			QSETF(G->self, fld::state, 610274, G->AID_LAVA_NAILS_);
			// ad_judge_checksword(ad_JUDGE_SWSHOULDER,ad_JUDGE_SFXSWOOSH);
			qc::ad_judge_checksword(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else {
			goto s610292;
		}
		// if (self.ad_attack_switch == ad_FALSE) {
		if (!(E(G->self)->ad_attack_switch == G->cVR_OffHand)) goto s610292;
		// self.state = ad_JUDGE_IDLED;
		QSETF(G->self, fld::state, 610283, G->AID_PLASMA_);
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 610285, 0.0f);
		// ad_judge_checksword(ad_JUDGE_SWFLOOR,ad_JUDGE_SFXSWOOSH);
		qc::ad_judge_checksword(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand();
	// };
s610292:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:438
void ad_judge_tauntframe ()
{
	QCPP_ENTERF(19175, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610302);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_tauntframe;
	QSETI(G->self, fld::think, 610304, G->ad_judge_tauntframe);
	// if (self.ad_pausetime > 0) self.ad_pausetime = self.ad_pausetime + 0.1;
	if (E(G->self)->ad_pausetime > 0.0f)
	{
		t1 = QCPP_ADDRESS(G->self, fld::ad_pausetime, 610311);
		QCPP_STOREP(t1, QI(E(G->self)->ad_pausetime + 0.100000001f));
	}
	// if (self.ad_walkframe == 3 || self.ad_walkframe == 12) ad_judge_sword_sound();
	t0 = E(G->self)->ad_walkframe == 3.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 12.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_judge_sword_sound();
	}
	// if (self.ad_walkframe <= 7) self.frame = $taunt1 + self.ad_walkframe;
	if (E(G->self)->ad_walkframe <= 7.0f)
	{
		QSETF(G->self, fld::frame, 610326, 24.0f + E(G->self)->ad_walkframe);
		// else if (self.ad_walkframe == 8) self.frame = $taunt8;
	}
	else if (E(G->self)->ad_walkframe == 8.0f)
	{
		QSETF(G->self, fld::frame, 610332, 31.0f);
		// else self.frame = $taunt1 + (16-self.ad_walkframe);
	}
	else
	{
		QSETF(G->self, fld::frame, 610338, 24.0f + (16.0f - E(G->self)->ad_walkframe));
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 610342, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 16 ) self.ad_th_stand();
	if (E(G->self)->ad_walkframe > 16.0f)
	{
		QCALLD(E(G->self)->ad_th_stand);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:468
void ad_judge_idleCframe ()
{
	QCPP_ENTERF(19176, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610361);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_idleCframe;
	QSETI(G->self, fld::think, 610363, G->ad_judge_idleCframe);
	// if (self.ad_pausetime > 0) self.ad_pausetime = self.ad_pausetime + 0.1;
	if (E(G->self)->ad_pausetime > 0.0f)
	{
		t1 = QCPP_ADDRESS(G->self, fld::ad_pausetime, 610370);
		QCPP_STOREP(t1, QI(E(G->self)->ad_pausetime + 0.100000001f));
	}
	// if (self.ad_walkframe == 1 || self.ad_walkframe == 22) ad_judge_sword_sound();
	t0 = E(G->self)->ad_walkframe == 1.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 22.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_judge_sword_sound();
	}
	// if (self.ad_walkframe <= 12) self.frame = $idleC1 + self.ad_walkframe;
	if (E(G->self)->ad_walkframe <= 12.0f)
	{
		QSETF(G->self, fld::frame, 610385, 163.0f + E(G->self)->ad_walkframe);
		// else self.frame = $idleC1 + (24-self.ad_walkframe);
	}
	else
	{
		QSETF(G->self, fld::frame, 610391, 163.0f + (24.0f - E(G->self)->ad_walkframe));
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 610395, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 24 ) self.ad_th_stand();
	if (E(G->self)->ad_walkframe > 24.0f)
	{
		QCALLD(E(G->self)->ad_th_stand);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:496
void ad_judge_idleDframe ()
{
	QCPP_ENTERF(19177, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 610414, G->time + 0.100000001f);
	// self.think = ad_judge_idleDframe;
	QSETI(G->self, fld::think, 610416, G->ad_judge_idleDframe);
	// if (self.ad_pausetime > 0) self.ad_pausetime = self.ad_pausetime + 0.1;
	if (E(G->self)->ad_pausetime > 0.0f)
	{
		QSETF(G->self, fld::ad_pausetime, 610423, E(G->self)->ad_pausetime + 0.100000001f);
	}
	// self.frame = $idleD1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 610427, 181.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 610431, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 13 ) {
	if (E(G->self)->ad_walkframe > 13.0f)
	{
		// if (random() < self.ad_attack_chance) {
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// self.state = ad_JUDGE_STAND;
			QSETF(G->self, fld::state, 610440, G->TRUE_);
			// ad_judge_checksword(ad_JUDGE_SWSHOULDER,ad_JUDGE_SFXSWOOSH);
			qc::ad_judge_checksword(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else self.ad_walkframe = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_walkframe, 610446, 0.0f);
			// self.ad_attack_chance = self.ad_attack_chance + 0.2;
		}
		QSETF(G->self, fld::ad_attack_chance, 610450, E(G->self)->ad_attack_chance + 0.200000003f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:528
void ad_judge_walkframe ()
{
	QCPP_ENTERF(19178, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610464);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_walkframe;
	QSETI(G->self, fld::think, 610466, G->ad_judge_walkframe);
	// self.ad_attack_switch = ad_TRUE;
	QSETF(G->self, fld::ad_attack_switch, 610468, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 7) ad_monster_footstep(ad_FALSE);
	t0 = E(G->self)->ad_walkframe == 0.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 7.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 3) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 3.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.ad_move_altwalk > 0) self.frame = $walkB1 + self.ad_walkframe;
	if (E(G->self)->ad_move_altwalk > 0.0f)
	{
		QSETF(G->self, fld::frame, 610492, 145.0f + E(G->self)->ad_walkframe);
		// else self.frame = $walk1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 610497, 11.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 610501, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 11.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 610506, 0.0f);
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_walk(ad_JUDGESPD_WALK);
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		qc::ad_ai_walk(G->ad_JUDGESPD_WALK);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_walk(ad_JUSTICESPD_WALK);
	qc::ad_ai_walk(G->ad_JUSTICESPD_WALK);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:559
void ad_judge_runframe ()
{
	QCPP_ENTERF(19179, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610535);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_runframe;
	QSETI(G->self, fld::think, 610537, G->ad_judge_runframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 4) ad_monster_footstep(ad_FALSE);
	t0 = E(G->self)->ad_walkframe == 0.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 4.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 2) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 2.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.frame = $run1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 610558, 56.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 610562, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 5) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 5.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 610567, 0.0f);
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		// if (self.health < (self.max_health*0.5)) ad_ai_run(28);
		if (E(G->self)->health < (E(G->self)->max_health * 0.5f))
		{
			qc::ad_ai_run(28.0f);
			// else ad_ai_run(24);
			goto s610591;
		}
		qc::ad_ai_run(24.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_judge_CheckTether()) ad_ai_run(0);
	t0 = qc::ad_judge_CheckTether() != 0.0f;
	if (QI(t0))
	{
		qc::ad_ai_run(0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(24);
	qc::ad_ai_run(24.0f);
	// };
s610591:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:601
void ad_judge_fistframe ()
{
	QCPP_ENTERF(19180, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F(OFS_RETURN) = qc::ad_judge_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_summon);
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610611);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_fistframe;
	QSETI(G->self, fld::think, 610613, G->ad_judge_fistframe);
	// if (self.ad_walkframe >= 0  && self.ad_walkframe <= 7) ad_ai_face();
	t0 = E(G->self)->ad_walkframe >= 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe <= 7.0f);
	}
	if (t0 && QF(t1))
	{
		qc::ad_ai_face();
	}
	// self.frame = $fist1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 610625, 67.0f + E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "judge/smash_roar.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70242, "judge/smash_roar.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 6 && self.enemy) {
	}
	else if ((E(G->self)->ad_walkframe == 6.0f) && QF(E(G->self)->enemy))
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
		QSETF(G->self, fld::ad_enemydist, 610645, F(OFS_RETURN));
		// if (self.ad_enemydist > ad_MONAI_MELEEJUDGE)
		if (E(G->self)->ad_enemydist > G->MAX_CHARMER_DISTANCE_)
		{
			// self.ad_attack_sidestep = ad_TRUE;
			QSETF(G->self, fld::ad_attack_sidestep, 610650, G->TRUE_);
		}
		// else if (self.ad_walkframe == 7) {
	}
	else if (E(G->self)->ad_walkframe == 7.0f)
	{
		// ad_ai_chargenoturn(4);
		qc::ad_ai_chargenoturn(4.0f);
		// self.ad_meleehitsound = "judge/smash_ground.wav";
		QSETI(G->self, fld::ad_meleehitsound, 610658, QSTR(70243, "judge/smash_ground.wav"));
		// ad_ai_shockwave(ad_MONAI_JUDGEIMPACT, ad_MONAI_JUDGESMASHDMG, ad_MONAI_JUDGERADIUS, ad_MONAI_JUDGEFORWARD, ad_MONAI_JUDGEUP);
		qc::ad_ai_shockwave(G->ad_MONAI_JUDGEIMPACT, G->IID_LAVA_NAILGUN_, G->FL_ONGROUND_, G->VR_THROW_MISSILE_SPEED_, G->VR_SHOVE_FRICTION_);
	}
	// if (self.ad_attack_sidestep) {
	if (E(G->self)->ad_attack_sidestep != 0.0f)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 610669, 0.0f);
		// if (random() < 0.7) self.ad_th_jump();
		t0 = qbi::random() < 0.699999988f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_jump);
			// else self.ad_th_missile();
			goto s610689;
		}
		QCALLD(E(G->self)->ad_th_missile);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 610682, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_th_run();
	if (E(G->self)->ad_walkframe > 11.0f)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
s610689:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:660
void ad_judge_chargeframe ()
{
	QCPP_ENTERF(19181, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610703);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_chargeframe;
	QSETI(G->self, fld::think, 610705, G->ad_judge_chargeframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_walkframe == 2 || self.ad_walkframe == 8) ad_judge_sword_sound();
	t0 = E(G->self)->ad_walkframe == 2.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 8.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_judge_sword_sound();
		// else if (self.ad_walkframe == 0 || self.ad_walkframe == 3 ||
	}
	else
	{
		t0 = E(G->self)->ad_walkframe == 0.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 3.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			// self.ad_walkframe == 6 || self.ad_walkframe == 9) ad_monster_footstep(ad_FALSE);
			t1 = QI(E(G->self)->ad_walkframe == 6.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 9.0f);
		}
		if (t0 || QF(t1))
		{
			qc::ad_monster_footstep(G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 1 || self.ad_walkframe == 2) ad_ai_melee();
	}
	t0 = E(G->self)->ad_walkframe == 1.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 2.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_ai_melee();
		// else if (self.ad_walkframe >= 5 && self.frame <= 9) ad_ai_melee();
	}
	else
	{
		t0 = E(G->self)->ad_walkframe >= 5.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->frame <= 9.0f);
		}
		if (t0 && QF(t1))
		{
			qc::ad_ai_melee();
		}
		// self.frame = $charge1 + self.ad_walkframe;
	}
	QSETF(G->self, fld::frame, 610756, 234.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 610760, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_th_run();
	if (E(G->self)->ad_walkframe > 11.0f)
	{
		QCALLD(E(G->self)->ad_th_run);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.health < (self.max_health*0.5)) ad_ai_faceforward(28);
	if (E(G->self)->health < (E(G->self)->max_health * 0.5f))
	{
		qc::ad_ai_faceforward(28.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_faceforward(20);
	qc::ad_ai_faceforward(20.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:698
void ad_judge_swingframe ()
{
	QCPP_ENTERF(19182, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610797);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_swingframe;
	QSETI(G->self, fld::think, 610799, G->ad_judge_swingframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// if (self.ad_walkframe >= 1 && self.ad_walkframe <= 4) {
	t0 = E(G->self)->ad_walkframe >= 1.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe <= 4.0f);
	}
	if (t0 && QF(t1))
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_forward(ad_JUDGESPD_SWING/4);
		if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			qc::ad_ai_forward(7.8499999f);
			// else ad_ai_forward(ad_JUSTICESPD_SWING/4);
		}
		else
		{
			qc::ad_ai_forward(6.125f);
			// if (self.ad_walkframe == 2 || self.ad_walkframe == 7) ad_judge_sword_sound();
		}
	}
	t0 = E(G->self)->ad_walkframe == 2.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 7.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_judge_sword_sound();
		// else if (self.ad_walkframe == 3 || self.ad_walkframe == 8) {
	}
	else
	{
		t0 = E(G->self)->ad_walkframe == 3.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 8.0f);
		}
		if (t0 || QF(t1))
		{
			// if (self.ad_classtype == ad_CT_MONJUDGE)
			if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
			{
				// self.ad_meleehitsound = "judge/smash_hit.wav";
				QSETI(G->self, fld::ad_meleehitsound, 610840, QSTR(70246, "judge/smash_hit.wav"));
				// else self.ad_meleehitsound = "justice/smash_hit.wav";
			}
			else
			{
				QSETI(G->self, fld::ad_meleehitsound, 610843, QSTR(70247, "justice/smash_hit.wav"));
				// self.ad_meleecontact = ad_TRUE;
			}
			QSETF(G->self, fld::ad_meleecontact, 610845, G->TRUE_);
			// ad_ai_meleesmash(ad_MONAI_JUDGESWINGDMG);
			qc::ad_ai_meleesmash(G->VR_GRAB_AMMO_POUCH_);
		}
		// self.frame = $swing1 + self.ad_walkframe;
	}
	QSETF(G->self, fld::frame, 610851, 132.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 610855, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_th_run();
	if (E(G->self)->ad_walkframe > 11.0f)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:743
void ad_judge_smashframe ()
{
	QCPP_ENTERF(19183, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610881);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_smashframe;
	QSETI(G->self, fld::think, 610883, G->ad_judge_smashframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// if (self.ad_walkframe >= 1 && self.ad_walkframe <= 5) {
	t0 = E(G->self)->ad_walkframe >= 1.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe <= 5.0f);
	}
	if (t0 && QF(t1))
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_forward(ad_JUDGESPD_SMASH/5);
		if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			qc::ad_ai_forward(5.85999966f);
			// else ad_ai_forward(ad_JUSTICESPD_SMASH/5);
		}
		else
		{
			qc::ad_ai_forward(4.57999992f);
			// if (self.ad_walkframe == 3) ad_judge_sword_sound();
		}
	}
	if (E(G->self)->ad_walkframe == 3.0f)
	{
		qc::ad_judge_sword_sound();
		// else if (self.ad_walkframe == 5) {
	}
	else if (E(G->self)->ad_walkframe == 5.0f)
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE)
		if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			// self.ad_meleehitsound = "judge/smash_hitheavy.wav";
			QSETI(G->self, fld::ad_meleehitsound, 610916, QSTR(70250, "judge/smash_hitheavy.wav"));
			// else self.ad_meleehitsound = "justice/smash_hitheavy.wav";
		}
		else
		{
			QSETI(G->self, fld::ad_meleehitsound, 610919, QSTR(70251, "justice/smash_hitheavy.wav"));
			// self.ad_meleecontact = ad_TRUE;
		}
		QSETF(G->self, fld::ad_meleecontact, 610921, G->TRUE_);
		// ad_ai_meleesmash(ad_MONAI_JUDGESMASHDMG);
		qc::ad_ai_meleesmash(G->IID_LAVA_NAILGUN_);
	}
	// self.frame = $smash1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 610927, 1.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 610931, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_th_run();
	if (E(G->self)->ad_walkframe > 9.0f)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:790
void ad_judge_firemagicA (float)
{
	QCPP_ENTERF(19184, 2);
	int t0, t1;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 610948, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "justice/magic_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(70252, "justice/magic_fire.wav"), 1.0f, G->TRUE_);
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_meleeoffset);
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize(E(E(G->self)->enemy)->origin - ad_org);
	// self.ad_attack_speed = ad_SPEED_JUSTICEMISSILE + (ad_skill * ad_SPEED_JUSTICESKILL) + random()*10;
	t0 = QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	t1 = QI(qbi::random() * 10.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(G->self, fld::ad_attack_speed, 610973, QF(t0));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_JUSTICER, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_JUSTICER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:815
void ad_judge_magicAframe ()
{
	QCPP_ENTERF(19185, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 610995);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_magicAframe;
	QSETI(G->self, fld::think, 610997, G->ad_judge_magicAframe);
	// ad_ai_face();
	qc::ad_ai_face();
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "justice/magic_attack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70253, "justice/magic_attack.wav"), 1.0f, G->TRUE_);
		// self.frame = $magicA1;
		QSETF(G->self, fld::frame, 611009, 226.0f);
		// ad_justice_setup_attachment();
		qc::ad_justice_setup_attachment();
		// self.ad_attack_track = self.enemy.origin;
		v0 = E(E(G->self)->enemy)->origin;
		QSETV3(G->self, fld::ad_attack_track, 611014, v0);
		// else if (self.ad_walkframe >= 1 && self.ad_walkframe <= 3) {
	}
	else
	{
		t0 = E(G->self)->ad_walkframe >= 1.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe <= 3.0f);
		}
		if (t0 && QF(t1))
		{
			// self.frame = $magicA2;
			QSETF(G->self, fld::frame, 611024, 227.0f);
			// ad_justice_update_attachment(self.ad_walkframe);
			qc::ad_justice_update_attachment(E(G->self)->ad_walkframe);
			// ad_particle_implode(self.ad_attachment.origin, 20+random()*20, 100, 100, ad_PARTICLE_BURST_YELLOW);
			t0 = QF(E(G->self)->ad_attachment);
			t1 = QI(qbi::random() * 20.0f);
			qc::ad_particle_implode(E(QI(t0))->origin, 20.0f + QF(t1), 100.0f, 100.0f, G->TRUE_);
			// ad_ai_trackenemy();
			qc::ad_ai_trackenemy();
			// else if (self.ad_walkframe >= 4 && self.ad_walkframe <= 7) {
		}
		else
		{
			t0 = E(G->self)->ad_walkframe >= 4.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe <= 7.0f);
			}
			if (t0 && QF(t1))
			{
				// self.frame = $magicA3 + (self.ad_walkframe-4);
				QSETF(G->self, fld::frame, 611050, 228.0f + (E(G->self)->ad_walkframe + -4.0f));
				// ad_justice_update_attachment(self.ad_walkframe);
				qc::ad_justice_update_attachment(E(G->self)->ad_walkframe);
				// ad_judge_firemagicA(self.ad_walkframe-4);
				qc::ad_judge_firemagicA(E(G->self)->ad_walkframe + -4.0f);
				// else if (self.ad_walkframe == 8) {
			}
			else if (E(G->self)->ad_walkframe == 8.0f)
			{
				// self.frame = $magicA7;
				QSETF(G->self, fld::frame, 611061, 232.0f);
				// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.ad_attachment.origin, ad_SOUND_RESIST_ROCKET);
				qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(E(G->self)->ad_attachment)->origin, G->ad_SOUND_RESIST_ROCKET);
				// ad_justice_finish_attachment();
				qc::ad_justice_finish_attachment();
				// else self.ad_th_run();
			}
			else
			{
				QCALLD(E(G->self)->ad_th_run);
				// self.ad_walkframe = self.ad_walkframe + 1;
			}
		}
	}
	QSETF(G->self, fld::ad_walkframe, 611074, E(G->self)->ad_walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:862
void ad_judge_fireflamewall (float ad_fire_explode)
{
	QCPP_ENTERF(19186, 2);
	float ad_expl_type, ad_targetang, ad_fire_life;
	int t1;
	glm::vec3 ad_org, ad_eorg, ad_torg, ad_dir, ad_ang, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_eorg = ad_org + ad_attack_vector('16 0 16');
	ad_eorg = ad_org + qc::ad_attack_vector(glm::vec3(16.0f, 0.0f, 16.0f));
	// if (ad_fire_explode == ad_TRUE) {
	if (ad_fire_explode == G->TRUE_)
	{
		// self.ad_proj_attarc = 1 + ad_skill;
		QSETF(G->self, fld::ad_proj_attarc, 611093, 1.0f + G->ad_skill);
		// if (self.ad_proj_attarc > 3) self.ad_proj_attarc = 3;
		if (E(G->self)->ad_proj_attarc > 3.0f)
		{
			QSETF(G->self, fld::ad_proj_attarc, 611098, 3.0f);
		}
		// self.ad_proj_attarc = -self.ad_proj_attarc;
		QSETF(G->self, fld::ad_proj_attarc, 611102, 0.0f - E(G->self)->ad_proj_attarc);
		// if (random() < 0.5) ad_expl_type = ad_EXPLODE_MED;
		t1 = QI(qbi::random() < 0.5f);
		if (t1)
		{
			ad_expl_type = G->VR_ATT_DAGGER_;
			// else ad_expl_type = ad_EXPLODE_BIG;
		}
		else
		{
			ad_expl_type = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// ad_SpawnExplosion(ad_expl_type, ad_eorg, "justice/flame_explode.wav");
		}
		qc::ad_SpawnExplosion(ad_expl_type, ad_eorg, QSTR(70254, "justice/flame_explode.wav"));
		// else {
		// sound (self, ad_CHAN_WEAPON, "justice/flame_fire.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(70255, "justice/flame_fire.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_SpawnProjectileSmoke(ad_eorg, 200, 50, 250);
		t1 = QI(qbi::random() > 0.5f);
		if (t1)
		{
			qc::ad_SpawnProjectileSmoke(ad_eorg, 200.0f, 50.0f, 250.0f);
		}
		// makevectors (self.angles);
	}
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_torg = self.enemy.origin + (v_right * (self.ad_proj_attarc*24));
	v0 = E(E(G->self)->enemy)->origin;
	ad_torg = v0 + (G->v_right * (E(G->self)->ad_proj_attarc * 24.0f));
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_FLAME);
	ad_targetang = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = (v_forward + (v_up * (random()*0.2)) ) * ad_SPEED_FLAME;
	t1 = QI(qbi::random() * 0.200000003f);
	ad_dir = (G->v_forward + (G->v_up * QF(t1))) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_fire_life = (ad_LIFE_FLAME/2) + random() + random();
	t1 = QI(2.5f + qbi::random());
	ad_fire_life = QF(t1) + qbi::random();
	// if (random() < 0.5) self.ad_part_exitpuff = ad_FALSE;
	t1 = QI(qbi::random() < 0.5f);
	if (t1)
	{
		QSETF(G->self, fld::ad_part_exitpuff, 611161, 0.0f);
		// else self.ad_part_exitpuff = ad_TRUE;
	}
	else
	{
		QSETF(G->self, fld::ad_part_exitpuff, 611164, G->TRUE_);
		// ad_Launch_Flame (self, ad_org, ad_dir, ad_FLAME_RED, -1, ad_fire_life, ad_SPEED_FLAME);
	}
	qc::ad_Launch_Flame(G->self, ad_org, ad_dir, G->cVR_OffHand, -1.0f, ad_fire_life, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_proj_attarc = self.ad_proj_attarc + 1;
	QSETF(G->self, fld::ad_proj_attarc, 611176, E(G->self)->ad_proj_attarc + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:922
void ad_judge_flamewall ()
{
	QCPP_ENTERF(19187, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 611192, G->time + 0.100000001f);
	// self.think = ad_judge_flamewall;
	QSETI(G->self, fld::think, 611194, G->ad_judge_flamewall);
	// self.frame = $flame1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 611198);
	QCPP_STOREP(t1, QI(43.0f + E(G->self)->ad_walkframe));
	// if (self.ad_walkframe >= 0 && self.ad_walkframe <=6) ad_ai_face();
	t0 = E(G->self)->ad_walkframe >= 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe <= 6.0f);
	}
	if (t0 && QF(t1))
	{
		qc::ad_ai_face();
	}
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// self.ad_attack_rage = 1;
		QSETF(G->self, fld::ad_attack_rage, 611211, 1.0f);
		// sound (self, ad_CHAN_WEAPON, "justice/flame_attack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70256, "justice/flame_attack.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 6) {
	}
	else if (E(G->self)->ad_walkframe == 6.0f)
	{
		// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
		F(OFS_RETURN) = qc::ad_SpriteCount_Flame(E(G->self)->ad_proj_attqty);
		QSETF(G->self, fld::ad_attack_count, 611225, F(OFS_RETURN));
		// ad_judge_fireflamewall(ad_TRUE);
		qc::ad_judge_fireflamewall(G->TRUE_);
		// else if (self.ad_walkframe >= 12) {
	}
	else if (E(G->self)->ad_walkframe >= 12.0f)
	{
		// ad_ai_face();
		qc::ad_ai_face();
		// self.ad_attack_timer = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::ad_attack_timer, 611237, t0);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 611239, G->TRUE_);
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 611242, E(G->self)->ad_th_run);
		// else if (self.ad_walkframe >= 7 && self.ad_walkframe <= 10) {
	}
	else
	{
		t0 = E(G->self)->ad_walkframe >= 7.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe <= 10.0f);
		}
		if (t0 && QF(t1))
		{
			// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
			t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f)) != 0.0f;
			if (QI(t0))
			{
				// self.ad_walkframe = 11;
				QSETF(G->self, fld::ad_walkframe, 611258, 11.0f);
				// self.frame = $flame1 + self.ad_walkframe;
				QSETF(G->self, fld::frame, 611262, 43.0f + E(G->self)->ad_walkframe);
				// else {
				// self.ad_attack_count = self.ad_attack_count - 1;
			}
			else
			{
				QSETF(G->self, fld::ad_attack_count, 611267, E(G->self)->ad_attack_count - 1.0f);
				// if (self.ad_attack_count > 0) {
				if (E(G->self)->ad_attack_count > 0.0f)
				{
					// if (self.ad_walkframe == 10) self.ad_walkframe = 6;
					if (E(G->self)->ad_walkframe == 10.0f)
					{
						QSETF(G->self, fld::ad_walkframe, 611275, 6.0f);
					}
					// ad_judge_fireflamewall(ad_FALSE);
					qc::ad_judge_fireflamewall(G->cVR_OffHand);
					// self.nextthink = time + 0.05;
					QSETF(G->self, fld::nextthink, 611280, G->time + 0.0500000007f);
					// else {
					// self.ad_walkframe = 11;
				}
				else
				{
					QSETF(G->self, fld::ad_walkframe, 611283, 11.0f);
					// self.frame = $flame1 + self.ad_walkframe;
					QSETF(G->self, fld::frame, 611287, 43.0f + E(G->self)->ad_walkframe);
					// self.ad_attack_rage = self.ad_attack_rage + 1;
					QSETF(G->self, fld::ad_attack_rage, 611291, E(G->self)->ad_attack_rage + 1.0f);
					// if (self.ad_attack_rage <= 3-ad_skill) {
					if (E(G->self)->ad_attack_rage <= (3.0f - G->ad_skill))
					{
						// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
						F(OFS_RETURN) = qc::ad_SpriteCount_Flame(E(G->self)->ad_proj_attqty);
						QSETF(G->self, fld::ad_attack_count, 611299, F(OFS_RETURN));
						// if (ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) {
						t0 = qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_attack_count) != 0.0f;
						if (QI(t0))
						{
							// self.ad_walkframe = 1;
							QSETF(G->self, fld::ad_walkframe, 611306, 1.0f);
						}
						// self.ad_walkframe = self.ad_walkframe + 1;
					}
				}
			}
		}
	}
	QSETF(G->self, fld::ad_walkframe, 611310, E(G->self)->ad_walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1002
void ad_judge_firemagicB (float ad_offset)
{
	QCPP_ENTERF(19188, 2);
	float ad_projcol, ad_fire_col;
	int t0;
	glm::vec3 ad_org, ad_dir, ad_fire_pat, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 611322, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "judge/magic_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(70257, "judge/magic_fire.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_JUDGEMISSILE + (ad_skill * ad_SPEED_JUDGESKILL);
	QSETF(G->self, fld::ad_attack_speed, 611332, G->ad_CG_OGRE + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_meleeoffset);
	// ad_fire_pat = '0 0 0';
	ad_fire_pat = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_fire_pat_y = -2 + ad_offset;
	ad_fire_pat.y = -2.0f + ad_offset;
	// ad_org = ad_org + ad_attack_vector(ad_fire_pat*16);
	ad_org = ad_org + qc::ad_attack_vector(ad_fire_pat * 16.0f);
	// ad_dir = v_forward + (v_right * (ad_fire_pat_y*0.2));
	ad_dir = G->v_forward + (G->v_right * (ad_fire_pat.y * 0.200000003f));
	// ad_projcol = ad_CT_PROJ_JUDGER;
	ad_projcol = G->ad_CT_PROJ_JUDGER;
	// ad_fire_col = ad_FLAME_RED;
	ad_fire_col = G->cVR_OffHand;
	// if (ad_offset <= ad_skill)
	if (ad_offset <= G->ad_skill)
	{
		// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_projcol, self.ad_attack_speed);
		qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), ad_projcol, E(G->self)->ad_attack_speed);
	}
	// if (ad_offset == 0) {
	if (ad_offset == 0.0f)
	{
		// if (random() < 0.1 && ad_HazardProjectile_CheckLimit(self, 1)) {
		t0 = QI(qbi::random() < 0.100000001f);
		if (t0)
		{
			F(OFS_RETURN) = qc::ad_HazardProjectile_CheckLimit(G->self, 1.0f);
		}
		if (QF(t0) && F(OFS_RETURN))
		{
			// ad_dir = v_forward * (100 + (100 * random()));
			t0 = QI(100.0f * qbi::random());
			ad_dir = G->v_forward * (100.0f + QF(t0));
			// ad_Launch_Flame (self, ad_org, ad_dir, ad_fire_col, ad_FLAME_TINY, -1, ad_SPEED_FLAME);
			qc::ad_Launch_Flame(G->self, ad_org, ad_dir, ad_fire_col, G->TRUE_, -1.0f, G->VR_TRAILER_CLEAN_RADIUS_);
			// else ad_SpawnVelocitySmoke(ad_org, ad_dir+v_up, 200, 50);
			goto s611395;
		}
		qc::ad_SpawnVelocitySmoke(ad_org, ad_dir + G->v_up, 200.0f, 50.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_SpawnVelocitySmoke(ad_org, ad_dir+v_up, 200, 50);
	qc::ad_SpawnVelocitySmoke(ad_org, ad_dir + G->v_up, 200.0f, 50.0f);
	// };
s611395:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1055
void ad_judge_magicBframe ()
{
	QCPP_ENTERF(19189, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F(OFS_RETURN) = qc::ad_judge_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_summon);
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 611415, G->time + 0.100000001f);
	// self.think = ad_judge_magicBframe;
	QSETI(G->self, fld::think, 611417, G->ad_judge_magicBframe);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.frame = $magicB1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 611422);
	QCPP_STOREP(t1, QI(200.0f + E(G->self)->ad_walkframe));
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "judge/magic_attack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70258, "judge/magic_attack.wav"), 1.0f, G->TRUE_);
		// self.ad_attack_track = self.enemy.origin;
		v0 = E(E(G->self)->enemy)->origin;
		QSETV3(G->self, fld::ad_attack_track, 611435, v0);
		// else if (self.ad_walkframe >= 1 && self.ad_walkframe <= 4) {
	}
	else
	{
		t0 = E(G->self)->ad_walkframe >= 1.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe <= 4.0f);
		}
		if (t0 && QF(t1))
		{
			// ad_ai_trackenemy();
			qc::ad_ai_trackenemy();
			// else if (self.ad_walkframe >= 5 && self.ad_walkframe <= 8) {
		}
		else
		{
			t0 = E(G->self)->ad_walkframe >= 5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe <= 8.0f);
			}
			if (t0 && QF(t1))
			{
				// ad_judge_firemagicB(self.ad_walkframe-5);
				qc::ad_judge_firemagicB(E(G->self)->ad_walkframe + -5.0f);
			}
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	QSETF(G->self, fld::ad_walkframe, 611459, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 13) self.ad_th_run();
	if (E(G->self)->ad_walkframe > 13.0f)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1095
void ad_judge_fireflameline ()
{
	QCPP_ENTERF(19190, 2);
	float ad_fire_col;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset2);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset2);
	// ad_dir = v_forward;
	ad_dir = G->v_forward;
	// ad_fire_col = ad_FLAME_RED;
	ad_fire_col = G->cVR_OffHand;
	// ad_Launch_Trail (ad_org, ad_dir, ad_fire_col, "");
	qc::ad_Launch_Trail(ad_org, ad_dir, ad_fire_col, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1117
void ad_judge_flameline ()
{
	QCPP_ENTERF(19191, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F(OFS_RETURN) = qc::ad_judge_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_summon);
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 611504, G->time + 0.100000001f);
	// self.think = ad_judge_flameline;
	QSETI(G->self, fld::think, 611506, G->ad_judge_flameline);
	// if (self.ad_walkframe <= 6) ad_ai_face();
	if (E(G->self)->ad_walkframe <= 6.0f)
	{
		qc::ad_ai_face();
	}
	// self.frame = $flameT1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 611514, 214.0f + E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "judge/flame_attack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70259, "judge/flame_attack.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 6) {
	}
	else if (E(G->self)->ad_walkframe == 6.0f)
	{
		// ad_judge_fireflameline();
		qc::ad_judge_fireflameline();
		// else if (self.ad_walkframe > 11) {
	}
	else if (E(G->self)->ad_walkframe > 11.0f)
	{
		// self.ad_attack_timer = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::ad_attack_timer, 611537, t0);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 611539, G->TRUE_);
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 611542, E(G->self)->ad_th_run);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 611546, E(G->self)->ad_walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1159
void ad_judge_JumpTouch ()
{
	QCPP_ENTERF(19192, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// ad_ai_jumpbreakable(30);   // Damage any breakables
	qc::ad_ai_jumpbreakable(30.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 611563, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	QSETF(G->self, fld::count, 611567, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 611570, E(G->self)->ad_th_jumpexit);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 611573, G->time + 0.100000001f);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E(G->self)->ad_jumptouch == G->other)
	{
		QSETF(G->self, fld::jump_flag, 611579, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 611581, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E(G->self)->ad_classtype != E(G->other)->ad_classtype;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 20 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 20.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray(G->self, G->other, G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray(G->self, G->other, G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray(G->self, G->other, G->cVR_OffHand);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if (!((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)) goto s611635;
		// if (self.count < 2) self.think = self.ad_th_jump;
		if (!(E(G->self)->count < 2.0f)) goto s611635;
		QSETI(G->self, fld::think, 611630, E(G->self)->ad_th_jump);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_th_jumpexit();
	QCALLD(E(G->self)->ad_th_jumpexit);
	// };
s611635:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1204
void ad_judge_jump1 ()
{
	QCPP_ENTERF(19193, 2);
	// void() ad_judge_jump1 = [ $jump1, ad_judge_jump2 ] {ad_ai_face();};
	QCPP_STATE(96.0f, G->ad_judge_jump2);
	QCPP_CALL(611637, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1205
void ad_judge_jump2 ()
{
	QCPP_ENTERF(19194, 2);
	int t0;
	glm::vec3 v0;
	// void() ad_judge_jump2 = [ $jump2, ad_judge_jump3 ] {
	QCPP_STATE(97.0f, G->ad_judge_jump3);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.touch = ad_judge_JumpTouch;
	QSETI(G->self, fld::touch, 611641, G->ad_judge_JumpTouch);
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// self.jump_flag = time + ad_MONAI_JUMPJUDGETIME;
		QSETF(G->self, fld::jump_flag, 611647, G->time + G->VR_ATT_DAGGER_);
		// sound (self, ad_CHAN_WEAPON, "judge/leap1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70260, "judge/leap1.wav"), 1.0f, G->TRUE_);
		// else {
		// self.jump_flag = time + ad_MONAI_JUMPJUSTICETIME;
	}
	else
	{
		QSETF(G->self, fld::jump_flag, 611657, G->time + G->VR_ATT_DAGGER_);
		// sound (self, ad_CHAN_WEAPON, "justice/leap1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70261, "justice/leap1.wav"), 1.0f, G->TRUE_);
		// makevectors (self.angles);
	}
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * E(G->self)->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->ad_jumpdist.z);
	QSETV3(G->self, fld::velocity, 611672, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 611678, QF(t0));
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 611681, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1224
void ad_judge_jump3 ()
{
	QCPP_ENTERF(19195, 2);
	// void() ad_judge_jump3 = [ $jump3, ad_judge_jump4 ] {};
	QCPP_STATE(98.0f, G->ad_judge_jump4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1225
void ad_judge_jump4 ()
{
	QCPP_ENTERF(19196, 2);
	// void() ad_judge_jump4 = [ $jump4, ad_judge_jump5 ] {};
	QCPP_STATE(99.0f, G->ad_judge_jump5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1226
void ad_judge_jump5 ()
{
	QCPP_ENTERF(19197, 3);
	float t0, t1;
	// void() ad_judge_jump5 = [ $jump5, ad_judge_jump5 ] {
	QCPP_STATE(100.0f, G->ad_judge_jump5);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(E(G->self)->oldorigin, E(G->self)->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360;  //random jump angle
		t0 = qbi::random() * 360.0f;
		QSETF(G->self, fld::ideal_yaw, 611701, t0);
		// self.think = self.ad_th_jumpexit;
		QSETI(G->self, fld::think, 611704, E(G->self)->ad_th_jumpexit);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 611707, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1237
void ad_judge_jump6 ()
{
	QCPP_ENTERF(19198, 3);
	// void() ad_judge_jump6 = [ $jump6, ad_judge_jump7 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(101.0f, G->ad_judge_jump7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(611712, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1238
void ad_judge_jump7 ()
{
	QCPP_ENTERF(19199, 4);
	// void() ad_judge_jump7 = [ $jump7, ad_judge_run ] {
	QCPP_STATE(102.0f, G->ad_judge_run);
	// self.ad_attack_state = ad_AS_STRAIGHT; ad_ai_resetangles(); ad_ai_face(); };
	QSETF(G->self, fld::ad_attack_state, 611715, G->TRUE_);
	qc::ad_ai_resetangles();
	qc::ad_ai_face();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1243
void ad_judge_jump ()
{
	QCPP_ENTERF(19200, 5);
	// self.ad_attack_active = ad_TRUE;
	QSETF(G->self, fld::ad_attack_active, 611720, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.state = ad_JUDGE_JUMP;
	}
	QSETF(G->self, fld::state, 611735, G->IID_ROCKETS_);
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 611738, G->time + 1.0f);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1264
void ad_judge_stand ()
{
	QCPP_ENTERF(19201, 3);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_pausetime > 0 && self.ad_weaponstate != ad_JUDGE_SWSHOULDER)
	if (E(G->self)->ad_pausetime > 0.0f && E(G->self)->ad_weaponstate != G->VR_ATT_DAGGER_)
	{
		// self.ad_pausetime = self.ad_pausetime + 0.5;
		QSETF(G->self, fld::ad_pausetime, 611757, E(G->self)->ad_pausetime + 0.5f);
	}
	// self.state = ad_JUDGE_STAND;
	QSETF(G->self, fld::state, 611759, G->TRUE_);
	// ad_judge_checksword(ad_JUDGE_SWSHOULDER, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword(G->VR_ATT_DAGGER_, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1277
void ad_judge_walk ()
{
	QCPP_ENTERF(19202, 5);
	// self.state = ad_JUDGE_WALK;
	QSETF(G->self, fld::state, 611765, G->MOVETYPE_BOUNCE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_move_altwalk > 0) ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	if (E(G->self)->ad_move_altwalk > 0.0f)
	{
		qc::ad_judge_checksword(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_judge_checksword(ad_JUDGE_SWBACK, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword(G->TRUE_, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1290
void ad_judge_run ()
{
	QCPP_ENTERF(19203, 2);
	// if (!self.ad_attack_active) self.jump_flag = time + 2;
	if (!QI(E(G->self)->ad_attack_active))
	{
		QSETF(G->self, fld::jump_flag, 611785, G->time + 2.0f);
	}
	// self.ad_attack_active = ad_TRUE;
	QSETF(G->self, fld::ad_attack_active, 611787, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.state = ad_JUDGE_RUN;
	}
	QSETF(G->self, fld::state, 611802, G->VR_GRAB_AMMO_POUCH_);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1309
void ad_judge_melee ()
{
	QCPP_ENTERF(19204, 7);
	// self.ad_attack_active = ad_TRUE;
	QSETF(G->self, fld::ad_attack_active, 611808, G->TRUE_);
	// self.ad_attack_sidestep = ad_FALSE;
	QSETF(G->self, fld::ad_attack_sidestep, 611810, 0.0f);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.state = ad_JUDGE_MELEE;
	}
	QSETF(G->self, fld::state, 611825, G->VR_MELEE_JUMP_);
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 611828, G->time + 1.0f);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1330
void ad_judge_range ()
{
	QCPP_ENTERF(19205, 5);
	int t0;
	// self.ad_attack_active = ad_TRUE;
	QSETF(G->self, fld::ad_attack_active, 611834, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// if (self.ad_classtype == ad_CT_MONJUDGE) {
	}
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (self.enemy.flags & ad_FL_MONSTER) self.state = ad_JUDGE_MAGICB;
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			QSETF(G->self, fld::state, 611857, G->FL_MONSTER_);
			// else {
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		}
		else
		{
			F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
			QSETF(G->self, fld::ad_enemydist, 611863, F(OFS_RETURN));
			// if (self.ad_enemydist < ad_MONAI_FLAMELINEJUDGE) self.state = ad_JUDGE_LINE;
			if (E(G->self)->ad_enemydist < G->GH_HOLD_SPEED_)
			{
				QSETF(G->self, fld::state, 611868, G->IID_LAVA_NAILS_);
				// else self.state = ad_JUDGE_MAGICB;
			}
			else
			{
				QSETF(G->self, fld::state, 611871, G->FL_MONSTER_);
				// if (self.ad_attack_timer < time) {
			}
			if (E(G->self)->ad_attack_timer < G->time)
			{
				// if ( !(ad_HazardProjectile_CheckLimit(self, ad_FLAME_TRCOUNT)) )
				t0 = QI(qc::ad_HazardProjectile_CheckLimit(G->self, G->IID_EMPATHY_SHIELDS_));
				if (!t0)
				{
					// self.state = ad_JUDGE_MAGICB;
					QSETF(G->self, fld::state, 611881, G->FL_MONSTER_);
				}
				// else self.state = ad_JUDGE_MAGICB;
			}
			else
			{
				QSETF(G->self, fld::state, 611884, G->FL_MONSTER_);
				// else {
				// if (self.enemy.flags & ad_FL_MONSTER) self.state = ad_JUDGE_MAGICA;
			}
		}
	}
	else if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::state, 611892, G->IID_LAVA_NAILGUN_);
		// else {
		// self.ad_attack_chance = 0.6 - (ad_skill * 0.1);
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 611897, 0.600000024f - (G->ad_skill * 0.100000001f));
		// if (random() > self.ad_attack_chance) self.state = ad_JUDGE_FLAME;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
		{
			QSETF(G->self, fld::state, 611903, G->IID_PLASMA_GUN_);
			// else self.state = ad_JUDGE_MAGICA;
		}
		else
		{
			QSETF(G->self, fld::state, 611906, G->IID_LAVA_NAILGUN_);
			// if (self.enemy.origin_z > (self.origin_z+ad_MONAI_STEPLARGE))
		}
		if (E(E(G->self)->enemy)->origin.z > (E(G->self)->origin.z + G->FL_MONSTER_))
		{
			// self.state = ad_JUDGE_MAGICA;
			QSETF(G->self, fld::state, 611914, G->IID_LAVA_NAILGUN_);
		}
		// if (self.ad_attack_timer < time) {
		if (E(G->self)->ad_attack_timer < G->time)
		{
			// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
			F(OFS_RETURN) = qc::ad_SpriteCount_Flame(E(G->self)->ad_proj_attqty);
			QSETF(G->self, fld::ad_attack_count, 611921, F(OFS_RETURN));
			// if ( !(ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) )
			t0 = QI(qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_attack_count));
			if (!t0)
			{
				// self.state = ad_JUDGE_MAGICA;
				QSETF(G->self, fld::state, 611928, G->IID_LAVA_NAILGUN_);
			}
			// else self.state = ad_JUDGE_MAGICA;
		}
		else
		{
			QSETF(G->self, fld::state, 611931, G->IID_LAVA_NAILGUN_);
			// self.ad_pain_finished = time + 1;
		}
	}
	QSETF(G->self, fld::ad_pain_finished, 611934, G->time + 1.0f);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1403
void ad_judge_finishsword ()
{
	QCPP_ENTERF(19206, 7);
	int t0;
	// self.ad_walkframe = self.ad_attack_chance = 0;
	QSETF(G->self, fld::ad_attack_chance, 611940, 0.0f);
	QSETF(G->self, fld::ad_walkframe, 611942, 0.0f);
	// if (self.state == ad_JUDGE_STAND) ad_judge_standframe();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_judge_standframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_TAUNT) ad_judge_tauntframe();
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_judge_tauntframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_IDLEC) ad_judge_idleCframe();
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		qc::ad_judge_idleCframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_IDLED) ad_judge_idleDframe();
	if (E(G->self)->state == G->AID_PLASMA_)
	{
		qc::ad_judge_idleDframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_WALK) ad_judge_walkframe();
	if (E(G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		qc::ad_judge_walkframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_MELEE) {
	if (E(G->self)->state == G->VR_MELEE_JUMP_)
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) {
		if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			// if (self.enemy.flags & ad_FL_MONSTER) ad_judge_smashframe();
			if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				qc::ad_judge_smashframe();
				// else if (ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL))
				goto s612029;
			}
			t0 = QI(qc::ad_ai_checkmelee(E(G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f);
			if (t0)
			{
				// ad_judge_swingframe();
				qc::ad_judge_swingframe();
				// else ad_judge_fistframe();
				goto s612029;
			}
			qc::ad_judge_fistframe();
			// else {
			goto s612029;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 611994, F(OFS_RETURN));
		// if (self.ad_enemydist < ad_MONAI_CLOSEJUSTICE) ad_judge_smashframe();
		if (E(G->self)->ad_enemydist < G->VR_SHOVE_MINSPEED_)
		{
			qc::ad_judge_smashframe();
			// else ad_judge_chargeframe();
			goto s612029;
		}
		qc::ad_judge_chargeframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_JUMP) ad_judge_jump1();
	if (E(G->self)->state == G->IID_ROCKETS_)
	{
		qc::ad_judge_jump1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_MAGICA) ad_judge_magicAframe();
	if (E(G->self)->state == G->IID_LAVA_NAILGUN_)
	{
		qc::ad_judge_magicAframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_MAGICB) ad_judge_magicBframe();
	if (E(G->self)->state == G->FL_MONSTER_)
	{
		qc::ad_judge_magicBframe();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_LINE) ad_judge_flameline();
	if (E(G->self)->state == G->IID_LAVA_NAILS_)
	{
		qc::ad_judge_flameline();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_JUDGE_FLAME) ad_judge_flamewall();
	if (E(G->self)->state == G->IID_PLASMA_GUN_)
	{
		qc::ad_judge_flamewall();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_judge_runframe();
	qc::ad_judge_runframe();
	// };
s612029:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1440
void ad_judge_movesword ()
{
	QCPP_ENTERF(19207, 3);
	float t0;
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 612040, G->time + 0.100000001f);
	// self.think = ad_judge_movesword;
	QSETI(G->self, fld::think, 612042, G->ad_judge_movesword);
	// if (self.ad_walkframe == 2) {
	if (E(G->self)->ad_walkframe == 2.0f)
	{
		// if (self.ad_blendsfx == ad_JUDGE_SFXDRAW) {
		if (E(G->self)->ad_blendsfx == G->TRUE_)
		{
			// if (self.ad_classtype == ad_CT_MONJUDGE)
			if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
			{
				// self.ad_customsound = "judge/sword_draw.wav";
				QSETI(G->self, fld::ad_customsound, 612053, QSTR(70262, "judge/sword_draw.wav"));
				// else self.ad_customsound = "justice/sword_draw.wav";
			}
			else
			{
				QSETI(G->self, fld::ad_customsound, 612056, QSTR(70263, "justice/sword_draw.wav"));
				// sound (self, ad_CHAN_WEAPON, self.ad_customsound, 1, ad_ATTN_NORM);
			}
			qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->ad_customsound)), 1.0f, G->TRUE_);
			// else if (self.ad_blendsfx == ad_JUDGE_SFXSHEATH) {
		}
		else if (E(G->self)->ad_blendsfx == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_classtype == ad_CT_MONJUDGE)
			if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
			{
				// self.ad_customsound = "judge/sword_sheath.wav";
				QSETI(G->self, fld::ad_customsound, 612071, QSTR(70264, "judge/sword_sheath.wav"));
				// else self.ad_customsound = "justice/sword_sheath.wav";
			}
			else
			{
				QSETI(G->self, fld::ad_customsound, 612074, QSTR(70265, "justice/sword_sheath.wav"));
				// sound (self, ad_CHAN_WEAPON, self.ad_customsound, 1, ad_ATTN_NORM);
			}
			qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->ad_customsound)), 1.0f, G->TRUE_);
			// else if (self.ad_blendsfx == ad_JUDGE_SFXSWOOSH) ad_judge_sword_sound();
		}
		else if (E(G->self)->ad_blendsfx == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_judge_sword_sound();
		}
		// if (self.ad_blenddir == 1) self.frame = self.ad_blendstart + self.ad_walkframe;
	}
	if (E(G->self)->ad_blenddir == 1.0f)
	{
		t0 = E(G->self)->ad_blendstart + E(G->self)->ad_walkframe;
		QSETF(G->self, fld::frame, 612093, t0);
		// else self.frame = self.ad_blendstart + (4-self.ad_walkframe);
	}
	else
	{
		t0 = E(G->self)->ad_blendstart + (4.0f - E(G->self)->ad_walkframe);
		QSETF(G->self, fld::frame, 612100, t0);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 612104, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 4) ad_judge_finishsword();
	if (E(G->self)->ad_walkframe > 4.0f)
	{
		qc::ad_judge_finishsword();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1477
void ad_judge_checksword (float ad_finalstate, float ad_soundtype)
{
	QCPP_ENTERF(19208, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E(G->self)->state == G->IID_V_SPHERE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 612123, 0.0f);
	// if (ad_finalstate == self.ad_weaponstate) ad_judge_finishsword();
	if (ad_finalstate == E(G->self)->ad_weaponstate)
	{
		qc::ad_judge_finishsword();
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_blendstart = $drawA1; self.ad_blenddir = 1;
	QSETF(G->self, fld::ad_blendstart, 612130, 122.0f);
	QSETF(G->self, fld::ad_blenddir, 612132, 1.0f);
	// self.ad_blendsfx = ad_soundtype;
	QSETF(G->self, fld::ad_blendsfx, 612134, ad_soundtype);
	// if (self.ad_weaponstate == ad_JUDGE_SWBACK) {
	if (E(G->self)->ad_weaponstate == G->TRUE_)
	{
		// if (ad_finalstate == ad_JUDGE_SWSHOULDER) {
		if (ad_finalstate == G->VR_ATT_DAGGER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612143, G->TRUE_);
			}
			// self.ad_blendstart = $drawC1; self.ad_blenddir = -1; }
			QSETF(G->self, fld::ad_blendstart, 612145, 158.0f);
			QSETF(G->self, fld::ad_blenddir, 612147, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWHAND) {
		}
		else if (ad_finalstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612154, G->TRUE_);
			}
			// self.ad_blendstart = $drawA1; self.ad_blenddir = 1; }
			QSETF(G->self, fld::ad_blendstart, 612156, 122.0f);
			QSETF(G->self, fld::ad_blenddir, 612158, 1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWFLOOR) {
		}
		else if (ad_finalstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612165, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = 1;
			QSETF(G->self, fld::ad_blendstart, 612167, 176.0f);
			QSETF(G->self, fld::ad_blenddir, 612169, 1.0f);
		}
		// else if (self.ad_weaponstate == ad_JUDGE_SWSHOULDER) {
	}
	else if (E(G->self)->ad_weaponstate == G->VR_ATT_DAGGER_)
	{
		// if (ad_finalstate == ad_JUDGE_SWBACK) {
		if (ad_finalstate == G->TRUE_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612179, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawC1; self.ad_blenddir = 1; }
			QSETF(G->self, fld::ad_blendstart, 612181, 158.0f);
			QSETF(G->self, fld::ad_blenddir, 612183, 1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWHAND) {
		}
		else if (ad_finalstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612190, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawB1; self.ad_blenddir = -1; }
			QSETF(G->self, fld::ad_blendstart, 612192, 127.0f);
			QSETF(G->self, fld::ad_blenddir, 612194, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWFLOOR) {
		}
		else if (ad_finalstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612201, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = 1;
			QSETF(G->self, fld::ad_blendstart, 612203, 176.0f);
			QSETF(G->self, fld::ad_blenddir, 612205, 1.0f);
		}
		// else if (self.ad_weaponstate == ad_JUDGE_SWHAND) {
	}
	else if (E(G->self)->ad_weaponstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (ad_finalstate == ad_JUDGE_SWBACK) {
		if (ad_finalstate == G->TRUE_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612215, G->TRUE_);
			}
			// self.ad_blendstart = $drawA1; self.ad_blenddir = -1; }
			QSETF(G->self, fld::ad_blendstart, 612217, 122.0f);
			QSETF(G->self, fld::ad_blenddir, 612219, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWSHOULDER) {
		}
		else if (ad_finalstate == G->VR_ATT_DAGGER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612226, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawB1; self.ad_blenddir = 1; }
			QSETF(G->self, fld::ad_blendstart, 612228, 127.0f);
			QSETF(G->self, fld::ad_blenddir, 612230, 1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWFLOOR) {
		}
		else if (ad_finalstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612237, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawE1; self.ad_blenddir = -1;
			QSETF(G->self, fld::ad_blendstart, 612239, 195.0f);
			QSETF(G->self, fld::ad_blenddir, 612241, -1.0f);
		}
		// else if (self.ad_weaponstate == ad_JUDGE_SWFLOOR) {
	}
	else if (E(G->self)->ad_weaponstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (ad_finalstate == ad_JUDGE_SWBACK) {
		if (ad_finalstate == G->TRUE_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612251, G->TRUE_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = -1; }
			QSETF(G->self, fld::ad_blendstart, 612253, 176.0f);
			QSETF(G->self, fld::ad_blenddir, 612255, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWSHOULDER) {
		}
		else if (ad_finalstate == G->VR_ATT_DAGGER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612262, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = -1; }
			QSETF(G->self, fld::ad_blendstart, 612264, 176.0f);
			QSETF(G->self, fld::ad_blenddir, 612266, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWHAND) {
		}
		else if (ad_finalstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				QSETF(G->self, fld::ad_blendsfx, 612273, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawE1; self.ad_blenddir = -1; }
			QSETF(G->self, fld::ad_blendstart, 612275, 195.0f);
			QSETF(G->self, fld::ad_blenddir, 612277, -1.0f);
		}
		// self.ad_weaponstate = ad_finalstate;
	}
	QSETF(G->self, fld::ad_weaponstate, 612279, ad_finalstate);
	// ad_judge_movesword();
	qc::ad_judge_movesword();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1571
void ad_Spawn_judgeMinFX ()
{
	QCPP_ENTERF(19209, 1);
	float t0;
	// self.lip = random() * 5;
	t0 = qbi::random() * 5.0f;
	QSETF(G->self, fld::lip, 612285, t0);
	// if (self.lip < 1) self.noise = "misc/r_tele1.wav";
	if (E(G->self)->lip < 1.0f)
	{
		QSETI(G->self, fld::noise, 612290, QSTR(56854, "misc/r_tele1.wav"));
		// else if (self.lip < 2) self.noise = "misc/r_tele2.wav";
	}
	else if (E(G->self)->lip < 2.0f)
	{
		QSETI(G->self, fld::noise, 612296, QSTR(56855, "misc/r_tele2.wav"));
		// else if (self.lip < 3) self.noise = "misc/r_tele3.wav";
	}
	else if (E(G->self)->lip < 3.0f)
	{
		QSETI(G->self, fld::noise, 612302, QSTR(56856, "misc/r_tele3.wav"));
		// else if (self.lip < 4) self.noise = "misc/r_tele4.wav";
	}
	else if (E(G->self)->lip < 4.0f)
	{
		QSETI(G->self, fld::noise, 612308, QSTR(53948, "misc/r_tele4.wav"));
		// else self.noise = "misc/r_tele5.wav";
	}
	else
	{
		QSETI(G->self, fld::noise, 612311, QSTR(56857, "misc/r_tele5.wav"));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1593
void ad_Fire_judgePlasma ()
{
	QCPP_ENTERF(19210, 2);
	glm::vec3 ad_org, ad_ovec, ad_rndvec, ad_destvec, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_ovec = self.ad_attack_offset3 + (random() * self.ad_attack_offset4);
	v0 = E(G->self)->ad_attack_offset3;
	F(OFS_RETURN) = qbi::random();
	ad_ovec = v0 + (F(OFS_RETURN) * E(G->self)->ad_attack_offset4);
	// ad_org = self.origin + ad_attack_vector(ad_ovec);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_ovec);
	// ad_rndvec = ad_vecrand(0,50,ad_TRUE);
	ad_rndvec = qc::ad_vecrand(0.0f, 50.0f, G->TRUE_);
	// ad_destvec = normalize(ad_rndvec);
	ad_destvec = qbi::normalize(ad_rndvec);
	// ad_launch_plasma(ad_org, ad_destvec, ad_CT_SUMMONLIGHT, ad_SPEED_REFLECTION);
	qc::ad_launch_plasma(ad_org, ad_destvec, G->ad_CT_SUMMONLIGHT, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1606
void ad_Spawn_judgeMin ()
{
	QCPP_ENTERF(19211, 1);
	float t0, t2;
	int t1;
	glm::vec3 v0;
	// ad_Fire_judgePlasma();
	qc::ad_Fire_judgePlasma();
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 612362, E(G->self)->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// self.ad_bossminchain.think = ad_Spawn_judgeMinFX;
		QSETI(E(G->self)->ad_bossminchain, fld::think, 612368, G->ad_Spawn_judgeMinFX);
		// self.ad_bossminchain.nextthink = time + 0.01 + random()*0.3;
		t0 = QF(E(G->self)->ad_bossminchain);
		t1 = QI(G->time + 0.00999999978f);
		t2 = qbi::random() * 0.300000012f;
		t1 = QI(QF(t1) + t2);
		QSETF(QI(t0), fld::nextthink, 612375, QF(t1));
		// self.pos1 = self.ad_bossminchain.origin;
		v0 = E(E(G->self)->ad_bossminchain)->origin;
		QSETV3(G->self, fld::pos1, 612379, v0);
		// self.aflag = ad_find_minionspace(self.pos1);
		F(OFS_RETURN) = qc::ad_find_minionspace(E(G->self)->pos1);
		QSETF(G->self, fld::aflag, 612383, F(OFS_RETURN));
		// if (self.aflag == ad_TRUE)
		if (E(G->self)->aflag == G->TRUE_)
		{
			// ad_minion_gaunt(self.pos1, self.enemy, 0);
			qc::ad_minion_gaunt(E(G->self)->pos1, QI(QF(E(G->self)->enemy)), 0.0f);
		}
		// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
		QSETI(G->self, fld::ad_bossminchain, 612394, E(E(G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		QSETF(G->self, fld::lip, 612398, E(G->self)->lip - 1.0f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1630
void ad_Setup_judgeMin ()
{
	QCPP_ENTERF(19212, 2);
	float t3;
	glm::vec3 ad_org, ad_ovec, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_ovec = self.ad_attack_offset3 + (random() * self.ad_attack_offset4);
	v0 = E(G->self)->ad_attack_offset3;
	F(OFS_RETURN) = qbi::random();
	ad_ovec = v0 + (F(OFS_RETURN) * E(G->self)->ad_attack_offset4);
	// ad_org = self.origin + ad_attack_vector(ad_ovec);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_ovec);
	// ad_particle_implode(ad_org, 20+random()*20, 75, 75, ad_PARTICLE_BURST_BLUE);
	t3 = qbi::random() * 20.0f;
	qc::ad_particle_implode(ad_org, 20.0f + t3, 75.0f, 75.0f, G->FL_CLIENT_);
	// ad_Fire_judgePlasma();
	qc::ad_Fire_judgePlasma();
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 612424, E(G->self)->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// self.pos1 = self.ad_bossminchain.origin - ad_org;
		v0 = E(E(G->self)->ad_bossminchain)->origin - ad_org;
		QSETV3(G->self, fld::pos1, 612432, v0);
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		QSETV3(G->self, fld::pos2, 612438, QV(OFS_RETURN));
		// self.ad_pos3 = normalize(self.pos1 + self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos1 + E(G->self)->pos2));
		QSETV3(G->self, fld::ad_pos3, 612444, QV(OFS_RETURN));
		// traceline(ad_org, ad_org + self.ad_pos3 * 600, ad_FALSE, self);
		QBUILTIN(qb::traceline, ad_org, ad_org + (E(G->self)->ad_pos3 * 600.0f), G->cVR_OffHand, G->self);
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (ad_MSG_BROADCAST, self.ad_bossminchain); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, QI(QF(E(G->self)->ad_bossminchain)));
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
		qc::WriteCoord(G->cVR_OffHand, ad_org.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
		qc::WriteCoord(G->cVR_OffHand, ad_org.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
		qc::WriteCoord(G->cVR_OffHand, ad_org.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
		// if (random() < 0.5) {
		t3 = qbi::random() < 0.5f;
		if (QI(t3))
		{
			// if (random() < 0.5) sound (self.ad_bossminchain, ad_CHAN_BODY, "judge/elec_arch1.wav", 1, ad_ATTN_NORM);
			t3 = qbi::random() < 0.5f;
			if (QI(t3))
			{
				qc::sound(QI(QF(E(G->self)->ad_bossminchain)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70266, "judge/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self.ad_bossminchain, ad_CHAN_BODY, "judge/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(QI(QF(E(G->self)->ad_bossminchain)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70267, "judge/elec_arch2.wav"), 1.0f, G->TRUE_);
				// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
			}
		}
		QSETI(G->self, fld::ad_bossminchain, 612505, E(E(G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		QSETF(G->self, fld::lip, 612509, E(G->self)->lip - 1.0f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1679
void ad_judge_summonframe ()
{
	QCPP_ENTERF(19213, 10);
	float t0;
	int t1;
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 612514);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_judge_summonframe;
	QSETI(G->self, fld::think, 612516, G->ad_judge_summonframe);
	// self.ad_part_exitbusy = ad_TRUE;
	QSETF(G->self, fld::ad_part_exitbusy, 612518, G->TRUE_);
	// if (self.ad_walkframe < 4 || self.ad_walkframe > 9) ad_ai_face();
	t0 = E(G->self)->ad_walkframe < 4.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe > 9.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_ai_face();
	}
	// if (self.ad_walkframe >= 0 && self.ad_walkframe <= 3) {
	t0 = E(G->self)->ad_walkframe >= 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe <= 3.0f);
	}
	if (t0 && QF(t1))
	{
		// self.frame = $summon1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 612537, 33.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0)
		if (E(G->self)->ad_walkframe == 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, "judge/summon.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->TRUE_, QSTR(70268, "judge/summon.wav"), 1.0f, G->TRUE_);
		}
		// else if (self.ad_walkframe >= 4 && self.ad_walkframe <= 9) {
	}
	else
	{
		t0 = E(G->self)->ad_walkframe >= 4.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe <= 9.0f);
		}
		if (t0 && QF(t1))
		{
			// self.frame = $summon1 + self.ad_walkframe;
			t1 = QCPP_ADDRESS(G->self, fld::frame, 612558);
			QCPP_STOREP(t1, QI(33.0f + E(G->self)->ad_walkframe));
			// if (self.ad_walkframe == 9 && self.ad_attack_count == 1) ad_Spawn_judgeMin();
			t0 = E(G->self)->ad_walkframe == 9.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_attack_count == 1.0f);
			}
			if (t0 && QF(t1))
			{
				qc::ad_Spawn_judgeMin();
				// else ad_Setup_judgeMin();
			}
			else
			{
				qc::ad_Setup_judgeMin();
				// if (self.ad_walkframe > 8) {
			}
		}
	}
	if (E(G->self)->ad_walkframe > 8.0f)
	{
		// self.ad_attack_count = self.ad_attack_count - 1;
		QSETF(G->self, fld::ad_attack_count, 612575, E(G->self)->ad_attack_count - 1.0f);
		// if (self.ad_attack_count > 0) self.ad_walkframe = 3;
		if (E(G->self)->ad_attack_count > 0.0f)
		{
			QSETF(G->self, fld::ad_walkframe, 612580, 3.0f);
			// else self.frame = $summon1 + (13-self.ad_walkframe);
		}
		else
		{
			QSETF(G->self, fld::frame, 612586, 33.0f + (13.0f - E(G->self)->ad_walkframe));
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	QSETF(G->self, fld::ad_walkframe, 612590, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 13) {
	if (E(G->self)->ad_walkframe > 13.0f)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 612595, 0.0f);
		// ad_Resist_ChangeType(self, ad_FALSE);
		qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
		// self.style = ad_JUDGE_PHASE2; // Fight mode
		QSETF(G->self, fld::style, 612600, G->VR_ATT_DAGGER_);
		// self.ad_part_exitbusy = ad_FALSE;
		QSETF(G->self, fld::ad_part_exitbusy, 612602, 0.0f);
		// self.ad_th_run();
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1727
void ad_judge_summon ()
{
	QCPP_ENTERF(19214, 3);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		// self.think = self.ad_th_run; return;
		QSETI(G->self, fld::think, 612611, E(G->self)->ad_th_run);
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 612615, G->time + 0.100000001f);
	// self.think = ad_judge_summonframe;
	QSETI(G->self, fld::think, 612617, G->ad_judge_summonframe);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	QSETF(G->self, fld::ad_attack_state, 612622, G->TRUE_);
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 612625, E(G->self)->ad_attack_summon);
	// while (self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// self.cnt = 4; // Try 4 times, no infinite loops
		QSETF(G->self, fld::cnt, 612630, 4.0f);
		// while (self.cnt > 0) {
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->cnt > 0.0f)) break;
			// self.pos2 = ad_vecrand(self.ad_bossminbase, self.ad_bossminrnd, ad_TRUE);
			QSETV(OFS_RETURN, qc::ad_vecrand(E(G->self)->ad_bossminbase, E(G->self)->ad_bossminrnd, G->TRUE_));
			QSETV3(G->self, fld::pos2, 612639, QV(OFS_RETURN));
			// if (self.pos2_z < self.maxs_z) self.pos2_z = self.maxs_z;
			if (E(G->self)->pos2.z < E(G->self)->maxs.z)
			{
				QSETF(G->self, fld::pos2_z, 612646, E(G->self)->maxs.z);
			}
			// self.pos1 = self.origin + self.pos2;
			QSETV3(G->self, fld::pos1, 612651, E(G->self)->origin + E(G->self)->pos2);
			// self.aflag = ad_find_minionspace(self.pos1);
			F(OFS_RETURN) = qc::ad_find_minionspace(E(G->self)->pos1);
			QSETF(G->self, fld::aflag, 612655, F(OFS_RETURN));
			// self.cnt = self.cnt - 1;
			QSETF(G->self, fld::cnt, 612659, E(G->self)->cnt - 1.0f);
			// if (self.aflag == ad_TRUE) self.cnt = -10;
			if (!(E(G->self)->aflag == G->TRUE_)) continue;
			QSETF(G->self, fld::cnt, 612664, -10.0f);
		}
		// }
		// if (self.cnt == -10) self.ad_bossminchain.origin = self.pos1;
		if (E(G->self)->cnt == -10.0f)
		{
			QSETV3(E(G->self)->ad_bossminchain, fld::origin, 612672, E(G->self)->pos1);
			// else self.ad_bossminchain.origin = self.origin;
		}
		else
		{
			QSETV3(E(G->self)->ad_bossminchain, fld::origin, 612677, E(G->self)->origin);
			// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
		}
		QSETI(G->self, fld::ad_bossminchain, 612681, E(E(G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		QSETF(G->self, fld::lip, 612685, E(G->self)->lip - 1.0f);
	}
	// }
	// self.ad_walkframe = 0; self.ad_attack_count = 2;
	QSETF(G->self, fld::ad_walkframe, 612688, 0.0f);
	QSETF(G->self, fld::ad_attack_count, 612690, 2.0f);
	// ad_judge_summonframe();
	qc::ad_judge_summonframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1774
void ad_judge_painA1 ()
{
	QCPP_ENTERF(19215, 2);
	// void() ad_judge_painA1 =[ $painA1, ad_judge_painA2 ] {};
	QCPP_STATE(63.0f, G->ad_judge_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1775
void ad_judge_painA2 ()
{
	QCPP_ENTERF(19216, 2);
	// void() ad_judge_painA2 =[ $painA2, ad_judge_painA3 ] {};
	QCPP_STATE(64.0f, G->ad_judge_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1776
void ad_judge_painA3 ()
{
	QCPP_ENTERF(19217, 2);
	// void() ad_judge_painA3 =[ $painA3, ad_judge_painA4 ] {};
	QCPP_STATE(65.0f, G->ad_judge_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1777
void ad_judge_painA4 ()
{
	QCPP_ENTERF(19218, 2);
	// void() ad_judge_painA4 =[ $painA4, ad_judge_run ] {};
	QCPP_STATE(66.0f, G->ad_judge_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1781
void ad_judge_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(19219, 3);
	float t0;
	int t1;
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment();
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_judge_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// ad_monster_pain_check(ad_attacker, ad_damage);
	}
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 2;
		t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 612728);
		QCPP_STOREP(t1, QI(G->time + 2.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2)
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_pain_check == 2.0f);
		}
		if (t0 || QF(t1))
		{
			// ad_judge_painA1 ();
			qc::ad_judge_painA1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1807
void ad_judge_dieA1 ()
{
	QCPP_ENTERF(19220, 2);
	// void() ad_judge_dieA1 =[ $deathA1, ad_judge_dieA2 ] {};
	QCPP_STATE(112.0f, G->ad_judge_dieA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1808
void ad_judge_dieA2 ()
{
	QCPP_ENTERF(19221, 2);
	// void() ad_judge_dieA2 =[ $deathA2, ad_judge_dieA3 ] {ad_monster_check_gib();};
	QCPP_STATE(113.0f, G->ad_judge_dieA3);
	QCPP_CALL(612742, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1809
void ad_judge_dieA3 ()
{
	QCPP_ENTERF(19222, 2);
	// void() ad_judge_dieA3 =[ $deathA3, ad_judge_dieA4 ] {ad_monster_check_gib();self.solid = ad_SOLID_NOT;};
	QCPP_STATE(114.0f, G->ad_judge_dieA4);
	qc::ad_monster_check_gib();
	QSETF(G->self, fld::solid, 612746, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1810
void ad_judge_dieA4 ()
{
	QCPP_ENTERF(19223, 2);
	// void() ad_judge_dieA4 =[ $deathA4, ad_judge_dieA5 ] {};
	QCPP_STATE(115.0f, G->ad_judge_dieA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1811
void ad_judge_dieA5 ()
{
	QCPP_ENTERF(19224, 2);
	// void() ad_judge_dieA5 =[ $deathA5, ad_judge_dieA6 ] {};
	QCPP_STATE(116.0f, G->ad_judge_dieA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1812
void ad_judge_dieA6 ()
{
	QCPP_ENTERF(19225, 7);
	// void() ad_judge_dieA6 =[ $deathA6, ad_judge_dieA7 ] {
	QCPP_STATE(117.0f, G->ad_judge_dieA7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(612759, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1814
void ad_judge_dieA7 ()
{
	QCPP_ENTERF(19226, 2);
	// void() ad_judge_dieA7 =[ $deathA7, ad_judge_dieA8 ] {};
	QCPP_STATE(118.0f, G->ad_judge_dieA8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1815
void ad_judge_dieA8 ()
{
	QCPP_ENTERF(19227, 2);
	// void() ad_judge_dieA8 =[ $deathA8, ad_judge_dieA9 ] {};
	QCPP_STATE(119.0f, G->ad_judge_dieA9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1816
void ad_judge_dieA9 ()
{
	QCPP_ENTERF(19228, 2);
	// void() ad_judge_dieA9 =[ $deathA9, ad_judge_dieA10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(120.0f, G->ad_judge_dieA10);
	QCPP_CALL(612766, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1817
void ad_judge_dieA10 ()
{
	QCPP_ENTERF(19229, 2);
	// void() ad_judge_dieA10 =[ $deathA10, ad_judge_dieA10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(121.0f, G->ad_judge_dieA10);
	QCPP_CALL(612769, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1820
void ad_judge_dieB1 ()
{
	QCPP_ENTERF(19230, 2);
	// void() ad_judge_dieB1 =[ $deathB1, ad_judge_dieB2 ] {};
	QCPP_STATE(103.0f, G->ad_judge_dieB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1821
void ad_judge_dieB2 ()
{
	QCPP_ENTERF(19231, 2);
	// void() ad_judge_dieB2 =[ $deathB2, ad_judge_dieB3 ] {ad_monster_check_gib();};
	QCPP_STATE(104.0f, G->ad_judge_dieB3);
	QCPP_CALL(612774, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1822
void ad_judge_dieB3 ()
{
	QCPP_ENTERF(19232, 2);
	// void() ad_judge_dieB3 =[ $deathB3, ad_judge_dieB4 ] {ad_monster_check_gib();self.solid = ad_SOLID_NOT;};
	QCPP_STATE(105.0f, G->ad_judge_dieB4);
	qc::ad_monster_check_gib();
	QSETF(G->self, fld::solid, 612778, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1823
void ad_judge_dieB4 ()
{
	QCPP_ENTERF(19233, 2);
	// void() ad_judge_dieB4 =[ $deathB4, ad_judge_dieB5 ] {};
	QCPP_STATE(106.0f, G->ad_judge_dieB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1824
void ad_judge_dieB5 ()
{
	QCPP_ENTERF(19234, 2);
	// void() ad_judge_dieB5 =[ $deathB5, ad_judge_dieB6 ] {};
	QCPP_STATE(107.0f, G->ad_judge_dieB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1825
void ad_judge_dieB6 ()
{
	QCPP_ENTERF(19235, 2);
	// void() ad_judge_dieB6 =[ $deathB6, ad_judge_dieB7 ] {};
	QCPP_STATE(108.0f, G->ad_judge_dieB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1826
void ad_judge_dieB7 ()
{
	QCPP_ENTERF(19236, 7);
	// void() ad_judge_dieB7 =[ $deathB7, ad_judge_dieB8 ] {
	QCPP_STATE(109.0f, G->ad_judge_dieB8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(612793, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1828
void ad_judge_dieB8 ()
{
	QCPP_ENTERF(19237, 2);
	// void() ad_judge_dieB8 =[ $deathB8, ad_judge_dieB9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(110.0f, G->ad_judge_dieB9);
	QCPP_CALL(612796, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1829
void ad_judge_dieB9 ()
{
	QCPP_ENTERF(19238, 2);
	// void() ad_judge_dieB9 =[ $deathB9, ad_judge_dieB9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(111.0f, G->ad_judge_dieB9);
	QCPP_CALL(612799, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1833
void ad_judge_die ()
{
	QCPP_ENTERF(19239, 1);
	int t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// self.state = ad_JUDGE_DEAD; // Finally Judge Dead!
	QSETF(G->self, fld::state, 612802, G->IID_V_SPHERE_);
	// self.effects = 0;   // Remove effects on death
	QSETF(G->self, fld::effects, 612804, 0.0f);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		// ad_justice_finish_attachment();
		qc::ad_justice_finish_attachment();
		// ad_justice_remove_attachment();
		qc::ad_justice_remove_attachment();
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
		if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->ad_message2)), G->self);
		}
		// if (!self.ad_gibbed) {
	}
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_judge_dieA1 ();
		t0 = QI(qbi::random() > 0.5f);
		if (t0)
		{
			qc::ad_judge_dieA1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_judge_dieB1 ();
		qc::ad_judge_dieB1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1864
float ad_judge_minionsetup ()
{
	QCPP_ENTERF(19240, 5);
	int ad_min_prev, ad_min_first;
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 612836, E(G->self)->ad_attack_summon);
	// ad_min_prev = ad_min_first = world;
	ad_min_first = G->world;
	ad_min_prev = G->world;
	// while(self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// ad_newmis = spawn();
		G->ad_newmis = QBUILTINI(qb::spawn);
		// ad_newmis.origin = self.origin;
		QSETV3(G->ad_newmis, fld::origin, 612846, E(G->self)->origin);
		// ad_newmis.owner = self;
		QSETI(G->ad_newmis, fld::owner, 612848, G->self);
		// if (!ad_min_first) ad_min_first = ad_newmis;
		if (!ad_min_first)
		{
			ad_min_first = G->ad_newmis;
		}
		// if (!ad_min_prev) ad_min_prev = ad_newmis;
		if (!ad_min_prev)
		{
			ad_min_prev = G->ad_newmis;
			// else {
			// ad_min_prev.ad_entchain = ad_newmis;
		}
		else
		{
			QSETI(ad_min_prev, fld::ad_entchain, 612855, G->ad_newmis);
			// ad_min_prev = ad_newmis;
			ad_min_prev = G->ad_newmis;
			// self.lip = self.lip - 1;
		}
		QSETF(G->self, fld::lip, 612860, E(G->self)->lip - 1.0f);
	}
	// }
	// if (ad_min_first) {
	if (ad_min_first)
	{
		// ad_newmis.ad_entchain = ad_min_first;
		QSETI(G->ad_newmis, fld::ad_entchain, 612864, ad_min_first);
		// self.ad_bossminchain = ad_min_first;
		QSETI(G->self, fld::ad_bossminchain, 612866, ad_min_first);
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// else return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossjudicator.qc:1899
void ad_judge_spawntether ()
{
	QCPP_ENTERF(19241, 1);
	// self.ad_movelast = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_movelast, 612871, I(OFS_RETURN));
	// self.ad_movelast.owner = self;
	QSETI(E(G->self)->ad_movelast, fld::owner, 612874, G->self);
	// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
	QSETF(E(G->self)->ad_movelast, fld::ad_classtype, 612877, G->ad_CT_TETHERENT);
	// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_movelast, fld::movetype, 612880, 0.0f);
	// self.ad_movelast.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_movelast, fld::solid, 612883, 0.0f);
	// self.ad_movelast.origin = self.origin;
	QSETV3(E(G->self)->ad_movelast, fld::origin, 612887, E(G->self)->origin);
	// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_movelast), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1914
void ad_judge_readyframe ()
{
	QCPP_ENTERF(19242, 7);
	// self.takedamage = ad_DAMAGE_AIM; // Can take damage
	QSETF(G->self, fld::takedamage, 612894, G->VR_ATT_DAGGER_);
	// self.style = ad_JUDGE_PHASE2;  // Time to fight!
	QSETF(G->self, fld::style, 612896, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self,ad_FALSE); // restore resistance
	qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
	// ad_monster_targets();
	qc::ad_monster_targets();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:1931
void ad_judge_awake ()
{
	QCPP_ENTERF(19243, 3);
	float t0;
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E(G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;   // No more triggers
	QSETI(G->self, fld::use, 612907, G->ad_SUB_Null);
	// self.style = ad_JUDGE_PHASE1;  // Bursting intro sequence
	QSETF(G->self, fld::style, 612909, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 612911, G->FL_MONSTER_);
	// self.frame = $stand1; self.skin = self.ad_exactskin;
	QSETF(G->self, fld::frame, 612913, 79.0f);
	QSETF(G->self, fld::skin, 612916, E(G->self)->ad_exactskin);
	// ad_monster_bbox();     // Setup bounding box
	qc::ad_monster_bbox();
	// self.takedamage = ad_DAMAGE_NO; // Still immune to damage
	QSETF(G->self, fld::takedamage, 612919, 0.0f);
	// self.yaw_speed = 20;   // Average Speed
	QSETF(G->self, fld::yaw_speed, 612921, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity, 612923, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_walkframe = 0;    // reset for animation
	QSETF(G->self, fld::ad_walkframe, 612925, 0.0f);
	// self.ad_attack_summon = ad_skill + 1; // Total amount of minions
	QSETF(G->self, fld::ad_attack_summon, 612928, G->ad_skill + 1.0f);
	// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_MONAI_MAXJUDGE;
	if (E(G->self)->ad_tetherrange < 32.0f)
	{
		QSETF(G->self, fld::ad_tetherrange, 612933, G->VR_SHOVE_FRICTION_);
	}
	// if (self.ad_bossminbase <= 64) self.ad_bossminbase = ad_MONAI_BOSS_SUMDIST;
	if (E(G->self)->ad_bossminbase <= 64.0f)
	{
		QSETF(G->self, fld::ad_bossminbase, 612938, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_bossminrnd <= 64) self.ad_bossminrnd = ad_MONAI_BOSS_SUMRND;
	if (E(G->self)->ad_bossminrnd <= 64.0f)
	{
		QSETF(G->self, fld::ad_bossminrnd, 612943, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_attack_summon > 3) self.ad_attack_summon = 3;
	if (E(G->self)->ad_attack_summon > 3.0f)
	{
		QSETF(G->self, fld::ad_attack_summon, 612948, 3.0f);
	}
	// if (ad_judge_minionsetup()) {
	t0 = qc::ad_judge_minionsetup() != 0.0f;
	if (QI(t0))
	{
		// dprint("\b[JUDGE]\b Cannot create minion chain!\n");
		QBUILTIN(qb::dprint, QSTR(70269, "....... Cannot create minion chain!\n"));
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f), G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_tethertarget == "") {
	if (QCPP_SEQ(E(G->self)->ad_tethertarget, QSTR(53425, "")))
	{
		// dprint("\b[JUDGE]\b Generated tetherpoint!\n");
		QBUILTIN(qb::dprint, QSTR(70270, "....... Generated tetherpoint!\n"));
		// ad_judge_spawntether();
		qc::ad_judge_spawntether();
		// else self.ad_movelast = find(world,targetname,self.ad_tethertarget);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_tethertarget));
		QSETI(G->self, fld::ad_movelast, 612973, I(OFS_RETURN));
		// if (!self.ad_movelast) {
	}
	if (!E(G->self)->ad_movelast)
	{
		// dprint("\b[JUDGE]\b Tether target not found!\n");
		QBUILTIN(qb::dprint, QSTR(70271, "....... Tether target not found!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_spawn_marker(self.ad_movelast.origin+'0 0 8', ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(E(G->self)->ad_movelast)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_nospawndamage == 0)
	if (E(G->self)->ad_nospawndamage == 0.0f)
	{
		// ad_spawn_tdeath(self.origin, self);
		qc::ad_spawn_tdeath(E(G->self)->origin, G->self);
	}
	// if (!(self.spawnflags & ad_MON_SPAWN_NOGFX))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
	{
		// ad_spawn_tfog(self.origin);
		qc::ad_spawn_tfog(E(G->self)->origin);
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 613001, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 613003, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.ad_delaymonstercount) {
	if (E(G->self)->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		QSETF(G->self, fld::ad_delaymonstercount, 613015, 0.0f);
		QSETF(G->self, fld::ad_nomonstercount, 613017, 0.0f);
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save(G->self);
	// ad_Resist_ChangeType(self,ad_TRUE); // resist everything
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.deadflag = ad_DEAD_NO;
	QSETF(G->self, fld::deadflag, 613027, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;
	QSETF(G->self, fld::ad_liquidcheck, 613029, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 613031, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0;
	QSETF(G->self, fld::ad_dmgtimeframe, 613033, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 613035, 0.0f);
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 4;
	if (E(G->self)->ad_bosswave < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswavetotal, 613040, 4.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		QSETF(G->self, fld::ad_bosswavetotal, 613044, E(G->self)->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	QSETF(G->self, fld::ad_bosswave, 613046, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (E(G->self)->ad_bosswaveqty < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswaveqty, 613051, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty;
	QSETF(G->self, fld::max_health, 613056, t0);
	// ad_judge_WaveSetupHP();
	qc::ad_judge_WaveSetupHP();
	// self.ad_pain_finished = time + 3;  // Make pain go away
	QSETF(G->self, fld::ad_pain_finished, 613060, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	QSETF(G->self, fld::ad_attack_finished, 613063, G->time + 2.0f);
	// self.enemy = self.goalentity = self.ad_movetarget = world;
	QSETI(G->self, fld::ad_movetarget, 613065, G->world);
	QSETI(G->self, fld::goalentity, 613067, G->world);
	QSETI(G->self, fld::enemy, 613069, G->world);
	// if (self.message != "") {
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.message, self);
		qc::ad_trigger_strs(QI(QF(E(G->self)->message)), G->self);
		// self.message = "";
		QSETI(G->self, fld::message, 613077, QSTR(53425, ""));
	}
	// self.ad_message2 = self.target;
	QSETI(G->self, fld::ad_message2, 613080, E(G->self)->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	QSETI(G->self, fld::ad_deathtarget, 613082, QSTR(53425, ""));
	QSETI(G->self, fld::ad_target2, 613084, QSTR(53425, ""));
	QSETI(G->self, fld::target, 613086, QSTR(53425, ""));
	// ad_judge_readyframe();
	qc::ad_judge_readyframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:2045
void ad_monster_judicator ()
{
	QCPP_ENTERF(19244, 1);
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_judge.mdl";   // Judicator Knight
	QSETI(G->self, fld::mdl, 613094, QSTR(70272, "progs/mon_judge.mdl"));
	// self.ad_headmdl = "progs/h_judge.mdl";   // Bloody head
	QSETI(G->self, fld::ad_headmdl, 613096, QSTR(58025, "progs/h_judge.mdl"));
	// self.ad_gib1mdl = "progs/w_judgesword.mdl"; // Broken sword
	QSETI(G->self, fld::ad_gib1mdl, 613098, QSTR(70273, "progs/w_judgesword.mdl"));
	// self.ad_gib2mdl = "progs/gib_judgeboot.mdl"; // Boot lying down
	QSETI(G->self, fld::ad_gib2mdl, 613100, QSTR(70274, "progs/gib_judgeboot.mdl"));
	// self.ad_gib3mdl = "progs/gib_judgeshould.mdl"; // Shoulder pad
	QSETI(G->self, fld::ad_gib3mdl, 613102, QSTR(70275, "progs/gib_judgeshould.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 613114, G->IID_ANTIGRAV_);
	// self.ad_idle_sound = "judge/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 613116, QSTR(70276, "judge/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RINGSHOCK);
	// precache_sound ("judge/smash_roar.wav");
	QBUILTIN(qb::precache_sound, QSTR(70242, "judge/smash_roar.wav"));
	// precache_sound ("judge/smash_ground.wav");
	QBUILTIN(qb::precache_sound, QSTR(70243, "judge/smash_ground.wav"));
	// precache_sound ("judge/smash_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(70246, "judge/smash_hit.wav"));
	// precache_sound ("judge/smash_hitheavy.wav");
	QBUILTIN(qb::precache_sound, QSTR(70250, "judge/smash_hitheavy.wav"));
	// if (self.spawnflags & ad_MON_JUDGE_BLUE) self.skin = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::skin, 613134, 1.0f);
		// else self.skin = 0;
	}
	else
	{
		QSETF(G->self, fld::skin, 613137, 0.0f);
		// ad_PreCache_Flame();
	}
	qc::ad_PreCache_Flame();
	// precache_model (ad_MODEL_PROJ_JUDGER);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_JUDGER);
	// precache_sound ("judge/magic_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(70258, "judge/magic_attack.wav"));
	// precache_sound ("judge/magic_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(70257, "judge/magic_fire.wav"));
	// precache_sound ("judge/magic_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67657, "judge/magic_hit.wav"));
	// precache_sound ("judge/flame_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(70259, "judge/flame_attack.wav"));
	// precache_sound ("judge/leap1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70260, "judge/leap1.wav"));
	// self.ad_sight_sound = "judge/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 613152, QSTR(70277, "judge/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_pain_sound = "judge/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 613156, QSTR(70278, "judge/pain1.wav"));
	// self.ad_death_sound = "judge/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 613158, QSTR(70279, "judge/death1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("judge/elec_arch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70266, "judge/elec_arch1.wav"));
	// precache_sound ("judge/elec_arch2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70267, "judge/elec_arch2.wav"));
	// precache_sound ("judge/summon.wav");
	QBUILTIN(qb::precache_sound, QSTR(70268, "judge/summon.wav"));
	// precache_sound ("judge/sword_draw.wav");
	QBUILTIN(qb::precache_sound, QSTR(70262, "judge/sword_draw.wav"));
	// precache_sound ("judge/sword_sheath.wav");
	QBUILTIN(qb::precache_sound, QSTR(70264, "judge/sword_sheath.wav"));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 613182, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 613184, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_XMASSIVE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 613189, G->IID_EMPATHY_SHIELDS_);
	}
	// self.ad_gibhealth = -60;
	QSETF(G->self, fld::ad_gibhealth, 613191, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	QSETF(G->self, fld::ad_gibbed, 613193, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	QSETF(G->self, fld::ad_pain_flinch, 613195, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 613197, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain level
	QSETF(G->self, fld::ad_pain_timeout, 613199, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 4; // High infighting damage
	if (E(G->self)->ad_infightextra <= 0.0f)
	{
		QSETF(G->self, fld::ad_infightextra, 613204, 4.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE;  // Giant feet
	QSETF(G->self, fld::ad_steptype, 613206, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	QSETF(G->self, fld::ad_poisonous, 613208, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 613210, G->TRUE_);
	// self.style = ad_JUDGE_PHASE0;   // No waves setup
	QSETF(G->self, fld::style, 613212, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.state = ad_JUDGE_STAND;   // Default state
	QSETF(G->self, fld::state, 613214, G->TRUE_);
	// self.ad_weaponstate = ad_JUDGE_SWSHOULDER;// Default sword position
	QSETF(G->self, fld::ad_weaponstate, 613216, G->VR_ATT_DAGGER_);
	// self.ad_attack_switch = ad_FALSE;   // Avoid idleD if patrolling
	QSETF(G->self, fld::ad_attack_switch, 613218, 0.0f);
	// self.ad_move_altwalk = ad_FALSE;   // No alternative walk
	QSETF(G->self, fld::ad_move_altwalk, 613220, 0.0f);
	// self.ad_attack_active = ad_FALSE;   // Not started combat yet
	QSETF(G->self, fld::ad_attack_active, 613222, 0.0f);
	// self.ad_meleerange = ad_MONAI_CLOSEJUDGE; // swing/smash range
	QSETF(G->self, fld::ad_meleerange, 613224, G->VR_SHOVE_MINSPEED_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact sound
	QSETF(G->self, fld::ad_meleecontact, 613226, 0.0f);
	// self.ad_meleeoffset = '24 0 32';  // Arrow spawn height
	QSETV3(G->self, fld::ad_meleeoffset, 613228, glm::vec3(24.0f, 0.0f, 32.0f));
	// self.ad_attack_offset = '32 0 -16'; // Firewall ground explosion
	QSETV3(G->self, fld::ad_attack_offset, 613230, glm::vec3(32.0f, 0.0f, -16.0f));
	// self.ad_attack_offset2 = '48 0 0';  // Fireline starting point
	QSETV3(G->self, fld::ad_attack_offset2, 613232, glm::vec3(48.0f, 0.0f, 0.0f));
	// self.ad_attack_offset3 = '24 8 112'; // Hilt of summon sword
	QSETV3(G->self, fld::ad_attack_offset3, 613234, glm::vec3(24.0f, 8.0f, 112.0f));
	// self.ad_attack_offset4 = '-16 -12 32'; // Movement vector along sword
	QSETV3(G->self, fld::ad_attack_offset4, 613236, glm::vec3(-16.0f, -12.0f, 32.0f));
	// self.ad_deathstring = " was judged unworthy by The Judicator\n";
	QSETI(G->self, fld::ad_deathstring, 613238, QSTR(70292, " was judged unworthy by The Judicator\n"));
	// self.ad_attack_count = self.ad_attack_timer = 0;
	QSETF(G->self, fld::ad_attack_timer, 613240, 0.0f);
	QSETF(G->self, fld::ad_attack_count, 613242, 0.0f);
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	QSETF(G->self, fld::ad_part_exitsound, 613244, G->TRUE_);
	QSETF(G->self, fld::ad_part_exitpuff, 613246, G->TRUE_);
	// self.ad_part_exitfade = self.ad_part_exitbusy = ad_FALSE;
	QSETF(G->self, fld::ad_part_exitbusy, 613248, 0.0f);
	QSETF(G->self, fld::ad_part_exitfade, 613250, 0.0f);
	// if (self.ad_proj_trqty <= 1) self.ad_proj_trqty = 32;
	if (E(G->self)->ad_proj_trqty <= 1.0f)
	{
		QSETF(G->self, fld::ad_proj_trqty, 613255, 32.0f);
	}
	// if (self.ad_proj_trdist <= 1) self.ad_proj_trdist = 32;
	if (E(G->self)->ad_proj_trdist <= 1.0f)
	{
		QSETF(G->self, fld::ad_proj_trdist, 613260, 32.0f);
	}
	// if (self.ad_proj_limit > ad_PROJ_MAXLIMIT) self.ad_proj_limit = ad_PROJ_MAXLIMIT;
	if (E(G->self)->ad_proj_limit > G->FL_MONSTER_)
	{
		QSETF(G->self, fld::ad_proj_limit, 613265, G->FL_MONSTER_);
	}
	// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '3 2 7';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_proj_attqty) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_proj_attqty, 613271, glm::vec3(3.0f, 2.0f, 7.0f));
	}
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '450 0 225';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_jumpdist, 613277, glm::vec3(450.0f, 0.0f, 225.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPJUDGENEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 613282, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPJUDGEFAR;
	t1 = E(G->self)->ad_jumprange.x;
	if (E(G->self)->ad_jumprange.y <= t1)
	{
		QSETF(G->self, fld::ad_jumprange_y, 613288, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 613290, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 613292, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.75;
	QSETF(G->self, fld::ad_resist_cells, 613294, 0.75f);
	QSETF(G->self, fld::ad_resist_rockets, 613296, 0.75f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 613298, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 613300, G->TRUE_);
	// self.ad_th_checkattack = ad_JudgeCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 613302, G->ad_JudgeCheckAttack);
	// self.ad_th_stand = ad_judge_stand;
	QSETI(G->self, fld::ad_th_stand, 613304, G->ad_judge_stand);
	// self.ad_th_walk = ad_judge_walk;
	QSETI(G->self, fld::ad_th_walk, 613306, G->ad_judge_walk);
	// self.ad_th_run = ad_judge_run;
	QSETI(G->self, fld::ad_th_run, 613308, G->ad_judge_run);
	// self.ad_th_melee = ad_judge_melee;
	QSETI(G->self, fld::ad_th_melee, 613310, G->ad_judge_melee);
	// self.ad_th_charge = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_charge, 613312, G->ad_SUB_Null);
	// self.ad_th_missile = ad_judge_range;
	QSETI(G->self, fld::ad_th_missile, 613314, G->ad_judge_range);
	// self.ad_th_jump = ad_judge_jump;
	QSETI(G->self, fld::ad_th_jump, 613316, G->ad_judge_jump);
	// self.ad_th_jumpexit = ad_judge_jump6;
	QSETI(G->self, fld::ad_th_jumpexit, 613318, G->ad_judge_jump6);
	// self.ad_th_summon = ad_judge_summon;
	QSETI(G->self, fld::ad_th_summon, 613320, G->ad_judge_summon);
	// self.ad_th_pain = ad_judge_pain;
	QSETI(G->self, fld::ad_th_pain, 613322, G->ad_judge_pain);
	// self.ad_th_die = ad_judge_die;
	QSETI(G->self, fld::ad_th_die, 613324, G->ad_judge_die);
	// self.ad_classtype = ad_CT_MONJUDGE;
	QSETF(G->self, fld::ad_classtype, 613326, G->ad_CT_MONJUDGE);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	QSETF(G->self, fld::ad_classgroup, 613328, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 613330, G->TRUE_);
	// self.health = self.max_health = ad_MEGADEATH;
	QSETF(G->self, fld::max_health, 613332, G->ad_MEGADEATH);
	QSETF(G->self, fld::health, 613334, G->ad_MEGADEATH);
	// self.ad_pain_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_pain_finished, 613336, G->ad_LARGE_TIMER);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	QSETF(G->self, fld::takedamage, 613338, 0.0f);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 613340, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 613342, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	QSETF(G->self, fld::ad_reflectaxe, 613344, G->TRUE_);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[JUDGE]\b Missing targetname name!\n");
		QBUILTIN(qb::dprint, QSTR(70296, "....... Missing targetname name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_tethertarget == "") {
	if (QCPP_SEQ(E(G->self)->ad_tethertarget, QSTR(53425, "")))
	{
		// dprint("\b[JUDGE]\b Missing tether target!\n");
		QBUILTIN(qb::dprint, QSTR(70297, "....... Missing tether target!\n"));
	}
	// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0) {
	if (E(G->self)->ad_nomonstercount > 0.0f || E(G->self)->ad_delaymonstercount > 0.0f)
	{
		// if (world.ad_no_moncountdevmsg <= 0) {
		if (E(G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			// dprint("\b[JUDGE]\b ("); dprint(self.targetname);
			QBUILTIN(qb::dprint, QSTR(70298, "....... ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->targetname));
			// dprint(") - no monster count\n");
			QBUILTIN(qb::dprint, QSTR(68090, ") - no monster count\n"));
		}
		// else total_monsters = total_monsters + 1;
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
		// self.frame = 0; self.ad_exactskin = self.skin;
	}
	QSETF(G->self, fld::frame, 613380, 0.0f);
	QSETF(G->self, fld::ad_exactskin, 613383, E(G->self)->skin);
	// ad_monster_devmarker(self);
	qc::ad_monster_devmarker(G->self);
	// self.use = ad_judge_awake;
	QSETI(G->self, fld::use, 613387, G->ad_judge_awake);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:2229
void ad_monster_justice ()
{
	QCPP_ENTERF(19245, 12);
	int t0;
	// self.mdl = "progs/mon_justice.mdl";    // Justice Knight
	QSETI(G->self, fld::mdl, 613390, QSTR(70299, "progs/mon_justice.mdl"));
	// self.ad_headmdl = "progs/h_justice.mdl";   // Bloody head
	QSETI(G->self, fld::ad_headmdl, 613392, QSTR(58024, "progs/h_justice.mdl"));
	// self.ad_gib1mdl = "progs/w_justicesword.mdl";  // Broken sword
	QSETI(G->self, fld::ad_gib1mdl, 613394, QSTR(70300, "progs/w_justicesword.mdl"));
	// self.ad_gib2mdl = "progs/gib_justiceboot.mdl";  // Boot lying down
	QSETI(G->self, fld::ad_gib2mdl, 613396, QSTR(70301, "progs/gib_justiceboot.mdl"));
	// self.ad_gib3mdl = "progs/gib_justiceshould.mdl"; // Shoulder pad
	QSETI(G->self, fld::ad_gib3mdl, 613398, QSTR(70302, "progs/gib_justiceshould.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 613410, G->IID_ANTIGRAV_);
	// self.ad_idle_sound = "justice/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 613412, QSTR(70303, "justice/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("justice/smash_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(70247, "justice/smash_hit.wav"));
	// precache_sound ("justice/smash_hitheavy.wav");
	QBUILTIN(qb::precache_sound, QSTR(70251, "justice/smash_hitheavy.wav"));
	// ad_PreCache_Flame();
	qc::ad_PreCache_Flame();
	// precache_model (ad_MODEL_PROJ_JUDGER);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_JUDGER);
	// self.ad_weaponglow = "progs/s_judgemagic.spr";
	QSETI(G->self, fld::ad_weaponglow, 613423, QSTR(70304, "progs/s_judgemagic.spr"));
	// precache_model (self.ad_weaponglow);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
	// precache_sound ("justice/magic_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(70253, "justice/magic_attack.wav"));
	// precache_sound ("justice/magic_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(70252, "justice/magic_fire.wav"));
	// precache_sound ("justice/magic_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(70305, "justice/magic_hit.wav"));
	// precache_sound ("justice/flame_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(70256, "justice/flame_attack.wav"));
	// precache_sound ("justice/flame_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(70255, "justice/flame_fire.wav"));
	// precache_sound ("justice/flame_explode.wav");
	QBUILTIN(qb::precache_sound, QSTR(70254, "justice/flame_explode.wav"));
	// precache_sound ("justice/leap1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70261, "justice/leap1.wav"));
	// self.ad_sight_sound = "justice/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 613441, QSTR(70306, "justice/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_pain_sound = "justice/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 613445, QSTR(70307, "justice/pain1.wav"));
	// self.ad_death_sound = "justice/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 613447, QSTR(70308, "justice/death1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("justice/sword_draw.wav");
	QBUILTIN(qb::precache_sound, QSTR(70263, "justice/sword_draw.wav"));
	// precache_sound ("justice/sword_sheath.wav");
	QBUILTIN(qb::precache_sound, QSTR(70265, "justice/sword_sheath.wav"));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 613465, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 613467, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_JUSTICE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 613472, G->IID_ANTIGRAV_);
	}
	// if (self.health < 1) self.health = 600;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 613477, 600.0f);
	}
	// self.ad_gibhealth = -60;
	QSETF(G->self, fld::ad_gibhealth, 613479, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	QSETF(G->self, fld::ad_gibbed, 613481, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	QSETF(G->self, fld::ad_pain_flinch, 613483, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 613485, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain level
	QSETF(G->self, fld::ad_pain_timeout, 613487, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // High infighting damage
	if (E(G->self)->ad_infightextra <= 0.0f)
	{
		QSETF(G->self, fld::ad_infightextra, 613492, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE;  // Giant feet
	QSETF(G->self, fld::ad_steptype, 613494, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	QSETF(G->self, fld::ad_poisonous, 613496, 0.0f);
	// self.state = ad_JUDGE_STAND;    // Default state
	QSETF(G->self, fld::state, 613498, G->TRUE_);
	// self.ad_weaponstate = ad_JUDGE_SWSHOULDER; // Default sword position
	QSETF(G->self, fld::ad_weaponstate, 613500, G->VR_ATT_DAGGER_);
	// self.ad_attack_switch = ad_FALSE;    // Avoid idleD if patrolling
	QSETF(G->self, fld::ad_attack_switch, 613502, 0.0f);
	// self.ad_attack_active = ad_FALSE;   // Not started combat yet
	QSETF(G->self, fld::ad_attack_active, 613504, 0.0f);
	// self.ad_meleerange = ad_MONAI_CLOSEJUDGE; // swing/smash range
	QSETF(G->self, fld::ad_meleerange, 613506, G->VR_SHOVE_MINSPEED_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact sound
	QSETF(G->self, fld::ad_meleecontact, 613508, 0.0f);
	// self.ad_meleeoffset = '24 0 32';  // Arrow spawn height
	QSETV3(G->self, fld::ad_meleeoffset, 613510, glm::vec3(24.0f, 0.0f, 32.0f));
	// self.ad_attack_offset = '32 0 -16'; // Firewall ground explosion
	QSETV3(G->self, fld::ad_attack_offset, 613512, glm::vec3(32.0f, 0.0f, -16.0f));
	// self.ad_deathstring = " was cut down by The Sword of Justice\n";
	QSETI(G->self, fld::ad_deathstring, 613514, QSTR(70309, " was cut down by The Sword of Justice\n"));
	// self.ad_attack_count = self.ad_attack_timer = 0;
	QSETF(G->self, fld::ad_attack_timer, 613516, 0.0f);
	QSETF(G->self, fld::ad_attack_count, 613518, 0.0f);
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	QSETF(G->self, fld::ad_part_exitsound, 613520, G->TRUE_);
	QSETF(G->self, fld::ad_part_exitpuff, 613522, G->TRUE_);
	// self.ad_part_exitfade = self.ad_part_exitbusy = ad_FALSE;
	QSETF(G->self, fld::ad_part_exitbusy, 613524, 0.0f);
	QSETF(G->self, fld::ad_part_exitfade, 613526, 0.0f);
	// if (self.ad_proj_limit > ad_PROJ_MAXLIMIT) self.ad_proj_limit = ad_PROJ_MAXLIMIT;
	if (E(G->self)->ad_proj_limit > G->FL_MONSTER_)
	{
		QSETF(G->self, fld::ad_proj_limit, 613531, G->FL_MONSTER_);
	}
	// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '3 2 7';
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_proj_attqty) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::ad_proj_attqty, 613537, glm::vec3(3.0f, 2.0f, 7.0f));
	}
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 250';
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::ad_jumpdist, 613543, glm::vec3(500.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPJUSTICENEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 613548, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPJUSTICEFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 613554, G->VR_BUZZ_FLING_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 613556, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 613558, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 613560, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 613562, 0.0f);
	// self.ad_th_checkattack = ad_JusticeCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 613564, G->ad_JusticeCheckAttack);
	// self.ad_th_stand = ad_judge_stand;
	QSETI(G->self, fld::ad_th_stand, 613566, G->ad_judge_stand);
	// self.ad_th_walk = ad_judge_walk;
	QSETI(G->self, fld::ad_th_walk, 613568, G->ad_judge_walk);
	// self.ad_th_run = ad_judge_run;
	QSETI(G->self, fld::ad_th_run, 613570, G->ad_judge_run);
	// self.ad_th_melee = ad_judge_melee;
	QSETI(G->self, fld::ad_th_melee, 613572, G->ad_judge_melee);
	// self.ad_th_charge = ad_judge_chargeframe;
	QSETI(G->self, fld::ad_th_charge, 613574, G->ad_judge_chargeframe);
	// self.ad_th_missile = ad_judge_range;
	QSETI(G->self, fld::ad_th_missile, 613576, G->ad_judge_range);
	// self.ad_th_jump = ad_judge_jump;
	QSETI(G->self, fld::ad_th_jump, 613578, G->ad_judge_jump);
	// self.ad_th_jumpexit = ad_judge_jump6;
	QSETI(G->self, fld::ad_th_jumpexit, 613580, G->ad_judge_jump6);
	// self.ad_th_pain = ad_judge_pain;
	QSETI(G->self, fld::ad_th_pain, 613582, G->ad_judge_pain);
	// self.ad_th_die = ad_judge_die;
	QSETI(G->self, fld::ad_th_die, 613584, G->ad_judge_die);
	// self.ad_classtype = ad_CT_MONJUSTICE;
	QSETF(G->self, fld::ad_classtype, 613586, G->ad_CT_MONJUSTICE);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	QSETF(G->self, fld::ad_classgroup, 613588, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 613590, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossjudicator.qc:2357
void ad_monster_baron ()
{
	QCPP_ENTERF(19246, 1);
	// void() ad_monster_baron = { ad_monster_justice(); };
	QCPP_CALL(613594, 0, qct::ad_monster_justice);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_judge_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_sword_sound ();
	QCPP_DONEG();
}
void ad_judge_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_judge_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_judge_WaveCheck ();
}
void ad_judge_CheckTether ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_judge_CheckTether ();
}
void ad_JudgeCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_JudgeCheckAttack ();
	QCPP_DONEG();
}
void ad_justice_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_justice_create_attachment ();
	QCPP_DONEG();
}
void ad_justice_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_justice_finish_attachment ();
	QCPP_DONEG();
}
void ad_justice_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_justice_remove_attachment ();
	QCPP_DONEG();
}
void ad_justice_update_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_justice_update_attachment (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_justice_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_justice_setup_attachment ();
	QCPP_DONEG();
}
void ad_judge_standframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_standframe ();
	QCPP_DONEG();
}
void ad_judge_tauntframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_tauntframe ();
	QCPP_DONEG();
}
void ad_judge_idleCframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_idleCframe ();
	QCPP_DONEG();
}
void ad_judge_idleDframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_idleDframe ();
	QCPP_DONEG();
}
void ad_judge_walkframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_walkframe ();
	QCPP_DONEG();
}
void ad_judge_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_runframe ();
	QCPP_DONEG();
}
void ad_judge_fistframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_fistframe ();
	QCPP_DONEG();
}
void ad_judge_chargeframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_chargeframe ();
	QCPP_DONEG();
}
void ad_judge_swingframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_swingframe ();
	QCPP_DONEG();
}
void ad_judge_smashframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_smashframe ();
	QCPP_DONEG();
}
void ad_judge_firemagicA ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_firemagicA (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_judge_magicAframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_magicAframe ();
	QCPP_DONEG();
}
void ad_judge_fireflamewall ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_fireflamewall (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_judge_flamewall ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_flamewall ();
	QCPP_DONEG();
}
void ad_judge_firemagicB ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_firemagicB (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_judge_magicBframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_magicBframe ();
	QCPP_DONEG();
}
void ad_judge_fireflameline ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_fireflameline ();
	QCPP_DONEG();
}
void ad_judge_flameline ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_flameline ();
	QCPP_DONEG();
}
void ad_judge_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_JumpTouch ();
	QCPP_DONEG();
}
void ad_judge_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump1 ();
	QCPP_DONEG();
}
void ad_judge_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump2 ();
	QCPP_DONEG();
}
void ad_judge_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump3 ();
	QCPP_DONEG();
}
void ad_judge_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump4 ();
	QCPP_DONEG();
}
void ad_judge_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump5 ();
	QCPP_DONEG();
}
void ad_judge_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump6 ();
	QCPP_DONEG();
}
void ad_judge_jump7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump7 ();
	QCPP_DONEG();
}
void ad_judge_jump ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_jump ();
	QCPP_DONEG();
}
void ad_judge_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_stand ();
	QCPP_DONEG();
}
void ad_judge_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_walk ();
	QCPP_DONEG();
}
void ad_judge_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_run ();
	QCPP_DONEG();
}
void ad_judge_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_melee ();
	QCPP_DONEG();
}
void ad_judge_range ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_range ();
	QCPP_DONEG();
}
void ad_judge_finishsword ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_finishsword ();
	QCPP_DONEG();
}
void ad_judge_movesword ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_movesword ();
	QCPP_DONEG();
}
void ad_judge_checksword ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_checksword (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_Spawn_judgeMinFX ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spawn_judgeMinFX ();
	QCPP_DONEG();
}
void ad_Fire_judgePlasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_judgePlasma ();
	QCPP_DONEG();
}
void ad_Spawn_judgeMin ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spawn_judgeMin ();
	QCPP_DONEG();
}
void ad_Setup_judgeMin ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_judgeMin ();
	QCPP_DONEG();
}
void ad_judge_summonframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_summonframe ();
	QCPP_DONEG();
}
void ad_judge_summon ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_summon ();
	QCPP_DONEG();
}
void ad_judge_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_painA1 ();
	QCPP_DONEG();
}
void ad_judge_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_painA2 ();
	QCPP_DONEG();
}
void ad_judge_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_painA3 ();
	QCPP_DONEG();
}
void ad_judge_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_painA4 ();
	QCPP_DONEG();
}
void ad_judge_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_judge_dieA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA1 ();
	QCPP_DONEG();
}
void ad_judge_dieA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA2 ();
	QCPP_DONEG();
}
void ad_judge_dieA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA3 ();
	QCPP_DONEG();
}
void ad_judge_dieA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA4 ();
	QCPP_DONEG();
}
void ad_judge_dieA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA5 ();
	QCPP_DONEG();
}
void ad_judge_dieA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA6 ();
	QCPP_DONEG();
}
void ad_judge_dieA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA7 ();
	QCPP_DONEG();
}
void ad_judge_dieA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA8 ();
	QCPP_DONEG();
}
void ad_judge_dieA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA9 ();
	QCPP_DONEG();
}
void ad_judge_dieA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieA10 ();
	QCPP_DONEG();
}
void ad_judge_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB1 ();
	QCPP_DONEG();
}
void ad_judge_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB2 ();
	QCPP_DONEG();
}
void ad_judge_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB3 ();
	QCPP_DONEG();
}
void ad_judge_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB4 ();
	QCPP_DONEG();
}
void ad_judge_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB5 ();
	QCPP_DONEG();
}
void ad_judge_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB6 ();
	QCPP_DONEG();
}
void ad_judge_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB7 ();
	QCPP_DONEG();
}
void ad_judge_dieB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB8 ();
	QCPP_DONEG();
}
void ad_judge_dieB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_dieB9 ();
	QCPP_DONEG();
}
void ad_judge_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_die ();
	QCPP_DONEG();
}
void ad_judge_minionsetup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_judge_minionsetup ();
}
void ad_judge_spawntether ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_spawntether ();
	QCPP_DONEG();
}
void ad_judge_readyframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_readyframe ();
	QCPP_DONEG();
}
void ad_judge_awake ()
{
	float *const qg = qcvm->globals;
	qc::ad_judge_awake ();
	QCPP_DONEG();
}
void ad_monster_judicator ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_judicator ();
	QCPP_DONEG();
}
void ad_monster_justice ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_justice ();
	QCPP_DONEG();
}
void ad_monster_baron ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_baron ();
	QCPP_DONEG();
}
} // namespace qct
