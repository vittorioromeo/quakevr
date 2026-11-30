// ad_mon_bossnour.cpp -- the game code of QuakeC's ad/ad_mon_bossnour.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossnour.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon.h"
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
constexpr int ad_attack_state = 3032;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_finished = 3034;
constexpr int ad_walkframe = 3033;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int mdl = 496;
constexpr int alpha = 662;
constexpr int state = 529;
constexpr int effects = 32;
constexpr int ad_pain_finished = 3035;
constexpr int ad_attack_elev = 3400;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int skin = 31;
constexpr int angles = 19;
constexpr int lip = 528;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int pos1 = 530;
constexpr int aflag = 517;
constexpr int ad_bossminchain = 3578;
constexpr int cnt = 519;
constexpr int pos2_z = 535;
constexpr int origin = 10;
constexpr int max_health = 79;
constexpr int deadflag = 61;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int flags = 76;
constexpr int ad_entchain = 3703;
constexpr int ad_movelast = 3315;
constexpr int height = 536;
constexpr int takedamage = 59;
constexpr int movedir = 96;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int use = 43;
constexpr int ad_noinfighting = 3530;
constexpr int yaw_speed = 86;
constexpr int ad_attack_summon = 3420;
constexpr int ad_tetherrange = 3846;
constexpr int ad_bossminbase = 3579;
constexpr int ad_bossminrnd = 3580;
constexpr int targetname = 91;
constexpr int ad_movetarget2 = 3313;
constexpr int ad_movetarget = 3064;
constexpr int ad_delaymonstercount = 3532;
constexpr int ad_nomonstercount = 3531;
constexpr int ad_liquidcheck = 3396;
constexpr int ad_liquidbase = 3395;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int ad_bosswavetotal = 3574;
constexpr int ad_bosswaveqty = 3575;
constexpr int message = 99;
constexpr int ad_message2 = 3217;
constexpr int ad_deathtarget = 3524;
constexpr int ad_target2 = 3220;
constexpr int target = 90;
constexpr int ad_pausetime = 3063;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_infightextra = 3529;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_death_dmg = 3499;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_attack_chance = 3421;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_resist_cells = 3624;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_slide = 3386;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_summon = 3394;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_bossflag = 3374;
constexpr int ad_reflectaxe = 3410;
constexpr int ad_exactskin = 3383;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int checkclient = 16;
constexpr int vectoyaw = 12;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossnour.qc:60
float ad_nour_FindTarget ()
{
	QCPP_ENTERF(19247, 3);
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
	QSETI(G->self, fld::enemy, 613629, ad_client);
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 613632, E(G->self)->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	QSETI(G->self, fld::goalentity, 613635, E(G->self)->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 613642, F(OFS_RETURN));
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossnour.qc:97
void ad_nour_WaveSetupHP ()
{
	QCPP_ENTERF(19248, 4);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (E(G->self)->ad_bosswave >= E(G->self)->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		QSETF(G->self, fld::health, 613650, E(G->self)->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		QSETF(G->self, fld::ad_bosswavetrig, 613652, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (E(G->self)->ad_bosswavetotal - E(G->self)->ad_bosswave) + 1.0f;
		t0 = t0 * E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::health, 613661, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = E(G->self)->health - E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::ad_bosswavetrig, 613666, t0);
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

// ad/ad_mon_bossnour.qc:123
float ad_nour_WaveCheck ()
{
	QCPP_ENTERF(19249, 3);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		QSETI(G->self, fld::noise, 613703, QSTR(53425, ""));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			QSETI(G->self, fld::noise, 613709, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			QSETI(G->self, fld::noise, 613716, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			QSETI(G->self, fld::noise, 613723, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			QSETI(G->self, fld::noise, 613730, E(G->self)->noise4);
			break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise)), G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		QSETF(G->self, fld::ad_bosswave, 613740, E(G->self)->ad_bosswave + 1.0f);
		// ad_nour_WaveSetupHP();
		qc::ad_nour_WaveSetupHP();
		// self.style = ad_NOUR_PHASE3; // Summon mode
		QSETF(G->self, fld::style, 613743, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bossnour.qc:149
float ad_nour_CheckTether ()
{
	QCPP_ENTERF(19250, 3);
	float ad_currentdist, t0;
	// if (!(self.spawnflags & ad_MON_NOUR_BOSS)) return ad_FALSE;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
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

// ad/ad_mon_bossnour.qc:171
void ad_NourCheckAttack ()
{
	QCPP_ENTERF(19251, 4);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = QI(qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f);
		if (t0)
		{
			// self.enemy = self.ad_enemytarget;
			t1 = QCPP_ADDRESS(G->self, fld::enemy, 613784);
			QCPP_STOREP(t1, E(G->self)->ad_enemytarget);
		}
		// if (self.ad_enemydist < ad_MONAI_MELEENOUR) {
	}
	if (E(G->self)->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 613789, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (self.ad_enemydist < ad_MONAI_CLOSENOUR || self.ad_attack_chance > random()) {
		t0 = QI(E(G->self)->ad_enemydist < G->GH_HOLD_SPEED_);
		if (!t0)
		{
			t1 = QI(E(G->self)->ad_attack_chance);
			t1 = QI(QF(t1) > qbi::random());
		}
		if (QF(t0) || QF(t1))
		{
			// self.ad_attack_speed = (4 - ad_skill) * 0.75;
			QSETF(G->self, fld::ad_attack_speed, 613805, (4.0f - G->ad_skill) * 0.75f);
			// self.ad_attack_finished = time + self.ad_attack_speed + random();
			t0 = QI(G->time + E(G->self)->ad_attack_speed);
			t0 = QI(QF(t0) + qbi::random());
			QSETF(G->self, fld::ad_attack_finished, 613811, QF(t0));
			// self.ad_attack_state = ad_AS_MELEE;
			QSETF(G->self, fld::ad_attack_state, 613813, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_speed = (4 - ad_skill) * 1;
		QSETF(G->self, fld::ad_attack_speed, 613817, 4.0f - G->ad_skill);
		// self.ad_attack_finished = time + self.ad_attack_speed + random();
		t0 = QI(G->time + E(G->self)->ad_attack_speed);
		t0 = QI(QF(t0) + qbi::random());
		QSETF(G->self, fld::ad_attack_finished, 613823, QF(t0));
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 613825, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s613840;
		QSETF(G->self, fld::ad_attack_state, 613835, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 613838, G->VR_ATT_DAGGER_);
	// };
s613840:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:225
void ad_nour_stand1 ()
{
	QCPP_ENTERF(19252, 2);
	// void() ad_nour_stand1 =[ $idle1, ad_nour_stand2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_nour_stand2);
	QCPP_CALL(613842, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(613843, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:226
void ad_nour_stand2 ()
{
	QCPP_ENTERF(19253, 2);
	// void() ad_nour_stand2 =[ $idle2, ad_nour_stand3] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_nour_stand3);
	QCPP_CALL(613846, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:227
void ad_nour_stand3 ()
{
	QCPP_ENTERF(19254, 2);
	// void() ad_nour_stand3 =[ $idle3, ad_nour_stand4] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_nour_stand4);
	QCPP_CALL(613849, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:228
void ad_nour_stand4 ()
{
	QCPP_ENTERF(19255, 2);
	// void() ad_nour_stand4 =[ $idle4, ad_nour_stand5] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_nour_stand5);
	QCPP_CALL(613852, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:229
void ad_nour_stand5 ()
{
	QCPP_ENTERF(19256, 2);
	// void() ad_nour_stand5 =[ $idle5, ad_nour_stand6] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_nour_stand6);
	QCPP_CALL(613855, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:230
void ad_nour_stand6 ()
{
	QCPP_ENTERF(19257, 2);
	// void() ad_nour_stand6 =[ $idle6, ad_nour_stand7] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_nour_stand7);
	QCPP_CALL(613858, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:231
void ad_nour_stand7 ()
{
	QCPP_ENTERF(19258, 2);
	// void() ad_nour_stand7 =[ $idle7, ad_nour_stand8] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_nour_stand8);
	QCPP_CALL(613861, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:232
void ad_nour_stand8 ()
{
	QCPP_ENTERF(19259, 2);
	// void() ad_nour_stand8 =[ $idle8, ad_nour_stand9] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_nour_stand9);
	QCPP_CALL(613864, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:233
void ad_nour_stand9 ()
{
	QCPP_ENTERF(19260, 2);
	// void() ad_nour_stand9 =[ $idle9, ad_nour_stand10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_nour_stand10);
	QCPP_CALL(613867, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:234
void ad_nour_stand10 ()
{
	QCPP_ENTERF(19261, 2);
	// void() ad_nour_stand10 =[ $idle10, ad_nour_stand11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_nour_stand11);
	QCPP_CALL(613870, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:235
void ad_nour_stand11 ()
{
	QCPP_ENTERF(19262, 2);
	// void() ad_nour_stand11 =[ $idle11, ad_nour_stand1] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_nour_stand1);
	QCPP_CALL(613873, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:238
void ad_nour_walk1 ()
{
	QCPP_ENTERF(19263, 2);
	// void() ad_nour_walk1 =[ $idle1, ad_nour_walk2] {ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(0.0f, G->ad_nour_walk2);
	QCPP_CALL(613876, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613878, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:239
void ad_nour_walk2 ()
{
	QCPP_ENTERF(19264, 3);
	// void() ad_nour_walk2 =[ $idle2, ad_nour_walk3] {ad_ai_walk(8);};
	QCPP_STATE(1.0f, G->ad_nour_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613882, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:240
void ad_nour_walk3 ()
{
	QCPP_ENTERF(19265, 3);
	// void() ad_nour_walk3 =[ $idle3, ad_nour_walk4] {ad_ai_walk(8);};
	QCPP_STATE(2.0f, G->ad_nour_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613886, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:241
void ad_nour_walk4 ()
{
	QCPP_ENTERF(19266, 3);
	// void() ad_nour_walk4 =[ $idle4, ad_nour_walk5] {ad_ai_walk(8);};
	QCPP_STATE(3.0f, G->ad_nour_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613890, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:242
void ad_nour_walk5 ()
{
	QCPP_ENTERF(19267, 3);
	// void() ad_nour_walk5 =[ $idle5, ad_nour_walk6] {ad_ai_walk(8);};
	QCPP_STATE(4.0f, G->ad_nour_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613894, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:243
void ad_nour_walk6 ()
{
	QCPP_ENTERF(19268, 3);
	// void() ad_nour_walk6 =[ $idle6, ad_nour_walk7] {ad_ai_walk(8);};
	QCPP_STATE(5.0f, G->ad_nour_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613898, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:244
void ad_nour_walk7 ()
{
	QCPP_ENTERF(19269, 3);
	// void() ad_nour_walk7 =[ $idle7, ad_nour_walk8] {ad_ai_walk(8);};
	QCPP_STATE(6.0f, G->ad_nour_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613902, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:245
void ad_nour_walk8 ()
{
	QCPP_ENTERF(19270, 3);
	// void() ad_nour_walk8 =[ $idle8, ad_nour_walk9] {ad_ai_walk(8);};
	QCPP_STATE(7.0f, G->ad_nour_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613906, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:246
void ad_nour_walk9 ()
{
	QCPP_ENTERF(19271, 3);
	// void() ad_nour_walk9 =[ $idle9, ad_nour_walk10] {ad_ai_walk(8);};
	QCPP_STATE(8.0f, G->ad_nour_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613910, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:247
void ad_nour_walk10 ()
{
	QCPP_ENTERF(19272, 3);
	// void() ad_nour_walk10 =[ $idle10, ad_nour_walk11] {ad_ai_walk(8);};
	QCPP_STATE(9.0f, G->ad_nour_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613914, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:248
void ad_nour_walk11 ()
{
	QCPP_ENTERF(19273, 3);
	// void() ad_nour_walk11 =[ $idle11, ad_nour_walk1] {ad_ai_walk(8);};
	QCPP_STATE(10.0f, G->ad_nour_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613918, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:252
void ad_nour_slideframe ()
{
	QCPP_ENTERF(19274, 4);
	float t0;
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.style != ad_NOUR_PHASE2) return;
		if (E(G->self)->style != G->VR_ATT_DAGGER_)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_nour_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_nour_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// if (self.health < 1) return;
	}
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
	QSETF(G->self, fld::ad_walkframe, 613944, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 10) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 10.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 613949, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 613952, G->time + 0.100000001f);
	// self.think = ad_nour_slideframe;
	QSETI(G->self, fld::think, 613954, G->ad_nour_slideframe);
	// self.frame = $idle1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 613957, E(G->self)->ad_walkframe);
	// self.ideal_yaw = vectoyaw(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 613963, F(OFS_RETURN));
	// if (ad_nour_CheckTether()) ad_ai_run(0);
	t0 = qc::ad_nour_CheckTether() != 0.0f;
	if (QI(t0))
	{
		qc::ad_ai_run(0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(8);
	qc::ad_ai_run(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:281
void ad_nour_slide1 ()
{
	QCPP_ENTERF(19275, 3);
	// void() ad_nour_slide1 = {self.ad_walkframe = 0; ad_nour_slideframe();};
	QSETF(G->self, fld::ad_walkframe, 613974, 0.0f);
	qc::ad_nour_slideframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:287
void ad_nour_runframe ()
{
	QCPP_ENTERF(19276, 4);
	float t0;
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.style != ad_NOUR_PHASE2) return;
		if (E(G->self)->style != G->VR_ATT_DAGGER_)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_nour_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_nour_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			QCPP_LEAVE(); return;
		}
		// if (self.health < 1) return;
	}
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
	QSETF(G->self, fld::ad_walkframe, 614002, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 12) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 12.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 614007, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 614010, G->time + 0.100000001f);
	// self.think = ad_nour_runframe;
	QSETI(G->self, fld::think, 614012, G->ad_nour_runframe);
	// self.frame = $fly1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 614016, 11.0f + E(G->self)->ad_walkframe);
	// self.ideal_yaw = vectoyaw(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 614022, F(OFS_RETURN));
	// if (ad_nour_CheckTether()) ad_ai_run(0);
	t0 = qc::ad_nour_CheckTether() != 0.0f;
	if (QI(t0))
	{
		qc::ad_ai_run(0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(16);
	qc::ad_ai_run(16.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:315
void ad_nour_run1 ()
{
	QCPP_ENTERF(19277, 3);
	// void() ad_nour_run1 = {self.ad_walkframe = 0; ad_nour_runframe();};
	QSETF(G->self, fld::ad_walkframe, 614033, 0.0f);
	qc::ad_nour_runframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:321
void ad_nour_create_attachment ()
{
	QCPP_ENTERF(19278, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 614040, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 614043, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 614046, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_NOUR2B;
		QSETI(E(G->self)->ad_attachment, fld::mdl, 614049, G->ad_MODEL_PROJ_NOUR2B);
		// self.ad_attachment.alpha = 0.85;
		QSETF(E(G->self)->ad_attachment, fld::alpha, 614052, 0.850000024f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:334
void ad_nour_finish_attachment ()
{
	QCPP_ENTERF(19279, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 614061, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:343
void ad_nour_remove_attachment ()
{
	QCPP_ENTERF(19280, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 614067, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 614071, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:355
void ad_nour_spike (glm::vec3 ad_offset)
{
	QCPP_ENTERF(19281, 2);
	glm::vec3 ad_dtarget, ad_starget, ad_ftarget, ad_sorg, ad_forg, ad_dir, v0;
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
	QSETF(G->self, fld::effects, 614083, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_NOURSPIKE + (ad_skill * ad_SPEED_NOURSKILL);
	QSETF(G->self, fld::ad_attack_speed, 614087, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_dtarget = ad_SUB_orgEnemyTarget() - self.origin;
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dtarget = QV(OFS_RETURN) - E(G->self)->origin;
	// ad_dtarget = vectoangles(ad_dtarget);
	ad_dtarget = QBUILTINV(qb::vectoangles, ad_dtarget);
	// makevectors (ad_dtarget);
	QBUILTIN(qb::makevectors, ad_dtarget);
	// ad_starget = self.origin + v_forward * 16 + v_up * ad_offset_z;
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	ad_starget = v0 + (G->v_up * ad_offset.z);
	// ad_ftarget = ad_SUB_orgEnemyTarget() + '0 0 16';
	ad_ftarget = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 16.0f);
	// ad_sorg = ad_starget + v_right * ad_offset_x;
	ad_sorg = ad_starget + (G->v_right * ad_offset.x);
	// ad_forg = ad_ftarget + v_right * ad_offset_x;
	ad_forg = ad_ftarget + (G->v_right * ad_offset.x);
	// ad_dir = normalize(ad_forg - ad_sorg);
	ad_dir = qbi::normalize(ad_forg - ad_sorg);
	// ad_launch_projectile (ad_sorg, ad_dir, ad_CT_PROJ_NOUR1, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_sorg, ad_dir, G->ad_CT_PROJ_NOUR1, E(G->self)->ad_attack_speed);
	// ad_sorg = ad_starget - v_right * ad_offset_x;
	ad_sorg = ad_starget - (G->v_right * ad_offset.x);
	// ad_forg = ad_ftarget - v_right * ad_offset_x;
	ad_forg = ad_ftarget - (G->v_right * ad_offset.x);
	// ad_dir = normalize(ad_forg - ad_sorg);
	ad_dir = qbi::normalize(ad_forg - ad_sorg);
	// ad_launch_projectile (ad_sorg, ad_dir, ad_CT_PROJ_NOUR1, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_sorg, ad_dir, G->ad_CT_PROJ_NOUR1, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:387
void ad_nour_atta1 ()
{
	QCPP_ENTERF(19282, 2);
	// void() ad_nour_atta1 =[ $shota1, ad_nour_atta2] {ad_ai_face();
	QCPP_STATE(48.0f, G->ad_nour_atta2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 614133, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "nour/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(70310, "nour/attack1.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:391
void ad_nour_atta2 ()
{
	QCPP_ENTERF(19283, 2);
	// void() ad_nour_atta2 =[ $shota2, ad_nour_atta3] {ad_ai_face();};
	QCPP_STATE(49.0f, G->ad_nour_atta3);
	QCPP_CALL(614143, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:392
void ad_nour_atta3 ()
{
	QCPP_ENTERF(19284, 2);
	// void() ad_nour_atta3 =[ $shota3, ad_nour_atta4] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_nour_atta4);
	QCPP_CALL(614146, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:393
void ad_nour_atta4 ()
{
	QCPP_ENTERF(19285, 3);
	// void() ad_nour_atta4 =[ $shota4, ad_nour_atta5] {ad_nour_spike('24,0,16');};
	QCPP_STATE(51.0f, G->ad_nour_atta5);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	QCPP_CALL(614150, 1, qct::ad_nour_spike);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:394
void ad_nour_atta5 ()
{
	QCPP_ENTERF(19286, 3);
	// void() ad_nour_atta5 =[ $shota5, ad_nour_atta6] {ad_nour_spike('20 0 8');};
	QCPP_STATE(52.0f, G->ad_nour_atta6);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 0.0f, 8.0f));
	QCPP_CALL(614154, 1, qct::ad_nour_spike);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:395
void ad_nour_atta6 ()
{
	QCPP_ENTERF(19287, 3);
	// void() ad_nour_atta6 =[ $shota6, ad_nour_atta7] {ad_nour_spike('16 0 0');};
	QCPP_STATE(53.0f, G->ad_nour_atta7);
	QSETV(OFS_PARM0, glm::vec3(16.0f, 0.0f, 0.0f));
	QCPP_CALL(614158, 1, qct::ad_nour_spike);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:396
void ad_nour_atta7 ()
{
	QCPP_ENTERF(19288, 3);
	// void() ad_nour_atta7 =[ $shota7, ad_nour_atta8] {ad_nour_spike('12 0 -8');};
	QCPP_STATE(54.0f, G->ad_nour_atta8);
	QSETV(OFS_PARM0, glm::vec3(12.0f, 0.0f, -8.0f));
	QCPP_CALL(614162, 1, qct::ad_nour_spike);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:397
void ad_nour_atta8 ()
{
	QCPP_ENTERF(19289, 3);
	// void() ad_nour_atta8 =[ $shota8, ad_nour_atta9] {ad_nour_spike('8 0 -16');};
	QCPP_STATE(55.0f, G->ad_nour_atta9);
	QSETV(OFS_PARM0, glm::vec3(8.0f, 0.0f, -16.0f));
	QCPP_CALL(614166, 1, qct::ad_nour_spike);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:398
void ad_nour_atta9 ()
{
	QCPP_ENTERF(19290, 2);
	// void() ad_nour_atta9 =[ $shota9, ad_nour_atta10] {};
	QCPP_STATE(56.0f, G->ad_nour_atta10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:399
void ad_nour_atta10 ()
{
	QCPP_ENTERF(19291, 2);
	// void() ad_nour_atta10 =[ $shota10, ad_nour_atta11] {};
	QCPP_STATE(57.0f, G->ad_nour_atta11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:400
void ad_nour_atta11 ()
{
	QCPP_ENTERF(19292, 2);
	// void() ad_nour_atta11 =[ $shota11, ad_nour_run1] {};
	QCPP_STATE(58.0f, G->ad_nour_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:406
void ad_Fire_NourBomb (glm::vec3 ad_bombofs)
{
	QCPP_ENTERF(19293, 1);
	glm::vec3 ad_org, ad_torg, ad_ang, ad_dir, ad_avel, v0;
	// ad_nour_finish_attachment();
	qc::ad_nour_finish_attachment();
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
	QSETF(G->self, fld::effects, 614184, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "nour/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(70310, "nour/attack1.wav"), 1.0f, G->TRUE_);
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_bombofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_bombofs);
	// ad_torg = ad_SUB_orgEnemyTarget();
	ad_torg = qc::ad_SUB_orgEnemyTarget();
	// self.ad_attack_speed = ad_SPEED_NOURBOMB;
	QSETF(G->self, fld::ad_attack_speed, 614201, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, ad_org, ad_torg, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, ad_org, ad_torg, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 614208, F(OFS_RETURN));
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
	// ad_ang_x = -self.ad_attack_elev;
	ad_ang.x = 0.0f - E(G->self)->ad_attack_elev;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * E(G->self)->ad_attack_speed;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_NOUR2);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_NOUR2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:436
void ad_Setup_NourBomb (glm::vec3 ad_bombofs, float ad_bombframe)
{
	QCPP_ENTERF(19294, 3);
	float t0;
	int t1, t2;
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_nour_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_nour_create_attachment();
	}
	// if (ad_bombframe == 0) {
	if (ad_bombframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 614240, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 614254, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 614257, 0.0f);
		// self.ad_attachment.skin = 0;
		QSETF(E(G->self)->ad_attachment, fld::skin, 614260, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "nour/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70317, "nour/attack2.wav"), 1.0f, G->TRUE_);
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_bombofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_bombofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 614280, E(G->self)->angles);
	// self.ad_attachment.angles_x = random()*360;
	t0 = QF(E(G->self)->ad_attachment);
	t1 = QI(qbi::random() * 360.0f);
	QSETF(QI(t0), fld::angles, 614285, QF(t1));
	// self.ad_attachment.frame = ad_bombframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 614288, ad_bombframe);
	// ad_particle_explode(self.ad_attachment.origin, 10+random()*10, 0.5+random(), ad_PARTICLE_BURST_YELLOW, 0);
	t0 = QF(E(G->self)->ad_attachment);
	t1 = QI(qbi::random() * 10.0f);
	t1 = QI(10.0f + QF(t1));
	t2 = QI(0.5f + qbi::random());
	qc::ad_particle_explode(E(QI(t0))->origin, QF(t1), QF(t2), G->TRUE_, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:471
void ad_nour_attb1 ()
{
	QCPP_ENTERF(19295, 2);
	// void() ad_nour_attb1 =[ $shotb1, ad_nour_attb2] {ad_ai_face();
	QCPP_STATE(59.0f, G->ad_nour_attb2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1.5;
	QSETF(G->self, fld::ad_pain_finished, 614306, G->time + 1.5f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:474
void ad_nour_attb2 ()
{
	QCPP_ENTERF(19296, 2);
	// void() ad_nour_attb2 =[ $shotb2, ad_nour_attb3] {ad_ai_face();};
	QCPP_STATE(60.0f, G->ad_nour_attb3);
	QCPP_CALL(614310, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:475
void ad_nour_attb3 ()
{
	QCPP_ENTERF(19297, 2);
	// void() ad_nour_attb3 =[ $shotb3, ad_nour_attb4] {ad_ai_face();};
	QCPP_STATE(61.0f, G->ad_nour_attb4);
	QCPP_CALL(614313, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:476
void ad_nour_attb4 ()
{
	QCPP_ENTERF(19298, 2);
	// void() ad_nour_attb4 =[ $shotb4, ad_nour_attb5] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_nour_attb5);
	QCPP_CALL(614316, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:477
void ad_nour_attb5 ()
{
	QCPP_ENTERF(19299, 4);
	// void() ad_nour_attb5 =[ $shotb5, ad_nour_attb6] {ad_Setup_NourBomb('24 0 0',0);};
	QCPP_STATE(63.0f, G->ad_nour_attb6);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(614321, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:478
void ad_nour_attb6 ()
{
	QCPP_ENTERF(19300, 4);
	// void() ad_nour_attb6 =[ $shotb6, ad_nour_attb7] {ad_Setup_NourBomb('24 0 -2',1);};
	QCPP_STATE(64.0f, G->ad_nour_attb7);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -2.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(614326, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:479
void ad_nour_attb7 ()
{
	QCPP_ENTERF(19301, 4);
	// void() ad_nour_attb7 =[ $shotb7, ad_nour_attb8] {ad_Setup_NourBomb('24 0 -4',2);};
	QCPP_STATE(65.0f, G->ad_nour_attb8);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -4.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(614331, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:480
void ad_nour_attb8 ()
{
	QCPP_ENTERF(19302, 4);
	// void() ad_nour_attb8 =[ $shotb8, ad_nour_attb9] {ad_Setup_NourBomb('24 0 -8',3);};
	QCPP_STATE(66.0f, G->ad_nour_attb9);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -8.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(614336, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:481
void ad_nour_attb9 ()
{
	QCPP_ENTERF(19303, 4);
	// void() ad_nour_attb9 =[ $shotb9, ad_nour_attb10] {ad_Setup_NourBomb('24 0 -12',4);};
	QCPP_STATE(67.0f, G->ad_nour_attb10);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(614341, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:482
void ad_nour_attb10 ()
{
	QCPP_ENTERF(19304, 4);
	// void() ad_nour_attb10 =[ $shotb10, ad_nour_attb11] {ad_Setup_NourBomb('24 0 -16',5);};
	QCPP_STATE(68.0f, G->ad_nour_attb11);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -16.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(614346, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:483
void ad_nour_attb11 ()
{
	QCPP_ENTERF(19305, 4);
	// void() ad_nour_attb11 =[ $shotb11, ad_nour_attb12] {ad_Setup_NourBomb('24 0 -12',6);};
	QCPP_STATE(69.0f, G->ad_nour_attb12);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(614351, 2, qct::ad_Setup_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:484
void ad_nour_attb12 ()
{
	QCPP_ENTERF(19306, 3);
	// void() ad_nour_attb12 =[ $shotb12, ad_nour_attb13] {ad_Fire_NourBomb('24 0 -12');};
	QCPP_STATE(70.0f, G->ad_nour_attb13);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	QCPP_CALL(614355, 1, qct::ad_Fire_NourBomb);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:485
void ad_nour_attb13 ()
{
	QCPP_ENTERF(19307, 2);
	// void() ad_nour_attb13 =[ $shotb13, ad_nour_attb14] {};
	QCPP_STATE(71.0f, G->ad_nour_attb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:486
void ad_nour_attb14 ()
{
	QCPP_ENTERF(19308, 2);
	// void() ad_nour_attb14 =[ $shotb14, ad_nour_attb15] {};
	QCPP_STATE(72.0f, G->ad_nour_attb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:487
void ad_nour_attb15 ()
{
	QCPP_ENTERF(19309, 2);
	// void() ad_nour_attb15 =[ $shotb15, ad_nour_attb16] {};
	QCPP_STATE(73.0f, G->ad_nour_attb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:488
void ad_nour_attb16 ()
{
	QCPP_ENTERF(19310, 2);
	// void() ad_nour_attb16 =[ $shotb16, ad_nour_attb17] {ad_ai_face();};
	QCPP_STATE(74.0f, G->ad_nour_attb17);
	QCPP_CALL(614364, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:489
void ad_nour_attb17 ()
{
	QCPP_ENTERF(19311, 2);
	// void() ad_nour_attb17 =[ $shotb17, ad_nour_run1] {ad_ai_face();};
	QCPP_STATE(75.0f, G->ad_nour_run1);
	QCPP_CALL(614367, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:495
void ad_Spawn_NourFog ()
{
	QCPP_ENTERF(19312, 1);
	float t0;
	// self.lip = random() * 5;
	t0 = qbi::random() * 5.0f;
	QSETF(G->self, fld::lip, 614371, t0);
	// if (self.lip < 1) self.noise = "misc/r_tele1.wav";
	if (E(G->self)->lip < 1.0f)
	{
		QSETI(G->self, fld::noise, 614376, QSTR(56854, "misc/r_tele1.wav"));
		// else if (self.lip < 2) self.noise = "misc/r_tele2.wav";
	}
	else if (E(G->self)->lip < 2.0f)
	{
		QSETI(G->self, fld::noise, 614382, QSTR(56855, "misc/r_tele2.wav"));
		// else if (self.lip < 3) self.noise = "misc/r_tele3.wav";
	}
	else if (E(G->self)->lip < 3.0f)
	{
		QSETI(G->self, fld::noise, 614388, QSTR(56856, "misc/r_tele3.wav"));
		// else if (self.lip < 4) self.noise = "misc/r_tele4.wav";
	}
	else if (E(G->self)->lip < 4.0f)
	{
		QSETI(G->self, fld::noise, 614394, QSTR(53948, "misc/r_tele4.wav"));
		// else self.noise = "misc/r_tele5.wav";
	}
	else
	{
		QSETI(G->self, fld::noise, 614397, QSTR(56857, "misc/r_tele5.wav"));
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

// ad/ad_mon_bossnour.qc:517
void ad_Fire_NourPlasma (glm::vec3 ad_minofs)
{
	QCPP_ENTERF(19313, 2);
	glm::vec3 ad_org, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_minofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_minofs);
	// self.pos2 = ad_vecrand(0,50,ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
	QSETV3(G->self, fld::pos2, 614431, QV(OFS_RETURN));
	// self.ad_pos3 = normalize(self.pos2);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos2));
	QSETV3(G->self, fld::ad_pos3, 614435, QV(OFS_RETURN));
	// ad_launch_plasma(ad_org, self.ad_pos3, ad_CT_SUMMONLIGHT, ad_SPEED_REFLECTION);
	qc::ad_launch_plasma(ad_org, E(G->self)->ad_pos3, G->ad_CT_SUMMONLIGHT, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:529
void ad_Spawn_NourMin (glm::vec3 ad_minofs)
{
	QCPP_ENTERF(19314, 1);
	float t0, t2;
	int t1;
	glm::vec3 v0;
	// ad_nour_finish_attachment();
	qc::ad_nour_finish_attachment();
	// ad_Fire_NourPlasma(ad_minofs);
	qc::ad_Fire_NourPlasma(ad_minofs);
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 614447, E(G->self)->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// self.ad_bossminchain.think = ad_Spawn_NourFog;
		QSETI(E(G->self)->ad_bossminchain, fld::think, 614453, G->ad_Spawn_NourFog);
		// self.ad_bossminchain.nextthink = time + 0.01 + random()*0.3;
		t0 = QF(E(G->self)->ad_bossminchain);
		t1 = QI(G->time + 0.00999999978f);
		t2 = qbi::random() * 0.300000012f;
		t1 = QI(QF(t1) + t2);
		QSETF(QI(t0), fld::nextthink, 614460, QF(t1));
		// self.pos1 = self.ad_bossminchain.origin;
		v0 = E(E(G->self)->ad_bossminchain)->origin;
		QSETV3(G->self, fld::pos1, 614464, v0);
		// self.aflag = ad_find_minionspace(self.pos1);
		F(OFS_RETURN) = qc::ad_find_minionspace(E(G->self)->pos1);
		QSETF(G->self, fld::aflag, 614468, F(OFS_RETURN));
		// if (self.aflag == ad_TRUE) {
		if (E(G->self)->aflag == G->TRUE_)
		{
			// if (random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// ad_minion_wizard(self.pos1, self.enemy, ad_MON_WIZARD_ABOVE);
				qc::ad_minion_wizard(E(G->self)->pos1, QI(QF(E(G->self)->enemy)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// else ad_minion_wizard(self.pos1, self.enemy, 0);
			}
			else
			{
				qc::ad_minion_wizard(E(G->self)->pos1, QI(QF(E(G->self)->enemy)), 0.0f);
				// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
			}
		}
		QSETI(G->self, fld::ad_bossminchain, 614487, E(E(G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		QSETF(G->self, fld::lip, 614491, E(G->self)->lip - 1.0f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:558
void ad_Setup_NourMin (glm::vec3 ad_minofs, float ad_minframe)
{
	QCPP_ENTERF(19315, 2);
	int t3, t4;
	glm::vec3 ad_org, v0;
	// if (!self.ad_attachment) ad_nour_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_nour_create_attachment();
	}
	// if (ad_minframe == 0) {
	if (ad_minframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 614501, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 614515, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 614518, 0.0f);
		// self.ad_attachment.skin = 1;
		QSETF(E(G->self)->ad_attachment, fld::skin, 614521, 1.0f);
		// sound (self, ad_CHAN_WEAPON, "nour/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70317, "nour/attack2.wav"), 1.0f, G->TRUE_);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_minofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_minofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 614540, E(G->self)->angles);
	// self.ad_attachment.angles_x = random()*360;
	t3 = E(G->self)->ad_attachment;
	t4 = QI(qbi::random() * 360.0f);
	QSETF(t3, fld::angles, 614545, QF(t4));
	// self.ad_attachment.frame = ad_minframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 614548, ad_minframe);
	// ad_particle_implode(ad_org, 20+random()*20, 75, 75, ad_PARTICLE_BURST_BLUE);
	t3 = QI(qbi::random() * 20.0f);
	qc::ad_particle_implode(ad_org, 20.0f + QF(t3), 75.0f, 75.0f, G->FL_CLIENT_);
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 614560, E(G->self)->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// self.pos1 = self.ad_bossminchain.origin - ad_org;
		v0 = E(E(G->self)->ad_bossminchain)->origin - ad_org;
		QSETV3(G->self, fld::pos1, 614568, v0);
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		QSETV3(G->self, fld::pos2, 614574, QV(OFS_RETURN));
		// self.ad_pos3 = normalize(self.pos1 + self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos1 + E(G->self)->pos2));
		QSETV3(G->self, fld::ad_pos3, 614580, QV(OFS_RETURN));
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
		t3 = QI(qbi::random() < 0.5f);
		if (t3)
		{
			// if (random() < 0.5) sound (self.ad_bossminchain, ad_CHAN_BODY, "nour/elec_arch1.wav", 1, ad_ATTN_NORM);
			t3 = QI(qbi::random() < 0.5f);
			if (t3)
			{
				qc::sound(QI(QF(E(G->self)->ad_bossminchain)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70330, "nour/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self.ad_bossminchain, ad_CHAN_BODY, "nour/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(QI(QF(E(G->self)->ad_bossminchain)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70331, "nour/elec_arch2.wav"), 1.0f, G->TRUE_);
				// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
			}
		}
		QSETI(G->self, fld::ad_bossminchain, 614641, E(E(G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		QSETF(G->self, fld::lip, 614645, E(G->self)->lip - 1.0f);
	}
	// }
	// ad_Fire_NourPlasma(ad_minofs);
	qc::ad_Fire_NourPlasma(ad_minofs);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:624
void ad_nour_attc1 ()
{
	QCPP_ENTERF(19316, 2);
	// void() ad_nour_attc1 =[ $shotc1, ad_nour_attc2] {ad_ai_face();
	QCPP_STATE(76.0f, G->ad_nour_attc2);
	qc::ad_ai_face();
	// if (!(self.spawnflags & ad_MON_NOUR_BOSS)) { self.think = self.ad_th_run; return; }
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QSETI(G->self, fld::think, 614657, E(G->self)->ad_th_run);
		QCPP_LEAVE(); return;
	}
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	QSETF(G->self, fld::ad_attack_state, 614663, G->TRUE_);
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 614666, E(G->self)->ad_attack_summon);
	// while (self.lip > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lip > 0.0f)) break;
		// self.cnt = 4; // Try 4 times, no infinite loops
		QSETF(G->self, fld::cnt, 614671, 4.0f);
		// while (self.cnt > 0) {
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->cnt > 0.0f)) break;
			// self.pos2 = ad_vecrand(self.ad_bossminbase, self.ad_bossminrnd, ad_TRUE);
			QSETV(OFS_RETURN, qc::ad_vecrand(E(G->self)->ad_bossminbase, E(G->self)->ad_bossminrnd, G->TRUE_));
			QSETV3(G->self, fld::pos2, 614680, QV(OFS_RETURN));
			// if (self.pos2_z < self.maxs_z) self.pos2_z = self.maxs_z;
			if (E(G->self)->pos2.z < E(G->self)->maxs.z)
			{
				QSETF(G->self, fld::pos2_z, 614687, E(G->self)->maxs.z);
			}
			// self.pos1 = self.origin + self.pos2;
			QSETV3(G->self, fld::pos1, 614692, E(G->self)->origin + E(G->self)->pos2);
			// self.aflag = ad_find_minionspace(self.pos1);
			F(OFS_RETURN) = qc::ad_find_minionspace(E(G->self)->pos1);
			QSETF(G->self, fld::aflag, 614696, F(OFS_RETURN));
			// self.cnt = self.cnt - 1;
			QSETF(G->self, fld::cnt, 614700, E(G->self)->cnt - 1.0f);
			// if (self.aflag == ad_TRUE) self.cnt = -10;
			if (!(E(G->self)->aflag == G->TRUE_)) continue;
			QSETF(G->self, fld::cnt, 614705, -10.0f);
		}
		// }
		// if (self.cnt == -10) self.ad_bossminchain.origin = self.pos1;
		if (E(G->self)->cnt == -10.0f)
		{
			QSETV3(E(G->self)->ad_bossminchain, fld::origin, 614713, E(G->self)->pos1);
			// else self.ad_bossminchain.origin = self.origin;
		}
		else
		{
			QSETV3(E(G->self)->ad_bossminchain, fld::origin, 614718, E(G->self)->origin);
			// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
		}
		QSETI(G->self, fld::ad_bossminchain, 614722, E(E(G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		QSETF(G->self, fld::lip, 614726, E(G->self)->lip - 1.0f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:657
void ad_nour_attc2 ()
{
	QCPP_ENTERF(19317, 2);
	// void() ad_nour_attc2 =[ $shotc2, ad_nour_attc3] {ad_ai_face();};
	QCPP_STATE(77.0f, G->ad_nour_attc3);
	QCPP_CALL(614731, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:658
void ad_nour_attc3 ()
{
	QCPP_ENTERF(19318, 2);
	// void() ad_nour_attc3 =[ $shotc3, ad_nour_attc4] {ad_ai_face();};
	QCPP_STATE(78.0f, G->ad_nour_attc4);
	QCPP_CALL(614734, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:659
void ad_nour_attc4 ()
{
	QCPP_ENTERF(19319, 4);
	// void() ad_nour_attc4 =[ $shotc4, ad_nour_attc5] {ad_Setup_NourMin('24 0 -24',0);};
	QCPP_STATE(79.0f, G->ad_nour_attc5);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -24.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(614739, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:660
void ad_nour_attc5 ()
{
	QCPP_ENTERF(19320, 4);
	// void() ad_nour_attc5 =[ $shotc5, ad_nour_attc6] {ad_Setup_NourMin('24 0 -24',1);};
	QCPP_STATE(80.0f, G->ad_nour_attc6);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -24.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(614744, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:661
void ad_nour_attc6 ()
{
	QCPP_ENTERF(19321, 4);
	// void() ad_nour_attc6 =[ $shotc6, ad_nour_attc7] {ad_Setup_NourMin('24 0 -22',2);};
	QCPP_STATE(81.0f, G->ad_nour_attc7);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -22.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(614749, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:662
void ad_nour_attc7 ()
{
	QCPP_ENTERF(19322, 4);
	// void() ad_nour_attc7 =[ $shotc7, ad_nour_attc8] {ad_Setup_NourMin('24 0 -20',3);};
	QCPP_STATE(82.0f, G->ad_nour_attc8);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -20.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(614754, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:663
void ad_nour_attc8 ()
{
	QCPP_ENTERF(19323, 4);
	// void() ad_nour_attc8 =[ $shotc8, ad_nour_attc9] {ad_Setup_NourMin('24 0 -16',4);};
	QCPP_STATE(83.0f, G->ad_nour_attc9);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -16.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(614759, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:664
void ad_nour_attc9 ()
{
	QCPP_ENTERF(19324, 4);
	// void() ad_nour_attc9 =[ $shotc9, ad_nour_attc10] {ad_Setup_NourMin('24 0 -16',5);};
	QCPP_STATE(84.0f, G->ad_nour_attc10);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -16.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(614764, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:665
void ad_nour_attc10 ()
{
	QCPP_ENTERF(19325, 4);
	// void() ad_nour_attc10 =[ $shotc10, ad_nour_attc11] {ad_Setup_NourMin('24 0 -12',6);};
	QCPP_STATE(85.0f, G->ad_nour_attc11);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(614769, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:666
void ad_nour_attc11 ()
{
	QCPP_ENTERF(19326, 4);
	// void() ad_nour_attc11 =[ $shotc11, ad_nour_attc12] {ad_Setup_NourMin('24 0 -8',6);};
	QCPP_STATE(86.0f, G->ad_nour_attc12);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -8.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(614774, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:667
void ad_nour_attc12 ()
{
	QCPP_ENTERF(19327, 4);
	// void() ad_nour_attc12 =[ $shotc12, ad_nour_attc13] {ad_Setup_NourMin('24 0 -4',7);};
	QCPP_STATE(87.0f, G->ad_nour_attc13);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -4.0f));
	F(OFS_PARM1) = 7.0f;
	QCPP_CALL(614779, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:668
void ad_nour_attc13 ()
{
	QCPP_ENTERF(19328, 4);
	// void() ad_nour_attc13 =[ $shotc13, ad_nour_attc14] {ad_Setup_NourMin('24 0 -2',7);};
	QCPP_STATE(88.0f, G->ad_nour_attc14);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -2.0f));
	F(OFS_PARM1) = 7.0f;
	QCPP_CALL(614784, 2, qct::ad_Setup_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:669
void ad_nour_attc14 ()
{
	QCPP_ENTERF(19329, 3);
	// void() ad_nour_attc14 =[ $shotc14, ad_nour_attc15] {ad_Spawn_NourMin('24 0 0');};
	QCPP_STATE(89.0f, G->ad_nour_attc15);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	QCPP_CALL(614788, 1, qct::ad_Spawn_NourMin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:670
void ad_nour_attc15 ()
{
	QCPP_ENTERF(19330, 3);
	// void() ad_nour_attc15 =[ $shotc15, ad_nour_attc16] {ad_Fire_NourPlasma('24 0 0');};
	QCPP_STATE(90.0f, G->ad_nour_attc16);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	QCPP_CALL(614792, 1, qct::ad_Fire_NourPlasma);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:671
void ad_nour_attc16 ()
{
	QCPP_ENTERF(19331, 2);
	// void() ad_nour_attc16 =[ $shotc16, ad_nour_attc17] {};
	QCPP_STATE(91.0f, G->ad_nour_attc17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:672
void ad_nour_attc17 ()
{
	QCPP_ENTERF(19332, 2);
	// void() ad_nour_attc17 =[ $shotc17, ad_nour_attc18] {};
	QCPP_STATE(92.0f, G->ad_nour_attc18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:673
void ad_nour_attc18 ()
{
	QCPP_ENTERF(19333, 2);
	// void() ad_nour_attc18 =[ $shotc18, ad_nour_attc19] {};
	QCPP_STATE(93.0f, G->ad_nour_attc19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:674
void ad_nour_attc19 ()
{
	QCPP_ENTERF(19334, 2);
	// void() ad_nour_attc19 =[ $shotc19, ad_nour_attc20] {};
	QCPP_STATE(94.0f, G->ad_nour_attc20);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:675
void ad_nour_attc20 ()
{
	QCPP_ENTERF(19335, 2);
	// void() ad_nour_attc20 =[ $shotc20, ad_nour_attc21] {};
	QCPP_STATE(95.0f, G->ad_nour_attc21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:676
void ad_nour_attc21 ()
{
	QCPP_ENTERF(19336, 2);
	// void() ad_nour_attc21 =[ $shotc21, ad_nour_attc22] {};
	QCPP_STATE(96.0f, G->ad_nour_attc22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:677
void ad_nour_attc22 ()
{
	QCPP_ENTERF(19337, 2);
	// void() ad_nour_attc22 =[ $shotc22, ad_nour_attc23] {ad_ai_face();};
	QCPP_STATE(97.0f, G->ad_nour_attc23);
	QCPP_CALL(614807, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:678
void ad_nour_attc23 ()
{
	QCPP_ENTERF(19338, 2);
	// void() ad_nour_attc23 =[ $shotc23, ad_nour_run1] {ad_ai_face();
	QCPP_STATE(98.0f, G->ad_nour_run1);
	qc::ad_ai_face();
	// ad_Resist_ChangeType(self, ad_FALSE);
	qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
	// self.style = ad_NOUR_PHASE2; // Fight mode
	QSETF(G->self, fld::style, 614814, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:687
void ad_nour_paina1 ()
{
	QCPP_ENTERF(19339, 2);
	// void() ad_nour_paina1 = [ $paina1, ad_nour_paina2 ] {};
	QCPP_STATE(24.0f, G->ad_nour_paina2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:688
void ad_nour_paina2 ()
{
	QCPP_ENTERF(19340, 2);
	// void() ad_nour_paina2 = [ $paina2, ad_nour_paina3 ] {};
	QCPP_STATE(25.0f, G->ad_nour_paina3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:689
void ad_nour_paina3 ()
{
	QCPP_ENTERF(19341, 2);
	// void() ad_nour_paina3 = [ $paina3, ad_nour_paina4 ] {};
	QCPP_STATE(26.0f, G->ad_nour_paina4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:690
void ad_nour_paina4 ()
{
	QCPP_ENTERF(19342, 2);
	// void() ad_nour_paina4 = [ $paina4, ad_nour_paina5 ] {};
	QCPP_STATE(27.0f, G->ad_nour_paina5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:691
void ad_nour_paina5 ()
{
	QCPP_ENTERF(19343, 2);
	// void() ad_nour_paina5 = [ $paina5, ad_nour_paina6 ] {};
	QCPP_STATE(28.0f, G->ad_nour_paina6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:692
void ad_nour_paina6 ()
{
	QCPP_ENTERF(19344, 2);
	// void() ad_nour_paina6 = [ $paina6, ad_nour_run1 ] {};
	QCPP_STATE(29.0f, G->ad_nour_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:695
void ad_nour_painb1 ()
{
	QCPP_ENTERF(19345, 2);
	// void() ad_nour_painb1 = [ $painb1, ad_nour_painb2 ] {};
	QCPP_STATE(30.0f, G->ad_nour_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:696
void ad_nour_painb2 ()
{
	QCPP_ENTERF(19346, 2);
	// void() ad_nour_painb2 = [ $painb2, ad_nour_painb3 ] {};
	QCPP_STATE(31.0f, G->ad_nour_painb3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:697
void ad_nour_painb3 ()
{
	QCPP_ENTERF(19347, 2);
	// void() ad_nour_painb3 = [ $painb3, ad_nour_painb4 ] {};
	QCPP_STATE(32.0f, G->ad_nour_painb4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:698
void ad_nour_painb4 ()
{
	QCPP_ENTERF(19348, 2);
	// void() ad_nour_painb4 = [ $painb4, ad_nour_painb5 ] {};
	QCPP_STATE(33.0f, G->ad_nour_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:699
void ad_nour_painb5 ()
{
	QCPP_ENTERF(19349, 2);
	// void() ad_nour_painb5 = [ $painb5, ad_nour_painb6 ] {};
	QCPP_STATE(34.0f, G->ad_nour_painb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:700
void ad_nour_painb6 ()
{
	QCPP_ENTERF(19350, 2);
	// void() ad_nour_painb6 = [ $painb6, ad_nour_painb7 ] {};
	QCPP_STATE(35.0f, G->ad_nour_painb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:701
void ad_nour_painb7 ()
{
	QCPP_ENTERF(19351, 2);
	// void() ad_nour_painb7 = [ $painb7, ad_nour_painb8 ] {};
	QCPP_STATE(36.0f, G->ad_nour_painb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:702
void ad_nour_painb8 ()
{
	QCPP_ENTERF(19352, 2);
	// void() ad_nour_painb8 = [ $painb8, ad_nour_painb9 ] {};
	QCPP_STATE(37.0f, G->ad_nour_painb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:703
void ad_nour_painb9 ()
{
	QCPP_ENTERF(19353, 2);
	// void() ad_nour_painb9 = [ $painb9, ad_nour_run1 ] {};
	QCPP_STATE(38.0f, G->ad_nour_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:707
void ad_nour_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(19354, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_nour_finish_attachment();
	qc::ad_nour_finish_attachment();
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (ad_nour_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_nour_WaveCheck();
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
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.8) ad_nour_paina1 ();  // Short recoil right
			t0 = qbi::random() < 0.800000012f;
			if (QI(t0))
			{
				qc::ad_nour_paina1();
				// };
				QCPP_LEAVE(); return;
			}
			// ad_nour_painb1 ();      // Long recoil left
			qc::ad_nour_painb1();
			// self.ad_pain_finished = time + 2;  // long animation
			QSETF(G->self, fld::ad_pain_finished, 614884, G->time + 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:737
void ad_nour_explode ()
{
	QCPP_ENTERF(19355, 3);
	int t0;
	// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
	if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_message2)), G->self);
	}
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
	// if (self.ad_death_dmg > 0)
	if (E(G->self)->ad_death_dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_PLASMA_BIG, self.origin, "nour/explode_death.wav");
	qc::ad_SpawnExplosion(G->IID_HORN_OF_CONJURING_, E(G->self)->origin, QSTR(70341, "nour/explode_death.wav"));
	// self.max_health = ad_MON_GIBEXPLOSION;
	QSETF(G->self, fld::max_health, 614929, G->CONTENT_SLIME_);
	// ad_ThrowGib(11, 2); // Left Arm
	qc::ad_ThrowGib(11.0f, 2.0f);
	// ad_ThrowGib(12, 2); // Right Arm
	qc::ad_ThrowGib(12.0f, 2.0f);
	// ad_ThrowGib(13, 1); // Tail
	qc::ad_ThrowGib(13.0f, 1.0f);
	// ad_ThrowGib(4, 10 + rint(random()*3));
	t0 = QI(10.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(4.0f, QF(t0));
	// ad_ThrowGib(5, 10 + rint(random()*3));
	t0 = QI(10.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(5.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:769
void ad_nour_die1 ()
{
	QCPP_ENTERF(19356, 2);
	// void() ad_nour_die1 = [ $death1, ad_nour_die2 ] {};
	QCPP_STATE(39.0f, G->ad_nour_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:770
void ad_nour_die2 ()
{
	QCPP_ENTERF(19357, 2);
	// void() ad_nour_die2 = [ $death2, ad_nour_die3 ] {};
	QCPP_STATE(40.0f, G->ad_nour_die3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:771
void ad_nour_die3 ()
{
	QCPP_ENTERF(19358, 4);
	// void() ad_nour_die3 = [ $death3, ad_nour_die4 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(41.0f, G->ad_nour_die4);
	QSETF(G->self, fld::solid, 614960, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:772
void ad_nour_die4 ()
{
	QCPP_ENTERF(19359, 2);
	// void() ad_nour_die4 = [ $death4, ad_nour_die5 ] {};
	QCPP_STATE(42.0f, G->ad_nour_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:773
void ad_nour_die5 ()
{
	QCPP_ENTERF(19360, 2);
	// void() ad_nour_die5 = [ $death5, ad_nour_die6 ] {};
	QCPP_STATE(43.0f, G->ad_nour_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:774
void ad_nour_die6 ()
{
	QCPP_ENTERF(19361, 2);
	// void() ad_nour_die6 = [ $death6, ad_nour_die7 ] {};
	QCPP_STATE(44.0f, G->ad_nour_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:775
void ad_nour_die7 ()
{
	QCPP_ENTERF(19362, 2);
	// void() ad_nour_die7 = [ $death7, ad_nour_die8 ] {};
	QCPP_STATE(45.0f, G->ad_nour_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:776
void ad_nour_die8 ()
{
	QCPP_ENTERF(19363, 4);
	// void() ad_nour_die8 = [ $death8, ad_nour_die9 ] {self.lip = 0;};
	QCPP_STATE(46.0f, G->ad_nour_die9);
	QSETF(G->self, fld::lip, 614972, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:777
void ad_nour_die9 ()
{
	QCPP_ENTERF(19364, 2);
	float t0;
	// void() ad_nour_die9 = [ $death9, ad_nour_die9 ] {
	QCPP_STATE(47.0f, G->ad_nour_die9);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// ad_particle_implode(self.origin, 20+random()*20, 100, 100, ad_PARTICLE_BURST_BLUE);
		t0 = qbi::random() * 20.0f;
		qc::ad_particle_implode(E(G->self)->origin, 20.0f + t0, 100.0f, 100.0f, G->FL_CLIENT_);
		// else {
		// ad_SpawnProjectileSmoke(self.origin, 150, 100, 300);
	}
	else
	{
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 100.0f, 300.0f);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_BLUE);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->FL_CLIENT_);
		// if (random() < 0.5) {
	}
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.pos1 = self.origin - '0 0 16';
		QSETV3(G->self, fld::pos1, 615007, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f));
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		QSETV3(G->self, fld::pos2, 615013, QV(OFS_RETURN));
		// self.pos2_z = 25 + random()*25; // Always up!
		t0 = qbi::random() * 25.0f;
		QSETF(G->self, fld::pos2_z, 615018, 25.0f + t0);
		// self.ad_pos3 = normalize(self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos2));
		QSETV3(G->self, fld::ad_pos3, 615022, QV(OFS_RETURN));
		// traceline(self.pos1, self.pos1 + self.ad_pos3 * 600, ad_FALSE, self);
		QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->pos1 + (E(G->self)->ad_pos3 * 600.0f), G->cVR_OffHand, G->self);
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, G->self);
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
		// if (random() < 0.5) {
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// if (random() < 0.5) sound (self, ad_CHAN_BODY, "nour/elec_arch1.wav", 1, ad_ATTN_NORM);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70330, "nour/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, "nour/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70331, "nour/elec_arch2.wav"), 1.0f, G->TRUE_);
				// if (random() < 0.2) ad_Fire_NourPlasma('0 0 -16');
			}
		}
	}
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		qc::ad_Fire_NourPlasma(glm::vec3(0.0f, 0.0f, -16.0f));
	}
	// self.lip = self.lip + 1;
	QSETF(G->self, fld::lip, 615089, E(G->self)->lip + 1.0f);
	// if (self.lip == 26) sound (self, ad_CHAN_AUTO, "nour/implode_death.wav", 1, ad_ATTN_NONE);
	if (E(G->self)->lip == 26.0f)
	{
		qc::sound(G->self, G->cVR_OffHand, QSTR(70342, "nour/implode_death.wav"), 1.0f, G->cVR_OffHand);
	}
	// if (self.lip == 40) ad_nour_explode();
	if (E(G->self)->lip == 40.0f)
	{
		qc::ad_nour_explode();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:823
void ad_nour_die ()
{
	QCPP_ENTERF(19365, 2);
	int t0;
	// dprint("[NOUR] Dying State ("); dprint(ftos(self.style));
	QBUILTIN(qb::dprint, QSTR(70343, "[NOUR] Dying State ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
	// dprint(") HP ("); dprint(ftos(self.health));
	QBUILTIN(qb::dprint, QSTR(67610, ") HP ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->health));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// self.deadflag = ad_DEAD_DEAD; // Nour bites the dust
	QSETF(G->self, fld::deadflag, 615119, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	QSETF(G->self, fld::effects, 615121, 0.0f);
	// ad_nour_finish_attachment(); // Remove any attachments
	qc::ad_nour_finish_attachment();
	// ad_nour_remove_attachment();
	qc::ad_nour_remove_attachment();
	// sound (self, ad_CHAN_VOICE, "nour/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70344, "nour/death.wav"), 1.0f, G->TRUE_);
	// self.velocity_x = -200 + 400*random();
	t0 = QI(400.0f * qbi::random());
	QSETF(G->self, fld::velocity_x, 615134, -200.0f + QF(t0));
	// self.velocity_y = -200 + 400*random();
	t0 = QI(400.0f * qbi::random());
	QSETF(G->self, fld::velocity_y, 615139, -200.0f + QF(t0));
	// self.velocity_z = 100 + 100*random();
	t0 = QI(100.0f * qbi::random());
	QSETF(G->self, fld::velocity_z, 615144, 100.0f + QF(t0));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 615150, QF(t0));
	// ad_nour_die1 ();
	qc::ad_nour_die1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:846
float ad_nour_minionsetup ()
{
	QCPP_ENTERF(19366, 5);
	int ad_min_prev, ad_min_first;
	// self.lip = self.ad_attack_summon;
	QSETF(G->self, fld::lip, 615155, E(G->self)->ad_attack_summon);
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
		QSETV3(G->ad_newmis, fld::origin, 615165, E(G->self)->origin);
		// ad_newmis.owner = self;
		QSETI(G->ad_newmis, fld::owner, 615167, G->self);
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
			QSETI(ad_min_prev, fld::ad_entchain, 615174, G->ad_newmis);
			// ad_min_prev = ad_newmis;
			ad_min_prev = G->ad_newmis;
			// self.lip = self.lip - 1;
		}
		QSETF(G->self, fld::lip, 615179, E(G->self)->lip - 1.0f);
	}
	// }
	// if (ad_min_first) {
	if (ad_min_first)
	{
		// ad_newmis.ad_entchain = ad_min_first;
		QSETI(G->ad_newmis, fld::ad_entchain, 615183, ad_min_first);
		// self.ad_bossminchain = ad_min_first;
		QSETI(G->self, fld::ad_bossminchain, 615185, ad_min_first);
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// else return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossnour.qc:881
void ad_nour_spawntether ()
{
	QCPP_ENTERF(19367, 1);
	// self.ad_movelast = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_movelast, 615190, I(OFS_RETURN));
	// self.ad_movelast.owner = self;
	QSETI(E(G->self)->ad_movelast, fld::owner, 615193, G->self);
	// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
	QSETF(E(G->self)->ad_movelast, fld::ad_classtype, 615196, G->ad_CT_TETHERENT);
	// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_movelast, fld::movetype, 615199, 0.0f);
	// self.ad_movelast.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_movelast, fld::solid, 615202, 0.0f);
	// self.ad_movelast.origin = self.origin;
	QSETV3(E(G->self)->ad_movelast, fld::origin, 615206, E(G->self)->origin);
	// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_movelast), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:896
void ad_nour_readyframe ()
{
	QCPP_ENTERF(19368, 13);
	// self.ad_walkframe = 0;    // Reset just in case
	QSETF(G->self, fld::ad_walkframe, 615213, 0.0f);
	// self.height = ad_MONAI_ABOVEDIST; // Enemytarget distance above
	QSETF(G->self, fld::height, 615215, G->VR_HANDGUARD_MAIN_);
	// self.movetype = ad_MOVETYPE_STEP; // back to regular movement
	QSETF(G->self, fld::movetype, 615217, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_AIM; // Can take damage
	QSETF(G->self, fld::takedamage, 615219, G->VR_ATT_DAGGER_);
	// self.style = ad_NOUR_PHASE2;  // Time to fight!
	QSETF(G->self, fld::style, 615221, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self,ad_FALSE); // restore resistance
	qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
	// if (self.enemy) self.ad_th_run(); // Hunt the player
	if (E(G->self)->enemy)
	{
		QCALLD(E(G->self)->ad_th_run);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_th_stand();   // Wait for the player
	QCALLD(E(G->self)->ad_th_stand);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:909
void ad_nour_revealframe ()
{
	QCPP_ENTERF(19369, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.ad_walkframe == 3)
	if (E(G->self)->ad_walkframe == 3.0f)
	{
		// sound (self, ad_CHAN_BODY, "nour/reveal.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70345, "nour/reveal.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 23)
	}
	else if (E(G->self)->ad_walkframe == 23.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_idle_sound)), 1.0f, G->TRUE_);
	}
	// if (self.ad_movetarget2 != world) {
	if (E(G->self)->ad_movetarget2 != G->world)
	{
		// self.movedir = self.ad_movetarget2.origin - self.origin;
		v0 = E(E(G->self)->ad_movetarget2)->origin - E(G->self)->origin;
		QSETV3(G->self, fld::movedir, 615260, v0);
		// self.t_length = vlen(self.movedir);
		F(OFS_RETURN) = qbi::vlen(E(G->self)->movedir);
		QSETF(G->self, fld::t_length, 615264, F(OFS_RETURN));
		// self.lip = (self.ad_pausetime - time) / 3.6;
		QSETF(G->self, fld::lip, 615269, (E(G->self)->ad_pausetime - G->time) / 3.5999999f);
		// self.t_width = 1 + (self.lip/2);
		t1 = QCPP_ADDRESS(G->self, fld::t_width, 615274);
		QCPP_STOREP(t1, QI(1.0f + (E(G->self)->lip / 2.0f)));
		// if (self.lip < 0.1 || self.t_length < 2) {
		t0 = E(G->self)->lip < 0.100000001f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->t_length < 2.0f);
		}
		if (t0 || QF(t1))
		{
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity_x, 615283, glm::vec3(0.0f, 0.0f, 0.0f));
			// else self.velocity = self.movedir * self.t_width;
		}
		else
		{
			v0 = E(G->self)->movedir * E(G->self)->t_width;
			QSETV3(G->self, fld::velocity_x, 615289, v0);
			// if (self.enemy) ad_ai_face();
		}
	}
	if (E(G->self)->enemy)
	{
		qc::ad_ai_face();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 615296, E(G->self)->ad_walkframe + 1.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 615299, G->time + 0.100000001f);
	// if (self.ad_walkframe > 35) ad_nour_readyframe();
	if (E(G->self)->ad_walkframe > 35.0f)
	{
		qc::ad_nour_readyframe();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_nour_revealframe;
	QSETI(G->self, fld::think, 615306, G->ad_nour_revealframe);
	// self.frame = $reveal1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 615310, 117.0f + E(G->self)->ad_walkframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:951
void ad_nour_awake ()
{
	QCPP_ENTERF(19370, 3);
	float t0;
	// if (!(self.spawnflags & ad_MON_NOUR_BOSS)) return;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;   // No more triggers
	QSETI(G->self, fld::use, 615317, G->ad_SUB_Null);
	// self.style = ad_NOUR_PHASE1;  // Bursting intro sequence
	QSETF(G->self, fld::style, 615319, G->TRUE_);
	// self.flags = ad_FL_MONSTER | ad_FL_FLY; // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 615321, 33.0f);
	// self.frame = $idle1; self.skin = self.ad_exactskin;
	QSETF(G->self, fld::frame, 615323, 0.0f);
	QSETF(G->self, fld::skin, 615326, E(G->self)->ad_exactskin);
	// ad_monster_bbox();     // Setup bounding box
	qc::ad_monster_bbox();
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	QSETF(G->self, fld::ad_noinfighting, 615329, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO; // Still immune to damage
	QSETF(G->self, fld::takedamage, 615331, 0.0f);
	// self.yaw_speed = 20;   // Average Speed
	QSETF(G->self, fld::yaw_speed, 615333, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity_x, 615335, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_walkframe = 0;    // reset for animation
	QSETF(G->self, fld::ad_walkframe, 615337, 0.0f);
	// self.ad_attack_summon = ad_skill + 1; // Total amount of minions
	QSETF(G->self, fld::ad_attack_summon, 615340, G->ad_skill + 1.0f);
	// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_MONAI_MAXNOUR;
	if (E(G->self)->ad_tetherrange < 32.0f)
	{
		QSETF(G->self, fld::ad_tetherrange, 615345, G->ad_MONAI_MAXNOUR);
	}
	// if (self.ad_bossminbase <= 64) self.ad_bossminbase = ad_MONAI_BOSS_SUMDIST;
	if (E(G->self)->ad_bossminbase <= 64.0f)
	{
		QSETF(G->self, fld::ad_bossminbase, 615350, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_bossminrnd <= 64) self.ad_bossminrnd = ad_MONAI_BOSS_SUMRND;
	if (E(G->self)->ad_bossminrnd <= 64.0f)
	{
		QSETF(G->self, fld::ad_bossminrnd, 615355, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_attack_summon > 3) self.ad_attack_summon = 3;
	if (E(G->self)->ad_attack_summon > 3.0f)
	{
		QSETF(G->self, fld::ad_attack_summon, 615360, 3.0f);
	}
	// if (ad_nour_minionsetup()) {
	t0 = qc::ad_nour_minionsetup() != 0.0f;
	if (QI(t0))
	{
		// dprint("\b[NOUR]\b Cannot create minion chain!\n");
		QBUILTIN(qb::dprint, QSTR(70346, "...... Cannot create minion chain!\n"));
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
		// dprint("\b[NOUR]\b Generated tetherpoint!\n");
		QBUILTIN(qb::dprint, QSTR(70347, "...... Generated tetherpoint!\n"));
		// ad_nour_spawntether();
		qc::ad_nour_spawntether();
		// else self.ad_movelast = find(world,targetname,self.ad_tethertarget);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_tethertarget));
		QSETI(G->self, fld::ad_movelast, 615385, I(OFS_RETURN));
		// if (!self.ad_movelast) {
	}
	if (!E(G->self)->ad_movelast)
	{
		// dprint("\b[NOUR]\b Tether target not found!\n");
		QBUILTIN(qb::dprint, QSTR(70348, "...... Tether target not found!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_spawn_marker(self.ad_movelast.origin+'0 0 8', ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(E(G->self)->ad_movelast)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_message2 == "") {
	if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(53425, "")))
	{
		// self.ad_movetarget2 = world;
		QSETI(G->self, fld::ad_movetarget2, 615405, G->world);
		// self.ad_walkframe = 35;
		QSETF(G->self, fld::ad_walkframe, 615407, 35.0f);
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		QSETI(G->self, fld::ad_movetarget, 615409, G->world);
		QSETI(G->self, fld::goalentity, 615411, G->world);
		QSETI(G->self, fld::enemy, 615413, G->world);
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
		// else {
		// self.ad_movetarget2 = find(world,targetname,self.ad_message2);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_message2));
		QSETI(G->self, fld::ad_movetarget2, 615431, I(OFS_RETURN));
		// if (!self.ad_movetarget2) {
		if (!E(G->self)->ad_movetarget2)
		{
			// dprint("\b[NOUR]\b Missing spawn destination!\n");
			QBUILTIN(qb::dprint, QSTR(70349, "...... Missing spawn destination!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_activator.flags & ad_FL_CLIENT) {
		if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.goalentity = self.enemy = ad_activator; }
			QSETI(G->self, fld::enemy, 615447, G->ad_activator);
			QSETI(G->self, fld::goalentity, 615449, G->ad_activator);
			// else self.enemy = world;
		}
		else
		{
			QSETI(G->self, fld::enemy, 615452, G->world);
			// self.solid = ad_SOLID_SLIDEBOX;
		}
	}
	QSETF(G->self, fld::solid, 615454, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY;    // Alway fly
	QSETF(G->self, fld::movetype, 615456, G->AID_LAVA_NAILS_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.ad_delaymonstercount) {
	if (E(G->self)->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		QSETF(G->self, fld::ad_delaymonstercount, 615468, 0.0f);
		QSETF(G->self, fld::ad_nomonstercount, 615470, 0.0f);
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
	QSETF(G->self, fld::deadflag, 615480, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;
	QSETF(G->self, fld::ad_liquidcheck, 615482, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 615484, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0;
	QSETF(G->self, fld::ad_dmgtimeframe, 615486, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 615488, 0.0f);
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 4;
	if (E(G->self)->ad_bosswave < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswavetotal, 615493, 4.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		QSETF(G->self, fld::ad_bosswavetotal, 615497, E(G->self)->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	QSETF(G->self, fld::ad_bosswave, 615499, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (E(G->self)->ad_bosswaveqty < 1.0f)
	{
		QSETF(G->self, fld::ad_bosswaveqty, 615504, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty;
	QSETF(G->self, fld::max_health, 615509, t0);
	// ad_nour_WaveSetupHP();
	qc::ad_nour_WaveSetupHP();
	// self.ad_pain_finished = time + 3;  // Make pain go away
	QSETF(G->self, fld::ad_pain_finished, 615513, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	QSETF(G->self, fld::ad_attack_finished, 615516, G->time + 2.0f);
	// if (self.message != "") {
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.message, self);
		qc::ad_trigger_strs(QI(QF(E(G->self)->message)), G->self);
		// self.message = "";
		QSETI(G->self, fld::message, 615524, QSTR(53425, ""));
	}
	// self.ad_message2 = self.target;
	QSETI(G->self, fld::ad_message2, 615527, E(G->self)->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	QSETI(G->self, fld::ad_deathtarget, 615529, QSTR(53425, ""));
	QSETI(G->self, fld::ad_target2, 615531, QSTR(53425, ""));
	QSETI(G->self, fld::target, 615533, QSTR(53425, ""));
	// self.ad_pausetime = time + 3.6;
	QSETF(G->self, fld::ad_pausetime, 615536, G->time + 3.5999999f);
	// ad_nour_revealframe();
	qc::ad_nour_revealframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:1090
void ad_monster_nour ()
{
	QCPP_ENTERF(19371, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_bossnour.mdl";
	QSETI(G->self, fld::mdl, 615544, QSTR(70350, "progs/mon_bossnour.mdl"));
	// self.ad_headmdl = "progs/h_wizard.mdl";
	QSETI(G->self, fld::ad_headmdl, 615546, QSTR(53717, "progs/h_wizard.mdl"));
	// self.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	QSETI(G->self, fld::ad_gib1mdl, 615548, QSTR(68852, "progs/gib_wzarm1.mdl"));
	// self.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	QSETI(G->self, fld::ad_gib2mdl, 615550, QSTR(68853, "progs/gib_wzarm2.mdl"));
	// self.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	QSETI(G->self, fld::ad_gib3mdl, 615552, QSTR(68854, "progs/gib_wztail.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_WIZ); // Originally progs/w_spike.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WIZ);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (ad_MODEL_PROJ_NOUR1); // Spit
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR1);
	// precache_model (ad_MODEL_PROJ_NOUR2B); // Growing ball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR2B);
	// precache_model (ad_MODEL_PROJ_NOUR2P); // Warping projectile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR2P);
	// precache_model (ad_MODEL_PROJ_NOUR2S); // Explosive pieces
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR2S);
	// precache_model (ad_SBURST_POISON);  // Poison Burst
	QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
	// self.ad_idle_sound = "nour/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 615576, QSTR(70351, "nour/idle1.wav"));
	// self.ad_pain_sound = "nour/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 615578, QSTR(70352, "nour/pain.wav"));
	// self.ad_sight_sound = "nour/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 615580, QSTR(70353, "nour/sight.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("nour/reveal.wav");
	QBUILTIN(qb::precache_sound, QSTR(70345, "nour/reveal.wav"));
	// precache_sound ("nour/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70344, "nour/death.wav"));
	// precache_sound ("nour/explode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70341, "nour/explode_death.wav"));
	// precache_sound ("nour/elec_arch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70330, "nour/elec_arch1.wav"));
	// precache_sound ("nour/elec_arch2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70331, "nour/elec_arch2.wav"));
	// precache_sound ("nour/implode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70342, "nour/implode_death.wav"));
	// precache_sound ("nour/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70310, "nour/attack1.wav"));
	// precache_sound ("nour/attack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70317, "nour/attack2.wav"));
	// precache_sound ("nour/explode2.wav");
	QBUILTIN(qb::precache_sound, QSTR(67661, "nour/explode2.wav"));
	// precache_sound ("nour/bounce.wav");
	QBUILTIN(qb::precache_sound, QSTR(67665, "nour/bounce.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 615608, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 615610, 0.0f);
	// self.ad_bboxtype = ad_BBOX_WIDE;  // Wraith Body
	QSETF(G->self, fld::ad_bboxtype, 615612, G->AID_PLASMA_);
	// if (self.health < 1) self.health = 1200;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 615617, 1200.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 615619, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Starts complete
	QSETF(G->self, fld::ad_gibbed, 615621, 0.0f);
	// self.ad_pain_flinch = 200;   // Strong Wizard level
	QSETF(G->self, fld::ad_pain_flinch, 615623, 200.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	QSETF(G->self, fld::ad_pain_timeout, 615625, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 8;
	if (E(G->self)->ad_infightextra <= 0.0f)
	{
		QSETF(G->self, fld::ad_infightextra, 615630, 8.0f);
	}
	// self.ad_steptype = ad_FS_FLYING;  // No foot sound
	QSETF(G->self, fld::ad_steptype, 615632, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;  // No player gib sound
	QSETF(G->self, fld::ad_blockudeath, 615634, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 615636, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 615638, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (E(G->self)->height < 1.0f)
	{
		QSETF(G->self, fld::height, 615643, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_NOUR;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 615648, G->MG3_BASE_HEALTH_);
	}
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	QSETF(G->self, fld::ad_poisonous, 615650, 0.0f);
	// self.style = ad_NOUR_PHASE0;  // No waves setup
	QSETF(G->self, fld::style, 615652, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_deathstring = " was picked apart by the Scragmother\n";
	QSETI(G->self, fld::ad_deathstring, 615654, QSTR(70354, " was picked apart by the Scragmother\n"));
	// if (self.ad_attack_chance <= 0) self.ad_attack_chance = 0;
	if (E(G->self)->ad_attack_chance <= 0.0f)
	{
		QSETF(G->self, fld::ad_attack_chance, 615659, 0.0f);
	}
	// if (self.ad_attack_chance >= 1) self.ad_attack_chance = 1;
	if (E(G->self)->ad_attack_chance >= 1.0f)
	{
		QSETF(G->self, fld::ad_attack_chance, 615664, 1.0f);
	}
	// if (self.classname == "monster_vermis") {
	if (QCPP_SEQ(E(G->self)->classname, QSTR(57129, "monster_vermis")))
	{
		// self.ad_resist_shells = self.ad_resist_nails = 0;
		QSETF(G->self, fld::ad_resist_nails, 615669, 0.0f);
		QSETF(G->self, fld::ad_resist_shells, 615671, 0.0f);
		// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
		QSETF(G->self, fld::ad_resist_rockets, 615673, 0.5f);
		QSETF(G->self, fld::ad_resist_cells, 615675, 0.0f);
		// else {
		// if (self.spawnflags & ad_MON_NOUR_BOSS) self.ad_resist_cells = 1;
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->self, fld::ad_resist_cells, 615682, 1.0f);
			// else self.ad_resist_cells = 0.75;
		}
		else
		{
			QSETF(G->self, fld::ad_resist_cells, 615685, 0.75f);
			// self.ad_resist_shells = self.ad_resist_nails = 0;
		}
		QSETF(G->self, fld::ad_resist_nails, 615687, 0.0f);
		QSETF(G->self, fld::ad_resist_shells, 615689, 0.0f);
		// self.ad_resist_rockets = 0;
		QSETF(G->self, fld::ad_resist_rockets, 615691, 0.0f);
		// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
		QSETF(G->self, fld::ad_reflectlightning, 615693, G->TRUE_);
		// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
		QSETF(G->self, fld::ad_reflectplasma, 615695, G->TRUE_);
		// self.ad_th_checkattack = ad_NourCheckAttack;
	}
	QSETI(G->self, fld::ad_th_checkattack, 615697, G->ad_NourCheckAttack);
	// self.ad_th_stand = ad_nour_stand1;
	QSETI(G->self, fld::ad_th_stand, 615699, G->ad_nour_stand1);
	// self.ad_th_walk = ad_nour_walk1;
	QSETI(G->self, fld::ad_th_walk, 615701, G->ad_nour_walk1);
	// self.ad_th_run = ad_nour_run1;
	QSETI(G->self, fld::ad_th_run, 615703, G->ad_nour_run1);
	// self.ad_th_slide = ad_nour_slide1;
	QSETI(G->self, fld::ad_th_slide, 615705, G->ad_nour_slide1);
	// self.ad_th_melee = ad_nour_atta1;
	QSETI(G->self, fld::ad_th_melee, 615707, G->ad_nour_atta1);
	// self.ad_th_missile = ad_nour_attb1;
	QSETI(G->self, fld::ad_th_missile, 615709, G->ad_nour_attb1);
	// self.ad_th_summon = ad_nour_attc1;
	QSETI(G->self, fld::ad_th_summon, 615711, G->ad_nour_attc1);
	// self.ad_th_pain = ad_nour_pain;
	QSETI(G->self, fld::ad_th_pain, 615713, G->ad_nour_pain);
	// self.ad_th_die = ad_nour_die;
	QSETI(G->self, fld::ad_th_die, 615715, G->ad_nour_die);
	// self.ad_classtype = ad_CT_MONNOUR;
	QSETF(G->self, fld::ad_classtype, 615717, G->ad_CT_MONNOUR);
	// self.ad_classgroup = ad_CG_WIZARD;
	QSETF(G->self, fld::ad_classgroup, 615719, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 615721, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.health = self.max_health = ad_MEGADEATH;
		QSETF(G->self, fld::max_health, 615727, G->ad_MEGADEATH);
		QSETF(G->self, fld::health, 615729, G->ad_MEGADEATH);
		// self.ad_pain_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_pain_finished, 615731, G->ad_LARGE_TIMER);
		// self.takedamage = ad_DAMAGE_NO; // Immune to damage
		QSETF(G->self, fld::takedamage, 615733, 0.0f);
		// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
		QSETF(G->self, fld::flags, 615735, G->FL_MONSTER_);
		// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
		QSETF(G->self, fld::ad_bossflag, 615737, G->TRUE_);
		// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
		QSETF(G->self, fld::ad_reflectaxe, 615739, G->TRUE_);
		// ad_setup_passivestate_boss(self);
		qc::ad_setup_passivestate_boss(G->self);
		// if (self.targetname == "") {
		if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
		{
			// dprint("\b[NOUR]\b Missing targetname name!\n");
			QBUILTIN(qb::dprint, QSTR(70355, "...... Missing targetname name!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_tethertarget == "") {
		if (QCPP_SEQ(E(G->self)->ad_tethertarget, QSTR(53425, "")))
		{
			// dprint("\b[NOUR]\b Missing tether target!\n");
			QBUILTIN(qb::dprint, QSTR(70356, "...... Missing tether target!\n"));
		}
		// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0) {
		if (E(G->self)->ad_nomonstercount > 0.0f || E(G->self)->ad_delaymonstercount > 0.0f)
		{
			// if (world.ad_no_moncountdevmsg <= 0) {
			if (E(G->world)->ad_no_moncountdevmsg <= 0.0f)
			{
				// dprint("\b[NOUR]\b ("); dprint(self.targetname);
				QBUILTIN(qb::dprint, QSTR(70357, "...... ("));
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
		QSETF(G->self, fld::frame, 615775, 0.0f);
		QSETF(G->self, fld::ad_exactskin, 615778, E(G->self)->skin);
		// ad_monster_devmarker(self);
		qc::ad_monster_devmarker(G->self);
		// self.use = ad_nour_awake;
		QSETI(G->self, fld::use, 615782, G->ad_nour_awake);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossnour.qc:1237
void ad_monster_vermis ()
{
	QCPP_ENTERF(19372, 17);
	// self.spawnflags = self.spawnflags | ad_MON_NOUR_BOSS;
	QSETF(G->self, fld::spawnflags, 615789, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
	// self.message = ""; self.ad_message2 = "";
	QSETI(G->self, fld::message, 615791, QSTR(53425, ""));
	QSETI(G->self, fld::ad_message2, 615793, QSTR(53425, ""));
	// self.ad_bosswave = 3; self.ad_bosswaveqty = 1000;
	QSETF(G->self, fld::ad_bosswave, 615795, 3.0f);
	QSETF(G->self, fld::ad_bosswaveqty, 615797, 1000.0f);
	// self.skin = self.frame = 0;
	QSETF(G->self, fld::frame, 615799, 0.0f);
	QSETF(G->self, fld::skin, 615801, 0.0f);
	// ad_monster_nour();
	qc::ad_monster_nour();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_nour_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_FindTarget ();
}
void ad_nour_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_nour_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_WaveCheck ();
}
void ad_nour_CheckTether ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_CheckTether ();
}
void ad_NourCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_NourCheckAttack ();
	QCPP_DONEG();
}
void ad_nour_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand1 ();
	QCPP_DONEG();
}
void ad_nour_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand2 ();
	QCPP_DONEG();
}
void ad_nour_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand3 ();
	QCPP_DONEG();
}
void ad_nour_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand4 ();
	QCPP_DONEG();
}
void ad_nour_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand5 ();
	QCPP_DONEG();
}
void ad_nour_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand6 ();
	QCPP_DONEG();
}
void ad_nour_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand7 ();
	QCPP_DONEG();
}
void ad_nour_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand8 ();
	QCPP_DONEG();
}
void ad_nour_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand9 ();
	QCPP_DONEG();
}
void ad_nour_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand10 ();
	QCPP_DONEG();
}
void ad_nour_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand11 ();
	QCPP_DONEG();
}
void ad_nour_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk1 ();
	QCPP_DONEG();
}
void ad_nour_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk2 ();
	QCPP_DONEG();
}
void ad_nour_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk3 ();
	QCPP_DONEG();
}
void ad_nour_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk4 ();
	QCPP_DONEG();
}
void ad_nour_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk5 ();
	QCPP_DONEG();
}
void ad_nour_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk6 ();
	QCPP_DONEG();
}
void ad_nour_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk7 ();
	QCPP_DONEG();
}
void ad_nour_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk8 ();
	QCPP_DONEG();
}
void ad_nour_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk9 ();
	QCPP_DONEG();
}
void ad_nour_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk10 ();
	QCPP_DONEG();
}
void ad_nour_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk11 ();
	QCPP_DONEG();
}
void ad_nour_slideframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_slideframe ();
	QCPP_DONEG();
}
void ad_nour_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_slide1 ();
	QCPP_DONEG();
}
void ad_nour_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_runframe ();
	QCPP_DONEG();
}
void ad_nour_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_run1 ();
	QCPP_DONEG();
}
void ad_nour_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_create_attachment ();
	QCPP_DONEG();
}
void ad_nour_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_finish_attachment ();
	QCPP_DONEG();
}
void ad_nour_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_remove_attachment ();
	QCPP_DONEG();
}
void ad_nour_spike ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_spike (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_nour_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta1 ();
	QCPP_DONEG();
}
void ad_nour_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta2 ();
	QCPP_DONEG();
}
void ad_nour_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta3 ();
	QCPP_DONEG();
}
void ad_nour_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta4 ();
	QCPP_DONEG();
}
void ad_nour_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta5 ();
	QCPP_DONEG();
}
void ad_nour_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta6 ();
	QCPP_DONEG();
}
void ad_nour_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta7 ();
	QCPP_DONEG();
}
void ad_nour_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta8 ();
	QCPP_DONEG();
}
void ad_nour_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta9 ();
	QCPP_DONEG();
}
void ad_nour_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta10 ();
	QCPP_DONEG();
}
void ad_nour_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta11 ();
	QCPP_DONEG();
}
void ad_Fire_NourBomb ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_NourBomb (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Setup_NourBomb ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_NourBomb (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_nour_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb1 ();
	QCPP_DONEG();
}
void ad_nour_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb2 ();
	QCPP_DONEG();
}
void ad_nour_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb3 ();
	QCPP_DONEG();
}
void ad_nour_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb4 ();
	QCPP_DONEG();
}
void ad_nour_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb5 ();
	QCPP_DONEG();
}
void ad_nour_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb6 ();
	QCPP_DONEG();
}
void ad_nour_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb7 ();
	QCPP_DONEG();
}
void ad_nour_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb8 ();
	QCPP_DONEG();
}
void ad_nour_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb9 ();
	QCPP_DONEG();
}
void ad_nour_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb10 ();
	QCPP_DONEG();
}
void ad_nour_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb11 ();
	QCPP_DONEG();
}
void ad_nour_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb12 ();
	QCPP_DONEG();
}
void ad_nour_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb13 ();
	QCPP_DONEG();
}
void ad_nour_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb14 ();
	QCPP_DONEG();
}
void ad_nour_attb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb15 ();
	QCPP_DONEG();
}
void ad_nour_attb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb16 ();
	QCPP_DONEG();
}
void ad_nour_attb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb17 ();
	QCPP_DONEG();
}
void ad_Spawn_NourFog ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spawn_NourFog ();
	QCPP_DONEG();
}
void ad_Fire_NourPlasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_NourPlasma (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Spawn_NourMin ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spawn_NourMin (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Setup_NourMin ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_NourMin (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_nour_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc1 ();
	QCPP_DONEG();
}
void ad_nour_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc2 ();
	QCPP_DONEG();
}
void ad_nour_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc3 ();
	QCPP_DONEG();
}
void ad_nour_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc4 ();
	QCPP_DONEG();
}
void ad_nour_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc5 ();
	QCPP_DONEG();
}
void ad_nour_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc6 ();
	QCPP_DONEG();
}
void ad_nour_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc7 ();
	QCPP_DONEG();
}
void ad_nour_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc8 ();
	QCPP_DONEG();
}
void ad_nour_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc9 ();
	QCPP_DONEG();
}
void ad_nour_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc10 ();
	QCPP_DONEG();
}
void ad_nour_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc11 ();
	QCPP_DONEG();
}
void ad_nour_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc12 ();
	QCPP_DONEG();
}
void ad_nour_attc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc13 ();
	QCPP_DONEG();
}
void ad_nour_attc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc14 ();
	QCPP_DONEG();
}
void ad_nour_attc15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc15 ();
	QCPP_DONEG();
}
void ad_nour_attc16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc16 ();
	QCPP_DONEG();
}
void ad_nour_attc17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc17 ();
	QCPP_DONEG();
}
void ad_nour_attc18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc18 ();
	QCPP_DONEG();
}
void ad_nour_attc19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc19 ();
	QCPP_DONEG();
}
void ad_nour_attc20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc20 ();
	QCPP_DONEG();
}
void ad_nour_attc21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc21 ();
	QCPP_DONEG();
}
void ad_nour_attc22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc22 ();
	QCPP_DONEG();
}
void ad_nour_attc23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc23 ();
	QCPP_DONEG();
}
void ad_nour_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina1 ();
	QCPP_DONEG();
}
void ad_nour_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina2 ();
	QCPP_DONEG();
}
void ad_nour_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina3 ();
	QCPP_DONEG();
}
void ad_nour_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina4 ();
	QCPP_DONEG();
}
void ad_nour_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina5 ();
	QCPP_DONEG();
}
void ad_nour_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina6 ();
	QCPP_DONEG();
}
void ad_nour_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb1 ();
	QCPP_DONEG();
}
void ad_nour_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb2 ();
	QCPP_DONEG();
}
void ad_nour_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb3 ();
	QCPP_DONEG();
}
void ad_nour_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb4 ();
	QCPP_DONEG();
}
void ad_nour_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb5 ();
	QCPP_DONEG();
}
void ad_nour_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb6 ();
	QCPP_DONEG();
}
void ad_nour_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb7 ();
	QCPP_DONEG();
}
void ad_nour_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb8 ();
	QCPP_DONEG();
}
void ad_nour_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb9 ();
	QCPP_DONEG();
}
void ad_nour_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_nour_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_explode ();
	QCPP_DONEG();
}
void ad_nour_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die1 ();
	QCPP_DONEG();
}
void ad_nour_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die2 ();
	QCPP_DONEG();
}
void ad_nour_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die3 ();
	QCPP_DONEG();
}
void ad_nour_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die4 ();
	QCPP_DONEG();
}
void ad_nour_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die5 ();
	QCPP_DONEG();
}
void ad_nour_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die6 ();
	QCPP_DONEG();
}
void ad_nour_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die7 ();
	QCPP_DONEG();
}
void ad_nour_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die8 ();
	QCPP_DONEG();
}
void ad_nour_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die9 ();
	QCPP_DONEG();
}
void ad_nour_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die ();
	QCPP_DONEG();
}
void ad_nour_minionsetup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_minionsetup ();
}
void ad_nour_spawntether ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_spawntether ();
	QCPP_DONEG();
}
void ad_nour_readyframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_readyframe ();
	QCPP_DONEG();
}
void ad_nour_revealframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_revealframe ();
	QCPP_DONEG();
}
void ad_nour_awake ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_awake ();
	QCPP_DONEG();
}
void ad_monster_nour ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_nour ();
	QCPP_DONEG();
}
void ad_monster_vermis ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_vermis ();
	QCPP_DONEG();
}
} // namespace qct
