// ad_items.cpp -- the game code of QuakeC's ad/ad_items.qc, as C++ (converted at the source switch, 2026-11-29:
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
	int t1 = I(86457); // (read before written on a path: the VM's slot)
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
	t0 = QCPP_SNE(E(G->self)->target, QSTR(53418, ""));
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53418, "")));
	}
	if (t0 || QF(t1))
	{
		// dprint("\b[Coop]\b (");
		QBUILTIN(qb::dprint, QSTR(68085, "...... ("));
		// dprint(self.classname);
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint(") unreliable target(s) in coop!\n");
		QBUILTIN(qb::dprint, QSTR(68086, ") unreliable target(s) in coop!\n"));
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
		QSETF(G->self, fld::ad_item_skincycle, 497730, E(G->self)->ad_item_skincycle + 1.0f);
		// if (self.ad_item_skincycle > ad_MODEL_ANIM_SPEED) {
		if (E(G->self)->ad_item_skincycle > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// self.ad_item_skincycle = 0;
			QSETF(G->self, fld::ad_item_skincycle, 497735, 0.0f);
			// self.ad_item_skinanim_no = self.ad_item_skinanim_no + 1;
			QSETF(G->self, fld::ad_item_skinanim_no, 497739, E(G->self)->ad_item_skinanim_no + 1.0f);
			// if (self.ad_item_skinanim_no > ad_MODEL_ANIM_RANGE) {
			if (E(G->self)->ad_item_skinanim_no > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.ad_item_skinanim_no = 0;
				QSETF(G->self, fld::ad_item_skinanim_no, 497744, 0.0f);
			}
			// self.skin = self.ad_item_skinanim_no;
		}
		QSETF(G->self, fld::skin, 497747, E(G->self)->ad_item_skinanim_no);
	}
	// if (self.ad_item_flrcheck > 0) {
	if (E(G->self)->ad_item_flrcheck > 0.0f)
	{
		// ad_ent_floorcheck(self, self.ad_item_flrcheck);
		qc::ad_ent_floorcheck(G->self, E(G->self)->ad_item_flrcheck);
		// self.oldorigin = self.origin;
		QSETV3(G->self, fld::oldorigin, 497756, E(G->self)->origin);
	}
	// self.think = ad_item_thinkloop;
	QSETI(G->self, fld::think, 497758, G->ad_item_thinkloop);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 497761, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:154
void ad_item_reset ()
{
	QCPP_ENTERF(10497, 4);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 497764, 0.0f);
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
	if (QI(QCPP_SNE(E(G->self)->mdl, QSTR(53418, ""))))
	{
		// dprint("\b[ITEMS]\b "); dprint(self.classname);
		QBUILTIN(qb::dprint, QSTR(68087, "....... "));
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint(" with Custom mdl ("); dprint(self.mdl);
		QBUILTIN(qb::dprint, QSTR(68088, " with Custom mdl ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->mdl));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62824, ")\n"));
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
					QSETF(G->self, fld::ad_respawn_time, 497804, G->AID_LAVA_NAILS_);
				}
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497808, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_HEALTH) {
		}
		else if (E(G->self)->ad_classgroup == G->VR_SHOVE_MINSPEED_)
		{
			// if (ad_coop_health == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_health == G->TRUE_ && E(G->self)->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497822, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_AMMOITEM) {
		}
		else if (E(G->self)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
		{
			// if (ad_coop_ammoboxes == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_ammoboxes == G->TRUE_ && E(G->self)->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497836, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_ARTIFACT) {
		}
		else if (E(G->self)->ad_classgroup == G->VR_BUZZ_FLING_)
		{
			// if (ad_coop_powerups == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_powerups == G->TRUE_ && E(G->self)->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				QSETF(G->self, fld::spawnflags, 497850, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// self.ad_attack_finished = ad_LARGE_TIMER;
		}
	}
	QSETF(G->self, fld::ad_attack_finished, 497852, G->ad_LARGE_TIMER);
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
	QSETF(G->self, fld::alpha, 497905, 1.0f);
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
	QCPP_CALL(497915, 5, qct::sound);
	// ad_item_reset();
	QCPP_CALL(497916, 0, qct::ad_item_reset);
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
		QSETF(G->self, fld::speed, 497926, t0);
		// self.alpha = 0.1 + ((self.speed*0.4)*random());
		t0 = E(G->self)->speed * 0.400000006f;
		t0 = t0 * qbi::random();
		QSETF(G->self, fld::alpha, 497933, 0.100000001f + t0);
		// if (self.ad_respawn_part.ad_part_style == ad_PARTICLE_STYLE_RESPAWN) {
		if (E(E(G->self)->ad_respawn_part)->ad_part_style == G->VR_SHOVE_MINSPEED_)
		{
			// self.ad_respawn_part.ad_part_limit = rint(ad_RESPAWN_PARTICLES * self.speed);
			t0 = QF(E(G->self)->ad_respawn_part);
			F(OFS_RETURN) = qbi::rint(G->FL_MONSTER_ * E(G->self)->speed);
			QSETF(QI(t0), fld::ad_part_limit, 497943, F(OFS_RETURN));
		}
		// self.think = ad_alphafade_item_respawn;
		QSETI(G->self, fld::think, 497945, G->ad_alphafade_item_respawn);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 497948, G->time + 0.100000001f);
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
	float t1 = F(86457); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_respawn_count, 497969, E(G->self)->ad_respawn_count - 1.0f);
			// if (self.ad_respawn_count == 0)
			if (E(G->self)->ad_respawn_count == 0.0f)
			{
				// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
				t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				QSETF(G->self, fld::spawnflags, 497978, t0);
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
		QSETF(G->self, fld::waitmin, 497997, G->time + E(G->self)->ad_respawn_time);
		// self.alpha = 0.1;
		QSETF(G->self, fld::alpha, 497999, 0.100000001f);
		// if (self.ad_respawn_count > 0) {
		if (E(G->self)->ad_respawn_count > 0.0f)
		{
			// self.ad_respawn_count = self.ad_respawn_count - 1;
			QSETF(G->self, fld::ad_respawn_count, 498006, E(G->self)->ad_respawn_count - 1.0f);
			// if (self.ad_respawn_count == 0)
			if (E(G->self)->ad_respawn_count == 0.0f)
			{
				// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
				t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				QSETF(G->self, fld::spawnflags, 498015, t0);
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
					QSETI(G->self, fld::ad_respawn_part, 498040, I(OFS_RETURN));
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
		QSETF(G->self, fld::movetype, 498073, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.origin_z = self.origin_z + 4;
		QSETF(G->self, fld::origin_z, 498077, E(G->self)->origin.z + 4.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 498083, t0);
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
	float t1 = F(86457); // (read before written on a path: the VM's slot)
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
			QSETF(E(G->self)->ad_attachment, fld::solid, 498133, 0.0f);
			// self.ad_attachment.movetype = self.movetype;
			QSETF(E(G->self)->ad_attachment, fld::movetype, 498137, E(G->self)->movetype);
			// setmodel(self.ad_attachment, self.ad_headmdl);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_headmdl));
			// setsize (self.ad_attachment, self.mins, self.maxs);
			QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), E(G->self)->mins, E(G->self)->maxs);
			// setorigin(self.ad_attachment, self.origin + '0 0 1');
			QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
			// self.ad_attachment.flags = self.ad_attachment.flags - (self.ad_attachment.flags & ad_FL_ONGROUND);
			t1 = E(E(G->self)->ad_attachment)->flags - (float)((int)E(E(G->self)->ad_attachment)->flags & (int)G->FL_ONGROUND_);
			QSETF(E(G->self)->ad_attachment, fld::flags, 498158, t1);
			// self.ad_attachment.angles = self.angles;
			QSETV3(E(G->self)->ad_attachment, fld::angles, 498162, E(G->self)->angles);
			// if (self.ad_frame_box <= 0) self.ad_attachment.frame = rint(1 + random()*6);
			if (E(G->self)->ad_frame_box <= 0.0f)
			{
				t0 = QF(E(G->self)->ad_attachment);
				t1 = qbi::random() * 6.0f;
				F(OFS_RETURN) = qbi::rint(1.0f + t1);
				QSETF(QI(t0), fld::frame, 498172, F(OFS_RETURN));
				// else if (self.ad_frame_box > 7) self.ad_frame_box = 1;
			}
			else if (E(G->self)->ad_frame_box > 7.0f)
			{
				QSETF(G->self, fld::ad_frame_box, 498178, 1.0f);
			}
			// if (self.ad_frame_box > 0) self.ad_attachment.frame = self.ad_frame_box;
			if (E(G->self)->ad_frame_box > 0.0f)
			{
				QSETF(E(G->self)->ad_attachment, fld::frame, 498185, E(G->self)->ad_frame_box);
			}
			// if (self.ad_classtype == ad_CT_AMMOSHELLS) self.ad_attachment.skin = self.skin;
			if (E(G->self)->ad_classtype == G->ad_CT_AMMOSHELLS)
			{
				t1 = E(G->self)->skin;
				QSETF(E(G->self)->ad_attachment, fld::skin, 498192, t1);
				// else self.ad_attachment.skin = 2 + self.skin;
			}
			else
			{
				t1 = 2.0f + E(G->self)->skin;
				QSETF(E(G->self)->ad_attachment, fld::skin, 498198, t1);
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
				QSETF(G->self, fld::frame, 498211, F(OFS_RETURN));
				// else if (self.ad_frame_box > 7) self.ad_frame_box = 1;
			}
			else if (E(G->self)->ad_frame_box > 7.0f)
			{
				QSETF(G->self, fld::ad_frame_box, 498217, 1.0f);
			}
			// if (self.ad_frame_box > 0) self.frame = self.ad_frame_box;
			if (E(G->self)->ad_frame_box > 0.0f)
			{
				t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 498223));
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
		QSETF(G->self, fld::nextthink, 498235, G->time + t0);
		// self.think = ad_item_thinkloop;
		QSETI(G->self, fld::think, 498237, G->ad_item_thinkloop);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:404
void ad_item_delay ()
{
	QCPP_ENTERF(10508, 3);
	float t0;
	int t1 = I(86457); // (read before written on a path: the VM's slot)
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
	QSETI(G->self, fld::ad_estate_use, 498250, G->ad_item_use);
	// self.touch = ad_item_touch;
	QSETI(G->self, fld::touch, 498252, G->ad_item_touch);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 498254, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 498256, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 498258, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 498260, G->TRUE_);
	// setmodel(self,self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 498272, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.spawnflags & ad_ITEM_FLOATING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_item_flrcheck > 0) self.ad_item_flrcheck = 0;
		if (E(G->self)->ad_item_flrcheck > 0.0f)
		{
			QSETF(G->self, fld::ad_item_flrcheck, 498281, 0.0f);
		}
		// else {
		// self.movetype = ad_MOVETYPE_TOSS;
	}
	else
	{
		QSETF(G->self, fld::movetype, 498284, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 498286, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.origin_z = self.origin_z + 6;
		t1 = QCPP_ADDRESS(G->self, fld::origin_z, 498290);
		QCPP_STOREP(t1, QI(E(G->self)->origin.z + 6.0f));
		// if (!droptofloor()) {
		t0 = QBUILTINF(qb::droptofloor);
		if (!QI(t0))
		{
			// dprint ("\n\b[Item]\b "); dprint (self.classname);
			QBUILTIN(qb::dprint, QSTR(68089, "\n...... "));
			QBUILTIN(qb::dprint, QF(E(G->self)->classname));
			// dprint (" stuck at ("); dprint (vtos(self.origin)); dprint (")\n");
			QBUILTIN(qb::dprint, QSTR(68090, " stuck at ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			QBUILTIN(qb::dprint, QSTR(62824, ")\n"));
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
		QSETF(G->self, fld::movetype, 498320, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 498322, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 498328, t0);
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.velocity = v_forward * self.ad_item_tossvel;
		v0 = G->v_forward * E(G->self)->ad_item_tossvel;
		QSETV3(G->self, fld::velocity, 498334, v0);
		// self.velocity_z = self.velocity_z + self.ad_item_tossvel;
		t0 = E(G->self)->velocity.z + E(G->self)->ad_item_tossvel;
		t1 = QCPP_ADDRESS(G->self, fld::velocity_z, 498339);
		QCPP_STOREP(t1, QI(t0));
	}
	// if (self.ad_item_flrcheck > 0) {
	if (E(G->self)->ad_item_flrcheck > 0.0f)
	{
		// self.ad_item_flrcheck = fabs(self.mins_z) + 16;
		t0 = qbi::fabs(E(G->self)->mins.z) + 16.0f;
		t1 = QCPP_ADDRESS(G->self, fld::ad_item_flrcheck, 498347);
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
			QSETI(G->self, fld::ad_part_emitter, 498366, I(OFS_RETURN));
		}
		// self.oldorigin = self.origin;
	}
	QSETV3(G->self, fld::oldorigin, 498369, E(G->self)->origin);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 498377, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.spawnflags & ad_ITEM_RESPAWN) ad_start_item_respawn();
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			qc::ad_start_item_respawn();
			// else ad_item_restore();
			goto s498388;
		}
		qc::ad_item_restore();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_item_restore();
	qc::ad_item_restore();
	// };
s498388:
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:494
void ad_item_on ()
{
	QCPP_ENTERF(10509, 7);
	int t0, t1;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 498389, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 498391, 0.0f);
	// if (self.ad_savedeffects > 0) self.effects = self.ad_savedeffects;
	if (E(G->self)->ad_savedeffects > 0.0f)
	{
		QSETF(G->self, fld::effects, 498397, E(G->self)->ad_savedeffects);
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
		QSETF(G->self, fld::solid, 498407, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if(self.spawnflags & ad_ITEM_FLOATING) self.movetype = ad_MOVETYPE_NONE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::movetype, 498414, 0.0f);
		// else self.movetype = ad_MOVETYPE_TOSS;
	}
	else
	{
		QSETF(G->self, fld::movetype, 498417, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_TRIGGER;
	}
	QSETF(G->self, fld::solid, 498419, G->TRUE_);
	// setmodel(self,self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 498428, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 498434, G->ad_SUB_Null);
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
	QSETF(G->self, fld::ad_estate, 498438, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 498440, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 498442, 0.0f);
	// setmodel(self,"");
	QBUILTIN(qb::setmodel, G->self, QSTR(53418, ""));
	// self.effects = 0;
	QSETF(G->self, fld::effects, 498447, 0.0f);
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
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53418, ""));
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
		QSETI(G->self, fld::use, 498472, G->ad_SUB_regen);
		// else if (self.targetname != "") self.use = ad_entity_state_use;
	}
	else if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 498478, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_item_on;
	QSETI(G->self, fld::ad_estate_on, 498480, G->ad_item_on);
	// self.ad_estate_off = ad_item_off;
	QSETI(G->self, fld::ad_estate_off, 498482, G->ad_item_off);
	// self.ad_estate_use = ad_item_delay;
	QSETI(G->self, fld::ad_estate_use, 498484, G->ad_item_delay);
	// self.ad_estate_reset = ad_item_reset;
	QSETI(G->self, fld::ad_estate_reset, 498486, G->ad_item_reset);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:554
void ad_item_start ()
{
	QCPP_ENTERF(10512, 12);
	int t0, t1;
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 498490, E(G->self)->origin);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 498492, 0.0f);
	// self.flags = self.flags | ad_FL_ITEM;
	t1 = QCPP_ADDRESS(G->self, fld::flags, 498496);
	QCPP_STOREP(t1, QI((float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)));
	// if (self.effects) {
	if (E(G->self)->effects != 0.0f)
	{
		// dprint("\b[ITEM]\b Effects flag active\n");
		QBUILTIN(qb::dprint, QSTR(68091, "...... Effects flag active\n"));
		// self.ad_savedeffects = self.effects;
		t1 = QCPP_ADDRESS(G->self, fld::ad_savedeffects, 498504);
		QCPP_STOREP(t1, QI(E(G->self)->effects));
	}
	// self.effects = 0;
	QSETF(G->self, fld::effects, 498506, 0.0f);
	// if (self.ad_respawn_time < 0) self.ad_respawn_trig = ad_TRUE;
	if (E(G->self)->ad_respawn_time < 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_trig, 498511, G->TRUE_);
	}
	// if (self.ad_respawn_time > 0 && self.ad_respawn_time < 1) self.ad_respawn_time = 1;
	t0 = QI(E(G->self)->ad_respawn_time > 0.0f);
	if (t0)
	{
		t1 = QI(E(G->self)->ad_respawn_time < 1.0f);
	}
	if (QF(t0) && QF(t1))
	{
		QSETF(G->self, fld::ad_respawn_time, 498520, 1.0f);
	}
	// if (self.ad_respawn_count < 0) self.ad_respawn_count = 1;
	if (E(G->self)->ad_respawn_count < 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_count, 498525, 1.0f);
	}
	// if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
	if (E(G->self)->sounds == 4.0f)
	{
		QSETI(G->self, fld::noise, 498530, G->ad_SOUND_EMPTY);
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
	QSETF(G->self, fld::nextthink, 498558, QF(t0));
	// self.think = self.ad_estate_use;
	QSETI(G->self, fld::think, 498561, E(G->self)->ad_estate_use);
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
		if (!(E(ad_hpplayer)->health >= E(ad_hpplayer)->ad_mega_health)) goto s498582;
		return QRET(G->TRUE_);
	}
	// else if (ad_hpplayer.health >= ad_hpplayer.max_health) return ad_TRUE;
	if (E(ad_hpplayer)->health >= E(ad_hpplayer)->max_health)
	{
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
s498582:
	return QRET(0.0f);
}

