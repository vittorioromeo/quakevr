// ad_mon_bosseidolon.cpp -- the game code of QuakeC's ad/ad_mon_bosseidolon.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int ideal_yaw = 85;
constexpr int enemy = 75;
constexpr int oldorigin = 13;
constexpr int goalentity = 88;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int health = 48;
constexpr int ad_bosswavetrig = 3576;
constexpr int noise = 101;
constexpr int targetname = 91;
constexpr int ad_attachment2 = 3258;
constexpr int ad_bosswave = 3573;
constexpr int ad_attack_state = 3032;
constexpr int ad_enemytarget = 3376;
constexpr int ad_movetarget = 3064;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_finished = 3034;
constexpr int ad_walkframe = 3033;
constexpr int frame = 30;
constexpr int ad_enemydist = 3518;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int mdl = 496;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int angles = 19;
constexpr int skin = 31;
constexpr int state = 529;
constexpr int effects = 32;
constexpr int ad_pain_finished = 3035;
constexpr int takedamage = 59;
constexpr int yaw_speed = 86;
constexpr int max_health = 79;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int ad_pos3 = 3075;
constexpr int lip = 528;
constexpr int deadflag = 61;
constexpr int use = 43;
constexpr int style = 461;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_summon = 3394;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int flags = 76;
constexpr int velocity = 16;
constexpr int ad_liquidcheck = 3396;
constexpr int ad_liquidbase = 3395;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_gibhealth = 3231;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_resist_nails = 3622;
constexpr int ad_reflectnails = 3409;
constexpr int ad_reflectaxe = 3410;
constexpr int ad_bosswavetotal = 3574;
constexpr int ad_bosswaveqty = 3575;
constexpr int ad_th_checkattack = 3385;
constexpr int origin_z = 12;
constexpr int ad_movelast = 3315;
constexpr int origin = 10;
constexpr int ad_tetherrange = 3846;
constexpr int ad_message2 = 3217;
constexpr int ad_deathtarget = 3524;
constexpr int ad_target2 = 3220;
constexpr int target = 90;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib2frame = 3792;
constexpr int ad_gib1frame = 3791;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bboxtype = 3202;
constexpr int ad_bossflag = 3374;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_lastorigin = 3091;
constexpr int ad_ticktimer = 3375;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_infightextra = 3529;
constexpr int ad_stepc1 = 3563;
constexpr int ad_stepc2 = 3564;
constexpr int ad_stepc3 = 3565;
constexpr int ad_stepc4 = 3566;
constexpr int ad_stepc5 = 3567;
constexpr int ad_steptype = 3559;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int checkclient = 16;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int ChangeYaw = 43;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int traceline = 15;
constexpr int droptofloor = 30;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bosseidolon.qc:61
float ad_eidolon_angcheck (glm::vec3 ad_targorg, float ad_angdiff)
{
	QCPP_ENTERF(18875, 3);
	// self.ideal_yaw = vectoyaw(ad_targorg - self.origin);
	QBUILTIN(qb::vectoyaw, ad_targorg - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 605033, F(OFS_RETURN));
	// if ((self.ideal_yaw - ad_angdiff) > self.angles_y) return ad_TRUE;
	if ((E(G->self)->ideal_yaw - ad_angdiff) > E(G->self)->angles.y)
	{
		return QRET(G->TRUE_);
	}
	// else if ((self.ideal_yaw + ad_angdiff)<self.angles_y) return ad_TRUE;
	if ((E(G->self)->ideal_yaw + ad_angdiff) < E(G->self)->angles.y)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bosseidolon.qc:73
float ad_eidolon_FindTarget ()
{
	QCPP_ENTERF(18876, 3);
	float t0;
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
	// if (!ad_infront(ad_client)) return ad_FALSE;
	t0 = qc::ad_infront(ad_client);
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// self.enemy = ad_client;
	QSETI(G->self, fld::enemy, 605086, ad_client);
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 605089, E(G->self)->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	QSETI(G->self, fld::goalentity, 605092, E(G->self)->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 605099, F(OFS_RETURN));
	// if (self.style == ad_EIDOLON_PHASE1) return ad_FALSE;
	if (E(G->self)->style == G->TRUE_)
	{
		return QRET(0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 605106, G->time + 0.100000001f);
	// self.think = self.ad_th_run;  // Start running
	QSETI(G->self, fld::think, 605109, E(G->self)->ad_th_run);
	// ad_SUB_AttackFinished (1);   // wait a while before first attack
	qc::ad_SUB_AttackFinished(1.0f);
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bosseidolon.qc:118
void ad_eidolon_WaveSetupHP ()
{
	QCPP_ENTERF(18877, 4);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (E(G->self)->ad_bosswave >= E(G->self)->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		QSETF(G->self, fld::health, 605119, E(G->self)->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		QSETF(G->self, fld::ad_bosswavetrig, 605121, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (E(G->self)->ad_bosswavetotal - E(G->self)->ad_bosswave) + 1.0f;
		t0 = t0 * E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::health, 605130, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = E(G->self)->health - E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::ad_bosswavetrig, 605135, t0);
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

// ad/ad_mon_bosseidolon.qc:144
float ad_eidolon_WaveCheck ()
{
	QCPP_ENTERF(18878, 3);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		QSETI(G->self, fld::noise, 605172, QSTR(53425, ""));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			QSETI(G->self, fld::noise, 605178, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			QSETI(G->self, fld::noise, 605185, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			QSETI(G->self, fld::noise, 605192, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			QSETI(G->self, fld::noise, 605199, E(G->self)->noise4);
			break;
		}
		// if (self.noise != "") {
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			// self.ad_attachment2 = find(world, targetname, self.noise);
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->noise));
			QSETI(G->self, fld::ad_attachment2, 605208, I(OFS_RETURN));
			// if (self.ad_attachment2.ad_classtype == ad_CT_MONEIDOLONWAVE) {
			if (E(E(G->self)->ad_attachment2)->ad_classtype == G->ad_CT_MONEIDOLONWAVE)
			{
				// if (self.ad_attachment2.target != "")
				if (QI(QCPP_SNE(E(E(G->self)->ad_attachment2)->target, QSTR(53425, ""))))
				{
					// ad_trigger_strs(self.ad_attachment2.target, self);
					qc::ad_trigger_strs(QI(QF(E(E(G->self)->ad_attachment2)->target)), G->self);
				}
				// self.ad_th_summon();
				QCALLD(E(G->self)->ad_th_summon);
			}
			// self.ad_bosswave = self.ad_bosswave + 1;
		}
		QSETF(G->self, fld::ad_bosswave, 605226, E(G->self)->ad_bosswave + 1.0f);
		// ad_eidolon_WaveSetupHP();  // Reset trigger/hp
		qc::ad_eidolon_WaveSetupHP();
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bosseidolon.qc:179
void ad_EidolonCheckAttack ()
{
	QCPP_ENTERF(18879, 1);
	float ad_currentdist, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (ad_eidolon_WaveCheck() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_eidolon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen(E(G->self)->origin - E(E(G->self)->ad_movelast)->origin);
	// if (ad_currentdist > self.ad_tetherrange) {
	if (ad_currentdist > E(G->self)->ad_tetherrange)
	{
		// if (ad_enemy_vis) self.ad_attack_state = ad_AS_MELEE;
		if (G->ad_enemy_vis != 0.0f)
		{
			QSETF(G->self, fld::ad_attack_state, 605246, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_enemytarget = self.enemy;
		QSETI(G->self, fld::ad_enemytarget, 605250, E(G->self)->enemy);
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 605252, G->world);
		// self.goalentity = self.ad_movetarget = self.ad_movelast;
		t0 = QF(E(G->self)->ad_movelast);
		QSETI(G->self, fld::ad_movetarget, 605255, QI(t0));
		QSETI(G->self, fld::goalentity, 605257, QI(t0));
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 605259, G->TRUE_);
		// self.think = self.ad_th_walk;
		QSETI(G->self, fld::think, 605262, E(G->self)->ad_th_walk);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_CLOSEEIDO) {
	if (E(G->self)->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 605268, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (self.ad_enemydist < ad_MONAI_MEDIUMEIDO && random() < 0.75) {
		t0 = E(G->self)->ad_enemydist < G->ad_MONAI_MEDIUMEIDO;
		if (QI(t0))
		{
			t1 = QI(qbi::random() < 0.75f);
		}
		if (t0 && QF(t1))
		{
			// self.ad_attack_speed = (4 - ad_skill) * 0.75;
			QSETF(G->self, fld::ad_attack_speed, 605283, (4.0f - G->ad_skill) * 0.75f);
			// self.ad_attack_finished = time + self.ad_attack_speed + random();
			t0 = G->time + E(G->self)->ad_attack_speed;
			t0 = t0 + qbi::random();
			QSETF(G->self, fld::ad_attack_finished, 605289, t0);
			// self.ad_attack_state = ad_AS_MELEE;
			QSETF(G->self, fld::ad_attack_state, 605291, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_speed = (4 - ad_skill) * 1;
		QSETF(G->self, fld::ad_attack_speed, 605295, 4.0f - G->ad_skill);
		// self.ad_attack_finished = time + self.ad_attack_speed + random();
		t0 = G->time + E(G->self)->ad_attack_speed;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::ad_attack_finished, 605301, t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 605303, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:241
void ad_eidolon_idle ()
{
	QCPP_ENTERF(18880, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_walkframe == 1) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 605316, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 605320, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 14) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 14.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 605325, 0.0f);
	}
	// self.frame = $stand1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 605328, E(G->self)->ad_walkframe);
	// ad_eidolon_FindTarget ();
	qc::ad_eidolon_FindTarget();
	// if (self.style == ad_EIDOLON_PHASE1) {
	if (E(G->self)->style == G->TRUE_)
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 605335, G->time + 0.100000001f);
		// if (self.enemy.flags & ad_FL_CLIENT) {
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// if (ad_eidolon_angcheck(self.enemy.origin, 60))
			t0 = qc::ad_eidolon_angcheck(E(E(G->self)->enemy)->origin, 60.0f) != 0.0f;
			if (QI(t0))
			{
				// self.think = self.ad_th_walk;
				QSETI(G->self, fld::think, 605349, E(G->self)->ad_th_walk);
			}
			// };
		}
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:267
void ad_eidolon_stand1 ()
{
	QCPP_ENTERF(18881, 4);
	// void() ad_eidolon_stand1 = [ $stand1, ad_eidolon_idle ] {self.ad_walkframe = 0;};
	QCPP_STATE(0.0f, G->ad_eidolon_idle);
	QSETF(G->self, fld::ad_walkframe, 605353, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:279
void ad_eidolon_move (float ad_fstate)
{
	QCPP_ENTERF(18882, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 605361, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 605365, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 23) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 23.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 605370, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 605374);
	QCPP_STOREP(t1, QI(15.0f + E(G->self)->ad_walkframe));
	// if (self.frame == $walk1) ad_monster_idle_sound();
	if (E(G->self)->frame == 15.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.frame == $walk2 || self.frame == $walk14)
	t0 = E(G->self)->frame == 16.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->frame == 28.0f);
	}
	if (t0 || QF(t1))
	{
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// if (self.style == ad_EIDOLON_PHASE1) {
	if (E(G->self)->style == G->TRUE_)
	{
		// if (ad_eidolon_angcheck(self.enemy.origin, 10)) ChangeYaw();
		t0 = qc::ad_eidolon_angcheck(E(E(G->self)->enemy)->origin, 10.0f) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::ChangeYaw);
			// else {
			goto s605461;
		}
		// if (self.ad_walkframe < 4 || self.ad_walkframe > 20)
		t0 = E(G->self)->ad_walkframe < 4.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe > 20.0f);
		}
		if (!(t0 || QF(t1))) goto s605461;
		// self.think = self.ad_th_stand;
		QSETI(G->self, fld::think, 605408, E(G->self)->ad_th_stand);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.style == ad_EIDOLON_PHASE2 && ad_fstate == ad_EIDOLON_WALK) {
	if ((E(G->self)->style == G->VR_ATT_DAGGER_) && (ad_fstate == G->VR_ATT_DAGGER_))
	{
		// if (ad_eidolon_FindTarget ()) return;
		t0 = qc::ad_eidolon_FindTarget() != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = vlen(self.ad_movelast.origin - self.origin);
		F(OFS_RETURN) = qbi::vlen(E(E(G->self)->ad_movelast)->origin - E(G->self)->origin);
		QSETF(G->self, fld::ad_enemydist, 605425, F(OFS_RETURN));
		// if (self.ad_enemydist < ad_MONAI_SPAWNEIDO) {
		if (E(G->self)->ad_enemydist < G->VR_TD_FROM_)
		{
			// if (self.ad_enemytarget.flags & ad_FL_CLIENT) {
			if ((float)((int)E(E(G->self)->ad_enemytarget)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// self.enemy = self.ad_enemytarget;
				QSETI(G->self, fld::enemy, 605436, E(G->self)->ad_enemytarget);
				// self.ad_enemytarget = world;
				QSETI(G->self, fld::ad_enemytarget, 605438, G->world);
			}
			// if (ad_eidolon_angcheck(self.enemy.origin, 10)) ChangeYaw();
			t0 = qc::ad_eidolon_angcheck(E(E(G->self)->enemy)->origin, 10.0f) != 0.0f;
			if (QI(t0))
			{
				QBUILTIN(qb::ChangeYaw);
				// else self.think = self.ad_th_stand;
				goto s605461;
			}
			QSETI(G->self, fld::think, 605449, E(G->self)->ad_th_stand);
			// else ad_movetogoal(6);
			goto s605461;
		}
		qc::ad_movetogoal(6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_fstate == ad_EIDOLON_RUN && self.enemy) ad_ai_run(6);
	if ((ad_fstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && QF(E(G->self)->enemy))
	{
		qc::ad_ai_run(6.0f);
	}
	// };
s605461:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:330
void ad_eidolon_walk1 ()
{
	QCPP_ENTERF(18883, 3);
	// void() ad_eidolon_walk1 = [ $walk1, ad_eidolon_walk1 ] {ad_eidolon_move(ad_EIDOLON_WALK);};
	QCPP_STATE(15.0f, G->ad_eidolon_walk1);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL(605464, 1, qct::ad_eidolon_move);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:331
void ad_eidolon_run1 ()
{
	QCPP_ENTERF(18884, 3);
	// void() ad_eidolon_run1 = [ $walk1, ad_eidolon_run1 ] {ad_eidolon_move(ad_EIDOLON_RUN);};
	QCPP_STATE(15.0f, G->ad_eidolon_run1);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_CALL(605468, 1, qct::ad_eidolon_move);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:337
void ad_eidolon_create_attachment ()
{
	QCPP_ENTERF(18885, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 605473, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 605476, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 605479, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_EIDO1;
		QSETI(E(G->self)->ad_attachment, fld::mdl, 605482, G->ad_MODEL_PROJ_EIDO1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:349
void ad_eidolon_setup_attachment ()
{
	QCPP_ENTERF(18886, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) ad_eidolon_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_eidolon_create_attachment();
	}
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_attachment, fld::movetype, 605493, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_attachment, fld::solid, 605496, 0.0f);
	// setmodel(self.ad_attachment, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_EMPTY);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 605510, E(G->self)->angles);
	// self.ad_attachment.frame = self.ad_attachment.skin = 0;
	t0 = QF(E(G->self)->ad_attachment);
	QSETF(E(G->self)->ad_attachment, fld::skin, 605514, 0.0f);
	QSETF(QI(t0), fld::frame, 605516, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:369
void ad_eidolon_finish_attachment ()
{
	QCPP_ENTERF(18887, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 605525, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:378
void ad_eidolon_remove_attachment ()
{
	QCPP_ENTERF(18888, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 605531, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 605535, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:390
void ad_Fire_attackA (glm::vec3 ad_rockofs)
{
	QCPP_ENTERF(18889, 1);
	float ad_foffset, ad_offset, ad_shotcount;
	int t2, t3;
	glm::vec3 ad_org, ad_sorg, ad_dir, ad_offang, ad_avel, v0;
	// ad_eidolon_finish_attachment();
	qc::ad_eidolon_finish_attachment();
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
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rockofs);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 605554, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ad_foffset = 8;
	ad_foffset = 8.0f;
	// ad_offset = -ad_foffset; ad_shotcount = 3;
	ad_offset = 0.0f - ad_foffset;
	ad_shotcount = 3.0f;
	// while (ad_shotcount > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_shotcount > 0.0f)) break;
		// ad_offang = vectoangles ((self.enemy.origin-'0 0 24') - ad_org);
		ad_offang = QBUILTINV(qb::vectoangles, (E(E(G->self)->enemy)->origin - glm::vec3(0.0f, 0.0f, 24.0f)) - ad_org);
		// ad_offang_y = ad_offang_y + ad_offset;
		ad_offang.y = ad_offang.y + ad_offset;
		// makevectors (ad_offang);
		QBUILTIN(qb::makevectors, ad_offang);
		// ad_sorg = ad_org + v_up * (5 + random() * 10);
		t2 = QI(qbi::random() * 10.0f);
		ad_sorg = ad_org + (G->v_up * (5.0f + QF(t2)));
		// ad_dir = normalize (v_forward);
		ad_dir = qbi::normalize(G->v_forward);
		// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1; // Slight wiggle up/down
		t2 = QI(0.0f - ad_dir.z);
		t3 = QI(qbi::random() - 0.5f);
		ad_dir.z = QF(t2) + (QF(t3) * 0.100000001f);
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
		// self.ad_attack_speed = ad_SPEED_EIDOROCK + (ad_skill * ad_SPEED_EIDOSKILL) + random()*10;
		t2 = QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
		t3 = QI(qbi::random() * 10.0f);
		t2 = QI(QF(t2) + QF(t3));
		QSETF(G->self, fld::ad_attack_speed, 605593, QF(t2));
		// ad_Launch_Missile (ad_sorg, ad_dir, ad_avel, ad_CT_PROJ_EIDO1, self.ad_attack_speed );
		qc::ad_Launch_Missile(ad_sorg, ad_dir, ad_avel, G->ad_CT_PROJ_EIDO1, E(G->self)->ad_attack_speed);
		// ad_offset = ad_offset + ad_foffset;
		ad_offset = ad_offset + ad_foffset;
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:431
void ad_Setup_attackA (glm::vec3 ad_rockofs, float ad_rockframe)
{
	QCPP_ENTERF(18890, 2);
	int t0, t1, t2;
	glm::vec3 ad_org, v0;
	// if (!self.ad_attachment) ad_eidolon_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_eidolon_create_attachment();
	}
	// if (ad_rockframe == 0) {
	if (ad_rockframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 605611, G->TRUE_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 605614, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 605617, 0.0f);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// sound (self, ad_CHAN_WEAPON, "eidolon/attacka.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70145, "eidolon/attacka.wav"), 1.0f, G->TRUE_);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rockofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 605644, E(G->self)->angles);
	// self.ad_attachment.angles_x = random()*360;
	t0 = E(G->self)->ad_attachment;
	t1 = QI(qbi::random() * 360.0f);
	QSETF(t0, fld::angles, 605649, QF(t1));
	// self.ad_attachment.frame = ad_rockframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 605652, ad_rockframe);
	// ad_particle_explode(self.ad_attachment.origin, 10+random()*10, 0.5+random(), ad_PARTICLE_BURST_WHITE, 0);
	t0 = E(G->self)->ad_attachment;
	t1 = QI(qbi::random() * 10.0f);
	t1 = QI(10.0f + QF(t1));
	t2 = QI(0.5f + qbi::random());
	qc::ad_particle_explode(E(t0)->origin, QF(t1), QF(t2), G->QVR_VRBITS0_OFFHAND_RELOADING_, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:463
void ad_eidolon_attackA2 ()
{
	QCPP_ENTERF(18891, 3);
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 605672, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 605676, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 19) self.think = self.ad_th_run;
	if (E(G->self)->ad_walkframe > 19.0f)
	{
		QSETI(G->self, fld::think, 605682, E(G->self)->ad_th_run);
	}
	// self.frame = $spell1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 605686, 39.0f + E(G->self)->ad_walkframe);
	// if (self.frame < $spell14) ad_ai_face();
	if (E(G->self)->frame < 52.0f)
	{
		qc::ad_ai_face();
	}
	// if (self.frame == $spell3) ad_eidolon_setup_attachment();
	if (E(G->self)->frame == 41.0f)
	{
		qc::ad_eidolon_setup_attachment();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell4) ad_Setup_attackA('60 18 64',0);
	if (E(G->self)->frame == 42.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(60.0f, 18.0f, 64.0f), 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell5) ad_Setup_attackA('62 18 68',1);
	if (E(G->self)->frame == 43.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(62.0f, 18.0f, 68.0f), 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell6) ad_Setup_attackA('64 18 72',2);
	if (E(G->self)->frame == 44.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(64.0f, 18.0f, 72.0f), 2.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell7) ad_Setup_attackA('68 18 78',3);
	if (E(G->self)->frame == 45.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(68.0f, 18.0f, 78.0f), 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell8) ad_Setup_attackA('72 18 86',4);
	if (E(G->self)->frame == 46.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(72.0f, 18.0f, 86.0f), 4.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell9) ad_Setup_attackA('74 18 96',5);
	if (E(G->self)->frame == 47.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(74.0f, 18.0f, 96.0f), 5.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell10) ad_Setup_attackA('70 18 104',6);
	if (E(G->self)->frame == 48.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(70.0f, 18.0f, 104.0f), 6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell11) ad_Setup_attackA('72 18 112',7);
	if (E(G->self)->frame == 49.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(72.0f, 18.0f, 112.0f), 7.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell12) ad_Setup_attackA('73 18 112',7);
	if (E(G->self)->frame == 50.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(73.0f, 18.0f, 112.0f), 7.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $spell13) ad_Fire_attackA('73 18 112');
	if (E(G->self)->frame == 51.0f)
	{
		qc::ad_Fire_attackA(glm::vec3(73.0f, 18.0f, 112.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:492
void ad_eidolon_attackA1 ()
{
	QCPP_ENTERF(18892, 2);
	// void() ad_eidolon_attackA1 = [ $spell1, ad_eidolon_attackA2 ] {ad_ai_face();
	QCPP_STATE(39.0f, G->ad_eidolon_attackA2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1.5;
	QSETF(G->self, fld::ad_pain_finished, 605769, G->time + 1.5f);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 605771, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:502
void ad_eidolon_attackB1 ()
{
	QCPP_ENTERF(18893, 1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:510
void ad_Fire_attackC (glm::vec3 ad_rockofs)
{
	QCPP_ENTERF(18894, 2);
	int t0;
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
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs) + v_right*(ad_crandom()*8) + v_up*(ad_crandom()*16);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(ad_rockofs);
	t0 = QI(qc::ad_crandom() * 8.0f);
	v0 = v0 + (G->v_right * QF(t0));
	t0 = QI(qc::ad_crandom() * 16.0f);
	ad_org = v0 + (G->v_up * QF(t0));
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize(E(E(G->self)->enemy)->origin - ad_org);
	// ad_particle_explode(ad_org, 5 + rint(random()*5), 2, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_UPWARD);
	t0 = QI(5.0f + qbi::rint(qbi::random() * 5.0f));
	qc::ad_particle_explode(ad_org, QF(t0), 2.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 605813, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_EIDOSPIKE + (ad_skill * ad_SPEED_EIDOSKILLSP);
	QSETF(G->self, fld::ad_attack_speed, 605817, G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_GROCK, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_GROCK, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:530
void ad_eidolon_attackC2 ()
{
	QCPP_ENTERF(18895, 3);
	float t0;
	int t1;
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 605830, G->time + 0.0500000007f);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 605835, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 43) self.think = self.ad_th_run;
	if (E(G->self)->ad_walkframe > 43.0f)
	{
		QSETI(G->self, fld::think, 605841, E(G->self)->ad_th_run);
	}
	// self.frame = $breath1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 605845);
	QCPP_STOREP(t1, QI(156.0f + E(G->self)->ad_walkframe));
	// if (self.frame == $breath4)
	if (E(G->self)->frame == 159.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "eidolon/attackc.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(70173, "eidolon/attackc.wav"), 1.0f, G->TRUE_);
	}
	// if (self.frame > $breath17 && self.frame < $breath35)
	t0 = E(G->self)->frame > 172.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->frame < 190.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_Fire_attackC('56 0 44');
		qc::ad_Fire_attackC(glm::vec3(56.0f, 0.0f, 44.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:553
void ad_eidolon_attackC1 ()
{
	QCPP_ENTERF(18896, 2);
	// void() ad_eidolon_attackC1 = [ $breath1, ad_eidolon_attackC2 ] {ad_ai_face();
	QCPP_STATE(156.0f, G->ad_eidolon_attackC2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 2;
	QSETF(G->self, fld::ad_pain_finished, 605869, G->time + 2.0f);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 605871, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:563
void ad_eidolon_attackD1 ()
{
	QCPP_ENTERF(18897, 1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:571
void ad_Setup_attackE (glm::vec3 ad_rockofs, float ad_rockframe)
{
	QCPP_ENTERF(18898, 2);
	int t0, t1, t2;
	glm::vec3 ad_org, v0;
	// if (!self.ad_attachment) ad_eidolon_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_eidolon_create_attachment();
	}
	// if (ad_rockframe == 0) {
	if (ad_rockframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 605881, G->TRUE_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 605884, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 605887, 0.0f);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.skin = 1;
		QSETF(E(G->self)->ad_attachment, fld::skin, 605901, 1.0f);
		// sound (self, ad_CHAN_VOICE, "eidolon/attacke.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70177, "eidolon/attacke.wav"), 1.0f, G->TRUE_);
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
	}
	// if (ad_rockframe == 7) {
	if (ad_rockframe == 7.0f)
	{
		// ad_eidolon_finish_attachment();
		qc::ad_eidolon_finish_attachment();
		// if (self.ad_attachment2.ad_target2 != "")
		if (!QI(QCPP_SNE(E(E(G->self)->ad_attachment2)->ad_target2, QSTR(53425, "")))) goto s606000;
		// ad_trigger_strs(self.ad_attachment2.ad_target2, self);
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->ad_attachment2)->ad_target2)), G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rockofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 605938, E(G->self)->angles);
	// self.ad_attachment.angles_x = random()*360;
	t0 = E(G->self)->ad_attachment;
	t1 = QI(qbi::random() * 360.0f);
	QSETF(t0, fld::angles, 605943, QF(t1));
	// self.ad_attachment.frame = ad_rockframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 605946, ad_rockframe);
	// ad_particle_explode(self.ad_attachment.origin, 10+random()*10, 0.5+random(), ad_PARTICLE_BURST_BLUE, 0);
	t0 = E(G->self)->ad_attachment;
	t1 = QI(qbi::random() * 10.0f);
	t1 = QI(10.0f + QF(t1));
	t2 = QI(0.5f + qbi::random());
	qc::ad_particle_explode(E(t0)->origin, QF(t1), QF(t2), G->FL_CLIENT_, 0.0f);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 605962, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment)->origin.z);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment2.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment2)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment2.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment2)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment2.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(E(G->self)->ad_attachment2)->origin.z);
	// };
s606000:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:626
void ad_eidolon_attackE_firing ()
{
	QCPP_ENTERF(18899, 10);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606002, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 606006, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 19) {
	if (E(G->self)->ad_walkframe > 19.0f)
	{
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 606012, E(G->self)->ad_th_run);
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 606014, 0.0f);
		// ad_Resist_ChangeType(self, ad_FALSE);
		qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 606019, G->TRUE_);
		// self.goalentity = self.enemy;
		QSETI(G->self, fld::goalentity, 606022, E(G->self)->enemy);
	}
	// self.frame = $power1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 606026, 199.0f + E(G->self)->ad_walkframe);
	// if (self.frame == $power7) ad_Setup_attackE('68 16 84',0);
	if (E(G->self)->frame == 205.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(68.0f, 16.0f, 84.0f), 0.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $power8) ad_Setup_attackE('72 16 92',1);
	if (E(G->self)->frame == 206.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(72.0f, 16.0f, 92.0f), 1.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $power9) ad_Setup_attackE('74 16 94',2);
	if (E(G->self)->frame == 207.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(74.0f, 16.0f, 94.0f), 2.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $power10) ad_Setup_attackE('76 16 98',3);
	if (E(G->self)->frame == 208.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(76.0f, 16.0f, 98.0f), 3.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $power11) ad_Setup_attackE('76 16 102',4);
	if (E(G->self)->frame == 209.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(76.0f, 16.0f, 102.0f), 4.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $power12) ad_Setup_attackE('78 16 104',5);
	if (E(G->self)->frame == 210.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(78.0f, 16.0f, 104.0f), 5.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.frame == $power13) ad_Setup_attackE('80 16 104',7);
	if (E(G->self)->frame == 211.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(80.0f, 16.0f, 104.0f), 7.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:652
void ad_eidolon_attackE2 ()
{
	QCPP_ENTERF(18900, 4);
	// void() ad_eidolon_attackE2 = [ $power1, ad_eidolon_attackE_firing ] {
	QCPP_STATE(199.0f, G->ad_eidolon_attackE_firing);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 606078, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:657
void ad_eidolon_attackE_turning ()
{
	QCPP_ENTERF(18901, 7);
	float t0;
	int t1;
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 606082, G->time + 0.0500000007f);
	// if (ad_eidolon_angcheck(self.ad_attachment2.origin,5)) ChangeYaw();
	t0 = qc::ad_eidolon_angcheck(E(E(G->self)->ad_attachment2)->origin, 5.0f) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::ChangeYaw);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 606093, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 23) {
	if (E(G->self)->ad_walkframe > 23.0f)
	{
		// self.think = ad_eidolon_attackE2;
		QSETI(G->self, fld::think, 606098, G->ad_eidolon_attackE2);
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 606100, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 606104);
	QCPP_STOREP(t1, QI(15.0f + E(G->self)->ad_walkframe));
	// if (self.frame == $walk2 || self.frame == $walk14)
	t0 = E(G->self)->frame == 16.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->frame == 28.0f);
	}
	if (t0 || QF(t1))
	{
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// self.ad_enemydist = ad_range_distance(self.ad_attachment2, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->ad_attachment2)), G->cVR_OffHand);
	QSETF(G->self, fld::ad_enemydist, 606118, F(OFS_RETURN));
	// if (self.ad_enemydist > ad_MONAI_CLOSEEIDO) ad_movetogoal(6);
	if (E(G->self)->ad_enemydist > G->QVR_WPNFLAG_SSG_SPENT_)
	{
		qc::ad_movetogoal(6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_walkmove (self.ideal_yaw - 180, 3);
	qc::ad_walkmove(E(G->self)->ideal_yaw - 180.0f, 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:682
void ad_eidolon_attackE1 ()
{
	QCPP_ENTERF(18902, 4);
	int t0;
	// void() ad_eidolon_attackE1 = [ $walk1, ad_eidolon_attackE_turning ] {
	QCPP_STATE(15.0f, G->ad_eidolon_attackE_turning);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 606135, 0.0f);
	// self.goalentity = self.ad_attachment2;
	QSETI(G->self, fld::goalentity, 606138, E(G->self)->ad_attachment2);
	// self.yaw_speed = 6;  // Turning slowly
	QSETF(G->self, fld::yaw_speed, 606140, 6.0f);
	// self.ad_walkframe = 0;  // Reset animation counter
	QSETF(G->self, fld::ad_walkframe, 606142, 0.0f);
	// if (!ad_eidolon_angcheck(self.ad_attachment2.origin,5))
	t0 = QI(qc::ad_eidolon_angcheck(E(E(G->self)->ad_attachment2)->origin, 5.0f));
	if (!t0)
	{
		// self.think = ad_eidolon_attackE2;
		QSETI(G->self, fld::think, 606150, G->ad_eidolon_attackE2);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:699
void ad_eidolon_painA2 ()
{
	QCPP_ENTERF(18903, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606158, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 606162, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 8) {
	if (E(G->self)->ad_walkframe > 8.0f)
	{
		// self.frame = $painA8;
		QSETF(G->self, fld::frame, 606167, 226.0f);
		// self.think = ad_eidolon_run1;
		QSETI(G->self, fld::think, 606169, G->ad_eidolon_run1);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.frame = $painA1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 606174, 219.0f + E(G->self)->ad_walkframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:715
void ad_eidolon_painB2 ()
{
	QCPP_ENTERF(18904, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 606182, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 606186, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 19) {
	if (E(G->self)->ad_walkframe > 19.0f)
	{
		// self.frame = $painB20;
		QSETF(G->self, fld::frame, 606191, 247.0f);
		// self.think = ad_eidolon_run1;
		QSETI(G->self, fld::think, 606193, G->ad_eidolon_run1);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.frame = $painB1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 606198, 228.0f + E(G->self)->ad_walkframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:730
void ad_eidolon_painA1 ()
{
	QCPP_ENTERF(18905, 4);
	// void() ad_eidolon_painA1 = [ $painA1, ad_eidolon_painA2 ] {self.ad_walkframe = 0;};
	QCPP_STATE(219.0f, G->ad_eidolon_painA2);
	QSETF(G->self, fld::ad_walkframe, 606202, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:731
void ad_eidolon_painB1 ()
{
	QCPP_ENTERF(18906, 4);
	// void() ad_eidolon_painB1 = [ $painB1, ad_eidolon_painB2 ] {self.ad_walkframe = 0;};
	QCPP_STATE(228.0f, G->ad_eidolon_painB2);
	QSETF(G->self, fld::ad_walkframe, 606206, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:735
void ad_eidolon_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18907, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_eidolon_finish_attachment();
	qc::ad_eidolon_finish_attachment();
	// if (ad_eidolon_WaveCheck() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_eidolon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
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
			// if (random() < 0.7) ad_eidolon_painA1 (); // Short recoil
			t0 = qbi::random() < 0.699999988f;
			if (QI(t0))
			{
				qc::ad_eidolon_painA1();
				// };
				QCPP_LEAVE(); return;
			}
			// ad_eidolon_painB1 ();     // Long recoil
			qc::ad_eidolon_painB1();
			// self.ad_pain_finished = time + 2;  // long animation
			QSETF(G->self, fld::ad_pain_finished, 606240, G->time + 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:763
void ad_eidolon_explode ()
{
	QCPP_ENTERF(18908, 3);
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
	// ad_SpawnExplosion(ad_EXPLODE_PLASMA_BIG, self.origin, "eidolon/explode_death.wav");
	qc::ad_SpawnExplosion(G->IID_HORN_OF_CONJURING_, E(G->self)->origin, QSTR(70199, "eidolon/explode_death.wav"));
	// self.max_health = ad_MON_GIBEXPLOSION;
	QSETF(G->self, fld::max_health, 606276, G->CONTENT_SLIME_);
	// ad_ThrowGib(11, 10 + rint(random()*10)); // Small Golem rock
	t0 = QI(10.0f + qbi::rint(qbi::random() * 10.0f));
	qc::ad_ThrowGib(11.0f, QF(t0));
	// ad_ThrowGib(12, 10 + rint(random()*10)); // Large Golem rock
	t0 = QI(10.0f + qbi::rint(qbi::random() * 10.0f));
	qc::ad_ThrowGib(12.0f, QF(t0));
	// ad_ThrowGib(4, 5 + rint(random()*3));  // Some flesh bits
	t0 = QI(5.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(4.0f, QF(t0));
	// ad_ThrowGib(5, 5 + rint(random()*3));
	t0 = QI(5.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(5.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:792
void ad_eidolon_die2 ()
{
	QCPP_ENTERF(18909, 6);
	float t0;
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606308, G->time + 0.100000001f);
	// if (self.frame == $crouch3) self.solid = ad_SOLID_NOT;
	if (E(G->self)->frame == 89.0f)
	{
		QSETF(G->self, fld::solid, 606313, 0.0f);
	}
	// if (self.ad_walkframe < 30) {
	if (E(G->self)->ad_walkframe < 30.0f)
	{
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 606320, E(G->self)->ad_walkframe + 1.0f);
		// self.frame = $crouch1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 606324, 87.0f + E(G->self)->ad_walkframe);
		// };
		QCPP_LEAVE(); return;
	}
	// self.frame = $crouch30;
	QSETF(G->self, fld::frame, 606327, 116.0f);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// ad_particle_implode(self.origin, 20+random()*20, 100, 100, ad_PARTICLE_BURST_WHITE);
		t0 = qbi::random() * 20.0f;
		qc::ad_particle_implode(E(G->self)->origin, 20.0f + t0, 100.0f, 100.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// else {
		// ad_SpawnProjectileSmoke(self.origin, 150, 100, 300);
	}
	else
	{
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 100.0f, 300.0f);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_WHITE);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (random() < 0.5) {
	}
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.pos1 = self.origin - '0 0 16';
		QSETV3(G->self, fld::pos1, 606360, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f));
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		QSETV3(G->self, fld::pos2, 606366, QV(OFS_RETURN));
		// self.pos2_z = 25 + random()*25; // Always up!
		t0 = qbi::random() * 25.0f;
		QSETF(G->self, fld::pos2_z, 606371, 25.0f + t0);
		// self.ad_pos3 = normalize(self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos2));
		QSETV3(G->self, fld::ad_pos3, 606375, QV(OFS_RETURN));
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
			// if (random() < 0.5) sound (self, ad_CHAN_BODY, "eidolon/elec_arch1.wav", 1, ad_ATTN_NORM);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70200, "eidolon/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, "eidolon/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70201, "eidolon/elec_arch2.wav"), 1.0f, G->TRUE_);
				// self.lip = self.lip + 1;
			}
		}
	}
	QSETF(G->self, fld::lip, 606437, E(G->self)->lip + 1.0f);
	// self.nextthink = time + 0.1; // Slow down to regular time
	QSETF(G->self, fld::nextthink, 606440, G->time + 0.100000001f);
	// if (self.lip == 26) sound (self, ad_CHAN_AUTO, "eidolon/implode_death.wav", 1, ad_ATTN_NONE);
	if (E(G->self)->lip == 26.0f)
	{
		qc::sound(G->self, G->cVR_OffHand, QSTR(70202, "eidolon/implode_death.wav"), 1.0f, G->cVR_OffHand);
	}
	// if (self.lip > 40) ad_eidolon_explode();
	if (E(G->self)->lip > 40.0f)
	{
		qc::ad_eidolon_explode();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:849
void ad_eidolon_die1 ()
{
	QCPP_ENTERF(18910, 6);
	// void() ad_eidolon_die1 = [ $crouch1, ad_eidolon_die2 ] {
	QCPP_STATE(87.0f, G->ad_eidolon_die2);
	// self.ad_walkframe = self.lip = 0;
	QSETF(G->self, fld::lip, 606457, 0.0f);
	QSETF(G->self, fld::ad_walkframe, 606459, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:855
void ad_eidolon_die ()
{
	QCPP_ENTERF(18911, 5);
	// self.deadflag = ad_DEAD_DEAD;  // the rock finally crashed
	QSETF(G->self, fld::deadflag, 606462, G->VR_ATT_DAGGER_);
	// self.effects = 0;    // Remove effects on death
	QSETF(G->self, fld::effects, 606464, 0.0f);
	// ad_eidolon_finish_attachment(); // Remove any attachments
	qc::ad_eidolon_finish_attachment();
	// ad_eidolon_remove_attachment();
	qc::ad_eidolon_remove_attachment();
	// sound (self, ad_CHAN_VOICE, "eidolon/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(70203, "eidolon/death.wav"), 1.0f, G->TRUE_);
	// ad_eidolon_die1 ();
	qc::ad_eidolon_die1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:869
void ad_eidolon_free2 ()
{
	QCPP_ENTERF(18912, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606481, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 606485, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 27) {
	if (E(G->self)->ad_walkframe > 27.0f)
	{
		// self.yaw_speed = 20;   // Average Speed
		QSETF(G->self, fld::yaw_speed, 606490, 20.0f);
		// ad_Resist_ChangeType(self, ad_FALSE); // Default resistance
		qc::ad_Resist_ChangeType(G->self, G->cVR_OffHand);
		// self.think = self.ad_th_run;  // Start running!
		QSETI(G->self, fld::think, 606496, E(G->self)->ad_th_run);
	}
	// self.frame = $howl1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 606500, 59.0f + E(G->self)->ad_walkframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:886
void ad_eidolon_free1 ()
{
	QCPP_ENTERF(18913, 9);
	// void() ad_eidolon_free1 = [ $howl1, ad_eidolon_free2 ] {
	QCPP_STATE(59.0f, G->ad_eidolon_free2);
	// self.takedamage = ad_DAMAGE_YES;  // Enable resistance effects
	QSETF(G->self, fld::takedamage, 606504, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_sight_sound)), 1.0f, G->TRUE_);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 606512, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:896
void ad_eidolon_wakeup ()
{
	QCPP_ENTERF(18914, 32);
	// self.use = ad_SUB_Null;   // No more triggers
	QSETI(G->self, fld::use, 606515, G->ad_SUB_Null);
	// self.style = ad_EIDOLON_PHASE2; // Free to fight
	QSETF(G->self, fld::style, 606517, G->VR_ATT_DAGGER_);
	// self.ad_th_stand = ad_eidolon_stand1;
	QSETI(G->self, fld::ad_th_stand, 606519, G->ad_eidolon_stand1);
	// self.ad_th_walk = ad_eidolon_walk1;
	QSETI(G->self, fld::ad_th_walk, 606521, G->ad_eidolon_walk1);
	// self.ad_th_run = ad_eidolon_run1;
	QSETI(G->self, fld::ad_th_run, 606523, G->ad_eidolon_run1);
	// self.ad_th_melee = ad_eidolon_attackC1;
	QSETI(G->self, fld::ad_th_melee, 606525, G->ad_eidolon_attackC1);
	// self.ad_th_missile = ad_eidolon_attackA1;
	QSETI(G->self, fld::ad_th_missile, 606527, G->ad_eidolon_attackA1);
	// self.ad_th_summon = ad_eidolon_attackE1;
	QSETI(G->self, fld::ad_th_summon, 606529, G->ad_eidolon_attackE1);
	// self.ad_th_pain = ad_eidolon_pain;
	QSETI(G->self, fld::ad_th_pain, 606531, G->ad_eidolon_pain);
	// self.ad_th_die = ad_eidolon_die;
	QSETI(G->self, fld::ad_th_die, 606533, G->ad_eidolon_die);
	// self.ad_pain_finished = time + 3;  // Make pain go away
	QSETF(G->self, fld::ad_pain_finished, 606536, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	QSETF(G->self, fld::ad_attack_finished, 606539, G->time + 2.0f);
	// self.think = ad_eidolon_free1;
	QSETI(G->self, fld::think, 606541, G->ad_eidolon_free1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606544, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:920
void ad_eidolon_start ()
{
	QCPP_ENTERF(18915, 13);
	int t0;
	// self.use = ad_SUB_Null;   // Suppress trigger events
	QSETI(G->self, fld::use, 606547, G->ad_SUB_Null);
	// self.style = ad_EIDOLON_PHASE1; // Trapped in cage
	QSETF(G->self, fld::style, 606549, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 606551, G->FL_MONSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 606553, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 606555, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.yaw_speed = 6;    // Really slow while in cage
	QSETF(G->self, fld::yaw_speed, 606567, 6.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity, 606569, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 606571, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	QSETF(G->self, fld::ad_liquidcheck, 606573, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 606575, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	QSETF(G->self, fld::ad_dmgtimeframe, 606577, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 606579, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 606581, 0.0f);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	QSETF(G->self, fld::takedamage, 606583, 0.0f);
	// self.ad_gibhealth = -1000;   // Special death sequence
	QSETF(G->self, fld::ad_gibhealth, 606585, -1000.0f);
	// self.ad_pain_finished = self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 606587, 0.0f);
	QSETF(G->self, fld::ad_pain_finished, 606589, 0.0f);
	// self.ad_resist_shells = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 606591, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 606593, 0.0f);
	// self.ad_resist_nails = self.ad_resist_rockets = 0.75;
	QSETF(G->self, fld::ad_resist_rockets, 606595, 0.75f);
	QSETF(G->self, fld::ad_resist_nails, 606597, 0.75f);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 606599, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	QSETF(G->self, fld::ad_reflectaxe, 606601, G->TRUE_);
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save(G->self);
	// ad_Resist_ChangeType(self,ad_TRUE); // resist everything
	qc::ad_Resist_ChangeType(G->self, G->TRUE_);
	// self.ad_bosswave = 1;
	QSETF(G->self, fld::ad_bosswave, 606608, 1.0f);
	// self.ad_bosswavetotal = 5;
	QSETF(G->self, fld::ad_bosswavetotal, 606610, 5.0f);
	// self.ad_bosswaveqty = 500;
	QSETF(G->self, fld::ad_bosswaveqty, 606612, 500.0f);
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI(E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty);
	QSETF(G->self, fld::max_health, 606617, QF(t0));
	// ad_eidolon_WaveSetupHP();
	qc::ad_eidolon_WaveSetupHP();
	// self.ad_th_checkattack = ad_EidolonCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 606620, G->ad_EidolonCheckAttack);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_run, 606622, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 606624, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_stand, 606626, G->ad_SUB_Null);
	// self.ad_th_missile = self.ad_th_die = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_die, 606628, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_missile, 606630, G->ad_SUB_Null);
	// self.ad_th_pain = ad_SUB_Null_pain;
	QSETI(G->self, fld::ad_th_pain, 606632, G->ad_SUB_Null_pain);
	// self.origin_z = self.origin_z + 1;
	QSETF(G->self, fld::origin_z, 606636, E(G->self)->origin.z + 1.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if (!ad_walkmove(0,0)) {
	t0 = QI(qc::ad_walkmove(0.0f, 0.0f));
	if (!t0)
	{
		// dprint ("\b[STUCK]\b "); dprint (self.classname);
		QBUILTIN(qb::dprint, QSTR(68037, "....... "));
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint (" at "); dprint (vtos(self.origin));
		QBUILTIN(qb::dprint, QSTR(53810, " at "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		// dprint ("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// self.ad_movelast = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_movelast, 606662, I(OFS_RETURN));
	// self.ad_movelast.owner = self;
	QSETI(E(G->self)->ad_movelast, fld::owner, 606665, G->self);
	// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
	QSETF(E(G->self)->ad_movelast, fld::ad_classtype, 606668, G->ad_CT_TETHERENT);
	// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_movelast, fld::movetype, 606671, 0.0f);
	// self.ad_movelast.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_movelast, fld::solid, 606674, 0.0f);
	// self.ad_movelast.origin = self.origin;
	QSETV3(E(G->self)->ad_movelast, fld::origin, 606678, E(G->self)->origin);
	// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_movelast), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_spawn_marker(self.ad_movelast.origin+'0 0 8', ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(E(G->self)->ad_movelast)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_MONAI_MAXEIDO;
	if (E(G->self)->ad_tetherrange < 32.0f)
	{
		QSETF(G->self, fld::ad_tetherrange, 606692, G->ad_MONAI_MAXEIDO);
	}
	// self.ad_message2 = self.target;
	QSETI(G->self, fld::ad_message2, 606695, E(G->self)->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	QSETI(G->self, fld::ad_deathtarget, 606697, QSTR(53425, ""));
	QSETI(G->self, fld::ad_target2, 606699, QSTR(53425, ""));
	QSETI(G->self, fld::target, 606701, QSTR(53425, ""));
	// self.ad_th_stand = ad_eidolon_stand1;
	QSETI(G->self, fld::ad_th_stand, 606703, G->ad_eidolon_stand1);
	// self.ad_th_walk = self.ad_th_run = ad_eidolon_walk1;
	QSETI(G->self, fld::ad_th_run, 606705, G->ad_eidolon_walk1);
	QSETI(G->self, fld::ad_th_walk, 606707, G->ad_eidolon_walk1);
	// self.think = self.ad_th_stand;
	QSETI(G->self, fld::think, 606710, E(G->self)->ad_th_stand);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 606713, G->time + 0.100000001f);
	// self.use = ad_eidolon_wakeup;
	QSETI(G->self, fld::use, 606715, G->ad_eidolon_wakeup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:1007
void ad_monster_eidolon ()
{
	QCPP_ENTERF(18916, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_bosseidolon.mdl";
	QSETI(G->self, fld::mdl, 606722, QSTR(70204, "progs/mon_bosseidolon.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_PROJ_EIDO1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_EIDO1);
	// precache_model (ad_MODEL_PROJ_GROCK1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK1);
	// precache_model (ad_MODEL_PROJ_GROCK2);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK2);
	// self.ad_gib1mdl = ad_MODEL_PROJ_GROCK1; // small golem rock
	QSETI(G->self, fld::ad_gib1mdl, 606732, G->ad_MODEL_PROJ_GROCK1);
	// self.ad_gib2mdl = ad_MODEL_PROJ_GROCK2; // medium golem rock
	QSETI(G->self, fld::ad_gib2mdl, 606734, G->ad_MODEL_PROJ_GROCK2);
	// self.ad_gib1frame = self.ad_gib2frame = 9;
	QSETF(G->self, fld::ad_gib2frame, 606736, 9.0f);
	QSETF(G->self, fld::ad_gib1frame, 606738, 9.0f);
	// self.ad_idle_sound = "eidolon/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 606740, QSTR(70205, "eidolon/idle1.wav"));
	// self.ad_idle_sound2 = "eidolon/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 606742, QSTR(70206, "eidolon/idle2.wav"));
	// self.ad_pain_sound = "eidolon/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 606744, QSTR(70207, "eidolon/pain.wav"));
	// self.ad_sight_sound = "eidolon/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 606746, QSTR(70208, "eidolon/sight.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("eidolon/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70203, "eidolon/death.wav"));
	// precache_sound ("eidolon/explode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70199, "eidolon/explode_death.wav"));
	// precache_sound ("eidolon/implode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70202, "eidolon/implode_death.wav"));
	// precache_sound ("eidolon/elec_arch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70200, "eidolon/elec_arch1.wav"));
	// precache_sound ("eidolon/elec_arch2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70201, "eidolon/elec_arch2.wav"));
	// precache_sound ("eidolon/attacka.wav");
	QBUILTIN(qb::precache_sound, QSTR(70145, "eidolon/attacka.wav"));
	// precache_sound ("eidolon/rock_hit1.wav");
	QBUILTIN(qb::precache_sound, QSTR(67652, "eidolon/rock_hit1.wav"));
	// precache_sound ("eidolon/rock_hit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(67653, "eidolon/rock_hit2.wav"));
	// precache_sound ("eidolon/attackc.wav");
	QBUILTIN(qb::precache_sound, QSTR(70173, "eidolon/attackc.wav"));
	// precache_sound (ad_SOUND_IMP_ROCK1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK1);
	// precache_sound (ad_SOUND_IMP_ROCK2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK2);
	// precache_sound (ad_SOUND_IMP_ROCK3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK3);
	// precache_sound (ad_SOUND_IMP_ROCK4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK4);
	// precache_sound ("eidolon/attacke.wav");
	QBUILTIN(qb::precache_sound, QSTR(70177, "eidolon/attacke.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 606784, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 606786, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	QSETV3(G->self, fld::ad_bbmins, 606788, glm::vec3(-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 128';
	QSETV3(G->self, fld::ad_bbmaxs, 606790, glm::vec3(32.0f, 32.0f, 128.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	QSETF(G->self, fld::ad_bboxtype, 606792, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 606794, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 606796, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	QSETF(G->self, fld::ad_poisonous, 606798, 0.0f);
	// self.ad_deathstring = " was pulverized by the Sculptor\n";
	QSETI(G->self, fld::ad_deathstring, 606800, QSTR(70212, " was pulverized by the Sculptor\n"));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	QSETV3(G->self, fld::ad_lastorigin, 606803, E(G->self)->origin);
	// self.ad_ticktimer = 0.05;   // Model animations at 20fps
	QSETF(G->self, fld::ad_ticktimer, 606805, 0.0500000007f);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// self.health = self.max_health = ad_MEGADEATH;
	QSETF(G->self, fld::max_health, 606809, G->ad_MEGADEATH);
	QSETF(G->self, fld::health, 606811, G->ad_MEGADEATH);
	// self.ad_pain_finished = time + ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_pain_finished, 606814, G->time + G->ad_LARGE_TIMER);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	QSETF(G->self, fld::takedamage, 606816, 0.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 606818, 0.0f);
	// self.ad_pain_flinch = 200;   // 1/2 Shambler level
	QSETF(G->self, fld::ad_pain_flinch, 606820, 200.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	QSETF(G->self, fld::ad_pain_timeout, 606822, 2.0f);
	// self.ad_infightextra = 3;   // Crazy damage, noinfighting
	QSETF(G->self, fld::ad_infightextra, 606824, 3.0f);
	// self.skin = 1;     // New rocky skin
	QSETF(G->self, fld::skin, 606826, 1.0f);
	// self.ad_stepc1 = "eidolon/footstep1.wav";
	QSETI(G->self, fld::ad_stepc1, 606828, QSTR(70213, "eidolon/footstep1.wav"));
	// self.ad_stepc2 = "eidolon/footstep2.wav";
	QSETI(G->self, fld::ad_stepc2, 606830, QSTR(70214, "eidolon/footstep2.wav"));
	// self.ad_stepc3 = "eidolon/footstep3.wav";
	QSETI(G->self, fld::ad_stepc3, 606832, QSTR(70215, "eidolon/footstep3.wav"));
	// self.ad_stepc4 = "eidolon/footstep4.wav";
	QSETI(G->self, fld::ad_stepc4, 606834, QSTR(70216, "eidolon/footstep4.wav"));
	// self.ad_stepc5 = "eidolon/footstep1.wav";
	QSETI(G->self, fld::ad_stepc5, 606836, QSTR(70213, "eidolon/footstep1.wav"));
	// precache_sound (self.ad_stepc1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc1));
	// precache_sound (self.ad_stepc2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc2));
	// precache_sound (self.ad_stepc3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc3));
	// precache_sound (self.ad_stepc4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc4));
	// precache_sound (self.ad_stepc5);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_stepc5));
	// self.ad_steptype = ad_FS_TYPECUSTOM;
	QSETF(G->self, fld::ad_steptype, 606848, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_classtype = ad_CT_MONEIDOLON;
	QSETF(G->self, fld::ad_classtype, 606850, G->ad_CT_MONEIDOLON);
	// self.ad_classgroup = ad_CG_STONE;
	QSETF(G->self, fld::ad_classgroup, 606852, G->ad_CG_STONE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 606854, G->TRUE_);
	// self.style = 0;
	QSETF(G->self, fld::style, 606856, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[EIDO_BOSS]\b Missing trigger name!\n");
		QBUILTIN(qb::dprint, QSTR(70217, "........... Missing trigger name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_eidolon_start;
	QSETI(G->self, fld::use, 606868, G->ad_eidolon_start);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bosseidolon.qc:1120
void ad_monster_eidolon_wavetrig ()
{
	QCPP_ENTERF(18917, 12);
	// self.ad_classtype = ad_CT_MONEIDOLONWAVE;
	QSETF(G->self, fld::ad_classtype, 606871, G->ad_CT_MONEIDOLONWAVE);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 606873, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 606875, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 606877, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_eidolon_angcheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_eidolon_angcheck (QV(OFS_PARM0), F(OFS_PARM1));
}
void ad_eidolon_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_eidolon_FindTarget ();
}
void ad_eidolon_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_eidolon_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_eidolon_WaveCheck ();
}
void ad_EidolonCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_EidolonCheckAttack ();
	QCPP_DONEG();
}
void ad_eidolon_idle ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_idle ();
	QCPP_DONEG();
}
void ad_eidolon_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_stand1 ();
	QCPP_DONEG();
}
void ad_eidolon_move ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_move (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_eidolon_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_walk1 ();
	QCPP_DONEG();
}
void ad_eidolon_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_run1 ();
	QCPP_DONEG();
}
void ad_eidolon_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_create_attachment ();
	QCPP_DONEG();
}
void ad_eidolon_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_setup_attachment ();
	QCPP_DONEG();
}
void ad_eidolon_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_finish_attachment ();
	QCPP_DONEG();
}
void ad_eidolon_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_remove_attachment ();
	QCPP_DONEG();
}
void ad_Fire_attackA ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_attackA (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Setup_attackA ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_attackA (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_eidolon_attackA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackA2 ();
	QCPP_DONEG();
}
void ad_eidolon_attackA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackA1 ();
	QCPP_DONEG();
}
void ad_eidolon_attackB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackB1 ();
	QCPP_DONEG();
}
void ad_Fire_attackC ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_attackC (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_eidolon_attackC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackC2 ();
	QCPP_DONEG();
}
void ad_eidolon_attackC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackC1 ();
	QCPP_DONEG();
}
void ad_eidolon_attackD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackD1 ();
	QCPP_DONEG();
}
void ad_Setup_attackE ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_attackE (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_eidolon_attackE_firing ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE_firing ();
	QCPP_DONEG();
}
void ad_eidolon_attackE2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE2 ();
	QCPP_DONEG();
}
void ad_eidolon_attackE_turning ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE_turning ();
	QCPP_DONEG();
}
void ad_eidolon_attackE1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE1 ();
	QCPP_DONEG();
}
void ad_eidolon_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painA2 ();
	QCPP_DONEG();
}
void ad_eidolon_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painB2 ();
	QCPP_DONEG();
}
void ad_eidolon_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painA1 ();
	QCPP_DONEG();
}
void ad_eidolon_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painB1 ();
	QCPP_DONEG();
}
void ad_eidolon_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_eidolon_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_explode ();
	QCPP_DONEG();
}
void ad_eidolon_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_die2 ();
	QCPP_DONEG();
}
void ad_eidolon_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_die1 ();
	QCPP_DONEG();
}
void ad_eidolon_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_die ();
	QCPP_DONEG();
}
void ad_eidolon_free2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_free2 ();
	QCPP_DONEG();
}
void ad_eidolon_free1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_free1 ();
	QCPP_DONEG();
}
void ad_eidolon_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_wakeup ();
	QCPP_DONEG();
}
void ad_eidolon_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_start ();
	QCPP_DONEG();
}
void ad_monster_eidolon ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eidolon ();
	QCPP_DONEG();
}
void ad_monster_eidolon_wavetrig ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eidolon_wavetrig ();
	QCPP_DONEG();
}
} // namespace qct
