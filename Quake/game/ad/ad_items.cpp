// ad_items.cpp -- the game code of QuakeC's ad/ad_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_items.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_run.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_item_skincycle = 3253;
constexpr int ad_item_skinanim_no = 3254;
constexpr int skin = 31;
constexpr int oldorigin = 13;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_attack_finished = 3034;
constexpr int ad_respawn_time = 3296;
constexpr int spawnflags = 89;
constexpr int alpha = 662;
constexpr int speed = 470;
constexpr int ad_part_limit = 3749;
constexpr int ad_respawn_count = 3297;
constexpr int waitmin = 537;
constexpr int ad_respawn_part = 3304;
constexpr int movetype = 8;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int ad_frame_box = 3248;
constexpr int ad_estate_use = 3342;
constexpr int touch = 42;
constexpr int ad_estate = 3338;
constexpr int velocity = 16;
constexpr int ad_item_flrcheck = 3249;
constexpr int velocity_z = 18;
constexpr int ad_part_emitter = 3704;
constexpr int effects = 32;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_reset = 3344;
constexpr int ad_savedeffects = 3192;
constexpr int ad_respawn_trig = 3298;
constexpr int noise = 101;
constexpr int health = 48;
constexpr int mdl = 496;
constexpr int ad_respawn_style = 3300;
constexpr int healamount = 1085;
constexpr int ad_classtype = 3226;
constexpr int ad_respawn_effect = 3299;
constexpr int ad_respawn_ofs = 3301;
constexpr int ad_item_skinanim = 3252;
constexpr int ad_part_active = 3711;
constexpr int ad_rotting_qty = 3198;
constexpr int angles_y = 20;
constexpr int ad_touch2 = 3225;
constexpr int ad_classgroup = 3227;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int items = 58;
constexpr int netname = 74;
constexpr int weapon = 50;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int ad_moditems = 3188;
constexpr int ad_aused = 3066;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int ad_upgrade_axe = 3105;
constexpr int aflag = 517;
constexpr int ad_upgrade_ghook = 3106;
constexpr int ad_fall_dmg = 3129;
constexpr int ad_upgrade_ssg = 3107;
constexpr int ad_upgrade_lg = 3108;
constexpr int classname = 28;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_headmdl = 3242;
constexpr int ad_frame_override = 3247;
constexpr int ad_ckeyname1 = 3266;
constexpr int ad_ckeyskin1 = 3270;
constexpr int ad_ckeyname2 = 3267;
constexpr int ad_ckeyskin2 = 3271;
constexpr int ad_ckeyname3 = 3268;
constexpr int ad_ckeyskin3 = 3272;
constexpr int ad_ckeyname4 = 3269;
constexpr int ad_ckeyskin4 = 3273;
constexpr int enemy = 75;
constexpr int ad_ckeyhint = 3275;
constexpr int worldtype = 458;
constexpr int ad_ckeyhudskin = 3274;
constexpr int ad_message2 = 3217;
constexpr int ltime = 7;
constexpr int delay = 512;
constexpr int wait = 511;
constexpr int ad_customkey = 3190;
constexpr int ad_invisible_time = 3041;
constexpr int ad_invisible_finished = 3037;
constexpr int ad_invisible_sound = 3042;
constexpr int ad_invincible_time = 3039;
constexpr int ad_invincible_finished = 3036;
constexpr int ad_rad_time = 3044;
constexpr int ad_radsuit_finished = 3038;
constexpr int super_time = 485;
constexpr int super_damage_finished = 479;
constexpr int ad_sharpshoot_time = 3655;
constexpr int ad_sharpshoot_finished = 3654;
constexpr int ad_nailpiercer_time = 3658;
constexpr int ad_nailpiercer_finished = 3657;
constexpr int ad_airtank_time = 3634;
constexpr int ad_airtank_finished = 3633;
constexpr int ad_airtank_sound = 3635;
constexpr int ad_airtank_silent = 3636;
constexpr int ad_airtank_volume = 3639;
constexpr int ad_airtank_outwater = 3640;
constexpr int ad_lavashield_time = 3630;
constexpr int ad_lavashield_volume = 3632;
constexpr int ad_lavashield_finished = 3629;
constexpr int ad_blastbelt_time = 3642;
constexpr int ad_blastbelt_volume = 3644;
constexpr int ad_blastbelt_finished = 3641;
constexpr int ad_jumpboots_time = 3646;
constexpr int ad_jumpboots_finished = 3645;
constexpr int ad_jumpboots_airlvl = 3648;
constexpr int ad_jumpboots_airmax = 3649;
constexpr int ad_jumpboots_height = 3651;
constexpr int ad_jumpboots_forward = 3652;
constexpr int cnt = 519;
constexpr int ad_exactskin = 3383;
constexpr int noise2 = 103;
constexpr int noise1 = 102;
constexpr int noise3 = 104;
constexpr int distance = 539;
constexpr int volume = 540;
constexpr int noise4 = 514;
constexpr int count = 527;
constexpr int ad_super_sound = 3043;
constexpr int ad_sharpshooter_sound = 3656;
constexpr int ad_nailpiercer_sound = 3659;
constexpr int origin = 10;
constexpr int velocity_y = 17;
constexpr int ad_item_expired = 3251;
constexpr int ad_skin_override = 3246;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int droptofloor = 30;
constexpr int vtos = 24;
constexpr int pointcontents = 36;
constexpr int makevectors = 2;
constexpr int ftos = 23;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_items.qc:79
void ad_item_coopcheck ()
{
	QCPP_ENTERF(10494, 2);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (coop <= 0) return;
	if (G->coop <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.target != "" || self.ad_target2 != "") {
	t0 = QCPP_SNE(E(G->self)->target, QSTR(53425, ""));
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, "")));
	}
	if (t0 || QF(t1))
	{
		// dprint("\b[Coop]\b (");
		QBUILTIN(qb::dprint, QSTR(68092, "...... ("));
		// dprint(self.classname);
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint(") unreliable target(s) in coop!\n");
		QBUILTIN(qb::dprint, QSTR(68093, ") unreliable target(s) in coop!\n"));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:106
float ad_item_skintype (int ad_targ)
{
	QCPP_ENTERF(10495, 3);
	// if (world.worldtype == 0 && !ad_targ.ad_skin_override) return ad_SKIN_MEDIEVAL;
	if (E(G->world)->worldtype == 0.0f && !E(ad_targ)->ad_skin_override)
	{
		return QRET(G->TRUE_);
	}
	// else if (world.worldtype == 1 && !ad_targ.ad_skin_override) return ad_SKIN_MEDIEVAL;
	if (E(G->world)->worldtype == 1.0f && !E(ad_targ)->ad_skin_override)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_targ.ad_skin_override == 2) return ad_SKIN_MEDIEVAL;
	if (E(ad_targ)->ad_skin_override == 2.0f)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_SKIN_BASE;
	return QRET(0.0f);
}