// ad/ad_items.qc:629
float ad_T_Heal (int ad_targ, float ad_t_healamount, float ad_ignore)
{
	QCPP_ENTERF(10514, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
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
	t1 = QF(QCPP_ADDRESS(ad_targ, fld::health, 498600));
	QCPP_STOREP(QI(t1), QI(E(ad_targ)->health + ad_t_healamount));
	// if ((!ad_ignore) && (ad_targ.health >= other.max_health))
	if (!ad_ignore && E(ad_targ)->health >= E(G->other)->max_health)
	{
		// ad_targ.health = other.max_health;
		QSETF(ad_targ, fld::health, 498610, E(G->other)->max_health);
	}
	// if (ad_targ.health > ad_targ.ad_mega_health) ad_targ.health = ad_targ.ad_mega_health;
	if (E(ad_targ)->health > E(ad_targ)->ad_mega_health)
	{
		QSETF(ad_targ, fld::health, 498617, E(ad_targ)->ad_mega_health);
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
		if (QI(t0)) goto s498643;
		QCPP_LEAVE(); return;
	}
	// if (!ad_T_Heal(other, self.healamount, 0)) return;
	t0 = qc::ad_T_Heal(G->other, E(G->self)->healamount, 0.0f);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_health_touchrandomizer();
s498643:
	qc::ad_health_touchrandomizer();
	// ad_ResetDebuffBurning(other);
	qc::ad_ResetDebuffBurning(G->other);
	// ad_ResetDebuffPoisoned(other);
	qc::ad_ResetDebuffPoisoned(G->other);
	// sprint(other, "You receive ");
	qc::sprint(G->other, QSTR(53888, "You receive "));
	// ad_s = ftos(self.healamount);
	ad_s = QBUILTINI(qb::ftos, E(G->self)->healamount);
	// sprint(other, ad_s);
	qc::sprint(G->other, ad_s);
	// sprint(other, " health\n");
	qc::sprint(G->other, QSTR(53889, " health\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound(other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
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
			QSETI(G->self, fld::mdl, 498699, G->ad_MODEL_HEAL15);
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498701, 260.0f);
			// else {
			// self.mdl = ad_MODEL_HEAL15B;
		}
		else
		{
			QSETI(G->self, fld::mdl, 498704, G->ad_MODEL_HEAL15B);
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498706, 320.0f);
			// self.noise = ad_SOUND_HEAL15;
		}
		QSETI(G->self, fld::noise, 498708, G->ad_SOUND_HEAL15);
		// if (self.healamount < 1) self.healamount = ad_HEAL_ROT;
		if (E(G->self)->healamount < 1.0f)
		{
			QSETF(G->self, fld::healamount, 498713, G->VR_GRAB_AMMO_POUCH_);
		}
		// self.ad_classtype = ad_CT_HEALROT;
		QSETF(G->self, fld::ad_classtype, 498715, G->ad_CT_HEALROT);
		// self.ad_respawn_effect = ad_TRUE;
		QSETF(G->self, fld::ad_respawn_effect, 498717, G->TRUE_);
		// self.ad_respawn_ofs = '0 0 16';
		QSETV3(G->self, fld::ad_respawn_ofs, 498719, glm::vec3(0.0f, 0.0f, 16.0f));
		// else if (self.spawnflags & ad_H_MEGA) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
		F(OFS_RETURN) = qc::ad_item_skintype(G->self);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL100;
			QSETI(G->self, fld::mdl, 498730, G->ad_MODEL_HEAL100);
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498732, 260.0f);
			// else {
			// self.mdl = ad_MODEL_HEAL100B;
		}
		else
		{
			QSETI(G->self, fld::mdl, 498735, G->ad_MODEL_HEAL100B);
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498737, 320.0f);
			// self.ad_item_skinanim = ad_TRUE;
			QSETF(G->self, fld::ad_item_skinanim, 498739, G->TRUE_);
			// self.noise = ad_SOUND_HEAL100;
		}
		QSETI(G->self, fld::noise, 498741, G->ad_SOUND_HEAL100);
		// if (self.healamount < 1) self.healamount = ad_HEAL_MEGA;
		if (E(G->self)->healamount < 1.0f)
		{
			QSETF(G->self, fld::healamount, 498746, G->VR_SHOVE_MINSPEED_);
		}
		// self.ad_classtype = ad_CT_HEALMEGA;
		QSETF(G->self, fld::ad_classtype, 498748, G->ad_CT_HEALMEGA);
		// self.ad_part_active = ad_PARTICLE_STYLE_MEGAH;
		QSETF(G->self, fld::ad_part_active, 498750, G->ad_PARTICLE_STYLE_MEGAH);
		// self.ad_respawn_effect = ad_TRUE;
		QSETF(G->self, fld::ad_respawn_effect, 498752, G->TRUE_);
		// self.ad_respawn_ofs = '0 0 28';
		QSETV3(G->self, fld::ad_respawn_ofs, 498754, glm::vec3(0.0f, 0.0f, 28.0f));
		// self.ad_rotting_qty = 0;
		QSETF(G->self, fld::ad_rotting_qty, 498756, 0.0f);
		// else {
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
	}
	else
	{
		F(OFS_RETURN) = qc::ad_item_skintype(G->self);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL25;
			QSETI(G->self, fld::mdl, 498763, G->ad_MODEL_HEAL25);
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498765, 260.0f);
			// self.ad_respawn_ofs = '0 0 24';
			QSETV3(G->self, fld::ad_respawn_ofs, 498767, glm::vec3(0.0f, 0.0f, 24.0f));
			// else {
			// self.mdl = ad_MODEL_HEAL25B;
		}
		else
		{
			QSETI(G->self, fld::mdl, 498770, G->ad_MODEL_HEAL25B);
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			QSETF(G->self, fld::ad_respawn_style, 498772, 320.0f);
			// self.ad_respawn_ofs = '0 0 16';
			QSETV3(G->self, fld::ad_respawn_ofs, 498774, glm::vec3(0.0f, 0.0f, 16.0f));
			// self.ad_item_skinanim = ad_TRUE;
			QSETF(G->self, fld::ad_item_skinanim, 498776, G->TRUE_);
			// self.noise = ad_SOUND_HEAL25;
		}
		QSETI(G->self, fld::noise, 498778, G->ad_SOUND_HEAL25);
		// if (self.healamount < 1) self.healamount = ad_HEAL_NORM;
		if (E(G->self)->healamount < 1.0f)
		{
			QSETF(G->self, fld::healamount, 498783, G->IID_ROCKETS_);
		}
		// self.ad_classtype = ad_CT_HEALNORM;
		QSETF(G->self, fld::ad_classtype, 498785, G->ad_CT_HEALNORM);
		// self.ad_respawn_effect = ad_TRUE;
		QSETF(G->self, fld::ad_respawn_effect, 498787, G->TRUE_);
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
		QSETV3(G->self, fld::oldorigin, 498799, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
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
		QSETF(G->self, fld::angles_y, 498811, 360.0f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 498819, F(OFS_RETURN));
	}
	// self.ad_touch2 = ad_health_touch;
	QSETI(G->self, fld::ad_touch2, 498821, G->ad_health_touch);
	// self.ad_classgroup = ad_CG_HEALTH;
	QSETF(G->self, fld::ad_classgroup, 498823, G->VR_SHOVE_MINSPEED_);
	// self.ad_bbmins = ad_VEC_HEAL_MIN;
	QSETV3(G->self, fld::ad_bbmins, 498825, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_HEAL_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 498827, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_HEALTH;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 498832, G->VR_MELEE_JUMP_);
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
	QSETF(G->self, fld::ad_classtype, 498837, G->ad_CT_HEALVIAL);
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 498839, G->TRUE_);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 498841, glm::vec3(0.0f, 0.0f, 20.0f));
	// self.mdl = ad_MODEL_HEAL5;
	QSETI(G->self, fld::mdl, 498843, G->ad_MODEL_HEAL5);
	// if (self.healamount < 1) self.healamount = rint(2 + (random() * 3));
	if (E(G->self)->healamount < 1.0f)
	{
		t0 = QI(qbi::random() * 3.0f);
		F(OFS_RETURN) = qbi::rint(2.0f + QF(t0));
		QSETF(G->self, fld::healamount, 498852, F(OFS_RETURN));
	}
	// self.noise = ad_SOUND_HEAL05;
	QSETI(G->self, fld::noise, 498854, G->ad_SOUND_HEAL05);
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 498860, 516.0f);
	// self.ad_touch2 = ad_health_touch;
	QSETI(G->self, fld::ad_touch2, 498862, G->ad_health_touch);
	// self.ad_classgroup = ad_CG_HEALTH;
	QSETF(G->self, fld::ad_classgroup, 498864, G->VR_SHOVE_MINSPEED_);
	// self.ad_bbmins = '-8 -8 0';
	QSETV3(G->self, fld::ad_bbmins, 498866, glm::vec3(-8.0f, -8.0f, 0.0f));
	// self.ad_bbmaxs = '8 8 32';
	QSETV3(G->self, fld::ad_bbmaxs, 498868, glm::vec3(8.0f, 8.0f, 32.0f));
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_HEALTH;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 498873, G->VR_MELEE_JUMP_);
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
	QCPP_CALL(498878, 0, qct::ad_item_healthvial);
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
	QSETF(G->other, fld::armortype, 498898, E(G->self)->armortype);
	// other.armorvalue = self.armorvalue;
	QSETF(G->other, fld::armorvalue, 498901, E(G->self)->armorvalue);
	// other.items = other.items - (other.items & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3)) + self.items;
	t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)57344.0f);
	t0 = t0 + E(G->self)->items;
	QSETF(G->other, fld::items, 498909, t0);
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other, "\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound(other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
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
	QSETF(G->self, fld::ad_classgroup, 498941, G->ad_CG_ARMOR);
	// self.ad_part_active = ad_PARTICLE_STYLE_ARMOR;
	QSETF(G->self, fld::ad_part_active, 498943, G->BOT_PARRY_NEAR_);
	// self.ad_touch2 = ad_armor_touch;
	QSETI(G->self, fld::ad_touch2, 498945, G->ad_armor_touch);
	// self.ad_bbmins = '-16 -16 0';
	QSETV3(G->self, fld::ad_bbmins, 498947, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 56';
	QSETV3(G->self, fld::ad_bbmaxs, 498949, glm::vec3(16.0f, 16.0f, 56.0f));
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_ARMOR;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 498954, G->VR_MELEE_JUMP_);
	}
	// self.noise = "items/armor1.wav";
	QSETI(G->self, fld::noise, 498956, QSTR(53893, "items/armor1.wav"));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 498969, QSTR(68093, "progs/armour.mdl"));
		QSETF(G->self, fld::skin, 498971, 0.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_ARMOR1;
	QSETF(G->self, fld::ad_classtype, 498975, G->ad_CT_ARMOR1);
	// self.items = ad_IT_ARMOR1;
	QSETF(G->self, fld::items, 498977, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// if (self.netname == "") self.netname = "Green Armour";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 498982, QSTR(68094, "Green Armour"));
	}
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_GRN_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		QSETF(G->self, fld::armortype, 498987, G->VR_BLADE_FROM_CLUB_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_GRN_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 498992, G->VR_SHOVE_MINSPEED_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 498994, G->TRUE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 498996, 258.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 498998, glm::vec3(0.0f, 0.0f, 24.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499010, QSTR(68093, "progs/armour.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_ARMOR2;
	QSETF(G->self, fld::ad_classtype, 499014, G->ad_CT_ARMOR2);
	// self.items = ad_IT_ARMOR2;
	QSETF(G->self, fld::items, 499016, G->QVR_VRBITS0_HANDSTRACKED_);
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_YEL_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		QSETF(G->self, fld::armortype, 499021, G->VR_MELEE_POMMEL_SWORD_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_YEL_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 499026, G->MIN_CHARMER_DISTANCE_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 499028, G->TRUE_);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 499030, glm::vec3(0.0f, 0.0f, 24.0f));
	// if (self.spawnflags & ad_ARMOR_BLUE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.netname == "") self.netname = "Blue Armour";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 499039, QSTR(68096, "Blue Armour"));
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
		QSETF(G->self, fld::ad_respawn_style, 499041, 264.0f);
		// self.skin = 3;
		QSETF(G->self, fld::skin, 499043, 3.0f);
		// else {
		// if (self.netname == "") self.netname = "Yellow Armour";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 499049, QSTR(68098, "Yellow Armour"));
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
		QSETF(G->self, fld::ad_respawn_style, 499051, 257.0f);
		// self.skin = 1;
		QSETF(G->self, fld::skin, 499053, 1.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499065, QSTR(68093, "progs/armour.mdl"));
		QSETF(G->self, fld::skin, 499067, 2.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_ARMORINV;
	QSETF(G->self, fld::ad_classtype, 499071, G->ad_CT_ARMORINV);
	// self.items = ad_IT_ARMOR3;
	QSETF(G->self, fld::items, 499073, G->FL_FORCEGRABBABLE_);
	// if (self.netname == "") self.netname = "Red Armour";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499078, QSTR(68099, "Red Armour"));
	}
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_RED_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		QSETF(G->self, fld::armortype, 499083, G->VR_MELEE_RELOAD_DOWN_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_RED_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 499088, G->MAX_CHARMER_DISTANCE_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 499090, G->TRUE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 499092, 260.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 499094, glm::vec3(0.0f, 0.0f, 24.0f));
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
		QSETF(G->self, fld::weapon, 499125, ad_new);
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
		QSETF(ad_targ, fld::ammo_shells, 499131, G->MAX_CHARMER_DISTANCE_);
	}
	// if (ad_targ.ammo_nails > ad_AMMO_MAXNAILS) ad_targ.ammo_nails = ad_AMMO_MAXNAILS;
	if (E(ad_targ)->ammo_nails > G->MAX_CHARMER_DISTANCE_)
	{
		QSETF(ad_targ, fld::ammo_nails, 499136, G->MAX_CHARMER_DISTANCE_);
	}
	// if (ad_targ.ammo_rockets > ad_AMMO_MAXROCKETS) ad_targ.ammo_rockets = ad_AMMO_MAXROCKETS;
	if (E(ad_targ)->ammo_rockets > G->VR_SHOVE_MINSPEED_)
	{
		QSETF(ad_targ, fld::ammo_rockets, 499141, G->VR_SHOVE_MINSPEED_);
	}
	// if (ad_targ.ammo_cells > ad_AMMO_MAXCELLS) ad_targ.ammo_cells = ad_AMMO_MAXCELLS;
	if (E(ad_targ)->ammo_cells > G->VR_SHOVE_MINSPEED_)
	{
		QSETF(ad_targ, fld::ammo_cells, 499146, G->VR_SHOVE_MINSPEED_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1092
void ad_weapon_touch ()
{
	QCPP_ENTERF(10528, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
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
			qc::sprint(G->other, QSTR(68100, "Removing Grapple Hook!\n"));
			// other.ad_moditems = other.ad_moditems - (other.ad_moditems & ad_IT_UPGRADE_GHOOK);
			t0 = E(G->other)->ad_moditems - (float)((int)E(G->other)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_);
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_moditems, 499170));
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
			qc::sprint(G->other, QSTR(68101, "Removing Shadow Axe!\n"));
			// other.ad_moditems = other.ad_moditems - (other.ad_moditems & ad_IT_UPGRADE_AXE);
			t0 = E(G->other)->ad_moditems - (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_moditems, 499200));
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
		QSETF(G->other, fld::ammo_shells, 499260, E(G->other)->ammo_shells + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_shells, 499291, E(G->other)->ammo_shells + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_shells, 499326, E(G->other)->ammo_shells + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_nails, 499357, E(G->other)->ammo_nails + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_nails, 499388, E(G->other)->ammo_nails + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_rockets, 499419, E(G->other)->ammo_rockets + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_rockets, 499450, E(G->other)->ammo_rockets + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_cells, 499481, E(G->other)->ammo_cells + ad_pickupammo);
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
		QSETF(G->other, fld::ammo_cells, 499516, E(G->other)->ammo_cells + ad_pickupammo);
		// else return;
	}
	else
	{
		QCPP_LEAVE(); return;
		// self.ad_aused = self.ad_aused + self.aflag;
	}
	t0 = E(G->self)->ad_aused + E(G->self)->aflag;
	t1 = QF(QCPP_ADDRESS(G->self, fld::ad_aused, 499523));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (self.ad_classtype == ad_CT_UPGRADE_AXE && other.ad_moditems & ad_IT_UPGRADE_AXE)
	if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_AXE && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
	{
		// sprint (other, "You got another axe to grind\n");
		qc::sprint(G->other, QSTR(68102, "You got another axe to grind\n"));
		// else if (self.ad_classtype == ad_CT_UPGRADE_GHOOK && other.ad_moditems & ad_IT_UPGRADE_GHOOK)
	}
	else
	{
		if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_GHOOK && (float)((int)E(G->other)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_))
		{
			// sprint (other, "You got a brand new left hook\n");
			qc::sprint(G->other, QSTR(68103, "You got a brand new left hook\n"));
			// else if (self.ad_classtype == ad_CT_SUPER_SHOTGUN && other.ad_moditems & ad_IT_UPGRADE_SSG)
		}
		else
		{
			if (E(G->self)->ad_classtype == G->ad_CT_SUPER_SHOTGUN && (float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_))
			{
				// sprint (other, "You got a handful of Shells\n");
				qc::sprint(G->other, QSTR(68104, "You got a handful of Shells\n"));
				// else if (self.ad_classtype == ad_CT_UPGRADE_SSG && other.ad_moditems & ad_IT_UPGRADE_SSG)
			}
			else
			{
				if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_SSG && (float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_))
				{
					// sprint (other, "You got triple barrel boomstick\n");
					qc::sprint(G->other, QSTR(68105, "You got triple barrel boomstick\n"));
					// else if (self.ad_classtype == ad_CT_LIGHTNING && other.ad_moditems & ad_IT_UPGRADE_LG)
				}
				else
				{
					if (E(G->self)->ad_classtype == G->ad_CT_LIGHTNING && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
					{
						// sprint (other, "You got some AAA batteries\n");
						qc::sprint(G->other, QSTR(68106, "You got some AAA batteries\n"));
						// else if (self.ad_classtype == ad_CT_UPGRADE_LG && other.ad_moditems & ad_IT_UPGRADE_LG)
					}
					else
					{
						if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_LG && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
						{
							// sprint (other, "You got another burst of plasma\n");
							qc::sprint(G->other, QSTR(68107, "You got another burst of plasma\n"));
							// else {
							// sprint (other, "You got the ");
						}
						else
						{
							qc::sprint(G->other, QSTR(53923, "You got the "));
							// sprint (other, self.netname);
							qc::sprint(G->other, QI(QF(E(G->self)->netname)));
							// sprint (other, "\n");
							qc::sprint(G->other, QSTR(53503, "\n"));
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
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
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
		QSETF(G->other, fld::items, 499647, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
		// if (ad_moditem) other.ad_moditems = other.ad_moditems | ad_pickupmodweapon;
		if (ad_moditem != 0.0f)
		{
			QSETF(G->other, fld::ad_moditems, 499653, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupmodweapon));
		}
		// if (deathmatch) ad_DM_Weapon (other.weapon, ad_pickupweapon);
		if (G->deathmatch != 0.0f)
		{
			qc::ad_DM_Weapon(E(G->other)->weapon, ad_pickupweapon);
			// else other.weapon = ad_pickupweapon;
		}
		else
		{
			QSETF(G->other, fld::weapon, 499661, ad_pickupweapon);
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
		QSETI(G->self, fld::target, 499675, QSTR(53418, ""));
		QSETI(G->self, fld::ad_target2, 499677, QSTR(53418, ""));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:1344
void ad_weapon_start ()
{
	QCPP_ENTERF(10529, 11);
	// self.ad_classgroup = ad_CG_WEAPON;
	QSETF(G->self, fld::ad_classgroup, 499680, G->VR_THROW_MISSILE_SPEED_);
	// self.ad_touch2 = ad_weapon_touch;
	QSETI(G->self, fld::ad_touch2, 499682, G->ad_weapon_touch);
	// self.ad_bbmins = ad_VEC_WPNS_MIN;
	QSETV3(G->self, fld::ad_bbmins, 499684, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_WPNS_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 499686, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_WEAPON;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 499691, G->IID_LAVA_NAILGUN_);
	}
	// self.noise = ad_WEAPON_PICKUP;
	QSETI(G->self, fld::noise, 499693, G->ad_WEAPON_PICKUP);
	// self.ad_aused = 0;
	QSETF(G->self, fld::ad_aused, 499695, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499703, G->ad_MODEL_GWEAP_UPAXE);
		QSETF(G->self, fld::skin, 499705, 4.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_AXE;
	QSETF(G->self, fld::weapon, 499709, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.ad_classtype = ad_CT_UPGRADE_AXE;
	QSETF(G->self, fld::ad_classtype, 499711, G->ad_CT_UPGRADE_AXE);
	// if (self.netname == "") self.netname = "Shadow Axe";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499716, QSTR(68108, "Shadow Axe"));
	}
	// if (self.ad_upgrade_axe != 0) self.ad_upgrade_axe = ad_FALSE;
	if (E(G->self)->ad_upgrade_axe != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_axe, 499721, 0.0f);
	}
	// self.aflag = 0;
	QSETF(G->self, fld::aflag, 499723, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499731, G->ad_MODEL_GWEAP_GHOOK);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_GHOOK;
	QSETF(G->self, fld::weapon, 499735, G->VR_HANDGUARD_MAIN_);
	// self.ad_classtype = ad_CT_UPGRADE_GHOOK;
	QSETF(G->self, fld::ad_classtype, 499737, G->ad_CT_UPGRADE_GHOOK);
	// if (self.netname == "") self.netname = "Grapple Hook";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499742, QSTR(68109, "Grapple Hook"));
	}
	// if (self.ad_upgrade_ghook != 0) self.ad_upgrade_ghook = ad_FALSE;
	if (E(G->self)->ad_upgrade_ghook != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_ghook, 499747, 0.0f);
	}
	// if (self.ad_fall_dmg == 0) self.ad_fall_dmg = -1;
	if (E(G->self)->ad_fall_dmg == 0.0f)
	{
		QSETF(G->self, fld::ad_fall_dmg, 499752, -1.0f);
	}
	// self.aflag = 0;
	QSETF(G->self, fld::aflag, 499754, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499762, G->ad_MODEL_GWEAP_UPSSG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_SSG;
	QSETF(G->self, fld::weapon, 499766, G->VR_ATT_DAGGER_);
	// self.ad_classtype = ad_CT_UPGRADE_SSG;
	QSETF(G->self, fld::ad_classtype, 499768, G->ad_CT_UPGRADE_SSG);
	// if (self.netname == "") self.netname = "Widowmaker Shotgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499773, QSTR(68110, "Widowmaker Shotgun"));
	}
	// if (self.ad_upgrade_ssg != 0) self.ad_upgrade_ssg = ad_FALSE;
	if (E(G->self)->ad_upgrade_ssg != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_ssg, 499778, 0.0f);
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499783, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499789, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499797, G->ad_MODEL_GWEAP_UPLG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_UPGRADE_LG;
	QSETF(G->self, fld::weapon, 499801, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ad_classtype = ad_CT_UPGRADE_LG;
	QSETF(G->self, fld::ad_classtype, 499803, G->ad_CT_UPGRADE_LG);
	// if (self.netname == "") self.netname = "Plasma Gun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499808, QSTR(68111, "Plasma Gun"));
	}
	// if (self.ad_upgrade_lg != 0) self.ad_upgrade_lg = ad_FALSE;
	if (E(G->self)->ad_upgrade_lg != 0.0f)
	{
		QSETF(G->self, fld::ad_upgrade_lg, 499813, 0.0f);
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_CELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499818, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499824, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499832, G->ad_MODEL_GWEAP_AXE);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_AXE;
	QSETF(G->self, fld::weapon, 499836, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.ad_classtype = ad_CT_AXE;
	QSETF(G->self, fld::ad_classtype, 499838, G->ad_CT_AXE);
	// if (self.netname == "") self.netname = "Quake Axe";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499843, QSTR(68112, "Quake Axe"));
	}
	// self.aflag = 0;
	QSETF(G->self, fld::aflag, 499845, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499853, G->ad_MODEL_GWEAP_SG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_SHOTGUN;
	QSETF(G->self, fld::weapon, 499857, G->TRUE_);
	// self.ad_classtype = ad_CT_SHOTGUN;
	QSETF(G->self, fld::ad_classtype, 499859, G->ad_CT_SHOTGUN);
	// if (self.netname == "") self.netname = "Sawn-off Shotgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499864, QSTR(68113, "Sawn-off Shotgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499869, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499875, 0.0f);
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
	if (QCPP_SEQ(E(G->world)->model, QSTR(68114, "maps/end.bsp")))
	{
		// self.classname = "weapon_upgrade_ssg";
		QSETI(G->self, fld::classname, 499882, QSTR(68115, "weapon_upgrade_ssg"));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499896, G->ad_MODEL_GWEAP_SSG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_GWEAP_UPSSG); // Widowmaker (pre-cache)
	QBUILTIN(qb::precache_model, G->ad_MODEL_GWEAP_UPSSG);
	// self.weapon = ad_IT_SUPER_SHOTGUN;
	QSETF(G->self, fld::weapon, 499902, G->VR_ATT_DAGGER_);
	// self.ad_classtype = ad_CT_SUPER_SHOTGUN;
	QSETF(G->self, fld::ad_classtype, 499904, G->ad_CT_SUPER_SHOTGUN);
	// if (self.netname == "") self.netname = "Double-barrelled Shotgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499909, QSTR(54091, "Double-barrelled Shotgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499914, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499920, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499928, G->ad_MODEL_GWEAP_NG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_NAILGUN;
	QSETF(G->self, fld::weapon, 499932, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_classtype = ad_CT_NAILGUN;
	QSETF(G->self, fld::ad_classtype, 499934, G->ad_CT_NAILGUN);
	// if (self.netname == "") self.netname = "Nailgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499939, QSTR(54095, "Nailgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_NAILS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499944, G->IID_LAVA_NAILGUN_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499950, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499958, G->ad_MODEL_GWEAP_SNG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_SUPER_NAILGUN;
	QSETF(G->self, fld::weapon, 499962, G->FL_CLIENT_);
	// self.ad_classtype = ad_CT_SUPER_NAILGUN;
	QSETF(G->self, fld::ad_classtype, 499964, G->ad_CT_SUPER_NAILGUN);
	// if (self.netname == "") self.netname = "Super Nailgun";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499969, QSTR(54099, "Super Nailgun"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_NAILS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 499974, G->IID_LAVA_NAILGUN_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 499980, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 499988, G->ad_MODEL_GWEAP_GL);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_GRENADE_LAUNCHER;
	QSETF(G->self, fld::weapon, 499992, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// self.ad_classtype = ad_CT_GRENADE_LAUNCHER;
	QSETF(G->self, fld::ad_classtype, 499994, G->ad_CT_GRENADE_LAUNCHER);
	// if (self.netname == "") self.netname = "Grenade Launcher";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 499999, QSTR(54103, "Grenade Launcher"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_ROCKETS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 500004, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 500010, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 500018, G->ad_MODEL_GWEAP_RL);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_ROCKET_LAUNCHER;
	QSETF(G->self, fld::weapon, 500022, G->FL_MONSTER_);
	// self.ad_classtype = ad_CT_ROCKET_LAUNCHER;
	QSETF(G->self, fld::ad_classtype, 500024, G->ad_CT_ROCKET_LAUNCHER);
	// if (self.netname == "") self.netname = "Rocket Launcher";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500029, QSTR(54109, "Rocket Launcher"));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_ROCKETS_WPN;
	if (E(G->self)->aflag == 0.0f)
	{
		QSETF(G->self, fld::aflag, 500034, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 500040, 0.0f);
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
	if (QCPP_SEQ(E(G->world)->model, QSTR(68114, "maps/end.bsp")))
	{
		// self.classname = "weapon_upgrade_lg";
		QSETI(G->self, fld::classname, 500047, QSTR(68116, "weapon_upgrade_lg"));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 500061, G->ad_MODEL_GWEAP_LG);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.weapon = ad_IT_LIGHTNING;
	QSETF(G->self, fld::weapon, 500065, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ad_classtype = ad_CT_LIGHTNING;
	QSETF(G->self, fld::ad_classtype, 500067, G->ad_CT_LIGHTNING);
	// if (self.netname == "") self.netname = "Thunderbolt";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500072, QSTR(54114, "Thunderbolt"));
	}
	// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_WPN;
	if (E(G->self)->aflag < 1.0f)
	{
		QSETF(G->self, fld::aflag, 500077, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (E(G->self)->aflag < 0.0f)
	{
		QSETF(G->self, fld::aflag, 500083, 0.0f);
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
		QSETF(G->other, fld::ammo_shells, 500137, t0);
		// else if (self.ad_classtype == ad_CT_AMMONAILS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMONAILS)
	{
		// other.ammo_nails = other.ammo_nails + self.aflag;
		t0 = E(G->other)->ammo_nails + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_nails, 500146, t0);
		// else if (self.ad_classtype == ad_CT_AMMOROCKETS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMOROCKETS)
	{
		// other.ammo_rockets = other.ammo_rockets + self.aflag;
		t0 = E(G->other)->ammo_rockets + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_rockets, 500155, t0);
		// else if (self.ad_classtype == ad_CT_AMMOCELLS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// other.ammo_cells = other.ammo_cells + self.aflag;
		t0 = E(G->other)->ammo_cells + E(G->self)->aflag;
		QSETF(G->other, fld::ammo_cells, 500164, t0);
	}
	// self.ad_aused = self.ad_aused + self.aflag;
	t0 = E(G->self)->ad_aused + E(G->self)->aflag;
	QSETF(G->self, fld::ad_aused, 500169, t0);
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other);
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other, "\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
	// ad_ammo_touchrandomizer();
	qc::ad_ammo_touchrandomizer();
	// ad_best = ad_W_BestWeapon(other);
	ad_best = qc::ad_W_BestWeapon(G->other);
	// if ( other.weapon == ad_best ) {
	if (E(G->other)->weapon == ad_best)
	{
		// other.weapon = ad_W_BestWeapon(other);
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->other);
		QSETF(G->other, fld::weapon, 500203, F(OFS_RETURN));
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
	QSETF(G->self, fld::frame, 500218, 0.0f);
	// self.ad_touch2 = ad_ammo_touch;
	QSETI(G->self, fld::ad_touch2, 500220, G->ad_ammo_touch);
	// self.ad_classgroup = ad_CG_AMMOITEM;
	QSETF(G->self, fld::ad_classgroup, 500222, G->MAX_CHARMER_DISTANCE_);
	// self.ad_bbmins = ad_VEC_AMMO_MIN;
	QSETV3(G->self, fld::ad_bbmins, 500224, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_AMMO_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 500226, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_AMMO;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 500231, G->IID_LAVA_NAILGUN_);
	}
	// self.noise = ad_AMMO_PICKUP;
	QSETI(G->self, fld::noise, 500233, G->ad_AMMO_PICKUP);
	// self.ad_aused = 0;
	QSETF(G->self, fld::ad_aused, 500235, 0.0f);
	// if (self.ad_item_tossvel > 0)
	if (E(G->self)->ad_item_tossvel > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
		QSETF(G->self, fld::spawnflags, 500244, QF(t0));
	}
	// if (!ad_query_configflag(ad_SVR_ITEMOFFSET)) {
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_));
	if (!t0)
	{
		// self.oldorigin = self.origin + '16 16 0';
		QSETV3(G->self, fld::oldorigin, 500252, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
		// setorigin(self, self.oldorigin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	}
	// self.skin = ad_item_skintype(self);
	F(OFS_RETURN) = qc::ad_item_skintype(G->self);
	QSETF(G->self, fld::skin, 500259, F(OFS_RETURN));
	// if (world.ad_no_item_rotate && self.angles_y == 0) self.angles_y = 360;
	t0 = QI(E(G->world)->ad_no_item_rotate);
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->angles.y == 0.0f;
	}
	if (QF(t0) && t1)
	{
		QSETF(G->self, fld::angles_y, 500268, 360.0f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 500276, F(OFS_RETURN));
	}
	// if (self.spawnflags & ad_A_LID) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 500283, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 500286, G->self);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 500292, 0.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 500295, 0.0f);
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
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500312, QSTR(68117, "progs/ammo_shells1.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidlarge.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500317, QSTR(68118, "progs/ammo_lidlarge.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_SHELLS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500322, G->IID_ANTIGRAV_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_shells0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500328, QSTR(68119, "progs/ammo_shells0.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidsmall.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500333, QSTR(68120, "progs/ammo_lidsmall.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_SHELLS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500338, G->VR_MELEE_JUMP_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_classtype = ad_CT_AMMOSHELLS;
	QSETF(G->self, fld::ad_classtype, 500344, G->ad_CT_AMMOSHELLS);
	// if (self.netname == "") self.netname = "box of shells";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500349, QSTR(68121, "box of shells"));
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500351, 257.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500353, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500355, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	QSETF(G->self, fld::ad_frame_override, 500357, 0.0f);
	// if (self.ad_frame_box == -1) {
	if (E(G->self)->ad_frame_box == -1.0f)
	{
		// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_A_LID;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETF(G->self, fld::spawnflags, 500367, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// self.ad_frame_box = 0;
		QSETF(G->self, fld::ad_frame_box, 500369, 0.0f);
	}
	// if (self.ad_progspawnlist > 0)
	if (E(G->self)->ad_progspawnlist > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		QSETF(G->self, fld::spawnflags, 500378, t0);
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
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500394, QSTR(68122, "progs/ammo_nails1.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidlarge.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500399, QSTR(68118, "progs/ammo_lidlarge.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_NAILS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500404, G->MG3_BASE_HEALTH_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_nails0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500410, QSTR(68123, "progs/ammo_nails0.mdl"));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidsmall.mdl";
		if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::ad_headmdl, 500415, QSTR(68120, "progs/ammo_lidsmall.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_NAILS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500420, G->IID_ROCKETS_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_classtype = ad_CT_AMMONAILS;
	QSETF(G->self, fld::ad_classtype, 500426, G->ad_CT_AMMONAILS);
	// if (self.netname == "") self.netname = "box of nails";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500431, QSTR(68124, "box of nails"));
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500433, 320.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500435, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500437, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	QSETF(G->self, fld::ad_frame_override, 500439, 0.0f);
	// if (self.ad_frame_box == -1) {
	if (E(G->self)->ad_frame_box == -1.0f)
	{
		// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_A_LID;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETF(G->self, fld::spawnflags, 500449, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// self.ad_frame_box = 0;
		QSETF(G->self, fld::ad_frame_box, 500451, 0.0f);
	}
	// if (self.ad_progspawnlist > 0)
	if (E(G->self)->ad_progspawnlist > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		QSETF(G->self, fld::spawnflags, 500460, t0);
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
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500476, QSTR(68125, "progs/ammo_rockets1.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_ROCKETS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500481, G->MOVETYPE_BOUNCE_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_rockets0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500487, QSTR(68126, "progs/ammo_rockets0.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_ROCKETS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500492, G->AID_LAVA_NAILS_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_AMMOROCKETS;
	QSETF(G->self, fld::ad_classtype, 500496, G->ad_CT_AMMOROCKETS);
	// if (self.netname == "") self.netname = "box of rockets";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500501, QSTR(68127, "box of rockets"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 500507, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500509, 320.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500511, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500513, G->TRUE_);
	// self.ad_frame_override = ad_TRUE;
	QSETF(G->self, fld::ad_frame_override, 500515, G->TRUE_);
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
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500531, QSTR(68128, "progs/ammo_battery1.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500536, G->IID_EMPATHY_SHIELDS_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_battery0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500542, QSTR(68129, "progs/ammo_battery0.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500547, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_AMMOCELLS;
	QSETF(G->self, fld::ad_classtype, 500551, G->ad_CT_AMMOCELLS);
	// if (self.netname == "") self.netname = "battery";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500556, QSTR(68130, "battery"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 500562, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500564, 258.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500566, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500568, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	QSETF(G->self, fld::ad_frame_override, 500570, 0.0f);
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
		if (QCPP_SEQ(E(G->world)->model, QSTR(68131, "maps/ad_dm5.bsp")))
		{
			QSETI(G->self, fld::mdl, 500586, QSTR(68132, "progs/ammo_cells1.mdl"));
			// else if (self.mdl == "") self.mdl = "progs/ammo_cells1.mdl";
		}
		else if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500592, QSTR(68132, "progs/ammo_cells1.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_LGR;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500597, G->IID_EMPATHY_SHIELDS_);
		}
		// else {
		// if (world.model == "maps/ad_dm5.bsp") self.mdl = "progs/ammo_cells0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->world)->model, QSTR(68131, "maps/ad_dm5.bsp")))
		{
			QSETI(G->self, fld::mdl, 500603, QSTR(68133, "progs/ammo_cells0.mdl"));
			// else if (self.mdl == "") self.mdl = "progs/ammo_cells0.mdl";
		}
		else if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500609, QSTR(68133, "progs/ammo_cells0.mdl"));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_SML;
		if (E(G->self)->aflag < 1.0f)
		{
			QSETF(G->self, fld::aflag, 500614, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_AMMOCELLS;
	QSETF(G->self, fld::ad_classtype, 500618, G->ad_CT_AMMOCELLS);
	// if (self.netname == "") self.netname = "box of cells";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 500623, QSTR(68134, "box of cells"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 500629, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
	QSETF(G->self, fld::ad_respawn_style, 500631, 264.0f);
	// self.ad_respawn_ofs = '0 0 24';
	QSETV3(G->self, fld::ad_respawn_ofs, 500633, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	QSETF(G->self, fld::ad_respawn_effect, 500635, G->TRUE_);
	// self.ad_frame_override = ad_TRUE;
	QSETF(G->self, fld::ad_frame_override, 500637, G->TRUE_);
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
	QCPP_CALL(500646, 5, qct::sound);
	// ad_centerprint(self.enemy, "Press 'i' Key to open Inventory\nTo see what \bArcane keys\b you have!\n");
	F(OFS_PARM0) = QF(E(G->self)->enemy);
	I(OFS_PARM1) = QSTR(68135, "Press 'i' Key to open Inventory\nTo see what ........... you ...");
	QCPP_CALL(500649, 2, qct::ad_centerprint);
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
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
	// if (self.ad_moditems > 0) {
	if (E(G->self)->ad_moditems > 0.0f)
	{
		// other.ad_moditems = other.ad_moditems | self.ad_moditems;
		t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
		QSETF(G->other, fld::ad_moditems, 500701, t0);
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// other.ad_ckeyname1 = self.netname;
			QSETI(G->other, fld::ad_ckeyname1, 500708, E(G->self)->netname);
			// other.ad_ckeyskin1 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin1, 500711));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else if (self.ad_moditems & ad_IT_CKEY2) {
		}
		else if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// other.ad_ckeyname2 = self.netname;
			QSETI(G->other, fld::ad_ckeyname2, 500719, E(G->self)->netname);
			// other.ad_ckeyskin2 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin2, 500722));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else if (self.ad_moditems & ad_IT_CKEY3) {
		}
		else if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// other.ad_ckeyname3 = self.netname;
			QSETI(G->other, fld::ad_ckeyname3, 500730, E(G->self)->netname);
			// other.ad_ckeyskin3 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin3, 500733));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else {
			// other.ad_ckeyname4 = self.netname;
		}
		else
		{
			QSETI(G->other, fld::ad_ckeyname4, 500737, E(G->self)->netname);
			// other.ad_ckeyskin4 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin4, 500740));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else other.items = other.items | self.items;
		}
	}
	else
	{
		t0 = (float)((int)E(G->other)->items | (int)E(G->self)->items);
		t1 = QF(QCPP_ADDRESS(G->other, fld::items, 500746));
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
		QSETF(G->self, fld::ad_respawn_time, 500754, G->AID_LAVA_NAILS_);
		// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
		t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 500758));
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
		QSETI(G->self, fld::target, 500770, QSTR(53418, ""));
	}
	// if (self.ad_moditems > 0 && other.ad_ckeyhint == ad_FALSE) {
	if (E(G->self)->ad_moditems > 0.0f && E(G->other)->ad_ckeyhint == G->cVR_OffHand)
	{
		// self.enemy = other;  // Store for later
		QSETI(G->self, fld::enemy, 500779, G->other);
		// if (self.ad_ckeyhint == ad_TRUE) other.ad_ckeyhint = ad_TRUE;
		if (E(G->self)->ad_ckeyhint == G->TRUE_)
		{
			QSETF(G->other, fld::ad_ckeyhint, 500784, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// other.ad_ckeyhint = ad_TRUE; // Only works once
		QSETF(G->other, fld::ad_ckeyhint, 500787, G->TRUE_);
		// self.think = ad_key_touchbindmsg;
		QSETI(G->self, fld::think, 500789, G->ad_key_touchbindmsg);
		// self.nextthink = time + 3;
		QSETF(G->self, fld::nextthink, 500792, G->time + 3.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2346
void ad_key_setup ()
{
	QCPP_ENTERF(10553, 3);
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		// if (self.worldtype == 1) self.noise = "misc/runekey.wav";
		if (E(G->self)->worldtype == 1.0f)
		{
			QSETI(G->self, fld::noise, 500801, QSTR(53961, "misc/runekey.wav"));
			// else if (self.worldtype == 2) self.noise = "misc/basekey.wav";
		}
		else if (E(G->self)->worldtype == 2.0f)
		{
			QSETI(G->self, fld::noise, 500807, QSTR(53962, "misc/basekey.wav"));
			// else self.noise = "misc/medkey.wav";
		}
		else
		{
			QSETI(G->self, fld::noise, 500810, QSTR(53960, "misc/medkey.wav"));
			// precache_sound (self.noise);
		}
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_touch2 = ad_key_touch;
	QSETI(G->self, fld::ad_touch2, 500814, G->ad_key_touch);
	// self.ad_classgroup = ad_CG_KEY;
	QSETF(G->self, fld::ad_classgroup, 500816, G->VR_GRENSHOT_KNOCK_MIN_);
	// self.ad_bbmins = ad_VEC_KEYS_MIN;
	QSETV3(G->self, fld::ad_bbmins, 500818, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 500820, G->VEC_HULL_MAX_);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_KEY;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 500825, G->VR_MELEE_TIPJUMP_);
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
		QSETF(G->self, fld::worldtype, 500833, E(G->world)->worldtype);
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.worldtype == 1) {
	if (E(G->self)->worldtype == 1.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_runic.mdl"; // progs/m_s_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500842, QSTR(68136, "progs/key_runic.mdl"));
		}
		// if (self.netname == "") self.netname = "silver runekey";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500847, QSTR(53966, "silver runekey"));
		}
		// else if (self.worldtype == 2) {
	}
	else if (E(G->self)->worldtype == 2.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_base.mdl"; // progs/b_s_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500856, QSTR(68137, "progs/key_base.mdl"));
		}
		// if (self.netname == "") self.netname = "silver keycard";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500861, QSTR(53968, "silver keycard"));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/key_medieval.mdl"; // progs/w_s_key.mdl
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500867, QSTR(68138, "progs/key_medieval.mdl"));
		}
		// if (self.netname == "") self.netname = "silver key";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500872, QSTR(53964, "silver key"));
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.skin = 2;
	QSETF(G->self, fld::skin, 500876, 2.0f);
	// self.items = ad_IT_KEY1;
	QSETF(G->self, fld::items, 500878, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// self.ad_classtype = ad_CT_SILVERKEY;
	QSETF(G->self, fld::ad_classtype, 500880, G->ad_CT_SILVERKEY);
	// self.ad_part_active = ad_PARTICLE_STYLE_KEYSILVER;
	QSETF(G->self, fld::ad_part_active, 500882, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 500884, 520.0f);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 500886, glm::vec3(0.0f, 0.0f, 20.0f));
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
		QSETF(G->self, fld::worldtype, 500893, E(G->world)->worldtype);
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.worldtype == 1) {
	if (E(G->self)->worldtype == 1.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_runic.mdl"; // progs/m_g_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500902, QSTR(68136, "progs/key_runic.mdl"));
		}
		// if (self.netname == "") self.netname = "gold runekey";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500907, QSTR(53978, "gold runekey"));
		}
		// else if (self.worldtype == 2) {
	}
	else if (E(G->self)->worldtype == 2.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_base.mdl"; // progs/b_g_key.mdl
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500916, QSTR(68137, "progs/key_base.mdl"));
		}
		// if (self.netname == "") self.netname = "gold keycard";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500921, QSTR(53980, "gold keycard"));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/key_medieval.mdl"; // progs/w_g_key.mdl
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 500927, QSTR(68138, "progs/key_medieval.mdl"));
		}
		// if (self.netname == "") self.netname = "gold key";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500932, QSTR(53976, "gold key"));
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.skin = 6;
	QSETF(G->self, fld::skin, 500936, 6.0f);
	// self.items = ad_IT_KEY2;
	QSETF(G->self, fld::items, 500938, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// self.ad_classtype = ad_CT_GOLDKEY;
	QSETF(G->self, fld::ad_classtype, 500940, G->ad_CT_GOLDKEY);
	// self.ad_part_active = ad_PARTICLE_STYLE_KEYGOLD;
	QSETF(G->self, fld::ad_part_active, 500942, G->ad_PARTICLE_STYLE_KEYGOLD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 500944, 513.0f);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 500946, glm::vec3(0.0f, 0.0f, 20.0f));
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
		QSETF(G->self, fld::worldtype, 500953, E(G->world)->worldtype);
	}
	// if (self.mdl == "") {
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		// dprint("\b[CUSTOM KEY]\b Missing model\n");
		QBUILTIN(qb::dprint, QSTR(68140, "............ Missing model\n"));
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
		QSETF(G->self, fld::skin, 500972, E(G->self)->ad_exactskin);
	}
	// if (self.skin <= 0) self.skin = 0;
	if (E(G->self)->skin <= 0.0f)
	{
		QSETF(G->self, fld::skin, 500977, 0.0f);
	}
	// if (self.ad_ckeyhudskin == 0) self.ad_ckeyhudskin = self.skin;
	if (E(G->self)->ad_ckeyhudskin == 0.0f)
	{
		QSETF(G->self, fld::ad_ckeyhudskin, 500983, E(G->self)->skin);
	}
	// if (self.spawnflags & ad_ITEM_CKEY1) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY1;
		QSETF(G->self, fld::ad_moditems, 500989, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// if (self.netname == "") self.netname = "Arcane Key 1";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 500994, QSTR(68141, "Arcane Key 1"));
		}
		// self.ad_ckeyskin1 = self.ad_ckeyhudskin;
		QSETF(G->self, fld::ad_ckeyskin1, 500997, E(G->self)->ad_ckeyhudskin);
		// else if (self.spawnflags & ad_ITEM_CKEY2) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY2;
		QSETF(G->self, fld::ad_moditems, 501004, G->QVR_VRBITS0_HANDSTRACKED_);
		// if (self.netname == "") self.netname = "Arcane Key 2";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 501009, QSTR(68142, "Arcane Key 2"));
		}
		// else if (self.spawnflags & ad_ITEM_CKEY3) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY3;
		QSETF(G->self, fld::ad_moditems, 501016, G->FL_FORCEGRABBABLE_);
		// if (self.netname == "") self.netname = "Arcane Key 3";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 501021, QSTR(68143, "Arcane Key 3"));
		}
		// else if (self.spawnflags & ad_ITEM_CKEY4) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY4;
		QSETF(G->self, fld::ad_moditems, 501028, G->SPAWNFLAG_SF_SILENT_WAKEUP_);
		// if (self.netname == "") self.netname = "Arcane Key 4";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
		{
			QSETI(G->self, fld::netname, 501033, QSTR(68144, "Arcane Key 4"));
		}
		// else {
		// dprint("\b[CUSTOM KEY]\b Missing spawnflag key number!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(68145, "............ Missing spawnflag key number!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
		// self.ad_classtype = ad_CT_CUSTOMKEY;
	}
	QSETF(G->self, fld::ad_classtype, 501044, G->ad_CT_CUSTOMKEY);
	// self.items = ad_IT_KEY1 | ad_IT_KEY2;
	QSETF(G->self, fld::items, 501046, 393216.0f);
	// if (self.ad_message2 == "KEYGOLD") self.ad_part_active = ad_PARTICLE_STYLE_KEYGOLD;
	if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67530, "KEYGOLD")))
	{
		QSETF(G->self, fld::ad_part_active, 501051, G->ad_PARTICLE_STYLE_KEYGOLD);
		// else if (self.ad_message2 == "KEYSILVER") self.ad_part_active = ad_PARTICLE_STYLE_KEYSILVER;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67531, "KEYSILVER")))
	{
		QSETF(G->self, fld::ad_part_active, 501057, G->TOOCLOSE_CHARMER_DISTANCE_);
		// else if (self.ad_message2 == "KEYRED") self.ad_part_active = ad_PARTICLE_STYLE_KEYRED;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67532, "KEYRED")))
	{
		QSETF(G->self, fld::ad_part_active, 501063, G->ad_PARTICLE_STYLE_KEYRED);
		// else if (self.ad_message2 == "KEYGREEN") self.ad_part_active = ad_PARTICLE_STYLE_KEYGREEN;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67533, "KEYGREEN")))
	{
		QSETF(G->self, fld::ad_part_active, 501069, G->ad_PARTICLE_STYLE_KEYGREEN);
		// else if (self.ad_message2 == "KEYPURPLE") self.ad_part_active = ad_PARTICLE_STYLE_KEYPURPLE;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67534, "KEYPURPLE")))
	{
		QSETF(G->self, fld::ad_part_active, 501075, G->VR_HANDGUARD_MAIN_);
		// else if (self.ad_message2 == "KEYWHITE") self.ad_part_active = ad_PARTICLE_STYLE_KEYWHITE;
	}
	else if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(67535, "KEYWHITE")))
	{
		QSETF(G->self, fld::ad_part_active, 501081, G->ad_PARTICLE_STYLE_KEYWHITE);
		// else self.ad_part_active = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_part_active, 501084, 0.0f);
		// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_CENTER;
	}
	QSETF(G->self, fld::ad_respawn_style, 501086, 576.0f);
	// if (!self.ad_respawn_ofs) self.ad_respawn_ofs = '0 0 20';
	if (qvnot(E(G->self)->ad_respawn_ofs))
	{
		QSETV3(G->self, fld::ad_respawn_ofs, 501091, glm::vec3(0.0f, 0.0f, 20.0f));
	}
	// self.ad_message2 = "";
	QSETI(G->self, fld::ad_message2, 501093, QSTR(53418, ""));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:2589
void ad_item_custom_touch ()
{
	QCPP_ENTERF(10557, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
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
		QSETI(G->self, fld::touch, 501136, G->ad_SUB_Null);
		QSETI(G->self, fld::use, 501138, G->ad_SUB_Null);
		// self.think = ad_model_fade;
		QSETI(G->self, fld::think, 501140, G->ad_model_fade);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 501143, G->time + 0.100000001f);
		// self.ltime = self.nextthink;
		QSETF(G->self, fld::ltime, 501146, E(G->self)->nextthink);
		// self.wait = self.delay = 0;
		QSETF(G->self, fld::delay, 501148, 0.0f);
		QSETF(G->self, fld::wait, 501150, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501159, G->ad_MODEL_BROKEN);
	}
	// if (self.noise == "") self.noise = ad_AMMO_PICKUP;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501164, G->ad_AMMO_PICKUP);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_CUSTOMITEM;
	QSETF(G->self, fld::ad_classtype, 501170, G->ad_CT_CUSTOMITEM);
	// self.ad_classgroup = ad_CG_KEY;
	QSETF(G->self, fld::ad_classgroup, 501172, G->VR_GRENSHOT_KNOCK_MIN_);
	// if (self.netname == "") self.netname = "Custom Item";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501177, QSTR(68146, "Custom Item"));
	}
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_KEY;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 501182, G->VR_MELEE_TIPJUMP_);
	}
	// if (self.ad_part_active == ad_TRUE) ad_misc_particle_burst_setup();
	if (E(G->self)->ad_part_active == G->TRUE_)
	{
		qc::ad_misc_particle_burst_setup();
	}
	// self.ad_part_active = 0; // Must clear this afterward
	QSETF(G->self, fld::ad_part_active, 501188, 0.0f);
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 501196, F(OFS_RETURN));
	}
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		QSETF(G->self, fld::skin, 501202, E(G->self)->ad_exactskin);
		// else if (self.ad_randomskin > 1) self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else if (E(G->self)->ad_randomskin > 1.0f)
	{
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (E(G->self)->ad_randomskin + -1.0f));
		QSETF(G->self, fld::skin, 501213, F(OFS_RETURN));
	}
	// if (self.skin < 0) self.skin = 0; // Double check no negatives
	if (E(G->self)->skin < 0.0f)
	{
		QSETF(G->self, fld::skin, 501218, 0.0f);
	}
	// self.ad_touch2 = ad_item_custom_touch;
	QSETI(G->self, fld::ad_touch2, 501220, G->ad_item_custom_touch);
	// if (ad_CheckZeroVector(self.pos1)) self.ad_bbmins = ad_VEC_KEYS_MIN;
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::ad_bbmins, 501226, G->VEC_HULL_MIN_);
		// else self.ad_bbmins = self.pos1;
	}
	else
	{
		QSETV3(G->self, fld::ad_bbmins, 501230, E(G->self)->pos1);
		// if (ad_CheckZeroVector(self.pos2)) self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	}
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::ad_bbmaxs, 501236, G->VEC_HULL_MAX_);
		// else self.ad_bbmaxs = self.pos2;
	}
	else
	{
		QSETV3(G->self, fld::ad_bbmaxs, 501240, E(G->self)->pos2);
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
	qc::ad_centerprint3(G->other, QSTR(53988, "You got "), QI(QF(E(G->self)->netname)), QSTR(55947, "!"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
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
		QBUILTIN(qb::dprint, QSTR(68147, "....... No Rune type selected!?!\n"));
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
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 501309, QSTR(68148, "progs/key_rune1.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY1;
		QSETF(G->self, fld::ad_customkey, 501311, G->TRUE_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY2) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune2.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 501321, QSTR(68149, "progs/key_rune2.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY2;
		QSETF(G->self, fld::ad_customkey, 501323, G->VR_ATT_DAGGER_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY3) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune3.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 501333, QSTR(68150, "progs/key_rune3.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY3;
		QSETF(G->self, fld::ad_customkey, 501335, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY4) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune4.mdl";
		if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
		{
			QSETI(G->self, fld::mdl, 501345, QSTR(68151, "progs/key_rune4.mdl"));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY4;
		QSETF(G->self, fld::ad_customkey, 501347, G->FL_CLIENT_);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "misc/runekey.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501354, QSTR(53961, "misc/runekey.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_touch2 = ad_sigil_touch;
	QSETI(G->self, fld::ad_touch2, 501358, G->ad_sigil_touch);
	// self.ad_classtype = ad_CT_RUNEKEY;
	QSETF(G->self, fld::ad_classtype, 501360, G->ad_CT_RUNEKEY);
	// self.ad_classgroup = ad_CG_RUNE;
	QSETF(G->self, fld::ad_classgroup, 501362, G->ad_CG_RUNE);
	// if (self.netname == "") self.netname = "The Rune";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501367, QSTR(68152, "The Rune"));
	}
	// self.ad_part_active = ad_PARTICLE_STYLE_SIGIL;
	QSETF(G->self, fld::ad_part_active, 501369, G->VR_SA_BEHIND_);
	// self.ad_bbmins = ad_VEC_KEYS_MIN;
	QSETV3(G->self, fld::ad_bbmins, 501371, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 501373, G->VEC_HULL_MAX_);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_RUNE;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 501378, G->VR_MELEE_TIPJUMP_);
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501380, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 501382, glm::vec3(0.0f, 0.0f, 16.0f));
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
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501420, QSTR(68153, "progs/artifact_tome.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "misc/medkey.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501427, QSTR(53960, "misc/medkey.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_ARTTOME;
	QSETF(G->self, fld::ad_classtype, 501431, G->ad_CT_ARTTOME);
	// self.ad_classgroup = ad_CG_ARTIFACT;
	QSETF(G->self, fld::ad_classgroup, 501433, G->VR_BUZZ_FLING_);
	// self.ad_moditems = 0;
	QSETF(G->self, fld::ad_moditems, 501435, 0.0f);
	// if (self.netname == "") self.netname = "Tome of Power";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501440, QSTR(68154, "Tome of Power"));
	}
	// self.ad_touch2 = ad_tomeofpower_touch;
	QSETI(G->self, fld::ad_touch2, 501442, G->ad_tomeofpower_touch);
	// self.ad_bbmins = ad_VEC_POWR_MIN;
	QSETV3(G->self, fld::ad_bbmins, 501444, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_POWR_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 501446, G->VEC_HULL_MAX_);
	// self.ad_part_active = ad_PARTICLE_STYLE_TOMEOFP;
	QSETF(G->self, fld::ad_part_active, 501448, G->VR_GRENSHOT_KNOCK_MIN_);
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
		QSETF(G->other, fld::ad_invisible_time, 501455, 1.0f);
		// if (self.cnt < 0) other.ad_invisible_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_invisible_finished, 501460, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_invisible_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_invisible_finished, 501465, G->time + E(G->self)->cnt);
			// other.ad_invisible_sound = time + 1;
		}
		QSETF(G->other, fld::ad_invisible_sound, 501468, G->time + 1.0f);
		// else if (self.ad_classtype == ad_CT_ARTPENT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTPENT)
	{
		// other.ad_invincible_time = 1;
		QSETF(G->other, fld::ad_invincible_time, 501474, 1.0f);
		// if (self.cnt < 0) other.ad_invincible_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_invincible_finished, 501479, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_invincible_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_invincible_finished, 501484, G->time + E(G->self)->cnt);
			// ad_ResetDebuffSystem(other);
		}
		qc::ad_ResetDebuffSystem(G->other);
		// else if (self.ad_classtype == ad_CT_ARTSUIT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTSUIT)
	{
		// other.ad_rad_time = 1;
		QSETF(G->other, fld::ad_rad_time, 501492, 1.0f);
		// if (self.cnt < 0) other.ad_radsuit_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_radsuit_finished, 501497, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_radsuit_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_radsuit_finished, 501502, G->time + E(G->self)->cnt);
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
		QSETF(G->other, fld::super_time, 501522, 1.0f);
		// if (self.cnt < 0) other.super_damage_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::super_damage_finished, 501527, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.super_damage_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::super_damage_finished, 501532, G->time + E(G->self)->cnt);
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
		QSETF(G->other, fld::ad_sharpshoot_time, 501548, 1.0f);
		// if (self.cnt < 0) other.ad_sharpshoot_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_sharpshoot_finished, 501553, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_sharpshoot_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_sharpshoot_finished, 501558, G->time + E(G->self)->cnt);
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
		QSETF(G->other, fld::ad_nailpiercer_time, 501574, 1.0f);
		// if (self.cnt < 0) other.ad_nailpiercer_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_nailpiercer_finished, 501579, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_nailpiercer_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_nailpiercer_finished, 501584, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTAIRTANK) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTAIRTANK)
	{
		// other.ad_airtank_time = 1;
		QSETF(G->other, fld::ad_airtank_time, 501590, 1.0f);
		// if (self.cnt < 0) other.ad_airtank_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_airtank_finished, 501595, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_airtank_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_airtank_finished, 501600, G->time + E(G->self)->cnt);
			// other.ad_airtank_sound = time + 2;
		}
		QSETF(G->other, fld::ad_airtank_sound, 501603, G->time + 2.0f);
		// if (self.spawnflags & ad_AIRTANK_SILENT) other.ad_airtank_silent = ad_TRUE;
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			QSETF(G->other, fld::ad_airtank_silent, 501609, G->TRUE_);
			// else other.ad_airtank_silent = ad_FALSE;
		}
		else
		{
			QSETF(G->other, fld::ad_airtank_silent, 501612, 0.0f);
			// other.ad_airtank_volume = self.volume;
		}
		QSETF(G->other, fld::ad_airtank_volume, 501615, E(G->self)->volume);
		// other.ad_airtank_outwater = self.distance;
		QSETF(G->other, fld::ad_airtank_outwater, 501618, E(G->self)->distance);
		// ad_ResetDebuffPoisoned(other);
		qc::ad_ResetDebuffPoisoned(G->other);
		// else if (self.ad_classtype == ad_CT_ARTLAVASHIELD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTLAVASHIELD)
	{
		// other.ad_lavashield_time = 1;
		QSETF(G->other, fld::ad_lavashield_time, 501626, 1.0f);
		// other.ad_lavashield_volume = self.volume;
		QSETF(G->other, fld::ad_lavashield_volume, 501629, E(G->self)->volume);
		// if (self.cnt < 0) other.ad_lavashield_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_lavashield_finished, 501634, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_lavashield_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_lavashield_finished, 501639, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTBLASTBELT) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTBLASTBELT)
	{
		// other.ad_blastbelt_time = 1;
		QSETF(G->other, fld::ad_blastbelt_time, 501645, 1.0f);
		// other.ad_blastbelt_volume = self.volume;
		QSETF(G->other, fld::ad_blastbelt_volume, 501648, E(G->self)->volume);
		// if (self.cnt < 0) other.ad_blastbelt_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_blastbelt_finished, 501653, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_blastbelt_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_blastbelt_finished, 501658, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTJUMPBOOTS) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTJUMPBOOTS)
	{
		// other.ad_jumpboots_time = 1;
		QSETF(G->other, fld::ad_jumpboots_time, 501664, 1.0f);
		// if (self.cnt < 0) other.ad_jumpboots_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_finished, 501669, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_jumpboots_finished = time + self.cnt;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_finished, 501674, G->time + E(G->self)->cnt);
			// other.ad_jumpboots_airlvl = 0;
		}
		QSETF(G->other, fld::ad_jumpboots_airlvl, 501676, 0.0f);
		// if (self.count < 0) other.ad_jumpboots_airmax = -1;
		if (E(G->self)->count < 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_airmax, 501681, -1.0f);
			// else if (self.count > 0) other.ad_jumpboots_airmax = self.count;
		}
		else if (E(G->self)->count > 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_airmax, 501688, E(G->self)->count);
			// else other.ad_jumpboots_airmax = other.ad_jumpboots_airmax + 1;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_airmax, 501693, E(G->other)->ad_jumpboots_airmax + 1.0f);
			// if (other.ad_jumpboots_airmax > ad_ART_JUMPBOOTS_AIRMAX)
		}
		if (E(G->other)->ad_jumpboots_airmax > G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// other.ad_jumpboots_airmax = ad_ART_JUMPBOOTS_AIRMAX;
			QSETF(G->other, fld::ad_jumpboots_airmax, 501698, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// if (self.height > 0) other.ad_jumpboots_height = self.height;
		if (E(G->self)->height > 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_height, 501704, E(G->self)->height);
			// else other.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_height, 501707, G->ad_ART_JUMPHEIGHT);
			// if (self.distance > 0) other.ad_jumpboots_forward = self.distance;
		}
		if (E(G->self)->distance > 0.0f)
		{
			QSETF(G->other, fld::ad_jumpboots_forward, 501713, E(G->self)->distance);
			// else other.ad_jumpboots_forward = 0;
		}
		else
		{
			QSETF(G->other, fld::ad_jumpboots_forward, 501716, 0.0f);
			// else return;
		}
	}
	else
	{
		QCPP_LEAVE(); return;
		// sprint (other, "You got the ");
	}
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other,"\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
	// other.items = other.items | VR_AD_ArtifactItems(self);
	t0 = E(G->other)->items;
	t0 = (float)((int)t0 | (int)qc::VR_AD_ArtifactItems(G->self));
	QSETF(G->other, fld::items, 501745, t0);
	// other.ad_moditems = other.ad_moditems | self.ad_moditems;
	t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
	QSETF(G->other, fld::ad_moditems, 501750, t0);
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
	QSETI(G->self, fld::ad_touch2, 501762, G->ad_artifact_touch);
	// self.ad_classgroup = ad_CG_ARTIFACT;
	QSETF(G->self, fld::ad_classgroup, 501764, G->VR_BUZZ_FLING_);
	// self.ad_bbmins = ad_VEC_POWR_MIN;
	QSETV3(G->self, fld::ad_bbmins, 501766, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_POWR_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 501768, G->VEC_HULL_MAX_);
	// if (self.cnt < 0) self.cnt = ad_POWERUP_VANIA;
	if (E(G->self)->cnt < 0.0f)
	{
		QSETF(G->self, fld::cnt, 501773, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// else if (self.cnt == 0) self.cnt = ad_POWERUP_TIMER;
	}
	else if (E(G->self)->cnt == 0.0f)
	{
		QSETF(G->self, fld::cnt, 501779, G->IID_LAVA_NAILGUN_);
	}
	// if (self.ad_exactskin < 1) self.ad_exactskin = 0;
	if (E(G->self)->ad_exactskin < 1.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 501784, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	t1 = QCPP_ADDRESS(G->self, fld::skin, 501787);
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
			QSETF(G->self, fld::ad_respawn_time, 501799, G->VR_GRENSHOT_KNOCK_MIN_);
			// else self.ad_respawn_time = ad_RESPAWN_ARTIFACT1;
		}
		else
		{
			QSETF(G->self, fld::ad_respawn_time, 501802, G->VR_MELEE_TIPJUMP_);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501814, QSTR(68155, "progs/artifact_envsuit.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTSUIT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501821, G->ad_SOUND_ARTSUIT1);
	}
	// self.noise2 = ad_SOUND_EMPTY;  // not used (activation sound)
	QSETI(G->self, fld::noise2, 501823, G->ad_SOUND_EMPTY);
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTSUIT2));
	QSETI(G->self, fld::noise1, 501827, G->ad_SOUND_ARTSUIT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSUIT2);
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// if (self.netname == "") self.netname = "Environment Suit";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501836, QSTR(68156, "Environment Suit"));
	}
	// self.items = ad_IT_SUIT;
	QSETF(G->self, fld::items, 501838, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTSUIT;
	QSETF(G->self, fld::ad_classtype, 501840, G->ad_CT_ARTSUIT);
	// self.ad_part_active = ad_PARTICLE_STYLE_SUIT;
	QSETF(G->self, fld::ad_part_active, 501842, G->MAX_CHARMER_DISTANCE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501844, 514.0f);
	// self.ad_respawn_ofs = '0 0 28';
	QSETV3(G->self, fld::ad_respawn_ofs, 501846, glm::vec3(0.0f, 0.0f, 28.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501858, QSTR(68158, "progs/artifact_invis.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTINV1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501865, G->ad_SOUND_ARTINV1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTINV2));
	QSETI(G->self, fld::noise1, 501869, G->ad_SOUND_ARTINV2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTINV2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTINV3));
	QSETI(G->self, fld::noise2, 501873, G->ad_SOUND_ARTINV3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTINV3);
	// if (self.netname == "") self.netname = "Ring of Shadows";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501880, QSTR(54007, "Ring of Shadows"));
	}
	// self.items = ad_IT_INVISIBILITY;
	QSETF(G->self, fld::items, 501882, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTINVS;
	QSETF(G->self, fld::ad_classtype, 501884, G->ad_CT_ARTINVS);
	// self.ad_part_active = ad_PARTICLE_STYLE_SRING;
	QSETF(G->self, fld::ad_part_active, 501886, G->ad_PARTICLE_STYLE_SRING);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501888, 513.0f);
	// self.ad_respawn_ofs = '0 0 6';
	QSETV3(G->self, fld::ad_respawn_ofs, 501890, glm::vec3(0.0f, 0.0f, 6.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501898, QSTR(68159, "progs/artifact_pent.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTPENT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501905, G->ad_SOUND_ARTPENT1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTPENT2));
	QSETI(G->self, fld::noise1, 501909, G->ad_SOUND_ARTPENT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTPENT3));
	QSETI(G->self, fld::noise2, 501913, G->ad_SOUND_ARTPENT3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT3);
	// if (self.netname == "") self.netname = "Pentagram of Protection";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501920, QSTR(53998, "Pentagram of Protection"));
	}
	// self.items = ad_IT_INVULNERABILITY;
	QSETF(G->self, fld::items, 501922, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTPENT;
	QSETF(G->self, fld::ad_classtype, 501924, G->ad_CT_ARTPENT);
	// self.ad_part_active = ad_PARTICLE_STYLE_PENT;
	QSETF(G->self, fld::ad_part_active, 501926, G->ad_PARTICLE_STYLE_PENT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501928, 516.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 501930, glm::vec3(0.0f, 0.0f, 16.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501938, QSTR(68160, "progs/artifact_quad.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTQUAD1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501945, G->ad_SOUND_ARTQUAD1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTQUAD2));
	QSETI(G->self, fld::noise1, 501949, G->ad_SOUND_ARTQUAD2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTQUAD3));
	QSETI(G->self, fld::noise2, 501953, G->ad_SOUND_ARTQUAD3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD3);
	// if (self.netname == "") self.netname = "Quad Damage";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 501960, QSTR(54011, "Quad Damage"));
	}
	// self.items = ad_IT_QUAD;
	QSETF(G->self, fld::items, 501962, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTQUAD;
	QSETF(G->self, fld::ad_classtype, 501964, G->ad_CT_ARTQUAD);
	// self.ad_part_active = ad_PARTICLE_STYLE_QUAD;
	QSETF(G->self, fld::ad_part_active, 501966, G->ad_PARTICLE_STYLE_QUAD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 501968, 520.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 501970, glm::vec3(0.0f, 0.0f, 16.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 501978, QSTR(68161, "progs/artifact_sharp.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTSHARP1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 501985, G->ad_SOUND_ARTSHARP1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTSHARP2));
	QSETI(G->self, fld::noise1, 501989, G->ad_SOUND_ARTSHARP2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTSHARP3));
	QSETI(G->self, fld::noise2, 501993, G->ad_SOUND_ARTSHARP3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP3);
	// if (self.netname == "") self.netname = "Sharp Shooter";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 502000, QSTR(68162, "Sharp Shooter"));
	}
	// self.items = ad_IT_QUAD;
	QSETF(G->self, fld::items, 502002, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_moditems = ad_IT_ARTSHARP;
	QSETF(G->self, fld::ad_moditems, 502004, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTSHARP;
	QSETF(G->self, fld::ad_classtype, 502006, G->ad_CT_ARTSHARP);
	// self.ad_part_active = ad_PARTICLE_STYLE_SHARP;
	QSETF(G->self, fld::ad_part_active, 502008, G->QVR_CFX_INTO_GUN_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502010, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 502012, glm::vec3(0.0f, 0.0f, 16.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 502020, QSTR(68163, "progs/artifact_piercer.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTNAILP1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 502027, G->ad_SOUND_ARTNAILP1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTNAILP2));
	QSETI(G->self, fld::noise1, 502031, G->ad_SOUND_ARTNAILP2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTNAILP3));
	QSETI(G->self, fld::noise2, 502035, G->ad_SOUND_ARTNAILP3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP3);
	// if (self.netname == "") self.netname = "Nail Piercer";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 502042, QSTR(68164, "Nail Piercer"));
	}
	// self.items = ad_IT_QUAD;
	QSETF(G->self, fld::items, 502044, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_moditems = ad_IT_ARTPIERCE;
	QSETF(G->self, fld::ad_moditems, 502046, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTPIERCE;
	QSETF(G->self, fld::ad_classtype, 502048, G->ad_CT_ARTPIERCE);
	// self.ad_part_active = ad_PARTICLE_STYLE_PIERCE;
	QSETF(G->self, fld::ad_part_active, 502050, G->VR_THROW_MISSILE_SPEED_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502052, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 502054, glm::vec3(0.0f, 0.0f, 16.0f));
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 502062, QSTR(68165, "progs/artifact_airtank.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTAIRTANK1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 502069, G->ad_SOUND_ARTAIRTANK1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTAIRTANK2));
	QSETI(G->self, fld::noise1, 502073, G->ad_SOUND_ARTAIRTANK2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTAIRTANK3));
	QSETI(G->self, fld::noise2, 502077, G->ad_SOUND_ARTAIRTANK3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK3);
	// precache_sound ((self.noise3 = ad_SOUND_ARTAIRTANK3B));
	QSETI(G->self, fld::noise3, 502081, G->ad_SOUND_ARTAIRTANK3B);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK3B);
	// if (self.netname == "") self.netname = "Air Tank";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 502088, QSTR(68166, "Air Tank"));
	}
	// self.items = 0;
	QSETF(G->self, fld::items, 502090, 0.0f);
	// self.ad_moditems = ad_IT_ARTAIRTANK;
	QSETF(G->self, fld::ad_moditems, 502092, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// self.ad_classtype = ad_CT_ARTAIRTANK;
	QSETF(G->self, fld::ad_classtype, 502094, G->ad_CT_ARTAIRTANK);
	// self.ad_part_active = ad_PARTICLE_STYLE_AIRTANK;
	QSETF(G->self, fld::ad_part_active, 502096, G->ad_DEF_JUMPHEIGHT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502098, 520.0f);
	// self.ad_respawn_ofs = '0 0 20';
	QSETV3(G->self, fld::ad_respawn_ofs, 502100, glm::vec3(0.0f, 0.0f, 20.0f));
	// if (self.distance < 0) self.distance = 0;
	if (E(G->self)->distance < 0.0f)
	{
		QSETF(G->self, fld::distance, 502105, 0.0f);
		// else self.distance = 1;
	}
	else
	{
		QSETF(G->self, fld::distance, 502108, 1.0f);
		// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	}
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502113, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502118, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502124, 1.0f);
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
	QSETF(G->self, fld::skin, 502128, 0.0f);
	QSETF(G->self, fld::ad_exactskin, 502130, 0.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 502138, QSTR(68167, "progs/artifact_lavashield.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTLSHIELD1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 502145, G->ad_SOUND_ARTLSHIELD1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTLSHIELD2));
	QSETI(G->self, fld::noise1, 502149, G->ad_SOUND_ARTLSHIELD2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTLSHIELD3));
	QSETI(G->self, fld::noise2, 502153, G->ad_SOUND_ARTLSHIELD3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD3);
	// if (self.netname == "") self.netname = "Aegis of Chthon";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 502160, QSTR(68168, "Aegis of Chthon"));
	}
	// self.items = 0;
	QSETF(G->self, fld::items, 502162, 0.0f);
	// self.ad_moditems = ad_IT_ARTLAVASHIELD;
	QSETF(G->self, fld::ad_moditems, 502164, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// self.ad_classtype = ad_CT_ARTLAVASHIELD;
	QSETF(G->self, fld::ad_classtype, 502166, G->ad_CT_ARTLAVASHIELD);
	// self.ad_part_active = ad_PARTICLE_STYLE_LAVASHIELD;
	QSETF(G->self, fld::ad_part_active, 502168, G->VR_WALLTORCH_KNOCK_SPEED_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502170, 516.0f);
	// self.ad_respawn_ofs = '0 0 16';
	QSETV3(G->self, fld::ad_respawn_ofs, 502172, glm::vec3(0.0f, 0.0f, 16.0f));
	// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502177, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502182, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502188, 1.0f);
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
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 502196, QSTR(68169, "progs/artifact_blastbelt.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = ad_SOUND_ARTBLASTBELT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 502203, G->ad_SOUND_ARTBLASTBELT1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTBLASTBELT2));
	QSETI(G->self, fld::noise1, 502207, G->ad_SOUND_ARTBLASTBELT2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTBLASTBELT3));
	QSETI(G->self, fld::noise2, 502211, G->ad_SOUND_ARTBLASTBELT3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT3);
	// if (self.netname == "") self.netname = "Blast Belt";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53418, "")))
	{
		QSETI(G->self, fld::netname, 502218, QSTR(68170, "Blast Belt"));
	}
	// self.items = 0;
	QSETF(G->self, fld::items, 502220, 0.0f);
	// self.ad_moditems = ad_IT_ARTBLASTBELT;
	QSETF(G->self, fld::ad_moditems, 502222, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTBLASTBELT;
	QSETF(G->self, fld::ad_classtype, 502224, G->ad_CT_ARTBLASTBELT);
	// self.ad_respawn_ofs = '0 0 8';
	QSETV3(G->self, fld::ad_respawn_ofs, 502226, glm::vec3(0.0f, 0.0f, 8.0f));
	// self.ad_part_active = ad_PARTICLE_STYLE_BLASTBELT;
	QSETF(G->self, fld::ad_part_active, 502228, G->ad_PARTICLE_STYLE_BLASTBELT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502230, 520.0f);
	// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502235, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502240, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502246, 1.0f);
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
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_jumpboots.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 502254, QSTR(68171, "progs/artifact_jumpboots.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise  = ad_SOUND_ARTJUMPBOOTS1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 502261, G->ad_SOUND_ARTJUMPBOOTS1);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound ((self.noise1 = ad_SOUND_ARTJUMPBOOTS2));
	QSETI(G->self, fld::noise1, 502265, G->ad_SOUND_ARTJUMPBOOTS2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTJUMPBOOTS3A)); // First jump
	QSETI(G->self, fld::noise2, 502269, G->ad_SOUND_ARTJUMPBOOTS3A);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3A);
	// precache_sound ((self.noise3 = ad_SOUND_ARTJUMPBOOTS3B)); // Second
	QSETI(G->self, fld::noise3, 502273, G->ad_SOUND_ARTJUMPBOOTS3B);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3B);
	// precache_sound ((self.noise4 = ad_SOUND_ARTJUMPBOOTS3C)); // No more
	QSETI(G->self, fld::noise4, 502277, G->ad_SOUND_ARTJUMPBOOTS3C);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3C);
	// self.items = 0;
	QSETF(G->self, fld::items, 502281, 0.0f);
	// self.ad_moditems = ad_IT_ARTJUMPBOOTS;
	QSETF(G->self, fld::ad_moditems, 502283, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTJUMPBOOTS;
	QSETF(G->self, fld::ad_classtype, 502285, G->ad_CT_ARTJUMPBOOTS);
	// self.ad_part_active = ad_PARTICLE_STYLE_JUMPBOOTS;
	QSETF(G->self, fld::ad_part_active, 502287, G->ad_PARTICLE_STYLE_JUMPBOOTS);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_respawn_style, 502289, 513.0f);
	// self.ad_respawn_ofs = '0 0 10';
	QSETV3(G->self, fld::ad_respawn_ofs, 502291, glm::vec3(0.0f, 0.0f, 10.0f));
	// if (self.count < -1 || self.count > ad_ART_JUMPBOOTS_AIRMAX) self.count = 1;
	t0 = QI(E(G->self)->count < -1.0f);
	if (!t0)
	{
		t1 = E(G->self)->count > G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::count, 502300, 1.0f);
	}
	// if (self.count == 2) self.netname = "Jump Boots +2";
	switch (qcpp_case(E(G->self)->count))
	{
	case 2:
		QSETI(G->self, fld::netname, 502305, QSTR(68172, "Jump Boots +2"));
		// else if (self.count == 3) self.netname = "Jump Boots +3";
		break;
	case 3:
		QSETI(G->self, fld::netname, 502311, QSTR(68173, "Jump Boots +3"));
		// else if (self.count == 4) self.netname = "Jump Boots +4";
		break;
	case 4:
		QSETI(G->self, fld::netname, 502317, QSTR(68174, "Jump Boots +4"));
		// else self.netname = "Jump Boots";
		break;
	default:
		QSETI(G->self, fld::netname, 502320, QSTR(68175, "Jump Boots"));
		// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
		break;
	}
	if (E(G->self)->cnt <= 0.0f)
	{
		QSETF(G->self, fld::cnt, 502325, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 502330, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (E(G->self)->volume < 0.100000001f)
	{
		QSETF(G->self, fld::volume, 502336, 1.0f);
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
		qc::sprint(ad_backent, QSTR(54014, ", "));
	}
	// if (ad_backtext1 != "") sprint (ad_backent, ad_backtext1);
	if (QI(QCPP_SNE(ad_backtext1, QSTR(53418, ""))))
	{
		qc::sprint(ad_backent, ad_backtext1);
	}
	// if (ad_backtext2 != "") sprint (ad_backent, ad_backtext2);
	if (QI(QCPP_SNE(ad_backtext2, QSTR(53418, ""))))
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
	qc::sprint(G->other, QSTR(54013, "You get "));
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
			QSETF(G->other, fld::items, 502379, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "ShadowAxe", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68176, "ShadowAxe"), QSTR(53418, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			QSETF(G->other, fld::ad_moditems, 502389, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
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
			QSETF(G->other, fld::items, 502406, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "SG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68177, "SG"), QSTR(53418, ""), ad_acount);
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
			QSETF(G->other, fld::items, 502426, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "WidowMaker", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68178, "WidowMaker"), QSTR(53418, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			QSETF(G->other, fld::ad_moditems, 502436, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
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
				QSETF(G->other, fld::items, 502454, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
				// ad_acount = ad_BackpackText(other, "SSG", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, QSTR(68179, "SSG"), QSTR(53418, ""), ad_acount);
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
			QSETF(G->other, fld::items, 502474, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "NG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68180, "NG"), QSTR(53418, ""), ad_acount);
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
			QSETF(G->other, fld::items, 502494, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "SNG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68181, "SNG"), QSTR(53418, ""), ad_acount);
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
			QSETF(G->other, fld::items, 502514, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "GL", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68182, "GL"), QSTR(53418, ""), ad_acount);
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
			QSETF(G->other, fld::items, 502534, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "RL", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68183, "RL"), QSTR(53418, ""), ad_acount);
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
			QSETF(G->other, fld::items, 502554, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "PlasmaGun", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68184, "PlasmaGun"), QSTR(53418, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			QSETF(G->other, fld::ad_moditems, 502564, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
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
				QSETF(G->other, fld::items, 502582, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
				// ad_acount = ad_BackpackText(other, "LG", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, QSTR(68185, "LG"), QSTR(53418, ""), ad_acount);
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
			QSETI(G->self, fld::netname, 502599, QSTR(68111, "Plasma Gun"));
			// else if (self.items & ad_IT_LIGHTNING) self.netname = "Thunderbolt";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502606, QSTR(54114, "Thunderbolt"));
			// else if (self.items & ad_IT_ROCKET_LAUNCHER) self.netname = "Rocket Launcher";
		}
		else if ((float)((int)E(G->self)->items & (int)G->FL_MONSTER_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502613, QSTR(54109, "Rocket Launcher"));
			// else if (self.items & ad_IT_GRENADE_LAUNCHER) self.netname = "Grenade Launcher";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502620, QSTR(54103, "Grenade Launcher"));
			// else if (self.items & ad_IT_SUPER_NAILGUN) self.netname = "Super Nailgun";
		}
		else if ((float)((int)E(G->self)->items & (int)G->FL_CLIENT_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502627, QSTR(54099, "Super Nailgun"));
			// else if (self.items & ad_IT_NAILGUN) self.netname = "Nailgun";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QSETI(G->self, fld::netname, 502634, QSTR(54095, "Nailgun"));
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
				QSETI(G->self, fld::netname, 502645, QSTR(68186, "Widow Maker Shotgun"));
				// else if (self.items & ad_IT_SUPER_SHOTGUN) self.netname = "Double-barrelled Shotgun";
			}
			else if ((float)((int)E(G->self)->items & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QSETI(G->self, fld::netname, 502652, QSTR(54091, "Double-barrelled Shotgun"));
				// else if (self.items & ad_IT_SHOTGUN) self.netname = "Shotgun";
			}
			else if ((float)((int)E(G->self)->items & (int)G->TRUE_) != 0.0f)
			{
				QSETI(G->self, fld::netname, 502659, QSTR(54088, "Shotgun"));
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
					QSETI(G->self, fld::netname, 502670, QSTR(68108, "Shadow Axe"));
					// else if (self.items & ad_IT_AXE) self.netname = "Axe";
				}
				else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
				{
					QSETI(G->self, fld::netname, 502677, QSTR(54081, "Axe"));
					// else self.netname = "";
				}
				else
				{
					QSETI(G->self, fld::netname, 502680, QSTR(53418, ""));
					// if ((other.items & self.items) == 0 && self.netname != "") {
				}
			}
		}
		t1 = E(G->self)->items;
		t0 = (float)((int)E(G->other)->items & (int)t1) == 0.0f;
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(G->self)->netname, QSTR(53418, ""));
		}
		if (t0 && t1)
		{
			// other.items = other.items | self.items;
			t0 = (float)((int)E(G->other)->items | (int)E(G->self)->items);
			QSETF(G->other, fld::items, 502694, t0);
			// other.ad_moditems = other.ad_moditems | self.ad_moditems;
			t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
			QSETF(G->other, fld::ad_moditems, 502699, t0);
			// ad_acount = ad_BackpackText(other, "the", self.netname, ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68187, "the"), QI(QF(E(G->self)->netname)), ad_acount);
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
			QSETF(G->self, fld::ammo_shells, 502719, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_NAILS) self.ammo_nails = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_nails, 502730, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.ammo_rockets = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_rockets, 502741, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_CELLS) self.ammo_cells = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::ammo_cells, 502752, F(OFS_RETURN));
		}
		// if (self.armortype == 1) self.armorvalue = rint(1 + random()*self.count);
		if (E(G->self)->armortype == 1.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			QSETF(G->self, fld::armorvalue, 502762, F(OFS_RETURN));
		}
		// if (self.ammo_shells > 0) {
	}
	if (E(G->self)->ammo_shells > 0.0f)
	{
		// other.ammo_shells = other.ammo_shells + self.ammo_shells;
		t0 = E(G->other)->ammo_shells + E(G->self)->ammo_shells;
		QSETF(G->other, fld::ammo_shells, 502770, t0);
		// other.items = other.items | ad_IT_SHELLS;
		QSETF(G->other, fld::items, 502774, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// ad_s = ftos(self.ammo_shells);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_shells);
		// ad_acount = ad_BackpackText(other, ad_s, " shells", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54015, " shells"), ad_acount);
	}
	// if (self.ammo_nails > 0) {
	if (E(G->self)->ammo_nails > 0.0f)
	{
		// other.ammo_nails = other.ammo_nails + self.ammo_nails;
		t0 = E(G->other)->ammo_nails + E(G->self)->ammo_nails;
		QSETF(G->other, fld::ammo_nails, 502791, t0);
		// other.items = other.items | ad_IT_NAILS;
		QSETF(G->other, fld::items, 502795, (float)((int)E(G->other)->items | (int)G->FL_ONGROUND_));
		// ad_s = ftos(self.ammo_nails);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_nails);
		// ad_acount = ad_BackpackText(other, ad_s, " nails", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54016, " nails"), ad_acount);
	}
	// if (self.ammo_rockets > 0) {
	if (E(G->self)->ammo_rockets > 0.0f)
	{
		// other.ammo_rockets = other.ammo_rockets + self.ammo_rockets;
		t0 = E(G->other)->ammo_rockets + E(G->self)->ammo_rockets;
		QSETF(G->other, fld::ammo_rockets, 502812, t0);
		// other.items = other.items | ad_IT_ROCKETS;
		QSETF(G->other, fld::items, 502816, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// ad_s = ftos(self.ammo_rockets);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_rockets);
		// ad_acount = ad_BackpackText(other, ad_s, " rockets", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54017, " rockets"), ad_acount);
	}
	// if (self.ammo_cells > 0) {
	if (E(G->self)->ammo_cells > 0.0f)
	{
		// other.ammo_cells = other.ammo_cells + self.ammo_cells;
		t0 = E(G->other)->ammo_cells + E(G->self)->ammo_cells;
		QSETF(G->other, fld::ammo_cells, 502833, t0);
		// other.items = other.items | ad_IT_CELLS;
		QSETF(G->other, fld::items, 502837, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		// ad_s = ftos(self.ammo_cells);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_cells);
		// ad_acount = ad_BackpackText(other, ad_s, " cells", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(54018, " cells"), ad_acount);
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
				QSETF(G->other, fld::armortype, 502868, E(G->self)->armortype);
				// other.armorvalue = self.armorvalue;
				QSETF(G->other, fld::armorvalue, 502871, E(G->self)->armorvalue);
				// other.items = other.items - (other.items & ad_IT_ALLARMOR);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->ad_IT_ALLARMOR);
				QSETF(G->other, fld::items, 502877, t0);
				// other.items = other.items + (self.items & ad_IT_ALLARMOR);
				t0 = E(G->other)->items + (float)((int)E(G->self)->items & (int)G->ad_IT_ALLARMOR);
				QSETF(G->other, fld::items, 502883, t0);
				// ad_acount = ad_BackpackText(other, "armor upgraded", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, QSTR(68188, "armor upgraded"), QSTR(53418, ""), ad_acount);
			}
			// else {
			// other.armorvalue = other.armorvalue + self.armorvalue;
		}
		else
		{
			t0 = E(G->other)->armorvalue + E(G->self)->armorvalue;
			QSETF(G->other, fld::armorvalue, 502895, t0);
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
					QSETF(G->other, fld::items, 502912, t0);
					// other.items = other.items | ad_IT_ARMOR2;
					QSETF(G->other, fld::items, 502916, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_HANDSTRACKED_));
					// other.armortype = ad_ARMOR_YEL_TYPE;
					QSETF(G->other, fld::armortype, 502918, G->VR_MELEE_POMMEL_SWORD_);
				}
				// else if (self.armortype == ad_ARMOR_RED_TYPE) {
			}
			else if (E(G->self)->armortype == G->VR_MELEE_RELOAD_DOWN_)
			{
				// other.items = other.items - (other.items & ad_IT_ARMOR1);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
				QSETF(G->other, fld::items, 502928, t0);
				// other.items = other.items - (other.items & ad_IT_ARMOR2);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_HANDSTRACKED_);
				QSETF(G->other, fld::items, 502934, t0);
				// other.items = other.items | ad_IT_ARMOR3;
				QSETF(G->other, fld::items, 502938, (float)((int)E(G->other)->items | (int)G->FL_FORCEGRABBABLE_));
				// other.armortype = ad_ARMOR_RED_TYPE;
				QSETF(G->other, fld::armortype, 502940, G->VR_MELEE_RELOAD_DOWN_);
				// else if (other.armortype == 0 ) {
			}
			else if (E(G->other)->armortype == 0.0f)
			{
				// other.items = other.items | ad_IT_ARMOR1;
				QSETF(G->other, fld::items, 502948, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
				// other.armortype = ad_ARMOR_GRN_TYPE;
				QSETF(G->other, fld::armortype, 502950, G->VR_BLADE_FROM_CLUB_);
			}
			// if (self.armorvalue > 0) {
			if (E(G->self)->armorvalue > 0.0f)
			{
				// ad_s = ftos(self.armorvalue);
				ad_s = QBUILTINI(qb::ftos, E(G->self)->armorvalue);
				// ad_acount = ad_BackpackText(other, ad_s, " armor shards", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other, ad_s, QSTR(68189, " armor shards"), ad_acount);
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
			QSETF(G->other, fld::items, 502972, (float)((int)E(G->other)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
			// ad_acount = ad_BackpackText(other, "Silver Key", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68190, "Silver Key"), QSTR(53418, ""), ad_acount);
		}
		// if (self.items & ad_IT_KEY2) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_KEY2;
			QSETF(G->other, fld::items, 502986, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
			// ad_acount = ad_BackpackText(other, "Gold Key", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68191, "Gold Key"), QSTR(53418, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY1;
			QSETF(G->other, fld::ad_moditems, 503000, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
			// other.ad_ckeyname1 = self.ad_ckeyname1;
			QSETI(G->other, fld::ad_ckeyname1, 503003, E(G->self)->ad_ckeyname1);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname1, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname1)), QSTR(53418, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY2) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY2;
			QSETF(G->other, fld::ad_moditems, 503017, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_HANDSTRACKED_));
			// other.ad_ckeyname2 = self.ad_ckeyname2;
			QSETI(G->other, fld::ad_ckeyname2, 503020, E(G->self)->ad_ckeyname2);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname2, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname2)), QSTR(53418, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY3) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY3;
			QSETF(G->other, fld::ad_moditems, 503034, (float)((int)E(G->other)->ad_moditems | (int)G->FL_FORCEGRABBABLE_));
			// other.ad_ckeyname3 = self.ad_ckeyname3;
			QSETI(G->other, fld::ad_ckeyname3, 503037, E(G->self)->ad_ckeyname3);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname3, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname3)), QSTR(53418, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY4) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY4;
			QSETF(G->other, fld::ad_moditems, 503051, (float)((int)E(G->other)->ad_moditems | (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
			// other.ad_ckeyname4 = self.ad_ckeyname4;
			QSETI(G->other, fld::ad_ckeyname4, 503054, E(G->self)->ad_ckeyname4);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname4, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QI(QF(E(G->self)->ad_ckeyname4)), QSTR(53418, ""), ad_acount);
		}
		// if (coop > 0) {
	}
	if (G->coop > 0.0f)
	{
		// if (self.items & ad_IT_INVISIBILITY) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_INVISIBILITY;
			QSETF(G->other, fld::items, 503070, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			// ad_acount = ad_BackpackText(other, "InvRing", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68192, "InvRing"), QSTR(53418, ""), ad_acount);
			// other.ad_invisible_finished = self.ad_invisible_finished;
			QSETF(G->other, fld::ad_invisible_finished, 503079, E(G->self)->ad_invisible_finished);
			// other.ad_invisible_time = self.ad_invisible_time;
			QSETF(G->other, fld::ad_invisible_time, 503082, E(G->self)->ad_invisible_time);
			// other.ad_invisible_sound = self.ad_invisible_sound;
			QSETF(G->other, fld::ad_invisible_sound, 503085, E(G->self)->ad_invisible_sound);
		}
		// if (self.items & ad_IT_SUIT) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_SUIT;
			QSETF(G->other, fld::items, 503093, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "EnvSuit", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68193, "EnvSuit"), QSTR(53418, ""), ad_acount);
			// other.ad_radsuit_finished = self.ad_radsuit_finished;
			QSETF(G->other, fld::ad_radsuit_finished, 503102, E(G->self)->ad_radsuit_finished);
			// other.ad_rad_time = self.ad_rad_time;
			QSETF(G->other, fld::ad_rad_time, 503105, E(G->self)->ad_rad_time);
		}
		// if (self.items & ad_IT_QUAD) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_QUAD;
			QSETF(G->other, fld::items, 503113, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "QuadDam", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68194, "QuadDam"), QSTR(53418, ""), ad_acount);
			// other.super_damage_finished = self.super_damage_finished;
			QSETF(G->other, fld::super_damage_finished, 503122, E(G->self)->super_damage_finished);
			// other.super_time = self.super_time;
			QSETF(G->other, fld::super_time, 503125, E(G->self)->super_time);
			// other.ad_super_sound = self.ad_super_sound;
			QSETF(G->other, fld::ad_super_sound, 503128, E(G->self)->ad_super_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTSHARP) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTSHARP;
			QSETF(G->other, fld::ad_moditems, 503136, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "ShpShoot", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68195, "ShpShoot"), QSTR(53418, ""), ad_acount);
			// other.ad_sharpshoot_finished = self.ad_sharpshoot_finished;
			QSETF(G->other, fld::ad_sharpshoot_finished, 503145, E(G->self)->ad_sharpshoot_finished);
			// other.ad_sharpshoot_time = self.ad_sharpshoot_time;
			QSETF(G->other, fld::ad_sharpshoot_time, 503148, E(G->self)->ad_sharpshoot_time);
			// other.ad_sharpshooter_sound = self.ad_sharpshooter_sound;
			QSETF(G->other, fld::ad_sharpshooter_sound, 503151, E(G->self)->ad_sharpshooter_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTPIERCE) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTPIERCE;
			QSETF(G->other, fld::ad_moditems, 503159, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "Piercer", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68196, "Piercer"), QSTR(53418, ""), ad_acount);
			// other.ad_nailpiercer_finished = self.ad_nailpiercer_finished;
			QSETF(G->other, fld::ad_nailpiercer_finished, 503168, E(G->self)->ad_nailpiercer_finished);
			// other.ad_nailpiercer_time = self.ad_nailpiercer_time;
			QSETF(G->other, fld::ad_nailpiercer_time, 503171, E(G->self)->ad_nailpiercer_time);
			// other.ad_nailpiercer_sound = self.ad_nailpiercer_sound;
			QSETF(G->other, fld::ad_nailpiercer_sound, 503174, E(G->self)->ad_nailpiercer_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTAIRTANK;
			QSETF(G->other, fld::ad_moditems, 503182, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
			// ad_acount = ad_BackpackText(other, "AirTank", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68197, "AirTank"), QSTR(53418, ""), ad_acount);
			// other.ad_airtank_finished = self.ad_airtank_finished;
			QSETF(G->other, fld::ad_airtank_finished, 503191, E(G->self)->ad_airtank_finished);
			// other.ad_airtank_time = self.ad_airtank_time;
			QSETF(G->other, fld::ad_airtank_time, 503194, E(G->self)->ad_airtank_time);
			// other.ad_airtank_sound = self.ad_airtank_sound;
			QSETF(G->other, fld::ad_airtank_sound, 503197, E(G->self)->ad_airtank_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTJUMPBOOTS;
			QSETF(G->other, fld::ad_moditems, 503205, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
			// ad_acount = ad_BackpackText(other, "JumpBoots", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other, QSTR(68198, "JumpBoots"), QSTR(53418, ""), ad_acount);
			// other.ad_jumpboots_finished = self.ad_jumpboots_finished;
			QSETF(G->other, fld::ad_jumpboots_finished, 503214, E(G->self)->ad_jumpboots_finished);
			// other.ad_jumpboots_time = self.ad_jumpboots_time;
			QSETF(G->other, fld::ad_jumpboots_time, 503217, E(G->self)->ad_jumpboots_time);
			// other.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl;
			QSETF(G->other, fld::ad_jumpboots_airlvl, 503220, E(G->self)->ad_jumpboots_airlvl);
			// other.ad_jumpboots_airmax = self.ad_jumpboots_airmax;
			QSETF(G->other, fld::ad_jumpboots_airmax, 503223, E(G->self)->ad_jumpboots_airmax);
		}
		// sprint (other, " from a backpack\n");
	}
	qc::sprint(G->other, QSTR(68199, " from a backpack\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other);
	// if (deathmatch) other.weapon = ad_W_BestWeapon(other);
	if (G->deathmatch != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->other);
		QSETF(G->other, fld::weapon, 503246, F(OFS_RETURN));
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
	float t1 = F(86457); // (read before written on a path: the VM's slot)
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
	QSETF(ad_item, fld::ad_classtype, 503277, G->ad_CT_AMMODROPPACK);
	// ad_item.ad_classgroup = ad_CG_AMMOITEM;
	QSETF(ad_item, fld::ad_classgroup, 503279, G->MAX_CHARMER_DISTANCE_);
	// ad_item.classname = "item_backpack";
	QSETI(ad_item, fld::classname, 503281, QSTR(68200, "item_backpack"));
	// ad_item.origin = self.origin - '0 0 20';
	QSETV3(ad_item, fld::origin, 503285, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_item.noise = ad_AMMO_PICKUP;
	QSETI(ad_item, fld::noise, 503287, G->ad_AMMO_PICKUP);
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
		QSETF(ad_item, fld::armorvalue, 503301, F(OFS_RETURN));
		// else {
		// ad_item.ammo_shells = self.ammo_shells;
	}
	else
	{
		QSETF(ad_item, fld::ammo_shells, 503305, E(G->self)->ammo_shells);
		// ad_item.ammo_nails = self.ammo_nails;
		QSETF(ad_item, fld::ammo_nails, 503308, E(G->self)->ammo_nails);
		// ad_item.ammo_rockets = self.ammo_rockets;
		QSETF(ad_item, fld::ammo_rockets, 503311, E(G->self)->ammo_rockets);
		// ad_item.ammo_cells = self.ammo_cells;
		t1 = QF(QCPP_ADDRESS(ad_item, fld::ammo_cells, 503314));
		QCPP_STOREP(QI(t1), QI(E(G->self)->ammo_cells));
		// ad_item.items = ad_item.ad_moditems = ad_item.ad_customkey = 0;
	}
	QSETF(ad_item, fld::ad_customkey, 503316, 0.0f);
	QSETF(ad_item, fld::ad_moditems, 503318, 0.0f);
	QSETF(ad_item, fld::items, 503320, 0.0f);
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (E(G->self)->ad_classtype == G->AID_PLASMA_)
	{
		// if (coop > 0) {
		if (G->coop > 0.0f)
		{
			// ad_item.items = self.items;
			QSETF(ad_item, fld::items, 503328, E(G->self)->items);
			// ad_item.ad_moditems = self.ad_moditems;
			QSETF(ad_item, fld::ad_moditems, 503331, E(G->self)->ad_moditems);
			// ad_item.ad_customkey = self.ad_customkey;
			QSETF(ad_item, fld::ad_customkey, 503334, E(G->self)->ad_customkey);
			// ad_item.armortype = self.armortype;
			QSETF(ad_item, fld::armortype, 503337, E(G->self)->armortype);
			// ad_item.armorvalue = self.armorvalue;
			QSETF(ad_item, fld::armorvalue, 503340, E(G->self)->armorvalue);
			// if (self.ad_moditems & ad_IT_CKEY1) ad_item.ad_ckeyname1 = self.ad_ckeyname1;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname1, 503347, E(G->self)->ad_ckeyname1);
			}
			// if (self.ad_moditems & ad_IT_CKEY2) ad_item.ad_ckeyname2 = self.ad_ckeyname2;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname2, 503354, E(G->self)->ad_ckeyname2);
			}
			// if (self.ad_moditems & ad_IT_CKEY3) ad_item.ad_ckeyname3 = self.ad_ckeyname3;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname3, 503361, E(G->self)->ad_ckeyname3);
			}
			// if (self.ad_moditems & ad_IT_CKEY4) ad_item.ad_ckeyname4 = self.ad_ckeyname4;
			if ((float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
			{
				QSETI(ad_item, fld::ad_ckeyname4, 503368, E(G->self)->ad_ckeyname4);
			}
			// if (ad_coop_artifacts == ad_TRUE) {
			if (G->ad_coop_artifacts == G->TRUE_)
			{
				// if (self.items & ad_IT_INVISIBILITY) {
				if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
				{
					// ad_item.ad_invisible_finished = self.ad_invisible_finished;
					QSETF(ad_item, fld::ad_invisible_finished, 503377, E(G->self)->ad_invisible_finished);
					// ad_item.ad_invisible_time = self.ad_invisible_time;
					QSETF(ad_item, fld::ad_invisible_time, 503380, E(G->self)->ad_invisible_time);
					// ad_item.ad_invisible_sound = self.ad_invisible_sound;
					QSETF(ad_item, fld::ad_invisible_sound, 503383, E(G->self)->ad_invisible_sound);
				}
				// if (self.items & ad_IT_SUIT) {
				if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_radsuit_finished = self.ad_radsuit_finished;
					QSETF(ad_item, fld::ad_radsuit_finished, 503390, E(G->self)->ad_radsuit_finished);
					// ad_item.ad_rad_time = self.ad_rad_time;
					QSETF(ad_item, fld::ad_rad_time, 503393, E(G->self)->ad_rad_time);
				}
				// if (self.items & ad_IT_QUAD) {
				if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.super_damage_finished = self.super_damage_finished;
					QSETF(ad_item, fld::super_damage_finished, 503400, E(G->self)->super_damage_finished);
					// ad_item.super_time = self.super_time;
					QSETF(ad_item, fld::super_time, 503403, E(G->self)->super_time);
					// ad_item.ad_super_sound = self.ad_super_sound;
					QSETF(ad_item, fld::ad_super_sound, 503406, E(G->self)->ad_super_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTSHARP) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_sharpshoot_finished = self.ad_sharpshoot_finished;
					QSETF(ad_item, fld::ad_sharpshoot_finished, 503413, E(G->self)->ad_sharpshoot_finished);
					// ad_item.ad_sharpshoot_time = self.ad_sharpshoot_time;
					QSETF(ad_item, fld::ad_sharpshoot_time, 503416, E(G->self)->ad_sharpshoot_time);
					// ad_item.ad_sharpshooter_sound = self.ad_sharpshooter_sound;
					QSETF(ad_item, fld::ad_sharpshooter_sound, 503419, E(G->self)->ad_sharpshooter_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTPIERCE) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_nailpiercer_finished = self.ad_nailpiercer_finished;
					QSETF(ad_item, fld::ad_nailpiercer_finished, 503426, E(G->self)->ad_nailpiercer_finished);
					// ad_item.ad_nailpiercer_time = self.ad_nailpiercer_time;
					QSETF(ad_item, fld::ad_nailpiercer_time, 503429, E(G->self)->ad_nailpiercer_time);
					// ad_item.ad_nailpiercer_sound = self.ad_nailpiercer_sound;
					QSETF(ad_item, fld::ad_nailpiercer_sound, 503432, E(G->self)->ad_nailpiercer_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
				{
					// ad_item.ad_airtank_finished = self.ad_airtank_finished;
					QSETF(ad_item, fld::ad_airtank_finished, 503439, E(G->self)->ad_airtank_finished);
					// ad_item.ad_airtank_time = self.ad_airtank_time;
					QSETF(ad_item, fld::ad_airtank_time, 503442, E(G->self)->ad_airtank_time);
					// ad_item.ad_airtank_sound = self.ad_airtank_sound;
					QSETF(ad_item, fld::ad_airtank_sound, 503445, E(G->self)->ad_airtank_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
				if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
				{
					// ad_item.ad_jumpboots_finished = self.ad_jumpboots_finished;
					QSETF(ad_item, fld::ad_jumpboots_finished, 503452, E(G->self)->ad_jumpboots_finished);
					// ad_item.ad_jumpboots_time = self.ad_jumpboots_time;
					QSETF(ad_item, fld::ad_jumpboots_time, 503455, E(G->self)->ad_jumpboots_time);
					// ad_item.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl;
					QSETF(ad_item, fld::ad_jumpboots_airlvl, 503458, E(G->self)->ad_jumpboots_airlvl);
					// ad_item.ad_jumpboots_airmax = self.ad_jumpboots_airmax;
					QSETF(ad_item, fld::ad_jumpboots_airmax, 503461, E(G->self)->ad_jumpboots_airmax);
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
				QSETF(ad_item, fld::ad_moditems, 503471, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				// else if (self.weapon == ad_IT_SUPER_SHOTGUN && self.ad_moditems & ad_IT_UPGRADE_SSG)
			}
			else
			{
				if (E(G->self)->weapon == G->VR_ATT_DAGGER_ && (float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_))
				{
					// ad_item.ad_moditems = ad_IT_UPGRADE_SSG;
					QSETF(ad_item, fld::ad_moditems, 503481, G->VR_ATT_DAGGER_);
					// else if (self.weapon == ad_IT_LIGHTNING && self.ad_moditems & ad_IT_UPGRADE_LG)
				}
				else
				{
					if (E(G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_ && (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
					{
						// ad_item.ad_moditems = ad_IT_UPGRADE_LG;
						QSETF(ad_item, fld::ad_moditems, 503491, G->QVR_VRBITS0_OFFHAND_RELOADING_);
					}
					// ad_item.items = self.weapon;
				}
			}
			QSETF(ad_item, fld::items, 503494, E(G->self)->weapon);
			// ad_item.velocity_z = 300;
		}
	}
	QSETF(ad_item, fld::velocity_z, 503496, 300.0f);
	// ad_item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity, 503501, -100.0f + t0);
	// ad_item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity_y, 503506, -100.0f + t0);
	// ad_item.flags = ad_FL_ITEM;
	QSETF(ad_item, fld::flags, 503508, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// ad_item.solid = ad_SOLID_TRIGGER;
	QSETF(ad_item, fld::solid, 503510, G->TRUE_);
	// ad_item.movetype = ad_MOVETYPE_TOSS;
	QSETF(ad_item, fld::movetype, 503512, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (ad_item, ad_MODEL_BACKPACK);
	QBUILTIN(qb::setmodel, ad_item, G->ad_MODEL_BACKPACK);
	// setsize (ad_item, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, ad_item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// ad_item.touch = ad_item_touch;
	QSETI(ad_item, fld::touch, 503521, G->ad_item_touch);
	// ad_item.ad_touch2 = ad_BackpackTouch;
	QSETI(ad_item, fld::ad_touch2, 503523, G->ad_BackpackTouch);
	// if (self.ad_classtype == ad_CT_MONDEFENDER) ad_item.skin = 1;
	if (E(G->self)->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		QSETF(ad_item, fld::skin, 503528, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYGRENADE) ad_item.skin = 1;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONARMYGRENADE)
	{
		QSETF(ad_item, fld::skin, 503534, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYPLASMA) ad_item.skin = 2;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONARMYPLASMA)
	{
		QSETF(ad_item, fld::skin, 503540, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONELIMATOR) ad_item.skin = 2;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		QSETF(ad_item, fld::skin, 503546, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONCENTURION) ad_item.skin = 2;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONCENTURION)
	{
		QSETF(ad_item, fld::skin, 503552, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYROCKET) ad_item.skin = 3;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONARMYROCKET)
	{
		QSETF(ad_item, fld::skin, 503558, 3.0f);
		// else if (self.ad_classtype == ad_CT_MONPYRO) ad_item.skin = 4;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONPYRO)
	{
		QSETF(ad_item, fld::skin, 503564, 4.0f);
		// else if (self.ad_classtype == ad_CT_MONFUMIGATOR) ad_item.skin = 5;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONFUMIGATOR)
	{
		QSETF(ad_item, fld::skin, 503570, 5.0f);
		// else if (self.ad_classtype == ad_CT_MONENFORCER) ad_item.skin = 7;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONENFORCER)
	{
		QSETF(ad_item, fld::skin, 503576, 7.0f);
	}
	// if (coop == 0) ad_item.ad_item_expired = time + 120;
	if (G->coop == 0.0f)
	{
		QSETF(ad_item, fld::ad_item_expired, 503581, G->time + 120.0f);
		// else ad_item.ad_item_expired = 0;
	}
	else
	{
		QSETF(ad_item, fld::ad_item_expired, 503584, 0.0f);
		// ad_item.ad_item_flrcheck = fabs(ad_item.mins_z) + 16;
	}
	t0 = qbi::fabs(E(ad_item)->mins.z) + 16.0f;
	QSETF(ad_item, fld::ad_item_flrcheck, 503589, t0);
	// ad_item.think = ad_item_thinkloop;  // Check floor
	QSETI(ad_item, fld::think, 503591, G->ad_item_thinkloop);
	// ad_item.nextthink = time + 0.3;  // Let backpack drop first
	QSETF(ad_item, fld::nextthink, 503594, G->time + 0.300000012f);
	// VR_AD_BackpackSetup(ad_item);
	qc::VR_AD_BackpackSetup(ad_item);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4041
void ad_item_backpack_setup ()
{
	QCPP_ENTERF(10580, 19);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// self.netname = "";
	QSETI(G->self, fld::netname, 503599, QSTR(53418, ""));
	// self.origin = self.origin + '0 0 12';
	QSETV3(G->self, fld::origin, 503603, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 12.0f));
	// self.frame = self.weapon = self.items = 0;
	QSETF(G->self, fld::items, 503605, 0.0f);
	QSETF(G->self, fld::weapon, 503607, 0.0f);
	QSETF(G->self, fld::frame, 503609, 0.0f);
	// self.ad_frame_override = self.ad_frame_box = 0;
	QSETF(G->self, fld::ad_frame_box, 503611, 0.0f);
	QSETF(G->self, fld::ad_frame_override, 503613, 0.0f);
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (E(G->self)->ammo_shells < 0.0f)
	{
		QSETF(G->self, fld::ammo_shells, 503618, 0.0f);
	}
	// if (self.ammo_nails < 0) self.ammo_nails = 0;
	if (E(G->self)->ammo_nails < 0.0f)
	{
		QSETF(G->self, fld::ammo_nails, 503623, 0.0f);
	}
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 503628, 0.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 503633, 0.0f);
	}
	// if (self.armorvalue < 0) self.armorvalue = 0;
	if (E(G->self)->armorvalue < 0.0f)
	{
		QSETF(G->self, fld::armorvalue, 503638, 0.0f);
	}
	// if(self.ad_exactskin < 0 || self.ad_exactskin > 7) self.ad_exactskin = 0;
	t0 = QI(E(G->self)->ad_exactskin < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->ad_exactskin > 7.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::ad_exactskin, 503647, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	t1 = QF(QCPP_ADDRESS(G->self, fld::skin, 503650));
	QCPP_STOREP(QI(t1), QI(E(G->self)->ad_exactskin));
	// if (self.spawnflags & ad_BACKPACK_SHELLS) self.ammo_shells = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_shells, 503656, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_NAILS) self.ammo_nails = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_nails, 503662, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.ammo_rockets = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 503668, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_CELLS) self.ammo_cells = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 503674, -1.0f);
	}
	// if (self.armortype == 1) self.armorvalue = -1;
	if (E(G->self)->armortype == 1.0f)
	{
		QSETF(G->self, fld::armorvalue, 503679, -1.0f);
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
			QSETF(G->self, fld::count, 503702, 5.0f);
		}
		// else self.count = 0;
	}
	else
	{
		QSETF(G->self, fld::count, 503705, 0.0f);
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
		QBUILTIN(qb::dprint, QSTR(68201, ".......... is empty, removing\n"));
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
	QSETI(G->self, fld::mdl, 503736, G->ad_MODEL_BACKPACK);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "items/backpack_ammo.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 503743, QSTR(68202, "items/backpack_ammo.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.flags = ad_FL_ITEM;
	QSETF(G->self, fld::flags, 503747, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// if (self.ad_classtype <= 0) self.ad_classtype = ad_CT_AMMOITEMPACK;
	if (E(G->self)->ad_classtype <= 0.0f)
	{
		QSETF(G->self, fld::ad_classtype, 503752, G->ad_CT_AMMOITEMPACK);
	}
	// self.ad_classgroup = ad_CG_AMMOITEM;
	QSETF(G->self, fld::ad_classgroup, 503754, G->MAX_CHARMER_DISTANCE_);
	// self.ad_bbmins = '-16 -16 -12';
	QSETV3(G->self, fld::ad_bbmins, 503756, glm::vec3(-16.0f, -16.0f, -12.0f));
	// self.ad_bbmaxs = '16 16 32';
	QSETV3(G->self, fld::ad_bbmaxs, 503758, glm::vec3(16.0f, 16.0f, 32.0f));
	// self.ad_part_active = ad_PARTICLE_STYLE_BACKPACK;
	QSETF(G->self, fld::ad_part_active, 503760, G->ad_PARTICLE_STYLE_BACKPACK);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_BACKPACK;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		QSETF(G->self, fld::ad_respawn_time, 503765, G->IID_LAVA_NAILGUN_);
	}
	// self.ad_respawn_ofs = '0 0 12';
	QSETV3(G->self, fld::ad_respawn_ofs, 503767, glm::vec3(0.0f, 0.0f, 12.0f));
	// self.ad_touch2 = ad_BackpackTouch;
	QSETI(G->self, fld::ad_touch2, 503769, G->ad_BackpackTouch);
	// if (self.ad_exactskin == 1) self.ad_respawn_style = ad_PARTICLE_BURST_GREEN;
	switch (qcpp_case(E(G->self)->ad_exactskin))
	{
	case 1:
		QSETF(G->self, fld::ad_respawn_style, 503774, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 2) self.ad_respawn_style = ad_PARTICLE_BURST_BLUE;
		break;
	case 2:
		QSETF(G->self, fld::ad_respawn_style, 503780, G->FL_CLIENT_);
		// else if (self.ad_exactskin == 3) self.ad_respawn_style = ad_PARTICLE_BURST_RED;
		break;
	case 3:
		QSETF(G->self, fld::ad_respawn_style, 503786, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.ad_exactskin == 4) self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW;
		break;
	case 4:
		QSETF(G->self, fld::ad_respawn_style, 503792, G->TRUE_);
		// else if (self.ad_exactskin == 5) self.ad_respawn_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 5:
		QSETF(G->self, fld::ad_respawn_style, 503798, G->VR_ATT_DAGGER_);
		// else self.ad_respawn_style = ad_PARTICLE_BURST_WHITE;
		break;
	default:
		QSETF(G->self, fld::ad_respawn_style, 503801, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_respawn_style = self.ad_respawn_style | ad_PARTICLE_BURST_CENTER;
		break;
	}
	QSETF(G->self, fld::ad_respawn_style, 503805, (float)((int)E(G->self)->ad_respawn_style | (int)G->FL_ONGROUND_));
	// self.think = ad_item_backpack_setup;
	QSETI(G->self, fld::think, 503807, G->ad_item_backpack_setup);
	// self.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 503812, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4126
void ad_item_backpack_armour ()
{
	QCPP_ENTERF(10582, 3);
	// if (self.noise == "") self.noise = "items/backpack_armour.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 503818, QSTR(68206, "items/backpack_armour.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_ARMORITEMPACK;
	QSETF(G->self, fld::ad_classtype, 503822, G->ad_CT_ARMORITEMPACK);
	// if (self.spawnflags & ad_BACKPACK_GRNTYPE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_GRN_TYPE; self.ad_exactskin = 1;
		QSETF(G->self, fld::armortype, 503828, G->VR_BLADE_FROM_CLUB_);
		QSETF(G->self, fld::ad_exactskin, 503830, 1.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMGRN;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503835, G->VR_GRAB_AMMO_POUCH_);
		}
		// else if (self.spawnflags & ad_BACKPACK_YELTYPE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_YEL_TYPE; self.ad_exactskin = 4;
		QSETF(G->self, fld::armortype, 503842, G->VR_MELEE_POMMEL_SWORD_);
		QSETF(G->self, fld::ad_exactskin, 503844, 4.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMYEL;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503849, G->IID_LAVA_NAILGUN_);
		}
		// else if (self.spawnflags & ad_BACKPACK_REDTYPE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_RED_TYPE; self.ad_exactskin = 3;
		QSETF(G->self, fld::armortype, 503856, G->VR_MELEE_RELOAD_DOWN_);
		QSETF(G->self, fld::ad_exactskin, 503858, 3.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMRED;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503863, G->MG3_DEMON_DEATH1_);
		}
		// else {
		// self.armortype = 0; self.ad_exactskin = 4;
	}
	else
	{
		QSETF(G->self, fld::armortype, 503866, 0.0f);
		QSETF(G->self, fld::ad_exactskin, 503868, 4.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMGRN;
		if (E(G->self)->armorvalue < 1.0f)
		{
			QSETF(G->self, fld::armorvalue, 503873, G->VR_GRAB_AMMO_POUCH_);
		}
		// if (self.spawnflags & ad_BACKPACK_SHELLS) self.spawnflags = self.spawnflags - ad_BACKPACK_SHELLS;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503881, E(G->self)->spawnflags - G->TRUE_);
	}
	// if (self.spawnflags & ad_BACKPACK_NAILS) self.spawnflags = self.spawnflags - ad_BACKPACK_NAILS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503889, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
	}
	// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.spawnflags = self.spawnflags - ad_BACKPACK_ROCKETS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503897, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.spawnflags & ad_BACKPACK_CELLS) self.spawnflags = self.spawnflags - ad_BACKPACK_CELLS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 503905, E(G->self)->spawnflags - G->FL_CLIENT_);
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
	QSETF(ad_item, fld::ad_classgroup, 503914, G->VR_SHOVE_MINSPEED_);
	// ad_item.classname = "item_health";
	QSETI(ad_item, fld::classname, 503916, QSTR(54256, "item_health"));
	// ad_item.origin = self.origin - '0 0 20';
	QSETV3(ad_item, fld::origin, 503920, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_item.ad_skin_override = ad_FALSE;
	QSETF(ad_item, fld::ad_skin_override, 503922, 0.0f);
	// if (self.healamount == ad_HEAL_NORM) {
	if (E(G->self)->healamount == G->IID_ROCKETS_)
	{
		// ad_item.ad_classtype = ad_CT_HEALNORM;
		QSETF(ad_item, fld::ad_classtype, 503927, G->ad_CT_HEALNORM);
		// ad_item.healamount = floor((ad_HEAL_NORM/2) + (random()* ad_HEAL_NORM/2));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(12.5f + ((F(OFS_RETURN) * G->IID_ROCKETS_) / 2.0f));
		QSETF(ad_item, fld::healamount, 503934, F(OFS_RETURN));
		// ad_item.noise = ad_SOUND_HEAL25;
		QSETI(ad_item, fld::noise, 503936, G->ad_SOUND_HEAL25);
		// if (ad_item_skintype(ad_item) == ad_SKIN_MEDIEVAL)
		F(OFS_RETURN) = qc::ad_item_skintype(ad_item);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// ad_item.mdl = "progs/health_25.mdl";
			QSETI(ad_item, fld::mdl, 503942, QSTR(66911, "progs/health_25.mdl"));
			// else ad_item.mdl = "progs/health_25b.mdl";
		}
		else
		{
			QSETI(ad_item, fld::mdl, 503945, QSTR(66912, "progs/health_25b.mdl"));
			// else {
			// ad_item.ad_classtype = ad_CT_HEALROT;
		}
	}
	else
	{
		QSETF(ad_item, fld::ad_classtype, 503948, G->ad_CT_HEALROT);
		// ad_item.healamount = floor((ad_HEAL_ROT/2) + (random()* ad_HEAL_ROT/2));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(7.5f + ((F(OFS_RETURN) * G->VR_GRAB_AMMO_POUCH_) / 2.0f));
		QSETF(ad_item, fld::healamount, 503955, F(OFS_RETURN));
		// ad_item.noise = ad_SOUND_HEAL15;
		QSETI(ad_item, fld::noise, 503957, G->ad_SOUND_HEAL15);
		// if (ad_item_skintype(ad_item) == ad_SKIN_MEDIEVAL)
		F(OFS_RETURN) = qc::ad_item_skintype(ad_item);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// ad_item.mdl = "progs/health_15.mdl";
			QSETI(ad_item, fld::mdl, 503963, QSTR(66909, "progs/health_15.mdl"));
			// else ad_item.mdl = "progs/health_15b.mdl";
		}
		else
		{
			QSETI(ad_item, fld::mdl, 503966, QSTR(66910, "progs/health_15b.mdl"));
			// ad_item.velocity_z = 300;
		}
	}
	QSETF(ad_item, fld::velocity_z, 503968, 300.0f);
	// ad_item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity, 503973, -100.0f + t0);
	// ad_item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(ad_item, fld::velocity_y, 503978, -100.0f + t0);
	// ad_item.flags = ad_FL_ITEM;
	QSETF(ad_item, fld::flags, 503980, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// ad_item.solid = ad_SOLID_TRIGGER;
	QSETF(ad_item, fld::solid, 503982, G->TRUE_);
	// ad_item.movetype = ad_MOVETYPE_TOSS;
	QSETF(ad_item, fld::movetype, 503984, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (ad_item, ad_item.mdl);
	QBUILTIN(qb::setmodel, ad_item, QF(E(ad_item)->mdl));
	// ad_item.ad_bbmins = ad_VEC_HEAL_MIN;
	QSETV3(ad_item, fld::ad_bbmins, 503989, G->ad_VEC_HEAL_MIN);
	// ad_item.ad_bbmaxs = ad_VEC_HEAL_MAX;
	QSETV3(ad_item, fld::ad_bbmaxs, 503991, G->ad_VEC_HEAL_MAX);
	// setsize(ad_item, ad_item.ad_bbmins, ad_item.ad_bbmaxs);
	QBUILTIN(qb::setsize, ad_item, E(ad_item)->ad_bbmins, E(ad_item)->ad_bbmaxs);
	// ad_item.touch = ad_item_touch;
	QSETI(ad_item, fld::touch, 503997, G->ad_item_touch);
	// ad_item.ad_touch2 = ad_health_touch;
	QSETI(ad_item, fld::ad_touch2, 503999, G->ad_health_touch);
	// ad_item.ad_respawn_time = 0;
	QSETF(ad_item, fld::ad_respawn_time, 504001, 0.0f);
	// ad_item.angles_y = rint(random()*359);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(ad_item, fld::angles_y, 504006, F(OFS_RETURN));
	// if (coop == 0) ad_item.ad_item_expired = time + 120;
	if (G->coop == 0.0f)
	{
		QSETF(ad_item, fld::ad_item_expired, 504011, G->time + 120.0f);
		// else ad_item.ad_item_expired = 0;
	}
	else
	{
		QSETF(ad_item, fld::ad_item_expired, 504014, 0.0f);
		// ad_item.ad_item_flrcheck = fabs(ad_item.mins_z) + 16;
	}
	t0 = qbi::fabs(E(ad_item)->mins.z) + 16.0f;
	QSETF(ad_item, fld::ad_item_flrcheck, 504019, t0);
	// ad_item.think = ad_item_thinkloop;  // Check floor
	QSETI(ad_item, fld::think, 504021, G->ad_item_thinkloop);
	// ad_item.nextthink = time + 0.3;  // Let item drop first
	QSETF(ad_item, fld::nextthink, 504024, G->time + 0.300000012f);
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
	QCPP_CALL(504044, 0, qct::ad_weapon_upgrade_axe);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4265
void ad_weapon_plasmagun ()
{
	QCPP_ENTERF(10586, 1);
	// void() ad_weapon_plasmagun = { ad_weapon_upgrade_lg(); };
	QCPP_CALL(504046, 0, qct::ad_weapon_upgrade_lg);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4268
void ad_weapon_bomb ()
{
	QCPP_ENTERF(10587, 2);
	// void() ad_weapon_bomb = { remove(self); }
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(504049, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4271
void ad_item_artifact_trinity ()
{
	QCPP_ENTERF(10588, 1);
	// void() ad_item_artifact_trinity = { ad_item_artifact_nail_piercer(); };
	QCPP_CALL(504051, 0, qct::ad_item_artifact_nail_piercer);
	QCPP_LEAVE(); return;
}

// ad/ad_items.qc:4274
void ad_item_artifact_cross ()
{
	QCPP_ENTERF(10589, 1);
	// void() ad_item_artifact_cross = { ad_item_artifact_blastbelt(); };
	QCPP_CALL(504053, 0, qct::ad_item_artifact_blastbelt);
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
