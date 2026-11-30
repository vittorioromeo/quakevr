// ad_mon_seeker.cpp -- the game code of QuakeC's ad/ad_mon_seeker.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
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
constexpr int alpha = 662;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int skin = 31;
constexpr int gravity = 2784;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int think = 44;
constexpr int ad_attachment = 3257;
constexpr int state = 529;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int ad_attack_timer = 3424;
constexpr int ad_walkframe = 3033;
constexpr int distance = 539;
constexpr int lefty = 471;
constexpr int ad_pain_finished = 3035;
constexpr int ad_attack_speed = 3422;
constexpr int ad_enemydist = 3518;
constexpr int ad_weaponstate = 3462;
constexpr int ad_gib2origin = 3800;
constexpr int ad_gib1origin = 3797;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_part_active = 3711;
constexpr int ad_spr_frame = 3747;
constexpr int ad_part_vol = 3765;
constexpr int ad_part_limit = 3749;
constexpr int ad_part_life = 3750;
constexpr int ad_part_ofs = 3751;
constexpr int ad_part_vel = 3758;
constexpr int ad_part_emitter = 3704;
constexpr int use = 43;
constexpr int spawnflags = 89;
constexpr int ad_target2 = 3220;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int takedamage = 59;
constexpr int ad_reflectaxe = 3410;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_weaponglow = 3464;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_gib1frame = 3791;
constexpr int ad_gibtype = 3819;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_blockudeath = 3820;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_death_dmg = 3499;
constexpr int ad_bouncegrenade = 3406;
constexpr int ad_bleedcolour = 3243;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_resist_cells = 3624;
constexpr int ad_stepc1 = 3563;
constexpr int ad_stepc2 = 3564;
constexpr int ad_stepc3 = 3565;
constexpr int ad_stepc4 = 3566;
constexpr int ad_stepc5 = 3567;
constexpr int ad_steptype = 3559;
constexpr int ad_think1 = 3067;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_seeker.qc:94
void ad_seek_sparks_fade1 ()
{
	QCPP_ENTERF(17017, 7);
	// void() ad_seek_sparks_fade1 = [0, ad_seek_sparks_fade2] {self.alpha = 0.8; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_seek_sparks_fade2);
	QSETF(G->self, fld::alpha, 580014, 0.800000012f);
	QSETF(G->self, fld::nextthink, 580017, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:95
void ad_seek_sparks_fade2 ()
{
	QCPP_ENTERF(17018, 7);
	// void() ad_seek_sparks_fade2 = [0, ad_seek_sparks_fade3] {self.alpha = 0.6; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_seek_sparks_fade3);
	QSETF(G->self, fld::alpha, 580021, 0.600000024f);
	QSETF(G->self, fld::nextthink, 580024, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:96
void ad_seek_sparks_fade3 ()
{
	QCPP_ENTERF(17019, 7);
	// void() ad_seek_sparks_fade3 = [0, ad_seek_sparks_fade4] {self.alpha = 0.4; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_seek_sparks_fade4);
	QSETF(G->self, fld::alpha, 580028, 0.400000006f);
	QSETF(G->self, fld::nextthink, 580031, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:97
void ad_seek_sparks_fade4 ()
{
	QCPP_ENTERF(17020, 7);
	// void() ad_seek_sparks_fade4 = [0, ad_SUB_Remove] {self.alpha = 0.2; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_SUB_Remove);
	QSETF(G->self, fld::alpha, 580035, 0.200000003f);
	QSETF(G->self, fld::nextthink, 580038, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:100
void ad_seek_spark ()
{
	QCPP_ENTERF(17021, 3);
	float ad_loopvar, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int ad_spark;
	glm::vec3 v0;
	// if (self.state == ad_SEEKER_ARMS_BOTH) return;
	if (E(G->self)->state == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (random() > 0.1 && !self.enemy) return;
	t0 = qbi::random() > 0.100000001f;
	if (QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(G->self)->enemy));
	}
	if (t0 && QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if (random() > 0.4 && self.enemy) return;
	t0 = qbi::random() > 0.400000006f;
	if (t0 && QF(E(G->self)->enemy))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 580061, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_BODY, self.noise3, 1, ad_ATTN_STATIC);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise3)), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// if (self.state == ad_SEEKER_ARMS_LEFT) {
	if (E(G->self)->state == G->TRUE_)
	{
		// self.pos1 = self.origin + ad_attack_vector('-4 -30 48');
		v0 = E(G->self)->origin;
		v0 = v0 + qc::ad_attack_vector(glm::vec3(-4.0f, -30.0f, 48.0f));
		QSETV3(G->self, fld::pos1, 580078, v0);
		// self.pos2 = -v_right*25;
		QSETV3(G->self, fld::pos2, 580082, (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right) * 25.0f);
		// else {
		// self.pos1 = self.origin + ad_attack_vector('-4 30 48');
	}
	else
	{
		v0 = E(G->self)->origin;
		v0 = v0 + qc::ad_attack_vector(glm::vec3(-4.0f, 30.0f, 48.0f));
		QSETV3(G->self, fld::pos1, 580089, v0);
		// self.pos2 = v_right*25;
		QSETV3(G->self, fld::pos2, 580092, G->v_right * 25.0f);
		// ad_loopvar = rint(5 + random()*5);
	}
	t0 = qbi::random() * 5.0f;
	ad_loopvar = qbi::rint(5.0f + t0);
	// while (ad_loopvar > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopvar > 0.0f)) break;
		// ad_spark = spawn();
		ad_spark = QBUILTINI(qb::spawn);
		// ad_spark.ad_classtype = ad_CT_TEMPSPARK;
		QSETF(ad_spark, fld::ad_classtype, 580103, G->ad_CT_TEMPSPARK);
		// ad_spark.ad_classgroup = ad_CG_TEMPENT;
		QSETF(ad_spark, fld::ad_classgroup, 580105, G->ad_CG_TEMPENT);
		// ad_spark.owner = self;
		QSETI(ad_spark, fld::owner, 580107, G->self);
		// ad_spark.movetype = ad_MOVETYPE_BOUNCE;
		QSETF(ad_spark, fld::movetype, 580109, G->MOVETYPE_BOUNCE_);
		// ad_spark.solid = ad_SOLID_TRIGGER;
		QSETF(ad_spark, fld::solid, 580111, G->TRUE_);
		// setmodel (ad_spark, self.noise2);
		QBUILTIN(qb::setmodel, ad_spark, QF(E(G->self)->noise2));
		// setorigin (ad_spark, self.pos1);
		QBUILTIN(qb::setorigin, ad_spark, E(G->self)->pos1);
		// setsize (ad_spark, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_spark, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_spark.skin = rint(random()*3);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
		QSETF(ad_spark, fld::skin, 580126, F(OFS_RETURN));
		// ad_spark.gravity = 0.3;
		QSETF(ad_spark, fld::gravity, 580128, 0.300000012f);
		// ad_spark.velocity = ad_vecrand(0,25,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 25.0f, G->TRUE_));
		QSETV3(ad_spark, fld::velocity, 580134, QV(OFS_RETURN));
		// ad_spark.velocity = ad_spark.velocity + self.pos2;
		QSETV3(ad_spark, fld::velocity, 580139, E(ad_spark)->velocity + E(G->self)->pos2);
		// ad_spark.avelocity = '300 300 300';
		QSETV3(ad_spark, fld::avelocity, 580141, glm::vec3(300.0f, 300.0f, 300.0f));
		// ad_spark.nextthink = time + 0.5 + 1.5*random();
		t0 = G->time + 0.5f;
		t1 = QI(1.5f * qbi::random());
		t0 = t0 + QF(t1);
		QSETF(ad_spark, fld::nextthink, 580147, t0);
		// ad_spark.think = ad_seek_sparks_fade1;
		QSETI(ad_spark, fld::think, 580149, G->ad_seek_sparks_fade1);
		// if (ad_engine == ad_ENG_DPEXT) ad_spark.effects = ad_spark.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			QSETF(ad_spark, fld::effects, 580155, E(ad_spark)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_loopvar = ad_loopvar - 1;
		ad_loopvar = ad_loopvar - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:156
void ad_seek_create_attachment ()
{
	QCPP_ENTERF(17022, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 580163, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 580166, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 580169, G->VR_WZ_REACH_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:167
void ad_seek_finish_attachment ()
{
	QCPP_ENTERF(17023, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 580178, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:176
void ad_seek_remove_attachment ()
{
	QCPP_ENTERF(17024, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 580184, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 580188, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:185
void ad_seek_setup_attachment ()
{
	QCPP_ENTERF(17025, 2);
	// if (!self.ad_attachment) ad_seek_create_attachment();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_seek_create_attachment();
	}
	// self.ad_attachment.state = ad_STATE_ON;
	QSETF(E(G->self)->ad_attachment, fld::state, 580195, G->TRUE_);
	// setmodel(self.ad_attachment, self.ad_weaponglow);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_weaponglow));
	// self.ad_attachment.skin = 0;
	QSETF(E(G->self)->ad_attachment, fld::skin, 580201, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:195
void ad_seek_update_attachment ()
{
	QCPP_ENTERF(17026, 3);
	int t0, t1;
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
	// self.ad_attachment.angles = self.angles;
	QSETV3(E(G->self)->ad_attachment, fld::angles, 580209, E(G->self)->angles);
	// self.ad_attachment.frame = self.frame;
	QSETF(E(G->self)->ad_attachment, fld::frame, 580213, E(G->self)->frame);
	// self.ad_attachment.alpha = 0.3 + random()*0.7;
	t0 = E(G->self)->ad_attachment;
	t1 = QI(qbi::random() * 0.699999988f);
	QSETF(t0, fld::alpha, 580219, 0.300000012f + QF(t1));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:204
void ad_seek_standframe ()
{
	QCPP_ENTERF(17027, 5);
	// self.ad_attack_timer = ad_SEEKER_IDLE;
	QSETF(G->self, fld::ad_attack_timer, 580222, 0.0f);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $standL1 + self.ad_walkframe;
	if (E(G->self)->state == G->TRUE_)
	{
		QSETF(G->self, fld::frame, 580229, 209.0f + E(G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $standR1 + self.ad_walkframe;
	}
	else if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::frame, 580237, 228.0f + E(G->self)->ad_walkframe);
		// else self.frame = $stand1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 580242, 71.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
		// else if (self.ad_walkframe == 4) ad_seek_spark();
	}
	else if (E(G->self)->ad_walkframe == 4.0f)
	{
		qc::ad_seek_spark();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 580255, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 18) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 18.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 580260, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 580263, G->time + 0.100000001f);
	// self.think = ad_seek_standframe;
	QSETI(G->self, fld::think, 580265, G->ad_seek_standframe);
	// if (self.spawnflags & ad_MON_SEEK_SHIELD) ad_seek_update_attachment();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_seek_update_attachment();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:228
void ad_seek_stand ()
{
	QCPP_ENTERF(17028, 6);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 580275, 0.0f);
	// if (self.spawnflags & ad_MON_SEEK_SHIELD) ad_seek_setup_attachment();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_seek_setup_attachment();
	}
	// ad_seek_standframe();
	qc::ad_seek_standframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:236
void ad_seek_walkframe ()
{
	QCPP_ENTERF(17029, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_timer = ad_SEEKER_WALK;
	QSETF(G->self, fld::ad_attack_timer, 580288, G->TRUE_);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $runL1 + self.ad_walkframe;
	if (E(G->self)->state == G->TRUE_)
	{
		t1 = QCPP_ADDRESS(G->self, fld::frame, 580295);
		QCPP_STOREP(t1, QI(90.0f + E(G->self)->ad_walkframe));
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $runR1 + self.ad_walkframe;
	}
	else if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		t1 = QCPP_ADDRESS(G->self, fld::frame, 580303);
		QCPP_STOREP(t1, QI(109.0f + E(G->self)->ad_walkframe));
		// else self.frame = $run1 + self.ad_walkframe;
	}
	else
	{
		t1 = QCPP_ADDRESS(G->self, fld::frame, 580307);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe));
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.ad_walkframe == 2 || self.ad_walkframe == 12) ad_monster_footstep(ad_FALSE);
	t0 = E(G->self)->ad_walkframe == 2.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 12.0f);
	}
	if (t0 || QF(t1))
	{
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 4) ad_seek_spark();
	if (E(G->self)->ad_walkframe == 4.0f)
	{
		qc::ad_seek_spark();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 580328, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 18) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 18.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 580333, 0.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 580336, G->time + 0.100000001f);
	// self.think = ad_seek_walkframe;
	QSETI(G->self, fld::think, 580338, G->ad_seek_walkframe);
	// if (self.ad_walkframe == 1) self.distance = 0;
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 1:
		QSETF(G->self, fld::distance, 580343, 0.0f);
		// else if (self.ad_walkframe == 2) self.distance = 5;
		break;
	case 2:
		QSETF(G->self, fld::distance, 580349, 5.0f);
		// else if (self.ad_walkframe == 3) self.distance = 5;
		break;
	case 3:
		QSETF(G->self, fld::distance, 580355, 5.0f);
		// else if (self.ad_walkframe == 4) self.distance = 15;
		break;
	case 4:
		QSETF(G->self, fld::distance, 580361, 15.0f);
		// else if (self.ad_walkframe == 5) self.distance = 5;
		break;
	case 5:
		QSETF(G->self, fld::distance, 580367, 5.0f);
		// else if (self.ad_walkframe == 6) self.distance = 7;
		break;
	case 6:
		QSETF(G->self, fld::distance, 580373, 7.0f);
		// else if (self.ad_walkframe == 7) self.distance = 12;
		break;
	case 7:
		QSETF(G->self, fld::distance, 580379, 12.0f);
		// else if (self.ad_walkframe == 8) self.distance = 7;
		break;
	case 8:
		QSETF(G->self, fld::distance, 580385, 7.0f);
		// else if (self.ad_walkframe == 9) self.distance = 5;
		break;
	case 9:
		QSETF(G->self, fld::distance, 580391, 5.0f);
		// else if (self.ad_walkframe == 10) self.distance = 3;
		break;
	case 10:
		QSETF(G->self, fld::distance, 580397, 3.0f);
		// else if (self.ad_walkframe == 11) self.distance = 0;
		break;
	case 11:
		QSETF(G->self, fld::distance, 580403, 0.0f);
		// else if (self.ad_walkframe == 12) self.distance = 5;
		break;
	case 12:
		QSETF(G->self, fld::distance, 580409, 5.0f);
		// else if (self.ad_walkframe == 13) self.distance = 5;
		break;
	case 13:
		QSETF(G->self, fld::distance, 580415, 5.0f);
		// else if (self.ad_walkframe == 14) self.distance = 15;
		break;
	case 14:
		QSETF(G->self, fld::distance, 580421, 15.0f);
		// else if (self.ad_walkframe == 15) self.distance = 3;
		break;
	case 15:
		QSETF(G->self, fld::distance, 580427, 3.0f);
		// else if (self.ad_walkframe == 16) self.distance = 7;
		break;
	case 16:
		QSETF(G->self, fld::distance, 580433, 7.0f);
		// else if (self.ad_walkframe == 17) self.distance = 12;
		break;
	case 17:
		QSETF(G->self, fld::distance, 580439, 12.0f);
		// else if (self.ad_walkframe == 18) self.distance = 7;
		break;
	case 18:
		QSETF(G->self, fld::distance, 580445, 7.0f);
		// else if (self.ad_walkframe == 0) self.distance = 8;
		break;
	case 0:
		QSETF(G->self, fld::distance, 580451, 8.0f);
		break;
	}
	// if (self.lefty == ad_FALSE) ad_ai_walk(self.distance);
	if (E(G->self)->lefty == G->cVR_OffHand)
	{
		qc::ad_ai_walk(E(G->self)->distance);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_ai_run(self.distance*2);
	qc::ad_ai_run(E(G->self)->distance * 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:287
void ad_seek_walk ()
{
	QCPP_ENTERF(17030, 5);
	// void() ad_seek_walk = { self.ad_walkframe = 0; self.lefty = ad_FALSE; ad_seek_walkframe(); };
	QSETF(G->self, fld::ad_walkframe, 580463, 0.0f);
	QSETF(G->self, fld::lefty, 580465, 0.0f);
	qc::ad_seek_walkframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:288
void ad_seek_run ()
{
	QCPP_ENTERF(17031, 5);
	// void() ad_seek_run = { self.ad_walkframe = 0; self.lefty = ad_TRUE; ad_seek_walkframe(); };
	QSETF(G->self, fld::ad_walkframe, 580469, 0.0f);
	QSETF(G->self, fld::lefty, 580471, G->TRUE_);
	qc::ad_seek_walkframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:294
void ad_seek_punch ()
{
	QCPP_ENTERF(17032, 2);
	float ad_ldmg;
	int t0;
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
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin();
	qc::ad_ai_face();
	qc::VR_MeleeArc_TurnEnd();
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable(50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESEEKER, ad_MONAI_MELEEZTALL), ad_FALSE, ad_FALSE)) return;// Too far away // AD support: reach and melee arc (f
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(580493, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_WEAPON, "seeker/punch1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69425, "seeker/punch1.wav"), 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 20;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 20.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, -150);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), -150.0f);
	// ad_SpawnMeatSpray (self, self.enemy, -150);
	qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), -150.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:314
void ad_seek_melee1 ()
{
	QCPP_ENTERF(17033, 2);
	// void() ad_seek_melee1 = [ $punch1, ad_seek_melee2 ] {ad_ai_face();
	QCPP_STATE(49.0f, G->ad_seek_melee2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1; // Block pain animation
	QSETF(G->self, fld::ad_pain_finished, 580531, G->time + 1.0f);
	// sound (self, ad_CHAN_VOICE, "seeker/melee1.wav", 1, ad_ATTN_NORM);};
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69426, "seeker/melee1.wav"), 1.0f, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:317
void ad_seek_melee2 ()
{
	QCPP_ENTERF(17034, 3);
	// void() ad_seek_melee2 = [ $punch2, ad_seek_melee3 ] {ad_ai_charge(15);};
	QCPP_STATE(50.0f, G->ad_seek_melee3);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(580542, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:318
void ad_seek_melee3 ()
{
	QCPP_ENTERF(17035, 3);
	// void() ad_seek_melee3 = [ $punch3, ad_seek_melee4 ] {ad_ai_charge(20);};
	QCPP_STATE(51.0f, G->ad_seek_melee4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(580546, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:319
void ad_seek_melee4 ()
{
	QCPP_ENTERF(17036, 3);
	// void() ad_seek_melee4 = [ $punch4, ad_seek_melee5 ] {ad_ai_charge(25);};
	QCPP_STATE(52.0f, G->ad_seek_melee5);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(580550, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:320
void ad_seek_melee5 ()
{
	QCPP_ENTERF(17037, 3);
	// void() ad_seek_melee5 = [ $punch5, ad_seek_melee6 ] {ad_ai_charge(30);};
	QCPP_STATE(53.0f, G->ad_seek_melee6);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(580554, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:321
void ad_seek_melee6 ()
{
	QCPP_ENTERF(17038, 3);
	// void() ad_seek_melee6 = [ $punch6, ad_seek_melee7 ] {ad_ai_charge(30);};
	QCPP_STATE(54.0f, G->ad_seek_melee7);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(580558, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:322
void ad_seek_melee7 ()
{
	QCPP_ENTERF(17039, 3);
	// void() ad_seek_melee7 = [ $punch7, ad_seek_melee8 ] {ad_ai_charge(30);ad_seek_punch();};
	QCPP_STATE(55.0f, G->ad_seek_melee8);
	F(OFS_PARM0) = 30.0f;
	QCPP_CALL(580562, 1, qct::ad_ai_charge);
	QCPP_CALL(580563, 0, qct::ad_seek_punch);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:323
void ad_seek_melee8 ()
{
	QCPP_ENTERF(17040, 2);
	// void() ad_seek_melee8 = [ $punch8, ad_seek_melee9 ] {};
	QCPP_STATE(56.0f, G->ad_seek_melee9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:324
void ad_seek_melee9 ()
{
	QCPP_ENTERF(17041, 2);
	// void() ad_seek_melee9 = [ $punch9, ad_seek_melee10 ] {};
	QCPP_STATE(57.0f, G->ad_seek_melee10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:325
void ad_seek_melee10 ()
{
	QCPP_ENTERF(17042, 2);
	// void() ad_seek_melee10 = [ $punch10, ad_seek_run ] {};
	QCPP_STATE(58.0f, G->ad_seek_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:331
void ad_seek_attack (glm::vec3 ad_leftofs, glm::vec3 ad_rightofs)
{
	QCPP_ENTERF(17043, 2);
	int t0, t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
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
	QSETF(G->self, fld::effects, 580580, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// if (self.ad_weaponstate == ad_TRUE)
	if (E(G->self)->ad_weaponstate == G->TRUE_)
	{
		// self.ad_attack_speed = ad_SPEED_SEEKLAZ + (ad_skill * ad_SPEED_SEEKLAZSKILL);
		t1 = QCPP_ADDRESS(G->self, fld::ad_attack_speed, 580587);
		QCPP_STOREP(t1, QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES)));
		// else
		// self.ad_attack_speed = ad_SPEED_SEEKROCK + (ad_skill * ad_SPEED_SEEKROCKSKILL);
	}
	else
	{
		t1 = QCPP_ADDRESS(G->self, fld::ad_attack_speed, 580592);
		QCPP_STOREP(t1, QI(G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_)));
		// ad_ai_face();
	}
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// if (self.state == ad_SEEKER_ARMS_BOTH || self.state == ad_SEEKER_ARMS_LEFT) {
	t0 = QI(E(G->self)->state == G->cVR_OffHand);
	if (!t0)
	{
		t1 = QI(E(G->self)->state == G->TRUE_);
	}
	if (QF(t0) || QF(t1))
	{
		// ad_org = self.origin + ad_attack_vector(ad_leftofs);
		v0 = E(G->self)->origin;
		ad_org = v0 + qc::ad_attack_vector(ad_leftofs);
		// ad_vec = v_right*(10+random()*10);
		t0 = QI(qbi::random() * 10.0f);
		ad_vec = G->v_right * (10.0f + QF(t0));
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + ad_vec) - ad_org);
		// if (ad_visxray(self.enemy, ad_leftofs, '0 0 0', ad_FALSE)) {
		t0 = QI(qc::ad_visxray(QI(QF(E(G->self)->enemy)), ad_leftofs, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// if (self.ad_weaponstate == ad_TRUE) {
			if (E(G->self)->ad_weaponstate == G->TRUE_)
			{
				// if (ad_skill > ad_SKILL_NORMAL) {
				if (G->ad_skill > G->TRUE_)
				{
					// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
					qc::sound(G->self, G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
					// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONSEEKER, self.ad_attack_speed);
					qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONSEEKER, E(G->self)->ad_attack_speed);
					// else {
					// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
					// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
					qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
					// else {
					// sound (self, ad_CHAN_WEAPON, "seeker/rocket_fire.wav", 1, ad_ATTN_NORM);
				}
			}
			else
			{
				qc::sound(G->self, G->TRUE_, QSTR(69427, "seeker/rocket_fire.wav"), 1.0f, G->TRUE_);
				// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SEEKER, self.ad_attack_speed);
				qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SEEKER, E(G->self)->ad_attack_speed);
				// if (self.state == ad_SEEKER_ARMS_BOTH || self.state == ad_SEEKER_ARMS_RIGHT) {
			}
		}
	}
	t0 = QI(E(G->self)->state == G->cVR_OffHand);
	if (!t0)
	{
		t1 = QI(E(G->self)->state == G->VR_ATT_DAGGER_);
	}
	if (QF(t0) || QF(t1))
	{
		// ad_org = self.origin + ad_attack_vector(ad_rightofs);
		v0 = E(G->self)->origin;
		ad_org = v0 + qc::ad_attack_vector(ad_rightofs);
		// ad_vec = v_right*(10+random()*10);
		t0 = QI(qbi::random() * 10.0f);
		ad_vec = G->v_right * (10.0f + QF(t0));
		// ad_dir = normalize((self.enemy.origin - ad_vec) - ad_org);
		ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin - ad_vec) - ad_org);
		// if (ad_visxray(self.enemy, ad_rightofs, '0 0 0', ad_FALSE)) {
		t0 = QI(qc::ad_visxray(QI(QF(E(G->self)->enemy)), ad_rightofs, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// if (self.ad_weaponstate == ad_TRUE) {
			if (E(G->self)->ad_weaponstate == G->TRUE_)
			{
				// if (ad_skill > ad_SKILL_NORMAL) {
				if (G->ad_skill > G->TRUE_)
				{
					// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
					qc::sound(G->self, G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
					// ad_launch_plasma(ad_org, ad_dir, ad_CT_PROJ_PLASMA, self.ad_attack_speed);
					qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_PROJ_PLASMA, E(G->self)->ad_attack_speed);
					// else {
					goto s580735;
				}
				// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
				// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
				qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
				// };
				QCPP_LEAVE(); return;
			}
			// sound (self, ad_CHAN_WEAPON, "seeker/rocket_fire.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->TRUE_, QSTR(69427, "seeker/rocket_fire.wav"), 1.0f, G->TRUE_);
			// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SEEKER, self.ad_attack_speed);
			qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SEEKER, E(G->self)->ad_attack_speed);
		}
		// };
	}
s580735:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:402
void ad_seek_fireframe ()
{
	QCPP_ENTERF(17044, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_timer = ad_SEEKER_FIRE;
	QSETF(G->self, fld::ad_attack_timer, 580740, G->VR_ATT_DAGGER_);
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $fireL1 + self.ad_walkframe;
	if (E(G->self)->state == G->TRUE_)
	{
		QSETF(G->self, fld::frame, 580747, 128.0f + E(G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $fireR1 + self.ad_walkframe;
	}
	else if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::frame, 580755, 139.0f + E(G->self)->ad_walkframe);
		// else self.frame = $fireB1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 580760, 150.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0) {
	}
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 0:
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 580768, F(OFS_RETURN));
		// if (self.ad_enemydist < ad_MONAI_RANGESWSEEKER) {
		if (E(G->self)->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
		{
			// if (ad_skill > ad_SKILL_NORMAL)
			if (G->ad_skill > G->TRUE_)
			{
				// sound (self, ad_CHAN_VOICE, "seeker/range_plasma.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69428, "seeker/range_plasma.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_VOICE, "seeker/range_laser.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69429, "seeker/range_laser.wav"), 1.0f, G->TRUE_);
				// self.ad_weaponstate = ad_TRUE;
			}
			QSETF(G->self, fld::ad_weaponstate, 580788, G->TRUE_);
			// else {
			// sound (self, ad_CHAN_VOICE, "seeker/range_rocket.wav", 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69430, "seeker/range_rocket.wav"), 1.0f, G->TRUE_);
			// self.ad_weaponstate = ad_FALSE;
			QSETF(G->self, fld::ad_weaponstate, 580797, 0.0f);
			// else if (self.ad_walkframe == 5) ad_seek_attack('40 33 30','25 -23 25');
		}
		break;
	case 5:
		qc::ad_seek_attack(glm::vec3(40.0f, 33.0f, 30.0f), glm::vec3(25.0f, -23.0f, 25.0f));
		// else if (self.ad_walkframe == 7) ad_seek_attack('33 30 28','23 -30 25');
		break;
	case 7:
		qc::ad_seek_attack(glm::vec3(33.0f, 30.0f, 28.0f), glm::vec3(23.0f, -30.0f, 25.0f));
		// else if (self.ad_walkframe == 9) ad_seek_attack('33 36 27','35 -26 26');
		break;
	case 9:
		qc::ad_seek_attack(glm::vec3(33.0f, 36.0f, 27.0f), glm::vec3(35.0f, -26.0f, 26.0f));
		// else ad_ai_face();
		break;
	default:
		qc::ad_ai_face();
		// self.ad_walkframe = self.ad_walkframe + 1;
		break;
	}
	QSETF(G->self, fld::ad_walkframe, 580824, E(G->self)->ad_walkframe + 1.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 580827, G->time + 0.100000001f);
	// if (self.ad_walkframe > 10) self.think = ad_seek_run;
	if (E(G->self)->ad_walkframe > 10.0f)
	{
		QSETI(G->self, fld::think, 580832, G->ad_seek_run);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_seek_fireframe;
	QSETI(G->self, fld::think, 580835, G->ad_seek_fireframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:444
void ad_seek_fire ()
{
	QCPP_ENTERF(17045, 3);
	// void() ad_seek_fire = { self.ad_walkframe = 0; ad_seek_fireframe(); };
	QSETF(G->self, fld::ad_walkframe, 580838, 0.0f);
	qc::ad_seek_fireframe();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:450
void ad_seek_arm_explode ()
{
	QCPP_ENTERF(17046, 1);
	float t0;
	glm::vec3 v0;
	// ad_particle_dust(self.pos2, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = qbi::random() * 10.0f;
	qc::ad_particle_dust(E(G->self)->pos2, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.pos2, "seeker/explode_major.wav");
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->pos2, QSTR(69041, "seeker/explode_major.wav"));
	// ad_SpawnProjectileSmoke(self.pos2, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->pos2, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.pos2, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->pos2, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.pos2, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->pos2, 150.0f, 50.0f, 150.0f);
	// self.ad_gib1origin = self.ad_gib2origin = self.pos2;
	v0 = E(G->self)->pos2;
	QSETV3(G->self, fld::ad_gib2origin, 580870, v0);
	QSETV3(G->self, fld::ad_gib1origin, 580872, v0);
	// ad_ThrowGib(11, 2);
	qc::ad_ThrowGib(11.0f, 2.0f);
	// ad_ThrowGib(12, 1);
	qc::ad_ThrowGib(12.0f, 1.0f);
	// if (self.ad_attack_timer == ad_SEEKER_WALK) self.think = ad_seek_walkframe;
	if (E(G->self)->ad_attack_timer == G->TRUE_)
	{
		QSETI(G->self, fld::think, 580883, G->ad_seek_walkframe);
		// else if (self.ad_attack_timer == ad_SEEKER_FIRE) self.think = ad_seek_fireframe;
	}
	else if (E(G->self)->ad_attack_timer == G->VR_ATT_DAGGER_)
	{
		QSETI(G->self, fld::think, 580889, G->ad_seek_fireframe);
		// else self.think = self.ad_th_run;
	}
	else
	{
		QSETI(G->self, fld::think, 580893, E(G->self)->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 580896, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:471
void ad_seek_pain (int ad_inflictor, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(17047, 3);
	float t0, t1;
	glm::vec3 v0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// if (self.state == ad_SEEKER_ARMS_BOTH) {
		}
		if (E(G->self)->state == G->cVR_OffHand)
		{
			// self.pos1_x = self.health / self.max_health;
			t0 = E(G->self)->health / E(G->self)->max_health;
			QSETF(G->self, fld::pos1, 580927, t0);
			// self.pos1_y = ad_skill / 10;
			QSETF(G->self, fld::pos1_y, 580930, G->ad_skill / 10.0f);
			// self.pos1_z = self.pos1_x + self.pos1_y;
			t0 = E(G->self)->pos1.x + E(G->self)->pos1.y;
			t1 = QF(QCPP_ADDRESS(G->self, fld::pos1_z, 580935));
			QCPP_STOREP(QI(t1), QI(t0));
			// if (ad_damage > 25 && random() > self.pos1_z) {
			t0 = ad_damage > 25.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qbi::random();
				t1 = F(OFS_RETURN) > E(G->self)->pos1.z;
			}
			if (t0 && t1)
			{
				// if (random() > 0.5) {
				t0 = qbi::random() > 0.5f;
				if (QI(t0))
				{
					// self.state = ad_SEEKER_ARMS_LEFT;
					QSETF(G->self, fld::state, 580947, G->TRUE_);
					// makevectors (self.angles);
					QBUILTIN(qb::makevectors, E(G->self)->angles);
					// self.pos2 = self.origin + ad_attack_vector('0 -35 44');
					v0 = E(G->self)->origin;
					v0 = v0 + qc::ad_attack_vector(glm::vec3(0.0f, -35.0f, 44.0f));
					QSETV3(G->self, fld::pos2, 580955, v0);
					// ad_seek_arm_explode();
					qc::ad_seek_arm_explode();
					// else {
					goto s581018;
				}
				// self.state = ad_SEEKER_ARMS_RIGHT;
				QSETF(G->self, fld::state, 580959, G->VR_ATT_DAGGER_);
				// makevectors (self.angles);
				QBUILTIN(qb::makevectors, E(G->self)->angles);
				// self.pos2 = self.origin + ad_attack_vector('0 35 44');
				v0 = E(G->self)->origin;
				v0 = v0 + qc::ad_attack_vector(glm::vec3(0.0f, 35.0f, 44.0f));
				QSETV3(G->self, fld::pos2, 580967, v0);
				// ad_seek_arm_explode();
				qc::ad_seek_arm_explode();
				// else {
				goto s581018;
			}
			// ad_particle_dust(ad_inflictor.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
			t0 = qbi::random() * 10.0f;
			qc::ad_particle_dust(E(ad_inflictor)->origin, 10.0f + t0, 16.0f, G->TRUE_);
			// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// ad_particle_dust(ad_inflictor.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(E(ad_inflictor)->origin, 10.0f + t0, 16.0f, G->TRUE_);
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileSmoke(ad_inflictor.origin, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(ad_inflictor)->origin, 150.0f, 50.0f, 150.0f);
	}
	// };
s581018:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:526
void ad_seek_explode ()
{
	QCPP_ENTERF(17048, 2);
	float t0;
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, "seeker/explode_major.wav");
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QSTR(69041, "seeker/explode_major.wav"));
	// ad_SpawnProjectileSmoke(self.origin, 150, 150, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 150.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 150, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 150.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 150, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 150.0f, 150.0f);
	// if (random() < 0.5) ad_ThrowGib(11, 1);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::ad_ThrowGib(11.0f, 1.0f);
		// else ad_ThrowGib(11, 2);
	}
	else
	{
		qc::ad_ThrowGib(11.0f, 2.0f);
		// if (self.state != ad_SEEKER_ARMSLESS) ad_ThrowGib(12, 1);
	}
	if (E(G->self)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_ThrowGib(12.0f, 1.0f);
	}
	// ad_ThrowGib(13, 5 + rint(random()*5));
	t0 = 5.0f + qbi::rint(qbi::random() * 5.0f);
	qc::ad_ThrowGib(13.0f, t0);
	// ad_ThrowGib(14, 5 + rint(random()*5));
	t0 = 5.0f + qbi::rint(qbi::random() * 5.0f);
	qc::ad_ThrowGib(14.0f, t0);
	// if (self.state != ad_SEEKER_HEADLESS) ad_ThrowGib(25, 1);
	if (E(G->self)->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_ThrowGib(25.0f, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:558
void ad_seek_dieframe ()
{
	QCPP_ENTERF(17049, 5);
	int t0, t1;
	glm::vec3 v0, v1;
	// self.ad_attack_timer = ad_SEEKER_DIE;
	QSETF(G->self, fld::ad_attack_timer, 581098, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_walkframe == 2) self.solid = ad_SOLID_NOT;
	if (E(G->self)->ad_walkframe == 2.0f)
	{
		QSETF(G->self, fld::solid, 581103, 0.0f);
	}
	// if (self.state == ad_SEEKER_ARMS_LEFT) self.frame = $deathL1 + self.ad_walkframe;
	if (E(G->self)->state == G->TRUE_)
	{
		QSETF(G->self, fld::frame, 581110, 161.0f + E(G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMS_RIGHT) self.frame = $deathR1 + self.ad_walkframe;
	}
	else if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::frame, 581118, 173.0f + E(G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_ARMSLESS) self.frame = $deathB1 + self.ad_walkframe;
	}
	else if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QSETF(G->self, fld::frame, 581126, 185.0f + E(G->self)->ad_walkframe);
		// else if (self.state == ad_SEEKER_HEADLESS) self.frame = $deathH1 + self.ad_walkframe;
	}
	else if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETF(G->self, fld::frame, 581134, 197.0f + E(G->self)->ad_walkframe);
		// else self.frame = $death1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 581139, 59.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 581143, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe < 12) {
	if (E(G->self)->ad_walkframe < 12.0f)
	{
		// self.nextthink = time + 0.1;
		t1 = QCPP_ADDRESS(G->self, fld::nextthink, 581149);
		QCPP_STOREP(t1, QI(G->time + 0.100000001f));
		// self.think = ad_seek_dieframe;
		QSETI(G->self, fld::think, 581151, G->ad_seek_dieframe);
		// else {
		// self.nextthink = time + 3 + random()*2;
	}
	else
	{
		t0 = QI(G->time + 3.0f);
		t1 = QI(qbi::random() * 2.0f);
		t0 = QI(QF(t0) + QF(t1));
		t1 = QCPP_ADDRESS(G->self, fld::nextthink, 581158);
		QCPP_STOREP(t1, t0);
		// self.think = ad_seek_explode;
		QSETI(G->self, fld::think, 581160, G->ad_seek_explode);
		// if (self.ad_walkframe > 1 && random() < 0.5) {
	}
	t0 = QI(E(G->self)->ad_walkframe > 1.0f);
	if (t0)
	{
		t1 = QI(qbi::random() < 0.5f);
	}
	if (QF(t0) && QF(t1))
	{
		// self.pos1 = self.origin + (ad_crandom()*'16 16 0') + (random()*'0 0 24');
		v0 = E(G->self)->origin;
		v1 = qc::ad_crandom() * glm::vec3(16.0f, 16.0f, 0.0f);
		v0 = v0 + v1;
		v1 = qbi::random() * glm::vec3(0.0f, 0.0f, 24.0f);
		QSETV3(G->self, fld::pos1, 581176, v0 + v1);
		// ad_SpawnProjectileSmoke(self.pos1, 200, 250, 100);
		qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 200.0f, 250.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 200, 250, 100);
		qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 200.0f, 250.0f, 100.0f);
		// if (random() < 0.5)
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			// ad_SpawnExplosion(ad_EXPLODE_MED, self.pos1, "seeker/explode_minor.wav");
			qc::ad_SpawnExplosion(G->VR_ATT_DAGGER_, E(G->self)->pos1, QSTR(69455, "seeker/explode_minor.wav"));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:596
void ad_seek_die ()
{
	QCPP_ENTERF(17050, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound (self, ad_CHAN_VOICE, "seeker/death1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69456, "seeker/death1.wav"), 1.0f, G->TRUE_);
	// self.ad_gib1origin = self.ad_gib2origin = '0 0 0';
	QSETV3(G->self, fld::ad_gib2origin, 581203, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::ad_gib1origin, 581205, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 581207, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 581209, -100.0f);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = self.origin + ad_attack_vector('8 0 24');
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(glm::vec3(8.0f, 0.0f, 24.0f));
	QSETV3(G->self, fld::pos1, 581217, v0);
	// ad_particle_dust(self.pos1, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI(qbi::random() * 10.0f);
	qc::ad_particle_dust(E(G->self)->pos1, 10.0f + QF(t0), 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.pos1, "seeker/explode_major.wav");
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->pos1, QSTR(69041, "seeker/explode_major.wav"));
	// ad_SpawnProjectileSmoke(self.pos1, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 200.0f, 250.0f, 100.0f);
	// if (self.state == ad_SEEKER_ARMS_BOTH && random() > 0.6) {
	t0 = QI(E(G->self)->state == G->cVR_OffHand);
	if (t0)
	{
		t1 = qbi::random() > 0.600000024f;
	}
	if (QF(t0) && t1)
	{
		// self.state = ad_SEEKER_HEADLESS;
		QSETF(G->self, fld::state, 581243, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_ThrowGib(25, 1);
		qc::ad_ThrowGib(25.0f, 1.0f);
		// else if (self.state < ad_SEEKER_ARMSLESS && random() > 0.9) {
	}
	else
	{
		t0 = QI(E(G->self)->state < G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (t0)
		{
			t1 = qbi::random() > 0.899999976f;
		}
		if (QF(t0) && t1)
		{
			// self.state = ad_SEEKER_ARMSLESS;
			QSETF(G->self, fld::state, 581256, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_ThrowGib(12, 1);
			qc::ad_ThrowGib(12.0f, 1.0f);
		}
		// self.ad_walkframe = 0;
	}
	QSETF(G->self, fld::ad_walkframe, 581261, 0.0f);
	// ad_seek_dieframe ();
	qc::ad_seek_dieframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:632
void ad_seek_shield ()
{
	QCPP_ENTERF(17051, 19);
	// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
	QSETF(G->self, fld::ad_part_active, 581265, G->IID_ROCKETS_);
	// self.ad_spr_frame = ad_PARTICLE_BURST_BLUE;
	QSETF(G->self, fld::ad_spr_frame, 581267, G->FL_CLIENT_);
	// self.ad_part_vol = '24 24 32';  // Bounding box volume
	QSETV3(G->self, fld::ad_part_vol, 581269, glm::vec3(24.0f, 24.0f, 32.0f));
	// self.ad_part_limit = 100;   // Large amount of particles
	QSETF(G->self, fld::ad_part_limit, 581271, 100.0f);
	// self.ad_part_life = 4;    // Longer lifetime
	QSETF(G->self, fld::ad_part_life, 581273, 4.0f);
	// self.ad_part_ofs = '0 0 32';  // Move up from monster origin
	QSETV3(G->self, fld::ad_part_ofs, 581275, glm::vec3(0.0f, 0.0f, 32.0f));
	// self.ad_part_vel = '0 0 4';  // Move up from monster origin
	QSETV3(G->self, fld::ad_part_vel, 581277, glm::vec3(0.0f, 0.0f, 4.0f));
	// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
	I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, G->VR_ATT_DAGGER_);
	QSETI(G->self, fld::ad_part_emitter, 581284, I(OFS_RETURN));
	// ad_seek_stand();
	qc::ad_seek_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:647
void ad_seek_wakeup ()
{
	QCPP_ENTERF(17052, 3);
	float t0;
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	QSETI(G->self, fld::use, 581292, G->ad_SUB_Null);
	// ad_seek_finish_attachment();   // Remove shield + spawnflag
	qc::ad_seek_finish_attachment();
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SEEK_SHIELD);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 581299, t0);
	// sound (self, ad_CHAN_WEAPON, "ambience/power_off.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68379, "ambience/power_off.wav"), 1.0f, G->TRUE_);
	// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_off(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, self);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->self);
	}
	// self.ad_target2 = "";
	QSETI(G->self, fld::ad_target2, 581317, QSTR(53425, ""));
	// self.ad_th_stand = ad_seek_stand;
	QSETI(G->self, fld::ad_th_stand, 581319, G->ad_seek_stand);
	// self.ad_th_walk = ad_seek_walk;
	QSETI(G->self, fld::ad_th_walk, 581321, G->ad_seek_walk);
	// self.ad_th_run = ad_seek_run;
	QSETI(G->self, fld::ad_th_run, 581323, G->ad_seek_run);
	// self.ad_th_melee = ad_seek_melee1;  // Punch attack
	QSETI(G->self, fld::ad_th_melee, 581325, G->ad_seek_melee1);
	// self.ad_th_missile = ad_seek_fire;  // Rockets incoming!
	QSETI(G->self, fld::ad_th_missile, 581327, G->ad_seek_fire);
	// self.ad_th_pain = ad_seek_pain;
	QSETI(G->self, fld::ad_th_pain, 581329, G->ad_seek_pain);
	// self.ad_th_die = ad_seek_die;
	QSETI(G->self, fld::ad_th_die, 581331, G->ad_seek_die);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	QSETF(G->self, fld::takedamage, 581333, G->VR_ATT_DAGGER_);
	// self.ad_reflectaxe = ad_FALSE;   // Allow axe damage
	QSETF(G->self, fld::ad_reflectaxe, 581335, 0.0f);
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:681
void ad_monster_seeker ()
{
	QCPP_ENTERF(17053, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_seeker.mdl";
	QSETI(G->self, fld::mdl, 581343, QSTR(69463, "progs/mon_seeker.mdl"));
	// self.ad_headmdl = "progs/h_seeker.mdl";
	QSETI(G->self, fld::ad_headmdl, 581345, QSTR(69464, "progs/h_seeker.mdl"));
	// self.ad_weaponglow = "progs/mon_seeker_glow.mdl";
	QSETI(G->self, fld::ad_weaponglow, 581347, QSTR(69465, "progs/mon_seeker_glow.mdl"));
	// self.ad_gib1mdl = "progs/gib_seekchunk.mdl"; // types 0-2
	QSETI(G->self, fld::ad_gib1mdl, 581349, QSTR(69466, "progs/gib_seekchunk.mdl"));
	// self.ad_gib2mdl = "progs/gib_seekarm.mdl";  // arm only
	QSETI(G->self, fld::ad_gib2mdl, 581351, QSTR(69467, "progs/gib_seekarm.mdl"));
	// self.ad_gib3mdl = "progs/gib_metal1.mdl";  // Breakable metal
	QSETI(G->self, fld::ad_gib3mdl, 581353, QSTR(69037, "progs/gib_metal1.mdl"));
	// self.ad_gib4mdl = "progs/gib_metal3.mdl";  // Breakable metal
	QSETI(G->self, fld::ad_gib4mdl, 581355, QSTR(69038, "progs/gib_metal3.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_weaponglow); // Glowing blue shield
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
	// precache_model (self.ad_gib1mdl);  // gib chunks
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);  // Arms
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);  // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// self.ad_gib1frame = 2;     // 3 frames choose from
	QSETF(G->self, fld::ad_gib1frame, 581371, 2.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;  // Metal impact sounds
	QSETF(G->self, fld::ad_gibtype, 581373, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_idle_sound = "seeker/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 581375, QSTR(69468, "seeker/idle1.wav"));
	// self.ad_idle_sound2 = "seeker/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 581377, QSTR(69469, "seeker/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// self.ad_pain_sound = "seeker/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 581383, QSTR(69470, "seeker/pain1.wav"));
	// self.ad_pain_sound2 = "seeker/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 581385, QSTR(69471, "seeker/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("seeker/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69456, "seeker/death1.wav"));
	// precache_sound ("seeker/explode_minor.wav");
	QBUILTIN(qb::precache_sound, QSTR(69455, "seeker/explode_minor.wav"));
	// precache_sound ("seeker/explode_major.wav");
	QBUILTIN(qb::precache_sound, QSTR(69041, "seeker/explode_major.wav"));
	// precache_sound ("ambience/power_off.wav");
	QBUILTIN(qb::precache_sound, QSTR(68379, "ambience/power_off.wav"));
	// precache_sound("seeker/range_rocket.wav");
	QBUILTIN(qb::precache_sound, QSTR(69430, "seeker/range_rocket.wav"));
	// precache_sound("seeker/rocket_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69427, "seeker/rocket_fire.wav"));
	// precache_sound("seeker/rocket_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67651, "seeker/rocket_hit.wav"));
	// precache_model (ad_MODEL_PROJ_LASER);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// precache_sound("seeker/range_laser.wav");
	QBUILTIN(qb::precache_sound, QSTR(69429, "seeker/range_laser.wav"));
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// precache_sound ("seeker/range_plasma.wav");
	QBUILTIN(qb::precache_sound, QSTR(69428, "seeker/range_plasma.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// precache_sound ("seeker/melee1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69426, "seeker/melee1.wav"));
	// precache_sound ("seeker/punch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69425, "seeker/punch1.wav"));
	// self.noise2 = "progs/misc_spark.mdl";
	QSETI(G->self, fld::noise2, 581425, QSTR(68439, "progs/misc_spark.mdl"));
	// self.noise3 = "misc/spark.wav";
	QSETI(G->self, fld::noise3, 581427, QSTR(68440, "misc/spark.wav"));
	// precache_model (self.noise2);
	QBUILTIN(qb::precache_model, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// self.ad_sight_sound = "seeker/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 581433, QSTR(69472, "seeker/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.state < ad_SEEKER_ARMS_LEFT || self.state > ad_SEEKER_ARMS_RIGHT)
	if (E(G->self)->state < G->TRUE_ || E(G->self)->state > G->VR_ATT_DAGGER_)
	{
		// self.state = ad_SEEKER_ARMS_BOTH; // Both arms are active
		QSETF(G->self, fld::state, 581444, 0.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 581446, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 581448, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 581453, G->FL_CLIENT_);
	}
	// if (self.health < 1) {
	if (E(G->self)->health < 1.0f)
	{
		// if (self.state == ad_SEEKER_ARMS_BOTH) self.health = 500;
		if (E(G->self)->state == G->cVR_OffHand)
		{
			QSETF(G->self, fld::health, 581461, 500.0f);
			// else self.health = 400;
		}
		else
		{
			QSETF(G->self, fld::health, 581464, 400.0f);
			// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
		}
	}
	QSETF(G->self, fld::ad_gibhealth, 581466, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Starts in one piece
	QSETF(G->self, fld::ad_gibbed, 581468, 0.0f);
	// self.ad_pain_flinch = 400;    // takes alot to pain
	QSETF(G->self, fld::ad_pain_flinch, 581470, 400.0f);
	// self.ad_pain_timeout = 2;    // High pain threshold
	QSETF(G->self, fld::ad_pain_timeout, 581472, 2.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 581474, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 581476, 0.0f);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_SEEKER;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 581481, G->MG3_BASE_HEALTH_);
	}
	// self.ad_bouncegrenade = ad_TRUE;   // Grenades bounce
	QSETF(G->self, fld::ad_bouncegrenade, 581483, G->TRUE_);
	// self.ad_bleedcolour = ad_MON_BCOLOR_WHITE; // Grey dust
	QSETF(G->self, fld::ad_bleedcolour, 581485, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 581487, 0.0f);
	// self.ad_deathstring = " was destroyed by a Seeker\n";
	QSETI(G->self, fld::ad_deathstring, 581489, QSTR(69473, " was destroyed by a Seeker\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 581491, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 581493, 0.0f);
	// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_rockets, 581495, 0.5f);
	QSETF(G->self, fld::ad_resist_cells, 581497, 0.0f);
	// self.ad_stepc1 = "seeker/footstep1.wav";
	QSETI(G->self, fld::ad_stepc1, 581499, QSTR(69474, "seeker/footstep1.wav"));
	// self.ad_stepc2 = "seeker/footstep2.wav";
	QSETI(G->self, fld::ad_stepc2, 581501, QSTR(69475, "seeker/footstep2.wav"));
	// self.ad_stepc3 = "seeker/footstep1.wav";
	QSETI(G->self, fld::ad_stepc3, 581503, QSTR(69474, "seeker/footstep1.wav"));
	// self.ad_stepc4 = "seeker/footstep2.wav";
	QSETI(G->self, fld::ad_stepc4, 581505, QSTR(69475, "seeker/footstep2.wav"));
	// self.ad_stepc5 = "seeker/footstep3.wav";
	QSETI(G->self, fld::ad_stepc5, 581507, QSTR(69476, "seeker/footstep3.wav"));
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
	QSETF(G->self, fld::ad_steptype, 581519, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// if (self.spawnflags & ad_MON_SEEK_SHIELD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
		QSETF(G->self, fld::ad_reflectaxe, 581525, G->TRUE_);
		// self.ad_th_stand = ad_seek_shield; // Setup Shield
		QSETI(G->self, fld::ad_th_stand, 581527, G->ad_seek_shield);
		// self.ad_think1 = ad_seek_wakeup;  // Wakeup function when triggered
		QSETI(G->self, fld::ad_think1, 581529, G->ad_seek_wakeup);
		// else {
		// self.ad_th_stand = ad_seek_stand;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 581532, G->ad_seek_stand);
		// self.ad_th_walk = ad_seek_walk;
		QSETI(G->self, fld::ad_th_walk, 581534, G->ad_seek_walk);
		// self.ad_th_run = ad_seek_run;
		QSETI(G->self, fld::ad_th_run, 581536, G->ad_seek_run);
		// self.ad_th_melee = ad_seek_melee1; // Punch attack
		QSETI(G->self, fld::ad_th_melee, 581538, G->ad_seek_melee1);
		// self.ad_th_missile = ad_seek_fire; // Rockets incoming!
		QSETI(G->self, fld::ad_th_missile, 581540, G->ad_seek_fire);
		// self.ad_th_pain = ad_seek_pain;
		QSETI(G->self, fld::ad_th_pain, 581542, G->ad_seek_pain);
		// self.ad_th_die = ad_seek_die;
		QSETI(G->self, fld::ad_th_die, 581544, G->ad_seek_die);
		// self.ad_th_checkattack = ad_SeekerCheckAttack;
	}
	QSETI(G->self, fld::ad_th_checkattack, 581546, G->ad_SeekerCheckAttack);
	// self.ad_classtype = ad_CT_MONSEEKER;
	QSETF(G->self, fld::ad_classtype, 581548, G->ad_CT_MONSEEKER);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 581550, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 581552, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_seeker.qc:816
void ad_monster_juggernaut ()
{
	QCPP_ENTERF(17054, 1);
	// void() ad_monster_juggernaut = { ad_monster_seeker(); };
	QCPP_CALL(581556, 0, qct::ad_monster_seeker);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_seek_sparks_fade1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_sparks_fade1 ();
	QCPP_DONEG();
}
void ad_seek_sparks_fade2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_sparks_fade2 ();
	QCPP_DONEG();
}
void ad_seek_sparks_fade3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_sparks_fade3 ();
	QCPP_DONEG();
}
void ad_seek_sparks_fade4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_sparks_fade4 ();
	QCPP_DONEG();
}
void ad_seek_spark ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_spark ();
	QCPP_DONEG();
}
void ad_seek_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_create_attachment ();
	QCPP_DONEG();
}
void ad_seek_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_finish_attachment ();
	QCPP_DONEG();
}
void ad_seek_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_remove_attachment ();
	QCPP_DONEG();
}
void ad_seek_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_setup_attachment ();
	QCPP_DONEG();
}
void ad_seek_update_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_update_attachment ();
	QCPP_DONEG();
}
void ad_seek_standframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_standframe ();
	QCPP_DONEG();
}
void ad_seek_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_stand ();
	QCPP_DONEG();
}
void ad_seek_walkframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_walkframe ();
	QCPP_DONEG();
}
void ad_seek_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_walk ();
	QCPP_DONEG();
}
void ad_seek_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_run ();
	QCPP_DONEG();
}
void ad_seek_punch ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_punch ();
	QCPP_DONEG();
}
void ad_seek_melee1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee1 ();
	QCPP_DONEG();
}
void ad_seek_melee2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee2 ();
	QCPP_DONEG();
}
void ad_seek_melee3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee3 ();
	QCPP_DONEG();
}
void ad_seek_melee4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee4 ();
	QCPP_DONEG();
}
void ad_seek_melee5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee5 ();
	QCPP_DONEG();
}
void ad_seek_melee6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee6 ();
	QCPP_DONEG();
}
void ad_seek_melee7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee7 ();
	QCPP_DONEG();
}
void ad_seek_melee8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee8 ();
	QCPP_DONEG();
}
void ad_seek_melee9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee9 ();
	QCPP_DONEG();
}
void ad_seek_melee10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_melee10 ();
	QCPP_DONEG();
}
void ad_seek_attack ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_attack (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_seek_fireframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_fireframe ();
	QCPP_DONEG();
}
void ad_seek_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_fire ();
	QCPP_DONEG();
}
void ad_seek_arm_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_arm_explode ();
	QCPP_DONEG();
}
void ad_seek_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_seek_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_explode ();
	QCPP_DONEG();
}
void ad_seek_dieframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_dieframe ();
	QCPP_DONEG();
}
void ad_seek_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_die ();
	QCPP_DONEG();
}
void ad_seek_shield ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_shield ();
	QCPP_DONEG();
}
void ad_seek_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_seek_wakeup ();
	QCPP_DONEG();
}
void ad_monster_seeker ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_seeker ();
	QCPP_DONEG();
}
void ad_monster_juggernaut ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_juggernaut ();
	QCPP_DONEG();
}
} // namespace qct
