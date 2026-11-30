// ad_mon_bossmammoth.cpp -- the game code of QuakeC's ad/ad_mon_bossmammoth.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int takedamage = 59;
constexpr int ad_bouncegrenade = 3406;
constexpr int ad_reflectnails = 3409;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_reflectaxe = 3410;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_estate = 3338;
constexpr int model = 29;
constexpr int ad_part_active = 3711;
constexpr int ad_spr_frame = 3747;
constexpr int ad_part_vol = 3765;
constexpr int ad_part_limit = 3749;
constexpr int ad_part_life = 3750;
constexpr int ad_part_ofs = 3751;
constexpr int ad_part_vel = 3758;
constexpr int ad_part_emitter = 3704;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int alpha = 662;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int origin = 10;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int skin = 31;
constexpr int ad_gibtype = 3819;
constexpr int ad_gib5mdl = 3785;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_classgroup = 3227;
constexpr int effects = 32;
constexpr int count = 527;
constexpr int speed = 470;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_angle = 3442;
constexpr int finalangle = 524;
constexpr int finalangle_y = 525;
constexpr int fixangle = 69;
constexpr int ad_enemydist = 3518;
constexpr int ad_attack_state = 3032;
constexpr int ad_attack_sidedeny = 3444;
constexpr int ad_attack_offset_x = 3428;
constexpr int ad_attack_offset_y = 3429;
constexpr int ad_attack_sidestep = 3443;
constexpr int ad_attack_track = 3412;
constexpr int ad_waitmin3 = 3088;
constexpr int ad_walkframe = 3033;
constexpr int ad_attack_timer = 3424;
constexpr int lip = 528;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int ad_attack_finished = 3034;
constexpr int state = 529;
constexpr int style = 461;
constexpr int ad_gibdir = 3818;
constexpr int ad_attack_rage = 3440;
constexpr int ad_attack_frame = 3441;
constexpr int ad_attack_count = 3427;
constexpr int ad_attack_lifetime = 3426;
constexpr int ad_frame_box = 3248;
constexpr int max_health = 79;
constexpr int ad_bbmaxs = 3206;
constexpr int pos1 = 530;
constexpr int use = 43;
constexpr int ad_finaldest = 3068;
constexpr int ad_tno1 = 3329;
constexpr int ad_pain_finished = 3035;
constexpr int ad_attack_chance = 3421;
constexpr int deadflag = 61;
constexpr int ad_th_summon = 3394;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int flags = 76;
constexpr int yaw_speed = 86;
constexpr int ad_liquidcheck = 3396;
constexpr int ad_liquidbase = 3395;
constexpr int ad_dmgtimeframe = 3571;
constexpr int ad_dmgcombined = 3572;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_gibhealth = 3231;
constexpr int ad_bosswavetotal = 3574;
constexpr int ad_bosswaveqty = 3575;
constexpr int origin_z = 12;
constexpr int targetname = 91;
constexpr int ad_movelast = 3315;
constexpr int ad_tethertarget = 3842;
constexpr int ad_tetherrange = 3846;
constexpr int mdl = 496;
constexpr int ad_mdl2 = 3051;
constexpr int ad_weaponglow = 3464;
constexpr int ad_headmdl = 3242;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bbmins = 3203;
constexpr int ad_bboxtype = 3202;
constexpr int ad_bossflag = 3374;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_infightextra = 3529;
constexpr int ad_steptype = 3559;
constexpr int ad_blockudeath = 3820;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_attack_expflame = 3448;
constexpr int ad_proj_attqty = 3866;
constexpr int ad_part_exitsound = 3742;
constexpr int ad_part_exitpuff = 3740;
constexpr int height = 536;
constexpr int volume = 540;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int checkclient = 16;
constexpr int vectoyaw = 12;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int ChangeYaw = 43;
constexpr int te_explosion2 = 9681;
constexpr int droptofloor = 30;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossmammoth.qc:224
float ad_mammoth_FindTarget ()
{
	QCPP_ENTERF(18478, 3);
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
	QSETI(G->self, fld::enemy, 596677, ad_client);
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 596680, E(G->self)->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	QSETI(G->self, fld::goalentity, 596683, E(G->self)->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 596690, F(OFS_RETURN));
	// if (self.state == ad_MM_LOCKED) return ad_FALSE;
	if (E(G->self)->state == G->cVR_OffHand)
	{
		return QRET(0.0f);
	}
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossmammoth.qc:264
void ad_mammoth_WaveSetupHP ()
{
	QCPP_ENTERF(18479, 4);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (E(G->self)->ad_bosswave >= E(G->self)->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		QSETF(G->self, fld::health, 596702, E(G->self)->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		QSETF(G->self, fld::ad_bosswavetrig, 596704, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (E(G->self)->ad_bosswavetotal - E(G->self)->ad_bosswave) + 1.0f;
		t0 = t0 * E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::health, 596713, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = E(G->self)->health - E(G->self)->ad_bosswaveqty;
		QSETF(G->self, fld::ad_bosswavetrig, 596718, t0);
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

// ad/ad_mon_bossmammoth.qc:290
float ad_mammoth_WaveCheck ()
{
	QCPP_ENTERF(18480, 3);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		QSETI(G->self, fld::noise, 596755, QSTR(53425, ""));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			QSETI(G->self, fld::noise, 596761, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			QSETI(G->self, fld::noise, 596768, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			QSETI(G->self, fld::noise, 596775, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			QSETI(G->self, fld::noise, 596782, E(G->self)->noise4);
			// else if(self.ad_bosswave == 5) self.noise = self.ad_noise5;
			break;
		case 5:
			QSETI(G->self, fld::noise, 596789, E(G->self)->ad_noise5);
			break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise)), G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		QSETF(G->self, fld::ad_bosswave, 596799, E(G->self)->ad_bosswave + 1.0f);
		// ad_mammoth_WaveSetupHP();
		qc::ad_mammoth_WaveSetupHP();
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_mon_bossmammoth.qc:316
void ad_mammoth_shieldon ()
{
	QCPP_ENTERF(18481, 26);
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	QSETF(G->self, fld::takedamage, 596804, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	QSETF(G->self, fld::ad_bouncegrenade, 596806, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 596808, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 596810, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 596812, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Reflect axe damage
	QSETF(G->self, fld::ad_reflectaxe, 596814, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	QSETF(G->self, fld::ad_resist_nails, 596816, 1.0f);
	QSETF(G->self, fld::ad_resist_shells, 596818, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	QSETF(G->self, fld::ad_resist_cells, 596820, 1.0f);
	QSETF(G->self, fld::ad_resist_rockets, 596822, 1.0f);
	// sound (self, ad_CHAN_FEET, "mammoth/shield_on.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(69818, "mammoth/shield_on.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:331
void ad_mammoth_shieldoff ()
{
	QCPP_ENTERF(18482, 19);
	// self.takedamage = ad_DAMAGE_AIM; // Grenades can make contact
	QSETF(G->self, fld::takedamage, 596831, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	QSETF(G->self, fld::ad_bouncegrenade, 596833, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Allow nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 596835, 0.0f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 596837, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 596839, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Reflect axe damage
	QSETF(G->self, fld::ad_reflectaxe, 596841, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 596843, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 596845, 0.0f);
	// if (self.style == ad_MM_PHASE3)
	if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// { self.ad_resist_rockets = self.ad_resist_cells = 0.5; }
		QSETF(G->self, fld::ad_resist_cells, 596850, 0.5f);
		QSETF(G->self, fld::ad_resist_rockets, 596852, 0.5f);
		// else { self.ad_resist_rockets = self.ad_resist_cells = 0.75; }
	}
	else
	{
		QSETF(G->self, fld::ad_resist_cells, 596855, 0.75f);
		QSETF(G->self, fld::ad_resist_rockets, 596857, 0.75f);
		// sound (self, ad_CHAN_FEET, "mammoth/shield_off.wav", 1, ad_ATTN_NORM);
	}
	qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(69819, "mammoth/shield_off.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:347
void ad_mammothshield_finished ()
{
	QCPP_ENTERF(18483, 2);
	// void() ad_mammothshield_finished = { if (self.ad_attachment) self.ad_attachment.ad_estate = ad_ESTATE_OFF;};
	if (E(G->self)->ad_attachment)
	{
		QSETF(E(G->self)->ad_attachment, fld::ad_estate, 596869, G->VR_ATT_DAGGER_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:348
void ad_mammothshield_disable ()
{
	QCPP_ENTERF(18484, 2);
	// void() ad_mammothshield_disable = { if (self.ad_attachment) self.ad_attachment.ad_estate = ad_ESTATE_DISABLE;};
	if (E(G->self)->ad_attachment)
	{
		QSETF(E(G->self)->ad_attachment, fld::ad_estate, 596875, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:349
void ad_mammothshield_enable ()
{
	QCPP_ENTERF(18485, 2);
	// void() ad_mammothshield_enable = { if (self.ad_attachment) self.ad_attachment.ad_estate = ad_ESTATE_ON;};
	if (E(G->self)->ad_attachment)
	{
		QSETF(E(G->self)->ad_attachment, fld::ad_estate, 596881, G->TRUE_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:350
void ad_mammothshield_switchoff ()
{
	QCPP_ENTERF(18486, 2);
	// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_off(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// self.model = ""; setmodel(self, self.model);
	QSETI(G->self, fld::model, 596888, QSTR(53425, ""));
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:358
void ad_mammothshield_update ()
{
	QCPP_ENTERF(18487, 3);
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate == ad_ESTATE_OFF) { ad_mammothshield_switchoff(); return; }
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		qc::ad_mammothshield_switchoff();
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_part_emitter) {
	if (!E(G->self)->ad_part_emitter)
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
		QSETF(G->self, fld::ad_part_active, 596901, G->IID_ROCKETS_);
		// self.ad_spr_frame = ad_PARTICLE_BURST_BLUE;
		QSETF(G->self, fld::ad_spr_frame, 596903, G->FL_CLIENT_);
		// self.ad_part_vol = '32 32 16';  // Bounding box volume
		QSETV3(G->self, fld::ad_part_vol, 596905, glm::vec3(32.0f, 32.0f, 16.0f));
		// self.ad_part_limit = 50;   // Medium amount of particles
		QSETF(G->self, fld::ad_part_limit, 596907, 50.0f);
		// self.ad_part_life = 4;    // Longer lifetime
		QSETF(G->self, fld::ad_part_life, 596909, 4.0f);
		// self.ad_part_ofs = '0 0 80';  // Top of mammoth body
		QSETV3(G->self, fld::ad_part_ofs, 596911, glm::vec3(0.0f, 0.0f, 80.0f));
		// self.ad_part_vel = '0 0 4';  // Move upwards ... gradually
		QSETV3(G->self, fld::ad_part_vel, 596913, glm::vec3(0.0f, 0.0f, 4.0f));
		// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
		I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, G->VR_ATT_DAGGER_);
		QSETI(G->self, fld::ad_part_emitter, 596920, I(OFS_RETURN));
	}
	// if (self.ad_estate == ad_ESTATE_DISABLE) ad_mammothshield_switchoff();
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_mammothshield_switchoff();
		// else if (self.ad_estate == ad_ESTATE_ON) {
	}
	else if (E(G->self)->ad_estate == G->TRUE_)
	{
		// if (self.model == "") {
		if (QCPP_SEQ(E(G->self)->model, QSTR(53425, "")))
		{
			// self.model = self.owner.ad_weaponglow;
			QSETI(G->self, fld::model, 596935, E(E(G->self)->owner)->ad_weaponglow);
			// setmodel(self, self.model);
			QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
			// setsize(self,ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		}
		// setorigin(self, self.owner.origin);
		QBUILTIN(qb::setorigin, G->self, E(E(G->self)->owner)->origin);
		// self.angles = self.owner.angles;
		v0 = E(E(G->self)->owner)->angles;
		QSETV3(G->self, fld::angles, 596950, v0);
		// self.frame = self.owner.frame;
		QSETF(G->self, fld::frame, 596954, E(E(G->self)->owner)->frame);
		// if (self.owner.state == ad_MM_PAIN) self.alpha = random()*0.8;
		if (E(E(G->self)->owner)->state == G->MG3_DEMON_DEATH1_)
		{
			t0 = qbi::random() * 0.800000012f;
			QSETF(G->self, fld::alpha, 596962, t0);
			// else self.alpha = 0.7 + random()*0.3;
		}
		else
		{
			t0 = qbi::random() * 0.300000012f;
			QSETF(G->self, fld::alpha, 596968, 0.699999988f + t0);
			// if (self.alpha < 0.5) self.alpha = 0.01;
		}
		if (E(G->self)->alpha < 0.5f)
		{
			QSETF(G->self, fld::alpha, 596973, 0.00999999978f);
		}
		// self.think = ad_mammothshield_update;
	}
	QSETI(G->self, fld::think, 596975, G->ad_mammothshield_update);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 596978, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:400
void ad_mammothshield_setup ()
{
	QCPP_ENTERF(18488, 2);
	// if (self.ad_attachment) return;
	if (E(G->self)->ad_attachment)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attachment = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_attachment, 596985, I(OFS_RETURN));
	// self.ad_attachment.owner = self;
	QSETI(E(G->self)->ad_attachment, fld::owner, 596988, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
	QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 596991, G->VR_WZ_REACH_);
	// self.ad_attachment.model = "";
	QSETI(E(G->self)->ad_attachment, fld::model, 596994, QSTR(53425, ""));
	// self.ad_attachment.origin = self.origin;
	QSETV3(E(G->self)->ad_attachment, fld::origin, 596998, E(G->self)->origin);
	// self.ad_attachment.ad_estate = ad_ESTATE_DISABLE;
	QSETF(E(G->self)->ad_attachment, fld::ad_estate, 597001, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_attachment, fld::solid, 597004, 0.0f);
	// self.ad_attachment.movetype = ad_MOVETYPE_NOCLIP;
	QSETF(E(G->self)->ad_attachment, fld::movetype, 597007, G->FL_CLIENT_);
	// self.ad_attachment.velocity = '0 0 0';
	QSETV3(E(G->self)->ad_attachment, fld::velocity, 597010, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_attachment.frame = 0;
	QSETF(E(G->self)->ad_attachment, fld::frame, 597013, 0.0f);
	// self.ad_attachment.skin = 0;
	QSETF(E(G->self)->ad_attachment, fld::skin, 597016, 0.0f);
	// self.ad_attachment.think = ad_mammothshield_update;
	QSETI(E(G->self)->ad_attachment, fld::think, 597019, G->ad_mammothshield_update);
	// self.ad_attachment.nextthink = time + 0.1;
	QSETF(E(G->self)->ad_attachment, fld::nextthink, 597023, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:428
int ad_mammoth_devmarker ()
{
	QCPP_ENTERF(18489, 1);
	int ad_targ;
	// ad_targ = spawn();
	ad_targ = QBUILTINI(qb::spawn);
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_targ, fld::movetype, 597028, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	QSETF(ad_targ, fld::solid, 597030, 0.0f);
	// setmodel(ad_targ, ad_MODEL_BROKEN);
	QBUILTIN(qb::setmodel, ad_targ, G->ad_MODEL_BROKEN);
	// setorigin(ad_targ, self.origin);
	QBUILTIN(qb::setorigin, ad_targ, E(G->self)->origin);
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// return ad_targ;
	return QRET(ad_targ);
}

// ad/ad_mon_bossmammoth.qc:441
void ad_mammoth_genericgibs (float ad_genqty)
{
	QCPP_ENTERF(18490, 5);
	int t0;
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 597043, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_gib5mdl = "progs/gib_metal1.mdl";
	QSETI(G->self, fld::ad_gib5mdl, 597045, QSTR(69037, "progs/gib_metal1.mdl"));
	// ad_ThrowGib(15, ad_genqty + rint(random()*ad_genqty));
	t0 = QI(ad_genqty + qbi::rint(qbi::random() * ad_genqty));
	qc::ad_ThrowGib(15.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:450
void ad_mammoth_uniquegibs ()
{
	QCPP_ENTERF(18491, 3);
	// if (self.state == ad_MM_PHASE2_3) {
	if (E(G->self)->state == G->IID_EARTHQUAKE_)
	{
		// self.ad_gib1mdl = "progs/gib_mammoth1.mdl"; // Front light panel
		QSETI(G->self, fld::ad_gib1mdl, 597058, QSTR(69820, "progs/gib_mammoth1.mdl"));
		// self.ad_gib2mdl = "progs/gib_mammoth2.mdl"; // Corner chunk 1
		QSETI(G->self, fld::ad_gib2mdl, 597060, QSTR(69821, "progs/gib_mammoth2.mdl"));
		// self.ad_gib3mdl = "progs/gib_mammoth3.mdl"; // Arm piece
		QSETI(G->self, fld::ad_gib3mdl, 597062, QSTR(69822, "progs/gib_mammoth3.mdl"));
		// self.ad_gib4mdl = "progs/gib_mammoth4.mdl"; // Front light panel
		QSETI(G->self, fld::ad_gib4mdl, 597064, QSTR(69823, "progs/gib_mammoth4.mdl"));
		// self.ad_gib5mdl = "progs/gib_mammoth5.mdl"; // Arm piece
		QSETI(G->self, fld::ad_gib5mdl, 597066, QSTR(69824, "progs/gib_mammoth5.mdl"));
		// ad_ThrowGib(12, 2);      // Extra corners
		qc::ad_ThrowGib(12.0f, 2.0f);
		// ad_ThrowGib(13, 1); ad_ThrowGib(15, 1);  // two arms
		qc::ad_ThrowGib(13.0f, 1.0f);
		qc::ad_ThrowGib(15.0f, 1.0f);
		// else if (self.state == ad_MM_DEATH) {
	}
	else if (E(G->self)->state == G->MG3_BASE_HEALTH_)
	{
		// self.ad_gib1mdl = "progs/gib_mammoth6.mdl"; // Back panel
		QSETI(G->self, fld::ad_gib1mdl, 597081, QSTR(69825, "progs/gib_mammoth6.mdl"));
		// self.ad_gib2mdl = "progs/gib_mammoth7.mdl"; // Feet jet
		QSETI(G->self, fld::ad_gib2mdl, 597083, QSTR(69826, "progs/gib_mammoth7.mdl"));
		// self.ad_gib3mdl = "progs/gib_mammoth8.mdl"; // Grenade panel
		QSETI(G->self, fld::ad_gib3mdl, 597085, QSTR(69827, "progs/gib_mammoth8.mdl"));
		// self.ad_gib4mdl = "progs/gib_mammoth9.mdl"; // Corner chunk 2
		QSETI(G->self, fld::ad_gib4mdl, 597087, QSTR(69828, "progs/gib_mammoth9.mdl"));
		// self.ad_gib5mdl = "progs/gib_mammoth10.mdl"; // Back Fan
		QSETI(G->self, fld::ad_gib5mdl, 597089, QSTR(69829, "progs/gib_mammoth10.mdl"));
		// ad_ThrowGib(12, 2);      // three feet
		qc::ad_ThrowGib(12.0f, 2.0f);
		// ad_ThrowGib(13, 1); ad_ThrowGib(14, 3);  // grenade panel + corners
		qc::ad_ThrowGib(13.0f, 1.0f);
		qc::ad_ThrowGib(14.0f, 3.0f);
	}
	// ad_ThrowGib(11, 1); ad_ThrowGib(12, 1);
	qc::ad_ThrowGib(11.0f, 1.0f);
	qc::ad_ThrowGib(12.0f, 1.0f);
	// ad_ThrowGib(13, 1); ad_ThrowGib(14, 1);
	qc::ad_ThrowGib(13.0f, 1.0f);
	qc::ad_ThrowGib(14.0f, 1.0f);
	// ad_ThrowGib(15, 1);
	qc::ad_ThrowGib(15.0f, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:483
void ad_mammoth_smoke_think ()
{
	QCPP_ENTERF(18492, 8);
	// self.frame = self.frame + 1;
	QSETF(G->self, fld::frame, 597118, E(G->self)->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (E(G->self)->frame > E(G->self)->count)
	{
		qc::ad_SUB_Remove();
		// };
		QCPP_LEAVE(); return;
	}
	// else self.nextthink = time + self.speed;
	QSETF(G->self, fld::nextthink, 597128, G->time + E(G->self)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:491
void ad_mammoth_spritesmoke (glm::vec3 ad_smorg, glm::vec3 ad_smdir)
{
	QCPP_ENTERF(18493, 2);
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ext_dppart) return;
	if (G->ad_ext_dppart != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_newmis = spawn();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	QSETF(G->ad_newmis, fld::ad_classgroup, 597141, G->ad_CG_TEMPENT);
	// ad_newmis.movetype = ad_MOVETYPE_FLY;
	QSETF(G->ad_newmis, fld::movetype, 597143, G->AID_LAVA_NAILS_);
	// ad_newmis.solid = ad_SOLID_NOT;
	QSETF(G->ad_newmis, fld::solid, 597145, 0.0f);
	// setorigin(ad_newmis, ad_smorg);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_smorg);
	// setmodel(ad_newmis, ad_SBURST_SMOKE);
	QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_SMOKE);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.alpha = 0.85;  // Slightly transparent
	QSETF(G->ad_newmis, fld::alpha, 597157, 0.850000024f);
	// ad_newmis.effects = 32;  // Additive blending
	QSETF(G->ad_newmis, fld::effects, 597159, 32.0f);
	// ad_newmis.count = 6;   // Total frames
	QSETF(G->ad_newmis, fld::count, 597161, 6.0f);
	// ad_newmis.speed = 0.05;  // Frame speed
	QSETF(G->ad_newmis, fld::speed, 597163, 0.0500000007f);
	// ad_newmis.velocity = ad_smdir; // Move downward
	QSETV3(G->ad_newmis, fld::velocity, 597165, ad_smdir);
	// ad_newmis.think = ad_mammoth_smoke_think;
	QSETI(G->ad_newmis, fld::think, 597167, G->ad_mammoth_smoke_think);
	// ad_newmis.nextthink = time + ad_newmis.speed;
	QSETF(G->ad_newmis, fld::nextthink, 597171, G->time + E(G->ad_newmis)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:520
void ad_mammoth_jet (float ad_start_angle, float ad_curr_angle, float ad_rnd_smoke)
{
	QCPP_ENTERF(18494, 7);
	float t1, t2, t3;
	glm::vec3 ad_feetangle, ad_feetvec, ad_feetdest, v0;
	// ad_feetangle = '0 0 0';
	ad_feetangle = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_feetangle_y = self.angles_y + ad_start_angle + (ad_curr_angle * ad_MM_FEETANGLE);
	ad_feetangle.y = (E(G->self)->angles.y + ad_start_angle) + (ad_curr_angle * G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
	// makevectors (ad_feetangle);
	QBUILTIN(qb::makevectors, ad_feetangle);
	// ad_feetvec = self.origin + (v_forward * ad_MM_FEETHORZ) + (v_up * ad_MM_FEETVERT);
	v0 = E(G->self)->origin + (G->v_forward * G->IID_NAILS_);
	ad_feetvec = v0 + (G->v_up * G->ad_MM_FEETVERT);
	// ad_feetdest = ad_feetvec + (v_forward * ad_MM_FEETHORZ) + ((v_up * ad_MM_FEETVERT)*4);
	ad_feetdest = (ad_feetvec + (G->v_forward * G->IID_NAILS_)) + ((G->v_up * G->ad_MM_FEETVERT) * 4.0f);
	// ad_particle_stream(ad_feetvec, ad_feetdest, random()*2, 0.5+random(), 1+random(), 6, ad_PARTICLE_BURST_YELLOW);
	t1 = qbi::random() * 2.0f;
	t2 = 0.5f + qbi::random();
	t3 = 1.0f + qbi::random();
	qc::ad_particle_stream(ad_feetvec, ad_feetdest, t1, t2, t3, 6.0f, G->TRUE_);
	// if (random() < ad_rnd_smoke) {
	t1 = qbi::random() < ad_rnd_smoke;
	if (QI(t1))
	{
		// ad_feetdest = ad_feetdest + ((v_up * ad_MM_FEETVERT) * 2);
		ad_feetdest = ad_feetdest + ((G->v_up * G->ad_MM_FEETVERT) * 2.0f);
		// ad_particle_DPsmoke(ad_feetvec, ad_feetdest, 1, 3, 2, 7 );
		qc::ad_particle_DPsmoke(ad_feetvec, ad_feetdest, 1.0f, 3.0f, 2.0f, 7.0f);
		// ad_feetdest = v_forward + (-v_up * (200 + random() * 100));
		v0 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up;
		t1 = qbi::random() * 100.0f;
		ad_feetdest = G->v_forward + (v0 * (200.0f + t1));
		// ad_mammoth_spritesmoke(ad_feetvec+(-v_up * 10), ad_feetdest);
		qc::ad_mammoth_spritesmoke(ad_feetvec + ((glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 10.0f), ad_feetdest);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:547
void ad_mammoth_jeteffects (float ad_jet_frame, float ad_smoke_override)
{
	QCPP_ENTERF(18495, 4);
	// ad_mammoth_jet(self.ad_meleeoffset_x, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet(E(G->self)->ad_meleeoffset.x, ad_jet_frame, ad_smoke_override);
	// ad_mammoth_jet(self.ad_meleeoffset_y, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet(E(G->self)->ad_meleeoffset.y, ad_jet_frame, ad_smoke_override);
	// ad_mammoth_jet(self.ad_meleeoffset_z, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet(E(G->self)->ad_meleeoffset.z, ad_jet_frame, ad_smoke_override);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:560
void ad_mammoth_frontlight (float ad_litchance, float ad_litvolume)
{
	QCPP_ENTERF(18496, 2);
	float t0;
	// if (ad_litchance <= 0) ad_litchance =  random();
	if (ad_litchance <= 0.0f)
	{
		ad_litchance = qbi::random();
	}
	// if (ad_litchance < 0.2) self.noise = "mammoth/front_light3.wav";
	if (ad_litchance < 0.200000003f)
	{
		QSETI(G->self, fld::noise, 597249, QSTR(69830, "mammoth/front_light3.wav"));
		// else if (ad_litchance < 0.7) self.noise = "mammoth/front_light2.wav";
	}
	else if (ad_litchance < 0.699999988f)
	{
		QSETI(G->self, fld::noise, 597254, QSTR(69831, "mammoth/front_light2.wav"));
		// else self.noise = "mammoth/front_light1.wav";
	}
	else
	{
		QSETI(G->self, fld::noise, 597257, QSTR(69832, "mammoth/front_light1.wav"));
		// if (ad_litvolume <= 0) ad_litvolume = 0.25 + (random() * 0.65);
	}
	if (ad_litvolume <= 0.0f)
	{
		t0 = qbi::random() * 0.649999976f;
		ad_litvolume = 0.25f + t0;
	}
	// if (ad_litvolume > 1) ad_litvolume = 1;
	if (ad_litvolume > 1.0f)
	{
		ad_litvolume = 1.0f;
	}
	// sound (self, ad_CHAN_AUTO, self.noise, ad_litvolume, ad_ATTN_FEET);
	qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise)), ad_litvolume, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:575
void ad_mammoth_lightning (glm::vec3 ad_offset)
{
	QCPP_ENTERF(18497, 4);
	float t4;
	glm::vec3 ad_startvec, ad_randvec, ad_finishvec;
	// ad_randvec = ad_vecrand(0,16,ad_TRUE);
	ad_randvec = qc::ad_vecrand(0.0f, 16.0f, G->TRUE_);
	// ad_startvec = self.origin + ad_offset + ad_randvec;
	ad_startvec = (E(G->self)->origin + ad_offset) + ad_randvec;
	// ad_randvec = ad_vecrand(0,50,ad_TRUE);
	ad_randvec = qc::ad_vecrand(0.0f, 50.0f, G->TRUE_);
	// ad_randvec_z = ad_randvec_z + random()*25;
	t4 = qbi::random() * 25.0f;
	ad_randvec.z = ad_randvec.z + t4;
	// ad_finishvec = normalize(ad_randvec);
	ad_finishvec = qbi::normalize(ad_randvec);
	// traceline(ad_startvec, ad_startvec + ad_finishvec * 600, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_startvec, ad_startvec + (ad_finishvec * 600.0f), G->cVR_OffHand, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_startvec_x);
	qc::WriteCoord(G->cVR_OffHand, ad_startvec.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_startvec_y);
	qc::WriteCoord(G->cVR_OffHand, ad_startvec.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_startvec_z);
	qc::WriteCoord(G->cVR_OffHand, ad_startvec.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
	// if (random() < 0.5) sound (self, ad_CHAN_BODY, "mammoth/elec_arch1.wav", 1, ad_ATTN_NORM);
	t4 = qbi::random() < 0.5f;
	if (QI(t4))
	{
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69833, "mammoth/elec_arch1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_BODY, "mammoth/elec_arch2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69834, "mammoth/elec_arch2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:607
void ad_mammoth_plasmabolt (glm::vec3 ad_offset)
{
	QCPP_ENTERF(18498, 2);
	glm::vec3 ad_org, ad_randvec, ad_dir, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_randvec = ad_vecrand(0,16,ad_TRUE);
	ad_randvec = qc::ad_vecrand(0.0f, 16.0f, G->TRUE_);
	// ad_org = self.origin + ad_attack_vector(ad_offset) + ad_randvec;
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(ad_offset);
	ad_org = v0 + ad_randvec;
	// ad_randvec = ad_vecrand(0,50,ad_TRUE);
	ad_randvec = qc::ad_vecrand(0.0f, 50.0f, G->TRUE_);
	// ad_dir = normalize(ad_randvec);
	ad_dir = qbi::normalize(ad_randvec);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHLAZ + (random() * ad_SPEED_MAMMOTHLAZSKILL);
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::ad_attack_speed, 597370, G->VR_TRAILER_CLEAN_RADIUS_ + (F(OFS_RETURN) * G->MAX_CHARMER_DISTANCE_));
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONMAMMOTH, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONMAMMOTH, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:627
void ad_mammoth_explosions (float ad_expl_type, float ad_expl_high, float ad_expl_size, float ad_expl_silent)
{
	QCPP_ENTERF(18499, 2);
	float t0, t3;
	int ad_expl_wav;
	glm::vec3 ad_expl_vec = QV(77253); // (read before written on a path: the VM's slot)
	glm::vec3 ad_expl_org, v0;
	// if (ad_expl_type == ad_MM_EXPL_LEFT) ad_expl_vec = '30 38 0';
	if (ad_expl_type == G->TRUE_)
	{
		ad_expl_vec = glm::vec3(30.0f, 38.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_RIGHT) ad_expl_vec = '30 -38 0';
	}
	else if (ad_expl_type == G->VR_ATT_DAGGER_)
	{
		ad_expl_vec = glm::vec3(30.0f, -38.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_MIDL) ad_expl_vec = '28 16 0';
	}
	else if (ad_expl_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ad_expl_vec = glm::vec3(28.0f, 16.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_MIDC) ad_expl_vec = '28 0 0';
	}
	else if (ad_expl_type == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ad_expl_vec = glm::vec3(28.0f, 0.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_MIDR) ad_expl_vec = '28 -16 0';
	}
	else if (ad_expl_type == G->AID_LAVA_NAILS_)
	{
		ad_expl_vec = glm::vec3(28.0f, -16.0f, 0.0f);
	}
	// ad_expl_vec_y = ad_expl_vec_y + (ad_crandom() * 8);
	t0 = qc::ad_crandom() * 8.0f;
	ad_expl_vec.y = ad_expl_vec.y + t0;
	// ad_expl_vec_z = ad_expl_vec_z + ad_expl_high + (ad_crandom() * 8);
	t0 = ad_expl_vec.z + ad_expl_high;
	t3 = qc::ad_crandom() * 8.0f;
	ad_expl_vec.z = t0 + t3;
	// ad_expl_org = self.origin + ad_attack_vector(ad_expl_vec);
	v0 = E(G->self)->origin;
	ad_expl_org = v0 + qc::ad_attack_vector(ad_expl_vec);
	// if (ad_expl_size == 1) ad_expl_wav = "mammoth/explode_major.wav";
	if (ad_expl_size == 1.0f)
	{
		ad_expl_wav = QSTR(69847, "mammoth/explode_major.wav");
		// else ad_expl_wav = "mammoth/explode_minor.wav";
	}
	else
	{
		ad_expl_wav = QSTR(69848, "mammoth/explode_minor.wav");
		// if (ad_expl_silent) ad_expl_wav = "";
	}
	if (ad_expl_silent != 0.0f)
	{
		ad_expl_wav = QSTR(53425, "");
	}
	// if (ad_expl_size == 1) {
	if (ad_expl_size == 1.0f)
	{
		// ad_SpawnExplosion(ad_EXPLODE_BIG, ad_expl_org, ad_expl_wav);
		qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, ad_expl_org, ad_expl_wav);
		// ad_SpawnProjectileSmoke(ad_expl_org, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke(ad_expl_org, 150.0f, 50.0f, 150.0f);
		// if (random() < 0.7)
		t0 = qbi::random() < 0.699999988f;
		if (!QI(t0)) goto s597443;
		// ad_particle_dust(ad_expl_org, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(ad_expl_org, 10.0f + t0, 16.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_SpawnExplosion(ad_EXPLODE_MED, ad_expl_org, ad_expl_wav);
	qc::ad_SpawnExplosion(G->VR_ATT_DAGGER_, ad_expl_org, ad_expl_wav);
	// };
s597443:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:672
void ad_mammoth_tiltbody (float ad_startblock, float ad_endblock)
{
	QCPP_ENTERF(18500, 1);
	float ad_bodytilt, ad_startperc, ad_endperc;
	glm::vec3 ad_idealvec, ad_idealang;
	// ad_idealvec = ad_SUB_orgEnemyTarget() - self.origin;
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_idealvec = QV(OFS_RETURN) - E(G->self)->origin;
	// ad_idealang = vectoangles(ad_idealvec);
	ad_idealang = QBUILTINV(qb::vectoangles, ad_idealvec);
	// ad_idealang_z = 0;
	ad_idealang.z = 0.0f;
	// if (ad_idealang_x > 180) {
	if (ad_idealang.x > 180.0f)
	{
		// if (ad_idealang_x < (360 - ad_MM_ATTACKANGLE))
		if (ad_idealang.x < 325.0f)
		{
			// ad_idealang_x = 360 - ad_MM_ATTACKANGLE;
			ad_idealang.x = 325.0f;
		}
		// self.ad_attack_angle = 360 - ad_idealang_x;
		QSETF(G->self, fld::ad_attack_angle, 597457, 360.0f - ad_idealang.x);
		// else {
		// if (ad_idealang_x > ad_MM_ATTACKANGLE)
	}
	else
	{
		if (ad_idealang.x > G->ad_RND_OFFSET)
		{
			// ad_idealang_x = ad_MM_ATTACKANGLE;
			ad_idealang.x = G->ad_RND_OFFSET;
		}
		// self.ad_attack_angle = 0 - ad_idealang_x;
		QSETF(G->self, fld::ad_attack_angle, 597464, 0.0f - ad_idealang.x);
		// self.finalangle = '0 0 0';
	}
	QSETV3(G->self, fld::finalangle, 597466, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.finalangle_y = ad_idealang_y;
	QSETF(G->self, fld::finalangle_y, 597468, ad_idealang.y);
	// makevectors (self.finalangle);
	QBUILTIN(qb::makevectors, E(G->self)->finalangle);
	// ad_startperc = 1 / (ad_startblock + 1);
	ad_startperc = 1.0f / (ad_startblock + 1.0f);
	// ad_endperc = 1 / (ad_MM_ANIMBLOCK - ad_endblock);
	ad_endperc = 1.0f / (G->VR_MELEE_JUMP_ - ad_endblock);
	// if (self.ad_walkframe < ad_startblock) {
	if (E(G->self)->ad_walkframe < ad_startblock)
	{
		// ad_bodytilt = (self.ad_walkframe + 1) * ad_startperc;
		ad_bodytilt = (E(G->self)->ad_walkframe + 1.0f) * ad_startperc;
		// self.finalangle_x = ad_bodytilt * self.ad_attack_angle;
		QSETF(G->self, fld::finalangle, 597484, ad_bodytilt * E(G->self)->ad_attack_angle);
		// else if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.finalangle_x = 0;
	}
	else if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
	{
		QSETF(G->self, fld::finalangle, 597490, 0.0f);
		// else if (self.ad_walkframe > ad_endblock) {
	}
	else if (E(G->self)->ad_walkframe > ad_endblock)
	{
		// ad_bodytilt = (ad_MM_ANIMBLOCK - self.ad_walkframe) * ad_endperc;
		ad_bodytilt = (G->VR_MELEE_JUMP_ - E(G->self)->ad_walkframe) * ad_endperc;
		// self.finalangle_x = ad_bodytilt * self.ad_attack_angle;
		QSETF(G->self, fld::finalangle, 597501, ad_bodytilt * E(G->self)->ad_attack_angle);
		// else self.finalangle_x = -self.ad_attack_angle;
	}
	else
	{
		QSETF(G->self, fld::finalangle, 597506, 0.0f - E(G->self)->ad_attack_angle);
		// self.ideal_yaw = self.finalangle_y;
	}
	QSETF(G->self, fld::ideal_yaw, 597509, E(G->self)->finalangle.y);
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// self.angles = self.finalangle;
	QSETV3(G->self, fld::angles, 597513, E(G->self)->finalangle);
	// self.fixangle = ad_TRUE;
	QSETF(G->self, fld::fixangle, 597515, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:737
float ad_mammoth_CheckTether ()
{
	QCPP_ENTERF(18501, 5);
	float ad_currentdist;
	int t0;
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen(E(G->self)->origin - E(E(G->self)->ad_movelast)->origin);
	// if (ad_currentdist < self.ad_tetherrange) return ad_FALSE;
	if (ad_currentdist < E(G->self)->ad_tetherrange)
	{
		return QRET(0.0f);
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(ad_SUB_entEnemyTarget()) )
	t0 = QI(qc::ad_infront(QI(QF(E(G->self)->ad_movelast))));
	if (QF(t0) != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(qc::ad_SUB_entEnemyTarget())));
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// else return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_mon_bossmammoth.qc:756
void ad_mammothCheckAttack ()
{
	QCPP_ENTERF(18502, 1);
	float t0;
	int t1;
	glm::vec3 ad_armorg, ad_eorg, v0;
	// if (ad_mammoth_WaveCheck() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_mammoth_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 597555, E(G->self)->ad_enemytarget);
		}
		// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_TRUE);
	}
	F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(597560, 2, qct::ad_range_distance);
	QSETF(G->self, fld::ad_enemydist, 597561, F(OFS_RETURN));
	// if (ad_HazardProjectile_CheckLimit(self, self.ad_proj_attqty_z)) {
	t0 = qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_proj_attqty.z) != 0.0f;
	if (QI(t0))
	{
		// if (self.ad_enemydist < ad_MONAI_MELEEMAMMOTH) {
		if (E(G->self)->ad_enemydist < G->QVR_VRBITS0_MAINHAND_RELOADING_)
		{
			// self.ad_attack_state = ad_AS_MELEE;
			QSETF(G->self, fld::ad_attack_state, 597571, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_sidedeny = ad_FALSE;
	}
	QSETF(G->self, fld::ad_attack_sidedeny, 597574, 0.0f);
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_eorg = self.enemy.origin + self.enemy.view_ofs;
		v0 = E(E(G->self)->enemy)->origin;
		ad_eorg = v0 + E(E(G->self)->enemy)->view_ofs;
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// if (self.style == ad_MM_PHASE3) ad_armorg = self.origin + ad_attack_vector('30 24 46');
		if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			v0 = E(G->self)->origin;
			ad_armorg = v0 + qc::ad_attack_vector(glm::vec3(30.0f, 24.0f, 46.0f));
			// else ad_armorg = self.origin + ad_attack_vector('30 38 46');
		}
		else
		{
			v0 = E(G->self)->origin;
			ad_armorg = v0 + qc::ad_attack_vector(glm::vec3(30.0f, 38.0f, 46.0f));
			// traceline (ad_armorg, ad_eorg, ad_TRUE, self);
		}
		QBUILTIN(qb::traceline, ad_armorg, ad_eorg, G->TRUE_, G->self);
		// if (trace_fraction == 1) ad_enemy_vis = ad_TRUE;
		if (G->trace_fraction == 1.0f)
		{
			G->ad_enemy_vis = G->TRUE_;
			// else {
			// if (self.style == ad_MM_PHASE3) ad_armorg = self.origin + ad_attack_vector('30 -24 46');
		}
		else
		{
			if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				v0 = E(G->self)->origin;
				ad_armorg = v0 + qc::ad_attack_vector(glm::vec3(30.0f, -24.0f, 46.0f));
				// else ad_armorg = self.origin + ad_attack_vector('30 -38 46');
			}
			else
			{
				v0 = E(G->self)->origin;
				ad_armorg = v0 + qc::ad_attack_vector(glm::vec3(30.0f, -38.0f, 46.0f));
				// traceline (ad_armorg, ad_eorg, ad_TRUE, self);
			}
			QBUILTIN(qb::traceline, ad_armorg, ad_eorg, G->TRUE_, G->self);
			// if (trace_fraction == 1) ad_enemy_vis = ad_TRUE;
			if (G->trace_fraction == 1.0f)
			{
				G->ad_enemy_vis = G->TRUE_;
			}
			// if (ad_enemy_vis) self.ad_attack_sidedeny = ad_TRUE;
		}
		if (G->ad_enemy_vis != 0.0f)
		{
			QSETF(G->self, fld::ad_attack_sidedeny, 597627, G->TRUE_);
		}
		// if (self.ad_attack_finished < time && ad_enemy_vis) {
	}
	if ((E(G->self)->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		// if (ad_mammoth_CheckTether() || self.ad_enemydist < ad_MONAI_RANGEMAMMOTH) {
		t0 = qc::ad_mammoth_CheckTether();
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			t1 = QI(E(G->self)->ad_enemydist < G->VR_TRAILER_CLEAN_RADIUS_);
		}
		if (t0 || QF(t1))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 597644, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_mammoth_CheckTether()) return;
	}
	t0 = qc::ad_mammoth_CheckTether() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s597663;
		QSETF(G->self, fld::ad_attack_state, 597658, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 597661, G->VR_ATT_DAGGER_);
	// };
s597663:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:844
void ad_mammoth_laser (glm::vec3 ad_offset, float ad_side)
{
	QCPP_ENTERF(18503, 2);
	float ad_sideoff;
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
	QSETF(G->self, fld::effects, 597673, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_offset);
	// if (ad_side < 0) {
	if (ad_side < 0.0f)
	{
		// if (self.ad_attack_offset_x <= 0) {
		if (E(G->self)->ad_attack_offset.x <= 0.0f)
		{
			// ad_sideoff = ad_side * (3 + random() + random());
			t0 = QI(3.0f + qbi::random());
			t0 = QI(QF(t0) + qbi::random());
			ad_sideoff = ad_side * QF(t0);
			// self.ad_attack_offset_x = ad_sideoff;
			QSETF(G->self, fld::ad_attack_offset_x, 597697, ad_sideoff);
			// else ad_sideoff = self.ad_attack_offset_x;
		}
		else
		{
			ad_sideoff = E(G->self)->ad_attack_offset.x;
			// else {
			// if (self.ad_attack_offset_y <= 0) {
		}
	}
	else if (E(G->self)->ad_attack_offset.y <= 0.0f)
	{
		// ad_sideoff = ad_side * (3 + random() + random());
		t0 = QI(3.0f + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		ad_sideoff = ad_side * QF(t0);
		// self.ad_attack_offset_y = ad_sideoff;
		QSETF(G->self, fld::ad_attack_offset_y, 597710, ad_sideoff);
		// else ad_sideoff = self.ad_attack_offset_y;
	}
	else
	{
		ad_sideoff = E(G->self)->ad_attack_offset.y;
		// ad_dir = ad_SUB_orgEnemyTarget() + (v_up * 12) + (v_right * ad_sideoff);
	}
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = (QV(OFS_RETURN) + (G->v_up * 12.0f)) + (G->v_right * ad_sideoff);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHLAZ + (ad_skill * ad_SPEED_MAMMOTHLAZSKILL);
	t1 = QCPP_ADDRESS(G->self, fld::ad_attack_speed, 597724);
	QCPP_STOREP(t1, QI(G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_)));
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// if (ad_skill <= ad_SKILL_HARD || self.state == ad_MM_ATTACKLASER1)
		t0 = QI(G->ad_skill <= G->VR_ATT_DAGGER_);
		if (!t0)
		{
			t1 = QI(E(G->self)->state == G->VR_MELEE_JUMP_);
		}
		if (QF(t0) || QF(t1))
		{
			// self.ad_attack_sidestep = self.ad_walkframe;
			QSETF(G->self, fld::ad_attack_sidestep, 597736, E(G->self)->ad_walkframe);
		}
		// if (self.ad_walkframe == self.ad_attack_sidestep)
		if (E(G->self)->ad_walkframe == E(G->self)->ad_attack_sidestep)
		{
			// self.ad_attack_track = ad_SUB_Tracking(ad_SUB_orgEnemyTarget(), ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
			v0 = qc::ad_SUB_orgEnemyTarget();
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			QSETV(OFS_RETURN, qc::ad_SUB_Tracking(v0, ad_offset, QI(F(OFS_RETURN)), E(G->self)->ad_attack_speed));
			QSETV3(G->self, fld::ad_attack_track, 597750, QV(OFS_RETURN));
			// else
			// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
		}
		else
		{
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			QSETV(OFS_RETURN, qc::ad_SUB_Tracking(E(G->self)->ad_attack_track, ad_offset, QI(F(OFS_RETURN)), E(G->self)->ad_attack_speed));
			QSETV3(G->self, fld::ad_attack_track, 597759, QV(OFS_RETURN));
			// ad_vec = normalize(self.ad_attack_track - ad_org);
		}
		ad_vec = qbi::normalize(E(G->self)->ad_attack_track - ad_org);
	}
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:917
void ad_mammoth_rocket (glm::vec3 ad_offset, float ad_side)
{
	QCPP_ENTERF(18504, 2);
	float ad_sideoff;
	int t0;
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
	QSETF(G->self, fld::effects, 597780, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "mammoth/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69861, "mammoth/rocket_fire.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHROCK + (ad_skill * ad_SPEED_MAMMOTHROCKSKILL);
	QSETF(G->self, fld::ad_attack_speed, 597790, G->ad_SPEED_DGQFB + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_offset);
	// if (ad_side < 0) {
	if (ad_side < 0.0f)
	{
		// if (self.ad_attack_offset_x <= 0) {
		if (E(G->self)->ad_attack_offset.x <= 0.0f)
		{
			// ad_sideoff = ad_side * (3 + random() + random());
			t0 = QI(3.0f + qbi::random());
			t0 = QI(QF(t0) + qbi::random());
			ad_sideoff = ad_side * QF(t0);
			// self.ad_attack_offset_x = ad_sideoff;
			QSETF(G->self, fld::ad_attack_offset_x, 597808, ad_sideoff);
			// else ad_sideoff = self.ad_attack_offset_x;
		}
		else
		{
			ad_sideoff = E(G->self)->ad_attack_offset.x;
			// else {
			// if (self.ad_attack_offset_y <= 0) {
		}
	}
	else if (E(G->self)->ad_attack_offset.y <= 0.0f)
	{
		// ad_sideoff = ad_side * (3 + random() + random());
		t0 = QI(3.0f + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		ad_sideoff = ad_side * QF(t0);
		// self.ad_attack_offset_y = ad_sideoff;
		QSETF(G->self, fld::ad_attack_offset_y, 597821, ad_sideoff);
		// else ad_sideoff = self.ad_attack_offset_y;
	}
	else
	{
		ad_sideoff = E(G->self)->ad_attack_offset.y;
		// ad_dir = ad_SUB_orgEnemyTarget() + (v_right * ad_sideoff);
	}
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dir = QV(OFS_RETURN) + (G->v_right * ad_sideoff);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_MAMMOTH, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_vec, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_MAMMOTH, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:959
void ad_mammoth_grenade (glm::vec3 ad_offset, float ad_side)
{
	QCPP_ENTERF(18505, 2);
	float ad_enemy_vlen, ad_targetang;
	int t3;
	glm::vec3 ad_org, ad_eorg, ad_torg, ad_ang, ad_dir, ad_avel, v0;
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
	QSETF(G->self, fld::effects, 597847, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/grenade.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_PLAYGRENADE + (ad_crandom()*32);
	t3 = QI(qc::ad_crandom() * 32.0f);
	QSETF(G->self, fld::ad_attack_speed, 597858, G->VR_TRAILER_CLEAN_RADIUS_ + QF(t3));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_offset);
	// ad_eorg = ad_SUB_orgEnemyTarget();
	ad_eorg = qc::ad_SUB_orgEnemyTarget();
	// ad_enemy_vlen = vlen(ad_eorg - self.origin);
	ad_enemy_vlen = qbi::vlen(ad_eorg - E(G->self)->origin);
	// ad_torg = self.origin + (v_forward * ad_enemy_vlen);
	ad_torg = E(G->self)->origin + (G->v_forward * ad_enemy_vlen);
	// ad_torg_z = ad_eorg_z + (ad_crandom()*16);
	t3 = QI(qc::ad_crandom() * 16.0f);
	ad_torg.z = ad_eorg.z + QF(t3);
	// ad_torg = ad_torg + (v_right * (ad_side * 8));
	ad_torg = ad_torg + (G->v_right * (ad_side * 8.0f));
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, self.ad_attack_speed);
	ad_targetang = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, ad_torg, E(G->self)->ad_attack_speed);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * E(G->self)->ad_attack_speed;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_GLMON);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_GLMON);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1002
void ad_mammoth_coreattack (glm::vec3 ad_offset)
{
	QCPP_ENTERF(18506, 2);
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
	QSETF(G->self, fld::effects, 597915, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_offset);
	// ad_dir = ad_SUB_orgEnemyTarget();
	ad_dir = qc::ad_SUB_orgEnemyTarget();
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHLAZ + (ad_skill * ad_SPEED_MAMMOTHLAZSKILL);
	QSETF(G->self, fld::ad_attack_speed, 597936, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// if (ad_skill >= ad_SKILL_HARD) {
	if (G->ad_skill >= G->VR_ATT_DAGGER_)
	{
		// if (ad_skill <= ad_SKILL_HARD) self.ad_attack_sidestep = self.ad_walkframe;
		if (G->ad_skill <= G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_sidestep, 597943, E(G->self)->ad_walkframe);
		}
		// if (self.ad_walkframe == self.ad_attack_sidestep)
		if (E(G->self)->ad_walkframe == E(G->self)->ad_attack_sidestep)
		{
			// self.ad_attack_track = ad_SUB_Tracking(ad_SUB_orgEnemyTarget(), ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
			v0 = qc::ad_SUB_orgEnemyTarget();
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			QSETV(OFS_RETURN, qc::ad_SUB_Tracking(v0, ad_offset, QI(F(OFS_RETURN)), E(G->self)->ad_attack_speed));
			QSETV3(G->self, fld::ad_attack_track, 597957, QV(OFS_RETURN));
			// else
			// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
		}
		else
		{
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			QSETV(OFS_RETURN, qc::ad_SUB_Tracking(E(G->self)->ad_attack_track, ad_offset, QI(F(OFS_RETURN)), E(G->self)->ad_attack_speed));
			QSETV3(G->self, fld::ad_attack_track, 597966, QV(OFS_RETURN));
			// ad_vec = normalize(self.ad_attack_track - ad_org);
		}
		ad_vec = qbi::normalize(E(G->self)->ad_attack_track - ad_org);
	}
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_RICLASER, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_RICLASER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1040
void ad_mammoth_jetdump ()
{
	QCPP_ENTERF(18507, 2);
	float ad_targetang;
	int t3;
	glm::vec3 ad_org, ad_torg, ad_dir, ad_ang, v0;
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
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector('0 0 -24');
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(glm::vec3(0.0f, 0.0f, -24.0f));
	// ad_torg = ad_SUB_orgEnemyTarget();
	ad_torg = qc::ad_SUB_orgEnemyTarget();
	// ad_torg_x = ad_torg_x + (ad_crandom() * 64);
	t3 = QI(qc::ad_crandom() * 64.0f);
	ad_torg.x = ad_torg.x + QF(t3);
	// ad_torg_y = ad_torg_y + (ad_crandom() * 64);
	t3 = QI(qc::ad_crandom() * 64.0f);
	ad_torg.y = ad_torg.y + QF(t3);
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, ad_org, ad_torg, ad_SPEED_FLAME);
	ad_targetang = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, ad_org, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = ( (v_forward * (1 + random()*0.5)) + (v_right * (ad_crandom()*0.1)) ) * ad_SPEED_FLAME;
	t3 = QI(qbi::random() * 0.5f);
	v0 = G->v_forward * (1.0f + QF(t3));
	t3 = QI(qc::ad_crandom() * 0.100000001f);
	ad_dir = (v0 + (G->v_right * QF(t3))) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_Launch_Flame (self, ad_org, ad_dir, ad_FLAME_RED, -1, -1, ad_SPEED_FLAME);
	qc::ad_Launch_Flame(G->self, ad_org, ad_dir, G->cVR_OffHand, -1.0f, -1.0f, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1070
void ad_mammoth_jetexplosion (float ad_fireqty)
{
	QCPP_ENTERF(18508, 2);
	float ad_targetang, ad_fire_loop, ad_fire_time, t3;
	glm::vec3 ad_torg, ad_dir, ad_ang, v0;
	// if (ad_fireqty <= 0) return;
	if (ad_fireqty <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_fire_loop = ad_fireqty;
	ad_fire_loop = ad_fireqty;
	// while (ad_fire_loop > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_fire_loop > 0.0f)) break;
		// ad_fire_loop = ad_fire_loop - 1;
		ad_fire_loop = ad_fire_loop - 1.0f;
		// ad_ang = '0 0 0';
		ad_ang = glm::vec3(0.0f, 0.0f, 0.0f);
		// ad_ang_y = rint(random()*360);
		ad_ang.y = qbi::rint(qbi::random() * 360.0f);
		// makevectors (ad_ang);
		QBUILTIN(qb::makevectors, ad_ang);
		// ad_torg = self.origin + (v_forward * (10 + (random() * 10)));
		v0 = E(G->self)->origin;
		t3 = qbi::random() * 10.0f;
		ad_torg = v0 + (G->v_forward * (10.0f + t3));
		// ad_torg_z = ad_torg_z + (random() * 16);
		t3 = qbi::random() * 16.0f;
		ad_torg.z = ad_torg.z + t3;
		// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_FLAME);
		ad_targetang = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_ang = vectoangles(ad_torg - self.origin);
		ad_ang = QBUILTINV(qb::vectoangles, ad_torg - E(G->self)->origin);
		// ad_ang_x = -ad_targetang; // Negative = upwards angle
		ad_ang.x = 0.0f - ad_targetang;
		// makevectors (ad_ang);
		QBUILTIN(qb::makevectors, ad_ang);
		// ad_dir = ( (v_forward * (0.5 + random() * 0.5)) ) * ad_SPEED_FLAME;
		t3 = qbi::random() * 0.5f;
		ad_dir = (G->v_forward * (0.5f + t3)) * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_fire_time = 8 + (random()*8);
		t3 = qbi::random() * 8.0f;
		ad_fire_time = 8.0f + t3;
		// ad_Launch_Flame (self, self.origin, ad_dir, ad_FLAME_RED, -1, ad_fire_time, ad_SPEED_FLAME);
		qc::ad_Launch_Flame(G->self, E(G->self)->origin, ad_dir, G->cVR_OffHand, -1.0f, ad_fire_time, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1104
void ad_mammoth_firewreck (float ad_fireqty)
{
	QCPP_ENTERF(18509, 1);
	float ad_fire_loop, ad_fire_time, t0;
	glm::vec3 ad_org, v0, v1;
	// ad_fire_loop = ad_fireqty;
	ad_fire_loop = ad_fireqty;
	// while (ad_fire_loop > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_fire_loop > 0.0f)) break;
		// ad_fire_loop = ad_fire_loop - 1;
		ad_fire_loop = ad_fire_loop - 1.0f;
		// ad_org = self.origin + ('24 24 0' * ad_crandom()) + ('0 0 8' * random());
		v0 = E(G->self)->origin;
		v1 = glm::vec3(24.0f, 24.0f, 0.0f) * qc::ad_crandom();
		v0 = v0 + v1;
		v1 = glm::vec3(0.0f, 0.0f, 8.0f) * qbi::random();
		ad_org = v0 + v1;
		// ad_fire_time = 16 + (random()*8);
		t0 = qbi::random() * 8.0f;
		ad_fire_time = 16.0f + t0;
		// ad_Launch_Flame (self, ad_org, '0 0 0', ad_FLAME_RED, -1, ad_fire_time, 0);
		qc::ad_Launch_Flame(G->self, ad_org, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand, -1.0f, ad_fire_time, 0.0f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1124
void ad_mammoth_fireprojectile (float ad_proj_type, glm::vec3 ad_body_offset, float ad_robotside)
{
	QCPP_ENTERF(18510, 2);
	glm::vec3 ad_bodyorg;
	// if (ad_proj_type == ad_MM_PROJGREN) ad_bodyorg = ad_body_offset;
	if (ad_proj_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ad_bodyorg = ad_body_offset;
		// else ad_bodyorg = ad_mathlib_vectorotateY(ad_body_offset, self.ad_attack_angle);
	}
	else
	{
		ad_bodyorg = qc::ad_mathlib_vectorotateY(ad_body_offset, E(G->self)->ad_attack_angle);
		// if (ad_proj_type == ad_MM_PROJLASER) ad_mammoth_laser(ad_bodyorg, ad_robotside);
	}
	if (ad_proj_type == G->TRUE_)
	{
		qc::ad_mammoth_laser(ad_bodyorg, ad_robotside);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_proj_type == ad_MM_PROJROCK) ad_mammoth_rocket(ad_bodyorg, ad_robotside);
	if (ad_proj_type == G->VR_ATT_DAGGER_)
	{
		qc::ad_mammoth_rocket(ad_bodyorg, ad_robotside);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_proj_type == ad_MM_PROJGREN) ad_mammoth_grenade(ad_bodyorg, ad_robotside);
	if (ad_proj_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_mammoth_grenade(ad_bodyorg, ad_robotside);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_proj_type == ad_MM_PROJCORE) ad_mammoth_coreattack(ad_bodyorg);
	if (ad_proj_type == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_mammoth_coreattack(ad_bodyorg);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1147
void ad_mammoth_frame ()
{
	QCPP_ENTERF(18511, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.style != ad_MM_PHASE4) {
	if (E(G->self)->style != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (self.health < 1) return;
		if (E(G->self)->health < 1.0f)
		{
			QCPP_LEAVE(); return;
		}
		// ad_mammoth_jeteffects(self.ad_walkframe, 0.25);
		qc::ad_mammoth_jeteffects(E(G->self)->ad_walkframe, 0.25f);
		// if (self.ad_waitmin3 < time) {
		if (E(G->self)->ad_waitmin3 < G->time)
		{
			// self.ad_waitmin3 = time + 1.3;
			QSETF(G->self, fld::ad_waitmin3, 598152, G->time + 1.29999995f);
			// sound (self, ad_CHAN_AUTO, "mammoth/idledrone2.wav", self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->cVR_OffHand, QSTR(69862, "mammoth/idledrone2.wav"), E(G->self)->volume, G->TRUE_);
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 598161);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_mammoth_frame;
	QSETI(G->self, fld::think, 598163, G->ad_mammoth_frame);
	// if (ad_mammoth_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F(OFS_RETURN) = qc::ad_mammoth_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_summon);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.state == ad_MM_STAND || self.state == ad_MM_WALK || self.state == ad_MM_RUN) {
	t0 = E(G->self)->state == G->AID_LAVA_NAILS_;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->state == G->MOVETYPE_BOUNCE_);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->state == G->IID_WETSUIT_);
	}
	if (t0 || QF(t1))
	{
		// if (self.ad_walkframe == 5 || self.ad_walkframe == 8 || self.ad_walkframe == 12)
		t0 = E(G->self)->ad_walkframe == 5.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 8.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 12.0f);
		}
		if (t0 || QF(t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
		}
		// if (self.style == ad_MM_PHASE1) self.frame = $runA1 + self.ad_walkframe;
		if (E(G->self)->style == G->TRUE_)
		{
			QSETF(G->self, fld::frame, 598205, 111.0f + E(G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE2) self.frame = $runB1 + self.ad_walkframe;
		}
		else if (E(G->self)->style == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::frame, 598213, 221.0f + E(G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE3) self.frame = ($runC1 + self.ad_walkframe) - $blank2;
		}
		else if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			QSETF(G->self, fld::frame, 598222, (277.0f + E(G->self)->ad_walkframe) - 256.0f);
			// else dprint("\b[MAMMOTH]\b Movement phase not detected!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(69864, "......... Movement phase not detected!\n"));
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598229);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
	}
	// if (self.state == ad_MM_STAND) {
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 598234, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_FLY;
		QSETF(G->self, fld::movetype, 598236, G->AID_LAVA_NAILS_);
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
		t0 = E(G->self)->velocity.x == 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->velocity.y == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.ad_attack_timer < time) {
			if (E(G->self)->ad_attack_timer < G->time)
			{
				// self.ad_attack_timer = time + 1;
				QSETF(G->self, fld::ad_attack_timer, 598249, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E(G->self)->lip < 1.0f)
				{
					QSETF(G->self, fld::lip, 598254, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					QSETF(G->self, fld::lip, 598257, -1.0f);
					// self.velocity_z = 4 * self.lip;
				}
				t1 = QCPP_ADDRESS(G->self, fld::velocity_z, 598261);
				QCPP_STOREP(t1, QI(4.0f * E(G->self)->lip));
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = E(G->self)->velocity * E(G->self)->ad_velocityfriction;
			QSETV3(G->self, fld::velocity, 598267, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = E(G->self)->velocity.x > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.x < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity, 598276, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = E(G->self)->velocity.y > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.y < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity_y, 598285, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = E(G->self)->velocity.z > -5.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.z < 5.0f);
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::velocity_z, 598294, 0.0f);
			}
			// self.ad_attack_finished = time + 0.3;
			t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 598297);
			QCPP_STOREP(t1, QI(G->time + 0.300000012f));
			// if (ad_mammoth_FindTarget ()) ad_FoundTarget();
		}
		t0 = qc::ad_mammoth_FindTarget() != 0.0f;
		if (QI(t0))
		{
			qc::ad_FoundTarget();
		}
		// else {
		// self.solid = ad_SOLID_SLIDEBOX;
	}
	else
	{
		QSETF(G->self, fld::solid, 598304, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 598306, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 598308, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (self.state == ad_MM_WALK || self.state == ad_MM_RUN) {
	}
	t0 = E(G->self)->state == G->MOVETYPE_BOUNCE_;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->state == G->IID_WETSUIT_);
	}
	if (t0 || QF(t1))
	{
		// if (self.state == ad_MM_WALK) {
		if (E(G->self)->state == G->MOVETYPE_BOUNCE_)
		{
			// if (ad_mammoth_CheckTether()) { ad_ai_walk(0); ad_ai_face(); }
			t0 = qc::ad_mammoth_CheckTether() != 0.0f;
			if (QI(t0))
			{
				qc::ad_ai_walk(0.0f);
				qc::ad_ai_face();
				// else ad_ai_walk(6);
			}
			else
			{
				qc::ad_ai_walk(6.0f);
				// else {
				// if (ad_mammoth_CheckTether()) { ad_ai_run(0); ad_ai_face(); }
			}
		}
		else
		{
			t0 = qc::ad_mammoth_CheckTether() != 0.0f;
			if (QI(t0))
			{
				qc::ad_ai_run(0.0f);
				qc::ad_ai_face();
				// else ad_ai_run(6);
			}
			else
			{
				qc::ad_ai_run(6.0f);
				// else if (self.state == ad_MM_PHASE1_2) {
			}
		}
	}
	else if (E(G->self)->state == G->IID_ANTIGRAV_)
	{
		// if (self.ad_walkframe == 5 || self.ad_walkframe == 7 || self.ad_walkframe == 10)
		t0 = E(G->self)->ad_walkframe == 5.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 7.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 10.0f);
		}
		if (t0 || QF(t1))
		{
			// ad_mammoth_frontlight(ad_TRUE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->TRUE_, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 0)
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 0:
			// sound (self, ad_CHAN_BODY, "mammoth/arms_start.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69865, "mammoth/arms_start.wav"), 1.0f, G->TRUE_);
			// else if (self.ad_walkframe == 14) ad_mammoth_frontlight(ad_TRUE, ad_TRUE);
			break;
		case 14:
			qc::ad_mammoth_frontlight(G->TRUE_, G->TRUE_);
			// else if (self.ad_walkframe == 15)
			break;
		case 15:
			// sound (self, ad_CHAN_BODY, "mammoth/arms_finish.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69866, "mammoth/arms_finish.wav"), 1.0f, G->TRUE_);
			break;
		}
		// ad_ai_face();
		qc::ad_ai_face();
		// self.frame = $switch1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 598386, 141.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598390);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.state = ad_MM_RUN;
			QSETF(G->self, fld::state, 598395, G->IID_WETSUIT_);
			// self.style = ad_MM_PHASE2;
			QSETF(G->self, fld::style, 598397, G->VR_ATT_DAGGER_);
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 598399, 0.0f);
			// ad_mammoth_shieldoff();  // Default resistance
			qc::ad_mammoth_shieldoff();
			// ad_mammothshield_disable(); // Disable blue shield
			qc::ad_mammothshield_disable();
		}
		// else if (self.state == ad_MM_PHASE2_3) {
	}
	else if (E(G->self)->state == G->IID_EARTHQUAKE_)
	{
		// ad_ai_face();
		qc::ad_ai_face();
		// if (random() < 0.5) ad_mammoth_lightning('0 0 32');
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_mammoth_lightning(glm::vec3(0.0f, 0.0f, 32.0f));
		}
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// if (self.ad_walkframe == 0) {
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 0:
			// self.ad_gibdir = ad_MON_GIBFOUNTAIN;
			QSETF(G->self, fld::ad_gibdir, 598418, G->CONTENT_WATER_);
			// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 40, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->TRUE_, 40.0f, 0.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 52, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->VR_ATT_DAGGER_, 52.0f, 1.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 1) {
			break;
		case 1:
			// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->TRUE_, 48.0f, 1.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 24, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 24.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 2) {
			break;
		case 2:
			// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 40, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->VR_ATT_DAGGER_, 40.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 3) {
			break;
		case 3:
			// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->VR_ATT_DAGGER_, 48.0f, 1.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 24, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 24.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 4) {
			break;
		case 4:
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 48, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 48.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 5) {
			break;
		case 5:
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 64, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 64.0f, 1.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 32, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 32.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 6) {
			break;
		case 6:
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 48, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 48.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 7) {
			break;
		case 7:
			// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 40, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->VR_ATT_DAGGER_, 40.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 8) {
			break;
		case 8:
			// ad_mammoth_genericgibs(3);
			qc::ad_mammoth_genericgibs(3.0f);
			// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->VR_ATT_DAGGER_, 48.0f, 1.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 32, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 32.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 9) {
			break;
		case 9:
			// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 40, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->TRUE_, 40.0f, 0.0f, G->cVR_OffHand);
			// else if (self.ad_walkframe == 10) {
			break;
		case 10:
			// ad_mammoth_genericgibs(6);
			qc::ad_mammoth_genericgibs(6.0f);
			// ad_mammoth_uniquegibs();
			qc::ad_mammoth_uniquegibs();
			// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 50, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->TRUE_, 50.0f, 1.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 48, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 48.0f, 0.0f, G->cVR_OffHand);
			// setmodel(self, self.ad_mdl2);     // SWITCH model
			QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_mdl2));
			// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
			QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
			// ad_mammoth_jetexplosion(self.ad_attack_expflame*0.5);
			qc::ad_mammoth_jetexplosion(E(G->self)->ad_attack_expflame * 0.5f);
			// else if (self.ad_walkframe == 11) {
			break;
		case 11:
			// ad_mammothshield_finished();
			qc::ad_mammothshield_finished();
			// ad_mammoth_genericgibs(3);
			qc::ad_mammoth_genericgibs(3.0f);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 72, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 72.0f, 0.0f, G->cVR_OffHand);
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
			break;
		}
		// if (self.ad_walkframe >= 10)
		if (E(G->self)->ad_walkframe >= 10.0f)
		{
			// self.frame = ($swapB1 + self.ad_walkframe) - $blank2;
			QSETF(G->self, fld::frame, 598583, (257.0f + E(G->self)->ad_walkframe) - 256.0f);
			// else self.frame = $swapA1 + self.ad_walkframe;
		}
		else
		{
			QSETF(G->self, fld::frame, 598588, 241.0f + E(G->self)->ad_walkframe);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598592);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.state = ad_MM_RUN;
			QSETF(G->self, fld::state, 598597, G->IID_WETSUIT_);
			// self.style = ad_MM_PHASE3;
			QSETF(G->self, fld::style, 598599, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self.ad_walkframe = 0;
			QSETF(G->self, fld::ad_walkframe, 598601, 0.0f);
			// ad_mammoth_shieldoff(); // Phase 3 resistance setup
			qc::ad_mammoth_shieldoff();
		}
		// else if (self.state == ad_MM_ATTACKDUMP) {
	}
	else if (E(G->self)->state == G->VR_GRAB_AMMO_POUCH_)
	{
		// if (self.style != ad_MM_PHASE3) {
		if (E(G->self)->style != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (self.ad_walkframe == 5  || self.ad_walkframe == 7 ||
			t0 = E(G->self)->ad_walkframe == 5.0f;
			if (!QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe == 7.0f);
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				// self.ad_walkframe == 9 || self.ad_walkframe == 11) {
				t1 = QI(E(G->self)->ad_walkframe == 9.0f);
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe == 11.0f);
			}
			if (t0 || QF(t1))
			{
				// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
				qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
			}
			// ad_ai_face();
		}
		qc::ad_ai_face();
		// if (self.ad_walkframe == 0) {
		if (E(G->self)->ad_walkframe == 0.0f)
		{
			// sound (self, ad_CHAN_BODY, "mammoth/flame_attack.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69867, "mammoth/flame_attack.wav"), 1.0f, G->TRUE_);
			// else if (self.ad_walkframe >= 3 && self.ad_walkframe <= 16) {
		}
		else
		{
			t0 = E(G->self)->ad_walkframe >= 3.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe <= 16.0f);
			}
			if (t0 && QF(t1))
			{
				// if (self.ad_walkframe < 16)
				if (E(G->self)->ad_walkframe < 16.0f)
				{
					// sound (self, ad_CHAN_WEAPON, "mammoth/flame_fire.wav", 1, ad_ATTN_NORM);
					qc::sound(G->self, G->TRUE_, QSTR(69868, "mammoth/flame_fire.wav"), 1.0f, G->TRUE_);
					// else
					// sound (self, ad_CHAN_WEAPON, "mammoth/flame_explode.wav", 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound(G->self, G->TRUE_, QSTR(69869, "mammoth/flame_explode.wav"), 1.0f, G->TRUE_);
					// ad_mammoth_jetdump();
				}
				qc::ad_mammoth_jetdump();
			}
			// if (self.style == ad_MM_PHASE1) self.frame = $dumpA1 + self.ad_walkframe;
		}
		if (E(G->self)->style == G->TRUE_)
		{
			QSETF(G->self, fld::frame, 598669, 91.0f + E(G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE2) self.frame = $dumpB1 + self.ad_walkframe;
		}
		else if (E(G->self)->style == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::frame, 598677, 161.0f + E(G->self)->ad_walkframe);
			// else self.frame = ($dumpC1 + self.ad_walkframe) - $blank2;
		}
		else
		{
			QSETF(G->self, fld::frame, 598683, (327.0f + E(G->self)->ad_walkframe) - 256.0f);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598687);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			QSETF(G->self, fld::state, 598692, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKLASER1) {
	}
	else if (E(G->self)->state == G->VR_MELEE_JUMP_)
	{
		// if (self.ad_walkframe == 4  || self.ad_walkframe == 7 ||
		t0 = E(G->self)->ad_walkframe == 4.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 7.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			// self.ad_walkframe == 12 || self.ad_walkframe == 15)
			t1 = QI(E(G->self)->ad_walkframe == 12.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 15.0f);
		}
		if (t0 || QF(t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(4, 15);
		qc::ad_mammoth_tiltbody(4.0f, 15.0f);
		// if (ad_skill >= ad_SKILL_HARD) {
		if (G->ad_skill >= G->VR_ATT_DAGGER_)
		{
			// self.ad_attack_rage = ad_TRUE;
			QSETF(G->self, fld::ad_attack_rage, 598721, G->TRUE_);
			// self.ad_attack_sidestep = 4;
			QSETF(G->self, fld::ad_attack_sidestep, 598723, 4.0f);
			// else self.ad_attack_rage = ad_FALSE;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_rage, 598726, 0.0f);
			// if (self.ad_walkframe == 4) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 38 40', 1);
		}
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 4:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(30.0f, 38.0f, 40.0f), 1.0f);
			// else if (self.ad_walkframe == 7) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 38 52', 1);
			break;
		case 7:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(30.0f, 38.0f, 52.0f), 1.0f);
			// else if (self.ad_walkframe == 12) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 -38 40', -1);
			break;
		case 12:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(30.0f, -38.0f, 40.0f), -1.0f);
			// else if (self.ad_walkframe == 15) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 -38 52', -1);
			break;
		case 15:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(30.0f, -38.0f, 52.0f), -1.0f);
			break;
		}
		// self.frame = $laserA1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 598761, 51.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598765);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.angles_x = 0;
			QSETF(G->self, fld::angles, 598770, 0.0f);
			// self.state = ad_MM_RUN;
			QSETF(G->self, fld::state, 598772, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKLASER2) {
	}
	else if (E(G->self)->state == G->MGP_POISE_)
	{
		// if (self.ad_walkframe > 6 && self.ad_walkframe < 13)
		t0 = E(G->self)->ad_walkframe > 6.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe < 13.0f);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(6, 15);
		qc::ad_mammoth_tiltbody(6.0f, 15.0f);
		// if (ad_skill >= ad_SKILL_HARD) {
		if (G->ad_skill >= G->VR_ATT_DAGGER_)
		{
			// self.ad_attack_rage = ad_TRUE;
			QSETF(G->self, fld::ad_attack_rage, 598793, G->TRUE_);
			// self.ad_attack_sidestep = 7;
			QSETF(G->self, fld::ad_attack_sidestep, 598795, 7.0f);
			// else self.ad_attack_rage = ad_FALSE;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_rage, 598798, 0.0f);
			// if (self.ad_walkframe == 7) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 52', 1);
		}
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 7:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, 38.0f, 52.0f), 1.0f);
			// else if (self.ad_walkframe == 8) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 52', -1);
			break;
		case 8:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, -38.0f, 52.0f), -1.0f);
			// else if (self.ad_walkframe == 9) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 40', 1);
			break;
		case 9:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, 38.0f, 40.0f), 1.0f);
			// else if (self.ad_walkframe == 10) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 40', -1);
			break;
		case 10:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, -38.0f, 40.0f), -1.0f);
			// else if (self.ad_walkframe == 11) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 52', 1);
			break;
		case 11:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, 38.0f, 52.0f), 1.0f);
			// else if (self.ad_walkframe == 12) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 52', -1);
			break;
		case 12:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, -38.0f, 52.0f), -1.0f);
			// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 40', 1);
			break;
		case 13:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, 38.0f, 40.0f), 1.0f);
			// else if (self.ad_walkframe == 14) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 40', -1);
			break;
		case 14:
			qc::ad_mammoth_fireprojectile(G->TRUE_, glm::vec3(33.0f, -38.0f, 40.0f), -1.0f);
			break;
		}
		// self.frame = $laserB1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 598865, 71.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598869);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.angles_x = 0;
			QSETF(G->self, fld::angles, 598874, 0.0f);
			// self.state = ad_MM_RUN;
			QSETF(G->self, fld::state, 598876, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKROCK1) {
	}
	else if (E(G->self)->state == G->IID_ROCKETS_)
	{
		// if (self.ad_walkframe == 3  || self.ad_walkframe == 5 ||
		t0 = E(G->self)->ad_walkframe == 3.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 5.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			// self.ad_walkframe == 13 || self.ad_walkframe == 15)
			t1 = QI(E(G->self)->ad_walkframe == 13.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 15.0f);
		}
		if (t0 || QF(t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(3, 15);
		qc::ad_mammoth_tiltbody(3.0f, 15.0f);
		// if (self.ad_walkframe == 2) sound (self, ad_CHAN_WEAPON, "mammoth/rocket_load.wav", 1, ad_ATTN_NORM);
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 2:
			qc::sound(G->self, G->TRUE_, QSTR(69895, "mammoth/rocket_load.wav"), 1.0f, G->TRUE_);
			// else if (self.ad_walkframe == 3) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '28 40 36', 1);
			break;
		case 3:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(28.0f, 40.0f, 36.0f), 1.0f);
			// else if (self.ad_walkframe == 5) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '28 42 54', 1);
			break;
		case 5:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(28.0f, 42.0f, 54.0f), 1.0f);
			// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '28 -40 36', -1);
			break;
		case 13:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(28.0f, -40.0f, 36.0f), -1.0f);
			// else if (self.ad_walkframe == 15) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '26 -40 54', -1);
			break;
		case 15:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(26.0f, -40.0f, 54.0f), -1.0f);
			break;
		}
		// self.frame = $rocketA1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 598946, 181.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 598950);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			QSETF(G->self, fld::state, 598955, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKROCK2) {
	}
	else if (E(G->self)->state == G->IID_CELLS_)
	{
		// if (((self.ad_walkframe >= 4  && self.ad_walkframe <= 8) ||
		t0 = E(G->self)->ad_walkframe >= 4.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe <= 8.0f);
		}
		t0 = t0 && QF(t1);
		if (!QI(t0))
		{
			// self.ad_walkframe >= 11) && self.ad_walkframe <= 15)
			t1 = QI(E(G->self)->ad_walkframe >= 11.0f);
		}
		t0 = t0 || QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe <= 15.0f);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(8, 15);
		qc::ad_mammoth_tiltbody(8.0f, 15.0f);
		// if (self.ad_walkframe == 3) sound (self, ad_CHAN_WEAPON, "mammoth/rocket_load.wav", 1, ad_ATTN_NORM);
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 3:
			qc::sound(G->self, G->TRUE_, QSTR(69895, "mammoth/rocket_load.wav"), 1.0f, G->TRUE_);
			// else if (self.ad_walkframe == 11) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '14 48 56', 1);
			break;
		case 11:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(14.0f, 48.0f, 56.0f), 1.0f);
			// else if (self.ad_walkframe == 12) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '14 -48 56', -1);
			break;
		case 12:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(14.0f, -48.0f, 56.0f), -1.0f);
			// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '20 48 38', 1);
			break;
		case 13:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(20.0f, 48.0f, 38.0f), 1.0f);
			// else if (self.ad_walkframe == 14) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '20 -48 38', -1);
			break;
		case 14:
			qc::ad_mammoth_fireprojectile(G->VR_ATT_DAGGER_, glm::vec3(20.0f, -48.0f, 38.0f), -1.0f);
			break;
		}
		// self.frame = $rocketB1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 599025, 201.0f + E(G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 599029);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			QSETF(G->self, fld::state, 599034, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKCORE1 || self.state == ad_MM_ATTACKCORE2) {
	}
	else
	{
		t0 = E(G->self)->state == G->IID_LAVA_NAILGUN_;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->state == G->IID_LAVA_SUPER_NAILGUN_);
		}
		if (t0 || QF(t1))
		{
			// if (self.ad_walkframe == 0)
			if (E(G->self)->ad_walkframe == 0.0f)
			{
				// sound (self, ad_CHAN_BODY, "mammoth/core_attack.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69920, "mammoth/core_attack.wav"), 1.0f, G->TRUE_);
			}
			// ad_mammoth_tiltbody(5, 25);
			qc::ad_mammoth_tiltbody(5.0f, 25.0f);
			// self.finalangle = '30 0 56';
			QSETV3(G->self, fld::finalangle, 599056, glm::vec3(30.0f, 0.0f, 56.0f));
			// if (self.state == ad_MM_ATTACKCORE1) {
			if (E(G->self)->state == G->IID_LAVA_NAILGUN_)
			{
				// self.ad_attack_frame = 8;
				QSETF(G->self, fld::ad_attack_frame, 599061, 8.0f);
				// self.ad_attack_count = 12;
				QSETF(G->self, fld::ad_attack_count, 599063, 12.0f);
				// self.ad_attack_lifetime = self.ad_attack_frame + self.ad_attack_count;
				t0 = E(G->self)->ad_attack_frame + E(G->self)->ad_attack_count;
				QSETF(G->self, fld::ad_attack_lifetime, 599068, t0);
				// self.ad_frame_box = ($coreA1 + self.ad_walkframe) - $blank2;
				QSETF(G->self, fld::ad_frame_box, 599073, (297.0f + E(G->self)->ad_walkframe) - 256.0f);
				// else {
				// self.ad_attack_frame = 6;
			}
			else
			{
				QSETF(G->self, fld::ad_attack_frame, 599076, 6.0f);
				// self.ad_attack_count = 16;
				QSETF(G->self, fld::ad_attack_count, 599078, 16.0f);
				// self.ad_attack_lifetime = self.ad_attack_frame + self.ad_attack_count;
				t0 = E(G->self)->ad_attack_frame + E(G->self)->ad_attack_count;
				QSETF(G->self, fld::ad_attack_lifetime, 599083, t0);
				// self.ad_frame_box = ($coreB1 + self.ad_walkframe) - $blank2;
				QSETF(G->self, fld::ad_frame_box, 599088, (377.0f + E(G->self)->ad_walkframe) - 256.0f);
				// if (self.ad_walkframe >= self.ad_attack_frame && self.ad_walkframe <= self.ad_attack_lifetime) {
			}
			t1 = QI(E(G->self)->ad_attack_frame);
			t0 = E(G->self)->ad_walkframe >= QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(G->self)->ad_walkframe <= E(G->self)->ad_attack_lifetime);
			}
			if (t0 && QF(t1))
			{
				// self.finalangle_y = (self.ad_walkframe - self.ad_attack_frame) - (self.ad_attack_count * 0.5);
				t0 = E(G->self)->ad_walkframe - E(G->self)->ad_attack_frame;
				t0 = t0 - (E(G->self)->ad_attack_count * 0.5f);
				QSETF(G->self, fld::finalangle_y, 599105, t0);
				// if (self.state == ad_MM_ATTACKCORE2) self.finalangle_y = -self.finalangle_y;
				if (E(G->self)->state == G->IID_LAVA_SUPER_NAILGUN_)
				{
					QSETF(G->self, fld::finalangle_y, 599112, 0.0f - E(G->self)->finalangle.y);
				}
				// ad_mammoth_fireprojectile( ad_MM_PROJCORE, self.finalangle, 0 );
				qc::ad_mammoth_fireprojectile(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, E(G->self)->finalangle, 0.0f);
			}
			// self.frame = self.ad_frame_box;
			QSETF(G->self, fld::frame, 599119, E(G->self)->ad_frame_box);
			// self.ad_walkframe = self.ad_walkframe + 1;
			t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 599123);
			QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
			// if (self.ad_walkframe >= ad_MM_COREBLOCK) {
			if (E(G->self)->ad_walkframe >= G->IID_LAVA_NAILGUN_)
			{
				// self.state = ad_MM_RUN;
				QSETF(G->self, fld::state, 599128, G->IID_WETSUIT_);
				// self.ad_walkframe = 0;
				QSETF(G->self, fld::ad_walkframe, 599130, 0.0f);
			}
			// else if (self.state == ad_MM_ATTACKGREN1) {
		}
		else if (E(G->self)->state == G->ad_RND_OFFSET)
		{
			// ad_ai_face();
			qc::ad_ai_face();
			// if (self.ad_walkframe == 2) sound (self, ad_CHAN_WEAPON, "mammoth/grenade_load.wav", 1, ad_ATTN_NORM);
			switch (qcpp_case(E(G->self)->ad_walkframe))
			{
			case 2:
				qc::sound(G->self, G->TRUE_, QSTR(69926, "mammoth/grenade_load.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_walkframe == 6) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '30 12 88', 1);
				break;
			case 6:
				qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(30.0f, 12.0f, 88.0f), 1.0f);
				// else if (self.ad_walkframe == 9) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '30 -12 88', -1);
				break;
			case 9:
				qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(30.0f, -12.0f, 88.0f), -1.0f);
				// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '32 15 84', 1);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(32.0f, 15.0f, 84.0f), 1.0f);
				// else if (self.ad_walkframe == 15) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '30 -19 85', -1);
				break;
			case 15:
				qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(30.0f, -19.0f, 85.0f), -1.0f);
				break;
			}
			// self.frame = ($grenadeA1 + self.ad_walkframe) - $blank2;
			QSETF(G->self, fld::frame, 599181, (357.0f + E(G->self)->ad_walkframe) - 256.0f);
			// self.ad_walkframe = self.ad_walkframe + 1;
			t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 599185);
			QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
			// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
			if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
			{
				QSETF(G->self, fld::state, 599190, G->IID_WETSUIT_);
			}
			// else if (self.state == ad_MM_ATTACKGREN2) {
		}
		else if (E(G->self)->state == G->IID_LAVA_NAILS_)
		{
			// if (self.ad_walkframe <= 6) ad_ai_face();
			if (E(G->self)->ad_walkframe <= 6.0f)
			{
				qc::ad_ai_face();
			}
			// if (self.ad_walkframe == 2) sound (self, ad_CHAN_WEAPON, "mammoth/grenade_load.wav", 1, ad_ATTN_NORM);
			if (E(G->self)->ad_walkframe == 2.0f)
			{
				qc::sound(G->self, G->TRUE_, QSTR(69926, "mammoth/grenade_load.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_walkframe == 6) {
			}
			else if (E(G->self)->ad_walkframe == 6.0f)
			{
				// self.ad_attack_angle = self.angles_y;
				QSETF(G->self, fld::ad_attack_angle, 599214, E(G->self)->angles.y);
				// self.ideal_yaw = self.ad_attack_angle - 30;
				QSETF(G->self, fld::ideal_yaw, 599218, E(G->self)->ad_attack_angle - 30.0f);
				// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 10 88', 1);
				qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, 10.0f, 88.0f), 1.0f);
				// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -10 84', -1); }
				qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, -10.0f, 84.0f), -1.0f);
				// else if (self.ad_walkframe >= 7 && self.ad_walkframe <= 8) ChangeYaw();
			}
			else
			{
				t0 = E(G->self)->ad_walkframe >= 7.0f;
				if (QI(t0))
				{
					t1 = QI(E(G->self)->ad_walkframe <= 8.0f);
				}
				if (t0 && QF(t1))
				{
					QBUILTIN(qb::ChangeYaw);
					// else if (self.ad_walkframe == 9) {
				}
				else if (E(G->self)->ad_walkframe == 9.0f)
				{
					// self.ideal_yaw = self.ad_attack_angle;
					QSETF(G->self, fld::ideal_yaw, 599242, E(G->self)->ad_attack_angle);
					// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 16 88', 1);
					qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, 16.0f, 88.0f), 1.0f);
					// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -10 88', -1); }
					qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, -10.0f, 88.0f), -1.0f);
					// else if (self.ad_walkframe >= 10 && self.ad_walkframe <= 11) ChangeYaw();
				}
				else
				{
					t0 = E(G->self)->ad_walkframe >= 10.0f;
					if (QI(t0))
					{
						t1 = QI(E(G->self)->ad_walkframe <= 11.0f);
					}
					if (t0 && QF(t1))
					{
						QBUILTIN(qb::ChangeYaw);
						// else if (self.ad_walkframe == 12) {
					}
					else if (E(G->self)->ad_walkframe == 12.0f)
					{
						// self.ideal_yaw = self.ad_attack_angle + 30;
						QSETF(G->self, fld::ideal_yaw, 599267, E(G->self)->ad_attack_angle + 30.0f);
						// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 16 84', 1);
						qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, 16.0f, 84.0f), 1.0f);
						// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -16 88', -1); }
						qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, -16.0f, 88.0f), -1.0f);
						// else if (self.ad_walkframe >= 13 && self.ad_walkframe <= 14) ChangeYaw();
					}
					else
					{
						t0 = E(G->self)->ad_walkframe >= 13.0f;
						if (QI(t0))
						{
							t1 = QI(E(G->self)->ad_walkframe <= 14.0f);
						}
						if (t0 && QF(t1))
						{
							QBUILTIN(qb::ChangeYaw);
							// else if (self.ad_walkframe == 15) {
						}
						else if (E(G->self)->ad_walkframe == 15.0f)
						{
							// self.ideal_yaw = self.ad_attack_angle;
							QSETF(G->self, fld::ideal_yaw, 599291, E(G->self)->ad_attack_angle);
							// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 10 84', 1);
							qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, 10.0f, 84.0f), 1.0f);
							// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -16 84', -1); }
							qc::ad_mammoth_fireprojectile(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, glm::vec3(28.0f, -16.0f, 84.0f), -1.0f);
						}
						// self.frame = ($grenadeB1 + self.ad_walkframe) - $blank2;
					}
				}
			}
			QSETF(G->self, fld::frame, 599304, (407.0f + E(G->self)->ad_walkframe) - 256.0f);
			// self.ad_walkframe = self.ad_walkframe + 1;
			t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 599308);
			QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
			// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
			if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
			{
				QSETF(G->self, fld::state, 599313, G->IID_WETSUIT_);
			}
			// if (self.state == ad_MM_PAIN) {
		}
	}
	if (E(G->self)->state == G->MG3_DEMON_DEATH1_)
	{
		// if (self.ad_walkframe == 1  || self.ad_walkframe == 4 ||
		t0 = E(G->self)->ad_walkframe == 1.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 4.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			// self.ad_walkframe == 5 || self.ad_walkframe == 9) {
			t1 = QI(E(G->self)->ad_walkframe == 5.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe == 9.0f);
		}
		if (t0 || QF(t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight(G->cVR_OffHand, G->cVR_OffHand);
		}
		// if (random() < 0.5) self.angles_x = random()*8;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			t0 = qbi::random() * 8.0f;
			QSETF(G->self, fld::angles, 599341, t0);
		}
		// self.ad_attack_frame = 0.3 + (self.ad_attack_count * 0.1);
		t1 = QCPP_ADDRESS(G->self, fld::ad_attack_frame, 599346);
		QCPP_STOREP(t1, QI(0.300000012f + (E(G->self)->ad_attack_count * 0.100000001f)));
		// if (random() < self.ad_attack_frame) ad_mammoth_lightning('0 0 32');
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_frame)
		{
			qc::ad_mammoth_lightning(glm::vec3(0.0f, 0.0f, 32.0f));
			// else if ( random() < 0.4) ad_mammoth_plasmabolt('0 0 32');
		}
		else
		{
			t0 = qbi::random() < 0.400000006f;
			if (QI(t0))
			{
				qc::ad_mammoth_plasmabolt(glm::vec3(0.0f, 0.0f, 32.0f));
			}
			// if (self.ad_walkframe == 2 && random() < 0.4)
		}
		t0 = E(G->self)->ad_walkframe == 2.0f;
		if (QI(t0))
		{
			t1 = QI(qbi::random() < 0.400000006f);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 32, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 32.0f, 0.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 3 && random() < self.ad_attack_frame)
		t0 = E(G->self)->ad_walkframe == 3.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qbi::random();
			t1 = QI(F(OFS_RETURN) < E(G->self)->ad_attack_frame);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 5 && random() < 0.4)
		t0 = E(G->self)->ad_walkframe == 5.0f;
		if (QI(t0))
		{
			t1 = QI(qbi::random() < 0.400000006f);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 56, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 56.0f, 0.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 6 && random() < self.ad_attack_frame)
		t0 = E(G->self)->ad_walkframe == 6.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qbi::random();
			t1 = QI(F(OFS_RETURN) < E(G->self)->ad_attack_frame);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 32, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 32.0f, 1.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 8 && random() < 0.4)
		t0 = E(G->self)->ad_walkframe == 8.0f;
		if (QI(t0))
		{
			t1 = QI(qbi::random() < 0.400000006f);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 16, 0, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 16.0f, 0.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 9 && random() < self.ad_attack_frame)
		t0 = E(G->self)->ad_walkframe == 9.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qbi::random();
			t1 = QI(F(OFS_RETURN) < E(G->self)->ad_attack_frame);
		}
		if (t0 && QF(t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
		}
		// if (self.style == ad_MM_PHASE3)
		if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// self.frame = ($painC1 + self.ad_walkframe) - $blank2;
			QSETF(G->self, fld::frame, 599441, (347.0f + E(G->self)->ad_walkframe) - 256.0f);
			// else self.frame = $painA1 + self.ad_walkframe;
		}
		else
		{
			QSETF(G->self, fld::frame, 599446, 131.0f + E(G->self)->ad_walkframe);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_walkframe, 599450);
		QCPP_STOREP(t1, QI(E(G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_PAINBLOCK) {
		if (E(G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			// self.ad_walkframe = self.angles_x = 0;
			QSETF(G->self, fld::angles, 599455, 0.0f);
			QSETF(G->self, fld::ad_walkframe, 599457, 0.0f);
			// self.ad_attack_count = self.ad_attack_count - 1;
			t1 = QCPP_ADDRESS(G->self, fld::ad_attack_count, 599461);
			QCPP_STOREP(t1, QI(E(G->self)->ad_attack_count - 1.0f));
			// if (self.ad_attack_count <= 0) {
			if (E(G->self)->ad_attack_count <= 0.0f)
			{
				// if (self.style == ad_MM_PHASE1) self.state = ad_MM_PHASE1_2;
				if (E(G->self)->style == G->TRUE_)
				{
					QSETF(G->self, fld::state, 599469, G->IID_ANTIGRAV_);
					// else if (self.style == ad_MM_PHASE2) self.state = ad_MM_PHASE2_3;
				}
				else if (E(G->self)->style == G->VR_ATT_DAGGER_)
				{
					QSETF(G->self, fld::state, 599475, G->IID_EARTHQUAKE_);
					// else self.state = ad_MM_DEATH;
				}
				else
				{
					QSETF(G->self, fld::state, 599478, G->MG3_BASE_HEALTH_);
					// if (self.state == ad_MM_DEATH) {
				}
			}
		}
	}
	if (E(G->self)->state == G->MG3_BASE_HEALTH_)
	{
		// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 48, 1, ad_FALSE);
		qc::ad_mammoth_explosions(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
		// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 32, 1, ad_FALSE);
		qc::ad_mammoth_explosions(G->AID_LAVA_NAILS_, 32.0f, 1.0f, G->cVR_OffHand);
		// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 0, 0, ad_FALSE);
		qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 0.0f, G->cVR_OffHand);
		// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 80, 1, ad_FALSE);
		qc::ad_mammoth_explosions(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 80.0f, 1.0f, G->cVR_OffHand);
		// ad_entity_stop (self);
		qc::ad_entity_stop(G->self);
		// self.ad_gibdir = ad_MON_GIBEXPLOSION;
		QSETF(G->self, fld::ad_gibdir, 599505, G->CONTENT_SLIME_);
		// self.health = -100; self.max_health = 0;
		QSETF(G->self, fld::health, 599507, -100.0f);
		QSETF(G->self, fld::max_health, 599509, 0.0f);
		// setmodel(self, self.ad_headmdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_headmdl));
		// self.frame = 0;
		QSETF(G->self, fld::frame, 599514, 0.0f);
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 599516, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 599518, 0.0f);
		// self.ad_bbmaxs = '32 32 24';
		QSETV3(G->self, fld::ad_bbmaxs, 599520, glm::vec3(32.0f, 32.0f, 24.0f));
		// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// ad_mammoth_genericgibs(12);
		qc::ad_mammoth_genericgibs(12.0f);
		// ad_mammoth_uniquegibs();
		qc::ad_mammoth_uniquegibs();
		// ad_mammoth_jetexplosion(self.ad_attack_expflame);
		qc::ad_mammoth_jetexplosion(E(G->self)->ad_attack_expflame);
		// ad_mammoth_firewreck(6);
		qc::ad_mammoth_firewreck(6.0f);
		// self.pos1 = self.origin + '0 0 80';
		QSETV3(G->self, fld::pos1, 599535, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 80.0f));
		// ad_SpawnProjectileSmoke(self.pos1, 64, 450, 100);
		qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 64.0f, 450.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 96, 500, 100);
		qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 96.0f, 500.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 64, 450, 100);
		qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 64.0f, 450.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 96, 400, 100);
		qc::ad_SpawnProjectileSmoke(E(G->self)->pos1, 96.0f, 400.0f, 100.0f);
		// self.pos1 = self.origin + '0 0 64';
		QSETV3(G->self, fld::pos1, 599559, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 64.0f));
		// if (ad_ext_dppart) te_explosion2(self.pos1, 192, 8);
		if (G->ad_ext_dppart != 0.0f)
		{
			QBUILTIN(qb::te_explosion2, E(G->self)->pos1, 192.0f, 8.0f);
			// else {
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		}
		else
		{
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
			qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
			// WriteCoord (ad_MSG_BROADCAST, self.pos1_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos1.x);
			// WriteCoord (ad_MSG_BROADCAST, self.pos1_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos1.y);
			// WriteCoord (ad_MSG_BROADCAST, self.pos1_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos1.z);
			// WriteByte (ad_MSG_BROADCAST, 192);
			qc::WriteByte(G->cVR_OffHand, 192.0f);
			// WriteByte (ad_MSG_BROADCAST, 8);
			qc::WriteByte(G->cVR_OffHand, 8.0f);
			// if (self.state != ad_MM_ATTACKCORE1 && self.state != ad_MM_ATTACKCORE2) {
		}
	}
	t0 = E(G->self)->state != G->IID_LAVA_NAILGUN_;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->state != G->IID_LAVA_SUPER_NAILGUN_);
	}
	if (t0 && QF(t1))
	{
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			QSETF(G->self, fld::ad_walkframe, 599599, 0.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1741
void ad_mammoth_framecheck ()
{
	QCPP_ENTERF(18512, 3);
	glm::vec3 v0;
	// setmodel(self, self.ad_mdl2);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_mdl2));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, self.origin+'0 0 64');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 64.0f));
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 599614, G->ad_SUB_Null);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 599616, G->ad_SUB_Null);
	// self.nextthink = ad_LARGE_TIMER;
	QSETF(G->self, fld::nextthink, 599618, G->ad_LARGE_TIMER);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.ad_finaldest = self.origin + ad_attack_vector('28 -16 84');
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(glm::vec3(28.0f, -16.0f, 84.0f));
	QSETV3(G->self, fld::ad_finaldest, 599626, v0);
	// if (!self.ad_tno1) self.ad_tno1 = ad_mammoth_devmarker();
	if (!E(G->self)->ad_tno1)
	{
		I(OFS_RETURN) = qc::ad_mammoth_devmarker();
		QSETI(G->self, fld::ad_tno1, 599631, I(OFS_RETURN));
	}
	// setorigin(self.ad_tno1, self.ad_finaldest);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_tno1), E(G->self)->ad_finaldest);
	// self.frame = 168;
	QSETF(G->self, fld::frame, 599636, 168.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1760
void ad_mammoth_stand ()
{
	QCPP_ENTERF(18513, 7);
	// self.ad_walkframe = 0;  // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599639, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599641, 0.0f);
	// self.state = ad_MM_STAND; // Change animation state
	QSETF(G->self, fld::state, 599643, G->AID_LAVA_NAILS_);
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1766
void ad_mammoth_walk ()
{
	QCPP_ENTERF(18514, 7);
	// self.ad_walkframe = 0;  // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599647, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599649, 0.0f);
	// self.state = ad_MM_WALK; // Change animation state
	QSETF(G->self, fld::state, 599651, G->MOVETYPE_BOUNCE_);
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1772
void ad_mammoth_run ()
{
	QCPP_ENTERF(18515, 7);
	// self.ad_walkframe = 0;  // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599655, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599657, 0.0f);
	// self.state = ad_MM_RUN; // Change animation state
	QSETF(G->self, fld::state, 599659, G->IID_WETSUIT_);
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1779
void ad_mammoth_dump ()
{
	QCPP_ENTERF(18516, 10);
	// self.ad_walkframe = 0;    // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599663, 0.0f);
	// self.angles_x = 0;    // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599665, 0.0f);
	// self.ad_pain_finished = time + 2; // No pain interruption
	QSETF(G->self, fld::ad_pain_finished, 599668, G->time + 2.0f);
	// self.state = ad_MM_ATTACKDUMP;  // Change animation state
	QSETF(G->self, fld::state, 599670, G->VR_GRAB_AMMO_POUCH_);
	// ad_mammoth_frame();    // Back to main loop
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1788
void ad_mammoth_range ()
{
	QCPP_ENTERF(18517, 12);
	// self.ad_walkframe = 0;    // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599674, 0.0f);
	// self.angles_x = 0;    // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599676, 0.0f);
	// self.ad_attack_offset = '0 0 0'; // Reset random arm side offset
	QSETV3(G->self, fld::ad_attack_offset_x, 599678, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_pain_finished = time + 2; // no pain interruptions
	QSETF(G->self, fld::ad_pain_finished, 599681, G->time + 2.0f);
	// if (self.style == ad_MM_PHASE1) {
	if (E(G->self)->style == G->TRUE_)
	{
		// if (self.ad_attack_sidedeny) self.ad_attack_chance = -1;
		if (E(G->self)->ad_attack_sidedeny != 0.0f)
		{
			QSETF(G->self, fld::ad_attack_chance, 599689, -1.0f);
			// else self.ad_attack_chance = 0.9 - (ad_skill * 0.3);
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 599694, 0.899999976f - (G->ad_skill * 0.300000012f));
			// if (random() > self.ad_attack_chance)
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
		{
			// self.state = ad_MM_ATTACKLASER2;
			QSETF(G->self, fld::state, 599700, G->MGP_POISE_);
			// else self.state = ad_MM_ATTACKLASER1;
		}
		else
		{
			QSETF(G->self, fld::state, 599703, G->VR_MELEE_JUMP_);
			// self.ad_attack_sidedeny = ad_FALSE;
		}
		QSETF(G->self, fld::ad_attack_sidedeny, 599705, 0.0f);
		// else if (self.style == ad_MM_PHASE2) {
	}
	else if (E(G->self)->style == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_sidedeny) self.ad_attack_chance = -1;
		if (E(G->self)->ad_attack_sidedeny != 0.0f)
		{
			QSETF(G->self, fld::ad_attack_chance, 599714, -1.0f);
			// else self.ad_attack_chance = 0.8 - (ad_skill * 0.2);
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 599719, 0.800000012f - (G->ad_skill * 0.200000003f));
			// if (random() > self.ad_attack_chance)
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
		{
			// self.state = ad_MM_ATTACKROCK2;
			QSETF(G->self, fld::state, 599725, G->IID_CELLS_);
			// else self.state = ad_MM_ATTACKROCK1;
		}
		else
		{
			QSETF(G->self, fld::state, 599728, G->IID_ROCKETS_);
			// self.ad_attack_sidedeny = ad_FALSE;
		}
		QSETF(G->self, fld::ad_attack_sidedeny, 599730, 0.0f);
		// else if (self.style == ad_MM_PHASE3) {
	}
	else if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_attack_sidedeny) self.state = ad_MM_ATTACKGREN2;
		if (E(G->self)->ad_attack_sidedeny != 0.0f)
		{
			QSETF(G->self, fld::state, 599739, G->IID_LAVA_NAILS_);
			// else {
			// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_FALSE);
		}
		else
		{
			F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
			F(OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL(599745, 2, qct::ad_range_distance);
			QSETF(G->self, fld::ad_enemydist, 599746, F(OFS_RETURN));
			// if (self.ad_enemydist < ad_MONAI_COREMAMMOTH) self.ad_attack_chance = 0;
			if (E(G->self)->ad_enemydist < G->VR_BUZZ_FLING_)
			{
				QSETF(G->self, fld::ad_attack_chance, 599751, 0.0f);
				// else if (self.ad_enemydist > ad_MONAI_GRENMAMMOTH) self.ad_attack_chance = 1;
			}
			else if (E(G->self)->ad_enemydist > G->VR_SHOVE_FRICTION_)
			{
				QSETF(G->self, fld::ad_attack_chance, 599757, 1.0f);
				// else self.ad_attack_chance = 0.5;
			}
			else
			{
				QSETF(G->self, fld::ad_attack_chance, 599760, 0.5f);
				// if (random() > self.ad_attack_chance) {
			}
			F(OFS_RETURN) = qbi::random();
			if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
			{
				// self.ad_attack_chance = 0.9 - (ad_skill * 0.3);
				QSETF(G->self, fld::ad_attack_chance, 599768, 0.899999976f - (G->ad_skill * 0.300000012f));
				// if (random() > self.ad_attack_chance)
				F(OFS_RETURN) = qbi::random();
				if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
				{
					// self.state = ad_MM_ATTACKCORE2;
					QSETF(G->self, fld::state, 599774, G->IID_LAVA_SUPER_NAILGUN_);
					// else self.state = ad_MM_ATTACKCORE1;
				}
				else
				{
					QSETF(G->self, fld::state, 599777, G->IID_LAVA_NAILGUN_);
					// else {
					// self.ad_attack_chance = 0.8 - (ad_skill * 0.2);
				}
			}
			else
			{
				QSETF(G->self, fld::ad_attack_chance, 599782, 0.800000012f - (G->ad_skill * 0.200000003f));
				// if (random() > self.ad_attack_chance)
				F(OFS_RETURN) = qbi::random();
				if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
				{
					// self.state = ad_MM_ATTACKGREN2;
					QSETF(G->self, fld::state, 599788, G->IID_LAVA_NAILS_);
					// else self.state = ad_MM_ATTACKGREN1;
				}
				else
				{
					QSETF(G->self, fld::state, 599791, G->ad_RND_OFFSET);
					// self.ad_attack_sidedeny = ad_FALSE;
				}
			}
		}
		QSETF(G->self, fld::ad_attack_sidedeny, 599793, 0.0f);
	}
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1853
void ad_mammoth_phaseswitch ()
{
	QCPP_ENTERF(18518, 3);
	// if (self.ad_bosswave == 2 || self.ad_bosswave == 4) return;
	if (E(G->self)->ad_bosswave == 2.0f || E(G->self)->ad_bosswave == 4.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bosswave == 6) return;
	if (E(G->self)->ad_bosswave == 6.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_walkframe = 0;  // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599809, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599811, 0.0f);
	// if (self.ad_bosswave == 3 || self.ad_bosswave == 5) {
	if (E(G->self)->ad_bosswave == 3.0f || E(G->self)->ad_bosswave == 5.0f)
	{
		// ad_mammoth_shieldon();  // Default resistance
		qc::ad_mammoth_shieldon();
		// ad_mammothshield_enable(); // Blue shield on
		qc::ad_mammothshield_enable();
		// self.state = ad_MM_PAIN; self.ad_attack_count = self.style + 1;
		QSETF(G->self, fld::state, 599822, G->MG3_DEMON_DEATH1_);
		QSETF(G->self, fld::ad_attack_count, 599826, E(G->self)->style + 1.0f);
		// else self.state = ad_MM_RUN;
	}
	else
	{
		QSETF(G->self, fld::state, 599829, G->IID_WETSUIT_);
		// ad_mammoth_frame();  // Back to main loop
	}
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1874
void ad_mammoth_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18519, 1);
	// if (ad_mammoth_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F(OFS_RETURN) = qc::ad_mammoth_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_summon);
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0)
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1889
void ad_mammoth_die ()
{
	QCPP_ENTERF(18520, 13);
	// self.deadflag = ad_DEAD_DEAD; // Mammoth kicks the bucket
	QSETF(G->self, fld::deadflag, 599852, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	QSETF(G->self, fld::effects, 599854, 0.0f);
	// self.style = ad_MM_PHASE4;  // Used to stop motor drone sound
	QSETF(G->self, fld::style, 599856, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_count = 6;  // Repeat pain 6 times
	QSETF(G->self, fld::ad_attack_count, 599858, 6.0f);
	// self.ad_walkframe = 0;  // Reset animation block
	QSETF(G->self, fld::ad_walkframe, 599860, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF(G->self, fld::angles, 599862, 0.0f);
	// ad_mammoth_shieldon();  // Default resistance
	qc::ad_mammoth_shieldon();
	// if(self.ad_noise6 != "") ad_trigger_strs(self.ad_noise6, self);
	if (QI(QCPP_SNE(E(G->self)->ad_noise6, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_noise6)), G->self);
	}
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
	// self.state = ad_MM_PAIN;
	QSETF(G->self, fld::state, 599877, G->MG3_DEMON_DEATH1_);
	// ad_mammoth_frame();
	qc::ad_mammoth_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1912
void ad_mammoth_wakeframe ()
{
	QCPP_ENTERF(18521, 8);
	float t0;
	int t1;
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 599882);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_mammoth_wakeframe;
	QSETI(G->self, fld::think, 599884, G->ad_mammoth_wakeframe);
	// if (self.ad_walkframe > 31) ad_mammoth_jeteffects(self.ad_walkframe - 31, 0.25);
	if (E(G->self)->ad_walkframe > 31.0f)
	{
		qc::ad_mammoth_jeteffects(E(G->self)->ad_walkframe - 31.0f, 0.25f);
		// else if (self.ad_walkframe > 5) ad_mammoth_jeteffects(0, 1);
	}
	else if (E(G->self)->ad_walkframe > 5.0f)
	{
		qc::ad_mammoth_jeteffects(0.0f, 1.0f);
	}
	// if (self.ad_walkframe == 4)
	switch (qcpp_case(E(G->self)->ad_walkframe))
	{
	case 4:
		// sound (self, ad_CHAN_VOICE, "mammoth/wake_start.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69966, "mammoth/wake_start.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 30)
		break;
	case 30:
		// sound (self, ad_CHAN_BODY, "mammoth/arms_start.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69865, "mammoth/arms_start.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 40)
		break;
	case 40:
		// sound (self, ad_CHAN_BODY, "mammoth/arms_finish.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69866, "mammoth/arms_finish.wav"), 1.0f, G->TRUE_);
		break;
	}
	// if (self.ad_walkframe == 1 || self.ad_walkframe == 4 || self.ad_walkframe == 7)
	t0 = E(G->self)->ad_walkframe == 1.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 4.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 7.0f);
	}
	if (t0 || QF(t1))
	{
		// ad_mammoth_frontlight(ad_TRUE, ad_FALSE);
		qc::ad_mammoth_frontlight(G->TRUE_, G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 8 || self.ad_walkframe == 22 || self.ad_walkframe == 36)
	t0 = E(G->self)->ad_walkframe == 8.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 22.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_walkframe == 36.0f);
	}
	if (t0 || QF(t1))
	{
		// sound (self, ad_CHAN_AUTO, "mammoth/idledrone2.wav", self.volume, ad_ATTN_NORM);
		qc::sound(G->self, G->cVR_OffHand, QSTR(69862, "mammoth/idledrone2.wav"), E(G->self)->volume, G->TRUE_);
	}
	// self.frame = $wake1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 599962, 1.0f + E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 599966, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 4) {
	if (E(G->self)->ad_walkframe > 4.0f)
	{
		// self.velocity_z = (ad_MM_WAKEBLOCK - self.ad_walkframe) * 0.5;
		QSETF(G->self, fld::velocity_z, 599974, (G->MG3_BASE_HEALTH_ - E(G->self)->ad_walkframe) * 0.5f);
	}
	// if (self.ad_walkframe >= ad_MM_WAKEBLOCK) {
	if (E(G->self)->ad_walkframe >= G->MG3_BASE_HEALTH_)
	{
		// ad_mammothshield_disable(); // Blue shield off
		qc::ad_mammothshield_disable();
		// ad_mammoth_shieldoff();  // Default resistance
		qc::ad_mammoth_shieldoff();
		// self.style = ad_MM_PHASE1;
		QSETF(G->self, fld::style, 599981, G->TRUE_);
		// self.ad_th_summon = ad_mammoth_phaseswitch;
		QSETI(G->self, fld::ad_th_summon, 599983, G->ad_mammoth_phaseswitch);
		// self.ad_th_stand = ad_mammoth_stand;
		QSETI(G->self, fld::ad_th_stand, 599985, G->ad_mammoth_stand);
		// self.ad_th_walk = ad_mammoth_walk;
		QSETI(G->self, fld::ad_th_walk, 599987, G->ad_mammoth_walk);
		// self.ad_th_run = ad_mammoth_run;
		QSETI(G->self, fld::ad_th_run, 599989, G->ad_mammoth_run);
		// self.ad_th_melee = ad_mammoth_dump;
		QSETI(G->self, fld::ad_th_melee, 599991, G->ad_mammoth_dump);
		// self.ad_th_missile = ad_mammoth_range;
		QSETI(G->self, fld::ad_th_missile, 599993, G->ad_mammoth_range);
		// self.ad_th_pain = ad_mammoth_pain;
		QSETI(G->self, fld::ad_th_pain, 599995, G->ad_mammoth_pain);
		// self.ad_th_die = ad_mammoth_die;
		QSETI(G->self, fld::ad_th_die, 599997, G->ad_mammoth_die);
		// self.think = self.ad_th_stand;
		QSETI(G->self, fld::think, 600000, E(G->self)->ad_th_stand);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1971
void ad_mammoth_wakeup ()
{
	QCPP_ENTERF(18522, 19);
	int t0;
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 600003, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 600005, G->AID_LAVA_NAILS_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 600007, G->FL_MONSTER_);
	// self.flags = self.flags | ad_FL_FLY;
	QSETF(G->self, fld::flags, 600011, (float)((int)E(G->self)->flags | (int)G->TRUE_));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 600017, QF(t0));
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 600019, 0.0f);
	// ad_mammoth_wakeframe();
	qc::ad_mammoth_wakeframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1982
void ad_mammoth_locked1 ()
{
	QCPP_ENTERF(18523, 2);
	// void() ad_mammoth_locked1 = [ $wake1, ad_mammoth_locked1 ] {};
	QCPP_STATE(1.0f, G->ad_mammoth_locked1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:1986
void ad_mammoth_start ()
{
	QCPP_ENTERF(18524, 13);
	int t0;
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 600025, G->FL_MONSTER_);
	// self.state = ad_MM_LOCKED;   // Starting position
	QSETF(G->self, fld::state, 600027, 0.0f);
	// self.style = ad_MM_PHASE0;   // Current boss phase
	QSETF(G->self, fld::style, 600029, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 600031, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 600033, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.yaw_speed = 20;   // Average yaw rotation
	QSETF(G->self, fld::yaw_speed, 600045, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity, 600047, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 600049, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	QSETF(G->self, fld::ad_liquidcheck, 600051, 0.0f);
	QSETF(G->self, fld::ad_liquidbase, 600053, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	QSETF(G->self, fld::ad_dmgtimeframe, 600055, 0.0f);
	QSETF(G->self, fld::ad_dmgcombined, 600057, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	QSETF(G->self, fld::ad_pain_longanim, 600059, 0.0f);
	// self.ad_gibhealth = -1000;   // Special death sequence
	QSETF(G->self, fld::ad_gibhealth, 600061, -1000.0f);
	// self.ad_pain_finished = self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 600063, 0.0f);
	QSETF(G->self, fld::ad_pain_finished, 600065, 0.0f);
	// ad_mammoth_shieldon();    // Locked resistance
	qc::ad_mammoth_shieldon();
	// self.ad_bosswave = 1;
	QSETF(G->self, fld::ad_bosswave, 600068, 1.0f);
	// self.ad_bosswavetotal = 6;
	QSETF(G->self, fld::ad_bosswavetotal, 600070, 6.0f);
	// self.ad_bosswaveqty = 500;
	QSETF(G->self, fld::ad_bosswaveqty, 600072, 500.0f);
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI(E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty);
	QSETF(G->self, fld::max_health, 600077, QF(t0));
	// ad_mammoth_WaveSetupHP();
	qc::ad_mammoth_WaveSetupHP();
	// self.origin_z = self.origin_z + 1;
	QSETF(G->self, fld::origin_z, 600082, E(G->self)->origin.z + 1.0f);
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
	// if (self.ad_tethertarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_tethertarget, QSTR(53425, ""))))
	{
		// self.ad_movelast = find( world, targetname, self.ad_tethertarget);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_tethertarget));
		QSETI(G->self, fld::ad_movelast, 600114, I(OFS_RETURN));
		// if (!self.ad_movelast) self.ad_tethertarget = "";
		if (!E(G->self)->ad_movelast)
		{
			QSETI(G->self, fld::ad_tethertarget, 600118, QSTR(53425, ""));
		}
		// if (self.ad_tethertarget == "") {
	}
	if (QCPP_SEQ(E(G->self)->ad_tethertarget, QSTR(53425, "")))
	{
		// self.ad_movelast = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_movelast, 600124, I(OFS_RETURN));
		// self.ad_movelast.owner = self;
		QSETI(E(G->self)->ad_movelast, fld::owner, 600127, G->self);
		// self.ad_movelast.targetname = "mammoth_pole1";
		QSETI(E(G->self)->ad_movelast, fld::targetname, 600130, QSTR(69967, "mammoth_pole1"));
		// self.ad_tethertarget = self.ad_movelast.targetname;
		QSETI(G->self, fld::ad_tethertarget, 600134, E(E(G->self)->ad_movelast)->targetname);
		// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
		QSETF(E(G->self)->ad_movelast, fld::ad_classtype, 600137, G->ad_CT_TETHERENT);
		// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_movelast, fld::movetype, 600140, 0.0f);
		// self.ad_movelast.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_movelast, fld::solid, 600143, 0.0f);
		// self.ad_movelast.origin = self.origin;
		QSETV3(E(G->self)->ad_movelast, fld::origin, 600147, E(G->self)->origin);
		// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_movelast), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// ad_spawn_marker(self.ad_movelast.origin, ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(E(G->self)->ad_movelast)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_mammothshield_setup();
	qc::ad_mammothshield_setup();
	// ad_mammothshield_enable();
	qc::ad_mammothshield_enable();
	// if (!self.ad_tetherrange) self.ad_tetherrange = ad_MONAI_MAXMAMMOTH;
	if (!QI(E(G->self)->ad_tetherrange))
	{
		QSETF(G->self, fld::ad_tetherrange, 600161, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_tetherrange <= 64) self.ad_tetherrange = 64;
	if (E(G->self)->ad_tetherrange <= 64.0f)
	{
		QSETF(G->self, fld::ad_tetherrange, 600166, 64.0f);
	}
	// self.think = ad_mammoth_locked1;
	QSETI(G->self, fld::think, 600168, G->ad_mammoth_locked1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 600171, G->time + 0.100000001f);
	// self.use = ad_mammoth_wakeup;
	QSETI(G->self, fld::use, 600173, G->ad_mammoth_wakeup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossmammoth.qc:2073
void ad_monster_mammoth ()
{
	QCPP_ENTERF(18525, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_mammoth.mdl";   // Mammoth Phase 1+2
	QSETI(G->self, fld::mdl, 600180, QSTR(69968, "progs/mon_mammoth.mdl"));
	// self.ad_mdl2 = "progs/mon_mammothb.mdl";  // Mammoth Phase 3
	QSETI(G->self, fld::ad_mdl2, 600182, QSTR(69969, "progs/mon_mammothb.mdl"));
	// self.ad_weaponglow = "progs/mon_mammoth_glow.mdl"; // Blue shield
	QSETI(G->self, fld::ad_weaponglow, 600184, QSTR(69970, "progs/mon_mammoth_glow.mdl"));
	// self.ad_headmdl = "progs/mon_mammothd.mdl";  // Final dead chunk
	QSETI(G->self, fld::ad_headmdl, 600186, QSTR(69971, "progs/mon_mammothd.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_mdl2);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_mdl2));
	// precache_model (self.ad_weaponglow);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model ("progs/gib_mammoth1.mdl"); // Front light panel
	QBUILTIN(qb::precache_model, QSTR(69820, "progs/gib_mammoth1.mdl"));
	// precache_model ("progs/gib_mammoth2.mdl"); // Corner chunk 1
	QBUILTIN(qb::precache_model, QSTR(69821, "progs/gib_mammoth2.mdl"));
	// precache_model ("progs/gib_mammoth3.mdl"); // Arm piece
	QBUILTIN(qb::precache_model, QSTR(69822, "progs/gib_mammoth3.mdl"));
	// precache_model ("progs/gib_mammoth4.mdl"); // Front light panel
	QBUILTIN(qb::precache_model, QSTR(69823, "progs/gib_mammoth4.mdl"));
	// precache_model ("progs/gib_mammoth5.mdl"); // Arm piece
	QBUILTIN(qb::precache_model, QSTR(69824, "progs/gib_mammoth5.mdl"));
	// precache_model ("progs/gib_mammoth6.mdl"); // Back panel
	QBUILTIN(qb::precache_model, QSTR(69825, "progs/gib_mammoth6.mdl"));
	// precache_model ("progs/gib_mammoth7.mdl"); // Feet jet
	QBUILTIN(qb::precache_model, QSTR(69826, "progs/gib_mammoth7.mdl"));
	// precache_model ("progs/gib_mammoth8.mdl"); // Grenade panel
	QBUILTIN(qb::precache_model, QSTR(69827, "progs/gib_mammoth8.mdl"));
	// precache_model ("progs/gib_mammoth9.mdl"); // Corner chunk 2
	QBUILTIN(qb::precache_model, QSTR(69828, "progs/gib_mammoth9.mdl"));
	// precache_model ("progs/gib_mammoth10.mdl"); // Back Fan
	QBUILTIN(qb::precache_model, QSTR(69829, "progs/gib_mammoth10.mdl"));
	// precache_model ("progs/gib_metal1.mdl"); // Generic metal chunk
	QBUILTIN(qb::precache_model, QSTR(69037, "progs/gib_metal1.mdl"));
	// self.ad_gibtype = ad_GIBTYPE_METAL;    // All metal
	QSETF(G->self, fld::ad_gibtype, 600218, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_gibdir = ad_MON_GIBFOUNTAIN;    // Velocity override
	QSETF(G->self, fld::ad_gibdir, 600220, G->CONTENT_WATER_);
	// self.ad_idle_sound = "mammoth/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 600222, QSTR(69972, "mammoth/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("mammoth/idledrone2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69862, "mammoth/idledrone2.wav"));
	// precache_sound ("mammoth/wake_start.wav");
	QBUILTIN(qb::precache_sound, QSTR(69966, "mammoth/wake_start.wav"));
	// precache_sound ("mammoth/arms_start.wav");
	QBUILTIN(qb::precache_sound, QSTR(69865, "mammoth/arms_start.wav"));
	// precache_sound ("mammoth/arms_finish.wav");
	QBUILTIN(qb::precache_sound, QSTR(69866, "mammoth/arms_finish.wav"));
	// precache_sound ("mammoth/front_light1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69832, "mammoth/front_light1.wav"));
	// precache_sound ("mammoth/front_light2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69831, "mammoth/front_light2.wav"));
	// precache_sound ("mammoth/front_light3.wav");
	QBUILTIN(qb::precache_sound, QSTR(69830, "mammoth/front_light3.wav"));
	// precache_model (ad_MODEL_PROJ_LASER);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// precache_sound (ad_SOUND_LASER_RIC);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_RIC);
	// precache_model (ad_MODEL_PROJ_ROCKET);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKET);
	// precache_sound ("mammoth/rocket_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(69895, "mammoth/rocket_load.wav"));
	// precache_sound ("mammoth/rocket_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69861, "mammoth/rocket_fire.wav"));
	// precache_sound ("mammoth/rocket_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67658, "mammoth/rocket_hit.wav"));
	// ad_PreCache_Flame();
	qc::ad_PreCache_Flame();
	// precache_sound ("mammoth/flame_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(69867, "mammoth/flame_attack.wav"));
	// precache_sound ("mammoth/flame_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69868, "mammoth/flame_fire.wav"));
	// precache_sound ("mammoth/flame_explode.wav");
	QBUILTIN(qb::precache_sound, QSTR(69869, "mammoth/flame_explode.wav"));
	// precache_sound ("mammoth/core_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(69920, "mammoth/core_attack.wav"));
	// precache_sound ("mammoth/grenade_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(69926, "mammoth/grenade_load.wav"));
	// precache_sound ("mammoth/grenade_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(69973, "mammoth/grenade_fire.wav"));
	// self.ad_pain_sound = "mammoth/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 600269, QSTR(69974, "mammoth/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "mammoth/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 600273, QSTR(69975, "mammoth/death1.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound ("mammoth/explode_minor.wav");
	QBUILTIN(qb::precache_sound, QSTR(69848, "mammoth/explode_minor.wav"));
	// precache_sound ("mammoth/explode_major.wav");
	QBUILTIN(qb::precache_sound, QSTR(69847, "mammoth/explode_major.wav"));
	// precache_sound ("mammoth/elec_arch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69833, "mammoth/elec_arch1.wav"));
	// precache_sound ("mammoth/elec_arch2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69834, "mammoth/elec_arch2.wav"));
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// precache_sound ("mammoth/shield_on.wav");
	QBUILTIN(qb::precache_sound, QSTR(69818, "mammoth/shield_on.wav"));
	// precache_sound ("mammoth/shield_off.wav");
	QBUILTIN(qb::precache_sound, QSTR(69819, "mammoth/shield_off.wav"));
	// self.ad_sight_sound = "mammoth/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 600291, QSTR(69976, "mammoth/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 600295, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 600297, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	QSETV3(G->self, fld::ad_bbmins, 600299, glm::vec3(-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 96';
	QSETV3(G->self, fld::ad_bbmaxs, 600301, glm::vec3(32.0f, 32.0f, 96.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	QSETF(G->self, fld::ad_bboxtype, 600303, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 600305, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 600307, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 600309, 0.0f);
	// self.ad_deathstring = " was obliterated by the Mammoth\n";
	QSETI(G->self, fld::ad_deathstring, 600311, QSTR(69980, " was obliterated by the Mammoth\n"));
	// self.health = self.max_health = ad_MEGADEATH;
	QSETF(G->self, fld::max_health, 600313, G->ad_MEGADEATH);
	QSETF(G->self, fld::health, 600315, G->ad_MEGADEATH);
	// self.ad_pain_finished = time + ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_pain_finished, 600318, G->time + G->ad_LARGE_TIMER);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 600320, 0.0f);
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Special explosion death
	QSETF(G->self, fld::ad_gibhealth, 600322, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 600324, 0.0f);
	// self.ad_pain_flinch = 400;   // Really low chance of pain
	QSETF(G->self, fld::ad_pain_flinch, 600326, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 600328, 0.0f);
	// self.ad_infightextra = 16;   // Extremely high infighting damage
	QSETF(G->self, fld::ad_infightextra, 600330, 16.0f);
	// self.ad_steptype = ad_FS_FLYING;  // Ninja robot feet (jets)
	QSETF(G->self, fld::ad_steptype, 600332, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 600334, G->TRUE_);
	// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 600336, G->TRUE_);
	// self.ad_meleeoffset = '70 180 290';// Jet feet circular positions
	QSETV3(G->self, fld::ad_meleeoffset, 600338, glm::vec3(70.0f, 180.0f, 290.0f));
	// self.ad_attack_offset = '0 0 0'; // Side (left/right) fire offset
	QSETV3(G->self, fld::ad_attack_offset_x, 600340, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_attack_explosive = ad_TRUE; // Rockets = Phase 2, Grenades = Phase 3
	QSETF(G->self, fld::ad_attack_explosive, 600342, G->TRUE_);
	// if (!self.ad_attack_expflame) self.ad_attack_expflame = 24;
	if (!QI(E(G->self)->ad_attack_expflame))
	{
		QSETF(G->self, fld::ad_attack_expflame, 600346, 24.0f);
	}
	// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '0 0 14';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_proj_attqty) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_proj_attqty, 600352, glm::vec3(0.0f, 0.0f, 14.0f));
	}
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	QSETF(G->self, fld::ad_part_exitsound, 600354, G->TRUE_);
	QSETF(G->self, fld::ad_part_exitpuff, 600356, G->TRUE_);
	// if (!self.height) self.height = 64; // Custom attack height (min = 32)
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 600360, 64.0f);
	}
	// if (self.height < 32) self.height = 32;
	if (E(G->self)->height < 32.0f)
	{
		QSETF(G->self, fld::height, 600365, 32.0f);
	}
	// if (!self.volume) self.volume = 1; // Drone volume (+range checks)
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 600369, 1.0f);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 600374, 0.0f);
	}
	// if (self.volume > 1) self.volume = 1;
	if (E(G->self)->volume > 1.0f)
	{
		QSETF(G->self, fld::volume, 600379, 1.0f);
	}
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// self.ad_th_checkattack = ad_mammothCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 600383, G->ad_mammothCheckAttack);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_run, 600385, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 600387, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_stand, 600389, G->ad_SUB_Null);
	// self.ad_th_melee = self.ad_th_missile = self.ad_th_summon = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_summon, 600391, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_missile, 600393, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_melee, 600395, G->ad_SUB_Null);
	// self.ad_th_die = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_die, 600397, G->ad_SUB_Null);
	// self.ad_th_pain = ad_SUB_Null_pain;
	QSETI(G->self, fld::ad_th_pain, 600399, G->ad_SUB_Null_pain);
	// self.ad_classtype = ad_CT_MONMAMMOTH;
	QSETF(G->self, fld::ad_classtype, 600401, G->ad_CT_MONMAMMOTH);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 600403, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 600405, G->VR_ATT_DAGGER_);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MAMMOTH_BOSS]\b Missing trigger name!\n");
		QBUILTIN(qb::dprint, QSTR(69984, ".............. Missing trigger name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.think = ad_mammoth_start;
	QSETI(G->self, fld::think, 600417, G->ad_mammoth_start);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 600420, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_mammoth_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mammoth_FindTarget ();
}
void ad_mammoth_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_mammoth_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mammoth_WaveCheck ();
}
void ad_mammoth_shieldon ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_shieldon ();
	QCPP_DONEG();
}
void ad_mammoth_shieldoff ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_shieldoff ();
	QCPP_DONEG();
}
void ad_mammothshield_finished ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothshield_finished ();
	QCPP_DONEG();
}
void ad_mammothshield_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothshield_disable ();
	QCPP_DONEG();
}
void ad_mammothshield_enable ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothshield_enable ();
	QCPP_DONEG();
}
void ad_mammothshield_switchoff ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothshield_switchoff ();
	QCPP_DONEG();
}
void ad_mammothshield_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothshield_update ();
	QCPP_DONEG();
}
void ad_mammothshield_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothshield_setup ();
	QCPP_DONEG();
}
void ad_mammoth_devmarker ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_mammoth_devmarker ();
}
void ad_mammoth_genericgibs ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_genericgibs (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mammoth_uniquegibs ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_uniquegibs ();
	QCPP_DONEG();
}
void ad_mammoth_smoke_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_smoke_think ();
	QCPP_DONEG();
}
void ad_mammoth_spritesmoke ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_spritesmoke (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_jet ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_jet (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_mammoth_jeteffects ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_jeteffects (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_frontlight ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_frontlight (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_lightning (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mammoth_plasmabolt ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_plasmabolt (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mammoth_explosions ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_explosions (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_mammoth_tiltbody ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_tiltbody (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_CheckTether ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mammoth_CheckTether ();
}
void ad_mammothCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammothCheckAttack ();
	QCPP_DONEG();
}
void ad_mammoth_laser ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_laser (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_rocket (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_grenade (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mammoth_coreattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_coreattack (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mammoth_jetdump ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_jetdump ();
	QCPP_DONEG();
}
void ad_mammoth_jetexplosion ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_jetexplosion (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mammoth_firewreck ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_firewreck (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_mammoth_fireprojectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_fireprojectile (F(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_mammoth_frame ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_frame ();
	QCPP_DONEG();
}
void ad_mammoth_framecheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_framecheck ();
	QCPP_DONEG();
}
void ad_mammoth_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_stand ();
	QCPP_DONEG();
}
void ad_mammoth_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_walk ();
	QCPP_DONEG();
}
void ad_mammoth_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_run ();
	QCPP_DONEG();
}
void ad_mammoth_dump ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_dump ();
	QCPP_DONEG();
}
void ad_mammoth_range ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_range ();
	QCPP_DONEG();
}
void ad_mammoth_phaseswitch ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_phaseswitch ();
	QCPP_DONEG();
}
void ad_mammoth_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_mammoth_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_die ();
	QCPP_DONEG();
}
void ad_mammoth_wakeframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_wakeframe ();
	QCPP_DONEG();
}
void ad_mammoth_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_wakeup ();
	QCPP_DONEG();
}
void ad_mammoth_locked1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_locked1 ();
	QCPP_DONEG();
}
void ad_mammoth_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_mammoth_start ();
	QCPP_DONEG();
}
void ad_monster_mammoth ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_mammoth ();
	QCPP_DONEG();
}
} // namespace qct