// ad/ad_items.qc:118
void ad_item_thinkloop ()
{
	QCPP_ENTERF(10496, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_item_expired > 0 && self.ad_item_expired < time) remove(self);
	if (E(G->self)->ad_item_expired > 0.0f && E(G->self)->ad_item_expired < G->time)
	{
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.ad_item_skinanim > 0) {
	if (E(G->self)->ad_item_skinanim > 0.0f)
	{
		// self.ad_item_skincycle = self.ad_item_skincycle + 1;
		QSETF(G->self, fld::ad_item_skincycle, 497739, E(G->self)->ad_item_skincycle + 1.0f);
		// if (self.ad_item_skincycle > ad_MODEL_ANIM_SPEED) {
		if (E(G->self)->ad_item_skincycle > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// self.ad_item_skincycle = 0;
			QSETF(G->self, fld::ad_item_skincycle, 497744, 0.0f);
			// self.ad_item_skinanim_no = self.ad_item_skinanim_no + 1;
			QSETF(G->self, fld::ad_item_skinanim_no, 497748, E(G->self)->ad_item_skinanim_no + 1.0f);
			// if (self.ad_item_skinanim_no > ad_MODEL_ANIM_RANGE) {
			if (E(G->self)->ad_item_skinanim_no > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.ad_item_skinanim_no = 0;
				QSETF(G->self, fld::ad_item_skinanim_no, 497753, 0.0f);
			}
			// self.skin = self.ad_item_skinanim_no;
		}
		QSETF(G->self, fld::skin, 497756, E(G->self)->ad_item_skinanim_no);
	}
	// if (self.ad_item_flrcheck > 0) {
	if (E(G->self)->ad_item_flrcheck > 0.0f)
	{
		// ad_ent_floorcheck(self, self.ad_item_flrcheck);
		qc::ad_ent_floorcheck(G->self, E(G->self)->ad_item_flrcheck);
		// self.oldorigin = self.origin;
		QSETV3(G->self, fld::oldorigin, 497765, E(G->self)->origin);
	}
	// self.think = ad_item_thinkloop;
	QSETI(G->self, fld::think, 497767, G->ad_item_thinkloop);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 497770, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:154
void ad_item_reset ()
{
	QCPP_ENTERF(10497, 4);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 497773, 0.0f);
	// if (!self.ad_estate_on) ad_item_estate_setup();
	if (!E(G->self)->ad_estate_on)
	{
		qc::ad_item_estate_setup();
	}
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:163
void ad_item_debugcustomdl ()
{
	QCPP_ENTERF(10498, 3);
	// if (self.mdl != "") {
	if (QI(QCPP_SNE(E(G->self)->mdl, QSTR(53425, ""))))
	{
		// dprint("\b[ITEMS]\b "); dprint(self.classname);
		QBUILTIN(qb::dprint, QSTR(68094, "....... "));
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint(" with Custom mdl ("); dprint(self.mdl);
		QBUILTIN(qb::dprint, QSTR(68095, " with Custom mdl ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->mdl));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_GREEN);
		qc::ad_spawn_marker(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f), G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:174
void ad_item_finished ()
{
	QCPP_ENTERF(10499, 2);
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// if (self.ad_classgroup == ad_CG_WEAPON) {
		if (E(G->self)->ad_classgroup == G->VR_THROW_MISSILE_SPEED_)
		{
			// if (ad_coop_weapons == ad_FALSE && self.ad_respawn_time > 0) {
			if (G->ad_coop_weapons == G->cVR_OffHand && E(G->self)->ad_respawn_time > 0.0f)
			{
				// if (self.ad_respawn_time > ad_RESPAWN_COOP) self.ad_respawn_time = ad_RESPAWN_COOP;
				if (E(G->self)->ad_respawn_time > G->AID_LAVA_NAILS_)
				{
					QSETF(G->self, fld::ad_respawn_time, 497813, G->AID_LAVA_NAILS_);
				}
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497817, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_HEALTH) {
		}
		else if (E(G->self)->ad_classgroup == G->VR_SHOVE_MINSPEED_)
		{
			// if (ad_coop_health == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_health == G->TRUE_ && E(G->self)->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497831, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_AMMOITEM) {
		}
		else if (E(G->self)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
		{
			// if (ad_coop_ammoboxes == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_ammoboxes == G->TRUE_ && E(G->self)->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497845, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_ARTIFACT) {
		}
		else if (E(G->self)->ad_classgroup == G->VR_BUZZ_FLING_)
		{
			// if (ad_coop_powerups == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_powerups == G->TRUE_ && E(G->self)->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497859, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// self.ad_attack_finished = ad_LARGE_TIMER;
		}
	}
	QSETF(G->self, fld::ad_attack_finished, 497861, G->ad_LARGE_TIMER);
	// if (!self.ad_estate_off) ad_item_estate_setup();
	if (!E(G->self)->ad_estate_off)
	{
		qc::ad_item_estate_setup();
	}
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:210
void ad_item_respawn ()
{
	QCPP_ENTERF(10500, 6);
	float t0;
	// sound (self, ad_CHAN_VOICE, ad_SOUND_RESPAWN, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_RESPAWN, 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_PARTICLES)) {
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.ad_respawn_part.ad_classtype == ad_CT_PARTICLEEMIT)
		if (E(E(G->self)->ad_respawn_part)->ad_classtype == G->ad_CT_PARTICLEEMIT)
		{
			// ad_misc_particle_off(self.ad_respawn_part);
			qc::ad_misc_particle_off(QI(QF(E(G->self)->ad_respawn_part)));
		}
		// if (self.ad_respawn_style & ad_PARTICLE_BURST_RING)
		if ((float)((int)E(G->self)->ad_respawn_style & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// ad_particle_ring(self.origin + self.ad_respawn_ofs, '0 0 4', '4 4 16', ad_RESPAWN_EXPRADIUS, ad_RESPAWN_PARTICLES, ad_RESPAWN_EXPTIME, self.ad_respawn_style );
			qc::ad_particle_ring(E(G->self)->origin + E(G->self)->ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(4.0f, 4.0f, 16.0f), G->IID_EMPATHY_SHIELDS_, G->FL_MONSTER_, G->TRUE_, E(G->self)->ad_respawn_style);
			// else if (self.ad_respawn_style & ad_PARTICLE_BURST_CENTER)
		}
		else if ((float)((int)E(G->self)->ad_respawn_style & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// ad_particle_explode(self.origin + self.ad_respawn_ofs, ad_RESPAWN_PARTICLES*2, ad_RESPAWN_EXPTIME, self.ad_respawn_style, self.ad_respawn_style);
			qc::ad_particle_explode(E(G->self)->origin + E(G->self)->ad_respawn_ofs, 64.0f, G->TRUE_, E(G->self)->ad_respawn_style, E(G->self)->ad_respawn_style);
		}
		// self.alpha = 1;
	}
	QSETF(G->self, fld::alpha, 497914, 1.0f);
	// self.ad_estate_reset();
	QCALLD(E(G->self)->ad_estate_reset);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:233
void ad_SUB_regen ()
{
	QCPP_ENTERF(10501, 6);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_RESPAWN, 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = G->ad_SOUND_RESPAWN;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(497924, 5, qct::sound);
	// ad_item_reset();
	QCPP_CALL(497925, 0, qct::ad_item_reset);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:243
void ad_alphafade_item_respawn ()
{
	QCPP_ENTERF(10502, 3);
	float t0;
	// if (self.waitmin > time) {
	if (E(G->self)->waitmin > G->time)
	{
		// self.speed = 1 - ((self.waitmin - time) / self.ad_respawn_time);
		t0 = 1.0f - ((E(G->self)->waitmin - G->time) / E(G->self)->ad_respawn_time);
		QSETF(G->self, fld::speed, 497935, t0);
		// self.alpha = 0.1 + ((self.speed*0.4)*random());
		t0 = E(G->self)->speed * 0.400000006f;
		t0 = t0 * qbi::random();
		QSETF(G->self, fld::alpha, 497942, 0.100000001f + t0);
		// if (self.ad_respawn_part.ad_part_style == ad_PARTICLE_STYLE_RESPAWN) {
		if (E(E(G->self)->ad_respawn_part)->ad_part_style == G->VR_SHOVE_MINSPEED_)
		{
			// self.ad_respawn_part.ad_part_limit = rint(ad_RESPAWN_PARTICLES * self.speed);
			t0 = QF(E(G->self)->ad_respawn_part);
			F(OFS_RETURN) = qbi::rint(G->FL_MONSTER_ * E(G->self)->speed);
			QSETF(QI(t0), fld::ad_part_limit, 497952, F(OFS_RETURN));
		}
		// self.think = ad_alphafade_item_respawn;
		QSETI(G->self, fld::think, 497954, G->ad_alphafade_item_respawn);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 497957, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_item_respawn();
	qc::ad_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:260
void ad_start_item_respawn ()
{
	QCPP_ENTERF(10503, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.waitmin > time) return;
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_respawn_trig == ad_TRUE && self.spawnflags & ad_ITEM_RESPAWN) {
	t0 = E(G->self)->ad_respawn_trig == G->TRUE_;
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (t0 && t1)
	{
		// if (self.ad_respawn_count > 0) {
		if (E(G->self)->ad_respawn_count > 0.0f)
		{
			// self.ad_respawn_count = self.ad_respawn_count - 1;
			QSETF(G->self, fld::ad_respawn_count, 497978, E(G->self)->ad_respawn_count - 1.0f);
			// if (self.ad_respawn_count == 0)
			if (E(G->self)->ad_respawn_count == 0.0f)
			{
				// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
				t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				QSETF(G->self, fld::spawnflags, 497987, t0);
			}
			// ad_item_respawn();
		}
		qc::ad_item_respawn();
		// };
		QCPP_LEAVE(); return;
	}
	// if (deathmatch == 1 || self.spawnflags & ad_ITEM_RESPAWN) {
	t0 = G->deathmatch == 1.0f;
	if (!QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (t0 || t1)
	{
		// setmodel(self,self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// self.waitmin = time + self.ad_respawn_time;
		QSETF(G->self, fld::waitmin, 498006, G->time + E(G->self)->ad_respawn_time);
		// self.alpha = 0.1;
		QSETF(G->self, fld::alpha, 498008, 0.100000001f);
		// if (self.ad_respawn_count > 0) {
		if (E(G->self)->ad_respawn_count > 0.0f)
		{
			// self.ad_respawn_count = self.ad_respawn_count - 1;
			QSETF(G->self, fld::ad_respawn_count, 498015, E(G->self)->ad_respawn_count - 1.0f);
			// if (self.ad_respawn_count == 0)
			if (E(G->self)->ad_respawn_count == 0.0f)
			{
				// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
				t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				QSETF(G->self, fld::spawnflags, 498024, t0);
			}
			// if (ad_query_configflag(ad_SVR_PARTICLES)) {
		}
		t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f;
		if (QI(t0))
		{
			// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
			if (E(G->self)->ad_part_emitter)
			{
				qc::ad_misc_particle_off(QI(QF(E(G->self)->ad_part_emitter)));
			}
			// if (self.ad_respawn_effect) {
			if (E(G->self)->ad_respawn_effect != 0.0f)
			{
				// if (self.ad_respawn_part.ad_classtype == ad_CT_PARTICLEEMIT)
				if (E(E(G->self)->ad_respawn_part)->ad_classtype == G->ad_CT_PARTICLEEMIT)
				{
					// ad_misc_particle_on(self.ad_respawn_part);
					qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_respawn_part)));
					// else self.ad_respawn_part = ad_spawn_pemitter(self, self, ad_PARTICLE_STYLE_RESPAWN, ad_PARTICLE_START_ON);
				}
				else
				{
					I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, G->VR_SHOVE_MINSPEED_, G->VR_ATT_DAGGER_);
					QSETI(G->self, fld::ad_respawn_part, 498049, I(OFS_RETURN));
					// ad_alphafade_item_respawn();
				}
			}
		}
		qc::ad_alphafade_item_respawn();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:309
void ad_check_item_respawn ()
{
	QCPP_ENTERF(10504, 2);
	// if (!self.ad_respawn_trig) ad_start_item_respawn();
	if (!QI(E(G->self)->ad_respawn_trig))
	{
		qc::ad_start_item_respawn();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:316
void ad_item_use ()
{
	QCPP_ENTERF(10505, 6);
	float t0, t1;
	// if (self.spawnflags & ad_ITEM_RESPAWN && self.ad_respawn_trig &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = E(G->self)->ad_respawn_trig;
	t0 = t0 && t1;
	if (QI(t0))
	{
		// self.ad_estate == ad_ESTATE_OFF) ad_start_item_respawn();
		t1 = E(G->self)->ad_estate == G->VR_ATT_DAGGER_;
	}
	if (t0 && t1)
	{
		qc::ad_start_item_respawn();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if(self.spawnflags & ad_ITEM_FLOATING){
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		QSETF(G->self, fld::movetype, 498082, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.origin_z = self.origin_z + 4;
		QSETF(G->self, fld::origin_z, 498086, E(G->self)->origin.z + 4.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 498092, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:341
void ad_item_touch ()
{
	QCPP_ENTERF(10506, 3);
	float t0;
	// if (self.ad_touchedvoid) {ad_entity_hide(self); return;}
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( other.flags & ad_FL_NOTARGET && ad_map_notargetblock == 0) return;
	t0 = (float)((int)E(G->other)->flags & (int)G->VR_HANDGUARD_MAIN_);
	if (t0 && (G->ad_map_notargetblock == 0.0f))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_touch2(); // defined by item function
	QCALLD(E(G->self)->ad_touch2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:355
void ad_item_restore ()
{
	QCPP_ENTERF(10507, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (VR_AD_BackpackRestore()) return;
	t0 = qc::VR_AD_BackpackRestore() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classgroup == ad_CG_AMMOITEM) {
	if (E(G->self)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
	{
		// if (self.spawnflags & ad_A_LID && self.ad_attachment) {
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		t1 = QF(E(G->self)->ad_attachment);
		if (t0 && t1)
		{
			// self.ad_attachment.solid = ad_SOLID_NOT;
			QSETF(E(G->self)->ad_attachment, fld::solid, 498142, 0.0f);
			// self.ad_attachment.movetype = self.movetype;
			QSETF(E(G->self)->ad_attachment, fld::movetype, 498146, E(G->self)->movetype);
			// setmodel(self.ad_attachment, self.ad_headmdl);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_headmdl));
			// setsize (self.ad_attachment, self.mins, self.maxs);
			QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), E(G->self)->mins, E(G->self)->maxs);
			// setorigin(self.ad_attachment, self.origin + '0 0 1');
			QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
			// self.ad_attachment.flags = self.ad_attachment.flags - (self.ad_attachment.flags & ad_FL_ONGROUND);
			t1 = E(E(G->self)->ad_attachment)->flags - (float)((int)E(E(G->self)->ad_attachment)->flags & (int)G->FL_ONGROUND_);
			QSETF(E(G->self)->ad_attachment, fld::flags, 498167, t1);
			// self.ad_attachment.angles = self.angles;
			QSETV3(E(G->self)->ad_attachment, fld::angles, 498171, E(G->self)->angles);
			// if (self.ad_frame_box <= 0) self.ad_attachment.frame = rint(1 + random()*6);
			if (E(G->self)->ad_frame_box <= 0.0f)
			{
				t0 = QF(E(G->self)->ad_attachment);
				t1 = qbi::random() * 6.0f;
				F(OFS_RETURN) = qbi::rint(1.0f + t1);
				QSETF(QI(t0), fld::frame, 498181, F(OFS_RETURN));
				// else if (self.ad_frame_box > 7) self.ad_frame_box = 1;
			}
			else if (E(G->self)->ad_frame_box > 7.0f)
			{
				QSETF(G->self, fld::ad_frame_box, 498187, 1.0f);
			}
			// if (self.ad_frame_box > 0) self.ad_attachment.frame = self.ad_frame_box;
			if (E(G->self)->ad_frame_box > 0.0f)
			{
				QSETF(E(G->self)->ad_attachment, fld::frame, 498194, E(G->self)->ad_frame_box);
			}
			// if (self.ad_classtype == ad_CT_AMMOSHELLS) self.ad_attachment.skin = self.skin;
			if (E(G->self)->ad_classtype == G->ad_CT_AMMOSHELLS)
			{
				t1 = E(G->self)->skin;
				QSETF(E(G->self)->ad_attachment, fld::skin, 498201, t1);
				// else self.ad_attachment.skin = 2 + self.skin;
			}
			else
			{
				t1 = 2.0f + E(G->self)->skin;
				QSETF(E(G->self)->ad_attachment, fld::skin, 498207, t1);
				// else if (self.ad_frame_override) {
			}
		}
		else if (E(G->self)->ad_frame_override != 0.0f)
		{
			// if (self.ad_frame_box == -1) self.frame = rint(1 + random()*6);
			if (E(G->self)->ad_frame_box == -1.0f)
			{
				t0 = qbi::random() * 6.0f;
				F(OFS_RETURN) = qbi::rint(1.0f + t0);
				QSETF(G->self, fld::frame, 498220, F(OFS_RETURN));
				// else if (self.ad_frame_box > 7) self.ad_frame_box = 1;
			}
			else if (E(G->self)->ad_frame_box > 7.0f)
			{
				QSETF(G->self, fld::ad_frame_box, 498226, 1.0f);
			}
			// if (self.ad_frame_box > 0) self.frame = self.ad_frame_box;
			if (E(G->self)->ad_frame_box > 0.0f)
			{
				t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 498232));
				QCPP_STOREP(QI(t1), QI(E(G->self)->ad_frame_box));
			}
			// if (self.ad_item_flrcheck > 0 || self.ad_item_skinanim > 0) {
		}
	}
	t0 = E(G->self)->ad_item_flrcheck > 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_item_skinanim > 0.0f;
	}
	if (t0 || t1)
	{
		// self.nextthink = time + random()*0.5;
		t0 = qbi::random() * 0.5f;
		QSETF(G->self, fld::nextthink, 498244, G->time + t0);
		// self.think = ad_item_thinkloop;
		QSETI(G->self, fld::think, 498246, G->ad_item_thinkloop);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:404
void ad_item_delay ()
{
	QCPP_ENTERF(10508, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.ad_touchedvoid) {ad_entity_hide(self); return;}
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate == ad_ESTATE_DISABLE) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate_use = ad_item_use;
	QSETI(G->self, fld::ad_estate_use, 498259, G->ad_item_use);
	// self.touch = ad_item_touch;
	QSETI(G->self, fld::touch, 498261, G->ad_item_touch);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 498263, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 498265, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 498267, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 498269, G->TRUE_);
	// setmodel(self,self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 498281, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.spawnflags & ad_ITEM_FLOATING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_item_flrcheck > 0) self.ad_item_flrcheck = 0;
		if (E(G->self)->ad_item_flrcheck > 0.0f)
		{
			QSETF(G->self, fld::ad_item_flrcheck, 498290, 0.0f);
		}
		// else {
		// self.movetype = ad_MOVETYPE_TOSS;
	}
	else
	{
		QSETF(G->self, fld::movetype, 498293, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 498295, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.origin_z = self.origin_z + 6;
		t1 = QCPP_ADDRESS(G->self, fld::origin_z, 498299);
		QCPP_STOREP(t1, QI(E(G->self)->origin.z + 6.0f));
		// if (!droptofloor()) {
		t0 = QBUILTINF(qb::droptofloor);
		if (!QI(t0))
		{
			// dprint ("\n\b[Item]\b "); dprint (self.classname);
			QBUILTIN(qb::dprint, QSTR(68096, "\n...... "));
			QBUILTIN(qb::dprint, QF(E(G->self)->classname));
			// dprint (" stuck at ("); dprint (vtos(self.origin)); dprint (")\n");
			QBUILTIN(qb::dprint, QSTR(68097, " stuck at ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
			QBUILTIN(qb::pointcontents, E(G->self)->origin);
			if (F(OFS_RETURN) == G->CONTENT_SOLID_)
			{
				// remove(self); return;
				QBUILTIN(qb::remove, G->self);
				QCPP_LEAVE(); return;
			}
			// if (self.ad_item_tossvel > 0) {
		}
	}
	if (E(G->self)->ad_item_tossvel > 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		QSETF(G->self, fld::movetype, 498329, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 498331, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 498337, t0);
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.velocity = v_forward * self.ad_item_tossvel;
		v0 = G->v_forward * E(G->self)->ad_item_tossvel;
		QSETV3(G->self, fld::velocity, 498343, v0);
		// self.velocity_z = self.velocity_z + self.ad_item_tossvel;
		t0 = E(G->self)->velocity.z + E(G->self)->ad_item_tossvel;
		t1 = QCPP_ADDRESS(G->self, fld::velocity_z, 498348);
		QCPP_STOREP(t1, QI(t0));
	}
	// if (self.ad_item_flrcheck > 0) {
	if (E(G->self)->ad_item_flrcheck > 0.0f)
	{
		// self.ad_item_flrcheck = fabs(self.mins_z) + 16;
		t0 = qbi::fabs(E(G->self)->mins.z) + 16.0f;
		t1 = QCPP_ADDRESS(G->self, fld::ad_item_flrcheck, 498356);
		QCPP_STOREP(t1, QI(t0));
	}
	// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		// if (!(self.spawnflags & ad_ITEM_NOEFFECTS) && self.ad_part_active > 0) {
		t0 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_part_active > 0.0f);
		}
		if (t0 && QF(t1))
		{
			// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
			I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, G->VR_ATT_DAGGER_);
			QSETI(G->self, fld::ad_part_emitter, 498375, I(OFS_RETURN));
		}
		// self.oldorigin = self.origin;
	}
	QSETV3(G->self, fld::oldorigin, 498378, E(G->self)->origin);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 498386, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.spawnflags & ad_ITEM_RESPAWN) ad_start_item_respawn();
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			qc::ad_start_item_respawn();
			// else ad_item_restore();
			goto s498397;
		}
		qc::ad_item_restore();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_item_restore();
	qc::ad_item_restore();
	// };
s498397:
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:494
void ad_item_on ()
{
	QCPP_ENTERF(10509, 7);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 498398, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 498400, 0.0f);
	// if (self.ad_savedeffects > 0) self.effects = self.ad_savedeffects;
	if (E(G->self)->ad_savedeffects > 0.0f)
	{
		QSETF(G->self, fld::effects, 498406, E(G->self)->ad_savedeffects);
	}
	// if (self.spawnflags & ad_ENT_STARTOFF || self.ad_attack_finished > time)
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	t1 = QI(QF(t0) != 0.0f);
	if (!t1)
	{
		t1 = QI(E(G->self)->ad_attack_finished > G->time);
	}
	if (QF(t0) || QF(t1))
	{
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 498416, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if(self.spawnflags & ad_ITEM_FLOATING) self.movetype = ad_MOVETYPE_NONE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::movetype, 498423, 0.0f);
		// else self.movetype = ad_MOVETYPE_TOSS;
	}
	else
	{
		QSETF(G->self, fld::movetype, 498426, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_TRIGGER;
	}
	QSETF(G->self, fld::solid, 498428, G->TRUE_);
	// setmodel(self,self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 498437, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 498443, G->ad_SUB_Null);
	// ad_item_restore();
	qc::ad_item_restore();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:522
void ad_item_off ()
{
	QCPP_ENTERF(10510, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 498447, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 498449, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 498451, 0.0f);
	// setmodel(self,"");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.effects = 0;
	QSETF(G->self, fld::effects, 498456, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if( !(self.spawnflags & ad_ITEM_FLOATING) ) setorigin(self, self.oldorigin);
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
	{
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	}
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment,"");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// setsize(self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:541
void ad_item_estate_setup ()
{
	QCPP_ENTERF(10511, 3);
	// if (self.use == ad_SUB_regen) self.use = ad_SUB_regen;
	if (E(G->self)->use == G->ad_SUB_regen)
	{
		QSETI(G->self, fld::use, 498481, G->ad_SUB_regen);
		// else if (self.targetname != "") self.use = ad_entity_state_use;
	}
	else if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 498487, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_item_on;
	QSETI(G->self, fld::ad_estate_on, 498489, G->ad_item_on);
	// self.ad_estate_off = ad_item_off;
	QSETI(G->self, fld::ad_estate_off, 498491, G->ad_item_off);
	// self.ad_estate_use = ad_item_delay;
	QSETI(G->self, fld::ad_estate_use, 498493, G->ad_item_delay);
	// self.ad_estate_reset = ad_item_reset;
	QSETI(G->self, fld::ad_estate_reset, 498495, G->ad_item_reset);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:554
void ad_item_start ()
{
	QCPP_ENTERF(10512, 12);
	int t0, t1;
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 498499, E(G->self)->origin);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 498501, 0.0f);
	// self.flags = self.flags | ad_FL_ITEM;
	t1 = QCPP_ADDRESS(G->self, fld::flags, 498505);
	QCPP_STOREP(t1, QI((float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)));
	// if (self.effects) {
	if (E(G->self)->effects != 0.0f)
	{
		// dprint("\b[ITEM]\b Effects flag active\n");
		QBUILTIN(qb::dprint, QSTR(68098, "...... Effects flag active\n"));
		// self.ad_savedeffects = self.effects;
		t1 = QCPP_ADDRESS(G->self, fld::ad_savedeffects, 498513);
		QCPP_STOREP(t1, QI(E(G->self)->effects));
	}
	// self.effects = 0;
	QSETF(G->self, fld::effects, 498515, 0.0f);
	// if (self.ad_respawn_time < 0) self.ad_respawn_trig = ad_TRUE;
	if (E(G->self)->ad_respawn_time < 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_trig, 498520, G->TRUE_);
	}
	// if (self.ad_respawn_time > 0 && self.ad_respawn_time < 1) self.ad_respawn_time = 1;
	t0 = QI(E(G->self)->ad_respawn_time > 0.0f);
	if (t0)
	{
		t1 = QI(E(G->self)->ad_respawn_time < 1.0f);
	}
	if (QF(t0) && QF(t1))
	{
		QSETF(G->self, fld::ad_respawn_time, 498529, 1.0f);
	}
	// if (self.ad_respawn_count < 0) self.ad_respawn_count = 1;
	if (E(G->self)->ad_respawn_count < 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_count, 498534, 1.0f);
	}
	// if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
	if (E(G->self)->sounds == 4.0f)
	{
		QSETI(G->self, fld::noise, 498539, G->ad_SOUND_EMPTY);
	}
	// if (self.ad_progspawnlist) ad_item_proglist_setup(self);
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		qc::ad_item_proglist_setup(G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_estate_setup();
	qc::ad_item_estate_setup();
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1 + random()*0.5;
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::random() * 0.5f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(G->self, fld::nextthink, 498567, QF(t0));
	// self.think = self.ad_estate_use;
	QSETI(G->self, fld::think, 498570, E(G->self)->ad_estate_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:606
float ad_health_pickupcondition (int ad_hpplayer, int ad_hpitem)
{
	QCPP_ENTERF(10513, 3);
	// if (ad_hpplayer.health <= 0) return ad_TRUE;
	if (E(ad_hpplayer)->health <= 0.0f)
	{
		return QRET(G->TRUE_);
	}
	// if (ad_hpitem.ad_classtype == ad_CT_HEALMEGA) {
	if (E(ad_hpitem)->ad_classtype == G->ad_CT_HEALMEGA)
	{
		// if (ad_hpplayer.health >= ad_hpplayer.ad_mega_health) return ad_TRUE;
		if (!(E(ad_hpplayer)->health >= E(ad_hpplayer)->ad_mega_health)) goto s498591;
		return QRET(G->TRUE_);
	}
	// else if (ad_hpplayer.health >= ad_hpplayer.max_health) return ad_TRUE;
	if (E(ad_hpplayer)->health >= E(ad_hpplayer)->max_health)
	{
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
s498591:
	return QRET(0.0f);
}

// ad/ad_items.qc:629
float ad_T_Heal (int ad_targ, float ad_t_healamount, float ad_ignore)
{
	QCPP_ENTERF(10514, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	// if (ad_targ.health <= 0) return ad_FALSE;
	if (E(ad_targ)->health <= 0.0f)
	{
		return QRET(0.0f);
	}
	// if ((!ad_ignore) && (ad_targ.health >= other.max_health)) return ad_FALSE;
	if (!ad_ignore && E(ad_targ)->health >= E(G->other)->max_health)
	{
		return QRET(0.0f);
	}
	// ad_t_healamount = ceil(ad_t_healamount);
	ad_t_healamount = qbi::ceil(ad_t_healamount);
	// ad_targ.health = ad_targ.health + ad_t_healamount;
	t1 = QF(QCPP_ADDRESS(ad_targ, fld::health, 498609));
	QCPP_STOREP(QI(t1), QI(E(ad_targ)->health + ad_t_healamount));
	// if ((!ad_ignore) && (ad_targ.health >= other.max_health))
	if (!ad_ignore && E(ad_targ)->health >= E(G->other)->max_health)
	{
		// ad_targ.health = other.max_health;
		QSETF(ad_targ, fld::health, 498619, E(G->other)->max_health);
	}
	// if (ad_targ.health > ad_targ.ad_mega_health) ad_targ.health = ad_targ.ad_mega_health;
	if (E(ad_targ)->health > E(ad_targ)->ad_mega_health)
	{
		QSETF(ad_targ, fld::health, 498626, E(ad_targ)->ad_mega_health);
	}
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_items.qc:644
void ad_health_touch ()
{
	QCPP_ENTERF(10515, 3);
	float t0;
	int ad_s;
	// if (self.ad_classtype == ad_CT_HEALMEGA) {
	if (E(G->self)->ad_classtype == G->ad_CT_HEALMEGA)
	{
		// if (other.health >= other.ad_mega_health) return;
		if (E(G->other)->health >= E(G->other)->ad_mega_health)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_T_Heal(other, self.healamount, 1)) return;
		t0 = qc::ad_T_Heal(G->other, E(G->self)->healamount, 1.0f);
		if (QI(t0)) goto s498652;
		QCPP_LEAVE(); return;
	}
	// if (!ad_T_Heal(other, self.healamount, 0)) return;
	t0 = qc::ad_T_Heal(G->other, E(G->self)->healamount, 0.0f);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_health_touchrandomizer();
s498652:
	qc::ad_health_touchrandomizer();
	// ad_ResetDebuffBurning(other);
	qc::ad_ResetDebuffBurning(G->other);
	// ad_ResetDebuffPoisoned(other);
	qc::ad_ResetDebuffPoisoned(G->other);
	// sprint(other, "You receive ");
	qc::sprint(G->other, QSTR(53895, "You receive "));
	// ad_s = ftos(self.healamount);
	ad_s = QBUILTINI(qb::ftos, E(G->self)->healamount);
	// sprint(other, ad_s);
	qc::sprint(G->other, ad_s);
	// sprint(other, " health\n");
	qc::sprint(G->other, QSTR(53896, " health\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound(other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_classtype == ad_CT_HEALMEGA) ad_RotDeBuff(other, self.ad_rotting_qty);
	if (E(G->self)->ad_classtype == G->ad_CT_HEALMEGA)
	{
		qc::ad_RotDeBuff(G->other, E(G->self)->ad_rotting_qty);
	}
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:711
void ad_item_health ()
{
	QCPP_ENTERF(10516, 1);
	float t0, t1;
	// if (ad_health_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_health_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_H_ROTTEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
		F(OFS_RETURN) = qc::ad_item_skintype(G->self);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL15;
			QSETI(G->self, fld::mdl, 498708, G->ad_MODEL_HEAL15);
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498710, 260.0f);
			// else {
			// self.mdl = ad_MODEL_HEAL15B;
		}
		else
		{
			QSETI(G->self, fld::mdl, 498713, G->ad_MODEL_HEAL15B);
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498715, 320.0f);
			// self.noise = ad_SOUND_HEAL15;
		}
		QSETI(G->self, fld::noise, 498717, G->ad_SOUND_HEAL15);
		// if (self.healamount < 1) self.healamount = ad_HEAL_ROT;
		if (E(G->self)->healamount < 1.0f)
		{
			QSETF(G->self, fld::healamount, 498722, G->VR_GRAB_AMMO_POUCH_);
		}
		// self.ad_classtype = ad_CT_HEALROT;
		QSETF(G->self, fld::ad_classtype, 498724, G->ad_CT_HEALROT);
		// self.ad_respawn_effect = ad_TRUE;
		QSETF(G->self, fld::ad_respawn_effect, 498726, G->TRUE_);
		// self.ad_respawn_ofs = '0 0 16';
		QSETV3(G->self, fld::ad_respawn_ofs, 498728, glm::vec3(0.0f, 0.0f, 16.0f));
		// else if (self.spawnflags & ad_H_MEGA) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
		F(OFS_RETURN) = qc::ad_item_skintype(G->self);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL100;
			QSETI(G->self, fld::mdl, 498739, G->ad_MODEL_HEAL100);
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498741, 260.0f);
			// else {
			// self.mdl = ad_MODEL_HEAL100B;
		}
		else
		{
			QSETI(G->self, fld::mdl, 498744, G->ad_MODEL_HEAL100B);
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498746, 320.0f);
			// self.ad_item_skinanim = ad_TRUE;
			QSETF(G->self, fld::ad_item_skinanim, 498748, G->TRUE_);
			// self.noise = ad_SOUND_HEAL100;
		}
		QSETI(G->self, fld::noise, 498750, G->ad_SOUND_HEAL100);
		// if (self.healamount < 1) self.healamount = ad_HEAL_MEGA;
		if (E(G->self)->healamount < 1.0f)
		{
			QSETF(G->self, fld::healamount, 498755, G->VR_SHOVE_MINSPEED_);
		}
		// self.ad_classtype = ad_CT_HEALMEGA;
		QSETF(G->self, fld::ad_classtype, 498757, G->ad_CT_HEALMEGA);
		// self.ad_part_active = ad_PARTICLE_STYLE_MEGAH;
		QSETF(G->self, fld::ad_part_active, 498759, G->ad_PARTICLE_STYLE_MEGAH);
		// self.ad_respawn_effect = ad_TRUE;
		QSETF(G->self, fld::ad_respawn_effect, 498761, G->TRUE_);
		// self.ad_respawn_ofs = '0 0 28';
		QSETV3(G->self, fld::ad_respawn_ofs, 498763, glm::vec3(0.0f, 0.0f, 28.0f));
		// self.ad_rotting_qty = 0;
		QSETF(G->self, fld::ad_rotting_qty, 498765, 0.0f);
		// else {
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
	}
	else
	{
		F(OFS_RETURN) = qc::ad_item_skintype(G->self);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL25;
			QSETI(G->self, fld::mdl, 498772, G->ad_MODEL_HEAL25);
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498774, 260.0f);
			// self.ad_respawn_ofs = '0 0 24';
			QSETV3(G->self, fld::ad_respawn_ofs, 498776, glm::vec3(0.0f, 0.0f, 24.0f));
			// else {
			// self.mdl = ad_MODEL_HEAL25B;
		}
		else
		{
			QSETI(G->self, fld::mdl, 498779, G->ad_MODEL_HEAL25B);
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498781, 320.0f);
			// self.ad_respawn_ofs = '0 0 16';
			QSETV3(G->self, fld::ad_respawn_ofs, 498783, glm::vec3(0.0f, 0.0f, 16.0f));
			// self.ad_item_skinanim = ad_TRUE;
			QSETF(G->self, fld::ad_item_skinanim, 498785, G->TRUE_);
			// self.noise = ad_SOUND_HEAL25;
		}
		QSETI(G->self, fld::noise, 498787, G->ad_SOUND_HEAL25);
		// if (self.healamount < 1) self.healamount = ad_HEAL_NORM;
		if (E(G->self)->healamount < 1.0f)
		{
			QSETF(G->self, fld::healamount, 498792, G->IID_ROCKETS_);
		}
		// self.ad_classtype = ad_CT_HEALNORM;
		QSETF(G->self, fld::ad_classtype, 498794, G->ad_CT_HEALNORM);
		// self.ad_respawn_effect = ad_TRUE;
		QSETF(G->self, fld::ad_respawn_effect, 498796, G->TRUE_);
		// precache_model(self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// self.oldorigin = self.origin + '16 16 0';
		QSETV3(G->self, fld::oldorigin, 498808, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
		// setorigin(self, self.oldorigin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	}
	// if (world.ad_no_item_rotate && self.angles_y == 0) self.angles_y = 360;
	t0 = E(G->world)->ad_no_item_rotate;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->angles.y == 0.0f;
	}
	if (t0 && t1)
	{
		QSETF(G->self, fld::angles_y, 498820, 360.0f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 498828, F(OFS_RETURN));
	}
	// self.ad_touch2 = ad_health_touch;
	QSETI(G->self, fld::ad_touch2, 498830, G->ad_health_touch);
	// self.ad_classgroup = ad_CG_HEALTH;
	QSETF(G->self, fld::ad_classgroup, 498832, G->VR_SHOVE_MINSPEED_);
	// self.ad_bbmins = ad_VEC_HEAL_MIN;
	QSETV3(G->self, fld::ad_bbmins, 498834, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_HEAL_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 498836, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_HEALTH;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 498841, G->VR_MELEE_JUMP_);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:827
void ad_item_healthvial ()
{
	QCPP_ENTERF(10517, 11);
	int t0;
	// self.ad_classtype = ad_CT_HEALVIAL;
	QSETF(G->self, fld::ad_classtype, 498846, G->ad_CT_HEALVIAL);
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 498848, G->TRUE_);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 498850, glm::vec3(0.0f, 0.0f, 20.0f));
	// self.mdl = ad_MODEL_HEAL5;
	QSETI(G->self, fld::mdl, 498852, G->ad_MODEL_HEAL5);
	// if (self.healamount < 1) self.healamount = rint(2 + (random() * 3));
	if (E(G->self)->healamount < 1.0f)
	{
		t0 = QI(qbi::random() * 3.0f);
		F(OFS_RETURN) = qbi::rint(2.0f + QF(t0));
		QSETF(G->self, fld::healamount, 498861, F(OFS_RETURN));
	}
	// self.noise = ad_SOUND_HEAL05;
	QSETI(G->self, fld::noise, 498863, G->ad_SOUND_HEAL05);
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 498869, 516.0f);
	// self.ad_touch2 = ad_health_touch;
	QSETI(G->self, fld::ad_touch2, 498871, G->ad_health_touch);
	// self.ad_classgroup = ad_CG_HEALTH;
	QSETF(G->self, fld::ad_classgroup, 498873, G->VR_SHOVE_MINSPEED_);
	// self.ad_bbmins = '-8 -8 0';
	QSETV3(G->self, fld::ad_bbmins, 498875, glm::vec3(-8.0f, -8.0f, 0.0f));
	// self.ad_bbmaxs = '8 8 32';
	QSETV3(G->self, fld::ad_bbmaxs, 498877, glm::vec3(8.0f, 8.0f, 32.0f));
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_HEALTH;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 498882, G->VR_MELEE_JUMP_);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:853
void ad_item_healthgem ()
{
	QCPP_ENTERF(10518, 1);
	// void() ad_item_healthgem = { ad_item_healthvial(); }
	QCPP_CALL(498887, 0, qct::ad_item_healthvial);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:859
float ad_armor_pickupcondition (int ad_armplayer, int ad_armitem)
{
	QCPP_ENTERF(10519, 8);
	float ad_arm1, ad_arm2;
	// ad_arm1 = ad_armplayer.armortype * ad_armplayer.armorvalue;
	ad_arm1 = E(ad_armplayer)->armortype * E(ad_armplayer)->armorvalue;
	// ad_arm2 = ad_armitem.armortype * ad_armitem.armorvalue;
	ad_arm2 = E(ad_armitem)->armortype * E(ad_armitem)->armorvalue;
	// if (ad_arm1 >= ad_arm2) return ad_TRUE;
	if (ad_arm1 >= ad_arm2)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_items.qc:871
void ad_armor_touch ()
{
	QCPP_ENTERF(10520, 3);
	float t0;
	// if (ad_armor_pickupcondition(other, self)) return;
	t0 = qc::ad_armor_pickupcondition(G->other, G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_armour_touchrandomizer();
	qc::ad_armour_touchrandomizer();
	// other.armortype = self.armortype;
	QSETF(G->other, fld::armortype, 498907, E(G->self)->armortype);
	// other.armorvalue = self.armorvalue;
	QSETF(G->other, fld::armorvalue, 498910, E(G->self)->armorvalue);
	// other.items = other.items - (other.items & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3)) + self.items;
	t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)57344.0f);
	t0 = t0 + E(G->self)->items;
	QSETF(G->other, fld::items, 498918, t0);
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound(other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:901
void ad_item_armor_setup ()
{
	QCPP_ENTERF(10521, 13);
	// self.ad_classgroup = ad_CG_ARMOR;
	QSETF(G->self, fld::ad_classgroup, 498950, G->ad_CG_ARMOR);
	// self.ad_part_active = ad_PARTICLE_STYLE_ARMOR;
	QSETF(G->self, fld::ad_part_active, 498952, G->BOT_PARRY_NEAR_);
	// self.ad_touch2 = ad_armor_touch;
	QSETI(G->self, fld::ad_touch2, 498954, G->ad_armor_touch);
	// self.ad_bbmins = '-16 -16 0';
	QSETV3(G->self, fld::ad_bbmins, 498956, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 56';
	QSETV3(G->self, fld::ad_bbmaxs, 498958, glm::vec3(16.0f, 16.0f, 56.0f));
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_ARMOR;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 498963, G->VR_MELEE_JUMP_);
	}
	// self.noise = "items/armor1.wav";
	QSETI(G->self, fld::noise, 498965, QSTR(53900, "items/armor1.wav"));
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:937
void ad_item_armor1 ()
{
	QCPP_ENTERF(10522, 1);
	// if (ad_armour_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") { self.mdl = "progs/armour.mdl"; self.skin = 0; }
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 498978, QSTR(68100, "progs/armour.mdl"));
		QSETF(G->self, fld::skin, 498980, 0.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_ARMOR1;
	QSETF(G->self, fld::ad_classtype, 498984, G->ad_CT_ARMOR1);
	// self.items = ad_IT_ARMOR1;
	QSETF(G->self, fld::items, 498986, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// if (self.netname == "") self.netname = "Green Armour";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 498991, QSTR(68101, "Green Armour"));
	}
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_GRN_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		QSETF(G->self, fld::armortype, 498996, G->VR_BLADE_FROM_CLUB_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_GRN_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 499001, G->VR_SHOVE_MINSPEED_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 499003, G->TRUE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 499005, 258.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 499007, glm::vec3(0.0f, 0.0f, 24.0f));
	// ad_item_armor_setup();
	qc::ad_item_armor_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:981
void ad_item_armor2 ()
{
	QCPP_ENTERF(10523, 1);
	// if (ad_armour_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/armour.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499019, QSTR(68100, "progs/armour.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_ARMOR2;
	QSETF(G->self, fld::ad_classtype, 499023, G->ad_CT_ARMOR2);
	// self.items = ad_IT_ARMOR2;
	QSETF(G->self, fld::items, 499025, G->QVR_VRBITS0_HANDSTRACKED_);
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_YEL_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		QSETF(G->self, fld::armortype, 499030, G->VR_MELEE_POMMEL_SWORD_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_YEL_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 499035, G->MIN_CHARMER_DISTANCE_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 499037, G->TRUE_);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 499039, glm::vec3(0.0f, 0.0f, 24.0f));
	// if (self.spawnflags & ad_ARMOR_BLUE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.netname == "") self.netname = "Blue Armour";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 499048, QSTR(68103, "Blue Armour"));
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
		QSETF(G->self, fld::ad_respawn_style, 499050, 264.0f);
		// self.skin = 3;
		QSETF(G->self, fld::skin, 499052, 3.0f);
		// else {
		// if (self.netname == "") self.netname = "Yellow Armour";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 499058, QSTR(68105, "Yellow Armour"));
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
		QSETF(G->self, fld::ad_respawn_style, 499060, 257.0f);
		// self.skin = 1;
		QSETF(G->self, fld::skin, 499062, 1.0f);
		// ad_item_armor_setup();
	}
	qc::ad_item_armor_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1035
void ad_item_armorInv ()
{
	QCPP_ENTERF(10524, 1);
	// if (ad_armour_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") { self.mdl = "progs/armour.mdl"; self.skin = 2; }
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499074, QSTR(68100, "progs/armour.mdl"));
		QSETF(G->self, fld::skin, 499076, 2.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_ARMORINV;
	QSETF(G->self, fld::ad_classtype, 499080, G->ad_CT_ARMORINV);
	// self.items = ad_IT_ARMOR3;
	QSETF(G->self, fld::items, 499082, G->FL_FORCEGRABBABLE_);
	// if (self.netname == "") self.netname = "Red Armour";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499087, QSTR(68106, "Red Armour"));
	}
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_RED_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		QSETF(G->self, fld::armortype, 499092, G->VR_MELEE_RELOAD_DOWN_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_RED_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 499097, G->MAX_CHARMER_DISTANCE_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 499099, G->TRUE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 499101, 260.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 499103, glm::vec3(0.0f, 0.0f, 24.0f));
	// ad_item_armor_setup();
	qc::ad_item_armor_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1060
float ad_DM_RankForWeapon (float ad_w)
{
	QCPP_ENTERF(10525, 2);
	// if (ad_w == ad_IT_LIGHTNING) return 1;
	if (ad_w == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		return QRET(1.0f);
	}
	// if (ad_w == ad_IT_ROCKET_LAUNCHER) return 2;
	if (ad_w == G->FL_MONSTER_)
	{
		return QRET(2.0f);
	}
	// if (ad_w == ad_IT_SUPER_NAILGUN) return 3;
	if (ad_w == G->FL_CLIENT_)
	{
		return QRET(3.0f);
	}
	// if (ad_w == ad_IT_GRENADE_LAUNCHER) return 4;
	if (ad_w == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		return QRET(4.0f);
	}
	// if (ad_w == ad_IT_SUPER_SHOTGUN) return 5;
	if (ad_w == G->VR_ATT_DAGGER_)
	{
		return QRET(5.0f);
	}
	// if (ad_w == ad_IT_NAILGUN) return 6;
	if (ad_w == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(6.0f);
	}
	// return 7; // Axe
	return QRET(7.0f);
}

// ad/ad_items.qc:1072
void ad_DM_Weapon (float, float ad_new)
{
	QCPP_ENTERF(10526, 2);
	float ad_oldrank, ad_newrank;
	// ad_oldrank = ad_DM_RankForWeapon (self.weapon);
	ad_oldrank = qc::ad_DM_RankForWeapon(E(G->self)->weapon);
	// ad_newrank = ad_DM_RankForWeapon (ad_new);
	ad_newrank = qc::ad_DM_RankForWeapon(ad_new);
	// if ( ad_newrank < ad_oldrank ) self.weapon = ad_new;
	if (ad_newrank < ad_oldrank)
	{
		QSETF(G->self, fld::weapon, 499134, ad_new);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1083
void ad_bound_other_ammo (int ad_targ)
{
	QCPP_ENTERF(10527, 3);
	// if (ad_targ.ammo_shells > ad_AMMO_MAXSHELLS) ad_targ.ammo_shells = ad_AMMO_MAXSHELLS;
	if (E(ad_targ)->ammo_shells > G->MAX_CHARMER_DISTANCE_)
	{
		QSETF(ad_targ, fld::ammo_shells, 499140, G->MAX_CHARMER_DISTANCE_);
	}
	// if (ad_targ.ammo_nails > ad_AMMO_MAXNAILS) ad_targ.ammo_nails = ad_AMMO_MAXNAILS;
	if (E(ad_targ)->ammo_nails > G->MAX_CHARMER_DISTANCE_)
	{
		QSETF(ad_targ, fld::ammo_nails, 499145, G->MAX_CHARMER_DISTANCE_);
	}
	// if (ad_targ.ammo_rockets > ad_AMMO_MAXROCKETS) ad_targ.ammo_rockets = ad_AMMO_MAXROCKETS;
	if (E(ad_targ)->ammo_rockets > G->VR_SHOVE_MINSPEED_)
	{
		QSETF(ad_targ, fld::ammo_rockets, 499150, G->VR_SHOVE_MINSPEED_);
	}
	// if (ad_targ.ammo_cells > ad_AMMO_MAXCELLS) ad_targ.ammo_cells = ad_AMMO_MAXCELLS;
	if (E(ad_targ)->ammo_cells > G->VR_SHOVE_MINSPEED_)
	{
		QSETF(ad_targ, fld::ammo_cells, 499155, G->VR_SHOVE_MINSPEED_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1092
void ad_weapon_touch ()
{
	QCPP_ENTERF(10528, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_pickupweapon, ad_pickupmodweapon, ad_pickupammo, ad_moditem, t0;
	// if (VR_AD_WeaponTouch()) return;
	t0 = qc::VR_AD_WeaponTouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_pickupweapon = ad_pickupmodweapon = ad_IT_NOWEAPON;
	ad_pickupmodweapon = G->cVR_OffHand;
	ad_pickupweapon = G->cVR_OffHand;
	// ad_moditem = ad_FALSE;
	ad_moditem = G->cVR_OffHand;
	// if (self.ad_classtype == ad_CT_UPGRADE_AXE) {
	if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_AXE)
	{
		// if (other.ad_moditems & ad_IT_UPGRADE_GHOOK) {
		if ((float)((int)E(G->other)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// sprint (other, "Removing Grapple Hook!\n");
			qc::sprint(G->other, QSTR(68107, "Removing Grapple Hook!\n"));
			// other.ad_moditems = other.ad_moditems - (other.ad_moditems & ad_IT_UPGRADE_GHOOK);
			t0 = E(G->other)->ad_moditems - (float)((int)E(G->other)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_);
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_moditems, 499179));
			QCPP_STOREP(QI(t1), QI(t0));
		}
		// ad_pickupweapon = ad_IT_AXE;
		ad_pickupweapon = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		// ad_pickupmodweapon = ad_IT_UPGRADE_AXE;
		ad_pickupmodweapon = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		// if (deathmatch > 0 && other.ad_moditems & ad_pickupweapon) return;
		t0 = G->deathmatch > 0.0f;
		if (QI(t0))
		{
			t1 = (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon);
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
		// ad_moditem = ad_TRUE;
		ad_moditem = G->TRUE_;
		// else if (self.ad_classtype == ad_CT_UPGRADE_GHOOK) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_GHOOK)
	{
		// if (other.ad_moditems & ad_IT_UPGRADE_AXE) {
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// sprint (other, "Removing Shadow Axe!\n");
			qc::sprint(G->other, QSTR(68108, "Removing Shadow Axe!\n"));
			// other.ad_moditems = other.ad_moditems - (other.ad_moditems & ad_IT_UPGRADE_AXE);
			t0 = E(G->other)->ad_moditems - (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_moditems, 499209));
			QCPP_STOREP(QI(t1), QI(t0));
			// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
		}
		// ad_pickupweapon = ad_IT_AXE;
		ad_pickupweapon = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		// ad_pickupmodweapon = ad_IT_UPGRADE_GHOOK;
		ad_pickupmodweapon = G->VR_HANDGUARD_MAIN_;
		// if (deathmatch > 0 && other.ad_moditems & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// ad_moditem = ad_TRUE;
		ad_moditem = G->TRUE_;
		// if (self.ad_fall_dmg != 0) {
		if (E(G->self)->ad_fall_dmg != 0.0f)
		{
			// if (self.ad_fall_dmg < 0) ad_map_falldmg= 0;
			if (E(G->self)->ad_fall_dmg < 0.0f)
			{
				G->ad_map_falldmg = 0.0f;
				// else ad_map_falldmg = self.ad_fall_dmg;
			}
			else
			{
				G->ad_map_falldmg = E(G->self)->ad_fall_dmg;
				// else if (self.ad_classtype == ad_CT_AXE) {
			}
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AXE)
	{
		// ad_pickupweapon = ad_IT_AXE;
		ad_pickupweapon = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// ad_pickupammo = 0;
		ad_pickupammo = 0.0f;
		// else if (self.ad_classtype == ad_CT_SHOTGUN) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_SHOTGUN)
	{
		// ad_pickupweapon = ad_IT_SHOTGUN;
		ad_pickupweapon = G->TRUE_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_shells > ad_AMMO_MAXSHELLS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_shells > 100.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_shells = other.ammo_shells + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_shells, 499269, E(G->other)->ammo_shells + ad_pickupammo);
		// else if (self.ad_classtype == ad_CT_UPGRADE_SSG) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_SSG)
	{
		// ad_pickupweapon = ad_IT_SUPER_SHOTGUN;
		ad_pickupweapon = G->VR_ATT_DAGGER_;
		// ad_pickupmodweapon = ad_IT_UPGRADE_SSG;
		ad_pickupmodweapon = G->VR_ATT_DAGGER_;
		// if (deathmatch > 0 && other.ad_moditems & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.ad_moditems & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			// if (other.ammo_shells > ad_AMMO_MAXSHELLS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_shells > 100.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_shells = other.ammo_shells + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_shells, 499300, E(G->other)->ammo_shells + ad_pickupammo);
		// ad_update_configflag(ad_SVR_UPDSSG, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->TRUE_);
		// ad_moditem = ad_TRUE;
		ad_moditem = G->TRUE_;
		// else if (self.ad_classtype == ad_CT_SUPER_SHOTGUN) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_SUPER_SHOTGUN)
	{
		// ad_pickupweapon = ad_IT_SUPER_SHOTGUN;
		ad_pickupweapon = G->VR_ATT_DAGGER_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_shells > ad_AMMO_MAXSHELLS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_shells > 100.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_shells = other.ammo_shells + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_shells, 499335, E(G->other)->ammo_shells + ad_pickupammo);
		// else if (self.ad_classtype == ad_CT_NAILGUN) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_NAILGUN)
	{
		// ad_pickupweapon = ad_IT_NAILGUN;
		ad_pickupweapon = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_nails > ad_AMMO_MAXNAILS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_nails > 100.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_nails = other.ammo_nails + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_nails, 499366, E(G->other)->ammo_nails + ad_pickupammo);
		// else if (self.ad_classtype == ad_CT_SUPER_NAILGUN) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_SUPER_NAILGUN)
	{
		// ad_pickupweapon = ad_IT_SUPER_NAILGUN;
		ad_pickupweapon = G->FL_CLIENT_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_nails > ad_AMMO_MAXNAILS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_nails > 100.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_nails = other.ammo_nails + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_nails, 499397, E(G->other)->ammo_nails + ad_pickupammo);
		// else if (self.ad_classtype == ad_CT_GRENADE_LAUNCHER) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_GRENADE_LAUNCHER)
	{
		// ad_pickupweapon = ad_IT_GRENADE_LAUNCHER;
		ad_pickupweapon = G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_rockets > ad_AMMO_MAXROCKETS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_rockets > 50.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_rockets = other.ammo_rockets + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_rockets, 499428, E(G->other)->ammo_rockets + ad_pickupammo);
		// else if (self.ad_classtype == ad_CT_ROCKET_LAUNCHER) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ROCKET_LAUNCHER)
	{
		// ad_pickupweapon = ad_IT_ROCKET_LAUNCHER;
		ad_pickupweapon = G->FL_MONSTER_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_rockets > ad_AMMO_MAXROCKETS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_rockets > 50.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_rockets = other.ammo_rockets + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_rockets, 499459, E(G->other)->ammo_rockets + ad_pickupammo);
		// else if (self.ad_classtype == ad_CT_UPGRADE_LG) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_LG)
	{
		// ad_pickupweapon = ad_IT_LIGHTNING;
		ad_pickupweapon = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		// ad_pickupmodweapon = ad_IT_UPGRADE_LG;
		ad_pickupmodweapon = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		// if (deathmatch > 0 && other.ad_moditems & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.ad_moditems & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			// if (other.ammo_cells > ad_AMMO_MAXCELLS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_cells > 50.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_cells = other.ammo_cells + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_cells, 499490, E(G->other)->ammo_cells + ad_pickupammo);
		// ad_update_configflag(ad_SVR_UPDLG, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_HANDSTRACKED_, G->TRUE_);
		// ad_moditem = ad_TRUE;
		ad_moditem = G->TRUE_;
		// else if (self.ad_classtype == ad_CT_LIGHTNING) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_LIGHTNING)
	{
		// ad_pickupweapon = ad_IT_LIGHTNING;
		ad_pickupweapon = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		// ad_pickupmodweapon = ad_IT_NOWEAPON;
		ad_pickupmodweapon = G->cVR_OffHand;
		// if (deathmatch > 0 && other.items & ad_pickupweapon) return;
		if (G->deathmatch > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			QCPP_LEAVE(); return;
		}
		// if (coop > 0 && other.items & ad_pickupweapon) {
		if (G->coop > 0.0f && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
		{
			// if (other.ammo_cells > ad_AMMO_MAXCELLS*0.5) ad_pickupammo = 0;
			if (E(G->other)->ammo_cells > 50.0f)
			{
				ad_pickupammo = 0.0f;
				// else ad_pickupammo = self.aflag;
			}
			else
			{
				ad_pickupammo = E(G->self)->aflag;
				// else ad_pickupammo = self.aflag;
			}
		}
		else
		{
			ad_pickupammo = E(G->self)->aflag;
			// other.ammo_cells = other.ammo_cells + ad_pickupammo;
		}
		QSETF(G->other, fld::ammo_cells, 499525, E(G->other)->ammo_cells + ad_pickupammo);
		// else return;
	}
	else
	{
		QCPP_LEAVE(); return;
		// self.ad_aused = self.ad_aused + self.aflag;
	}
	t0 = E(G->self)->ad_aused + E(G->self)->aflag;
	t1 = QF(QCPP_ADDRESS(G->self, fld::ad_aused, 499532));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (self.ad_classtype == ad_CT_UPGRADE_AXE && other.ad_moditems & ad_IT_UPGRADE_AXE)
	if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_AXE && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
	{
		// sprint (other, "You got another axe to grind\n");
		qc::sprint(G->other, QSTR(68109, "You got another axe to grind\n"));
		// else if (self.ad_classtype == ad_CT_UPGRADE_GHOOK && other.ad_moditems & ad_IT_UPGRADE_GHOOK)
	}
	else
	{
		if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_GHOOK && (float)((int)E(G->other)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_))
		{
			// sprint (other, "You got a brand new left hook\n");
			qc::sprint(G->other, QSTR(68110, "You got a brand new left hook\n"));
			// else if (self.ad_classtype == ad_CT_SUPER_SHOTGUN && other.ad_moditems & ad_IT_UPGRADE_SSG)
		}
		else
		{
			if (E(G->self)->ad_classtype == G->ad_CT_SUPER_SHOTGUN && (float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_))
			{
				// sprint (other, "You got a handful of Shells\n");
				qc::sprint(G->other, QSTR(68111, "You got a handful of Shells\n"));
				// else if (self.ad_classtype == ad_CT_UPGRADE_SSG && other.ad_moditems & ad_IT_UPGRADE_SSG)
			}
			else
			{
				if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_SSG && (float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_))
				{
					// sprint (other, "You got triple barrel boomstick\n");
					qc::sprint(G->other, QSTR(68112, "You got triple barrel boomstick\n"));
					// else if (self.ad_classtype == ad_CT_LIGHTNING && other.ad_moditems & ad_IT_UPGRADE_LG)
				}
				else
				{
					if (E(G->self)->ad_classtype == G->ad_CT_LIGHTNING && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
					{
						// sprint (other, "You got some AAA batteries\n");
						qc::sprint(G->other, QSTR(68113, "You got some AAA batteries\n"));
						// else if (self.ad_classtype == ad_CT_UPGRADE_LG && other.ad_moditems & ad_IT_UPGRADE_LG)
					}
					else
					{
						if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_LG && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
						{
							// sprint (other, "You got another burst of plasma\n");
							qc::sprint(G->other, QSTR(68114, "You got another burst of plasma\n"));
							// else {
							// sprint (other, "You got the ");
						}
						else
						{
							qc::sprint(G->other, QSTR(53930, "You got the "));
							// sprint (other, self.netname);
							qc::sprint(G->other, QI(QF(E(G->self)->netname)));
							// sprint (other, "\n");
							qc::sprint(G->other, QSTR(53510, "\n"));
							// if (self.noise != ad_SOUND_EMPTY)
						}
					}
				}
			}
		}
	}
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other);
	// if (deathmatch > 0) {
	if (G->deathmatch > 0.0f)
	{
		// if (ad_moditem && ad_pickupmodweapon == ad_IT_UPGRADE_AXE && other.ad_moditems & ad_pickupweapon) ad_pickupweapon = ad_FALSE;
		if ((ad_moditem && (ad_pickupmodweapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)) && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
		{
			ad_pickupweapon = G->cVR_OffHand;
			// else if (ad_moditem && ad_pickupmodweapon == ad_IT_UPGRADE_GHOOK && other.ad_moditems & ad_pickupweapon) ad_pickupweapon = ad_FALSE;
		}
		else
		{
			if ((ad_moditem && (ad_pickupmodweapon == G->VR_HANDGUARD_MAIN_)) && (float)((int)E(G->other)->ad_moditems & (int)ad_pickupweapon))
			{
				ad_pickupweapon = G->cVR_OffHand;
				// else if (ad_pickupweapon == ad_IT_SHOTGUN && other.items & ad_pickupweapon) ad_pickupweapon = ad_FALSE;
			}
			else
			{
				if (ad_pickupweapon == G->TRUE_ && (float)((int)E(G->other)->items & (int)ad_pickupweapon))
				{
					ad_pickupweapon = G->cVR_OffHand;
				}
				// if (ad_pickupweapon != ad_FALSE) {
			}
		}
	}
	if (ad_pickupweapon != G->cVR_OffHand)
	{
		// other.items = other.items | ad_pickupweapon;
		QSETF(G->other, fld::items, 499656, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
		// if (ad_moditem) other.ad_moditems = other.ad_moditems | ad_pickupmodweapon;
		if (ad_moditem != 0.0f)
		{
			QSETF(G->other, fld::ad_moditems, 499662, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupmodweapon));
		}
		// if (deathmatch) ad_DM_Weapon (other.weapon, ad_pickupweapon);
		if (G->deathmatch != 0.0f)
		{
			qc::ad_DM_Weapon(E(G->other)->weapon, ad_pickupweapon);
			// else other.weapon = ad_pickupweapon;
		}
		else
		{
			QSETF(G->other, fld::weapon, 499670, ad_pickupweapon);
			// ad_W_SetCurrentAmmo(other);
		}
		qc::ad_W_SetCurrentAmmo(G->other);
	}
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// if (coop > 0) { self.target = ""; self.ad_target2 = ""; }
	if (G->coop > 0.0f)
	{
		QSETI(G->self, fld::target, 499684, QSTR(53425, ""));
		QSETI(G->self, fld::ad_target2, 499686, QSTR(53425, ""));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1344
void ad_weapon_start ()
{
	QCPP_ENTERF(10529, 11);
	// self.ad_classgroup = ad_CG_WEAPON;
	QSETF(G->self, fld::ad_classgroup, 499689, G->VR_THROW_MISSILE_SPEED_);
	// self.ad_touch2 = ad_weapon_touch;
	QSETI(G->self, fld::ad_touch2, 499691, G->ad_weapon_touch);
	// self.ad_bbmins = ad_VEC_WPNS_MIN;
	QSETV3(G->self, fld::ad_bbmins, 499693, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_WPNS_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 499695, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_WEAPON;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 499700, G->IID_LAVA_NAILGUN_);
	}
	// self.noise = ad_WEAPON_PICKUP;
	QSETI(G->self, fld::noise, 499702, G->ad_WEAPON_PICKUP);
	// self.ad_aused = 0;
	QSETF(G->self, fld::ad_aused, 499704, 0.0f);
	// ad_item_start ();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1376
void ad_weapon_upgrade_axe ()
{
	QCPP_ENTERF(10530, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") { self.mdl = ad_MODEL_GWEAP_UPAXE; self.skin = 4; }
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499712, G->ad_MODEL_GWEAP_UPAXE);
		QSETF(G->self, fld::skin, 499714, 4.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_AXE;
	QSETF(G->self, fld::weapon, 499718, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.ad_classtype = ad_CT_UPGRADE_AXE;
	QSETF(G->self, fld::ad_classtype, 499720, G->ad_CT_UPGRADE_AXE);
	// if (self.netname == "") self.netname = "Shadow Axe";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499725, QSTR(68115, "Shadow Axe"));
	}
	// if (self.ad_upgrade_axe != 0) self.ad_upgrade_axe = ad_FALSE;
	if (E(G->self)->ad_upgrade_axe != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_axe, 499730, 0.0f);
	}
	// self.aflag = 0;
	QSETF(G->self, fld::aflag, 499732, 0.0f);
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1410
void ad_weapon_upgrade_ghook ()
{
	QCPP_ENTERF(10531, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_GHOOK;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499740, G->ad_MODEL_GWEAP_GHOOK);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_GHOOK;
	QSETF(G->self, fld::weapon, 499744, G->VR_HANDGUARD_MAIN_);
	// self.ad_classtype = ad_CT_UPGRADE_GHOOK;
	QSETF(G->self, fld::ad_classtype, 499746, G->ad_CT_UPGRADE_GHOOK);
	// if (self.netname == "") self.netname = "Grapple Hook";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499751, QSTR(68116, "Grapple Hook"));
	}
	// if (self.ad_upgrade_ghook != 0) self.ad_upgrade_ghook = ad_FALSE;
	if (E(G->self)->ad_upgrade_ghook != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_ghook, 499756, 0.0f);
	}
	// if (self.ad_fall_dmg == 0) self.ad_fall_dmg = -1;
	if (E(G->self)->ad_fall_dmg == 0.0f)
	{
		QSETF(G->self, fld::ad_fall_dmg, 499761, -1.0f);
	}
	// self.aflag = 0;
	QSETF(G->self, fld::aflag, 499763, 0.0f);
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1448
void ad_weapon_upgrade_ssg ()
{
	QCPP_ENTERF(10532, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_UPSSG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499771, G->ad_MODEL_GWEAP_UPSSG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_SSG;
	QSETF(G->self, fld::weapon, 499775, G->VR_ATT_DAGGER_);
	// self.ad_classtype = ad_CT_UPGRADE_SSG;
	QSETF(G->self, fld::ad_classtype, 499777, G->ad_CT_UPGRADE_SSG);
	// if (self.netname == "") self.netname = "Widowmaker Shotgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499782, QSTR(68117, "Widowmaker Shotgun"));
	}
	// if (self.ad_upgrade_ssg != 0) self.ad_upgrade_ssg = ad_FALSE;
	if (E(G->self)->ad_upgrade_ssg != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_ssg, 499787, 0.0f);
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499792, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499798, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1486
void ad_weapon_upgrade_lg ()
{
	QCPP_ENTERF(10533, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_UPLG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499806, G->ad_MODEL_GWEAP_UPLG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_LG;
	QSETF(G->self, fld::weapon, 499810, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ad_classtype = ad_CT_UPGRADE_LG;
	QSETF(G->self, fld::ad_classtype, 499812, G->ad_CT_UPGRADE_LG);
	// if (self.netname == "") self.netname = "Plasma Gun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499817, QSTR(68118, "Plasma Gun"));
	}
	// if (self.ad_upgrade_lg != 0) self.ad_upgrade_lg = ad_FALSE;
	if (E(G->self)->ad_upgrade_lg != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_lg, 499822, 0.0f);
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_CELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499827, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499833, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1524
void ad_weapon_axe ()
{
	QCPP_ENTERF(10534, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_AXE;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499841, G->ad_MODEL_GWEAP_AXE);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_AXE;
	QSETF(G->self, fld::weapon, 499845, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.ad_classtype = ad_CT_AXE;
	QSETF(G->self, fld::ad_classtype, 499847, G->ad_CT_AXE);
	// if (self.netname == "") self.netname = "Quake Axe";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499852, QSTR(68119, "Quake Axe"));
	}
	// self.aflag = 0;
	QSETF(G->self, fld::aflag, 499854, 0.0f);
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1559
void ad_weapon_shotgun ()
{
	QCPP_ENTERF(10535, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_SG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499862, G->ad_MODEL_GWEAP_SG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_SHOTGUN;
	QSETF(G->self, fld::weapon, 499866, G->TRUE_);
	// self.ad_classtype = ad_CT_SHOTGUN;
	QSETF(G->self, fld::ad_classtype, 499868, G->ad_CT_SHOTGUN);
	// if (self.netname == "") self.netname = "Sawn-off Shotgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499873, QSTR(68120, "Sawn-off Shotgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499878, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499884, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1596
void ad_weapon_supershotgun ()
{
	QCPP_ENTERF(10536, 3);
	int t0;
	// if (world.model == "maps/end.bsp") {
	if (QCPP_SEQ(E(G->world)->model, QSTR(68121, "maps/end.bsp")))
	{
		// self.classname = "weapon_upgrade_ssg";
		QSETI(G->self, fld::classname, 499891, QSTR(68122, "weapon_upgrade_ssg"));
		// ad_weapon_upgrade_ssg();
		qc::ad_weapon_upgrade_ssg();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_query_configflag(ad_SVR_UPDSSG)) { ad_weapon_upgrade_ssg(); return; }
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f);
	if (t0)
	{
		qc::ad_weapon_upgrade_ssg();
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_SSG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499905, G->ad_MODEL_GWEAP_SSG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_GWEAP_UPSSG); // Widowmaker (pre-cache)
	QBUILTIN(qb::precache_model, G->ad_MODEL_GWEAP_UPSSG);
	// self.weapon = ad_IT_SUPER_SHOTGUN;
	QSETF(G->self, fld::weapon, 499911, G->VR_ATT_DAGGER_);
	// self.ad_classtype = ad_CT_SUPER_SHOTGUN;
	QSETF(G->self, fld::ad_classtype, 499913, G->ad_CT_SUPER_SHOTGUN);
	// if (self.netname == "") self.netname = "Double-barrelled Shotgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499918, QSTR(54098, "Double-barrelled Shotgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499923, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499929, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1646
void ad_weapon_nailgun ()
{
	QCPP_ENTERF(10537, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_NG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499937, G->ad_MODEL_GWEAP_NG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_NAILGUN;
	QSETF(G->self, fld::weapon, 499941, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_classtype = ad_CT_NAILGUN;
	QSETF(G->self, fld::ad_classtype, 499943, G->ad_CT_NAILGUN);
	// if (self.netname == "") self.netname = "Nailgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499948, QSTR(54102, "Nailgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_NAILS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499953, G->IID_LAVA_NAILGUN_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499959, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1683
void ad_weapon_supernailgun ()
{
	QCPP_ENTERF(10538, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_SNG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499967, G->ad_MODEL_GWEAP_SNG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_SUPER_NAILGUN;
	QSETF(G->self, fld::weapon, 499971, G->FL_CLIENT_);
	// self.ad_classtype = ad_CT_SUPER_NAILGUN;
	QSETF(G->self, fld::ad_classtype, 499973, G->ad_CT_SUPER_NAILGUN);
	// if (self.netname == "") self.netname = "Super Nailgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 499978, QSTR(54106, "Super Nailgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_NAILS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499983, G->IID_LAVA_NAILGUN_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499989, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1720
void ad_weapon_grenadelauncher ()
{
	QCPP_ENTERF(10539, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_GL;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 499997, G->ad_MODEL_GWEAP_GL);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_GRENADE_LAUNCHER;
	QSETF(G->self, fld::weapon, 500001, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// self.ad_classtype = ad_CT_GRENADE_LAUNCHER;
	QSETF(G->self, fld::ad_classtype, 500003, G->ad_CT_GRENADE_LAUNCHER);
	// if (self.netname == "") self.netname = "Grenade Launcher";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500008, QSTR(54110, "Grenade Launcher"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_ROCKETS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 500013, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 500019, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1757
void ad_weapon_rocketlauncher ()
{
	QCPP_ENTERF(10540, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_RL;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 500027, G->ad_MODEL_GWEAP_RL);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_ROCKET_LAUNCHER;
	QSETF(G->self, fld::weapon, 500031, G->FL_MONSTER_);
	// self.ad_classtype = ad_CT_ROCKET_LAUNCHER;
	QSETF(G->self, fld::ad_classtype, 500033, G->ad_CT_ROCKET_LAUNCHER);
	// if (self.netname == "") self.netname = "Rocket Launcher";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500038, QSTR(54116, "Rocket Launcher"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_ROCKETS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 500043, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 500049, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1794
void ad_weapon_lightning ()
{
	QCPP_ENTERF(10541, 3);
	int t0;
	// if (world.model == "maps/end.bsp") {
	if (QCPP_SEQ(E(G->world)->model, QSTR(68121, "maps/end.bsp")))
	{
		// self.classname = "weapon_upgrade_lg";
		QSETI(G->self, fld::classname, 500056, QSTR(68123, "weapon_upgrade_lg"));
		// ad_weapon_upgrade_lg();
		qc::ad_weapon_upgrade_lg();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_query_configflag(ad_SVR_UPDLG)) { ad_weapon_upgrade_lg(); return; }
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f);
	if (t0)
	{
		qc::ad_weapon_upgrade_lg();
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_LG;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 500070, G->ad_MODEL_GWEAP_LG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_LIGHTNING;
	QSETF(G->self, fld::weapon, 500074, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ad_classtype = ad_CT_LIGHTNING;
	QSETF(G->self, fld::ad_classtype, 500076, G->ad_CT_LIGHTNING);
	// if (self.netname == "") self.netname = "Thunderbolt";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500081, QSTR(54121, "Thunderbolt"));
	}
	// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_WPN;
	if (E(G->self)->aflag < 1.0f)
	{
		QSETF(G->self, fld::aflag, 500086, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 500092, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1824
float ad_ammo_pickupcondition (int ad_ammoplayer, int ad_ammoitem)
{
	QCPP_ENTERF(10542, 3);
	// if (ad_ammoitem.ad_classtype == ad_CT_AMMOSHELLS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMOSHELLS)
	{
		// if (ad_ammoplayer.ammo_shells >= ad_AMMO_MAXSHELLS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_shells >= G->MAX_CHARMER_DISTANCE_)
		{
			return QRET(G->TRUE_);
		}
		// else return ad_FALSE;
		return QRET(0.0f);
	}
	// else if (ad_ammoitem.ad_classtype == ad_CT_AMMONAILS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMONAILS)
	{
		// if (ad_ammoplayer.ammo_nails >= ad_AMMO_MAXNAILS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_nails >= G->MAX_CHARMER_DISTANCE_)
		{
			return QRET(G->TRUE_);
		}
		// else return ad_FALSE;
		return QRET(0.0f);
	}
	// else if (ad_ammoitem.ad_classtype == ad_CT_AMMOROCKETS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMOROCKETS)
	{
		// if (ad_ammoplayer.ammo_rockets >= ad_AMMO_MAXROCKETS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_rockets >= G->VR_SHOVE_MINSPEED_)
		{
			return QRET(G->TRUE_);
		}
		// else return ad_FALSE;
		return QRET(0.0f);
	}
	// else if (ad_ammoitem.ad_classtype == ad_CT_AMMOCELLS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// if (ad_ammoplayer.ammo_cells >= ad_AMMO_MAXCELLS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_cells >= G->VR_SHOVE_MINSPEED_)
		{
			return QRET(G->TRUE_);
		}
		// else return ad_FALSE;
		return QRET(0.0f);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_items.qc:1847
void ad_ammo_touch ()
{
	QCPP_ENTERF(10543, 2);
	float ad_best, t0;
	// if (VR_Run_RefusesEnt(self)) return; // QVR: Melee Only, no rounds (vr_run_meleeonly.qc)
	t0 = qc::VR_Run_RefusesEnt(G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ammo_pickupcondition(other,self)) return;
	t0 = qc::ad_ammo_pickupcondition(G->other, G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_AMMOSHELLS)
	if (E(G->self)->ad_classtype == G->ad_CT_AMMOSHELLS)
	{
		// other.ammo_shells = other.ammo_shells + self.aflag;
		t0 = E(G->other)->ammo_shells + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_shells, 500146, t0);
		// else if (self.ad_classtype == ad_CT_AMMONAILS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMONAILS)
	{
		// other.ammo_nails = other.ammo_nails + self.aflag;
		t0 = E(G->other)->ammo_nails + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_nails, 500155, t0);
		// else if (self.ad_classtype == ad_CT_AMMOROCKETS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMOROCKETS)
	{
		// other.ammo_rockets = other.ammo_rockets + self.aflag;
		t0 = E(G->other)->ammo_rockets + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_rockets, 500164, t0);
		// else if (self.ad_classtype == ad_CT_AMMOCELLS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// other.ammo_cells = other.ammo_cells + self.aflag;
		t0 = E(G->other)->ammo_cells + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_cells, 500173, t0);
	}
	// self.ad_aused = self.ad_aused + self.aflag;
	t0 = E(G->self)->ad_aused + E(G->self)->aflag;
	QSETF(G->self, fld::ad_aused, 500178, t0);
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other);
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_ammo_touchrandomizer();
	qc::ad_ammo_touchrandomizer();
	// ad_best = ad_W_BestWeapon(other);
	ad_best = qc::ad_W_BestWeapon(G->other);
	// if ( other.weapon == ad_best ) {
	if (E(G->other)->weapon == ad_best)
	{
		// other.weapon = ad_W_BestWeapon(other);
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->other);
		QSETF(G->other, fld::weapon, 500212, F(OFS_RETURN));
		// ad_W_SetCurrentAmmo (other);
		qc::ad_W_SetCurrentAmmo(G->other);
	}
	// ad_W_SetCurrentAmmo(other);
	qc::ad_W_SetCurrentAmmo(G->other);
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1908
void ad_item_ammo_setup ()
{
	QCPP_ENTERF(10544, 13);
	float t1;
	int t0;
	// self.frame = 0;
	QSETF(G->self, fld::frame, 500227, 0.0f);
	// self.ad_touch2 = ad_ammo_touch;
	QSETI(G->self, fld::ad_touch2, 500229, G->ad_ammo_touch);
	// self.ad_classgroup = ad_CG_AMMOITEM;
	QSETF(G->self, fld::ad_classgroup, 500231, G->MAX_CHARMER_DISTANCE_);
	// self.ad_bbmins = ad_VEC_AMMO_MIN;
	QSETV3(G->self, fld::ad_bbmins, 500233, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_AMMO_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 500235, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_AMMO;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 500240, G->IID_LAVA_NAILGUN_);
	}
	// self.noise = ad_AMMO_PICKUP;
	QSETI(G->self, fld::noise, 500242, G->ad_AMMO_PICKUP);
	// self.ad_aused = 0;
	QSETF(G->self, fld::ad_aused, 500244, 0.0f);
	// if (self.ad_item_tossvel > 0)
	if (E(G->self)->ad_item_tossvel > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
		QSETF(G->self, fld::spawnflags, 500253, QF(t0));
	}
	// if (!ad_query_configflag(ad_SVR_ITEMOFFSET)) {
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_));
	if (!t0)
	{
		// self.oldorigin = self.origin + '16 16 0';
		QSETV3(G->self, fld::oldorigin, 500261, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
		// setorigin(self, self.oldorigin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	}
	// self.skin = ad_item_skintype(self);
	F(OFS_RETURN) = qc::ad_item_skintype(G->self);
	QSETF(G->self, fld::skin, 500268, F(OFS_RETURN));
	// if (world.ad_no_item_rotate && self.angles_y == 0) self.angles_y = 360;
	t0 = QI(E(G->world)->ad_no_item_rotate);
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->angles.y == 0.0f;
	}
	if (QF(t0) && t1)
	{
		QSETF(G->self, fld::angles_y, 500277, 360.0f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 500285, F(OFS_RETURN));
	}
	// if (self.spawnflags & ad_A_LID) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 500292, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 500295, G->self);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 500301, 0.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 500304, 0.0f);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1985
void ad_item_shells ()
{
	QCPP_ENTERF(10545, 1);
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_shells1.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500321, QSTR(68124, "progs/ammo_shells1.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidlarge.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500326, QSTR(68125, "progs/ammo_lidlarge.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_SHELLS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500331, G->IID_ANTIGRAV_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_shells0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500337, QSTR(68126, "progs/ammo_shells0.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidsmall.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500342, QSTR(68127, "progs/ammo_lidsmall.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_SHELLS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500347, G->VR_MELEE_JUMP_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_classtype = ad_CT_AMMOSHELLS;
	QSETF(G->self, fld::ad_classtype, 500353, G->ad_CT_AMMOSHELLS);
	// if (self.netname == "") self.netname = "box of shells";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500358, QSTR(68128, "box of shells"));
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500360, 257.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500362, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500364, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	QSETF(G->self, fld::ad_frame_override, 500366, 0.0f);
	// if (self.ad_frame_box == -1) {
	if (E(G->self)->ad_frame_box == -1.0f)
	{
		// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_A_LID;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETF(G->self, fld::spawnflags, 500376, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// self.ad_frame_box = 0;
		QSETF(G->self, fld::ad_frame_box, 500378, 0.0f);
	}
	// if (self.ad_progspawnlist > 0)
	if (E(G->self)->ad_progspawnlist > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		QSETF(G->self, fld::spawnflags, 500387, t0);
	}
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2052
void ad_item_spikes ()
{
	QCPP_ENTERF(10546, 1);
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_nails1.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500403, QSTR(68129, "progs/ammo_nails1.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidlarge.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500408, QSTR(68125, "progs/ammo_lidlarge.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_NAILS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500413, G->MG3_BASE_HEALTH_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_nails0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500419, QSTR(68130, "progs/ammo_nails0.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidsmall.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500424, QSTR(68127, "progs/ammo_lidsmall.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_NAILS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500429, G->IID_ROCKETS_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_classtype = ad_CT_AMMONAILS;
	QSETF(G->self, fld::ad_classtype, 500435, G->ad_CT_AMMONAILS);
	// if (self.netname == "") self.netname = "box of nails";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500440, QSTR(68131, "box of nails"));
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500442, 320.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500444, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500446, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	QSETF(G->self, fld::ad_frame_override, 500448, 0.0f);
	// if (self.ad_frame_box == -1) {
	if (E(G->self)->ad_frame_box == -1.0f)
	{
		// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_A_LID;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETF(G->self, fld::spawnflags, 500458, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// self.ad_frame_box = 0;
		QSETF(G->self, fld::ad_frame_box, 500460, 0.0f);
	}
	// if (self.ad_progspawnlist > 0)
	if (E(G->self)->ad_progspawnlist > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		QSETF(G->self, fld::spawnflags, 500469, t0);
	}
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2118
void ad_item_rockets ()
{
	QCPP_ENTERF(10547, 1);
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_rockets1.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500485, QSTR(68132, "progs/ammo_rockets1.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_ROCKETS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500490, G->MOVETYPE_BOUNCE_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_rockets0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500496, QSTR(68133, "progs/ammo_rockets0.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_ROCKETS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500501, G->AID_LAVA_NAILS_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_AMMOROCKETS;
	QSETF(G->self, fld::ad_classtype, 500505, G->ad_CT_AMMOROCKETS);
	// if (self.netname == "") self.netname = "box of rockets";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500510, QSTR(68134, "box of rockets"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 500516, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500518, 320.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500520, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500522, G->TRUE_);
	// self.ad_frame_override = ad_TRUE;
	QSETF(G->self, fld::ad_frame_override, 500524, G->TRUE_);
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2170
void ad_item_cells ()
{
	QCPP_ENTERF(10548, 1);
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_battery1.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500540, QSTR(68135, "progs/ammo_battery1.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500545, G->IID_EMPATHY_SHIELDS_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_battery0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500551, QSTR(68136, "progs/ammo_battery0.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500556, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_AMMOCELLS;
	QSETF(G->self, fld::ad_classtype, 500560, G->ad_CT_AMMOCELLS);
	// if (self.netname == "") self.netname = "battery";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500565, QSTR(68137, "battery"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 500571, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500573, 258.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500575, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500577, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	QSETF(G->self, fld::ad_frame_override, 500579, 0.0f);
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2220
void ad_item_plasma ()
{
	QCPP_ENTERF(10549, 1);
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (world.model == "maps/ad_dm5.bsp") self.mdl = "progs/ammo_cells1.mdl";
		if (QCPP_SEQ(E(G->world)->model, QSTR(68138, "maps/ad_dm5.bsp")))
		{
			QSETI(G->self, fld::mdl, 500595, QSTR(68139, "progs/ammo_cells1.mdl"));
			// else if (self.mdl == "") self.mdl = "progs/ammo_cells1.mdl";
		}
		else if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500601, QSTR(68139, "progs/ammo_cells1.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500606, G->IID_EMPATHY_SHIELDS_);
		}
		// else {
		// if (world.model == "maps/ad_dm5.bsp") self.mdl = "progs/ammo_cells0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->world)->model, QSTR(68138, "maps/ad_dm5.bsp")))
		{
			QSETI(G->self, fld::mdl, 500612, QSTR(68140, "progs/ammo_cells0.mdl"));
			// else if (self.mdl == "") self.mdl = "progs/ammo_cells0.mdl";
		}
		else if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500618, QSTR(68140, "progs/ammo_cells0.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500623, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_AMMOCELLS;
	QSETF(G->self, fld::ad_classtype, 500627, G->ad_CT_AMMOCELLS);
	// if (self.netname == "") self.netname = "box of cells";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 500632, QSTR(68141, "box of cells"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 500638, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500640, 264.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500642, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500644, G->TRUE_);
	// self.ad_frame_override = ad_TRUE;
	QSETF(G->self, fld::ad_frame_override, 500646, G->TRUE_);
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2254
void ad_key_touchbindmsg ()
{
	QCPP_ENTERF(10550, 6);
	// sound (self.enemy, ad_CHAN_VOICE, ad_SOUND_TALK, 1, ad_ATTN_NORM);
	F(OFS_PARM0) = QF(E(G->self)->enemy);
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = G->ad_SOUND_TALK;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(500655, 5, qct::sound);
	// ad_centerprint(self.enemy, "Press 'i' Key to open Inventory\nTo see what \bArcane keys\b you have!\n");
	F(OFS_PARM0) = QF(E(G->self)->enemy);
	I(OFS_PARM1) = QSTR(68142, "Press 'i' Key to open Inventory\nTo see what ........... you ...");
	QCPP_CALL(500658, 2, qct::ad_centerprint);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2261
float ad_key_pickupcondition (int ad_keyplayer, int ad_keyitem)
{
	QCPP_ENTERF(10551, 3);
	// if (ad_keyitem.ad_classtype == ad_CT_CUSTOMKEY) {
	if (E(ad_keyitem)->ad_classtype == G->ad_CT_CUSTOMKEY)
	{
		// if (ad_keyplayer.ad_moditems & ad_keyitem.ad_moditems) return ad_TRUE;
		if ((float)((int)E(ad_keyplayer)->ad_moditems & (int)E(ad_keyitem)->ad_moditems) != 0.0f)
		{
			return QRET(G->TRUE_);
		}
		// else return ad_FALSE;
		return QRET(0.0f);
	}
	// if ( ad_keyplayer.items & ad_keyitem.items ) return ad_TRUE;
	if ((float)((int)E(ad_keyplayer)->items & (int)E(ad_keyitem)->items) != 0.0f)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_items.qc:2275
void ad_key_touch ()
{
	QCPP_ENTERF(10552, 3);
	float t0, t1;
	// if (ad_key_pickupcondition(other, self)) return;
	t0 = qc::ad_key_pickupcondition(G->other, G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// if (self.ad_moditems > 0) {
	if (E(G->self)->ad_moditems > 0.0f)
	{
		// other.ad_moditems = other.ad_moditems | self.ad_moditems;
		t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
		QSETF(G->other, fld::ad_moditems, 500710, t0);
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// other.ad_ckeyname1 = self.netname;
			QSETI(G->other, fld::ad_ckeyname1, 500717, E(G->self)->netname);
			// other.ad_ckeyskin1 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin1, 500720));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else if (self.ad_moditems & ad_IT_CKEY2) {
		}
		else if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// other.ad_ckeyname2 = self.netname;
			QSETI(G->other, fld::ad_ckeyname2, 500728, E(G->self)->netname);
			// other.ad_ckeyskin2 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin2, 500731));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else if (self.ad_moditems & ad_IT_CKEY3) {
		}
		else if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// other.ad_ckeyname3 = self.netname;
			QSETI(G->other, fld::ad_ckeyname3, 500739, E(G->self)->netname);
			// other.ad_ckeyskin3 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin3, 500742));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else {
			// other.ad_ckeyname4 = self.netname;
		}
		else
		{
			QSETI(G->other, fld::ad_ckeyname4, 500746, E(G->self)->netname);
			// other.ad_ckeyskin4 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin4, 500749));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else other.items = other.items | self.items;
		}
	}
	else
	{
		t0 = (float)((int)E(G->other)->items | (int)E(G->self)->items);
		t1 = QF(QCPP_ADDRESS(G->other, fld::items, 500755));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (coop > 0 && self.ad_respawn_time > 0) {
	}
	t0 = G->coop > 0.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_respawn_time > 0.0f;
	}
	if (t0 && t1)
	{
		// self.ad_respawn_time = ad_RESPAWN_COOP;
		QSETF(G->self, fld::ad_respawn_time, 500763, G->AID_LAVA_NAILS_);
		// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
		t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 500767));
		QCPP_STOREP(QI(t1), QI((float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
	}
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// if (coop > 0) self.target = "";
	if (G->coop > 0.0f)
	{
		QSETI(G->self, fld::target, 500779, QSTR(53425, ""));
	}
	// if (self.ad_moditems > 0 && other.ad_ckeyhint == ad_FALSE) {
	if (E(G->self)->ad_moditems > 0.0f && E(G->other)->ad_ckeyhint == G->cVR_OffHand)
	{
		// self.enemy = other;  // Store for later
		QSETI(G->self, fld::enemy, 500788, G->other);
		// if (self.ad_ckeyhint == ad_TRUE) other.ad_ckeyhint = ad_TRUE;
		if (E(G->self)->ad_ckeyhint == G->TRUE_)
		{
			QSETF(G->other, fld::ad_ckeyhint, 500793, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// other.ad_ckeyhint = ad_TRUE; // Only works once
		QSETF(G->other, fld::ad_ckeyhint, 500796, G->TRUE_);
		// self.think = ad_key_touchbindmsg;
		QSETI(G->self, fld::think, 500798, G->ad_key_touchbindmsg);
		// self.nextthink = time + 3;
		QSETF(G->self, fld::nextthink, 500801, G->time + 3.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2346
void ad_key_setup ()
{
	QCPP_ENTERF(10553, 3);
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// if (self.worldtype == 1) self.noise = "misc/runekey.wav";
		if (E(G->self)->worldtype == 1.0f)
		{
			QSETI(G->self, fld::noise, 500810, QSTR(53968, "misc/runekey.wav"));
			// else if (self.worldtype == 2) self.noise = "misc/basekey.wav";
		}
		else if (E(G->self)->worldtype == 2.0f)
		{
			QSETI(G->self, fld::noise, 500816, QSTR(53969, "misc/basekey.wav"));
			// else self.noise = "misc/medkey.wav";
		}
		else
		{
			QSETI(G->self, fld::noise, 500819, QSTR(53967, "misc/medkey.wav"));
			// precache_sound (self.noise);
		}
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_touch2 = ad_key_touch;
	QSETI(G->self, fld::ad_touch2, 500823, G->ad_key_touch);
	// self.ad_classgroup = ad_CG_KEY;
	QSETF(G->self, fld::ad_classgroup, 500825, G->VR_GRENSHOT_KNOCK_MIN_);
	// self.ad_bbmins = ad_VEC_KEYS_MIN;
	QSETV3(G->self, fld::ad_bbmins, 500827, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 500829, G->VEC_HULL_MAX_);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_KEY;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 500834, G->VR_MELEE_TIPJUMP_);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2387
void ad_item_key1 ()
{
	QCPP_ENTERF(10554, 2);
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(E(G->self)->worldtype))
	{
		QSETF(G->self, fld::worldtype, 500842, E(G->world)->worldtype);
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.worldtype == 1) {
	if (E(G->self)->worldtype == 1.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_runic.mdl"; // progs/m_s_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500851, QSTR(68143, "progs/key_runic.mdl"));
		}
		// if (self.netname == "") self.netname = "silver runekey";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 500856, QSTR(53973, "silver runekey"));
		}
		// else if (self.worldtype == 2) {
	}
	else if (E(G->self)->worldtype == 2.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_base.mdl"; // progs/b_s_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500865, QSTR(68144, "progs/key_base.mdl"));
		}
		// if (self.netname == "") self.netname = "silver keycard";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 500870, QSTR(53975, "silver keycard"));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/key_medieval.mdl"; // progs/w_s_key.mdl
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500876, QSTR(68145, "progs/key_medieval.mdl"));
		}
		// if (self.netname == "") self.netname = "silver key";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 500881, QSTR(53971, "silver key"));
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.skin = 2;
	QSETF(G->self, fld::skin, 500885, 2.0f);
	// self.items = ad_IT_KEY1;
	QSETF(G->self, fld::items, 500887, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// self.ad_classtype = ad_CT_SILVERKEY;
	QSETF(G->self, fld::ad_classtype, 500889, G->ad_CT_SILVERKEY);
	// self.ad_part_active = ad_PARTICLE_STYLE_KEYSILVER;
	QSETF(G->self, fld::ad_part_active, 500891, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 500893, 520.0f);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 500895, glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2438
void ad_item_key2 ()
{
	QCPP_ENTERF(10555, 2);
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(E(G->self)->worldtype))
	{
		QSETF(G->self, fld::worldtype, 500902, E(G->world)->worldtype);
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.worldtype == 1) {
	if (E(G->self)->worldtype == 1.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_runic.mdl"; // progs/m_g_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500911, QSTR(68143, "progs/key_runic.mdl"));
		}
		// if (self.netname == "") self.netname = "gold runekey";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 500916, QSTR(53985, "gold runekey"));
		}
		// else if (self.worldtype == 2) {
	}
	else if (E(G->self)->worldtype == 2.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_base.mdl"; // progs/b_g_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500925, QSTR(68144, "progs/key_base.mdl"));
		}
		// if (self.netname == "") self.netname = "gold keycard";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 500930, QSTR(53987, "gold keycard"));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/key_medieval.mdl"; // progs/w_g_key.mdl
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 500936, QSTR(68145, "progs/key_medieval.mdl"));
		}
		// if (self.netname == "") self.netname = "gold key";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 500941, QSTR(53983, "gold key"));
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.skin = 6;
	QSETF(G->self, fld::skin, 500945, 6.0f);
	// self.items = ad_IT_KEY2;
	QSETF(G->self, fld::items, 500947, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// self.ad_classtype = ad_CT_GOLDKEY;
	QSETF(G->self, fld::ad_classtype, 500949, G->ad_CT_GOLDKEY);
	// self.ad_part_active = ad_PARTICLE_STYLE_KEYGOLD;
	QSETF(G->self, fld::ad_part_active, 500951, G->ad_PARTICLE_STYLE_KEYGOLD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 500953, 513.0f);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 500955, glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2495
void ad_item_keyx ()
{
	QCPP_ENTERF(10556, 2);
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(E(G->self)->worldtype))
	{
		QSETF(G->self, fld::worldtype, 500962, E(G->world)->worldtype);
	}
	// if (self.mdl == "") {
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		// dprint("\b[CUSTOM KEY]\b Missing model\n");
		QBUILTIN(qb::dprint, QSTR(68147, "............ Missing model\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		QSETF(G->self, fld::skin, 500981, E(G->self)->ad_exactskin);
	}
	// if (self.skin <= 0) self.skin = 0;
	if (E(G->self)->skin <= 0.0f)
	{
		QSETF(G->self, fld::skin, 500986, 0.0f);
	}
	// if (self.ad_ckeyhudskin == 0) self.ad_ckeyhudskin = self.skin;
	if (E(G->self)->ad_ckeyhudskin == 0.0f)
	{
		QSETF(G->self, fld::ad_ckeyhudskin, 500992, E(G->self)->skin);
	}
	// if (self.spawnflags & ad_ITEM_CKEY1) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY1;
		QSETF(G->self, fld::ad_moditems, 500998, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// if (self.netname == "") self.netname = "Arcane Key 1";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 501003, QSTR(68148, "Arcane Key 1"));
		}
		// self.ad_ckeyskin1 = self.ad_ckeyhudskin;
		QSETF(G->self, fld::ad_ckeyskin1, 501006, E(G->self)->ad_ckeyhudskin);
		// else if (self.spawnflags & ad_ITEM_CKEY2) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY2;
		QSETF(G->self, fld::ad_moditems, 501013, G->QVR_VRBITS0_HANDSTRACKED_);
		// if (self.netname == "") self.netname = "Arcane Key 2";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 501018, QSTR(68149, "Arcane Key 2"));
		}
		// else if (self.spawnflags & ad_ITEM_CKEY3) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY3;
		QSETF(G->self, fld::ad_moditems, 501025, G->FL_FORCEGRABBABLE_);
		// if (self.netname == "") self.netname = "Arcane Key 3";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 501030, QSTR(68150, "Arcane Key 3"));
		}
		// else if (self.spawnflags & ad_ITEM_CKEY4) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY4;
		QSETF(G->self, fld::ad_moditems, 501037, G->SPAWNFLAG_SF_SILENT_WAKEUP_);
		// if (self.netname == "") self.netname = "Arcane Key 4";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			QSETI(G->self, fld::netname, 501042, QSTR(68151, "Arcane Key 4"));
		}
		// else {
		// dprint("\b[CUSTOM KEY]\b Missing spawnflag key number!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(68152, "............ Missing spawnflag key number!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
		// self.ad_classtype = ad_CT_CUSTOMKEY;
	}
	QSETF(G->self, fld::ad_classtype, 501053, G->ad_CT_CUSTOMKEY);
	// self.items = ad_IT_KEY1 | ad_IT_KEY2;
	QSETF(G->self, fld::items, 501055, 393216.0f);
	// if (self.ad_message2 == "KEYGOLD") self.ad_part_active = ad_PARTICLE_STYLE_KEYGOLD;
	if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67537, "KEYGOLD")))
	{
		QSETF(G->self, fld::ad_part_active, 501060, G->ad_PARTICLE_STYLE_KEYGOLD);
		// else if (self.ad_message2 == "KEYSILVER") self.ad_part_active = ad_PARTICLE_STYLE_KEYSILVER;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67538, "KEYSILVER")))
	{
		QSETF(G->self, fld::ad_part_active, 501066, G->TOOCLOSE_CHARMER_DISTANCE_);
		// else if (self.ad_message2 == "KEYRED") self.ad_part_active = ad_PARTICLE_STYLE_KEYRED;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67539, "KEYRED")))
	{
		QSETF(G->self, fld::ad_part_active, 501072, G->ad_PARTICLE_STYLE_KEYRED);
		// else if (self.ad_message2 == "KEYGREEN") self.ad_part_active = ad_PARTICLE_STYLE_KEYGREEN;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67540, "KEYGREEN")))
	{
		QSETF(G->self, fld::ad_part_active, 501078, G->ad_PARTICLE_STYLE_KEYGREEN);
		// else if (self.ad_message2 == "KEYPURPLE") self.ad_part_active = ad_PARTICLE_STYLE_KEYPURPLE;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67541, "KEYPURPLE")))
	{
		QSETF(G->self, fld::ad_part_active, 501084, G->VR_HANDGUARD_MAIN_);
		// else if (self.ad_message2 == "KEYWHITE") self.ad_part_active = ad_PARTICLE_STYLE_KEYWHITE;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67542, "KEYWHITE")))
	{
		QSETF(G->self, fld::ad_part_active, 501090, G->ad_PARTICLE_STYLE_KEYWHITE);
		// else self.ad_part_active = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_part_active, 501093, 0.0f);
		// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_CENTER;
	}
	QSETF(G->self, fld::ad_respawn_style, 501095, 576.0f);
	// if (!self.ad_respawn_ofs) self.ad_respawn_ofs = '0 0 20';
	if (qvnot(E(G->self)->ad_respawn_ofs))
	{
		QSETV3(G->self, fld::ad_respawn_ofs, 501100, glm::vec3(0.0f, 0.0f, 20.0f));
	}
	// self.ad_message2 = "";
	QSETI(G->self, fld::ad_message2, 501102, QSTR(53425, ""));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2589
void ad_item_custom_touch ()
{
	QCPP_ENTERF(10557, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_part_style > 0 && !(self.spawnflags & ad_ITEM_NOEFFECTS))
	t0 = QI(E(G->self)->ad_part_style > 0.0f);
	if (t0)
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (QF(t0) && t1)
	{
		// ad_misc_particle_burst_use();
		qc::ad_misc_particle_burst_use();
	}
	// if (self.ad_bodyfadeaway == ad_TRUE) {
	if (E(G->self)->ad_bodyfadeaway == G->TRUE_)
	{
		// self.use = self.touch = ad_SUB_Null;
		QSETI(G->self, fld::touch, 501145, G->ad_SUB_Null);
		QSETI(G->self, fld::use, 501147, G->ad_SUB_Null);
		// self.think = ad_model_fade;
		QSETI(G->self, fld::think, 501149, G->ad_model_fade);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 501152, G->time + 0.100000001f);
		// self.ltime = self.nextthink;
		QSETF(G->self, fld::ltime, 501155, E(G->self)->nextthink);
		// self.wait = self.delay = 0;
		QSETF(G->self, fld::delay, 501157, 0.0f);
		QSETF(G->self, fld::wait, 501159, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2628
void ad_item_custom ()
{
	QCPP_ENTERF(10558, 3);
	int t0;
	// if (self.mdl == "") self.mdl = ad_MODEL_BROKEN;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501168, G->ad_MODEL_BROKEN);
	}
	// if (self.noise == "") self.noise = ad_AMMO_PICKUP;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501173, G->ad_AMMO_PICKUP);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_CUSTOMITEM;
	QSETF(G->self, fld::ad_classtype, 501179, G->ad_CT_CUSTOMITEM);
	// self.ad_classgroup = ad_CG_KEY;
	QSETF(G->self, fld::ad_classgroup, 501181, G->VR_GRENSHOT_KNOCK_MIN_);
	// if (self.netname == "") self.netname = "Custom Item";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501186, QSTR(68153, "Custom Item"));
	}
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_KEY;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 501191, G->VR_MELEE_TIPJUMP_);
	}
	// if (self.ad_part_active == ad_TRUE) ad_misc_particle_burst_setup();
	if (E(G->self)->ad_part_active == G->TRUE_)
	{
		qc::ad_misc_particle_burst_setup();
	}
	// self.ad_part_active = 0; // Must clear this afterward
	QSETF(G->self, fld::ad_part_active, 501197, 0.0f);
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 501205, F(OFS_RETURN));
	}
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		QSETF(G->self, fld::skin, 501211, E(G->self)->ad_exactskin);
		// else if (self.ad_randomskin > 1) self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else if (E(G->self)->ad_randomskin > 1.0f)
	{
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (E(G->self)->ad_randomskin + -1.0f));
		QSETF(G->self, fld::skin, 501222, F(OFS_RETURN));
	}
	// if (self.skin < 0) self.skin = 0; // Double check no negatives
	if (E(G->self)->skin < 0.0f)
	{
		QSETF(G->self, fld::skin, 501227, 0.0f);
	}
	// self.ad_touch2 = ad_item_custom_touch;
	QSETI(G->self, fld::ad_touch2, 501229, G->ad_item_custom_touch);
	// if (ad_CheckZeroVector(self.pos1)) self.ad_bbmins = ad_VEC_KEYS_MIN;
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::ad_bbmins, 501235, G->VEC_HULL_MIN_);
		// else self.ad_bbmins = self.pos1;
	}
	else
	{
		QSETV3(G->self, fld::ad_bbmins, 501239, E(G->self)->pos1);
		// if (ad_CheckZeroVector(self.pos2)) self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	}
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::ad_bbmaxs, 501245, G->VEC_HULL_MAX_);
		// else self.ad_bbmaxs = self.pos2;
	}
	else
	{
		QSETV3(G->self, fld::ad_bbmaxs, 501249, E(G->self)->pos2);
		// ad_item_start();
	}
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2691
float ad_sigil_pickupcondition (int ad_sigilitem)
{
	QCPP_ENTERF(10559, 2);
	bool t0;
	// if (ad_query_configflag(ad_sigilitem.ad_customkey)) return ad_TRUE;
	t0 = qc::ad_query_configflag(E(ad_sigilitem)->ad_customkey) != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_items.qc:2698
void ad_sigil_touch ()
{
	QCPP_ENTERF(10560, 2);
	float t0;
	// if (ad_sigil_pickupcondition(self)) return;
	t0 = qc::ad_sigil_pickupcondition(G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_centerprint3( other, "You got ", self.netname, "!");
	qc::ad_centerprint3(G->other, QSTR(53995, "You got "), QI(QF(E(G->self)->netname)), QSTR(55954, "!"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_update_configflag(self.ad_customkey, ad_TRUE);
	qc::ad_update_configflag(E(G->self)->ad_customkey, G->TRUE_);
	// if (ad_ext_dppart) pointparticles(particleeffectnum(ad_DPP_SIGILPICKUP), self.origin, '0 0 0', 1);
	if (G->ad_ext_dppart != 0.0f)
	{
		QBUILTIN(qb::particleeffectnum, G->ad_DPP_SIGILPICKUP);
		QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
	}
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2730
void ad_item_sigil ()
{
	QCPP_ENTERF(10561, 2);
	// if (!self.spawnflags) {
	if (!QI(E(G->self)->spawnflags))
	{
		// dprint("\b[SIGIL]\b No Rune type selected!?!\n");
		QBUILTIN(qb::dprint, QSTR(68154, "....... No Rune type selected!?!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_SVR_RUNE_KEY1) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune1.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 501318, QSTR(68155, "progs/key_rune1.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY1;
		QSETF(G->self, fld::ad_customkey, 501320, G->TRUE_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY2) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune2.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 501330, QSTR(68156, "progs/key_rune2.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY2;
		QSETF(G->self, fld::ad_customkey, 501332, G->VR_ATT_DAGGER_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY3) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune3.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 501342, QSTR(68157, "progs/key_rune3.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY3;
		QSETF(G->self, fld::ad_customkey, 501344, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY4) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune4.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
		{
			QSETI(G->self, fld::mdl, 501354, QSTR(68158, "progs/key_rune4.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY4;
		QSETF(G->self, fld::ad_customkey, 501356, G->FL_CLIENT_);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "misc/runekey.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501363, QSTR(53968, "misc/runekey.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_touch2 = ad_sigil_touch;
	QSETI(G->self, fld::ad_touch2, 501367, G->ad_sigil_touch);
	// self.ad_classtype = ad_CT_RUNEKEY;
	QSETF(G->self, fld::ad_classtype, 501369, G->ad_CT_RUNEKEY);
	// self.ad_classgroup = ad_CG_RUNE;
	QSETF(G->self, fld::ad_classgroup, 501371, G->ad_CG_RUNE);
	// if (self.netname == "") self.netname = "The Rune";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501376, QSTR(68159, "The Rune"));
	}
	// self.ad_part_active = ad_PARTICLE_STYLE_SIGIL;
	QSETF(G->self, fld::ad_part_active, 501378, G->VR_SA_BEHIND_);
	// self.ad_bbmins = ad_VEC_KEYS_MIN;
	QSETV3(G->self, fld::ad_bbmins, 501380, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 501382, G->VEC_HULL_MAX_);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_RUNE;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 501387, G->VR_MELEE_TIPJUMP_);
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501389, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 501391, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2799
void ad_tomeofpower_touch ()
{
	QCPP_ENTERF(10562, 3);
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2819
void ad_item_artifact_tomeofpower ()
{
	QCPP_ENTERF(10563, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_tome.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501429, QSTR(68160, "progs/artifact_tome.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "misc/medkey.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501436, QSTR(53967, "misc/medkey.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_ARTTOME;
	QSETF(G->self, fld::ad_classtype, 501440, G->ad_CT_ARTTOME);
	// self.ad_classgroup = ad_CG_ARTIFACT;
	QSETF(G->self, fld::ad_classgroup, 501442, G->VR_BUZZ_FLING_);
	// self.ad_moditems = 0;
	QSETF(G->self, fld::ad_moditems, 501444, 0.0f);
	// if (self.netname == "") self.netname = "Tome of Power";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501449, QSTR(68161, "Tome of Power"));
	}
	// self.ad_touch2 = ad_tomeofpower_touch;
	QSETI(G->self, fld::ad_touch2, 501451, G->ad_tomeofpower_touch);
	// self.ad_bbmins = ad_VEC_POWR_MIN;
	QSETV3(G->self, fld::ad_bbmins, 501453, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_POWR_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 501455, G->VEC_HULL_MAX_);
	// self.ad_part_active = ad_PARTICLE_STYLE_TOMEOFP;
	QSETF(G->self, fld::ad_part_active, 501457, G->VR_GRENSHOT_KNOCK_MIN_);
	// ad_item_start();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2847
void ad_artifact_touch ()
{
	QCPP_ENTERF(10564, 3);
	float t0;
	// if (self.ad_classtype == ad_CT_ARTINVS) {
	if (E(G->self)->ad_classtype == G->ad_CT_ARTINVS)
	{
		// other.ad_invisible_time = 1;
		QSETF(G->other, fld::ad_invisible_time, 501464, 1.0f);
		// if (self.cnt < 0) other.ad_invisible_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_invisible_finished, 501469, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_invisible_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_invisible_finished, 501474, G->time + E(G->self)->cnt);
			// other.ad_invisible_sound = time + 1;
		}
		QSETF(G->other, fld::ad_invisible_sound, 501477, G->time + 1.0f);
		// else if (self.ad_classtype == ad_CT_ARTPENT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTPENT)
	{
		// other.ad_invincible_time = 1;
		QSETF(G->other, fld::ad_invincible_time, 501483, 1.0f);
		// if (self.cnt < 0) other.ad_invincible_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_invincible_finished, 501488, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_invincible_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_invincible_finished, 501493, G->time + E(G->self)->cnt);
			// ad_ResetDebuffSystem(other);
		}
		qc::ad_ResetDebuffSystem(G->other);
		// else if (self.ad_classtype == ad_CT_ARTSUIT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTSUIT)
	{
		// other.ad_rad_time = 1;
		QSETF(G->other, fld::ad_rad_time, 501501, 1.0f);
		// if (self.cnt < 0) other.ad_radsuit_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_radsuit_finished, 501506, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_radsuit_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_radsuit_finished, 501511, G->time + E(G->self)->cnt);
			// ad_ResetDebuffBurning(other);
		}
		qc::ad_ResetDebuffBurning(G->other);
		// ad_ResetDebuffPoisoned(other);
		qc::ad_ResetDebuffPoisoned(G->other);
		// else if (self.ad_classtype == ad_CT_ARTQUAD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTQUAD)
	{
		// if (other.ad_moditems & ad_IT_ARTPIERCE) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (other.ad_moditems & ad_IT_ARTSHARP) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// other.super_time = 1;
		QSETF(G->other, fld::super_time, 501531, 1.0f);
		// if (self.cnt < 0) other.super_damage_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::super_damage_finished, 501536, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.super_damage_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::super_damage_finished, 501541, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTSHARP) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTSHARP)
	{
		// if (other.ad_moditems & ad_IT_ARTPIERCE) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (other.items & ad_IT_QUAD) return;
		if ((float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// other.ad_sharpshoot_time = 1;
		QSETF(G->other, fld::ad_sharpshoot_time, 501557, 1.0f);
		// if (self.cnt < 0) other.ad_sharpshoot_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_sharpshoot_finished, 501562, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_sharpshoot_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_sharpshoot_finished, 501567, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTPIERCE) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTPIERCE)
	{
		// if (other.ad_moditems & ad_IT_ARTSHARP) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (other.items & ad_IT_QUAD) return;
		if ((float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// other.ad_nailpiercer_time = 1;
		QSETF(G->other, fld::ad_nailpiercer_time, 501583, 1.0f);
		// if (self.cnt < 0) other.ad_nailpiercer_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_nailpiercer_finished, 501588, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_nailpiercer_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_nailpiercer_finished, 501593, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTAIRTANK) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTAIRTANK)
	{
		// other.ad_airtank_time = 1;
		QSETF(G->other, fld::ad_airtank_time, 501599, 1.0f);
		// if (self.cnt < 0) other.ad_airtank_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_airtank_finished, 501604, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_airtank_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_airtank_finished, 501609, G->time + E(G->self)->cnt);
			// other.ad_airtank_sound = time + 2;
		}
		QSETF(G->other, fld::ad_airtank_sound, 501612, G->time + 2.0f);
		// if (self.spawnflags & ad_AIRTANK_SILENT) other.ad_airtank_silent = ad_TRUE;
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			QSETF(G->other, fld::ad_airtank_silent, 501618, G->TRUE_);
			// else other.ad_airtank_silent = ad_FALSE;
		}
		else
		{
			QSETF(G->other, fld::ad_airtank_silent, 501621, 0.0f);
			// other.ad_airtank_volume = self.volume;
		}
		QSETF(G->other, fld::ad_airtank_volume, 501624, E(G->self)->volume);
		// other.ad_airtank_outwater = self.distance;
		QSETF(G->other, fld::ad_airtank_outwater, 501627, E(G->self)->distance);
		// ad_ResetDebuffPoisoned(other);
		qc::ad_ResetDebuffPoisoned(G->other);
		// else if (self.ad_classtype == ad_CT_ARTLAVASHIELD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTLAVASHIELD)
	{
		// other.ad_lavashield_time = 1;
		QSETF(G->other, fld::ad_lavashield_time, 501635, 1.0f);
		// other.ad_lavashield_volume = self.volume;
		QSETF(G->other, fld::ad_lavashield_volume, 501638, E(G->self)->volume);
		// if (self.cnt < 0) other.ad_lavashield_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_lavashield_finished, 501643, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_lavashield_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_lavashield_finished, 501648, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTBLASTBELT) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTBLASTBELT)
	{
		// other.ad_blastbelt_time = 1;
		QSETF(G->other, fld::ad_blastbelt_time, 501654, 1.0f);
		// other.ad_blastbelt_volume = self.volume;
		QSETF(G->other, fld::ad_blastbelt_volume, 501657, E(G->self)->volume);
		// if (self.cnt < 0) other.ad_blastbelt_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_blastbelt_finished, 501662, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_blastbelt_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_blastbelt_finished, 501667, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTJUMPBOOTS) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTJUMPBOOTS)
	{
		// other.ad_jumpboots_time = 1;
		QSETF(G->other, fld::ad_jumpboots_time, 501673, 1.0f);
		// if (self.cnt < 0) other.ad_jumpboots_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_finished, 501678, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_jumpboots_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_finished, 501683, G->time + E(G->self)->cnt);
			// other.ad_jumpboots_airlvl = 0;
		}
		QSETF(G->other, fld::ad_jumpboots_airlvl, 501685, 0.0f);
		// if (self.count < 0) other.ad_jumpboots_airmax = -1;
		if (E(G->self)->count < 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_airmax, 501690, -1.0f);
			// else if (self.count > 0) other.ad_jumpboots_airmax = self.count;
		}
		else if (E(G->self)->count > 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_airmax, 501697, E(G->self)->count);
			// else other.ad_jumpboots_airmax = other.ad_jumpboots_airmax + 1;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_airmax, 501702, E(G->other)->ad_jumpboots_airmax + 1.0f);
			// if (other.ad_jumpboots_airmax > ad_ART_JUMPBOOTS_AIRMAX)
		}
		if (E(G->other)->ad_jumpboots_airmax > G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// other.ad_jumpboots_airmax = ad_ART_JUMPBOOTS_AIRMAX;
			QSETF(G->other, fld::ad_jumpboots_airmax, 501707, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// if (self.height > 0) other.ad_jumpboots_height = self.height;
		if (E(G->self)->height > 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_height, 501713, E(G->self)->height);
			// else other.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_height, 501716, G->ad_ART_JUMPHEIGHT);
			// if (self.distance > 0) other.ad_jumpboots_forward = self.distance;
		}
		if (E(G->self)->distance > 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_forward, 501722, E(G->self)->distance);
			// else other.ad_jumpboots_forward = 0;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_forward, 501725, 0.0f);
			// else return;
		}
	}
	else
	{
		QCPP_LEAVE(); return;
		// sprint (other, "You got the ");
	}
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// other.items = other.items | VR_AD_ArtifactItems(self);
	t0 = E(G->other)->items;
	t0 = (float)((int)t0 | (int)qc::VR_AD_ArtifactItems(G->self));
	QSETF(G->other, fld::items, 501754, t0);
	// other.ad_moditems = other.ad_moditems | self.ad_moditems;
	t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
	QSETF(G->other, fld::ad_moditems, 501759, t0);
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// ad_artifact_touchrandomizer();
	qc::ad_artifact_touchrandomizer();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2999
void ad_artifact_setup ()
{
	QCPP_ENTERF(10565, 11);
	int t0, t1;
	// self.ad_touch2 = ad_artifact_touch;
	QSETI(G->self, fld::ad_touch2, 501771, G->ad_artifact_touch);
	// self.ad_classgroup = ad_CG_ARTIFACT;
	QSETF(G->self, fld::ad_classgroup, 501773, G->VR_BUZZ_FLING_);
	// self.ad_bbmins = ad_VEC_POWR_MIN;
	QSETV3(G->self, fld::ad_bbmins, 501775, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_POWR_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 501777, G->VEC_HULL_MAX_);
	// if (self.cnt < 0) self.cnt = ad_POWERUP_VANIA;
	if (E(G->self)->cnt < 0.0f)
	{
		QSETF(G->self, fld::cnt, 501782, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// else if (self.cnt == 0) self.cnt = ad_POWERUP_TIMER;
	}
	else if (E(G->self)->cnt == 0.0f)
	{
		QSETF(G->self, fld::cnt, 501788, G->IID_LAVA_NAILGUN_);
	}
	// if (self.ad_exactskin < 1) self.ad_exactskin = 0;
	if (E(G->self)->ad_exactskin < 1.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 501793, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	t1 = QCPP_ADDRESS(G->self, fld::skin, 501796);
	QCPP_STOREP(t1, QI(E(G->self)->ad_exactskin));
	// if (self.ad_respawn_time == 0) {
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		// if (self.ad_classtype == ad_CT_ARTPENT || self.ad_classtype == ad_CT_ARTINVS)
		t0 = QI(E(G->self)->ad_classtype == G->ad_CT_ARTPENT);
		if (!t0)
		{
			t1 = QI(E(G->self)->ad_classtype == G->ad_CT_ARTINVS);
		}
		if (QF(t0) || QF(t1))
		{
			// self.ad_respawn_time = ad_RESPAWN_ARTIFACT2;
			QSETF(G->self, fld::ad_respawn_time, 501808, G->VR_GRENSHOT_KNOCK_MIN_);
			// else self.ad_respawn_time = ad_RESPAWN_ARTIFACT1;
		}
		else
		{
			QSETF(G->self, fld::ad_respawn_time, 501811, G->VR_MELEE_TIPJUMP_);
			// ad_item_start ();
		}
	}
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3050
void ad_item_artifact_envirosuit ()
{
	QCPP_ENTERF(10566, 1);
	// if (ad_artifact_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_artifact_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_envsuit.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501823, QSTR(68162, "progs/artifact_envsuit.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTSUIT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501830, G->ad_SOUND_ARTSUIT1);
	}
	// self.noise2 = ad_SOUND_EMPTY;  // not used (activation sound)
	QSETI(G->self, fld::noise2, 501832, G->ad_SOUND_EMPTY);
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTSUIT2));
	QSETI(G->self, fld::noise1, 501836, G->ad_SOUND_ARTSUIT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSUIT2);
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// if (self.netname == "") self.netname = "Environment Suit";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501845, QSTR(68163, "Environment Suit"));
	}
	// self.items = ad_IT_SUIT;
	QSETF(G->self, fld::items, 501847, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTSUIT;
	QSETF(G->self, fld::ad_classtype, 501849, G->ad_CT_ARTSUIT);
	// self.ad_part_active = ad_PARTICLE_STYLE_SUIT;
	QSETF(G->self, fld::ad_part_active, 501851, G->MAX_CHARMER_DISTANCE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501853, 514.0f);
	// self.ad_respawn_ofs = '0 0 28';
	QSETV3(G->self, fld::ad_respawn_ofs, 501855, glm::vec3(0.0f, 0.0f, 28.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3098
void ad_item_artifact_invisibility ()
{
	QCPP_ENTERF(10567, 1);
	// if (ad_artifact_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_artifact_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_invis.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501867, QSTR(68165, "progs/artifact_invis.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTINV1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501874, G->ad_SOUND_ARTINV1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTINV2));
	QSETI(G->self, fld::noise1, 501878, G->ad_SOUND_ARTINV2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTINV2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTINV3));
	QSETI(G->self, fld::noise2, 501882, G->ad_SOUND_ARTINV3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTINV3);
	// if (self.netname == "") self.netname = "Ring of Shadows";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501889, QSTR(54014, "Ring of Shadows"));
	}
	// self.items = ad_IT_INVISIBILITY;
	QSETF(G->self, fld::items, 501891, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTINVS;
	QSETF(G->self, fld::ad_classtype, 501893, G->ad_CT_ARTINVS);
	// self.ad_part_active = ad_PARTICLE_STYLE_SRING;
	QSETF(G->self, fld::ad_part_active, 501895, G->ad_PARTICLE_STYLE_SRING);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501897, 513.0f);
	// self.ad_respawn_ofs = '0 0 6';
	QSETV3(G->self, fld::ad_respawn_ofs, 501899, glm::vec3(0.0f, 0.0f, 6.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3146
void ad_item_artifact_invulnerability ()
{
	QCPP_ENTERF(10568, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_pent.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501907, QSTR(68166, "progs/artifact_pent.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTPENT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501914, G->ad_SOUND_ARTPENT1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTPENT2));
	QSETI(G->self, fld::noise1, 501918, G->ad_SOUND_ARTPENT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTPENT3));
	QSETI(G->self, fld::noise2, 501922, G->ad_SOUND_ARTPENT3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT3);
	// if (self.netname == "") self.netname = "Pentagram of Protection";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501929, QSTR(54005, "Pentagram of Protection"));
	}
	// self.items = ad_IT_INVULNERABILITY;
	QSETF(G->self, fld::items, 501931, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTPENT;
	QSETF(G->self, fld::ad_classtype, 501933, G->ad_CT_ARTPENT);
	// self.ad_part_active = ad_PARTICLE_STYLE_PENT;
	QSETF(G->self, fld::ad_part_active, 501935, G->ad_PARTICLE_STYLE_PENT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501937, 516.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 501939, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3190
void ad_item_artifact_super_damage ()
{
	QCPP_ENTERF(10569, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_quad.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501947, QSTR(68167, "progs/artifact_quad.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTQUAD1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501954, G->ad_SOUND_ARTQUAD1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTQUAD2));
	QSETI(G->self, fld::noise1, 501958, G->ad_SOUND_ARTQUAD2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTQUAD3));
	QSETI(G->self, fld::noise2, 501962, G->ad_SOUND_ARTQUAD3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD3);
	// if (self.netname == "") self.netname = "Quad Damage";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 501969, QSTR(54018, "Quad Damage"));
	}
	// self.items = ad_IT_QUAD;
	QSETF(G->self, fld::items, 501971, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTQUAD;
	QSETF(G->self, fld::ad_classtype, 501973, G->ad_CT_ARTQUAD);
	// self.ad_part_active = ad_PARTICLE_STYLE_QUAD;
	QSETF(G->self, fld::ad_part_active, 501975, G->ad_PARTICLE_STYLE_QUAD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501977, 520.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 501979, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3234
void ad_item_artifact_sharp_shooter ()
{
	QCPP_ENTERF(10570, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_sharp.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 501987, QSTR(68168, "progs/artifact_sharp.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTSHARP1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 501994, G->ad_SOUND_ARTSHARP1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTSHARP2));
	QSETI(G->self, fld::noise1, 501998, G->ad_SOUND_ARTSHARP2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTSHARP3));
	QSETI(G->self, fld::noise2, 502002, G->ad_SOUND_ARTSHARP3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP3);
	// if (self.netname == "") self.netname = "Sharp Shooter";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 502009, QSTR(68169, "Sharp Shooter"));
	}
	// self.items = ad_IT_QUAD;
	QSETF(G->self, fld::items, 502011, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_moditems = ad_IT_ARTSHARP;
	QSETF(G->self, fld::ad_moditems, 502013, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTSHARP;
	QSETF(G->self, fld::ad_classtype, 502015, G->ad_CT_ARTSHARP);
	// self.ad_part_active = ad_PARTICLE_STYLE_SHARP;
	QSETF(G->self, fld::ad_part_active, 502017, G->QVR_CFX_INTO_GUN_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502019, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 502021, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3277
void ad_item_artifact_nail_piercer ()
{
	QCPP_ENTERF(10571, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_piercer.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 502029, QSTR(68170, "progs/artifact_piercer.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTNAILP1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 502036, G->ad_SOUND_ARTNAILP1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTNAILP2));
	QSETI(G->self, fld::noise1, 502040, G->ad_SOUND_ARTNAILP2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTNAILP3));
	QSETI(G->self, fld::noise2, 502044, G->ad_SOUND_ARTNAILP3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP3);
	// if (self.netname == "") self.netname = "Nail Piercer";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 502051, QSTR(68171, "Nail Piercer"));
	}
	// self.items = ad_IT_QUAD;
	QSETF(G->self, fld::items, 502053, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_moditems = ad_IT_ARTPIERCE;
	QSETF(G->self, fld::ad_moditems, 502055, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTPIERCE;
	QSETF(G->self, fld::ad_classtype, 502057, G->ad_CT_ARTPIERCE);
	// self.ad_part_active = ad_PARTICLE_STYLE_PIERCE;
	QSETF(G->self, fld::ad_part_active, 502059, G->VR_THROW_MISSILE_SPEED_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502061, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 502063, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3325
void ad_item_artifact_airtank ()
{
	QCPP_ENTERF(10572, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_airtank.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 502071, QSTR(68172, "progs/artifact_airtank.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTAIRTANK1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 502078, G->ad_SOUND_ARTAIRTANK1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTAIRTANK2));
	QSETI(G->self, fld::noise1, 502082, G->ad_SOUND_ARTAIRTANK2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTAIRTANK3));
	QSETI(G->self, fld::noise2, 502086, G->ad_SOUND_ARTAIRTANK3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK3);
	// precache_sound ((self.noise3 = ad_SOUND_ARTAIRTANK3B));
	QSETI(G->self, fld::noise3, 502090, G->ad_SOUND_ARTAIRTANK3B);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK3B);
	// if (self.netname == "") self.netname = "Air Tank";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 502097, QSTR(68173, "Air Tank"));
	}
	// self.items = 0;
	QSETF(G->self, fld::items, 502099, 0.0f);
	// self.ad_moditems = ad_IT_ARTAIRTANK;
	QSETF(G->self, fld::ad_moditems, 502101, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// self.ad_classtype = ad_CT_ARTAIRTANK;
	QSETF(G->self, fld::ad_classtype, 502103, G->ad_CT_ARTAIRTANK);
	// self.ad_part_active = ad_PARTICLE_STYLE_AIRTANK;
	QSETF(G->self, fld::ad_part_active, 502105, G->ad_DEF_JUMPHEIGHT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502107, 520.0f);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 502109, glm::vec3(0.0f, 0.0f, 20.0f));
	// if (self.distance < 0) self.distance = 0;
	if (E(G->self)->distance < 0.0f)
	{
		QSETF(G->self, fld::distance, 502114, 0.0f);
		// else self.distance = 1;
	}
	else
	{
		QSETF(G->self, fld::distance, 502117, 1.0f);
		// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	}
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502122, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502127, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502133, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3358
void ad_item_artifact_wetsuit ()
{
	QCPP_ENTERF(10573, 5);
	// self.ad_exactskin = self.skin = 0;
	QSETF(G->self, fld::skin, 502137, 0.0f);
	QSETF(G->self, fld::ad_exactskin, 502139, 0.0f);
	// ad_item_artifact_airtank();
	qc::ad_item_artifact_airtank();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3390
void ad_item_artifact_lavashield ()
{
	QCPP_ENTERF(10574, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_lavashield.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 502147, QSTR(68174, "progs/artifact_lavashield.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTLSHIELD1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 502154, G->ad_SOUND_ARTLSHIELD1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTLSHIELD2));
	QSETI(G->self, fld::noise1, 502158, G->ad_SOUND_ARTLSHIELD2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTLSHIELD3));
	QSETI(G->self, fld::noise2, 502162, G->ad_SOUND_ARTLSHIELD3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD3);
	// if (self.netname == "") self.netname = "Aegis of Chthon";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 502169, QSTR(68175, "Aegis of Chthon"));
	}
	// self.items = 0;
	QSETF(G->self, fld::items, 502171, 0.0f);
	// self.ad_moditems = ad_IT_ARTLAVASHIELD;
	QSETF(G->self, fld::ad_moditems, 502173, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// self.ad_classtype = ad_CT_ARTLAVASHIELD;
	QSETF(G->self, fld::ad_classtype, 502175, G->ad_CT_ARTLAVASHIELD);
	// self.ad_part_active = ad_PARTICLE_STYLE_LAVASHIELD;
	QSETF(G->self, fld::ad_part_active, 502177, G->VR_WALLTORCH_KNOCK_SPEED_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502179, 516.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 502181, glm::vec3(0.0f, 0.0f, 16.0f));
	// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502186, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502191, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502197, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3442
void ad_item_artifact_blastbelt ()
{
	QCPP_ENTERF(10575, 1);
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_blastbelt.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 502205, QSTR(68176, "progs/artifact_blastbelt.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTBLASTBELT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 502212, G->ad_SOUND_ARTBLASTBELT1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTBLASTBELT2));
	QSETI(G->self, fld::noise1, 502216, G->ad_SOUND_ARTBLASTBELT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTBLASTBELT3));
	QSETI(G->self, fld::noise2, 502220, G->ad_SOUND_ARTBLASTBELT3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT3);
	// if (self.netname == "") self.netname = "Blast Belt";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		QSETI(G->self, fld::netname, 502227, QSTR(68177, "Blast Belt"));
	}
	// self.items = 0;
	QSETF(G->self, fld::items, 502229, 0.0f);
	// self.ad_moditems = ad_IT_ARTBLASTBELT;
	QSETF(G->self, fld::ad_moditems, 502231, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTBLASTBELT;
	QSETF(G->self, fld::ad_classtype, 502233, G->ad_CT_ARTBLASTBELT);
	// self.ad_respawn_ofs = '0 0 8';
	QSETV3(G->self, fld::ad_respawn_ofs, 502235, glm::vec3(0.0f, 0.0f, 8.0f));
	// self.ad_part_active = ad_PARTICLE_STYLE_BLASTBELT;
	QSETF(G->self, fld::ad_part_active, 502237, G->ad_PARTICLE_STYLE_BLASTBELT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502239, 520.0f);
	// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502244, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502249, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502255, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3498
void ad_item_artifact_jumpboots ()
{
	QCPP_ENTERF(10576, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_jumpboots.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 502263, QSTR(68178, "progs/artifact_jumpboots.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise  = ad_SOUND_ARTJUMPBOOTS1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 502270, G->ad_SOUND_ARTJUMPBOOTS1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTJUMPBOOTS2));
	QSETI(G->self, fld::noise1, 502274, G->ad_SOUND_ARTJUMPBOOTS2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTJUMPBOOTS3A)); // First jump
	QSETI(G->self, fld::noise2, 502278, G->ad_SOUND_ARTJUMPBOOTS3A);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3A);
	// precache_sound ((self.noise3 = ad_SOUND_ARTJUMPBOOTS3B)); // Second
	QSETI(G->self, fld::noise3, 502282, G->ad_SOUND_ARTJUMPBOOTS3B);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3B);
	// precache_sound ((self.noise4 = ad_SOUND_ARTJUMPBOOTS3C)); // No more
	QSETI(G->self, fld::noise4, 502286, G->ad_SOUND_ARTJUMPBOOTS3C);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3C);
	// self.items = 0;
	QSETF(G->self, fld::items, 502290, 0.0f);
	// self.ad_moditems = ad_IT_ARTJUMPBOOTS;
	QSETF(G->self, fld::ad_moditems, 502292, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTJUMPBOOTS;
	QSETF(G->self, fld::ad_classtype, 502294, G->ad_CT_ARTJUMPBOOTS);
	// self.ad_part_active = ad_PARTICLE_STYLE_JUMPBOOTS;
	QSETF(G->self, fld::ad_part_active, 502296, G->ad_PARTICLE_STYLE_JUMPBOOTS);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502298, 513.0f);
	// self.ad_respawn_ofs = '0 0 10';
	QSETV3(G->self, fld::ad_respawn_ofs, 502300, glm::vec3(0.0f, 0.0f, 10.0f));
	// if (self.count < -1 || self.count > ad_ART_JUMPBOOTS_AIRMAX) self.count = 1;
	t0 = QI(E(G->self)->count < -1.0f);
	if (!t0)
	{
		t1 = E(G->self)->count > G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::count, 502309, 1.0f);
	}
	// if (self.count == 2) self.netname = "Jump Boots +2";
	switch (qcpp_case(E(G->self)->count))
	{
	case 2:
		QSETI(G->self, fld::netname, 502314, QSTR(68179, "Jump Boots +2"));
		// else if (self.count == 3) self.netname = "Jump Boots +3";
		break;
	case 3:
		QSETI(G->self, fld::netname, 502320, QSTR(68180, "Jump Boots +3"));
		// else if (self.count == 4) self.netname = "Jump Boots +4";
		break;
	case 4:
		QSETI(G->self, fld::netname, 502326, QSTR(68181, "Jump Boots +4"));
		// else self.netname = "Jump Boots";
		break;
	default:
		QSETI(G->self, fld::netname, 502329, QSTR(68182, "Jump Boots"));
		// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
		break;
	}
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502334, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502339, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502345, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3544
float ad_BackpackText (int ad_backent, int ad_backtext1, int ad_backtext2, float ad_backcomma)
{
	QCPP_ENTERF(10577, 2);
	// if (ad_backcomma > 0) sprint (ad_backent, ", ");
	if (ad_backcomma > 0.0f)
	{
		qc::sprint(ad_backent, QSTR(54021, ", "));
	}
	// if (ad_backtext1 != "") sprint (ad_backent, ad_backtext1);
	if (QI(QCPP_SNE(ad_backtext1, QSTR(53425, ""))))
	{
		qc::sprint(ad_backent, ad_backtext1);
	}
	// if (ad_backtext2 != "") sprint (ad_backent, ad_backtext2);
	if (QI(QCPP_SNE(ad_backtext2, QSTR(53425, ""))))
	{
		qc::sprint(ad_backent, ad_backtext2);
	}
	// return 1;
	return QRET(1.0f);
}

// ad/ad_items.qc:3553
void ad_BackpackTouch ()
{
	QCPP_ENTERF(10578, 2);
	float ad_pickupweapon, ad_acount, t0, t1;
	int ad_s;
	// if (VR_Run_RefusesEnt(self)) return; // QVR: Melee Only, its rounds left in it (vr_run_meleeonly.qc)
	t0 = qc::VR_Run_RefusesEnt(G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_acount = 0;
	ad_acount = 0.0f;
	// sprint (other, "You get ");
	qc::sprint(G->other, QSTR(54020, "You get "));
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// if (self.ad_moditems & ad_IT_UPGRADE_AXE && !(other.ad_moditems & ad_IT_UPGRADE_AXE)) {
		t0 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_UPGRADE_AXE;
			ad_pickupweapon = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502388, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "ShadowAxe", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68183, "ShadowAxe"), QSTR(53425, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			QSETF(G->other, fld::ad_moditems, 502398, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
			// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
		}
		// if (self.items & ad_IT_SHOTGUN && !(other.items & ad_IT_SHOTGUN)) {
		t0 = (float)((int)E(G->self)->items & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->items & (int)G->TRUE_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_SHOTGUN;
			ad_pickupweapon = G->TRUE_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502415, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "SG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68184, "SG"), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_UPGRADE_SSG && !(other.ad_moditems & ad_IT_UPGRADE_SSG)) {
		t0 = (float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_UPGRADE_SSG;
			ad_pickupweapon = G->VR_ATT_DAGGER_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502435, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "WidowMaker", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68185, "WidowMaker"), QSTR(53425, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			QSETF(G->other, fld::ad_moditems, 502445, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
			// ad_update_configflag(ad_SVR_UPDSSG, ad_TRUE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->TRUE_);
			// else if (self.items & ad_IT_SUPER_SHOTGUN && !(other.items & ad_IT_SUPER_SHOTGUN)) {
		}
		else
		{
			t0 = (float)((int)E(G->self)->items & (int)G->VR_ATT_DAGGER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = !(float)((int)E(G->other)->items & (int)G->VR_ATT_DAGGER_);
			}
			if (t0 && t1)
			{
				// ad_pickupweapon = ad_IT_SUPER_SHOTGUN;
				ad_pickupweapon = G->VR_ATT_DAGGER_;
				// other.items = other.items | ad_pickupweapon;
				QSETF(G->other, fld::items, 502463, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
				// ad_acount = ad_BackpackText(other, "SSG", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, QSTR(68186, "SSG"), QSTR(53425, ""), ad_acount);
			}
			// if (self.items & ad_IT_NAILGUN && !(other.items & ad_IT_NAILGUN)) {
		}
		t0 = (float)((int)E(G->self)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_NAILGUN;
			ad_pickupweapon = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502483, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "NG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68187, "NG"), QSTR(53425, ""), ad_acount);
		}
		// if (self.items & ad_IT_SUPER_NAILGUN && !(other.items & ad_IT_SUPER_NAILGUN)) {
		t0 = (float)((int)E(G->self)->items & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->items & (int)G->FL_CLIENT_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_SUPER_NAILGUN;
			ad_pickupweapon = G->FL_CLIENT_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502503, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "SNG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68188, "SNG"), QSTR(53425, ""), ad_acount);
		}
		// if (self.items & ad_IT_GRENADE_LAUNCHER && !(other.items & ad_IT_GRENADE_LAUNCHER)) {
		t0 = (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_GRENADE_LAUNCHER;
			ad_pickupweapon = G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502523, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "GL", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68189, "GL"), QSTR(53425, ""), ad_acount);
		}
		// if (self.items & ad_IT_ROCKET_LAUNCHER && !(other.items & ad_IT_ROCKET_LAUNCHER)) {
		t0 = (float)((int)E(G->self)->items & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->items & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_ROCKET_LAUNCHER;
			ad_pickupweapon = G->FL_MONSTER_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502543, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "RL", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68190, "RL"), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_UPGRADE_LG && !(other.ad_moditems & ad_IT_UPGRADE_LG)) {
		t0 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		}
		if (t0 && t1)
		{
			// ad_pickupweapon = ad_IT_UPGRADE_LG;
			ad_pickupweapon = G->QVR_VRBITS0_OFFHAND_RELOADING_;
			// other.items = other.items | ad_pickupweapon;
			QSETF(G->other, fld::items, 502563, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "PlasmaGun", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68191, "PlasmaGun"), QSTR(53425, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			QSETF(G->other, fld::ad_moditems, 502573, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
			// ad_update_configflag(ad_SVR_UPDLG, ad_TRUE);
			qc::ad_update_configflag(G->QVR_VRBITS0_HANDSTRACKED_, G->TRUE_);
			// else if (self.items & ad_IT_LIGHTNING && !(other.items & ad_IT_LIGHTNING)) {
		}
		else
		{
			t0 = (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = !(float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			}
			if (t0 && t1)
			{
				// ad_pickupweapon = ad_IT_LIGHTNING;
				ad_pickupweapon = G->QVR_VRBITS0_OFFHAND_RELOADING_;
				// other.items = other.items | ad_pickupweapon;
				QSETF(G->other, fld::items, 502591, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
				// ad_acount = ad_BackpackText(other, "LG", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, QSTR(68192, "LG"), QSTR(53425, ""), ad_acount);
			}
			// else {
			// if (self.items & ad_IT_LIGHTNING && self.ad_moditems & ad_IT_UPGRADE_LG)
		}
	}
	else
	{
		t0 = (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		}
		if (t0 && t1)
		{
			// self.netname = "Plasma Gun";
			QSETI(G->self, fld::netname, 502608, QSTR(68118, "Plasma Gun"));
			// else if (self.items & ad_IT_LIGHTNING) self.netname = "Thunderbolt";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502615, QSTR(54121, "Thunderbolt"));
			// else if (self.items & ad_IT_ROCKET_LAUNCHER) self.netname = "Rocket Launcher";
		}
		else if ((float)((int)E(G->self)->items & (int)G->FL_MONSTER_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502622, QSTR(54116, "Rocket Launcher"));
			// else if (self.items & ad_IT_GRENADE_LAUNCHER) self.netname = "Grenade Launcher";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502629, QSTR(54110, "Grenade Launcher"));
			// else if (self.items & ad_IT_SUPER_NAILGUN) self.netname = "Super Nailgun";
		}
		else if ((float)((int)E(G->self)->items & (int)G->FL_CLIENT_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502636, QSTR(54106, "Super Nailgun"));
			// else if (self.items & ad_IT_NAILGUN) self.netname = "Nailgun";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502643, QSTR(54102, "Nailgun"));
			// else if (self.items & ad_IT_SUPER_SHOTGUN && self.ad_moditems & ad_IT_UPGRADE_SSG)
		}
		else
		{
			t0 = (float)((int)E(G->self)->items & (int)G->VR_ATT_DAGGER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = (float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_);
			}
			if (t0 && t1)
			{
				// self.netname = "Widow Maker Shotgun";
				QSETI(G->self, fld::netname, 502654, QSTR(68193, "Widow Maker Shotgun"));
				// else if (self.items & ad_IT_SUPER_SHOTGUN) self.netname = "Double-barrelled Shotgun";
			}
			else if ((float)((int)E(G->self)->items & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QSETI(G->self, fld::netname, 502661, QSTR(54098, "Double-barrelled Shotgun"));
				// else if (self.items & ad_IT_SHOTGUN) self.netname = "Shotgun";
			}
			else if ((float)((int)E(G->self)->items & (int)G->TRUE_) != 0.0f)
			{
				QSETI(G->self, fld::netname, 502668, QSTR(54095, "Shotgun"));
				// else if (self.items & ad_IT_AXE && self.ad_moditems & ad_IT_UPGRADE_AXE)
			}
			else
			{
				t0 = (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				}
				if (t0 && t1)
				{
					// self.netname = "Shadow Axe";
					QSETI(G->self, fld::netname, 502679, QSTR(68115, "Shadow Axe"));
					// else if (self.items & ad_IT_AXE) self.netname = "Axe";
				}
				else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
				{
					QSETI(G->self, fld::netname, 502686, QSTR(54088, "Axe"));
					// else self.netname = "";
				}
				else
				{
					QSETI(G->self, fld::netname, 502689, QSTR(53425, ""));
					// if ((other.items & self.items) == 0 && self.netname != "") {
				}
			}
		}
		t1 = E(G->self)->items;
		t0 = (float)((int)E(G->other)->items & (int)t1) == 0.0f;
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(G->self)->netname, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// other.items = other.items | self.items;
			t0 = (float)((int)E(G->other)->items | (int)E(G->self)->items);
			QSETF(G->other, fld::items, 502703, t0);
			// other.ad_moditems = other.ad_moditems | self.ad_moditems;
			t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
			QSETF(G->other, fld::ad_moditems, 502708, t0);
			// ad_acount = ad_BackpackText(other, "the", self.netname, ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68194, "the"), QI(QF(E(G->self)->netname)), ad_acount);
		}
		// if (self.count > 0) {
	}
	if (E(G->self)->count > 0.0f)
	{
		// if (self.spawnflags & ad_BACKPACK_SHELLS) self.ammo_shells = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_shells, 502728, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_NAILS) self.ammo_nails = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_nails, 502739, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.ammo_rockets = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_rockets, 502750, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_CELLS) self.ammo_cells = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_cells, 502761, F(OFS_RETURN));
		}
		// if (self.armortype == 1) self.armorvalue = rint(1 + random()*self.count);
		if (E(G->self)->armortype == 1.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::armorvalue, 502771, F(OFS_RETURN));
		}
		// if (self.ammo_shells > 0) {
	}
	if (E(G->self)->ammo_shells > 0.0f)
	{
		// other.ammo_shells = other.ammo_shells + self.ammo_shells;
		t0 = E(G->other)->ammo_shells + E(G->self)->ammo_shells;
		QSETF(G->other, fld::ammo_shells, 502779, t0);
		// other.items = other.items | ad_IT_SHELLS;
		QSETF(G->other, fld::items, 502783, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// ad_s = ftos(self.ammo_shells);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_shells);
		// ad_acount = ad_BackpackText(other, ad_s, " shells", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54022, " shells"), ad_acount);
	}
	// if (self.ammo_nails > 0) {
	if (E(G->self)->ammo_nails > 0.0f)
	{
		// other.ammo_nails = other.ammo_nails + self.ammo_nails;
		t0 = E(G->other)->ammo_nails + E(G->self)->ammo_nails;
		QSETF(G->other, fld::ammo_nails, 502800, t0);
		// other.items = other.items | ad_IT_NAILS;
		QSETF(G->other, fld::items, 502804, (float)((int)E(G->other)->items | (int)G->FL_ONGROUND_));
		// ad_s = ftos(self.ammo_nails);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_nails);
		// ad_acount = ad_BackpackText(other, ad_s, " nails", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54023, " nails"), ad_acount);
	}
	// if (self.ammo_rockets > 0) {
	if (E(G->self)->ammo_rockets > 0.0f)
	{
		// other.ammo_rockets = other.ammo_rockets + self.ammo_rockets;
		t0 = E(G->other)->ammo_rockets + E(G->self)->ammo_rockets;
		QSETF(G->other, fld::ammo_rockets, 502821, t0);
		// other.items = other.items | ad_IT_ROCKETS;
		QSETF(G->other, fld::items, 502825, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// ad_s = ftos(self.ammo_rockets);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_rockets);
		// ad_acount = ad_BackpackText(other, ad_s, " rockets", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54024, " rockets"), ad_acount);
	}
	// if (self.ammo_cells > 0) {
	if (E(G->self)->ammo_cells > 0.0f)
	{
		// other.ammo_cells = other.ammo_cells + self.ammo_cells;
		t0 = E(G->other)->ammo_cells + E(G->self)->ammo_cells;
		QSETF(G->other, fld::ammo_cells, 502842, t0);
		// other.items = other.items | ad_IT_CELLS;
		QSETF(G->other, fld::items, 502846, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		// ad_s = ftos(self.ammo_cells);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_cells);
		// ad_acount = ad_BackpackText(other, ad_s, " cells", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54025, " cells"), ad_acount);
	}
	// if (self.armorvalue > 0 && deathmatch == 0) {
	t1 = G->deathmatch == 0.0f;
	if ((E(G->self)->armorvalue > 0.0f) && t1)
	{
		// if (coop > 0 && self.items & ad_IT_ALLARMOR) {
		t0 = G->coop > 0.0f;
		if (QI(t0))
		{
			t1 = (float)((int)E(G->self)->items & (int)G->ad_IT_ALLARMOR);
		}
		if (t0 && t1)
		{
			// if (other.armortype*other.armorvalue < self.armortype*self.armorvalue) {
			t0 = E(G->other)->armortype * E(G->other)->armorvalue;
			if (t0 < (E(G->self)->armortype * E(G->self)->armorvalue))
			{
				// other.armortype = self.armortype;
				QSETF(G->other, fld::armortype, 502877, E(G->self)->armortype);
				// other.armorvalue = self.armorvalue;
				QSETF(G->other, fld::armorvalue, 502880, E(G->self)->armorvalue);
				// other.items = other.items - (other.items & ad_IT_ALLARMOR);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->ad_IT_ALLARMOR);
				QSETF(G->other, fld::items, 502886, t0);
				// other.items = other.items + (self.items & ad_IT_ALLARMOR);
				t0 = E(G->other)->items + (float)((int)E(G->self)->items & (int)G->ad_IT_ALLARMOR);
				QSETF(G->other, fld::items, 502892, t0);
				// ad_acount = ad_BackpackText(other, "armor upgraded", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, QSTR(68195, "armor upgraded"), QSTR(53425, ""), ad_acount);
			}
			// else {
			// other.armorvalue = other.armorvalue + self.armorvalue;
		}
		else
		{
			t0 = E(G->other)->armorvalue + E(G->self)->armorvalue;
			QSETF(G->other, fld::armorvalue, 502904, t0);
			// if (self.armortype == ad_ARMOR_YEL_TYPE) {
			if (E(G->self)->armortype == G->VR_MELEE_POMMEL_SWORD_)
			{
				// if (other.items & ad_IT_ARMOR1 || other.armortype == 0) {
				t0 = (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
				t1 = t0 != 0.0f;
				if (!QI(t1))
				{
					t1 = E(G->other)->armortype == 0.0f;
				}
				if (t0 || t1)
				{
					// other.items = other.items - (other.items & ad_IT_ARMOR1);
					t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
					QSETF(G->other, fld::items, 502921, t0);
					// other.items = other.items | ad_IT_ARMOR2;
					QSETF(G->other, fld::items, 502925, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_HANDSTRACKED_));
					// other.armortype = ad_ARMOR_YEL_TYPE;
					QSETF(G->other, fld::armortype, 502927, G->VR_MELEE_POMMEL_SWORD_);
				}
				// else if (self.armortype == ad_ARMOR_RED_TYPE) {
			}
			else if (E(G->self)->armortype == G->VR_MELEE_RELOAD_DOWN_)
			{
				// other.items = other.items - (other.items & ad_IT_ARMOR1);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
				QSETF(G->other, fld::items, 502937, t0);
				// other.items = other.items - (other.items & ad_IT_ARMOR2);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_HANDSTRACKED_);
				QSETF(G->other, fld::items, 502943, t0);
				// other.items = other.items | ad_IT_ARMOR3;
				QSETF(G->other, fld::items, 502947, (float)((int)E(G->other)->items | (int)G->FL_FORCEGRABBABLE_));
				// other.armortype = ad_ARMOR_RED_TYPE;
				QSETF(G->other, fld::armortype, 502949, G->VR_MELEE_RELOAD_DOWN_);
				// else if (other.armortype == 0 ) {
			}
			else if (E(G->other)->armortype == 0.0f)
			{
				// other.items = other.items | ad_IT_ARMOR1;
				QSETF(G->other, fld::items, 502957, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
				// other.armortype = ad_ARMOR_GRN_TYPE;
				QSETF(G->other, fld::armortype, 502959, G->VR_BLADE_FROM_CLUB_);
			}
			// if (self.armorvalue > 0) {
			if (E(G->self)->armorvalue > 0.0f)
			{
				// ad_s = ftos(self.armorvalue);
				ad_s = QBUILTINI(qb::ftos, E(G->self)->armorvalue);
				// ad_acount = ad_BackpackText(other, ad_s, " armor shards", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(68196, " armor shards"), ad_acount);
			}
			// if (coop > 0) {
		}
	}
	if (G->coop > 0.0f)
	{
		// if (self.items & ad_IT_KEY1) {
		if ((float)((int)E(G->self)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			// other.items = other.items | ad_IT_KEY1;
			QSETF(G->other, fld::items, 502981, (float)((int)E(G->other)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
			// ad_acount = ad_BackpackText(other, "Silver Key", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68197, "Silver Key"), QSTR(53425, ""), ad_acount);
		}
		// if (self.items & ad_IT_KEY2) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_KEY2;
			QSETF(G->other, fld::items, 502995, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
			// ad_acount = ad_BackpackText(other, "Gold Key", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68198, "Gold Key"), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY1;
			QSETF(G->other, fld::ad_moditems, 503009, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
			// other.ad_ckeyname1 = self.ad_ckeyname1;
			QSETI(G->other, fld::ad_ckeyname1, 503012, E(G->self)->ad_ckeyname1);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname1, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname1)), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY2) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY2;
			QSETF(G->other, fld::ad_moditems, 503026, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_HANDSTRACKED_));
			// other.ad_ckeyname2 = self.ad_ckeyname2;
			QSETI(G->other, fld::ad_ckeyname2, 503029, E(G->self)->ad_ckeyname2);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname2, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname2)), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY3) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY3;
			QSETF(G->other, fld::ad_moditems, 503043, (float)((int)E(G->other)->ad_moditems | (int)G->FL_FORCEGRABBABLE_));
			// other.ad_ckeyname3 = self.ad_ckeyname3;
			QSETI(G->other, fld::ad_ckeyname3, 503046, E(G->self)->ad_ckeyname3);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname3, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname3)), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY4) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY4;
			QSETF(G->other, fld::ad_moditems, 503060, (float)((int)E(G->other)->ad_moditems | (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
			// other.ad_ckeyname4 = self.ad_ckeyname4;
			QSETI(G->other, fld::ad_ckeyname4, 503063, E(G->self)->ad_ckeyname4);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname4, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname4)), QSTR(53425, ""), ad_acount);
		}
		// if (coop > 0) {
	}
	if (G->coop > 0.0f)
	{
		// if (self.items & ad_IT_INVISIBILITY) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_INVISIBILITY;
			QSETF(G->other, fld::items, 503079, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			// ad_acount = ad_BackpackText(other, "InvRing", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68199, "InvRing"), QSTR(53425, ""), ad_acount);
			// other.ad_invisible_finished = self.ad_invisible_finished;
			QSETF(G->other, fld::ad_invisible_finished, 503088, E(G->self)->ad_invisible_finished);
			// other.ad_invisible_time = self.ad_invisible_time;
			QSETF(G->other, fld::ad_invisible_time, 503091, E(G->self)->ad_invisible_time);
			// other.ad_invisible_sound = self.ad_invisible_sound;
			QSETF(G->other, fld::ad_invisible_sound, 503094, E(G->self)->ad_invisible_sound);
		}
		// if (self.items & ad_IT_SUIT) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_SUIT;
			QSETF(G->other, fld::items, 503102, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "EnvSuit", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68200, "EnvSuit"), QSTR(53425, ""), ad_acount);
			// other.ad_radsuit_finished = self.ad_radsuit_finished;
			QSETF(G->other, fld::ad_radsuit_finished, 503111, E(G->self)->ad_radsuit_finished);
			// other.ad_rad_time = self.ad_rad_time;
			QSETF(G->other, fld::ad_rad_time, 503114, E(G->self)->ad_rad_time);
		}
		// if (self.items & ad_IT_QUAD) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_QUAD;
			QSETF(G->other, fld::items, 503122, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "QuadDam", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68201, "QuadDam"), QSTR(53425, ""), ad_acount);
			// other.super_damage_finished = self.super_damage_finished;
			QSETF(G->other, fld::super_damage_finished, 503131, E(G->self)->super_damage_finished);
			// other.super_time = self.super_time;
			QSETF(G->other, fld::super_time, 503134, E(G->self)->super_time);
			// other.ad_super_sound = self.ad_super_sound;
			QSETF(G->other, fld::ad_super_sound, 503137, E(G->self)->ad_super_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTSHARP) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTSHARP;
			QSETF(G->other, fld::ad_moditems, 503145, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "ShpShoot", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68202, "ShpShoot"), QSTR(53425, ""), ad_acount);
			// other.ad_sharpshoot_finished = self.ad_sharpshoot_finished;
			QSETF(G->other, fld::ad_sharpshoot_finished, 503154, E(G->self)->ad_sharpshoot_finished);
			// other.ad_sharpshoot_time = self.ad_sharpshoot_time;
			QSETF(G->other, fld::ad_sharpshoot_time, 503157, E(G->self)->ad_sharpshoot_time);
			// other.ad_sharpshooter_sound = self.ad_sharpshooter_sound;
			QSETF(G->other, fld::ad_sharpshooter_sound, 503160, E(G->self)->ad_sharpshooter_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTPIERCE) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTPIERCE;
			QSETF(G->other, fld::ad_moditems, 503168, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "Piercer", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68203, "Piercer"), QSTR(53425, ""), ad_acount);
			// other.ad_nailpiercer_finished = self.ad_nailpiercer_finished;
			QSETF(G->other, fld::ad_nailpiercer_finished, 503177, E(G->self)->ad_nailpiercer_finished);
			// other.ad_nailpiercer_time = self.ad_nailpiercer_time;
			QSETF(G->other, fld::ad_nailpiercer_time, 503180, E(G->self)->ad_nailpiercer_time);
			// other.ad_nailpiercer_sound = self.ad_nailpiercer_sound;
			QSETF(G->other, fld::ad_nailpiercer_sound, 503183, E(G->self)->ad_nailpiercer_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTAIRTANK;
			QSETF(G->other, fld::ad_moditems, 503191, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
			// ad_acount = ad_BackpackText(other, "AirTank", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68204, "AirTank"), QSTR(53425, ""), ad_acount);
			// other.ad_airtank_finished = self.ad_airtank_finished;
			QSETF(G->other, fld::ad_airtank_finished, 503200, E(G->self)->ad_airtank_finished);
			// other.ad_airtank_time = self.ad_airtank_time;
			QSETF(G->other, fld::ad_airtank_time, 503203, E(G->self)->ad_airtank_time);
			// other.ad_airtank_sound = self.ad_airtank_sound;
			QSETF(G->other, fld::ad_airtank_sound, 503206, E(G->self)->ad_airtank_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTJUMPBOOTS;
			QSETF(G->other, fld::ad_moditems, 503214, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
			// ad_acount = ad_BackpackText(other, "JumpBoots", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68205, "JumpBoots"), QSTR(53425, ""), ad_acount);
			// other.ad_jumpboots_finished = self.ad_jumpboots_finished;
			QSETF(G->other, fld::ad_jumpboots_finished, 503223, E(G->self)->ad_jumpboots_finished);
			// other.ad_jumpboots_time = self.ad_jumpboots_time;
			QSETF(G->other, fld::ad_jumpboots_time, 503226, E(G->self)->ad_jumpboots_time);
			// other.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl;
			QSETF(G->other, fld::ad_jumpboots_airlvl, 503229, E(G->self)->ad_jumpboots_airlvl);
			// other.ad_jumpboots_airmax = self.ad_jumpboots_airmax;
			QSETF(G->other, fld::ad_jumpboots_airmax, 503232, E(G->self)->ad_jumpboots_airmax);
		}
		// sprint (other, " from a backpack\n");
	}
	qc::sprint(G->other, QSTR(68206, " from a backpack\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other);
	// if (deathmatch) other.weapon = ad_W_BestWeapon(other);
	if (G->deathmatch != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->other);
		QSETF(G->other, fld::weapon, 503255, F(OFS_RETURN));
	}
	// ad_W_SetCurrentAmmo (other);
	qc::ad_W_SetCurrentAmmo(G->other);
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_AMMOITEMPACK) {
	if (E(G->self)->ad_classtype == G->ad_CT_AMMOITEMPACK)
	{
		// ad_item_finished();
		qc::ad_item_finished();
		// ad_check_item_respawn();
		qc::ad_check_item_respawn();
		// };
		QCPP_LEAVE(); return;
	}
	// else remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:3860
void ad_DropBackpack ()
{
	QCPP_ENTERF(10579, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_item;
	// if (self.ad_classtype != ad_CT_PLAYER) {
	if (E(G->self)->ad_classtype != G->AID_PLASMA_)
	{
		// if (!(self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells))
		t0 = E(G->self)->ammo_shells + E(G->self)->ammo_nails;
		t0 = t0 + E(G->self)->ammo_rockets;
		t1 = E(G->self)->ammo_cells;
		if (!QI(t0 + t1))
		{
			// return; // nothing in it
			QCPP_LEAVE(); return;
		}
		// ad_item = spawn();
	}
	ad_item = QBUILTINI(qb::spawn);
	// ad_item.ad_classtype = ad_CT_AMMODROPPACK;
	QSETF(ad_item, fld::ad_classtype, 503286, G->ad_CT_AMMODROPPACK);
	// ad_item.ad_classgroup = ad_CG_AMMOITEM;
	QSETF(ad_item, fld::ad_classgroup, 503288, G->MAX_CHARMER_DISTANCE_);
	// ad_item.classname = "item_backpack";
	QSETI(ad_item, fld::classname, 503290, QSTR(68207, "item_backpack"));
	// ad_item.origin = self.origin - '0 0 20';
	QSETV3(ad_item, fld::origin, 503294, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_item.noise = ad_AMMO_PICKUP;
	QSETI(ad_item, fld::noise, 503296, G->ad_AMMO_PICKUP);
	// if (self.ad_classtype == ad_CT_MONPYRO || self.ad_classtype == ad_CT_MONFUMIGATOR)
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONPYRO;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_classtype == G->ad_CT_MONFUMIGATOR;
	}
	if (t0 || t1)
	{
		// ad_item.armorvalue = floor(1 + (random() * self.ammo_shells));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(1.0f + (F(OFS_RETURN) * E(G->self)->ammo_shells));
		QSETF(ad_item, fld::armorvalue, 503310, F(OFS_RETURN));
		// else {
		// ad_item.ammo_shells = self.ammo_shells;
	}
	else
	{
		QSETF(ad_item, fld::ammo_shells, 503314, E(G->self)->ammo_shells);
		// ad_item.ammo_nails = self.ammo_nails;
		QSETF(ad_item, fld::ammo_nails, 503317, E(G->self)->ammo_nails);
		// ad_item.ammo_rockets = self.ammo_rockets;
		QSETF(ad_item, fld::ammo_rockets, 503320, E(G->self)->ammo_rockets);
		// ad_item.ammo_cells = self.ammo_cells;
		t1 = QF(QCPP_ADDRESS(ad_item, fld::ammo_cells, 503323));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ammo_cells));
		// ad_item.items = ad_item.ad_moditems = ad_item.ad_customkey = 0;
	}
	QSETF(ad_item, fld::ad_customkey, 503325, 0.0f);
	QSETF(ad_item, fld::ad_moditems, 503327, 0.0f);
	QSETF(ad_item, fld::items, 503329, 0.0f);
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (E(G->self)->ad_classtype == G->AID_PLASMA_)
	{
		// if (coop > 0) {
		if (G->coop > 0.0f)
		{
			// ad_item.items = self.items;
			QSETF(ad_item, fld::items, 503337, E(G->self)->items);
			// ad_item.ad_moditems = self.ad_moditems;
			QSETF(ad_item, fld::ad_moditems, 503340, E(G->self)->ad_moditems);
			// ad_item.ad_customkey = self.ad_customkey;
			QSETF(ad_item, fld::ad_customkey, 503343, E(G->self)->ad_customkey);
			// ad_item.armortype = self.armortype;
			QSETF(ad_item, fld::armortype, 503346, E(G->self)->armortype);
			// ad_item.armorvalue = self.armorvalue;
			QSETF(ad_item, fld::armorvalue, 503349, E(G->self)->armorvalue);
			// if (self.ad_moditems & ad_IT_CKEY1) ad_item.ad_ckeyname1 = self.ad_ckeyname1;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname1, 503356, E(G->self)->ad_ckeyname1);
			}
			// if (self.ad_moditems & ad_IT_CKEY2) ad_item.ad_ckeyname2 = self.ad_ckeyname2;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname2, 503363, E(G->self)->ad_ckeyname2);
			}
			// if (self.ad_moditems & ad_IT_CKEY3) ad_item.ad_ckeyname3 = self.ad_ckeyname3;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname3, 503370, E(G->self)->ad_ckeyname3);
			}
			// if (self.ad_moditems & ad_IT_CKEY4) ad_item.ad_ckeyname4 = self.ad_ckeyname4;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname4, 503377, E(G->self)->ad_ckeyname4);
			}
			// if (ad_coop_artifacts == ad_TRUE) {
			if (G->ad_coop_artifacts == G->TRUE_)
			{
				// if (self.items & ad_IT_INVISIBILITY) {
				if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
				{
					// ad_item.ad_invisible_finished = self.ad_invisible_finished;
					QSETF(ad_item, fld::ad_invisible_finished, 503386, E(G->self)->ad_invisible_finished);
					// ad_item.ad_invisible_time = self.ad_invisible_time;
					QSETF(ad_item, fld::ad_invisible_time, 503389, E(G->self)->ad_invisible_time);
					// ad_item.ad_invisible_sound = self.ad_invisible_sound;
					QSETF(ad_item, fld::ad_invisible_sound, 503392, E(G->self)->ad_invisible_sound);
				}
				// if (self.items & ad_IT_SUIT) {
				if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_radsuit_finished = self.ad_radsuit_finished;
					QSETF(ad_item, fld::ad_radsuit_finished, 503399, E(G->self)->ad_radsuit_finished);
					// ad_item.ad_rad_time = self.ad_rad_time;
					QSETF(ad_item, fld::ad_rad_time, 503402, E(G->self)->ad_rad_time);
				}
				// if (self.items & ad_IT_QUAD) {
				if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.super_damage_finished = self.super_damage_finished;
					QSETF(ad_item, fld::super_damage_finished, 503409, E(G->self)->super_damage_finished);
					// ad_item.super_time = self.super_time;
					QSETF(ad_item, fld::super_time, 503412, E(G->self)->super_time);
					// ad_item.ad_super_sound = self.ad_super_sound;
					QSETF(ad_item, fld::ad_super_sound, 503415, E(G->self)->ad_super_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTSHARP) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_sharpshoot_finished = self.ad_sharpshoot_finished;
					QSETF(ad_item, fld::ad_sharpshoot_finished, 503422, E(G->self)->ad_sharpshoot_finished);
					// ad_item.ad_sharpshoot_time = self.ad_sharpshoot_time;
					QSETF(ad_item, fld::ad_sharpshoot_time, 503425, E(G->self)->ad_sharpshoot_time);
					// ad_item.ad_sharpshooter_sound = self.ad_sharpshooter_sound;
					QSETF(ad_item, fld::ad_sharpshooter_sound, 503428, E(G->self)->ad_sharpshooter_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTPIERCE) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_nailpiercer_finished = self.ad_nailpiercer_finished;
					QSETF(ad_item, fld::ad_nailpiercer_finished, 503435, E(G->self)->ad_nailpiercer_finished);
					// ad_item.ad_nailpiercer_time = self.ad_nailpiercer_time;
					QSETF(ad_item, fld::ad_nailpiercer_time, 503438, E(G->self)->ad_nailpiercer_time);
					// ad_item.ad_nailpiercer_sound = self.ad_nailpiercer_sound;
					QSETF(ad_item, fld::ad_nailpiercer_sound, 503441, E(G->self)->ad_nailpiercer_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
				{
					// ad_item.ad_airtank_finished = self.ad_airtank_finished;
					QSETF(ad_item, fld::ad_airtank_finished, 503448, E(G->self)->ad_airtank_finished);
					// ad_item.ad_airtank_time = self.ad_airtank_time;
					QSETF(ad_item, fld::ad_airtank_time, 503451, E(G->self)->ad_airtank_time);
					// ad_item.ad_airtank_sound = self.ad_airtank_sound;
					QSETF(ad_item, fld::ad_airtank_sound, 503454, E(G->self)->ad_airtank_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
				{
					// ad_item.ad_jumpboots_finished = self.ad_jumpboots_finished;
					QSETF(ad_item, fld::ad_jumpboots_finished, 503461, E(G->self)->ad_jumpboots_finished);
					// ad_item.ad_jumpboots_time = self.ad_jumpboots_time;
					QSETF(ad_item, fld::ad_jumpboots_time, 503464, E(G->self)->ad_jumpboots_time);
					// ad_item.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl;
					QSETF(ad_item, fld::ad_jumpboots_airlvl, 503467, E(G->self)->ad_jumpboots_airlvl);
					// ad_item.ad_jumpboots_airmax = self.ad_jumpboots_airmax;
					QSETF(ad_item, fld::ad_jumpboots_airmax, 503470, E(G->self)->ad_jumpboots_airmax);
				}
				// else {
				// if (self.weapon == ad_IT_AXE && self.ad_moditems & ad_IT_UPGRADE_AXE)
			}
		}
		else
		{
			if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_ && (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
			{
				// ad_item.ad_moditems = ad_IT_UPGRADE_AXE;
				QSETF(ad_item, fld::ad_moditems, 503480, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				// else if (self.weapon == ad_IT_SUPER_SHOTGUN && self.ad_moditems & ad_IT_UPGRADE_SSG)
			}
			else
			{
				if (E(G->self)->weapon == G->VR_ATT_DAGGER_ && (float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_))
				{
					// ad_item.ad_moditems = ad_IT_UPGRADE_SSG;
					QSETF(ad_item, fld::ad_moditems, 503490, G->VR_ATT_DAGGER_);
					// else if (self.weapon == ad_IT_LIGHTNING && self.ad_moditems & ad_IT_UPGRADE_LG)
				}
				else
				{
					if (E(G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_ && (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
					{
						// ad_item.ad_moditems = ad_IT_UPGRADE_LG;
						QSETF(ad_item, fld::ad_moditems, 503500, G->QVR_VRBITS0_OFFHAND_RELOADING_);
					}
					// ad_item.items = self.weapon;
				}
			}
			QSETF(ad_item, fld::items, 503503, E(G->self)->weapon);
			// ad_item.velocity_z = 300;
		}
	}
	QSETF(ad_item, fld::velocity_z, 503505, 300.0f);
	// ad_item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity, 503510, -100.0f + t0);
	// ad_item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity_y, 503515, -100.0f + t0);
	// ad_item.flags = ad_FL_ITEM;
	QSETF(ad_item, fld::flags, 503517, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// ad_item.solid = ad_SOLID_TRIGGER;
	QSETF(ad_item, fld::solid, 503519, G->TRUE_);
	// ad_item.movetype = ad_MOVETYPE_TOSS;
	QSETF(ad_item, fld::movetype, 503521, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (ad_item, ad_MODEL_BACKPACK);
	QBUILTIN(qb::setmodel, ad_item, G->ad_MODEL_BACKPACK);
	// setsize (ad_item, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, ad_item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// ad_item.touch = ad_item_touch;
	QSETI(ad_item, fld::touch, 503530, G->ad_item_touch);
	// ad_item.ad_touch2 = ad_BackpackTouch;
	QSETI(ad_item, fld::ad_touch2, 503532, G->ad_BackpackTouch);
	// if (self.ad_classtype == ad_CT_MONDEFENDER) ad_item.skin = 1;
	if (E(G->self)->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		QSETF(ad_item, fld::skin, 503537, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYGRENADE) ad_item.skin = 1;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONARMYGRENADE)
	{
		QSETF(ad_item, fld::skin, 503543, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYPLASMA) ad_item.skin = 2;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONARMYPLASMA)
	{
		QSETF(ad_item, fld::skin, 503549, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONELIMATOR) ad_item.skin = 2;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		QSETF(ad_item, fld::skin, 503555, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONCENTURION) ad_item.skin = 2;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONCENTURION)
	{
		QSETF(ad_item, fld::skin, 503561, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYROCKET) ad_item.skin = 3;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONARMYROCKET)
	{
		QSETF(ad_item, fld::skin, 503567, 3.0f);
		// else if (self.ad_classtype == ad_CT_MONPYRO) ad_item.skin = 4;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONPYRO)
	{
		QSETF(ad_item, fld::skin, 503573, 4.0f);
		// else if (self.ad_classtype == ad_CT_MONFUMIGATOR) ad_item.skin = 5;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONFUMIGATOR)
	{
		QSETF(ad_item, fld::skin, 503579, 5.0f);
		// else if (self.ad_classtype == ad_CT_MONENFORCER) ad_item.skin = 7;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONENFORCER)
	{
		QSETF(ad_item, fld::skin, 503585, 7.0f);
	}
	// if (coop == 0) ad_item.ad_item_expired = time + 120;
	if (G->coop == 0.0f)
	{
		QSETF(ad_item, fld::ad_item_expired, 503590, G->time + 120.0f);
		// else ad_item.ad_item_expired = 0;
	}
	else
	{
		QSETF(ad_item, fld::ad_item_expired, 503593, 0.0f);
		// ad_item.ad_item_flrcheck = fabs(ad_item.mins_z) + 16;
	}
	t0 = qbi::fabs(E(ad_item)->mins.z) + 16.0f;
	QSETF(ad_item, fld::ad_item_flrcheck, 503598, t0);
	// ad_item.think = ad_item_thinkloop;  // Check floor
	QSETI(ad_item, fld::think, 503600, G->ad_item_thinkloop);
	// ad_item.nextthink = time + 0.3;  // Let backpack drop first
	QSETF(ad_item, fld::nextthink, 503603, G->time + 0.300000012f);
	// VR_AD_BackpackSetup(ad_item);
	qc::VR_AD_BackpackSetup(ad_item);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4041
void ad_item_backpack_setup ()
{
	QCPP_ENTERF(10580, 19);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.netname = "";
	QSETI(G->self, fld::netname, 503608, QSTR(53425, ""));
	// self.origin = self.origin + '0 0 12';
	QSETV3(G->self, fld::origin, 503612, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 12.0f));
	// self.frame = self.weapon = self.items = 0;
	QSETF(G->self, fld::items, 503614, 0.0f);
	QSETF(G->self, fld::weapon, 503616, 0.0f);
	QSETF(G->self, fld::frame, 503618, 0.0f);
	// self.ad_frame_override = self.ad_frame_box = 0;
	QSETF(G->self, fld::ad_frame_box, 503620, 0.0f);
	QSETF(G->self, fld::ad_frame_override, 503622, 0.0f);
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (E(G->self)->ammo_shells < 0.0f)
	{
		QSETF(G->self, fld::ammo_shells, 503627, 0.0f);
	}
	// if (self.ammo_nails < 0) self.ammo_nails = 0;
	if (E(G->self)->ammo_nails < 0.0f)
	{
		QSETF(G->self, fld::ammo_nails, 503632, 0.0f);
	}
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 503637, 0.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 503642, 0.0f);
	}
	// if (self.armorvalue < 0) self.armorvalue = 0;
	if (E(G->self)->armorvalue < 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 503647, 0.0f);
	}
	// if(self.ad_exactskin < 0 || self.ad_exactskin > 7) self.ad_exactskin = 0;
	t0 = QI(E(G->self)->ad_exactskin < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->ad_exactskin > 7.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::ad_exactskin, 503656, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	t1 = QF(QCPP_ADDRESS(G->self, fld::skin, 503659));
	QCPP_STOREP(QI(t1), QI(E(G->self)->ad_exactskin));
	// if (self.spawnflags & ad_BACKPACK_SHELLS) self.ammo_shells = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_shells, 503665, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_NAILS) self.ammo_nails = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_nails, 503671, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.ammo_rockets = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 503677, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_CELLS) self.ammo_cells = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 503683, -1.0f);
	}
	// if (self.armortype == 1) self.armorvalue = -1;
	if (E(G->self)->armortype == 1.0f)
	{
		QSETF(G->self, fld::armorvalue, 503688, -1.0f);
	}
	// if (self.ammo_shells < 0 || self.ammo_nails < 0 ||
	t0 = QI(E(G->self)->ammo_shells < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->ammo_nails < 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.ammo_rockets < 0 || self.ammo_cells < 0 ||
		t1 = E(G->self)->ammo_rockets < 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = E(G->self)->ammo_cells < 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.armorvalue < 0) {
		t1 = E(G->self)->armorvalue < 0.0f;
	}
	if (QF(t0) || t1)
	{
		// if (!self.count) self.count = 5;
		if (!QI(E(G->self)->count))
		{
			QSETF(G->self, fld::count, 503711, 5.0f);
		}
		// else self.count = 0;
	}
	else
	{
		QSETF(G->self, fld::count, 503714, 0.0f);
		// if (self.ammo_shells == 0 && self.ammo_nails == 0 &&
	}
	t0 = QI(E(G->self)->ammo_shells == 0.0f);
	if (t0)
	{
		t1 = E(G->self)->ammo_nails == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// self.ammo_rockets == 0 && self.ammo_cells == 0 &&
		t1 = E(G->self)->ammo_rockets == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(G->self)->ammo_cells == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// self.armorvalue == 0) {
		t1 = E(G->self)->armorvalue == 0.0f;
	}
	if (QF(t0) && t1)
	{
		// dprint("\b[BACKPACK]\b is empty, removing\n");
		QBUILTIN(qb::dprint, QSTR(68208, ".......... is empty, removing\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_item_start ();
	qc::ad_item_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4092
void ad_item_backpack ()
{
	QCPP_ENTERF(10581, 4);
	int t0;
	// self.mdl = ad_MODEL_BACKPACK;
	QSETI(G->self, fld::mdl, 503745, G->ad_MODEL_BACKPACK);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "items/backpack_ammo.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 503752, QSTR(68209, "items/backpack_ammo.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.flags = ad_FL_ITEM;
	QSETF(G->self, fld::flags, 503756, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// if (self.ad_classtype <= 0) self.ad_classtype = ad_CT_AMMOITEMPACK;
	if (E(G->self)->ad_classtype <= 0.0f)
	{
		QSETF(G->self, fld::ad_classtype, 503761, G->ad_CT_AMMOITEMPACK);
	}
	// self.ad_classgroup = ad_CG_AMMOITEM;
	QSETF(G->self, fld::ad_classgroup, 503763, G->MAX_CHARMER_DISTANCE_);
	// self.ad_bbmins = '-16 -16 -12';
	QSETV3(G->self, fld::ad_bbmins, 503765, glm::vec3(-16.0f, -16.0f, -12.0f));
	// self.ad_bbmaxs = '16 16 32';
	QSETV3(G->self, fld::ad_bbmaxs, 503767, glm::vec3(16.0f, 16.0f, 32.0f));
	// self.ad_part_active = ad_PARTICLE_STYLE_BACKPACK;
	QSETF(G->self, fld::ad_part_active, 503769, G->ad_PARTICLE_STYLE_BACKPACK);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_BACKPACK;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 503774, G->IID_LAVA_NAILGUN_);
	}
	// self.ad_respawn_ofs = '0 0 12';
	QSETV3(G->self, fld::ad_respawn_ofs, 503776, glm::vec3(0.0f, 0.0f, 12.0f));
	// self.ad_touch2 = ad_BackpackTouch;
	QSETI(G->self, fld::ad_touch2, 503778, G->ad_BackpackTouch);
	// if (self.ad_exactskin == 1) self.ad_respawn_style = ad_PARTICLE_BURST_GREEN;
	switch (qcpp_case(E(G->self)->ad_exactskin))
	{
	case 1:
		QSETF(G->self, fld::ad_respawn_style, 503783, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 2) self.ad_respawn_style = ad_PARTICLE_BURST_BLUE;
		break;
	case 2:
		QSETF(G->self, fld::ad_respawn_style, 503789, G->FL_CLIENT_);
		// else if (self.ad_exactskin == 3) self.ad_respawn_style = ad_PARTICLE_BURST_RED;
		break;
	case 3:
		QSETF(G->self, fld::ad_respawn_style, 503795, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.ad_exactskin == 4) self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW;
		break;
	case 4:
		QSETF(G->self, fld::ad_respawn_style, 503801, G->TRUE_);
		// else if (self.ad_exactskin == 5) self.ad_respawn_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 5:
		QSETF(G->self, fld::ad_respawn_style, 503807, G->VR_ATT_DAGGER_);
		// else self.ad_respawn_style = ad_PARTICLE_BURST_WHITE;
		break;
	default:
		QSETF(G->self, fld::ad_respawn_style, 503810, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_respawn_style = self.ad_respawn_style | ad_PARTICLE_BURST_CENTER;
		break;
	}
	QSETF(G->self, fld::ad_respawn_style, 503814, (float)((int)E(G->self)->ad_respawn_style | (int)G->FL_ONGROUND_));
	// self.think = ad_item_backpack_setup;
	QSETI(G->self, fld::think, 503816, G->ad_item_backpack_setup);
	// self.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 503821, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4126
void ad_item_backpack_armour ()
{
	QCPP_ENTERF(10582, 3);
	// if (self.noise == "") self.noise = "items/backpack_armour.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 503827, QSTR(68213, "items/backpack_armour.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_ARMORITEMPACK;
	QSETF(G->self, fld::ad_classtype, 503831, G->ad_CT_ARMORITEMPACK);
	// if (self.spawnflags & ad_BACKPACK_GRNTYPE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_GRN_TYPE; self.ad_exactskin = 1;
		QSETF(G->self, fld::armortype, 503837, G->VR_BLADE_FROM_CLUB_);
		QSETF(G->self, fld::ad_exactskin, 503839, 1.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMGRN;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503844, G->VR_GRAB_AMMO_POUCH_);
		}
		// else if (self.spawnflags & ad_BACKPACK_YELTYPE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_YEL_TYPE; self.ad_exactskin = 4;
		QSETF(G->self, fld::armortype, 503851, G->VR_MELEE_POMMEL_SWORD_);
		QSETF(G->self, fld::ad_exactskin, 503853, 4.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMYEL;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503858, G->IID_LAVA_NAILGUN_);
		}
		// else if (self.spawnflags & ad_BACKPACK_REDTYPE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_RED_TYPE; self.ad_exactskin = 3;
		QSETF(G->self, fld::armortype, 503865, G->VR_MELEE_RELOAD_DOWN_);
		QSETF(G->self, fld::ad_exactskin, 503867, 3.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMRED;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503872, G->MG3_DEMON_DEATH1_);
		}
		// else {
		// self.armortype = 0; self.ad_exactskin = 4;
	}
	else
	{
		QSETF(G->self, fld::armortype, 503875, 0.0f);
		QSETF(G->self, fld::ad_exactskin, 503877, 4.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMGRN;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503882, G->VR_GRAB_AMMO_POUCH_);
		}
		// if (self.spawnflags & ad_BACKPACK_SHELLS) self.spawnflags = self.spawnflags - ad_BACKPACK_SHELLS;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503890, E(G->self)->spawnflags - G->TRUE_);
	}
	// if (self.spawnflags & ad_BACKPACK_NAILS) self.spawnflags = self.spawnflags - ad_BACKPACK_NAILS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503898, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
	}
	// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.spawnflags = self.spawnflags - ad_BACKPACK_ROCKETS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503906, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.spawnflags & ad_BACKPACK_CELLS) self.spawnflags = self.spawnflags - ad_BACKPACK_CELLS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503914, E(G->self)->spawnflags - G->FL_CLIENT_);
	}
	// ad_item_backpack();
	qc::ad_item_backpack();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4163
void ad_DropHealthpack ()
{
	QCPP_ENTERF(10583, 2);
	float t0;
	int ad_item;
	// if (ad_healthcache <= 0) return;
	if (G->ad_healthcache <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_item = spawn();
	ad_item = QBUILTINI(qb::spawn);
	// ad_item.ad_classgroup = ad_CG_HEALTH;
	QSETF(ad_item, fld::ad_classgroup, 503923, G->VR_SHOVE_MINSPEED_);
	// ad_item.classname = "item_health";
	QSETI(ad_item, fld::classname, 503925, QSTR(54263, "item_health"));
	// ad_item.origin = self.origin - '0 0 20';
	QSETV3(ad_item, fld::origin, 503929, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_item.ad_skin_override = ad_FALSE;
	QSETF(ad_item, fld::ad_skin_override, 503931, 0.0f);
	// if (self.healamount == ad_HEAL_NORM) {
	if (E(G->self)->healamount == G->IID_ROCKETS_)
	{
		// ad_item.ad_classtype = ad_CT_HEALNORM;
		QSETF(ad_item, fld::ad_classtype, 503936, G->ad_CT_HEALNORM);
		// ad_item.healamount = floor((ad_HEAL_NORM/2) + (random()* ad_HEAL_NORM/2));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(12.5f + ((F(OFS_RETURN) * G->IID_ROCKETS_) / 2.0f));
		QSETF(ad_item, fld::healamount, 503943, F(OFS_RETURN));
		// ad_item.noise = ad_SOUND_HEAL25;
		QSETI(ad_item, fld::noise, 503945, G->ad_SOUND_HEAL25);
		// if (ad_item_skintype(ad_item) == ad_SKIN_MEDIEVAL)
		F(OFS_RETURN) = qc::ad_item_skintype(ad_item);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// ad_item.mdl = "progs/health_25.mdl";
			QSETI(ad_item, fld::mdl, 503951, QSTR(66918, "progs/health_25.mdl"));
			// else ad_item.mdl = "progs/health_25b.mdl";
		}
		else
		{
			QSETI(ad_item, fld::mdl, 503954, QSTR(66919, "progs/health_25b.mdl"));
			// else {
			// ad_item.ad_classtype = ad_CT_HEALROT;
		}
	}
	else
	{
		QSETF(ad_item, fld::ad_classtype, 503957, G->ad_CT_HEALROT);
		// ad_item.healamount = floor((ad_HEAL_ROT/2) + (random()* ad_HEAL_ROT/2));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(7.5f + ((F(OFS_RETURN) * G->VR_GRAB_AMMO_POUCH_) / 2.0f));
		QSETF(ad_item, fld::healamount, 503964, F(OFS_RETURN));
		// ad_item.noise = ad_SOUND_HEAL15;
		QSETI(ad_item, fld::noise, 503966, G->ad_SOUND_HEAL15);
		// if (ad_item_skintype(ad_item) == ad_SKIN_MEDIEVAL)
		F(OFS_RETURN) = qc::ad_item_skintype(ad_item);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// ad_item.mdl = "progs/health_15.mdl";
			QSETI(ad_item, fld::mdl, 503972, QSTR(66916, "progs/health_15.mdl"));
			// else ad_item.mdl = "progs/health_15b.mdl";
		}
		else
		{
			QSETI(ad_item, fld::mdl, 503975, QSTR(66917, "progs/health_15b.mdl"));
			// ad_item.velocity_z = 300;
		}
	}
	QSETF(ad_item, fld::velocity_z, 503977, 300.0f);
	// ad_item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity, 503982, -100.0f + t0);
	// ad_item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity_y, 503987, -100.0f + t0);
	// ad_item.flags = ad_FL_ITEM;
	QSETF(ad_item, fld::flags, 503989, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// ad_item.solid = ad_SOLID_TRIGGER;
	QSETF(ad_item, fld::solid, 503991, G->TRUE_);
	// ad_item.movetype = ad_MOVETYPE_TOSS;
	QSETF(ad_item, fld::movetype, 503993, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (ad_item, ad_item.mdl);
	QBUILTIN(qb::setmodel, ad_item, QF(E(ad_item)->mdl));
	// ad_item.ad_bbmins = ad_VEC_HEAL_MIN;
	QSETV3(ad_item, fld::ad_bbmins, 503998, G->ad_VEC_HEAL_MIN);
	// ad_item.ad_bbmaxs = ad_VEC_HEAL_MAX;
	QSETV3(ad_item, fld::ad_bbmaxs, 504000, G->ad_VEC_HEAL_MAX);
	// setsize(ad_item, ad_item.ad_bbmins, ad_item.ad_bbmaxs);
	QBUILTIN(qb::setsize, ad_item, E(ad_item)->ad_bbmins, E(ad_item)->ad_bbmaxs);
	// ad_item.touch = ad_item_touch;
	QSETI(ad_item, fld::touch, 504006, G->ad_item_touch);
	// ad_item.ad_touch2 = ad_health_touch;
	QSETI(ad_item, fld::ad_touch2, 504008, G->ad_health_touch);
	// ad_item.ad_respawn_time = 0;
	QSETF(ad_item, fld::ad_respawn_time, 504010, 0.0f);
	// ad_item.angles_y = rint(random()*359);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(ad_item, fld::angles_y, 504015, F(OFS_RETURN));
	// if (coop == 0) ad_item.ad_item_expired = time + 120;
	if (G->coop == 0.0f)
	{
		QSETF(ad_item, fld::ad_item_expired, 504020, G->time + 120.0f);
		// else ad_item.ad_item_expired = 0;
	}
	else
	{
		QSETF(ad_item, fld::ad_item_expired, 504023, 0.0f);
		// ad_item.ad_item_flrcheck = fabs(ad_item.mins_z) + 16;
	}
	t0 = qbi::fabs(E(ad_item)->mins.z) + 16.0f;
	QSETF(ad_item, fld::ad_item_flrcheck, 504028, t0);
	// ad_item.think = ad_item_thinkloop;  // Check floor
	QSETI(ad_item, fld::think, 504030, G->ad_item_thinkloop);
	// ad_item.nextthink = time + 0.3;  // Let item drop first
	QSETF(ad_item, fld::nextthink, 504033, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4239
void ad_CacheHealthpacks ()
{
	QCPP_ENTERF(10584, 2);
	// if (ad_healthcache) return;
	if (G->ad_healthcache != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_healthcache = ad_TRUE;
	G->ad_healthcache = G->TRUE_;
	// precache_model(ad_MODEL_HEAL15);
	QBUILTIN(qb::precache_model, G->ad_MODEL_HEAL15);
	// precache_model(ad_MODEL_HEAL15B);
	QBUILTIN(qb::precache_model, G->ad_MODEL_HEAL15B);
	// precache_sound(ad_SOUND_HEAL15);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_HEAL15);
	// precache_model(ad_MODEL_HEAL25);
	QBUILTIN(qb::precache_model, G->ad_MODEL_HEAL25);
	// precache_model(ad_MODEL_HEAL25B);
	QBUILTIN(qb::precache_model, G->ad_MODEL_HEAL25B);
	// precache_sound(ad_SOUND_HEAL25);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_HEAL25);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4262
void ad_weapon_hammer ()
{
	QCPP_ENTERF(10585, 1);
	// void() ad_weapon_hammer = { ad_weapon_upgrade_axe(); };
	QCPP_CALL(504053, 0, qct::ad_weapon_upgrade_axe);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4265
void ad_weapon_plasmagun ()
{
	QCPP_ENTERF(10586, 1);
	// void() ad_weapon_plasmagun = { ad_weapon_upgrade_lg(); };
	QCPP_CALL(504055, 0, qct::ad_weapon_upgrade_lg);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4268
void ad_weapon_bomb ()
{
	QCPP_ENTERF(10587, 2);
	// void() ad_weapon_bomb = { remove(self); }
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(504058, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4271
void ad_item_artifact_trinity ()
{
	QCPP_ENTERF(10588, 1);
	// void() ad_item_artifact_trinity = { ad_item_artifact_nail_piercer(); };
	QCPP_CALL(504060, 0, qct::ad_item_artifact_nail_piercer);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4274
void ad_item_artifact_cross ()
{
	QCPP_ENTERF(10589, 1);
	// void() ad_item_artifact_cross = { ad_item_artifact_blastbelt(); };
	QCPP_CALL(504062, 0, qct::ad_item_artifact_blastbelt);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_item_coopcheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_coopcheck ();
	QCPP_DONEG();
}
void ad_item_skintype ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_item_skintype (I(OFS_PARM0));
}
void ad_item_thinkloop ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_thinkloop ();
	QCPP_DONEG();
}
void ad_item_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_reset ();
	QCPP_DONEG();
}
void ad_item_debugcustomdl ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_debugcustomdl ();
	QCPP_DONEG();
}
void ad_item_finished ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_finished ();
	QCPP_DONEG();
}
void ad_item_respawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_respawn ();
	QCPP_DONEG();
}
void ad_SUB_regen ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_regen ();
	QCPP_DONEG();
}
void ad_alphafade_item_respawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_alphafade_item_respawn ();
	QCPP_DONEG();
}
void ad_start_item_respawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_start_item_respawn ();
	QCPP_DONEG();
}
void ad_check_item_respawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_check_item_respawn ();
	QCPP_DONEG();
}
void ad_item_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_use ();
	QCPP_DONEG();
}
void ad_item_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_touch ();
	QCPP_DONEG();
}
void ad_item_restore ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_restore ();
	QCPP_DONEG();
}
void ad_item_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_delay ();
	QCPP_DONEG();
}
void ad_item_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_on ();
	QCPP_DONEG();
}
void ad_item_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_off ();
	QCPP_DONEG();
}
void ad_item_estate_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_estate_setup ();
	QCPP_DONEG();
}
void ad_item_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_start ();
	QCPP_DONEG();
}
void ad_health_pickupcondition ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_health_pickupcondition (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_T_Heal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_T_Heal (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_health_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_health_touch ();
	QCPP_DONEG();
}
void ad_item_health ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_health ();
	QCPP_DONEG();
}
void ad_item_healthvial ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_healthvial ();
	QCPP_DONEG();
}
void ad_item_healthgem ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_healthgem ();
	QCPP_DONEG();
}
void ad_armor_pickupcondition ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_armor_pickupcondition (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_armor_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_armor_touch ();
	QCPP_DONEG();
}
void ad_item_armor_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_armor_setup ();
	QCPP_DONEG();
}
void ad_item_armor1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_armor1 ();
	QCPP_DONEG();
}
void ad_item_armor2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_armor2 ();
	QCPP_DONEG();
}
void ad_item_armorInv ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_armorInv ();
	QCPP_DONEG();
}
void ad_DM_RankForWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_DM_RankForWeapon (F(OFS_PARM0));
}
void ad_DM_Weapon ()
{
	float *const qg = qcvm->globals;
	qc::ad_DM_Weapon (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_bound_other_ammo ()
{
	float *const qg = qcvm->globals;
	qc::ad_bound_other_ammo (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_weapon_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_touch ();
	QCPP_DONEG();
}
void ad_weapon_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_start ();
	QCPP_DONEG();
}
void ad_weapon_upgrade_axe ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_upgrade_axe ();
	QCPP_DONEG();
}
void ad_weapon_upgrade_ghook ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_upgrade_ghook ();
	QCPP_DONEG();
}
void ad_weapon_upgrade_ssg ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_upgrade_ssg ();
	QCPP_DONEG();
}
void ad_weapon_upgrade_lg ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_upgrade_lg ();
	QCPP_DONEG();
}
void ad_weapon_axe ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_axe ();
	QCPP_DONEG();
}
void ad_weapon_shotgun ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_shotgun ();
	QCPP_DONEG();
}
void ad_weapon_supershotgun ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_supershotgun ();
	QCPP_DONEG();
}
void ad_weapon_nailgun ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_nailgun ();
	QCPP_DONEG();
}
void ad_weapon_supernailgun ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_supernailgun ();
	QCPP_DONEG();
}
void ad_weapon_grenadelauncher ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_grenadelauncher ();
	QCPP_DONEG();
}
void ad_weapon_rocketlauncher ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_rocketlauncher ();
	QCPP_DONEG();
}
void ad_weapon_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_lightning ();
	QCPP_DONEG();
}
void ad_ammo_pickupcondition ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ammo_pickupcondition (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_ammo_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammo_touch ();
	QCPP_DONEG();
}
void ad_item_ammo_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_ammo_setup ();
	QCPP_DONEG();
}
void ad_item_shells ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_shells ();
	QCPP_DONEG();
}
void ad_item_spikes ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_spikes ();
	QCPP_DONEG();
}
void ad_item_rockets ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_rockets ();
	QCPP_DONEG();
}
void ad_item_cells ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_cells ();
	QCPP_DONEG();
}
void ad_item_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_plasma ();
	QCPP_DONEG();
}
void ad_key_touchbindmsg ()
{
	float *const qg = qcvm->globals;
	qc::ad_key_touchbindmsg ();
	QCPP_DONEG();
}
void ad_key_pickupcondition ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_key_pickupcondition (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_key_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_key_touch ();
	QCPP_DONEG();
}
void ad_key_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_key_setup ();
	QCPP_DONEG();
}
void ad_item_key1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_key1 ();
	QCPP_DONEG();
}
void ad_item_key2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_key2 ();
	QCPP_DONEG();
}
void ad_item_keyx ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_keyx ();
	QCPP_DONEG();
}
void ad_item_custom_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_custom_touch ();
	QCPP_DONEG();
}
void ad_item_custom ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_custom ();
	QCPP_DONEG();
}
void ad_sigil_pickupcondition ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_sigil_pickupcondition (I(OFS_PARM0));
}
void ad_sigil_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_sigil_touch ();
	QCPP_DONEG();
}
void ad_item_sigil ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_sigil ();
	QCPP_DONEG();
}
void ad_tomeofpower_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_tomeofpower_touch ();
	QCPP_DONEG();
}
void ad_item_artifact_tomeofpower ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_tomeofpower ();
	QCPP_DONEG();
}
void ad_artifact_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_artifact_touch ();
	QCPP_DONEG();
}
void ad_artifact_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_artifact_setup ();
	QCPP_DONEG();
}
void ad_item_artifact_envirosuit ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_envirosuit ();
	QCPP_DONEG();
}
void ad_item_artifact_invisibility ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_invisibility ();
	QCPP_DONEG();
}
void ad_item_artifact_invulnerability ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_invulnerability ();
	QCPP_DONEG();
}
void ad_item_artifact_super_damage ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_super_damage ();
	QCPP_DONEG();
}
void ad_item_artifact_sharp_shooter ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_sharp_shooter ();
	QCPP_DONEG();
}
void ad_item_artifact_nail_piercer ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_nail_piercer ();
	QCPP_DONEG();
}
void ad_item_artifact_airtank ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_airtank ();
	QCPP_DONEG();
}
void ad_item_artifact_wetsuit ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_wetsuit ();
	QCPP_DONEG();
}
void ad_item_artifact_lavashield ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_lavashield ();
	QCPP_DONEG();
}
void ad_item_artifact_blastbelt ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_blastbelt ();
	QCPP_DONEG();
}
void ad_item_artifact_jumpboots ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_jumpboots ();
	QCPP_DONEG();
}
void ad_BackpackText ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_BackpackText (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void ad_BackpackTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_BackpackTouch ();
	QCPP_DONEG();
}
void ad_DropBackpack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DropBackpack ();
	QCPP_DONEG();
}
void ad_item_backpack_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_backpack_setup ();
	QCPP_DONEG();
}
void ad_item_backpack ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_backpack ();
	QCPP_DONEG();
}
void ad_item_backpack_armour ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_backpack_armour ();
	QCPP_DONEG();
}
void ad_DropHealthpack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DropHealthpack ();
	QCPP_DONEG();
}
void ad_CacheHealthpacks ()
{
	float *const qg = qcvm->globals;
	qc::ad_CacheHealthpacks ();
	QCPP_DONEG();
}
void ad_weapon_hammer ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_hammer ();
	QCPP_DONEG();
}
void ad_weapon_plasmagun ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_plasmagun ();
	QCPP_DONEG();
}
void ad_weapon_bomb ()
{
	float *const qg = qcvm->globals;
	qc::ad_weapon_bomb ();
	QCPP_DONEG();
}
void ad_item_artifact_trinity ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_trinity ();
	QCPP_DONEG();
}
void ad_item_artifact_cross ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_artifact_cross ();
	QCPP_DONEG();
}
} // namespace qct
