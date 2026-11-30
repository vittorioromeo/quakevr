// ad_items.cpp -- the game code of QuakeC's ad/ad_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_items.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_run.h"
#include "gview/ad/ad_items.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int skin = 31;
constexpr int spawnflags = 89;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int frame = 30;
constexpr int velocity = 16;
constexpr int ad_item_flrcheck = 3249;
constexpr int velocity_z = 18;
constexpr int ad_savedeffects = 3192;
constexpr int health = 48;
constexpr int angles_y = 20;
constexpr int items = 58;
constexpr int ammo_cells = 57;
constexpr int ad_moditems = 3188;
constexpr int ad_aused = 3066;
constexpr int ad_ckeyskin1 = 3270;
constexpr int ad_ckeyskin2 = 3271;
constexpr int ad_ckeyskin3 = 3272;
constexpr int ad_ckeyskin4 = 3273;
constexpr int velocity_y = 17;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_item_coopcheck = 10494;
constexpr int ad_item_skintype = 10495;
constexpr int ad_item_thinkloop = 10496;
constexpr int ad_item_reset = 10497;
constexpr int ad_item_debugcustomdl = 10498;
constexpr int ad_item_finished = 10499;
constexpr int ad_item_respawn = 10500;
constexpr int ad_SUB_regen = 10501;
constexpr int ad_alphafade_item_respawn = 10502;
constexpr int ad_start_item_respawn = 10503;
constexpr int ad_check_item_respawn = 10504;
constexpr int ad_item_use = 10505;
constexpr int ad_item_touch = 10506;
constexpr int ad_item_restore = 10507;
constexpr int ad_item_delay = 10508;
constexpr int ad_item_on = 10509;
constexpr int ad_item_off = 10510;
constexpr int ad_item_estate_setup = 10511;
constexpr int ad_item_start = 10512;
constexpr int ad_health_pickupcondition = 10513;
constexpr int ad_T_Heal = 10514;
constexpr int ad_health_touch = 10515;
constexpr int ad_item_health = 10516;
constexpr int ad_item_healthvial = 10517;
constexpr int ad_item_healthgem = 10518;
constexpr int ad_armor_pickupcondition = 10519;
constexpr int ad_armor_touch = 10520;
constexpr int ad_item_armor_setup = 10521;
constexpr int ad_item_armor1 = 10522;
constexpr int ad_item_armor2 = 10523;
constexpr int ad_item_armorInv = 10524;
constexpr int ad_DM_RankForWeapon = 10525;
constexpr int ad_DM_Weapon = 10526;
constexpr int ad_bound_other_ammo = 10527;
constexpr int ad_weapon_touch = 10528;
constexpr int ad_weapon_start = 10529;
constexpr int ad_weapon_upgrade_axe = 10530;
constexpr int ad_weapon_upgrade_ghook = 10531;
constexpr int ad_weapon_upgrade_ssg = 10532;
constexpr int ad_weapon_upgrade_lg = 10533;
constexpr int ad_weapon_axe = 10534;
constexpr int ad_weapon_shotgun = 10535;
constexpr int ad_weapon_supershotgun = 10536;
constexpr int ad_weapon_nailgun = 10537;
constexpr int ad_weapon_supernailgun = 10538;
constexpr int ad_weapon_grenadelauncher = 10539;
constexpr int ad_weapon_rocketlauncher = 10540;
constexpr int ad_weapon_lightning = 10541;
constexpr int ad_ammo_pickupcondition = 10542;
constexpr int ad_ammo_touch = 10543;
constexpr int ad_item_ammo_setup = 10544;
constexpr int ad_item_shells = 10545;
constexpr int ad_item_spikes = 10546;
constexpr int ad_item_rockets = 10547;
constexpr int ad_item_cells = 10548;
constexpr int ad_item_plasma = 10549;
constexpr int ad_key_touchbindmsg = 10550;
constexpr int ad_key_pickupcondition = 10551;
constexpr int ad_key_touch = 10552;
constexpr int ad_key_setup = 10553;
constexpr int ad_item_key1 = 10554;
constexpr int ad_item_key2 = 10555;
constexpr int ad_item_keyx = 10556;
constexpr int ad_item_custom_touch = 10557;
constexpr int ad_item_custom = 10558;
constexpr int ad_sigil_pickupcondition = 10559;
constexpr int ad_sigil_touch = 10560;
constexpr int ad_item_sigil = 10561;
constexpr int ad_tomeofpower_touch = 10562;
constexpr int ad_item_artifact_tomeofpower = 10563;
constexpr int ad_artifact_touch = 10564;
constexpr int ad_artifact_setup = 10565;
constexpr int ad_item_artifact_envirosuit = 10566;
constexpr int ad_item_artifact_invisibility = 10567;
constexpr int ad_item_artifact_invulnerability = 10568;
constexpr int ad_item_artifact_super_damage = 10569;
constexpr int ad_item_artifact_sharp_shooter = 10570;
constexpr int ad_item_artifact_nail_piercer = 10571;
constexpr int ad_item_artifact_airtank = 10572;
constexpr int ad_item_artifact_wetsuit = 10573;
constexpr int ad_item_artifact_lavashield = 10574;
constexpr int ad_item_artifact_blastbelt = 10575;
constexpr int ad_item_artifact_jumpboots = 10576;
constexpr int ad_BackpackText = 10577;
constexpr int ad_BackpackTouch = 10578;
constexpr int ad_DropBackpack = 10579;
constexpr int ad_item_backpack_setup = 10580;
constexpr int ad_item_backpack = 10581;
constexpr int ad_item_backpack_armour = 10582;
constexpr int ad_DropHealthpack = 10583;
constexpr int ad_CacheHealthpacks = 10584;
constexpr int ad_weapon_hammer = 10585;
constexpr int ad_weapon_plasmagun = 10586;
constexpr int ad_weapon_bomb = 10587;
constexpr int ad_item_artifact_trinity = 10588;
constexpr int ad_item_artifact_cross = 10589;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_items.qc:79
void ad_item_coopcheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_coopcheck, 2);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (coop <= 0) return;
	if (G->coop <= 0.0f)
	{
		return;
	}
	// if (self.ad_progspawnlist) return;
	if (self->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// if (self.target != "" || self.ad_target2 != "") {
	t0 = QCPP_SNE(self->target, QSTR(53425, ""));
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(self->ad_target2, QSTR(53425, "")));
	}
	if (t0 || QF(t1))
	{
		// dprint("\b[Coop]\b (");
		QBUILTIN(qb::dprint, QSTR(68092, "...... ("));
		// dprint(self.classname);
		QBUILTIN(qb::dprint, self->classname.bits ());
		// dprint(") unreliable target(s) in coop!\n");
		QBUILTIN(qb::dprint, QSTR(68093, ") unreliable target(s) in coop!\n"));
	}
	// };
}

// ad/ad_items.qc:106
float ad_item_skintype (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_skintype, 3);
	// if (world.worldtype == 0 && !ad_targ.ad_skin_override) return ad_SKIN_MEDIEVAL;
	if (E(G->world)->worldtype == 0.0f && !E(ad_targ)->ad_skin_override)
	{
		return G->TRUE_;
	}
	// else if (world.worldtype == 1 && !ad_targ.ad_skin_override) return ad_SKIN_MEDIEVAL;
	if (E(G->world)->worldtype == 1.0f && !E(ad_targ)->ad_skin_override)
	{
		return G->TRUE_;
	}
	// else if (ad_targ.ad_skin_override == 2) return ad_SKIN_MEDIEVAL;
	if (E(ad_targ)->ad_skin_override == 2.0f)
	{
		return G->TRUE_;
	}
	// else return ad_SKIN_BASE;
	return 0.0f;
}

// ad/ad_items.qc:118
void ad_item_thinkloop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_thinkloop, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ad_item_expired > 0 && self.ad_item_expired < time) remove(self);
	if (self->ad_item_expired > 0.0f && self->ad_item_expired < G->time)
	{
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.ad_item_skinanim > 0) {
	if (self->ad_item_skinanim > 0.0f)
	{
		// self.ad_item_skincycle = self.ad_item_skincycle + 1;
		self.set (&qfields::ad_item_skincycle, self->ad_item_skincycle + 1.0f);
		// if (self.ad_item_skincycle > ad_MODEL_ANIM_SPEED) {
		if (self->ad_item_skincycle > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// self.ad_item_skincycle = 0;
			self.set (&qfields::ad_item_skincycle, 0.0f);
			// self.ad_item_skinanim_no = self.ad_item_skinanim_no + 1;
			self.set (&qfields::ad_item_skinanim_no, self->ad_item_skinanim_no + 1.0f);
			// if (self.ad_item_skinanim_no > ad_MODEL_ANIM_RANGE) {
			if (self->ad_item_skinanim_no > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.ad_item_skinanim_no = 0;
				self.set (&qfields::ad_item_skinanim_no, 0.0f);
			}
			// self.skin = self.ad_item_skinanim_no;
		}
		self.set (&qfields::skin, self->ad_item_skinanim_no);
	}
	// if (self.ad_item_flrcheck > 0) {
	if (self->ad_item_flrcheck > 0.0f)
	{
		// ad_ent_floorcheck(self, self.ad_item_flrcheck);
		qc::ad_ent_floorcheck(G->self.ofs (), self->ad_item_flrcheck);
		// self.oldorigin = self.origin;
		self.set (&qfields::oldorigin, self->origin);
	}
	// self.think = ad_item_thinkloop;
	self.set (&qfields::think, G->ad_item_thinkloop);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_items.qc:154
void ad_item_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_reset, 4);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// if (!self.ad_estate_on) ad_item_estate_setup();
	if (!E(G->self)->ad_estate_on)
	{
		qc::ad_item_estate_setup();
	}
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_items.qc:163
void ad_item_debugcustomdl ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_debugcustomdl, 3);
	const Ent self = game::self ();
	// if (self.mdl != "") {
	if (QI(QCPP_SNE(self->mdl, QSTR(53425, ""))))
	{
		// dprint("\b[ITEMS]\b "); dprint(self.classname);
		QBUILTIN(qb::dprint, QSTR(68094, "....... "));
		QBUILTIN(qb::dprint, self->classname.bits ());
		// dprint(" with Custom mdl ("); dprint(self.mdl);
		QBUILTIN(qb::dprint, QSTR(68095, " with Custom mdl ("));
		QBUILTIN(qb::dprint, self->mdl.bits ());
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_GREEN);
		qc::ad_spawn_marker(self->origin + glm::vec3(0.0f, 0.0f, 32.0f), G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_items.qc:174
void ad_item_finished ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_finished, 2);
	const Ent self = game::self ();
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// if (self.ad_classgroup == ad_CG_WEAPON) {
		if (self->ad_classgroup == G->VR_THROW_MISSILE_SPEED_)
		{
			// if (ad_coop_weapons == ad_FALSE && self.ad_respawn_time > 0) {
			if (G->ad_coop_weapons == G->cVR_OffHand && self->ad_respawn_time > 0.0f)
			{
				// if (self.ad_respawn_time > ad_RESPAWN_COOP) self.ad_respawn_time = ad_RESPAWN_COOP;
				if (self->ad_respawn_time > G->AID_LAVA_NAILS_)
				{
					self.set (&qfields::ad_respawn_time, G->AID_LAVA_NAILS_);
				}
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_HEALTH) {
		}
		else if (self->ad_classgroup == G->VR_SHOVE_MINSPEED_)
		{
			// if (ad_coop_health == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_health == G->TRUE_ && self->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_AMMOITEM) {
		}
		else if (self->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
		{
			// if (ad_coop_ammoboxes == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_ammoboxes == G->TRUE_ && self->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// else if (self.ad_classgroup == ad_CG_ARTIFACT) {
		}
		else if (self->ad_classgroup == G->VR_BUZZ_FLING_)
		{
			// if (ad_coop_powerups == ad_TRUE && self.ad_respawn_time > 0)
			if (G->ad_coop_powerups == G->TRUE_ && self->ad_respawn_time > 0.0f)
			{
				// self.spawnflags = self.spawnflags | ad_ITEM_RESPAWN;
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			}
			// self.ad_attack_finished = ad_LARGE_TIMER;
		}
	}
	self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	// if (!self.ad_estate_off) ad_item_estate_setup();
	if (!self->ad_estate_off)
	{
		qc::ad_item_estate_setup();
	}
	// self.ad_estate_off();
	QCALLD(self->ad_estate_off);
	// };
}

// ad/ad_items.qc:210
void ad_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_respawn, 6);
	float t0;
	// sound (self, ad_CHAN_VOICE, ad_SOUND_RESPAWN, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, G->ad_SOUND_RESPAWN, 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_PARTICLES)) {
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.ad_respawn_part.ad_classtype == ad_CT_PARTICLEEMIT)
		if (E(E(G->self)->ad_respawn_part)->ad_classtype == G->ad_CT_PARTICLEEMIT)
		{
			// ad_misc_particle_off(self.ad_respawn_part);
			qc::ad_misc_particle_off(QI(E(G->self)->ad_respawn_part.bits ()));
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
	game::self ().set (&qfields::alpha, 1.0f);
	// self.ad_estate_reset();
	QCALLD(E(G->self)->ad_estate_reset);
	// };
}

// ad/ad_items.qc:233
void ad_SUB_regen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SUB_regen, 6);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_RESPAWN, 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = G->ad_SOUND_RESPAWN;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(497924, 5, qct::sound);
	// ad_item_reset();
	QCPP_CALL(497925, 0, qct::ad_item_reset);
	// };
}

// ad/ad_items.qc:243
void ad_alphafade_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_alphafade_item_respawn, 3);
	float t0;
	// if (self.waitmin > time) {
	if (E(G->self)->waitmin > G->time)
	{
		// self.speed = 1 - ((self.waitmin - time) / self.ad_respawn_time);
		t0 = 1.0f - ((E(G->self)->waitmin - G->time) / E(G->self)->ad_respawn_time);
		game::self ().set (&qfields::speed, t0);
		// self.alpha = 0.1 + ((self.speed*0.4)*random());
		t0 = E(G->self)->speed * 0.400000006f;
		t0 = t0 * qbi::random();
		game::self ().set (&qfields::alpha, 0.100000001f + t0);
		// if (self.ad_respawn_part.ad_part_style == ad_PARTICLE_STYLE_RESPAWN) {
		if (E(E(G->self)->ad_respawn_part)->ad_part_style == G->VR_SHOVE_MINSPEED_)
		{
			// self.ad_respawn_part.ad_part_limit = rint(ad_RESPAWN_PARTICLES * self.speed);
			t0 = E(G->self)->ad_respawn_part.bits ();
			F(OFS_RETURN) = qbi::rint(G->FL_MONSTER_ * E(G->self)->speed);
			Ent (QI(t0)).set (&qfields::ad_part_limit, F(OFS_RETURN));
		}
		// self.think = ad_alphafade_item_respawn;
		game::self ().set (&qfields::think, G->ad_alphafade_item_respawn);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// else ad_item_respawn();
	qc::ad_item_respawn();
	// };
}

// ad/ad_items.qc:260
void ad_start_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_start_item_respawn, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.waitmin > time) return;
	if (E(G->self)->waitmin > G->time)
	{
		return;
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
			game::self ().set (&qfields::ad_respawn_count, E(G->self)->ad_respawn_count - 1.0f);
			// if (self.ad_respawn_count == 0)
			if (E(G->self)->ad_respawn_count == 0.0f)
			{
				// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
				t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				game::self ().set (&qfields::spawnflags, t0);
			}
			// ad_item_respawn();
		}
		qc::ad_item_respawn();
		// };
		return;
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
		QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// self.waitmin = time + self.ad_respawn_time;
		game::self ().set (&qfields::waitmin, G->time + E(G->self)->ad_respawn_time);
		// self.alpha = 0.1;
		game::self ().set (&qfields::alpha, 0.100000001f);
		// if (self.ad_respawn_count > 0) {
		if (E(G->self)->ad_respawn_count > 0.0f)
		{
			// self.ad_respawn_count = self.ad_respawn_count - 1;
			game::self ().set (&qfields::ad_respawn_count, E(G->self)->ad_respawn_count - 1.0f);
			// if (self.ad_respawn_count == 0)
			if (E(G->self)->ad_respawn_count == 0.0f)
			{
				// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
				t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				game::self ().set (&qfields::spawnflags, t0);
			}
			// if (ad_query_configflag(ad_SVR_PARTICLES)) {
		}
		t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f;
		if (QI(t0))
		{
			// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
			if (E(G->self)->ad_part_emitter)
			{
				qc::ad_misc_particle_off(QI(E(G->self)->ad_part_emitter.bits ()));
			}
			// if (self.ad_respawn_effect) {
			if (E(G->self)->ad_respawn_effect != 0.0f)
			{
				// if (self.ad_respawn_part.ad_classtype == ad_CT_PARTICLEEMIT)
				if (E(E(G->self)->ad_respawn_part)->ad_classtype == G->ad_CT_PARTICLEEMIT)
				{
					// ad_misc_particle_on(self.ad_respawn_part);
					qc::ad_misc_particle_on(QI(E(G->self)->ad_respawn_part.bits ()));
					// else self.ad_respawn_part = ad_spawn_pemitter(self, self, ad_PARTICLE_STYLE_RESPAWN, ad_PARTICLE_START_ON);
				}
				else
				{
					I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self.ofs (), G->self.ofs (), G->VR_SHOVE_MINSPEED_, G->VR_ATT_DAGGER_);
					game::self ().set (&qfields::ad_respawn_part, Ent (I(OFS_RETURN)));
					// ad_alphafade_item_respawn();
				}
			}
		}
		qc::ad_alphafade_item_respawn();
	}
	// };
}

// ad/ad_items.qc:309
void ad_check_item_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_item_respawn, 2);
	// if (!self.ad_respawn_trig) ad_start_item_respawn();
	if (!QI(E(G->self)->ad_respawn_trig))
	{
		qc::ad_start_item_respawn();
	}
	// };
}

// ad/ad_items.qc:316
void ad_item_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_use, 6);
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
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if(self.spawnflags & ad_ITEM_FLOATING){
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.origin_z = self.origin_z + 4;
		QSETF(G->self, fld::origin_z, 498086, E(G->self)->origin.z + 4.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
	}
	// };
}

// ad/ad_items.qc:341
void ad_item_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_touch, 3);
	float t0;
	// if (self.ad_touchedvoid) {ad_entity_hide(self); return;}
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self.ofs ());
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		return;
	}
	// if ( other.flags & ad_FL_NOTARGET && ad_map_notargetblock == 0) return;
	t0 = (float)((int)E(G->other)->flags & (int)G->VR_HANDGUARD_MAIN_);
	if (t0 && (G->ad_map_notargetblock == 0.0f))
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_touch2(); // defined by item function
	QCALLD(E(G->self)->ad_touch2);
	// };
}

// ad/ad_items.qc:355
void ad_item_restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_restore, 1);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (VR_AD_BackpackRestore()) return;
	t0 = qc::VR_AD_BackpackRestore() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.ad_classgroup == ad_CG_AMMOITEM) {
	if (self->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
	{
		// if (self.spawnflags & ad_A_LID && self.ad_attachment) {
		t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		t1 = self->ad_attachment.bits ();
		if (t0 && t1)
		{
			// self.ad_attachment.solid = ad_SOLID_NOT;
			Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
			// self.ad_attachment.movetype = self.movetype;
			Ent (self->ad_attachment).set (&qfields::movetype, self->movetype);
			// setmodel(self.ad_attachment, self.ad_headmdl);
			QBUILTIN(qb::setmodel, self->ad_attachment.bits (), self->ad_headmdl.bits ());
			// setsize (self.ad_attachment, self.mins, self.maxs);
			QBUILTIN(qb::setsize, self->ad_attachment.bits (), self->mins, self->maxs);
			// setorigin(self.ad_attachment, self.origin + '0 0 1');
			QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin + glm::vec3(0.0f, 0.0f, 1.0f));
			// self.ad_attachment.flags = self.ad_attachment.flags - (self.ad_attachment.flags & ad_FL_ONGROUND);
			t1 = E(self->ad_attachment)->flags - (float)((int)E(self->ad_attachment)->flags & (int)G->FL_ONGROUND_);
			Ent (self->ad_attachment).set (&qfields::flags, t1);
			// self.ad_attachment.angles = self.angles;
			Ent (self->ad_attachment).set (&qfields::angles, self->angles);
			// if (self.ad_frame_box <= 0) self.ad_attachment.frame = rint(1 + random()*6);
			if (self->ad_frame_box <= 0.0f)
			{
				t0 = self->ad_attachment.bits ();
				t1 = qbi::random() * 6.0f;
				F(OFS_RETURN) = qbi::rint(1.0f + t1);
				Ent (QI(t0)).set (&qfields::frame, F(OFS_RETURN));
				// else if (self.ad_frame_box > 7) self.ad_frame_box = 1;
			}
			else if (self->ad_frame_box > 7.0f)
			{
				self.set (&qfields::ad_frame_box, 1.0f);
			}
			// if (self.ad_frame_box > 0) self.ad_attachment.frame = self.ad_frame_box;
			if (self->ad_frame_box > 0.0f)
			{
				Ent (self->ad_attachment).set (&qfields::frame, self->ad_frame_box);
			}
			// if (self.ad_classtype == ad_CT_AMMOSHELLS) self.ad_attachment.skin = self.skin;
			if (self->ad_classtype == G->ad_CT_AMMOSHELLS)
			{
				t1 = self->skin;
				Ent (self->ad_attachment).set (&qfields::skin, t1);
				// else self.ad_attachment.skin = 2 + self.skin;
			}
			else
			{
				t1 = 2.0f + self->skin;
				Ent (self->ad_attachment).set (&qfields::skin, t1);
				// else if (self.ad_frame_override) {
			}
		}
		else if (self->ad_frame_override != 0.0f)
		{
			// if (self.ad_frame_box == -1) self.frame = rint(1 + random()*6);
			if (self->ad_frame_box == -1.0f)
			{
				t0 = qbi::random() * 6.0f;
				F(OFS_RETURN) = qbi::rint(1.0f + t0);
				self.set (&qfields::frame, F(OFS_RETURN));
				// else if (self.ad_frame_box > 7) self.ad_frame_box = 1;
			}
			else if (self->ad_frame_box > 7.0f)
			{
				self.set (&qfields::ad_frame_box, 1.0f);
			}
			// if (self.ad_frame_box > 0) self.frame = self.ad_frame_box;
			if (self->ad_frame_box > 0.0f)
			{
				t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 498232));
				QCPP_STOREP(QI(t1), QI(self->ad_frame_box));
			}
			// if (self.ad_item_flrcheck > 0 || self.ad_item_skinanim > 0) {
		}
	}
	t0 = self->ad_item_flrcheck > 0.0f;
	if (!QI(t0))
	{
		t1 = self->ad_item_skinanim > 0.0f;
	}
	if (t0 || t1)
	{
		// self.nextthink = time + random()*0.5;
		t0 = qbi::random() * 0.5f;
		self.set (&qfields::nextthink, G->time + t0);
		// self.think = ad_item_thinkloop;
		self.set (&qfields::think, G->ad_item_thinkloop);
	}
	// };
}

// ad/ad_items.qc:404
void ad_item_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_delay, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.ad_touchedvoid) {ad_entity_hide(self); return;}
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self.ofs ());
		return;
	}
	// if (self.ad_estate == ad_ESTATE_DISABLE) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// self.ad_estate_use = ad_item_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_item_use);
	// self.touch = ad_item_touch;
	game::self ().set (&qfields::touch, G->ad_item_touch);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	game::self ().set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	game::self ().set (&qfields::solid, G->TRUE_);
	// setmodel(self,self.mdl);
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.spawnflags & ad_ITEM_FLOATING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_item_flrcheck > 0) self.ad_item_flrcheck = 0;
		if (E(G->self)->ad_item_flrcheck > 0.0f)
		{
			game::self ().set (&qfields::ad_item_flrcheck, 0.0f);
		}
		// else {
		// self.movetype = ad_MOVETYPE_TOSS;
	}
	else
	{
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.origin_z = self.origin_z + 6;
		t1 = QCPP_ADDRESS(G->self, fld::origin_z, 498299);
		QCPP_STOREP(t1, QI(E(G->self)->origin.z + 6.0f));
		// if (!droptofloor()) {
		t0 = QBUILTINF(qb::droptofloor);
		if (!QI(t0))
		{
			// dprint ("\n\b[Item]\b "); dprint (self.classname);
			QBUILTIN(qb::dprint, QSTR(68096, "\n...... "));
			QBUILTIN(qb::dprint, E(G->self)->classname.bits ());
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
				return;
			}
			// if (self.ad_item_tossvel > 0) {
		}
	}
	if (E(G->self)->ad_item_tossvel > 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.velocity = v_forward * self.ad_item_tossvel;
		v0 = G->v_forward * E(G->self)->ad_item_tossvel;
		game::self ().set (&qfields::velocity, v0);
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
			I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self.ofs (), G->self.ofs (), E(G->self)->ad_part_active, G->VR_ATT_DAGGER_);
			game::self ().set (&qfields::ad_part_emitter, Ent (I(OFS_RETURN)));
		}
		// self.oldorigin = self.origin;
	}
	game::self ().set (&qfields::oldorigin, E(G->self)->origin);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		game::self ().set (&qfields::spawnflags, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.spawnflags & ad_ITEM_RESPAWN) ad_start_item_respawn();
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			qc::ad_start_item_respawn();
			// else ad_item_restore();
			goto s498397;
		}
		qc::ad_item_restore();
		// };
		return;
	}
	// else ad_item_restore();
	qc::ad_item_restore();
	// };
s498397:
}

// ad/ad_items.qc:494
void ad_item_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_on, 7);
	const Ent self = game::self ();
	int t0, t1;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_savedeffects > 0) self.effects = self.ad_savedeffects;
	if (self->ad_savedeffects > 0.0f)
	{
		self.set (&qfields::effects, self->ad_savedeffects);
	}
	// if (self.spawnflags & ad_ENT_STARTOFF || self.ad_attack_finished > time)
	t0 = QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	t1 = QI(QF(t0) != 0.0f);
	if (!t1)
	{
		t1 = QI(self->ad_attack_finished > G->time);
	}
	if (QF(t0) || QF(t1))
	{
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// };
		return;
	}
	// if(self.spawnflags & ad_ITEM_FLOATING) self.movetype = ad_MOVETYPE_NONE;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::movetype, 0.0f);
		// else self.movetype = ad_MOVETYPE_TOSS;
	}
	else
	{
		self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_TRIGGER;
	}
	self.set (&qfields::solid, G->TRUE_);
	// setmodel(self,self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(self->ad_part_emitter.bits ()));
	}
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// ad_item_restore();
	qc::ad_item_restore();
	// };
}

// ad/ad_items.qc:522
void ad_item_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_off, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self,"");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if( !(self.spawnflags & ad_ITEM_FLOATING) ) setorigin(self, self.oldorigin);
	if (!QI((float)((int)self->spawnflags & (int)G->FL_MONSTER_)))
	{
		QBUILTIN(qb::setorigin, G->self, self->oldorigin);
	}
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment,"");
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
		// setsize(self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// };
}

// ad/ad_items.qc:541
void ad_item_estate_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_estate_setup, 3);
	const Ent self = game::self ();
	// if (self.use == ad_SUB_regen) self.use = ad_SUB_regen;
	if (self->use == G->ad_SUB_regen)
	{
		self.set (&qfields::use, G->ad_SUB_regen);
		// else if (self.targetname != "") self.use = ad_entity_state_use;
	}
	else if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_item_on;
	self.set (&qfields::ad_estate_on, G->ad_item_on);
	// self.ad_estate_off = ad_item_off;
	self.set (&qfields::ad_estate_off, G->ad_item_off);
	// self.ad_estate_use = ad_item_delay;
	self.set (&qfields::ad_estate_use, G->ad_item_delay);
	// self.ad_estate_reset = ad_item_reset;
	self.set (&qfields::ad_estate_reset, G->ad_item_reset);
	// };
}

// ad/ad_items.qc:554
void ad_item_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_start, 12);
	const Ent self = game::self ();
	int t0, t1;
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.flags = self.flags | ad_FL_ITEM;
	t1 = QCPP_ADDRESS(G->self, fld::flags, 498505);
	QCPP_STOREP(t1, QI((float)((int)self->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)));
	// if (self.effects) {
	if (self->effects != 0.0f)
	{
		// dprint("\b[ITEM]\b Effects flag active\n");
		QBUILTIN(qb::dprint, QSTR(68098, "...... Effects flag active\n"));
		// self.ad_savedeffects = self.effects;
		t1 = QCPP_ADDRESS(G->self, fld::ad_savedeffects, 498513);
		QCPP_STOREP(t1, QI(self->effects));
	}
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// if (self.ad_respawn_time < 0) self.ad_respawn_trig = ad_TRUE;
	if (self->ad_respawn_time < 0.0f)
	{
		self.set (&qfields::ad_respawn_trig, G->TRUE_);
	}
	// if (self.ad_respawn_time > 0 && self.ad_respawn_time < 1) self.ad_respawn_time = 1;
	t0 = QI(self->ad_respawn_time > 0.0f);
	if (t0)
	{
		t1 = QI(self->ad_respawn_time < 1.0f);
	}
	if (QF(t0) && QF(t1))
	{
		self.set (&qfields::ad_respawn_time, 1.0f);
	}
	// if (self.ad_respawn_count < 0) self.ad_respawn_count = 1;
	if (self->ad_respawn_count < 0.0f)
	{
		self.set (&qfields::ad_respawn_count, 1.0f);
	}
	// if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
	if (self->sounds == 4.0f)
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.ad_progspawnlist) ad_item_proglist_setup(self);
	if (self->ad_progspawnlist != 0.0f)
	{
		qc::ad_item_proglist_setup(G->self.ofs ());
		// };
		return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_estate_setup();
	qc::ad_item_estate_setup();
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(self->ad_estate_off);
		// };
		return;
	}
	// self.nextthink = time + 0.1 + random()*0.5;
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::random() * 0.5f);
	t0 = QI(QF(t0) + QF(t1));
	self.set (&qfields::nextthink, QF(t0));
	// self.think = self.ad_estate_use;
	self.set (&qfields::think, self->ad_estate_use);
	// };
}

// ad/ad_items.qc:606
float ad_health_pickupcondition (int ad_hpplayer, int ad_hpitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_pickupcondition, 3);
	// if (ad_hpplayer.health <= 0) return ad_TRUE;
	if (E(ad_hpplayer)->health <= 0.0f)
	{
		return G->TRUE_;
	}
	// if (ad_hpitem.ad_classtype == ad_CT_HEALMEGA) {
	if (E(ad_hpitem)->ad_classtype == G->ad_CT_HEALMEGA)
	{
		// if (ad_hpplayer.health >= ad_hpplayer.ad_mega_health) return ad_TRUE;
		if (!(E(ad_hpplayer)->health >= E(ad_hpplayer)->ad_mega_health)) goto s498591;
		return G->TRUE_;
	}
	// else if (ad_hpplayer.health >= ad_hpplayer.max_health) return ad_TRUE;
	if (E(ad_hpplayer)->health >= E(ad_hpplayer)->max_health)
	{
		return G->TRUE_;
	}
	// return ad_FALSE;
s498591:
	return 0.0f;
}

// ad/ad_items.qc:629
float ad_T_Heal (int ad_targ, float ad_t_healamount, float ad_ignore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_T_Heal, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	// if (ad_targ.health <= 0) return ad_FALSE;
	if (E(ad_targ)->health <= 0.0f)
	{
		return 0.0f;
	}
	// if ((!ad_ignore) && (ad_targ.health >= other.max_health)) return ad_FALSE;
	if (!ad_ignore && E(ad_targ)->health >= E(G->other)->max_health)
	{
		return 0.0f;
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
		Ent (ad_targ).set (&qfields::health, E(G->other)->max_health);
	}
	// if (ad_targ.health > ad_targ.ad_mega_health) ad_targ.health = ad_targ.ad_mega_health;
	if (E(ad_targ)->health > E(ad_targ)->ad_mega_health)
	{
		Ent (ad_targ).set (&qfields::health, E(ad_targ)->ad_mega_health);
	}
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_items.qc:644
void ad_health_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_touch, 3);
	float t0;
	int ad_s;
	// if (self.ad_classtype == ad_CT_HEALMEGA) {
	if (E(G->self)->ad_classtype == G->ad_CT_HEALMEGA)
	{
		// if (other.health >= other.ad_mega_health) return;
		if (E(G->other)->health >= E(G->other)->ad_mega_health)
		{
			return;
		}
		// if (!ad_T_Heal(other, self.healamount, 1)) return;
		t0 = qc::ad_T_Heal(G->other.ofs (), E(G->self)->healamount, 1.0f);
		if (QI(t0)) goto s498652;
		return;
	}
	// if (!ad_T_Heal(other, self.healamount, 0)) return;
	t0 = qc::ad_T_Heal(G->other.ofs (), E(G->self)->healamount, 0.0f);
	if (!QI(t0))
	{
		return;
	}
	// ad_health_touchrandomizer();
s498652:
	qc::ad_health_touchrandomizer();
	// ad_ResetDebuffBurning(other);
	qc::ad_ResetDebuffBurning(G->other.ofs ());
	// ad_ResetDebuffPoisoned(other);
	qc::ad_ResetDebuffPoisoned(G->other.ofs ());
	// sprint(other, "You receive ");
	qc::sprint(G->other.ofs (), QSTR(53895, "You receive "));
	// ad_s = ftos(self.healamount);
	ad_s = QBUILTINI(qb::ftos, E(G->self)->healamount);
	// sprint(other, ad_s);
	qc::sprint(G->other.ofs (), ad_s);
	// sprint(other, " health\n");
	qc::sprint(G->other.ofs (), QSTR(53896, " health\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound(other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_classtype == ad_CT_HEALMEGA) ad_RotDeBuff(other, self.ad_rotting_qty);
	if (E(G->self)->ad_classtype == G->ad_CT_HEALMEGA)
	{
		qc::ad_RotDeBuff(G->other.ofs (), E(G->self)->ad_rotting_qty);
	}
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
}

// ad/ad_items.qc:711
void ad_item_health ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_health, 1);
	float t0, t1;
	// if (ad_health_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_health_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_H_ROTTEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
		F(OFS_RETURN) = qc::ad_item_skintype(G->self.ofs ());
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL15;
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL15));
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 260.0f);
			// else {
			// self.mdl = ad_MODEL_HEAL15B;
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL15B));
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 320.0f);
			// self.noise = ad_SOUND_HEAL15;
		}
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL15));
		// if (self.healamount < 1) self.healamount = ad_HEAL_ROT;
		if (E(G->self)->healamount < 1.0f)
		{
			game::self ().set (&qfields::healamount, G->VR_GRAB_AMMO_POUCH_);
		}
		// self.ad_classtype = ad_CT_HEALROT;
		game::self ().set (&qfields::ad_classtype, G->ad_CT_HEALROT);
		// self.ad_respawn_effect = ad_TRUE;
		game::self ().set (&qfields::ad_respawn_effect, G->TRUE_);
		// self.ad_respawn_ofs = '0 0 16';
		game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// else if (self.spawnflags & ad_H_MEGA) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
		F(OFS_RETURN) = qc::ad_item_skintype(G->self.ofs ());
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL100;
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL100));
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 260.0f);
			// else {
			// self.mdl = ad_MODEL_HEAL100B;
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL100B));
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 320.0f);
			// self.ad_item_skinanim = ad_TRUE;
			game::self ().set (&qfields::ad_item_skinanim, G->TRUE_);
			// self.noise = ad_SOUND_HEAL100;
		}
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL100));
		// if (self.healamount < 1) self.healamount = ad_HEAL_MEGA;
		if (E(G->self)->healamount < 1.0f)
		{
			game::self ().set (&qfields::healamount, G->VR_SHOVE_MINSPEED_);
		}
		// self.ad_classtype = ad_CT_HEALMEGA;
		game::self ().set (&qfields::ad_classtype, G->ad_CT_HEALMEGA);
		// self.ad_part_active = ad_PARTICLE_STYLE_MEGAH;
		game::self ().set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_MEGAH);
		// self.ad_respawn_effect = ad_TRUE;
		game::self ().set (&qfields::ad_respawn_effect, G->TRUE_);
		// self.ad_respawn_ofs = '0 0 28';
		game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 28.0f));
		// self.ad_rotting_qty = 0;
		game::self ().set (&qfields::ad_rotting_qty, 0.0f);
		// else {
		// if (ad_item_skintype(self) == ad_SKIN_MEDIEVAL) {
	}
	else
	{
		F(OFS_RETURN) = qc::ad_item_skintype(G->self.ofs ());
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// self.mdl = ad_MODEL_HEAL25;
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL25));
			// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 260.0f);
			// self.ad_respawn_ofs = '0 0 24';
			game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
			// else {
			// self.mdl = ad_MODEL_HEAL25B;
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL25B));
			// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
			game::self ().set (&qfields::ad_respawn_style, 320.0f);
			// self.ad_respawn_ofs = '0 0 16';
			game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
			// self.ad_item_skinanim = ad_TRUE;
			game::self ().set (&qfields::ad_item_skinanim, G->TRUE_);
			// self.noise = ad_SOUND_HEAL25;
		}
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL25));
		// if (self.healamount < 1) self.healamount = ad_HEAL_NORM;
		if (E(G->self)->healamount < 1.0f)
		{
			game::self ().set (&qfields::healamount, G->IID_ROCKETS_);
		}
		// self.ad_classtype = ad_CT_HEALNORM;
		game::self ().set (&qfields::ad_classtype, G->ad_CT_HEALNORM);
		// self.ad_respawn_effect = ad_TRUE;
		game::self ().set (&qfields::ad_respawn_effect, G->TRUE_);
		// precache_model(self.mdl);
	}
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// self.oldorigin = self.origin + '16 16 0';
		game::self ().set (&qfields::oldorigin, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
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
	game::self ().set (&qfields::ad_touch2, G->ad_health_touch);
	// self.ad_classgroup = ad_CG_HEALTH;
	game::self ().set (&qfields::ad_classgroup, G->VR_SHOVE_MINSPEED_);
	// self.ad_bbmins = ad_VEC_HEAL_MIN;
	game::self ().set (&qfields::ad_bbmins, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_HEAL_MAX;
	game::self ().set (&qfields::ad_bbmaxs, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_HEALTH;
	if (E(G->self)->ad_respawn_time == 0.0f)
	{
		game::self ().set (&qfields::ad_respawn_time, G->VR_MELEE_JUMP_);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:827
void ad_item_healthvial ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_healthvial, 11);
	const Ent self = game::self ();
	int t0;
	// self.ad_classtype = ad_CT_HEALVIAL;
	self.set (&qfields::ad_classtype, G->ad_CT_HEALVIAL);
	// self.ad_respawn_effect = ad_TRUE;
	self.set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_respawn_ofs = '0 0 20';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
	// self.mdl = ad_MODEL_HEAL5;
	self.set (&qfields::mdl, game::Str (G->ad_MODEL_HEAL5));
	// if (self.healamount < 1) self.healamount = rint(2 + (random() * 3));
	if (self->healamount < 1.0f)
	{
		t0 = QI(qbi::random() * 3.0f);
		F(OFS_RETURN) = qbi::rint(2.0f + QF(t0));
		self.set (&qfields::healamount, F(OFS_RETURN));
	}
	// self.noise = ad_SOUND_HEAL05;
	self.set (&qfields::noise, game::Str (G->ad_SOUND_HEAL05));
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 516.0f);
	// self.ad_touch2 = ad_health_touch;
	self.set (&qfields::ad_touch2, G->ad_health_touch);
	// self.ad_classgroup = ad_CG_HEALTH;
	self.set (&qfields::ad_classgroup, G->VR_SHOVE_MINSPEED_);
	// self.ad_bbmins = '-8 -8 0';
	self.set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, 0.0f));
	// self.ad_bbmaxs = '8 8 32';
	self.set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 32.0f));
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_HEALTH;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->VR_MELEE_JUMP_);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:853
void ad_item_healthgem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_healthgem, 1);
	// void() ad_item_healthgem = { ad_item_healthvial(); }
	QCPP_CALL(498887, 0, qct::ad_item_healthvial);
}

// ad/ad_items.qc:859
float ad_armor_pickupcondition (int ad_armplayer, int ad_armitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armor_pickupcondition, 8);
	float ad_arm1, ad_arm2;
	// ad_arm1 = ad_armplayer.armortype * ad_armplayer.armorvalue;
	ad_arm1 = E(ad_armplayer)->armortype * E(ad_armplayer)->armorvalue;
	// ad_arm2 = ad_armitem.armortype * ad_armitem.armorvalue;
	ad_arm2 = E(ad_armitem)->armortype * E(ad_armitem)->armorvalue;
	// if (ad_arm1 >= ad_arm2) return ad_TRUE;
	if (ad_arm1 >= ad_arm2)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_items.qc:871
void ad_armor_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armor_touch, 3);
	float t0;
	// if (ad_armor_pickupcondition(other, self)) return;
	t0 = qc::ad_armor_pickupcondition(G->other.ofs (), G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_armour_touchrandomizer();
	qc::ad_armour_touchrandomizer();
	// other.armortype = self.armortype;
	Ent (G->other).set (&qfields::armortype, E(G->self)->armortype);
	// other.armorvalue = self.armorvalue;
	Ent (G->other).set (&qfields::armorvalue, E(G->self)->armorvalue);
	// other.items = other.items - (other.items & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3)) + self.items;
	t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)57344.0f);
	t0 = t0 + E(G->self)->items;
	Ent (G->other).set (&qfields::items, t0);
	// sprint (other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sprint (other, "\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound(other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
}

// ad/ad_items.qc:901
void ad_item_armor_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armor_setup, 13);
	const Ent self = game::self ();
	// self.ad_classgroup = ad_CG_ARMOR;
	self.set (&qfields::ad_classgroup, G->ad_CG_ARMOR);
	// self.ad_part_active = ad_PARTICLE_STYLE_ARMOR;
	self.set (&qfields::ad_part_active, G->BOT_PARRY_NEAR_);
	// self.ad_touch2 = ad_armor_touch;
	self.set (&qfields::ad_touch2, G->ad_armor_touch);
	// self.ad_bbmins = '-16 -16 0';
	self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 56';
	self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 56.0f));
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_ARMOR;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->VR_MELEE_JUMP_);
	}
	// self.noise = "items/armor1.wav";
	self.set (&qfields::noise, game::Str (QSTR(53900, "items/armor1.wav")));
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:937
void ad_item_armor1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armor1, 1);
	// if (ad_armour_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") { self.mdl = "progs/armour.mdl"; self.skin = 0; }
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(68100, "progs/armour.mdl")));
		game::self ().set (&qfields::skin, 0.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// self.ad_classtype = ad_CT_ARMOR1;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_ARMOR1);
	// self.items = ad_IT_ARMOR1;
	game::self ().set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// if (self.netname == "") self.netname = "Green Armour";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		game::self ().set (&qfields::netname, game::Str (QSTR(68101, "Green Armour")));
	}
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_GRN_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		game::self ().set (&qfields::armortype, G->VR_BLADE_FROM_CLUB_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_GRN_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		game::self ().set (&qfields::armorvalue, G->VR_SHOVE_MINSPEED_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	game::self ().set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	game::self ().set (&qfields::ad_respawn_style, 258.0f);
	// self.ad_respawn_ofs = '0 0 24';
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// ad_item_armor_setup();
	qc::ad_item_armor_setup();
	// };
}

// ad/ad_items.qc:981
void ad_item_armor2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armor2, 1);
	// if (ad_armour_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/armour.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(68100, "progs/armour.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// self.ad_classtype = ad_CT_ARMOR2;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_ARMOR2);
	// self.items = ad_IT_ARMOR2;
	game::self ().set (&qfields::items, G->QVR_VRBITS0_HANDSTRACKED_);
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_YEL_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		game::self ().set (&qfields::armortype, G->VR_MELEE_POMMEL_SWORD_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_YEL_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		game::self ().set (&qfields::armorvalue, G->MIN_CHARMER_DISTANCE_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	game::self ().set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_respawn_ofs = '0 0 24';
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// if (self.spawnflags & ad_ARMOR_BLUE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.netname == "") self.netname = "Blue Armour";
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(68103, "Blue Armour")));
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
		game::self ().set (&qfields::ad_respawn_style, 264.0f);
		// self.skin = 3;
		game::self ().set (&qfields::skin, 3.0f);
		// else {
		// if (self.netname == "") self.netname = "Yellow Armour";
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(68105, "Yellow Armour")));
		}
		// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
		game::self ().set (&qfields::ad_respawn_style, 257.0f);
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
		// ad_item_armor_setup();
	}
	qc::ad_item_armor_setup();
	// };
}

// ad/ad_items.qc:1035
void ad_item_armorInv ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_armorInv, 1);
	// if (ad_armour_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") { self.mdl = "progs/armour.mdl"; self.skin = 2; }
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(68100, "progs/armour.mdl")));
		game::self ().set (&qfields::skin, 2.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// self.ad_classtype = ad_CT_ARMORINV;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_ARMORINV);
	// self.items = ad_IT_ARMOR3;
	game::self ().set (&qfields::items, G->FL_FORCEGRABBABLE_);
	// if (self.netname == "") self.netname = "Red Armour";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		game::self ().set (&qfields::netname, game::Str (QSTR(68106, "Red Armour")));
	}
	// if (self.armortype <= 0) self.armortype = ad_ARMOR_RED_TYPE;
	if (E(G->self)->armortype <= 0.0f)
	{
		game::self ().set (&qfields::armortype, G->VR_MELEE_RELOAD_DOWN_);
	}
	// if (self.armorvalue <= 0) self.armorvalue = ad_ARMOR_RED_VALUE;
	if (E(G->self)->armorvalue <= 0.0f)
	{
		game::self ().set (&qfields::armorvalue, G->MAX_CHARMER_DISTANCE_);
	}
	// self.ad_respawn_effect = ad_TRUE;
	game::self ().set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_RING;
	game::self ().set (&qfields::ad_respawn_style, 260.0f);
	// self.ad_respawn_ofs = '0 0 24';
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// ad_item_armor_setup();
	qc::ad_item_armor_setup();
	// };
}

// ad/ad_items.qc:1060
float ad_DM_RankForWeapon (float ad_w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DM_RankForWeapon, 2);
	// if (ad_w == ad_IT_LIGHTNING) return 1;
	if (ad_w == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		return 1.0f;
	}
	// if (ad_w == ad_IT_ROCKET_LAUNCHER) return 2;
	if (ad_w == G->FL_MONSTER_)
	{
		return 2.0f;
	}
	// if (ad_w == ad_IT_SUPER_NAILGUN) return 3;
	if (ad_w == G->FL_CLIENT_)
	{
		return 3.0f;
	}
	// if (ad_w == ad_IT_GRENADE_LAUNCHER) return 4;
	if (ad_w == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		return 4.0f;
	}
	// if (ad_w == ad_IT_SUPER_SHOTGUN) return 5;
	if (ad_w == G->VR_ATT_DAGGER_)
	{
		return 5.0f;
	}
	// if (ad_w == ad_IT_NAILGUN) return 6;
	if (ad_w == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return 6.0f;
	}
	// return 7; // Axe
	return 7.0f;
}

// ad/ad_items.qc:1072
void ad_DM_Weapon (float, float ad_new)
{
	const FnFrame frame (fnum::ad_DM_Weapon, 2);
	const Ent self = game::self ();
	float ad_oldrank, ad_newrank;
	// ad_oldrank = ad_DM_RankForWeapon (self.weapon);
	ad_oldrank = qc::ad_DM_RankForWeapon(self->weapon);
	// ad_newrank = ad_DM_RankForWeapon (ad_new);
	ad_newrank = qc::ad_DM_RankForWeapon(ad_new);
	// if ( ad_newrank < ad_oldrank ) self.weapon = ad_new;
	if (ad_newrank < ad_oldrank)
	{
		self.set (&qfields::weapon, ad_new);
	}
	// };
}

// ad/ad_items.qc:1083
void ad_bound_other_ammo (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bound_other_ammo, 3);
	// if (ad_targ.ammo_shells > ad_AMMO_MAXSHELLS) ad_targ.ammo_shells = ad_AMMO_MAXSHELLS;
	if (E(ad_targ)->ammo_shells > G->MAX_CHARMER_DISTANCE_)
	{
		Ent (ad_targ).set (&qfields::ammo_shells, G->MAX_CHARMER_DISTANCE_);
	}
	// if (ad_targ.ammo_nails > ad_AMMO_MAXNAILS) ad_targ.ammo_nails = ad_AMMO_MAXNAILS;
	if (E(ad_targ)->ammo_nails > G->MAX_CHARMER_DISTANCE_)
	{
		Ent (ad_targ).set (&qfields::ammo_nails, G->MAX_CHARMER_DISTANCE_);
	}
	// if (ad_targ.ammo_rockets > ad_AMMO_MAXROCKETS) ad_targ.ammo_rockets = ad_AMMO_MAXROCKETS;
	if (E(ad_targ)->ammo_rockets > G->VR_SHOVE_MINSPEED_)
	{
		Ent (ad_targ).set (&qfields::ammo_rockets, G->VR_SHOVE_MINSPEED_);
	}
	// if (ad_targ.ammo_cells > ad_AMMO_MAXCELLS) ad_targ.ammo_cells = ad_AMMO_MAXCELLS;
	if (E(ad_targ)->ammo_cells > G->VR_SHOVE_MINSPEED_)
	{
		Ent (ad_targ).set (&qfields::ammo_cells, G->VR_SHOVE_MINSPEED_);
	}
	// };
}

// ad/ad_items.qc:1092
void ad_weapon_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_touch, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_pickupweapon, ad_pickupmodweapon, ad_pickupammo, ad_moditem, t0;
	// if (VR_AD_WeaponTouch()) return;
	t0 = qc::VR_AD_WeaponTouch() != 0.0f;
	if (QI(t0))
	{
		return;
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
			qc::sprint(G->other.ofs (), QSTR(68107, "Removing Grapple Hook!\n"));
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
			return;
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
			qc::sprint(G->other.ofs (), QSTR(68108, "Removing Shadow Axe!\n"));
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
			return;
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
			return;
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
		Ent (G->other).set (&qfields::ammo_shells, E(G->other)->ammo_shells + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_shells, E(G->other)->ammo_shells + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_shells, E(G->other)->ammo_shells + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_nails, E(G->other)->ammo_nails + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_nails, E(G->other)->ammo_nails + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_rockets, E(G->other)->ammo_rockets + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_rockets, E(G->other)->ammo_rockets + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_cells, E(G->other)->ammo_cells + ad_pickupammo);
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
			return;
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
		Ent (G->other).set (&qfields::ammo_cells, E(G->other)->ammo_cells + ad_pickupammo);
		// else return;
	}
	else
	{
		return;
		// self.ad_aused = self.ad_aused + self.aflag;
	}
	t0 = E(G->self)->ad_aused + E(G->self)->aflag;
	t1 = QF(QCPP_ADDRESS(G->self, fld::ad_aused, 499532));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (self.ad_classtype == ad_CT_UPGRADE_AXE && other.ad_moditems & ad_IT_UPGRADE_AXE)
	if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_AXE && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
	{
		// sprint (other, "You got another axe to grind\n");
		qc::sprint(G->other.ofs (), QSTR(68109, "You got another axe to grind\n"));
		// else if (self.ad_classtype == ad_CT_UPGRADE_GHOOK && other.ad_moditems & ad_IT_UPGRADE_GHOOK)
	}
	else
	{
		if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_GHOOK && (float)((int)E(G->other)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_))
		{
			// sprint (other, "You got a brand new left hook\n");
			qc::sprint(G->other.ofs (), QSTR(68110, "You got a brand new left hook\n"));
			// else if (self.ad_classtype == ad_CT_SUPER_SHOTGUN && other.ad_moditems & ad_IT_UPGRADE_SSG)
		}
		else
		{
			if (E(G->self)->ad_classtype == G->ad_CT_SUPER_SHOTGUN && (float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_))
			{
				// sprint (other, "You got a handful of Shells\n");
				qc::sprint(G->other.ofs (), QSTR(68111, "You got a handful of Shells\n"));
				// else if (self.ad_classtype == ad_CT_UPGRADE_SSG && other.ad_moditems & ad_IT_UPGRADE_SSG)
			}
			else
			{
				if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_SSG && (float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_))
				{
					// sprint (other, "You got triple barrel boomstick\n");
					qc::sprint(G->other.ofs (), QSTR(68112, "You got triple barrel boomstick\n"));
					// else if (self.ad_classtype == ad_CT_LIGHTNING && other.ad_moditems & ad_IT_UPGRADE_LG)
				}
				else
				{
					if (E(G->self)->ad_classtype == G->ad_CT_LIGHTNING && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
					{
						// sprint (other, "You got some AAA batteries\n");
						qc::sprint(G->other.ofs (), QSTR(68113, "You got some AAA batteries\n"));
						// else if (self.ad_classtype == ad_CT_UPGRADE_LG && other.ad_moditems & ad_IT_UPGRADE_LG)
					}
					else
					{
						if (E(G->self)->ad_classtype == G->ad_CT_UPGRADE_LG && (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
						{
							// sprint (other, "You got another burst of plasma\n");
							qc::sprint(G->other.ofs (), QSTR(68114, "You got another burst of plasma\n"));
							// else {
							// sprint (other, "You got the ");
						}
						else
						{
							qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
							// sprint (other, self.netname);
							qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
							// sprint (other, "\n");
							qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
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
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other.ofs ());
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
		Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
		// if (ad_moditem) other.ad_moditems = other.ad_moditems | ad_pickupmodweapon;
		if (ad_moditem != 0.0f)
		{
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupmodweapon));
		}
		// if (deathmatch) ad_DM_Weapon (other.weapon, ad_pickupweapon);
		if (G->deathmatch != 0.0f)
		{
			qc::ad_DM_Weapon(E(G->other)->weapon, ad_pickupweapon);
			// else other.weapon = ad_pickupweapon;
		}
		else
		{
			Ent (G->other).set (&qfields::weapon, ad_pickupweapon);
			// ad_W_SetCurrentAmmo(other);
		}
		qc::ad_W_SetCurrentAmmo(G->other.ofs ());
	}
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// if (coop > 0) { self.target = ""; self.ad_target2 = ""; }
	if (G->coop > 0.0f)
	{
		game::self ().set (&qfields::target, game::Str (QSTR(53425, "")));
		game::self ().set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
	}
	// };
}

// ad/ad_items.qc:1344
void ad_weapon_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_start, 11);
	const Ent self = game::self ();
	// self.ad_classgroup = ad_CG_WEAPON;
	self.set (&qfields::ad_classgroup, G->VR_THROW_MISSILE_SPEED_);
	// self.ad_touch2 = ad_weapon_touch;
	self.set (&qfields::ad_touch2, G->ad_weapon_touch);
	// self.ad_bbmins = ad_VEC_WPNS_MIN;
	self.set (&qfields::ad_bbmins, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_WPNS_MAX;
	self.set (&qfields::ad_bbmaxs, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_WEAPON;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->IID_LAVA_NAILGUN_);
	}
	// self.noise = ad_WEAPON_PICKUP;
	self.set (&qfields::noise, game::Str (G->ad_WEAPON_PICKUP));
	// self.ad_aused = 0;
	self.set (&qfields::ad_aused, 0.0f);
	// ad_item_start ();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:1376
void ad_weapon_upgrade_axe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_axe, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") { self.mdl = ad_MODEL_GWEAP_UPAXE; self.skin = 4; }
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_UPAXE));
		self.set (&qfields::skin, 4.0f);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_UPGRADE_AXE;
	self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.ad_classtype = ad_CT_UPGRADE_AXE;
	self.set (&qfields::ad_classtype, G->ad_CT_UPGRADE_AXE);
	// if (self.netname == "") self.netname = "Shadow Axe";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68115, "Shadow Axe")));
	}
	// if (self.ad_upgrade_axe != 0) self.ad_upgrade_axe = ad_FALSE;
	if (self->ad_upgrade_axe != 0.0f)
	{
		self.set (&qfields::ad_upgrade_axe, 0.0f);
	}
	// self.aflag = 0;
	self.set (&qfields::aflag, 0.0f);
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1410
void ad_weapon_upgrade_ghook ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_ghook, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_GHOOK;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_GHOOK));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_UPGRADE_GHOOK;
	self.set (&qfields::weapon, G->VR_HANDGUARD_MAIN_);
	// self.ad_classtype = ad_CT_UPGRADE_GHOOK;
	self.set (&qfields::ad_classtype, G->ad_CT_UPGRADE_GHOOK);
	// if (self.netname == "") self.netname = "Grapple Hook";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68116, "Grapple Hook")));
	}
	// if (self.ad_upgrade_ghook != 0) self.ad_upgrade_ghook = ad_FALSE;
	if (self->ad_upgrade_ghook != 0.0f)
	{
		self.set (&qfields::ad_upgrade_ghook, 0.0f);
	}
	// if (self.ad_fall_dmg == 0) self.ad_fall_dmg = -1;
	if (self->ad_fall_dmg == 0.0f)
	{
		self.set (&qfields::ad_fall_dmg, -1.0f);
	}
	// self.aflag = 0;
	self.set (&qfields::aflag, 0.0f);
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1448
void ad_weapon_upgrade_ssg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_ssg, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_UPSSG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_UPSSG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_UPGRADE_SSG;
	self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
	// self.ad_classtype = ad_CT_UPGRADE_SSG;
	self.set (&qfields::ad_classtype, G->ad_CT_UPGRADE_SSG);
	// if (self.netname == "") self.netname = "Widowmaker Shotgun";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68117, "Widowmaker Shotgun")));
	}
	// if (self.ad_upgrade_ssg != 0) self.ad_upgrade_ssg = ad_FALSE;
	if (self->ad_upgrade_ssg != 0.0f)
	{
		self.set (&qfields::ad_upgrade_ssg, 0.0f);
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1486
void ad_weapon_upgrade_lg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_upgrade_lg, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_UPLG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_UPLG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_UPGRADE_LG;
	self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ad_classtype = ad_CT_UPGRADE_LG;
	self.set (&qfields::ad_classtype, G->ad_CT_UPGRADE_LG);
	// if (self.netname == "") self.netname = "Plasma Gun";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68118, "Plasma Gun")));
	}
	// if (self.ad_upgrade_lg != 0) self.ad_upgrade_lg = ad_FALSE;
	if (self->ad_upgrade_lg != 0.0f)
	{
		self.set (&qfields::ad_upgrade_lg, 0.0f);
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_CELLS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1524
void ad_weapon_axe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_axe, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_AXE;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_AXE));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_AXE;
	self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.ad_classtype = ad_CT_AXE;
	self.set (&qfields::ad_classtype, G->ad_CT_AXE);
	// if (self.netname == "") self.netname = "Quake Axe";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68119, "Quake Axe")));
	}
	// self.aflag = 0;
	self.set (&qfields::aflag, 0.0f);
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1559
void ad_weapon_shotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_shotgun, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_SG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_SG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_SHOTGUN;
	self.set (&qfields::weapon, G->TRUE_);
	// self.ad_classtype = ad_CT_SHOTGUN;
	self.set (&qfields::ad_classtype, G->ad_CT_SHOTGUN);
	// if (self.netname == "") self.netname = "Sawn-off Shotgun";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68120, "Sawn-off Shotgun")));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1596
void ad_weapon_supershotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_supershotgun, 3);
	const Ent self = game::self ();
	int t0;
	// if (world.model == "maps/end.bsp") {
	if (QCPP_SEQ(E(G->world)->model, QSTR(68121, "maps/end.bsp")))
	{
		// self.classname = "weapon_upgrade_ssg";
		self.set (&qfields::classname, game::Str (QSTR(68122, "weapon_upgrade_ssg")));
		// ad_weapon_upgrade_ssg();
		qc::ad_weapon_upgrade_ssg();
		// return;
		return;
	}
	// if (ad_query_configflag(ad_SVR_UPDSSG)) { ad_weapon_upgrade_ssg(); return; }
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f);
	if (t0)
	{
		qc::ad_weapon_upgrade_ssg();
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_SSG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_SSG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_GWEAP_UPSSG); // Widowmaker (pre-cache)
	QBUILTIN(qb::precache_model, G->ad_MODEL_GWEAP_UPSSG);
	// self.weapon = ad_IT_SUPER_SHOTGUN;
	self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
	// self.ad_classtype = ad_CT_SUPER_SHOTGUN;
	self.set (&qfields::ad_classtype, G->ad_CT_SUPER_SHOTGUN);
	// if (self.netname == "") self.netname = "Double-barrelled Shotgun";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54098, "Double-barrelled Shotgun")));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_SHELLS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1646
void ad_weapon_nailgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_nailgun, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_NG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_NG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_NAILGUN;
	self.set (&qfields::weapon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_classtype = ad_CT_NAILGUN;
	self.set (&qfields::ad_classtype, G->ad_CT_NAILGUN);
	// if (self.netname == "") self.netname = "Nailgun";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54102, "Nailgun")));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_NAILS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->IID_LAVA_NAILGUN_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1683
void ad_weapon_supernailgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_supernailgun, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_SNG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_SNG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_SUPER_NAILGUN;
	self.set (&qfields::weapon, G->FL_CLIENT_);
	// self.ad_classtype = ad_CT_SUPER_NAILGUN;
	self.set (&qfields::ad_classtype, G->ad_CT_SUPER_NAILGUN);
	// if (self.netname == "") self.netname = "Super Nailgun";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54106, "Super Nailgun")));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_NAILS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->IID_LAVA_NAILGUN_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1720
void ad_weapon_grenadelauncher ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_grenadelauncher, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_GL;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_GL));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_GRENADE_LAUNCHER;
	self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// self.ad_classtype = ad_CT_GRENADE_LAUNCHER;
	self.set (&qfields::ad_classtype, G->ad_CT_GRENADE_LAUNCHER);
	// if (self.netname == "") self.netname = "Grenade Launcher";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54110, "Grenade Launcher")));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_ROCKETS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1757
void ad_weapon_rocketlauncher ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_rocketlauncher, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_RL;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_RL));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_ROCKET_LAUNCHER;
	self.set (&qfields::weapon, G->FL_MONSTER_);
	// self.ad_classtype = ad_CT_ROCKET_LAUNCHER;
	self.set (&qfields::ad_classtype, G->ad_CT_ROCKET_LAUNCHER);
	// if (self.netname == "") self.netname = "Rocket Launcher";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54116, "Rocket Launcher")));
	}
	// if (self.aflag == 0) self.aflag = ad_AMMO_ROCKETS_WPN;
	if (self->aflag == 0.0f)
	{
		self.set (&qfields::aflag, G->AID_LAVA_NAILS_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1794
void ad_weapon_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_lightning, 3);
	const Ent self = game::self ();
	int t0;
	// if (world.model == "maps/end.bsp") {
	if (QCPP_SEQ(E(G->world)->model, QSTR(68121, "maps/end.bsp")))
	{
		// self.classname = "weapon_upgrade_lg";
		self.set (&qfields::classname, game::Str (QSTR(68123, "weapon_upgrade_lg")));
		// ad_weapon_upgrade_lg();
		qc::ad_weapon_upgrade_lg();
		// return;
		return;
	}
	// if (ad_query_configflag(ad_SVR_UPDLG)) { ad_weapon_upgrade_lg(); return; }
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f);
	if (t0)
	{
		qc::ad_weapon_upgrade_lg();
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = ad_MODEL_GWEAP_LG;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_GWEAP_LG));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.weapon = ad_IT_LIGHTNING;
	self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ad_classtype = ad_CT_LIGHTNING;
	self.set (&qfields::ad_classtype, G->ad_CT_LIGHTNING);
	// if (self.netname == "") self.netname = "Thunderbolt";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54121, "Thunderbolt")));
	}
	// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_WPN;
	if (self->aflag < 1.0f)
	{
		self.set (&qfields::aflag, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.aflag < 0) self.aflag = 0;
	}
	else if (self->aflag < 0.0f)
	{
		self.set (&qfields::aflag, 0.0f);
	}
	// ad_weapon_start();
	qc::ad_weapon_start();
	// };
}

// ad/ad_items.qc:1824
float ad_ammo_pickupcondition (int ad_ammoplayer, int ad_ammoitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_pickupcondition, 3);
	// if (ad_ammoitem.ad_classtype == ad_CT_AMMOSHELLS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMOSHELLS)
	{
		// if (ad_ammoplayer.ammo_shells >= ad_AMMO_MAXSHELLS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_shells >= G->MAX_CHARMER_DISTANCE_)
		{
			return G->TRUE_;
		}
		// else return ad_FALSE;
		return 0.0f;
	}
	// else if (ad_ammoitem.ad_classtype == ad_CT_AMMONAILS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMONAILS)
	{
		// if (ad_ammoplayer.ammo_nails >= ad_AMMO_MAXNAILS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_nails >= G->MAX_CHARMER_DISTANCE_)
		{
			return G->TRUE_;
		}
		// else return ad_FALSE;
		return 0.0f;
	}
	// else if (ad_ammoitem.ad_classtype == ad_CT_AMMOROCKETS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMOROCKETS)
	{
		// if (ad_ammoplayer.ammo_rockets >= ad_AMMO_MAXROCKETS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_rockets >= G->VR_SHOVE_MINSPEED_)
		{
			return G->TRUE_;
		}
		// else return ad_FALSE;
		return 0.0f;
	}
	// else if (ad_ammoitem.ad_classtype == ad_CT_AMMOCELLS) {
	if (E(ad_ammoitem)->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// if (ad_ammoplayer.ammo_cells >= ad_AMMO_MAXCELLS) return ad_TRUE;
		if (E(ad_ammoplayer)->ammo_cells >= G->VR_SHOVE_MINSPEED_)
		{
			return G->TRUE_;
		}
		// else return ad_FALSE;
		return 0.0f;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_items.qc:1847
void ad_ammo_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_touch, 2);
	float ad_best, t0;
	// if (VR_Run_RefusesEnt(self)) return; // QVR: Melee Only, no rounds (vr_run_meleeonly.qc)
	t0 = qc::VR_Run_RefusesEnt(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_ammo_pickupcondition(other,self)) return;
	t0 = qc::ad_ammo_pickupcondition(G->other.ofs (), G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_AMMOSHELLS)
	if (E(G->self)->ad_classtype == G->ad_CT_AMMOSHELLS)
	{
		// other.ammo_shells = other.ammo_shells + self.aflag;
		t0 = E(G->other)->ammo_shells + E(G->self)->aflag;
		Ent (G->other).set (&qfields::ammo_shells, t0);
		// else if (self.ad_classtype == ad_CT_AMMONAILS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMONAILS)
	{
		// other.ammo_nails = other.ammo_nails + self.aflag;
		t0 = E(G->other)->ammo_nails + E(G->self)->aflag;
		Ent (G->other).set (&qfields::ammo_nails, t0);
		// else if (self.ad_classtype == ad_CT_AMMOROCKETS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMOROCKETS)
	{
		// other.ammo_rockets = other.ammo_rockets + self.aflag;
		t0 = E(G->other)->ammo_rockets + E(G->self)->aflag;
		Ent (G->other).set (&qfields::ammo_rockets, t0);
		// else if (self.ad_classtype == ad_CT_AMMOCELLS)
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// other.ammo_cells = other.ammo_cells + self.aflag;
		t0 = E(G->other)->ammo_cells + E(G->self)->aflag;
		Ent (G->other).set (&qfields::ammo_cells, t0);
	}
	// self.ad_aused = self.ad_aused + self.aflag;
	t0 = E(G->self)->ad_aused + E(G->self)->aflag;
	game::self ().set (&qfields::ad_aused, t0);
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other.ofs ());
	// sprint (other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sprint (other, "\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_ammo_touchrandomizer();
	qc::ad_ammo_touchrandomizer();
	// ad_best = ad_W_BestWeapon(other);
	ad_best = qc::ad_W_BestWeapon(G->other.ofs ());
	// if ( other.weapon == ad_best ) {
	if (E(G->other)->weapon == ad_best)
	{
		// other.weapon = ad_W_BestWeapon(other);
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->other.ofs ());
		Ent (G->other).set (&qfields::weapon, F(OFS_RETURN));
		// ad_W_SetCurrentAmmo (other);
		qc::ad_W_SetCurrentAmmo(G->other.ofs ());
	}
	// ad_W_SetCurrentAmmo(other);
	qc::ad_W_SetCurrentAmmo(G->other.ofs ());
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
}

// ad/ad_items.qc:1908
void ad_item_ammo_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_ammo_setup, 13);
	const Ent self = game::self ();
	float t1;
	int t0;
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// self.ad_touch2 = ad_ammo_touch;
	self.set (&qfields::ad_touch2, G->ad_ammo_touch);
	// self.ad_classgroup = ad_CG_AMMOITEM;
	self.set (&qfields::ad_classgroup, G->MAX_CHARMER_DISTANCE_);
	// self.ad_bbmins = ad_VEC_AMMO_MIN;
	self.set (&qfields::ad_bbmins, G->ad_VEC_HEAL_MIN);
	// self.ad_bbmaxs = ad_VEC_AMMO_MAX;
	self.set (&qfields::ad_bbmaxs, G->ad_VEC_HEAL_MAX);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_AMMO;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->IID_LAVA_NAILGUN_);
	}
	// self.noise = ad_AMMO_PICKUP;
	self.set (&qfields::noise, game::Str (G->ad_AMMO_PICKUP));
	// self.ad_aused = 0;
	self.set (&qfields::ad_aused, 0.0f);
	// if (self.ad_item_tossvel > 0)
	if (self->ad_item_tossvel > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = QI(self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_));
		self.set (&qfields::spawnflags, QF(t0));
	}
	// if (!ad_query_configflag(ad_SVR_ITEMOFFSET)) {
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_));
	if (!t0)
	{
		// self.oldorigin = self.origin + '16 16 0';
		self.set (&qfields::oldorigin, self->origin + glm::vec3(16.0f, 16.0f, 0.0f));
		// setorigin(self, self.oldorigin);
		QBUILTIN(qb::setorigin, G->self, self->oldorigin);
	}
	// self.skin = ad_item_skintype(self);
	F(OFS_RETURN) = qc::ad_item_skintype(G->self.ofs ());
	self.set (&qfields::skin, F(OFS_RETURN));
	// if (world.ad_no_item_rotate && self.angles_y == 0) self.angles_y = 360;
	t0 = QI(E(G->world)->ad_no_item_rotate);
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = self->angles.y == 0.0f;
	}
	if (QF(t0) && t1)
	{
		QSETF(G->self, fld::angles_y, 500277, 360.0f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (self->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 500285, F(OFS_RETURN));
	}
	// if (self.spawnflags & ad_A_LID) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
		// self.ad_attachment.owner = self;
		Ent (self->ad_attachment).set (&qfields::owner, G->self);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start ();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:1985
void ad_item_shells ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_shells, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_shells1.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68124, "progs/ammo_shells1.mdl")));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidlarge.mdl";
		if (QCPP_SEQ(self->ad_headmdl, QSTR(53425, "")))
		{
			self.set (&qfields::ad_headmdl, game::Str (QSTR(68125, "progs/ammo_lidlarge.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_SHELLS_LGR;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->IID_ANTIGRAV_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_shells0.mdl";
	}
	else
	{
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68126, "progs/ammo_shells0.mdl")));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidsmall.mdl";
		if (QCPP_SEQ(self->ad_headmdl, QSTR(53425, "")))
		{
			self.set (&qfields::ad_headmdl, game::Str (QSTR(68127, "progs/ammo_lidsmall.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_SHELLS_SML;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->VR_MELEE_JUMP_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// self.ad_classtype = ad_CT_AMMOSHELLS;
	self.set (&qfields::ad_classtype, G->ad_CT_AMMOSHELLS);
	// if (self.netname == "") self.netname = "box of shells";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68128, "box of shells")));
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 257.0f);
	// self.ad_respawn_ofs = '0 0 24';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	self.set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	self.set (&qfields::ad_frame_override, 0.0f);
	// if (self.ad_frame_box == -1) {
	if (self->ad_frame_box == -1.0f)
	{
		// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_A_LID;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// self.ad_frame_box = 0;
		self.set (&qfields::ad_frame_box, 0.0f);
	}
	// if (self.ad_progspawnlist > 0)
	if (self->ad_progspawnlist > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		self.set (&qfields::spawnflags, t0);
	}
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
}

// ad/ad_items.qc:2052
void ad_item_spikes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_spikes, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_nails1.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68129, "progs/ammo_nails1.mdl")));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidlarge.mdl";
		if (QCPP_SEQ(self->ad_headmdl, QSTR(53425, "")))
		{
			self.set (&qfields::ad_headmdl, game::Str (QSTR(68125, "progs/ammo_lidlarge.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_NAILS_LGR;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->MG3_BASE_HEALTH_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_nails0.mdl";
	}
	else
	{
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68130, "progs/ammo_nails0.mdl")));
		}
		// if (self.ad_headmdl == "") self.ad_headmdl = "progs/ammo_lidsmall.mdl";
		if (QCPP_SEQ(self->ad_headmdl, QSTR(53425, "")))
		{
			self.set (&qfields::ad_headmdl, game::Str (QSTR(68127, "progs/ammo_lidsmall.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_NAILS_SML;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->IID_ROCKETS_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// self.ad_classtype = ad_CT_AMMONAILS;
	self.set (&qfields::ad_classtype, G->ad_CT_AMMONAILS);
	// if (self.netname == "") self.netname = "box of nails";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68131, "box of nails")));
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 320.0f);
	// self.ad_respawn_ofs = '0 0 24';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	self.set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	self.set (&qfields::ad_frame_override, 0.0f);
	// if (self.ad_frame_box == -1) {
	if (self->ad_frame_box == -1.0f)
	{
		// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_A_LID;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// self.ad_frame_box = 0;
		self.set (&qfields::ad_frame_box, 0.0f);
	}
	// if (self.ad_progspawnlist > 0)
	if (self->ad_progspawnlist > 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		self.set (&qfields::spawnflags, t0);
	}
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
}

// ad/ad_items.qc:2118
void ad_item_rockets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_rockets, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_rockets1.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68132, "progs/ammo_rockets1.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_ROCKETS_LGR;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->MOVETYPE_BOUNCE_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_rockets0.mdl";
	}
	else
	{
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68133, "progs/ammo_rockets0.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_ROCKETS_SML;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->AID_LAVA_NAILS_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.ad_classtype = ad_CT_AMMOROCKETS;
	self.set (&qfields::ad_classtype, G->ad_CT_AMMOROCKETS);
	// if (self.netname == "") self.netname = "box of rockets";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68134, "box of rockets")));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 320.0f);
	// self.ad_respawn_ofs = '0 0 24';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	self.set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_frame_override = ad_TRUE;
	self.set (&qfields::ad_frame_override, G->TRUE_);
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
}

// ad/ad_items.qc:2170
void ad_item_cells ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_cells, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/ammo_battery1.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68135, "progs/ammo_battery1.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_LGR;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->IID_EMPATHY_SHIELDS_);
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/ammo_battery0.mdl";
	}
	else
	{
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68136, "progs/ammo_battery0.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_SML;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.ad_classtype = ad_CT_AMMOCELLS;
	self.set (&qfields::ad_classtype, G->ad_CT_AMMOCELLS);
	// if (self.netname == "") self.netname = "battery";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68137, "battery")));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 258.0f);
	// self.ad_respawn_ofs = '0 0 24';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	self.set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_frame_override = ad_FALSE;
	self.set (&qfields::ad_frame_override, 0.0f);
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
}

// ad/ad_items.qc:2220
void ad_item_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_plasma, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_ammo_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_A_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (world.model == "maps/ad_dm5.bsp") self.mdl = "progs/ammo_cells1.mdl";
		if (QCPP_SEQ(E(G->world)->model, QSTR(68138, "maps/ad_dm5.bsp")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68139, "progs/ammo_cells1.mdl")));
			// else if (self.mdl == "") self.mdl = "progs/ammo_cells1.mdl";
		}
		else if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68139, "progs/ammo_cells1.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_LGR;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->IID_EMPATHY_SHIELDS_);
		}
		// else {
		// if (world.model == "maps/ad_dm5.bsp") self.mdl = "progs/ammo_cells0.mdl";
	}
	else
	{
		if (QCPP_SEQ(E(G->world)->model, QSTR(68138, "maps/ad_dm5.bsp")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68140, "progs/ammo_cells0.mdl")));
			// else if (self.mdl == "") self.mdl = "progs/ammo_cells0.mdl";
		}
		else if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68140, "progs/ammo_cells0.mdl")));
		}
		// if (self.aflag < 1) self.aflag = ad_AMMO_CELLS_SML;
		if (self->aflag < 1.0f)
		{
			self.set (&qfields::aflag, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.ad_classtype = ad_CT_AMMOCELLS;
	self.set (&qfields::ad_classtype, G->ad_CT_AMMOCELLS);
	// if (self.netname == "") self.netname = "box of cells";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68141, "box of cells")));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_A_LID);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_RING;
	self.set (&qfields::ad_respawn_style, 264.0f);
	// self.ad_respawn_ofs = '0 0 24';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.ad_respawn_effect = ad_TRUE;
	self.set (&qfields::ad_respawn_effect, G->TRUE_);
	// self.ad_frame_override = ad_TRUE;
	self.set (&qfields::ad_frame_override, G->TRUE_);
	// ad_item_ammo_setup();
	qc::ad_item_ammo_setup();
	// };
}

// ad/ad_items.qc:2254
void ad_key_touchbindmsg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_touchbindmsg, 6);
	const Ent self = game::self ();
	// sound (self.enemy, ad_CHAN_VOICE, ad_SOUND_TALK, 1, ad_ATTN_NORM);
	F(OFS_PARM0) = self->enemy.bits ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = G->ad_SOUND_TALK;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(500655, 5, qct::sound);
	// ad_centerprint(self.enemy, "Press 'i' Key to open Inventory\nTo see what \bArcane keys\b you have!\n");
	F(OFS_PARM0) = self->enemy.bits ();
	I(OFS_PARM1) = QSTR(68142, "Press 'i' Key to open Inventory\nTo see what ........... you ...");
	QCPP_CALL(500658, 2, qct::ad_centerprint);
	// };
}

// ad/ad_items.qc:2261
float ad_key_pickupcondition (int ad_keyplayer, int ad_keyitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_pickupcondition, 3);
	// if (ad_keyitem.ad_classtype == ad_CT_CUSTOMKEY) {
	if (E(ad_keyitem)->ad_classtype == G->ad_CT_CUSTOMKEY)
	{
		// if (ad_keyplayer.ad_moditems & ad_keyitem.ad_moditems) return ad_TRUE;
		if ((float)((int)E(ad_keyplayer)->ad_moditems & (int)E(ad_keyitem)->ad_moditems) != 0.0f)
		{
			return G->TRUE_;
		}
		// else return ad_FALSE;
		return 0.0f;
	}
	// if ( ad_keyplayer.items & ad_keyitem.items ) return ad_TRUE;
	if ((float)((int)E(ad_keyplayer)->items & (int)E(ad_keyitem)->items) != 0.0f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_items.qc:2275
void ad_key_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_touch, 3);
	float t0, t1;
	// if (ad_key_pickupcondition(other, self)) return;
	t0 = qc::ad_key_pickupcondition(G->other.ofs (), G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// sprint (other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sprint (other,"\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// if (self.ad_moditems > 0) {
	if (E(G->self)->ad_moditems > 0.0f)
	{
		// other.ad_moditems = other.ad_moditems | self.ad_moditems;
		t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
		Ent (G->other).set (&qfields::ad_moditems, t0);
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// other.ad_ckeyname1 = self.netname;
			Ent (G->other).set (&qfields::ad_ckeyname1, E(G->self)->netname);
			// other.ad_ckeyskin1 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin1, 500720));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else if (self.ad_moditems & ad_IT_CKEY2) {
		}
		else if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// other.ad_ckeyname2 = self.netname;
			Ent (G->other).set (&qfields::ad_ckeyname2, E(G->self)->netname);
			// other.ad_ckeyskin2 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin2, 500731));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else if (self.ad_moditems & ad_IT_CKEY3) {
		}
		else if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// other.ad_ckeyname3 = self.netname;
			Ent (G->other).set (&qfields::ad_ckeyname3, E(G->self)->netname);
			// other.ad_ckeyskin3 = self.ad_ckeyhudskin;
			t1 = QF(QCPP_ADDRESS(G->other, fld::ad_ckeyskin3, 500742));
			QCPP_STOREP(QI(t1), QI(E(G->self)->ad_ckeyhudskin));
			// else {
			// other.ad_ckeyname4 = self.netname;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_ckeyname4, E(G->self)->netname);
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
		game::self ().set (&qfields::ad_respawn_time, G->AID_LAVA_NAILS_);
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
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// if (coop > 0) self.target = "";
	if (G->coop > 0.0f)
	{
		game::self ().set (&qfields::target, game::Str (QSTR(53425, "")));
	}
	// if (self.ad_moditems > 0 && other.ad_ckeyhint == ad_FALSE) {
	if (E(G->self)->ad_moditems > 0.0f && E(G->other)->ad_ckeyhint == G->cVR_OffHand)
	{
		// self.enemy = other;  // Store for later
		game::self ().set (&qfields::enemy, G->other);
		// if (self.ad_ckeyhint == ad_TRUE) other.ad_ckeyhint = ad_TRUE;
		if (E(G->self)->ad_ckeyhint == G->TRUE_)
		{
			Ent (G->other).set (&qfields::ad_ckeyhint, G->TRUE_);
			// };
			return;
		}
		// other.ad_ckeyhint = ad_TRUE; // Only works once
		Ent (G->other).set (&qfields::ad_ckeyhint, G->TRUE_);
		// self.think = ad_key_touchbindmsg;
		game::self ().set (&qfields::think, G->ad_key_touchbindmsg);
		// self.nextthink = time + 3;
		game::self ().set (&qfields::nextthink, G->time + 3.0f);
	}
	// };
}

// ad/ad_items.qc:2346
void ad_key_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_key_setup, 3);
	const Ent self = game::self ();
	// if (self.noise == "") {
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		// if (self.worldtype == 1) self.noise = "misc/runekey.wav";
		if (self->worldtype == 1.0f)
		{
			self.set (&qfields::noise, game::Str (QSTR(53968, "misc/runekey.wav")));
			// else if (self.worldtype == 2) self.noise = "misc/basekey.wav";
		}
		else if (self->worldtype == 2.0f)
		{
			self.set (&qfields::noise, game::Str (QSTR(53969, "misc/basekey.wav")));
			// else self.noise = "misc/medkey.wav";
		}
		else
		{
			self.set (&qfields::noise, game::Str (QSTR(53967, "misc/medkey.wav")));
			// precache_sound (self.noise);
		}
	}
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.ad_touch2 = ad_key_touch;
	self.set (&qfields::ad_touch2, G->ad_key_touch);
	// self.ad_classgroup = ad_CG_KEY;
	self.set (&qfields::ad_classgroup, G->VR_GRENSHOT_KNOCK_MIN_);
	// self.ad_bbmins = ad_VEC_KEYS_MIN;
	self.set (&qfields::ad_bbmins, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	self.set (&qfields::ad_bbmaxs, G->VEC_HULL_MAX_);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_KEY;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->VR_MELEE_TIPJUMP_);
	}
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:2387
void ad_item_key1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_key1, 2);
	const Ent self = game::self ();
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(self->worldtype))
	{
		self.set (&qfields::worldtype, E(G->world)->worldtype);
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.worldtype == 1) {
	if (self->worldtype == 1.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_runic.mdl"; // progs/m_s_key.mdl
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68143, "progs/key_runic.mdl")));
		}
		// if (self.netname == "") self.netname = "silver runekey";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(53973, "silver runekey")));
		}
		// else if (self.worldtype == 2) {
	}
	else if (self->worldtype == 2.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_base.mdl"; // progs/b_s_key.mdl
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68144, "progs/key_base.mdl")));
		}
		// if (self.netname == "") self.netname = "silver keycard";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(53975, "silver keycard")));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/key_medieval.mdl"; // progs/w_s_key.mdl
	}
	else
	{
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68145, "progs/key_medieval.mdl")));
		}
		// if (self.netname == "") self.netname = "silver key";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(53971, "silver key")));
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.skin = 2;
	self.set (&qfields::skin, 2.0f);
	// self.items = ad_IT_KEY1;
	self.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// self.ad_classtype = ad_CT_SILVERKEY;
	self.set (&qfields::ad_classtype, G->ad_CT_SILVERKEY);
	// self.ad_part_active = ad_PARTICLE_STYLE_KEYSILVER;
	self.set (&qfields::ad_part_active, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	// self.ad_respawn_ofs = '0 0 20';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
}

// ad/ad_items.qc:2438
void ad_item_key2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_key2, 2);
	const Ent self = game::self ();
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(self->worldtype))
	{
		self.set (&qfields::worldtype, E(G->world)->worldtype);
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.worldtype == 1) {
	if (self->worldtype == 1.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_runic.mdl"; // progs/m_g_key.mdl
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68143, "progs/key_runic.mdl")));
		}
		// if (self.netname == "") self.netname = "gold runekey";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(53985, "gold runekey")));
		}
		// else if (self.worldtype == 2) {
	}
	else if (self->worldtype == 2.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_base.mdl"; // progs/b_g_key.mdl
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68144, "progs/key_base.mdl")));
		}
		// if (self.netname == "") self.netname = "gold keycard";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(53987, "gold keycard")));
		}
		// else {
		// if (self.mdl == "") self.mdl = "progs/key_medieval.mdl"; // progs/w_g_key.mdl
	}
	else
	{
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68145, "progs/key_medieval.mdl")));
		}
		// if (self.netname == "") self.netname = "gold key";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(53983, "gold key")));
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.skin = 6;
	self.set (&qfields::skin, 6.0f);
	// self.items = ad_IT_KEY2;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// self.ad_classtype = ad_CT_GOLDKEY;
	self.set (&qfields::ad_classtype, G->ad_CT_GOLDKEY);
	// self.ad_part_active = ad_PARTICLE_STYLE_KEYGOLD;
	self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_KEYGOLD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 513.0f);
	// self.ad_respawn_ofs = '0 0 20';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
}

// ad/ad_items.qc:2495
void ad_item_keyx ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_keyx, 2);
	const Ent self = game::self ();
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(self->worldtype))
	{
		self.set (&qfields::worldtype, E(G->world)->worldtype);
	}
	// if (self.mdl == "") {
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		// dprint("\b[CUSTOM KEY]\b Missing model\n");
		QBUILTIN(qb::dprint, QSTR(68147, "............ Missing model\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (self->ad_exactskin > 0.0f)
	{
		self.set (&qfields::skin, self->ad_exactskin);
	}
	// if (self.skin <= 0) self.skin = 0;
	if (self->skin <= 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	// if (self.ad_ckeyhudskin == 0) self.ad_ckeyhudskin = self.skin;
	if (self->ad_ckeyhudskin == 0.0f)
	{
		self.set (&qfields::ad_ckeyhudskin, self->skin);
	}
	// if (self.spawnflags & ad_ITEM_CKEY1) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY1;
		self.set (&qfields::ad_moditems, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// if (self.netname == "") self.netname = "Arcane Key 1";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(68148, "Arcane Key 1")));
		}
		// self.ad_ckeyskin1 = self.ad_ckeyhudskin;
		self.set (&qfields::ad_ckeyskin1, self->ad_ckeyhudskin);
		// else if (self.spawnflags & ad_ITEM_CKEY2) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY2;
		self.set (&qfields::ad_moditems, G->QVR_VRBITS0_HANDSTRACKED_);
		// if (self.netname == "") self.netname = "Arcane Key 2";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(68149, "Arcane Key 2")));
		}
		// else if (self.spawnflags & ad_ITEM_CKEY3) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY3;
		self.set (&qfields::ad_moditems, G->FL_FORCEGRABBABLE_);
		// if (self.netname == "") self.netname = "Arcane Key 3";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(68150, "Arcane Key 3")));
		}
		// else if (self.spawnflags & ad_ITEM_CKEY4) {
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.ad_moditems = ad_IT_CKEY4;
		self.set (&qfields::ad_moditems, G->SPAWNFLAG_SF_SILENT_WAKEUP_);
		// if (self.netname == "") self.netname = "Arcane Key 4";
		if (QCPP_SEQ(self->netname, QSTR(53425, "")))
		{
			self.set (&qfields::netname, game::Str (QSTR(68151, "Arcane Key 4")));
		}
		// else {
		// dprint("\b[CUSTOM KEY]\b Missing spawnflag key number!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(68152, "............ Missing spawnflag key number!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
		// self.ad_classtype = ad_CT_CUSTOMKEY;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_CUSTOMKEY);
	// self.items = ad_IT_KEY1 | ad_IT_KEY2;
	self.set (&qfields::items, 393216.0f);
	// if (self.ad_message2 == "KEYGOLD") self.ad_part_active = ad_PARTICLE_STYLE_KEYGOLD;
	if (QCPP_SEQ(self->ad_message2, QSTR(67537, "KEYGOLD")))
	{
		self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_KEYGOLD);
		// else if (self.ad_message2 == "KEYSILVER") self.ad_part_active = ad_PARTICLE_STYLE_KEYSILVER;
	}
	else if (QCPP_SEQ(self->ad_message2, QSTR(67538, "KEYSILVER")))
	{
		self.set (&qfields::ad_part_active, G->TOOCLOSE_CHARMER_DISTANCE_);
		// else if (self.ad_message2 == "KEYRED") self.ad_part_active = ad_PARTICLE_STYLE_KEYRED;
	}
	else if (QCPP_SEQ(self->ad_message2, QSTR(67539, "KEYRED")))
	{
		self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_KEYRED);
		// else if (self.ad_message2 == "KEYGREEN") self.ad_part_active = ad_PARTICLE_STYLE_KEYGREEN;
	}
	else if (QCPP_SEQ(self->ad_message2, QSTR(67540, "KEYGREEN")))
	{
		self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_KEYGREEN);
		// else if (self.ad_message2 == "KEYPURPLE") self.ad_part_active = ad_PARTICLE_STYLE_KEYPURPLE;
	}
	else if (QCPP_SEQ(self->ad_message2, QSTR(67541, "KEYPURPLE")))
	{
		self.set (&qfields::ad_part_active, G->VR_HANDGUARD_MAIN_);
		// else if (self.ad_message2 == "KEYWHITE") self.ad_part_active = ad_PARTICLE_STYLE_KEYWHITE;
	}
	else if (QCPP_SEQ(self->ad_message2, QSTR(67542, "KEYWHITE")))
	{
		self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_KEYWHITE);
		// else self.ad_part_active = 0;
	}
	else
	{
		self.set (&qfields::ad_part_active, 0.0f);
		// self.ad_respawn_style = ad_PARTICLE_BURST_WHITE + ad_PARTICLE_BURST_CENTER;
	}
	self.set (&qfields::ad_respawn_style, 576.0f);
	// if (!self.ad_respawn_ofs) self.ad_respawn_ofs = '0 0 20';
	if (qvnot(self->ad_respawn_ofs))
	{
		self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
	}
	// self.ad_message2 = "";
	self.set (&qfields::ad_message2, game::Str (QSTR(53425, "")));
	// ad_key_setup();
	qc::ad_key_setup();
	// };
}

// ad/ad_items.qc:2589
void ad_item_custom_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_custom_touch, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// sprint (other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sprint (other,"\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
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
		game::self ().set (&qfields::touch, G->ad_SUB_Null);
		game::self ().set (&qfields::use, G->ad_SUB_Null);
		// self.think = ad_model_fade;
		game::self ().set (&qfields::think, G->ad_model_fade);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.ltime = self.nextthink;
		game::self ().set (&qfields::ltime, E(G->self)->nextthink);
		// self.wait = self.delay = 0;
		game::self ().set (&qfields::delay, 0.0f);
		game::self ().set (&qfields::wait, 0.0f);
		// };
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
}

// ad/ad_items.qc:2628
void ad_item_custom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_custom, 3);
	const Ent self = game::self ();
	int t0;
	// if (self.mdl == "") self.mdl = ad_MODEL_BROKEN;
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
	}
	// if (self.noise == "") self.noise = ad_AMMO_PICKUP;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_AMMO_PICKUP));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.ad_classtype = ad_CT_CUSTOMITEM;
	self.set (&qfields::ad_classtype, G->ad_CT_CUSTOMITEM);
	// self.ad_classgroup = ad_CG_KEY;
	self.set (&qfields::ad_classgroup, G->VR_GRENSHOT_KNOCK_MIN_);
	// if (self.netname == "") self.netname = "Custom Item";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68153, "Custom Item")));
	}
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_KEY;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->VR_MELEE_TIPJUMP_);
	}
	// if (self.ad_part_active == ad_TRUE) ad_misc_particle_burst_setup();
	if (self->ad_part_active == G->TRUE_)
	{
		qc::ad_misc_particle_burst_setup();
	}
	// self.ad_part_active = 0; // Must clear this afterward
	self.set (&qfields::ad_part_active, 0.0f);
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (self->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 501205, F(OFS_RETURN));
	}
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (self->ad_exactskin > 0.0f)
	{
		self.set (&qfields::skin, self->ad_exactskin);
		// else if (self.ad_randomskin > 1) self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else if (self->ad_randomskin > 1.0f)
	{
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (self->ad_randomskin + -1.0f));
		self.set (&qfields::skin, F(OFS_RETURN));
	}
	// if (self.skin < 0) self.skin = 0; // Double check no negatives
	if (self->skin < 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	// self.ad_touch2 = ad_item_custom_touch;
	self.set (&qfields::ad_touch2, G->ad_item_custom_touch);
	// if (ad_CheckZeroVector(self.pos1)) self.ad_bbmins = ad_VEC_KEYS_MIN;
	t0 = QI(qc::ad_CheckZeroVector(self->pos1) != 0.0f);
	if (t0)
	{
		self.set (&qfields::ad_bbmins, G->VEC_HULL_MIN_);
		// else self.ad_bbmins = self.pos1;
	}
	else
	{
		self.set (&qfields::ad_bbmins, self->pos1);
		// if (ad_CheckZeroVector(self.pos2)) self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	}
	t0 = QI(qc::ad_CheckZeroVector(self->pos2) != 0.0f);
	if (t0)
	{
		self.set (&qfields::ad_bbmaxs, G->VEC_HULL_MAX_);
		// else self.ad_bbmaxs = self.pos2;
	}
	else
	{
		self.set (&qfields::ad_bbmaxs, self->pos2);
		// ad_item_start();
	}
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:2691
float ad_sigil_pickupcondition (int ad_sigilitem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sigil_pickupcondition, 2);
	bool t0;
	// if (ad_query_configflag(ad_sigilitem.ad_customkey)) return ad_TRUE;
	t0 = qc::ad_query_configflag(E(ad_sigilitem)->ad_customkey) != 0.0f;
	if (t0)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_items.qc:2698
void ad_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sigil_touch, 2);
	float t0;
	// if (ad_sigil_pickupcondition(self)) return;
	t0 = qc::ad_sigil_pickupcondition(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_centerprint3( other, "You got ", self.netname, "!");
	qc::ad_centerprint3(G->other.ofs (), QSTR(53995, "You got "), QI(E(G->self)->netname.bits ()), QSTR(55954, "!"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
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
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
}

// ad/ad_items.qc:2730
void ad_item_sigil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_sigil, 2);
	const Ent self = game::self ();
	// if (!self.spawnflags) {
	if (!QI(self->spawnflags))
	{
		// dprint("\b[SIGIL]\b No Rune type selected!?!\n");
		QBUILTIN(qb::dprint, QSTR(68154, "....... No Rune type selected!?!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.spawnflags & ad_SVR_RUNE_KEY1) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune1.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68155, "progs/key_rune1.mdl")));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY1;
		self.set (&qfields::ad_customkey, G->TRUE_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY2) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune2.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68156, "progs/key_rune2.mdl")));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY2;
		self.set (&qfields::ad_customkey, G->VR_ATT_DAGGER_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY3) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune3.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68157, "progs/key_rune3.mdl")));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY3;
		self.set (&qfields::ad_customkey, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.spawnflags & ad_SVR_RUNE_KEY4) {
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.mdl == "") self.mdl = "progs/key_rune4.mdl";
		if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
		{
			self.set (&qfields::mdl, game::Str (QSTR(68158, "progs/key_rune4.mdl")));
		}
		// self.ad_customkey = ad_SVR_RUNE_KEY4;
		self.set (&qfields::ad_customkey, G->FL_CLIENT_);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = "misc/runekey.wav";
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (QSTR(53968, "misc/runekey.wav")));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.ad_touch2 = ad_sigil_touch;
	self.set (&qfields::ad_touch2, G->ad_sigil_touch);
	// self.ad_classtype = ad_CT_RUNEKEY;
	self.set (&qfields::ad_classtype, G->ad_CT_RUNEKEY);
	// self.ad_classgroup = ad_CG_RUNE;
	self.set (&qfields::ad_classgroup, G->ad_CG_RUNE);
	// if (self.netname == "") self.netname = "The Rune";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68159, "The Rune")));
	}
	// self.ad_part_active = ad_PARTICLE_STYLE_SIGIL;
	self.set (&qfields::ad_part_active, G->VR_SA_BEHIND_);
	// self.ad_bbmins = ad_VEC_KEYS_MIN;
	self.set (&qfields::ad_bbmins, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_KEYS_MAX;
	self.set (&qfields::ad_bbmaxs, G->VEC_HULL_MAX_);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_RUNE;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->VR_MELEE_TIPJUMP_);
	}
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_item_coopcheck();
	qc::ad_item_coopcheck();
	// ad_item_start();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:2799
void ad_tomeofpower_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tomeofpower_touch, 3);
	const Ent self = game::self ();
	// sprint (other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(self->netname.bits ()));
	// sprint (other,"\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(self->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_progspawnlist) return;
	if (self->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// };
}

// ad/ad_items.qc:2819
void ad_item_artifact_tomeofpower ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_tomeofpower, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_tome.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68160, "progs/artifact_tome.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = "misc/medkey.wav";
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (QSTR(53967, "misc/medkey.wav")));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.ad_classtype = ad_CT_ARTTOME;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTTOME);
	// self.ad_classgroup = ad_CG_ARTIFACT;
	self.set (&qfields::ad_classgroup, G->VR_BUZZ_FLING_);
	// self.ad_moditems = 0;
	self.set (&qfields::ad_moditems, 0.0f);
	// if (self.netname == "") self.netname = "Tome of Power";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68161, "Tome of Power")));
	}
	// self.ad_touch2 = ad_tomeofpower_touch;
	self.set (&qfields::ad_touch2, G->ad_tomeofpower_touch);
	// self.ad_bbmins = ad_VEC_POWR_MIN;
	self.set (&qfields::ad_bbmins, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_POWR_MAX;
	self.set (&qfields::ad_bbmaxs, G->VEC_HULL_MAX_);
	// self.ad_part_active = ad_PARTICLE_STYLE_TOMEOFP;
	self.set (&qfields::ad_part_active, G->VR_GRENSHOT_KNOCK_MIN_);
	// ad_item_start();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:2847
void ad_artifact_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_touch, 3);
	float t0;
	// if (self.ad_classtype == ad_CT_ARTINVS) {
	if (E(G->self)->ad_classtype == G->ad_CT_ARTINVS)
	{
		// other.ad_invisible_time = 1;
		Ent (G->other).set (&qfields::ad_invisible_time, 1.0f);
		// if (self.cnt < 0) other.ad_invisible_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_invisible_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_invisible_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_invisible_finished, G->time + E(G->self)->cnt);
			// other.ad_invisible_sound = time + 1;
		}
		Ent (G->other).set (&qfields::ad_invisible_sound, G->time + 1.0f);
		// else if (self.ad_classtype == ad_CT_ARTPENT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTPENT)
	{
		// other.ad_invincible_time = 1;
		Ent (G->other).set (&qfields::ad_invincible_time, 1.0f);
		// if (self.cnt < 0) other.ad_invincible_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_invincible_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_invincible_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_invincible_finished, G->time + E(G->self)->cnt);
			// ad_ResetDebuffSystem(other);
		}
		qc::ad_ResetDebuffSystem(G->other.ofs ());
		// else if (self.ad_classtype == ad_CT_ARTSUIT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTSUIT)
	{
		// other.ad_rad_time = 1;
		Ent (G->other).set (&qfields::ad_rad_time, 1.0f);
		// if (self.cnt < 0) other.ad_radsuit_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_radsuit_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_radsuit_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_radsuit_finished, G->time + E(G->self)->cnt);
			// ad_ResetDebuffBurning(other);
		}
		qc::ad_ResetDebuffBurning(G->other.ofs ());
		// ad_ResetDebuffPoisoned(other);
		qc::ad_ResetDebuffPoisoned(G->other.ofs ());
		// else if (self.ad_classtype == ad_CT_ARTQUAD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTQUAD)
	{
		// if (other.ad_moditems & ad_IT_ARTPIERCE) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			return;
		}
		// if (other.ad_moditems & ad_IT_ARTSHARP) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			return;
		}
		// other.super_time = 1;
		Ent (G->other).set (&qfields::super_time, 1.0f);
		// if (self.cnt < 0) other.super_damage_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::super_damage_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.super_damage_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::super_damage_finished, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTSHARP) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTSHARP)
	{
		// if (other.ad_moditems & ad_IT_ARTPIERCE) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			return;
		}
		// if (other.items & ad_IT_QUAD) return;
		if ((float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			return;
		}
		// other.ad_sharpshoot_time = 1;
		Ent (G->other).set (&qfields::ad_sharpshoot_time, 1.0f);
		// if (self.cnt < 0) other.ad_sharpshoot_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_sharpshoot_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_sharpshoot_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_sharpshoot_finished, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTPIERCE) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTPIERCE)
	{
		// if (other.ad_moditems & ad_IT_ARTSHARP) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			return;
		}
		// if (other.items & ad_IT_QUAD) return;
		if ((float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			return;
		}
		// other.ad_nailpiercer_time = 1;
		Ent (G->other).set (&qfields::ad_nailpiercer_time, 1.0f);
		// if (self.cnt < 0) other.ad_nailpiercer_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_nailpiercer_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_nailpiercer_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_nailpiercer_finished, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTAIRTANK) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTAIRTANK)
	{
		// other.ad_airtank_time = 1;
		Ent (G->other).set (&qfields::ad_airtank_time, 1.0f);
		// if (self.cnt < 0) other.ad_airtank_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_airtank_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_airtank_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_airtank_finished, G->time + E(G->self)->cnt);
			// other.ad_airtank_sound = time + 2;
		}
		Ent (G->other).set (&qfields::ad_airtank_sound, G->time + 2.0f);
		// if (self.spawnflags & ad_AIRTANK_SILENT) other.ad_airtank_silent = ad_TRUE;
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			Ent (G->other).set (&qfields::ad_airtank_silent, G->TRUE_);
			// else other.ad_airtank_silent = ad_FALSE;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_airtank_silent, 0.0f);
			// other.ad_airtank_volume = self.volume;
		}
		Ent (G->other).set (&qfields::ad_airtank_volume, E(G->self)->volume);
		// other.ad_airtank_outwater = self.distance;
		Ent (G->other).set (&qfields::ad_airtank_outwater, E(G->self)->distance);
		// ad_ResetDebuffPoisoned(other);
		qc::ad_ResetDebuffPoisoned(G->other.ofs ());
		// else if (self.ad_classtype == ad_CT_ARTLAVASHIELD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTLAVASHIELD)
	{
		// other.ad_lavashield_time = 1;
		Ent (G->other).set (&qfields::ad_lavashield_time, 1.0f);
		// other.ad_lavashield_volume = self.volume;
		Ent (G->other).set (&qfields::ad_lavashield_volume, E(G->self)->volume);
		// if (self.cnt < 0) other.ad_lavashield_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_lavashield_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_lavashield_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_lavashield_finished, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTBLASTBELT) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTBLASTBELT)
	{
		// other.ad_blastbelt_time = 1;
		Ent (G->other).set (&qfields::ad_blastbelt_time, 1.0f);
		// other.ad_blastbelt_volume = self.volume;
		Ent (G->other).set (&qfields::ad_blastbelt_volume, E(G->self)->volume);
		// if (self.cnt < 0) other.ad_blastbelt_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_blastbelt_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_blastbelt_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_blastbelt_finished, G->time + E(G->self)->cnt);
			// else if (self.ad_classtype == ad_CT_ARTJUMPBOOTS) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ARTJUMPBOOTS)
	{
		// other.ad_jumpboots_time = 1;
		Ent (G->other).set (&qfields::ad_jumpboots_time, 1.0f);
		// if (self.cnt < 0) other.ad_jumpboots_finished = ad_POWERUP_VANIA;
		if (E(G->self)->cnt < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_jumpboots_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// else other.ad_jumpboots_finished = time + self.cnt;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_jumpboots_finished, G->time + E(G->self)->cnt);
			// other.ad_jumpboots_airlvl = 0;
		}
		Ent (G->other).set (&qfields::ad_jumpboots_airlvl, 0.0f);
		// if (self.count < 0) other.ad_jumpboots_airmax = -1;
		if (E(G->self)->count < 0.0f)
		{
			Ent (G->other).set (&qfields::ad_jumpboots_airmax, -1.0f);
			// else if (self.count > 0) other.ad_jumpboots_airmax = self.count;
		}
		else if (E(G->self)->count > 0.0f)
		{
			Ent (G->other).set (&qfields::ad_jumpboots_airmax, E(G->self)->count);
			// else other.ad_jumpboots_airmax = other.ad_jumpboots_airmax + 1;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_jumpboots_airmax, E(G->other)->ad_jumpboots_airmax + 1.0f);
			// if (other.ad_jumpboots_airmax > ad_ART_JUMPBOOTS_AIRMAX)
		}
		if (E(G->other)->ad_jumpboots_airmax > G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// other.ad_jumpboots_airmax = ad_ART_JUMPBOOTS_AIRMAX;
			Ent (G->other).set (&qfields::ad_jumpboots_airmax, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// if (self.height > 0) other.ad_jumpboots_height = self.height;
		if (E(G->self)->height > 0.0f)
		{
			Ent (G->other).set (&qfields::ad_jumpboots_height, E(G->self)->height);
			// else other.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_jumpboots_height, G->ad_ART_JUMPHEIGHT);
			// if (self.distance > 0) other.ad_jumpboots_forward = self.distance;
		}
		if (E(G->self)->distance > 0.0f)
		{
			Ent (G->other).set (&qfields::ad_jumpboots_forward, E(G->self)->distance);
			// else other.ad_jumpboots_forward = 0;
		}
		else
		{
			Ent (G->other).set (&qfields::ad_jumpboots_forward, 0.0f);
			// else return;
		}
	}
	else
	{
		return;
		// sprint (other, "You got the ");
	}
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sprint (other,"\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// other.items = other.items | VR_AD_ArtifactItems(self);
	t0 = E(G->other)->items;
	t0 = (float)((int)t0 | (int)qc::VR_AD_ArtifactItems(G->self.ofs ()));
	Ent (G->other).set (&qfields::items, t0);
	// other.ad_moditems = other.ad_moditems | self.ad_moditems;
	t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
	Ent (G->other).set (&qfields::ad_moditems, t0);
	// ad_activator = other;
	G->ad_activator = G->other;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// ad_artifact_touchrandomizer();
	qc::ad_artifact_touchrandomizer();
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// ad_item_finished();
	qc::ad_item_finished();
	// ad_check_item_respawn();
	qc::ad_check_item_respawn();
	// };
}

// ad/ad_items.qc:2999
void ad_artifact_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_setup, 11);
	const Ent self = game::self ();
	int t0, t1;
	// self.ad_touch2 = ad_artifact_touch;
	self.set (&qfields::ad_touch2, G->ad_artifact_touch);
	// self.ad_classgroup = ad_CG_ARTIFACT;
	self.set (&qfields::ad_classgroup, G->VR_BUZZ_FLING_);
	// self.ad_bbmins = ad_VEC_POWR_MIN;
	self.set (&qfields::ad_bbmins, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_POWR_MAX;
	self.set (&qfields::ad_bbmaxs, G->VEC_HULL_MAX_);
	// if (self.cnt < 0) self.cnt = ad_POWERUP_VANIA;
	if (self->cnt < 0.0f)
	{
		self.set (&qfields::cnt, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// else if (self.cnt == 0) self.cnt = ad_POWERUP_TIMER;
	}
	else if (self->cnt == 0.0f)
	{
		self.set (&qfields::cnt, G->IID_LAVA_NAILGUN_);
	}
	// if (self.ad_exactskin < 1) self.ad_exactskin = 0;
	if (self->ad_exactskin < 1.0f)
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	t1 = QCPP_ADDRESS(G->self, fld::skin, 501796);
	QCPP_STOREP(t1, QI(self->ad_exactskin));
	// if (self.ad_respawn_time == 0) {
	if (self->ad_respawn_time == 0.0f)
	{
		// if (self.ad_classtype == ad_CT_ARTPENT || self.ad_classtype == ad_CT_ARTINVS)
		t0 = QI(self->ad_classtype == G->ad_CT_ARTPENT);
		if (!t0)
		{
			t1 = QI(self->ad_classtype == G->ad_CT_ARTINVS);
		}
		if (QF(t0) || QF(t1))
		{
			// self.ad_respawn_time = ad_RESPAWN_ARTIFACT2;
			self.set (&qfields::ad_respawn_time, G->VR_GRENSHOT_KNOCK_MIN_);
			// else self.ad_respawn_time = ad_RESPAWN_ARTIFACT1;
		}
		else
		{
			self.set (&qfields::ad_respawn_time, G->VR_MELEE_TIPJUMP_);
			// ad_item_start ();
		}
	}
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:3050
void ad_item_artifact_envirosuit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_envirosuit, 1);
	// if (ad_artifact_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_artifact_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_envsuit.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(68162, "progs/artifact_envsuit.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTSUIT1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_ARTSUIT1));
	}
	// self.noise2 = ad_SOUND_EMPTY;  // not used (activation sound)
	game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTSUIT2));
	game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSUIT2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSUIT2);
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
	// if (self.netname == "") self.netname = "Environment Suit";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		game::self ().set (&qfields::netname, game::Str (QSTR(68163, "Environment Suit")));
	}
	// self.items = ad_IT_SUIT;
	game::self ().set (&qfields::items, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTSUIT;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_ARTSUIT);
	// self.ad_part_active = ad_PARTICLE_STYLE_SUIT;
	game::self ().set (&qfields::ad_part_active, G->MAX_CHARMER_DISTANCE_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_GREEN + ad_PARTICLE_BURST_CENTER;
	game::self ().set (&qfields::ad_respawn_style, 514.0f);
	// self.ad_respawn_ofs = '0 0 28';
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 28.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3098
void ad_item_artifact_invisibility ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_invisibility, 1);
	// if (ad_artifact_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_artifact_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_invis.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(68165, "progs/artifact_invis.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTINV1;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_ARTINV1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTINV2));
	game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTINV2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTINV2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTINV3));
	game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTINV3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTINV3);
	// if (self.netname == "") self.netname = "Ring of Shadows";
	if (QCPP_SEQ(E(G->self)->netname, QSTR(53425, "")))
	{
		game::self ().set (&qfields::netname, game::Str (QSTR(54014, "Ring of Shadows")));
	}
	// self.items = ad_IT_INVISIBILITY;
	game::self ().set (&qfields::items, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTINVS;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_ARTINVS);
	// self.ad_part_active = ad_PARTICLE_STYLE_SRING;
	game::self ().set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_SRING);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	game::self ().set (&qfields::ad_respawn_style, 513.0f);
	// self.ad_respawn_ofs = '0 0 6';
	game::self ().set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 6.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3146
void ad_item_artifact_invulnerability ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_invulnerability, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_pent.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68166, "progs/artifact_pent.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTPENT1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTPENT1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTPENT2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTPENT2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTPENT3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTPENT3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTPENT3);
	// if (self.netname == "") self.netname = "Pentagram of Protection";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54005, "Pentagram of Protection")));
	}
	// self.items = ad_IT_INVULNERABILITY;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTPENT;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTPENT);
	// self.ad_part_active = ad_PARTICLE_STYLE_PENT;
	self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_PENT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 516.0f);
	// self.ad_respawn_ofs = '0 0 16';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3190
void ad_item_artifact_super_damage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_super_damage, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_quad.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68167, "progs/artifact_quad.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTQUAD1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTQUAD1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTQUAD2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTQUAD2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTQUAD3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTQUAD3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTQUAD3);
	// if (self.netname == "") self.netname = "Quad Damage";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(54018, "Quad Damage")));
	}
	// self.items = ad_IT_QUAD;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTQUAD;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTQUAD);
	// self.ad_part_active = ad_PARTICLE_STYLE_QUAD;
	self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_QUAD);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	// self.ad_respawn_ofs = '0 0 16';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3234
void ad_item_artifact_sharp_shooter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_sharp_shooter, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_sharp.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68168, "progs/artifact_sharp.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTSHARP1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTSHARP1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTSHARP2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSHARP2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTSHARP3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTSHARP3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSHARP3);
	// if (self.netname == "") self.netname = "Sharp Shooter";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68169, "Sharp Shooter")));
	}
	// self.items = ad_IT_QUAD;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_moditems = ad_IT_ARTSHARP;
	self.set (&qfields::ad_moditems, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTSHARP;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTSHARP);
	// self.ad_part_active = ad_PARTICLE_STYLE_SHARP;
	self.set (&qfields::ad_part_active, G->QVR_CFX_INTO_GUN_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3277
void ad_item_artifact_nail_piercer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_nail_piercer, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_piercer.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68170, "progs/artifact_piercer.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTNAILP1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTNAILP1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTNAILP2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTNAILP2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTNAILP3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTNAILP3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTNAILP3);
	// if (self.netname == "") self.netname = "Nail Piercer";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68171, "Nail Piercer")));
	}
	// self.items = ad_IT_QUAD;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_moditems = ad_IT_ARTPIERCE;
	self.set (&qfields::ad_moditems, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	// self.ad_classtype = ad_CT_ARTPIERCE;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTPIERCE);
	// self.ad_part_active = ad_PARTICLE_STYLE_PIERCE;
	self.set (&qfields::ad_part_active, G->VR_THROW_MISSILE_SPEED_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_PURPLE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 528.0f);
	// self.ad_respawn_ofs = '0 0 16';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3325
void ad_item_artifact_airtank ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_airtank, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_airtank.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68172, "progs/artifact_airtank.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTAIRTANK1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTAIRTANK1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTAIRTANK2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTAIRTANK2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTAIRTANK3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTAIRTANK3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK3);
	// precache_sound ((self.noise3 = ad_SOUND_ARTAIRTANK3B));
	self.set (&qfields::noise3, game::Str (G->ad_SOUND_ARTAIRTANK3B));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTAIRTANK3B);
	// if (self.netname == "") self.netname = "Air Tank";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68173, "Air Tank")));
	}
	// self.items = 0;
	self.set (&qfields::items, 0.0f);
	// self.ad_moditems = ad_IT_ARTAIRTANK;
	self.set (&qfields::ad_moditems, G->QVR_VRBITS0_MAINHAND_BUSY_);
	// self.ad_classtype = ad_CT_ARTAIRTANK;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTAIRTANK);
	// self.ad_part_active = ad_PARTICLE_STYLE_AIRTANK;
	self.set (&qfields::ad_part_active, G->ad_DEF_JUMPHEIGHT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	// self.ad_respawn_ofs = '0 0 20';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
	// if (self.distance < 0) self.distance = 0;
	if (self->distance < 0.0f)
	{
		self.set (&qfields::distance, 0.0f);
		// else self.distance = 1;
	}
	else
	{
		self.set (&qfields::distance, 1.0f);
		// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	}
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3358
void ad_item_artifact_wetsuit ()
{
	const FnFrame frame (fnum::ad_item_artifact_wetsuit, 5);
	const Ent self = game::self ();
	// self.ad_exactskin = self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	self.set (&qfields::ad_exactskin, 0.0f);
	// ad_item_artifact_airtank();
	qc::ad_item_artifact_airtank();
	// };
}

// ad/ad_items.qc:3390
void ad_item_artifact_lavashield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_lavashield, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_lavashield.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68174, "progs/artifact_lavashield.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTLSHIELD1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTLSHIELD1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTLSHIELD2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTLSHIELD2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTLSHIELD3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTLSHIELD3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD3);
	// if (self.netname == "") self.netname = "Aegis of Chthon";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68175, "Aegis of Chthon")));
	}
	// self.items = 0;
	self.set (&qfields::items, 0.0f);
	// self.ad_moditems = ad_IT_ARTLAVASHIELD;
	self.set (&qfields::ad_moditems, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// self.ad_classtype = ad_CT_ARTLAVASHIELD;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTLAVASHIELD);
	// self.ad_part_active = ad_PARTICLE_STYLE_LAVASHIELD;
	self.set (&qfields::ad_part_active, G->VR_WALLTORCH_KNOCK_SPEED_);
	// self.ad_respawn_style = ad_PARTICLE_BURST_RED + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 516.0f);
	// self.ad_respawn_ofs = '0 0 16';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
	// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3442
void ad_item_artifact_blastbelt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_blastbelt, 1);
	const Ent self = game::self ();
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_blastbelt.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68176, "progs/artifact_blastbelt.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = ad_SOUND_ARTBLASTBELT1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTBLASTBELT1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTBLASTBELT2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTBLASTBELT2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTBLASTBELT3));
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTBLASTBELT3));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT3);
	// if (self.netname == "") self.netname = "Blast Belt";
	if (QCPP_SEQ(self->netname, QSTR(53425, "")))
	{
		self.set (&qfields::netname, game::Str (QSTR(68177, "Blast Belt")));
	}
	// self.items = 0;
	self.set (&qfields::items, 0.0f);
	// self.ad_moditems = ad_IT_ARTBLASTBELT;
	self.set (&qfields::ad_moditems, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTBLASTBELT;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTBLASTBELT);
	// self.ad_respawn_ofs = '0 0 8';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 8.0f));
	// self.ad_part_active = ad_PARTICLE_STYLE_BLASTBELT;
	self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_BLASTBELT);
	// self.ad_respawn_style = ad_PARTICLE_BURST_BLUE + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 520.0f);
	// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3498
void ad_item_artifact_jumpboots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_jumpboots, 1);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// ad_item_debugcustomdl();
	qc::ad_item_debugcustomdl();
	// if (self.mdl == "") self.mdl = "progs/artifact_jumpboots.mdl";
	if (QCPP_SEQ(self->mdl, QSTR(53425, "")))
	{
		self.set (&qfields::mdl, game::Str (QSTR(68178, "progs/artifact_jumpboots.mdl")));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise  = ad_SOUND_ARTJUMPBOOTS1;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_ARTJUMPBOOTS1));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// precache_sound ((self.noise1 = ad_SOUND_ARTJUMPBOOTS2));
	self.set (&qfields::noise1, game::Str (G->ad_SOUND_ARTJUMPBOOTS2));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS2);
	// precache_sound ((self.noise2 = ad_SOUND_ARTJUMPBOOTS3A)); // First jump
	self.set (&qfields::noise2, game::Str (G->ad_SOUND_ARTJUMPBOOTS3A));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3A);
	// precache_sound ((self.noise3 = ad_SOUND_ARTJUMPBOOTS3B)); // Second
	self.set (&qfields::noise3, game::Str (G->ad_SOUND_ARTJUMPBOOTS3B));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3B);
	// precache_sound ((self.noise4 = ad_SOUND_ARTJUMPBOOTS3C)); // No more
	self.set (&qfields::noise4, game::Str (G->ad_SOUND_ARTJUMPBOOTS3C));
	QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3C);
	// self.items = 0;
	self.set (&qfields::items, 0.0f);
	// self.ad_moditems = ad_IT_ARTJUMPBOOTS;
	self.set (&qfields::ad_moditems, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	// self.ad_classtype = ad_CT_ARTJUMPBOOTS;
	self.set (&qfields::ad_classtype, G->ad_CT_ARTJUMPBOOTS);
	// self.ad_part_active = ad_PARTICLE_STYLE_JUMPBOOTS;
	self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_JUMPBOOTS);
	// self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW + ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_respawn_style, 513.0f);
	// self.ad_respawn_ofs = '0 0 10';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 10.0f));
	// if (self.count < -1 || self.count > ad_ART_JUMPBOOTS_AIRMAX) self.count = 1;
	t0 = QI(self->count < -1.0f);
	if (!t0)
	{
		t1 = self->count > G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::count, 1.0f);
	}
	// if (self.count == 2) self.netname = "Jump Boots +2";
	switch (qcpp_case(self->count))
	{
	case 2:
		self.set (&qfields::netname, game::Str (QSTR(68179, "Jump Boots +2")));
		// else if (self.count == 3) self.netname = "Jump Boots +3";
		break;
	case 3:
		self.set (&qfields::netname, game::Str (QSTR(68180, "Jump Boots +3")));
		// else if (self.count == 4) self.netname = "Jump Boots +4";
		break;
	case 4:
		self.set (&qfields::netname, game::Str (QSTR(68181, "Jump Boots +4")));
		// else self.netname = "Jump Boots";
		break;
	default:
		self.set (&qfields::netname, game::Str (QSTR(68182, "Jump Boots")));
		// if (self.cnt <= 0) self.cnt = ad_POWERUP_VANIA;
		break;
	}
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.volume < 0) self.volume = 0;
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		// else if (self.volume < 0.1) self.volume = 1;
	}
	else if (self->volume < 0.100000001f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// ad_artifact_setup();
	qc::ad_artifact_setup();
	// };
}

// ad/ad_items.qc:3544
float ad_BackpackText (int ad_backent, int ad_backtext1, int ad_backtext2, float ad_backcomma)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BackpackText, 2);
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
	return 1.0f;
}

// ad/ad_items.qc:3553
void ad_BackpackTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BackpackTouch, 2);
	float ad_pickupweapon, ad_acount, t0, t1;
	int ad_s;
	// if (VR_Run_RefusesEnt(self)) return; // QVR: Melee Only, its rounds left in it (vr_run_meleeonly.qc)
	t0 = qc::VR_Run_RefusesEnt(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_acount = 0;
	ad_acount = 0.0f;
	// sprint (other, "You get ");
	qc::sprint(G->other.ofs (), QSTR(54020, "You get "));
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "ShadowAxe", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68183, "ShadowAxe"), QSTR(53425, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "SG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68184, "SG"), QSTR(53425, ""), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "WidowMaker", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68185, "WidowMaker"), QSTR(53425, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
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
				Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
				// ad_acount = ad_BackpackText(other, "SSG", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68186, "SSG"), QSTR(53425, ""), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "NG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68187, "NG"), QSTR(53425, ""), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "SNG", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68188, "SNG"), QSTR(53425, ""), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "GL", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68189, "GL"), QSTR(53425, ""), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "RL", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68190, "RL"), QSTR(53425, ""), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
			// ad_acount = ad_BackpackText(other, "PlasmaGun", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68191, "PlasmaGun"), QSTR(53425, ""), ad_acount);
			// other.ad_moditems = other.ad_moditems | ad_pickupweapon;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)ad_pickupweapon));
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
				Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)ad_pickupweapon));
				// ad_acount = ad_BackpackText(other, "LG", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68192, "LG"), QSTR(53425, ""), ad_acount);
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
			game::self ().set (&qfields::netname, game::Str (QSTR(68118, "Plasma Gun")));
			// else if (self.items & ad_IT_LIGHTNING) self.netname = "Thunderbolt";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(54121, "Thunderbolt")));
			// else if (self.items & ad_IT_ROCKET_LAUNCHER) self.netname = "Rocket Launcher";
		}
		else if ((float)((int)E(G->self)->items & (int)G->FL_MONSTER_) != 0.0f)
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(54116, "Rocket Launcher")));
			// else if (self.items & ad_IT_GRENADE_LAUNCHER) self.netname = "Grenade Launcher";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(54110, "Grenade Launcher")));
			// else if (self.items & ad_IT_SUPER_NAILGUN) self.netname = "Super Nailgun";
		}
		else if ((float)((int)E(G->self)->items & (int)G->FL_CLIENT_) != 0.0f)
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(54106, "Super Nailgun")));
			// else if (self.items & ad_IT_NAILGUN) self.netname = "Nailgun";
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			game::self ().set (&qfields::netname, game::Str (QSTR(54102, "Nailgun")));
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
				game::self ().set (&qfields::netname, game::Str (QSTR(68193, "Widow Maker Shotgun")));
				// else if (self.items & ad_IT_SUPER_SHOTGUN) self.netname = "Double-barrelled Shotgun";
			}
			else if ((float)((int)E(G->self)->items & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				game::self ().set (&qfields::netname, game::Str (QSTR(54098, "Double-barrelled Shotgun")));
				// else if (self.items & ad_IT_SHOTGUN) self.netname = "Shotgun";
			}
			else if ((float)((int)E(G->self)->items & (int)G->TRUE_) != 0.0f)
			{
				game::self ().set (&qfields::netname, game::Str (QSTR(54095, "Shotgun")));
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
					game::self ().set (&qfields::netname, game::Str (QSTR(68115, "Shadow Axe")));
					// else if (self.items & ad_IT_AXE) self.netname = "Axe";
				}
				else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
				{
					game::self ().set (&qfields::netname, game::Str (QSTR(54088, "Axe")));
					// else self.netname = "";
				}
				else
				{
					game::self ().set (&qfields::netname, game::Str (QSTR(53425, "")));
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
			Ent (G->other).set (&qfields::items, t0);
			// other.ad_moditems = other.ad_moditems | self.ad_moditems;
			t0 = (float)((int)E(G->other)->ad_moditems | (int)E(G->self)->ad_moditems);
			Ent (G->other).set (&qfields::ad_moditems, t0);
			// ad_acount = ad_BackpackText(other, "the", self.netname, ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68194, "the"), QI(E(G->self)->netname.bits ()), ad_acount);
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
			game::self ().set (&qfields::ammo_shells, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_NAILS) self.ammo_nails = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			game::self ().set (&qfields::ammo_nails, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.ammo_rockets = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			game::self ().set (&qfields::ammo_rockets, F(OFS_RETURN));
		}
		// if (self.spawnflags & ad_BACKPACK_CELLS) self.ammo_cells = rint(1 + random()*self.count);
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			game::self ().set (&qfields::ammo_cells, F(OFS_RETURN));
		}
		// if (self.armortype == 1) self.armorvalue = rint(1 + random()*self.count);
		if (E(G->self)->armortype == 1.0f)
		{
			F(OFS_RETURN) = qbi::random();
			F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * E(G->self)->count));
			game::self ().set (&qfields::armorvalue, F(OFS_RETURN));
		}
		// if (self.ammo_shells > 0) {
	}
	if (E(G->self)->ammo_shells > 0.0f)
	{
		// other.ammo_shells = other.ammo_shells + self.ammo_shells;
		t0 = E(G->other)->ammo_shells + E(G->self)->ammo_shells;
		Ent (G->other).set (&qfields::ammo_shells, t0);
		// other.items = other.items | ad_IT_SHELLS;
		Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// ad_s = ftos(self.ammo_shells);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_shells);
		// ad_acount = ad_BackpackText(other, ad_s, " shells", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other.ofs (), ad_s, QSTR(54022, " shells"), ad_acount);
	}
	// if (self.ammo_nails > 0) {
	if (E(G->self)->ammo_nails > 0.0f)
	{
		// other.ammo_nails = other.ammo_nails + self.ammo_nails;
		t0 = E(G->other)->ammo_nails + E(G->self)->ammo_nails;
		Ent (G->other).set (&qfields::ammo_nails, t0);
		// other.items = other.items | ad_IT_NAILS;
		Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->FL_ONGROUND_));
		// ad_s = ftos(self.ammo_nails);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_nails);
		// ad_acount = ad_BackpackText(other, ad_s, " nails", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other.ofs (), ad_s, QSTR(54023, " nails"), ad_acount);
	}
	// if (self.ammo_rockets > 0) {
	if (E(G->self)->ammo_rockets > 0.0f)
	{
		// other.ammo_rockets = other.ammo_rockets + self.ammo_rockets;
		t0 = E(G->other)->ammo_rockets + E(G->self)->ammo_rockets;
		Ent (G->other).set (&qfields::ammo_rockets, t0);
		// other.items = other.items | ad_IT_ROCKETS;
		Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// ad_s = ftos(self.ammo_rockets);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_rockets);
		// ad_acount = ad_BackpackText(other, ad_s, " rockets", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other.ofs (), ad_s, QSTR(54024, " rockets"), ad_acount);
	}
	// if (self.ammo_cells > 0) {
	if (E(G->self)->ammo_cells > 0.0f)
	{
		// other.ammo_cells = other.ammo_cells + self.ammo_cells;
		t0 = E(G->other)->ammo_cells + E(G->self)->ammo_cells;
		Ent (G->other).set (&qfields::ammo_cells, t0);
		// other.items = other.items | ad_IT_CELLS;
		Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		// ad_s = ftos(self.ammo_cells);
		ad_s = QBUILTINI(qb::ftos, E(G->self)->ammo_cells);
		// ad_acount = ad_BackpackText(other, ad_s, " cells", ad_acount);
		ad_acount = qc::ad_BackpackText(G->other.ofs (), ad_s, QSTR(54025, " cells"), ad_acount);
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
				Ent (G->other).set (&qfields::armortype, E(G->self)->armortype);
				// other.armorvalue = self.armorvalue;
				Ent (G->other).set (&qfields::armorvalue, E(G->self)->armorvalue);
				// other.items = other.items - (other.items & ad_IT_ALLARMOR);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->ad_IT_ALLARMOR);
				Ent (G->other).set (&qfields::items, t0);
				// other.items = other.items + (self.items & ad_IT_ALLARMOR);
				t0 = E(G->other)->items + (float)((int)E(G->self)->items & (int)G->ad_IT_ALLARMOR);
				Ent (G->other).set (&qfields::items, t0);
				// ad_acount = ad_BackpackText(other, "armor upgraded", "", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68195, "armor upgraded"), QSTR(53425, ""), ad_acount);
			}
			// else {
			// other.armorvalue = other.armorvalue + self.armorvalue;
		}
		else
		{
			t0 = E(G->other)->armorvalue + E(G->self)->armorvalue;
			Ent (G->other).set (&qfields::armorvalue, t0);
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
					Ent (G->other).set (&qfields::items, t0);
					// other.items = other.items | ad_IT_ARMOR2;
					Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_HANDSTRACKED_));
					// other.armortype = ad_ARMOR_YEL_TYPE;
					Ent (G->other).set (&qfields::armortype, G->VR_MELEE_POMMEL_SWORD_);
				}
				// else if (self.armortype == ad_ARMOR_RED_TYPE) {
			}
			else if (E(G->self)->armortype == G->VR_MELEE_RELOAD_DOWN_)
			{
				// other.items = other.items - (other.items & ad_IT_ARMOR1);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
				Ent (G->other).set (&qfields::items, t0);
				// other.items = other.items - (other.items & ad_IT_ARMOR2);
				t0 = E(G->other)->items - (float)((int)E(G->other)->items & (int)G->QVR_VRBITS0_HANDSTRACKED_);
				Ent (G->other).set (&qfields::items, t0);
				// other.items = other.items | ad_IT_ARMOR3;
				Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->FL_FORCEGRABBABLE_));
				// other.armortype = ad_ARMOR_RED_TYPE;
				Ent (G->other).set (&qfields::armortype, G->VR_MELEE_RELOAD_DOWN_);
				// else if (other.armortype == 0 ) {
			}
			else if (E(G->other)->armortype == 0.0f)
			{
				// other.items = other.items | ad_IT_ARMOR1;
				Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
				// other.armortype = ad_ARMOR_GRN_TYPE;
				Ent (G->other).set (&qfields::armortype, G->VR_BLADE_FROM_CLUB_);
			}
			// if (self.armorvalue > 0) {
			if (E(G->self)->armorvalue > 0.0f)
			{
				// ad_s = ftos(self.armorvalue);
				ad_s = QBUILTINI(qb::ftos, E(G->self)->armorvalue);
				// ad_acount = ad_BackpackText(other, ad_s, " armor shards", ad_acount);
				ad_acount = qc::ad_BackpackText(G->other.ofs (), ad_s, QSTR(68196, " armor shards"), ad_acount);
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
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
			// ad_acount = ad_BackpackText(other, "Silver Key", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68197, "Silver Key"), QSTR(53425, ""), ad_acount);
		}
		// if (self.items & ad_IT_KEY2) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_KEY2;
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
			// ad_acount = ad_BackpackText(other, "Gold Key", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68198, "Gold Key"), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY1;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
			// other.ad_ckeyname1 = self.ad_ckeyname1;
			Ent (G->other).set (&qfields::ad_ckeyname1, E(G->self)->ad_ckeyname1);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname1, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QI(E(G->self)->ad_ckeyname1.bits ()), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY2) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY2;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_HANDSTRACKED_));
			// other.ad_ckeyname2 = self.ad_ckeyname2;
			Ent (G->other).set (&qfields::ad_ckeyname2, E(G->self)->ad_ckeyname2);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname2, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QI(E(G->self)->ad_ckeyname2.bits ()), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY3) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY3;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->FL_FORCEGRABBABLE_));
			// other.ad_ckeyname3 = self.ad_ckeyname3;
			Ent (G->other).set (&qfields::ad_ckeyname3, E(G->self)->ad_ckeyname3);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname3, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QI(E(G->self)->ad_ckeyname3.bits ()), QSTR(53425, ""), ad_acount);
		}
		// if (self.ad_moditems & ad_IT_CKEY4) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_CKEY4;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
			// other.ad_ckeyname4 = self.ad_ckeyname4;
			Ent (G->other).set (&qfields::ad_ckeyname4, E(G->self)->ad_ckeyname4);
			// ad_acount = ad_BackpackText(other, self.ad_ckeyname4, "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QI(E(G->self)->ad_ckeyname4.bits ()), QSTR(53425, ""), ad_acount);
		}
		// if (coop > 0) {
	}
	if (G->coop > 0.0f)
	{
		// if (self.items & ad_IT_INVISIBILITY) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_INVISIBILITY;
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			// ad_acount = ad_BackpackText(other, "InvRing", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68199, "InvRing"), QSTR(53425, ""), ad_acount);
			// other.ad_invisible_finished = self.ad_invisible_finished;
			Ent (G->other).set (&qfields::ad_invisible_finished, E(G->self)->ad_invisible_finished);
			// other.ad_invisible_time = self.ad_invisible_time;
			Ent (G->other).set (&qfields::ad_invisible_time, E(G->self)->ad_invisible_time);
			// other.ad_invisible_sound = self.ad_invisible_sound;
			Ent (G->other).set (&qfields::ad_invisible_sound, E(G->self)->ad_invisible_sound);
		}
		// if (self.items & ad_IT_SUIT) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_SUIT;
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "EnvSuit", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68200, "EnvSuit"), QSTR(53425, ""), ad_acount);
			// other.ad_radsuit_finished = self.ad_radsuit_finished;
			Ent (G->other).set (&qfields::ad_radsuit_finished, E(G->self)->ad_radsuit_finished);
			// other.ad_rad_time = self.ad_rad_time;
			Ent (G->other).set (&qfields::ad_rad_time, E(G->self)->ad_rad_time);
		}
		// if (self.items & ad_IT_QUAD) {
		if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// other.items = other.items | ad_IT_QUAD;
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "QuadDam", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68201, "QuadDam"), QSTR(53425, ""), ad_acount);
			// other.super_damage_finished = self.super_damage_finished;
			Ent (G->other).set (&qfields::super_damage_finished, E(G->self)->super_damage_finished);
			// other.super_time = self.super_time;
			Ent (G->other).set (&qfields::super_time, E(G->self)->super_time);
			// other.ad_super_sound = self.ad_super_sound;
			Ent (G->other).set (&qfields::ad_super_sound, E(G->self)->ad_super_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTSHARP) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTSHARP;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "ShpShoot", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68202, "ShpShoot"), QSTR(53425, ""), ad_acount);
			// other.ad_sharpshoot_finished = self.ad_sharpshoot_finished;
			Ent (G->other).set (&qfields::ad_sharpshoot_finished, E(G->self)->ad_sharpshoot_finished);
			// other.ad_sharpshoot_time = self.ad_sharpshoot_time;
			Ent (G->other).set (&qfields::ad_sharpshoot_time, E(G->self)->ad_sharpshoot_time);
			// other.ad_sharpshooter_sound = self.ad_sharpshooter_sound;
			Ent (G->other).set (&qfields::ad_sharpshooter_sound, E(G->self)->ad_sharpshooter_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTPIERCE) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTPIERCE;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			// ad_acount = ad_BackpackText(other, "Piercer", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68203, "Piercer"), QSTR(53425, ""), ad_acount);
			// other.ad_nailpiercer_finished = self.ad_nailpiercer_finished;
			Ent (G->other).set (&qfields::ad_nailpiercer_finished, E(G->self)->ad_nailpiercer_finished);
			// other.ad_nailpiercer_time = self.ad_nailpiercer_time;
			Ent (G->other).set (&qfields::ad_nailpiercer_time, E(G->self)->ad_nailpiercer_time);
			// other.ad_nailpiercer_sound = self.ad_nailpiercer_sound;
			Ent (G->other).set (&qfields::ad_nailpiercer_sound, E(G->self)->ad_nailpiercer_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTAIRTANK;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
			// ad_acount = ad_BackpackText(other, "AirTank", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68204, "AirTank"), QSTR(53425, ""), ad_acount);
			// other.ad_airtank_finished = self.ad_airtank_finished;
			Ent (G->other).set (&qfields::ad_airtank_finished, E(G->self)->ad_airtank_finished);
			// other.ad_airtank_time = self.ad_airtank_time;
			Ent (G->other).set (&qfields::ad_airtank_time, E(G->self)->ad_airtank_time);
			// other.ad_airtank_sound = self.ad_airtank_sound;
			Ent (G->other).set (&qfields::ad_airtank_sound, E(G->self)->ad_airtank_sound);
		}
		// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTJUMPBOOTS;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
			// ad_acount = ad_BackpackText(other, "JumpBoots", "", ad_acount);
			ad_acount = qc::ad_BackpackText(G->other.ofs (), QSTR(68205, "JumpBoots"), QSTR(53425, ""), ad_acount);
			// other.ad_jumpboots_finished = self.ad_jumpboots_finished;
			Ent (G->other).set (&qfields::ad_jumpboots_finished, E(G->self)->ad_jumpboots_finished);
			// other.ad_jumpboots_time = self.ad_jumpboots_time;
			Ent (G->other).set (&qfields::ad_jumpboots_time, E(G->self)->ad_jumpboots_time);
			// other.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl;
			Ent (G->other).set (&qfields::ad_jumpboots_airlvl, E(G->self)->ad_jumpboots_airlvl);
			// other.ad_jumpboots_airmax = self.ad_jumpboots_airmax;
			Ent (G->other).set (&qfields::ad_jumpboots_airmax, E(G->self)->ad_jumpboots_airmax);
		}
		// sprint (other, " from a backpack\n");
	}
	qc::sprint(G->other.ofs (), QSTR(68206, " from a backpack\n"));
	// if (self.noise != ad_SOUND_EMPTY)
	if (QI(QCPP_SNE(E(G->self)->noise, G->ad_SOUND_EMPTY)))
	{
		// sound (other, ad_CHAN_ITEM, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	}
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// ad_bound_other_ammo (other);
	qc::ad_bound_other_ammo(G->other.ofs ());
	// if (deathmatch) other.weapon = ad_W_BestWeapon(other);
	if (G->deathmatch != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->other.ofs ());
		Ent (G->other).set (&qfields::weapon, F(OFS_RETURN));
	}
	// ad_W_SetCurrentAmmo (other);
	qc::ad_W_SetCurrentAmmo(G->other.ofs ());
	// if (self.ad_progspawnlist) return;
	if (E(G->self)->ad_progspawnlist != 0.0f)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_AMMOITEMPACK) {
	if (E(G->self)->ad_classtype == G->ad_CT_AMMOITEMPACK)
	{
		// ad_item_finished();
		qc::ad_item_finished();
		// ad_check_item_respawn();
		qc::ad_check_item_respawn();
		// };
		return;
	}
	// else remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// ad/ad_items.qc:3860
void ad_DropBackpack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DropBackpack, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_item;
	// if (self.ad_classtype != ad_CT_PLAYER) {
	if (self->ad_classtype != G->AID_PLASMA_)
	{
		// if (!(self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells))
		t0 = self->ammo_shells + self->ammo_nails;
		t0 = t0 + self->ammo_rockets;
		t1 = self->ammo_cells;
		if (!QI(t0 + t1))
		{
			// return; // nothing in it
			return;
		}
		// ad_item = spawn();
	}
	ad_item = QBUILTINI(qb::spawn);
	// ad_item.ad_classtype = ad_CT_AMMODROPPACK;
	Ent (ad_item).set (&qfields::ad_classtype, G->ad_CT_AMMODROPPACK);
	// ad_item.ad_classgroup = ad_CG_AMMOITEM;
	Ent (ad_item).set (&qfields::ad_classgroup, G->MAX_CHARMER_DISTANCE_);
	// ad_item.classname = "item_backpack";
	Ent (ad_item).set (&qfields::classname, game::Str (QSTR(68207, "item_backpack")));
	// ad_item.origin = self.origin - '0 0 20';
	Ent (ad_item).set (&qfields::origin, self->origin - glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_item.noise = ad_AMMO_PICKUP;
	Ent (ad_item).set (&qfields::noise, game::Str (G->ad_AMMO_PICKUP));
	// if (self.ad_classtype == ad_CT_MONPYRO || self.ad_classtype == ad_CT_MONFUMIGATOR)
	t0 = self->ad_classtype == G->ad_CT_MONPYRO;
	if (!QI(t0))
	{
		t1 = self->ad_classtype == G->ad_CT_MONFUMIGATOR;
	}
	if (t0 || t1)
	{
		// ad_item.armorvalue = floor(1 + (random() * self.ammo_shells));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(1.0f + (F(OFS_RETURN) * self->ammo_shells));
		Ent (ad_item).set (&qfields::armorvalue, F(OFS_RETURN));
		// else {
		// ad_item.ammo_shells = self.ammo_shells;
	}
	else
	{
		Ent (ad_item).set (&qfields::ammo_shells, self->ammo_shells);
		// ad_item.ammo_nails = self.ammo_nails;
		Ent (ad_item).set (&qfields::ammo_nails, self->ammo_nails);
		// ad_item.ammo_rockets = self.ammo_rockets;
		Ent (ad_item).set (&qfields::ammo_rockets, self->ammo_rockets);
		// ad_item.ammo_cells = self.ammo_cells;
		t1 = QF(QCPP_ADDRESS(ad_item, fld::ammo_cells, 503323));
		QCPP_STOREP(QI(t1), QI(self->ammo_cells));
		// ad_item.items = ad_item.ad_moditems = ad_item.ad_customkey = 0;
	}
	Ent (ad_item).set (&qfields::ad_customkey, 0.0f);
	Ent (ad_item).set (&qfields::ad_moditems, 0.0f);
	Ent (ad_item).set (&qfields::items, 0.0f);
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (self->ad_classtype == G->AID_PLASMA_)
	{
		// if (coop > 0) {
		if (G->coop > 0.0f)
		{
			// ad_item.items = self.items;
			Ent (ad_item).set (&qfields::items, self->items);
			// ad_item.ad_moditems = self.ad_moditems;
			Ent (ad_item).set (&qfields::ad_moditems, self->ad_moditems);
			// ad_item.ad_customkey = self.ad_customkey;
			Ent (ad_item).set (&qfields::ad_customkey, self->ad_customkey);
			// ad_item.armortype = self.armortype;
			Ent (ad_item).set (&qfields::armortype, self->armortype);
			// ad_item.armorvalue = self.armorvalue;
			Ent (ad_item).set (&qfields::armorvalue, self->armorvalue);
			// if (self.ad_moditems & ad_IT_CKEY1) ad_item.ad_ckeyname1 = self.ad_ckeyname1;
			if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname1, self->ad_ckeyname1);
			}
			// if (self.ad_moditems & ad_IT_CKEY2) ad_item.ad_ckeyname2 = self.ad_ckeyname2;
			if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname2, self->ad_ckeyname2);
			}
			// if (self.ad_moditems & ad_IT_CKEY3) ad_item.ad_ckeyname3 = self.ad_ckeyname3;
			if ((float)((int)self->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname3, self->ad_ckeyname3);
			}
			// if (self.ad_moditems & ad_IT_CKEY4) ad_item.ad_ckeyname4 = self.ad_ckeyname4;
			if ((float)((int)self->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
			{
				Ent (ad_item).set (&qfields::ad_ckeyname4, self->ad_ckeyname4);
			}
			// if (ad_coop_artifacts == ad_TRUE) {
			if (G->ad_coop_artifacts == G->TRUE_)
			{
				// if (self.items & ad_IT_INVISIBILITY) {
				if ((float)((int)self->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
				{
					// ad_item.ad_invisible_finished = self.ad_invisible_finished;
					Ent (ad_item).set (&qfields::ad_invisible_finished, self->ad_invisible_finished);
					// ad_item.ad_invisible_time = self.ad_invisible_time;
					Ent (ad_item).set (&qfields::ad_invisible_time, self->ad_invisible_time);
					// ad_item.ad_invisible_sound = self.ad_invisible_sound;
					Ent (ad_item).set (&qfields::ad_invisible_sound, self->ad_invisible_sound);
				}
				// if (self.items & ad_IT_SUIT) {
				if ((float)((int)self->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_radsuit_finished = self.ad_radsuit_finished;
					Ent (ad_item).set (&qfields::ad_radsuit_finished, self->ad_radsuit_finished);
					// ad_item.ad_rad_time = self.ad_rad_time;
					Ent (ad_item).set (&qfields::ad_rad_time, self->ad_rad_time);
				}
				// if (self.items & ad_IT_QUAD) {
				if ((float)((int)self->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.super_damage_finished = self.super_damage_finished;
					Ent (ad_item).set (&qfields::super_damage_finished, self->super_damage_finished);
					// ad_item.super_time = self.super_time;
					Ent (ad_item).set (&qfields::super_time, self->super_time);
					// ad_item.ad_super_sound = self.ad_super_sound;
					Ent (ad_item).set (&qfields::ad_super_sound, self->ad_super_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTSHARP) {
				if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_sharpshoot_finished = self.ad_sharpshoot_finished;
					Ent (ad_item).set (&qfields::ad_sharpshoot_finished, self->ad_sharpshoot_finished);
					// ad_item.ad_sharpshoot_time = self.ad_sharpshoot_time;
					Ent (ad_item).set (&qfields::ad_sharpshoot_time, self->ad_sharpshoot_time);
					// ad_item.ad_sharpshooter_sound = self.ad_sharpshooter_sound;
					Ent (ad_item).set (&qfields::ad_sharpshooter_sound, self->ad_sharpshooter_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTPIERCE) {
				if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
				{
					// ad_item.ad_nailpiercer_finished = self.ad_nailpiercer_finished;
					Ent (ad_item).set (&qfields::ad_nailpiercer_finished, self->ad_nailpiercer_finished);
					// ad_item.ad_nailpiercer_time = self.ad_nailpiercer_time;
					Ent (ad_item).set (&qfields::ad_nailpiercer_time, self->ad_nailpiercer_time);
					// ad_item.ad_nailpiercer_sound = self.ad_nailpiercer_sound;
					Ent (ad_item).set (&qfields::ad_nailpiercer_sound, self->ad_nailpiercer_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
				if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
				{
					// ad_item.ad_airtank_finished = self.ad_airtank_finished;
					Ent (ad_item).set (&qfields::ad_airtank_finished, self->ad_airtank_finished);
					// ad_item.ad_airtank_time = self.ad_airtank_time;
					Ent (ad_item).set (&qfields::ad_airtank_time, self->ad_airtank_time);
					// ad_item.ad_airtank_sound = self.ad_airtank_sound;
					Ent (ad_item).set (&qfields::ad_airtank_sound, self->ad_airtank_sound);
				}
				// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
				if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
				{
					// ad_item.ad_jumpboots_finished = self.ad_jumpboots_finished;
					Ent (ad_item).set (&qfields::ad_jumpboots_finished, self->ad_jumpboots_finished);
					// ad_item.ad_jumpboots_time = self.ad_jumpboots_time;
					Ent (ad_item).set (&qfields::ad_jumpboots_time, self->ad_jumpboots_time);
					// ad_item.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl;
					Ent (ad_item).set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl);
					// ad_item.ad_jumpboots_airmax = self.ad_jumpboots_airmax;
					Ent (ad_item).set (&qfields::ad_jumpboots_airmax, self->ad_jumpboots_airmax);
				}
				// else {
				// if (self.weapon == ad_IT_AXE && self.ad_moditems & ad_IT_UPGRADE_AXE)
			}
		}
		else
		{
			if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_ && (float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
			{
				// ad_item.ad_moditems = ad_IT_UPGRADE_AXE;
				Ent (ad_item).set (&qfields::ad_moditems, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				// else if (self.weapon == ad_IT_SUPER_SHOTGUN && self.ad_moditems & ad_IT_UPGRADE_SSG)
			}
			else
			{
				if (self->weapon == G->VR_ATT_DAGGER_ && (float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_))
				{
					// ad_item.ad_moditems = ad_IT_UPGRADE_SSG;
					Ent (ad_item).set (&qfields::ad_moditems, G->VR_ATT_DAGGER_);
					// else if (self.weapon == ad_IT_LIGHTNING && self.ad_moditems & ad_IT_UPGRADE_LG)
				}
				else
				{
					if (self->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_ && (float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
					{
						// ad_item.ad_moditems = ad_IT_UPGRADE_LG;
						Ent (ad_item).set (&qfields::ad_moditems, G->QVR_VRBITS0_OFFHAND_RELOADING_);
					}
					// ad_item.items = self.weapon;
				}
			}
			Ent (ad_item).set (&qfields::items, self->weapon);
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
	Ent (ad_item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// ad_item.solid = ad_SOLID_TRIGGER;
	Ent (ad_item).set (&qfields::solid, G->TRUE_);
	// ad_item.movetype = ad_MOVETYPE_TOSS;
	Ent (ad_item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (ad_item, ad_MODEL_BACKPACK);
	QBUILTIN(qb::setmodel, ad_item, G->ad_MODEL_BACKPACK);
	// setsize (ad_item, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, ad_item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// ad_item.touch = ad_item_touch;
	Ent (ad_item).set (&qfields::touch, G->ad_item_touch);
	// ad_item.ad_touch2 = ad_BackpackTouch;
	Ent (ad_item).set (&qfields::ad_touch2, G->ad_BackpackTouch);
	// if (self.ad_classtype == ad_CT_MONDEFENDER) ad_item.skin = 1;
	if (self->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		Ent (ad_item).set (&qfields::skin, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYGRENADE) ad_item.skin = 1;
	}
	else if (self->ad_classtype == G->ad_CT_MONARMYGRENADE)
	{
		Ent (ad_item).set (&qfields::skin, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYPLASMA) ad_item.skin = 2;
	}
	else if (self->ad_classtype == G->ad_CT_MONARMYPLASMA)
	{
		Ent (ad_item).set (&qfields::skin, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONELIMATOR) ad_item.skin = 2;
	}
	else if (self->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		Ent (ad_item).set (&qfields::skin, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONCENTURION) ad_item.skin = 2;
	}
	else if (self->ad_classtype == G->ad_CT_MONCENTURION)
	{
		Ent (ad_item).set (&qfields::skin, 2.0f);
		// else if (self.ad_classtype == ad_CT_MONARMYROCKET) ad_item.skin = 3;
	}
	else if (self->ad_classtype == G->ad_CT_MONARMYROCKET)
	{
		Ent (ad_item).set (&qfields::skin, 3.0f);
		// else if (self.ad_classtype == ad_CT_MONPYRO) ad_item.skin = 4;
	}
	else if (self->ad_classtype == G->ad_CT_MONPYRO)
	{
		Ent (ad_item).set (&qfields::skin, 4.0f);
		// else if (self.ad_classtype == ad_CT_MONFUMIGATOR) ad_item.skin = 5;
	}
	else if (self->ad_classtype == G->ad_CT_MONFUMIGATOR)
	{
		Ent (ad_item).set (&qfields::skin, 5.0f);
		// else if (self.ad_classtype == ad_CT_MONENFORCER) ad_item.skin = 7;
	}
	else if (self->ad_classtype == G->ad_CT_MONENFORCER)
	{
		Ent (ad_item).set (&qfields::skin, 7.0f);
	}
	// if (coop == 0) ad_item.ad_item_expired = time + 120;
	if (G->coop == 0.0f)
	{
		Ent (ad_item).set (&qfields::ad_item_expired, G->time + 120.0f);
		// else ad_item.ad_item_expired = 0;
	}
	else
	{
		Ent (ad_item).set (&qfields::ad_item_expired, 0.0f);
		// ad_item.ad_item_flrcheck = fabs(ad_item.mins_z) + 16;
	}
	t0 = qbi::fabs(E(ad_item)->mins.z) + 16.0f;
	Ent (ad_item).set (&qfields::ad_item_flrcheck, t0);
	// ad_item.think = ad_item_thinkloop;  // Check floor
	Ent (ad_item).set (&qfields::think, G->ad_item_thinkloop);
	// ad_item.nextthink = time + 0.3;  // Let backpack drop first
	Ent (ad_item).set (&qfields::nextthink, G->time + 0.300000012f);
	// VR_AD_BackpackSetup(ad_item);
	qc::VR_AD_BackpackSetup(ad_item);
	// };
}

// ad/ad_items.qc:4041
void ad_item_backpack_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_backpack_setup, 19);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.netname = "";
	self.set (&qfields::netname, game::Str (QSTR(53425, "")));
	// self.origin = self.origin + '0 0 12';
	self.set (&qfields::origin, self->origin + glm::vec3(0.0f, 0.0f, 12.0f));
	// self.frame = self.weapon = self.items = 0;
	self.set (&qfields::items, 0.0f);
	self.set (&qfields::weapon, 0.0f);
	self.set (&qfields::frame, 0.0f);
	// self.ad_frame_override = self.ad_frame_box = 0;
	self.set (&qfields::ad_frame_box, 0.0f);
	self.set (&qfields::ad_frame_override, 0.0f);
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (self->ammo_shells < 0.0f)
	{
		self.set (&qfields::ammo_shells, 0.0f);
	}
	// if (self.ammo_nails < 0) self.ammo_nails = 0;
	if (self->ammo_nails < 0.0f)
	{
		self.set (&qfields::ammo_nails, 0.0f);
	}
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (self->ammo_cells < 0.0f)
	{
		self.set (&qfields::ammo_cells, 0.0f);
	}
	// if (self.armorvalue < 0) self.armorvalue = 0;
	if (self->armorvalue < 0.0f)
	{
		self.set (&qfields::armorvalue, 0.0f);
	}
	// if(self.ad_exactskin < 0 || self.ad_exactskin > 7) self.ad_exactskin = 0;
	t0 = QI(self->ad_exactskin < 0.0f);
	if (!t0)
	{
		t1 = self->ad_exactskin > 7.0f;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	// self.skin = self.ad_exactskin;
	t1 = QF(QCPP_ADDRESS(G->self, fld::skin, 503659));
	QCPP_STOREP(QI(t1), QI(self->ad_exactskin));
	// if (self.spawnflags & ad_BACKPACK_SHELLS) self.ammo_shells = -1;
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::ammo_shells, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_NAILS) self.ammo_nails = -1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ammo_nails, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.ammo_rockets = -1;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::ammo_rockets, -1.0f);
	}
	// if (self.spawnflags & ad_BACKPACK_CELLS) self.ammo_cells = -1;
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::ammo_cells, -1.0f);
	}
	// if (self.armortype == 1) self.armorvalue = -1;
	if (self->armortype == 1.0f)
	{
		self.set (&qfields::armorvalue, -1.0f);
	}
	// if (self.ammo_shells < 0 || self.ammo_nails < 0 ||
	t0 = QI(self->ammo_shells < 0.0f);
	if (!t0)
	{
		t1 = self->ammo_nails < 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.ammo_rockets < 0 || self.ammo_cells < 0 ||
		t1 = self->ammo_rockets < 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = self->ammo_cells < 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.armorvalue < 0) {
		t1 = self->armorvalue < 0.0f;
	}
	if (QF(t0) || t1)
	{
		// if (!self.count) self.count = 5;
		if (!QI(self->count))
		{
			self.set (&qfields::count, 5.0f);
		}
		// else self.count = 0;
	}
	else
	{
		self.set (&qfields::count, 0.0f);
		// if (self.ammo_shells == 0 && self.ammo_nails == 0 &&
	}
	t0 = QI(self->ammo_shells == 0.0f);
	if (t0)
	{
		t1 = self->ammo_nails == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// self.ammo_rockets == 0 && self.ammo_cells == 0 &&
		t1 = self->ammo_rockets == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = self->ammo_cells == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// self.armorvalue == 0) {
		t1 = self->armorvalue == 0.0f;
	}
	if (QF(t0) && t1)
	{
		// dprint("\b[BACKPACK]\b is empty, removing\n");
		QBUILTIN(qb::dprint, QSTR(68208, ".......... is empty, removing\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// ad_item_start ();
	qc::ad_item_start();
	// };
}

// ad/ad_items.qc:4092
void ad_item_backpack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_backpack, 4);
	const Ent self = game::self ();
	int t0;
	// self.mdl = ad_MODEL_BACKPACK;
	self.set (&qfields::mdl, game::Str (G->ad_MODEL_BACKPACK));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// if (self.noise == "") self.noise = "items/backpack_ammo.wav";
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (QSTR(68209, "items/backpack_ammo.wav")));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.flags = ad_FL_ITEM;
	self.set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// if (self.ad_classtype <= 0) self.ad_classtype = ad_CT_AMMOITEMPACK;
	if (self->ad_classtype <= 0.0f)
	{
		self.set (&qfields::ad_classtype, G->ad_CT_AMMOITEMPACK);
	}
	// self.ad_classgroup = ad_CG_AMMOITEM;
	self.set (&qfields::ad_classgroup, G->MAX_CHARMER_DISTANCE_);
	// self.ad_bbmins = '-16 -16 -12';
	self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -12.0f));
	// self.ad_bbmaxs = '16 16 32';
	self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 32.0f));
	// self.ad_part_active = ad_PARTICLE_STYLE_BACKPACK;
	self.set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_BACKPACK);
	// if (self.ad_respawn_time == 0) self.ad_respawn_time = ad_RESPAWN_BACKPACK;
	if (self->ad_respawn_time == 0.0f)
	{
		self.set (&qfields::ad_respawn_time, G->IID_LAVA_NAILGUN_);
	}
	// self.ad_respawn_ofs = '0 0 12';
	self.set (&qfields::ad_respawn_ofs, glm::vec3(0.0f, 0.0f, 12.0f));
	// self.ad_touch2 = ad_BackpackTouch;
	self.set (&qfields::ad_touch2, G->ad_BackpackTouch);
	// if (self.ad_exactskin == 1) self.ad_respawn_style = ad_PARTICLE_BURST_GREEN;
	switch (qcpp_case(self->ad_exactskin))
	{
	case 1:
		self.set (&qfields::ad_respawn_style, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 2) self.ad_respawn_style = ad_PARTICLE_BURST_BLUE;
		break;
	case 2:
		self.set (&qfields::ad_respawn_style, G->FL_CLIENT_);
		// else if (self.ad_exactskin == 3) self.ad_respawn_style = ad_PARTICLE_BURST_RED;
		break;
	case 3:
		self.set (&qfields::ad_respawn_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.ad_exactskin == 4) self.ad_respawn_style = ad_PARTICLE_BURST_YELLOW;
		break;
	case 4:
		self.set (&qfields::ad_respawn_style, G->TRUE_);
		// else if (self.ad_exactskin == 5) self.ad_respawn_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 5:
		self.set (&qfields::ad_respawn_style, G->VR_ATT_DAGGER_);
		// else self.ad_respawn_style = ad_PARTICLE_BURST_WHITE;
		break;
	default:
		self.set (&qfields::ad_respawn_style, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_respawn_style = self.ad_respawn_style | ad_PARTICLE_BURST_CENTER;
		break;
	}
	self.set (&qfields::ad_respawn_style, (float)((int)self->ad_respawn_style | (int)G->FL_ONGROUND_));
	// self.think = ad_item_backpack_setup;
	self.set (&qfields::think, G->ad_item_backpack_setup);
	// self.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	self.set (&qfields::nextthink, QF(t0));
	// };
}

// ad/ad_items.qc:4126
void ad_item_backpack_armour ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_backpack_armour, 3);
	const Ent self = game::self ();
	// if (self.noise == "") self.noise = "items/backpack_armour.wav";
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (QSTR(68213, "items/backpack_armour.wav")));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.ad_classtype = ad_CT_ARMORITEMPACK;
	self.set (&qfields::ad_classtype, G->ad_CT_ARMORITEMPACK);
	// if (self.spawnflags & ad_BACKPACK_GRNTYPE) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_GRN_TYPE; self.ad_exactskin = 1;
		self.set (&qfields::armortype, G->VR_BLADE_FROM_CLUB_);
		self.set (&qfields::ad_exactskin, 1.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMGRN;
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, G->VR_GRAB_AMMO_POUCH_);
		}
		// else if (self.spawnflags & ad_BACKPACK_YELTYPE) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_YEL_TYPE; self.ad_exactskin = 4;
		self.set (&qfields::armortype, G->VR_MELEE_POMMEL_SWORD_);
		self.set (&qfields::ad_exactskin, 4.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMYEL;
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, G->IID_LAVA_NAILGUN_);
		}
		// else if (self.spawnflags & ad_BACKPACK_REDTYPE) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.armortype = ad_ARMOR_RED_TYPE; self.ad_exactskin = 3;
		self.set (&qfields::armortype, G->VR_MELEE_RELOAD_DOWN_);
		self.set (&qfields::ad_exactskin, 3.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMRED;
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, G->MG3_DEMON_DEATH1_);
		}
		// else {
		// self.armortype = 0; self.ad_exactskin = 4;
	}
	else
	{
		self.set (&qfields::armortype, 0.0f);
		self.set (&qfields::ad_exactskin, 4.0f);
		// if (self.armorvalue < 1) self.armorvalue = ad_BACKARMGRN;
		if (self->armorvalue < 1.0f)
		{
			self.set (&qfields::armorvalue, G->VR_GRAB_AMMO_POUCH_);
		}
		// if (self.spawnflags & ad_BACKPACK_SHELLS) self.spawnflags = self.spawnflags - ad_BACKPACK_SHELLS;
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - G->TRUE_);
	}
	// if (self.spawnflags & ad_BACKPACK_NAILS) self.spawnflags = self.spawnflags - ad_BACKPACK_NAILS;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - G->VR_ATT_DAGGER_);
	}
	// if (self.spawnflags & ad_BACKPACK_ROCKETS) self.spawnflags = self.spawnflags - ad_BACKPACK_ROCKETS;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.spawnflags & ad_BACKPACK_CELLS) self.spawnflags = self.spawnflags - ad_BACKPACK_CELLS;
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - G->FL_CLIENT_);
	}
	// ad_item_backpack();
	qc::ad_item_backpack();
	// };
}

// ad/ad_items.qc:4163
void ad_DropHealthpack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DropHealthpack, 2);
	const Ent self = game::self ();
	float t0;
	int ad_item;
	// if (ad_healthcache <= 0) return;
	if (G->ad_healthcache <= 0.0f)
	{
		return;
	}
	// ad_item = spawn();
	ad_item = QBUILTINI(qb::spawn);
	// ad_item.ad_classgroup = ad_CG_HEALTH;
	Ent (ad_item).set (&qfields::ad_classgroup, G->VR_SHOVE_MINSPEED_);
	// ad_item.classname = "item_health";
	Ent (ad_item).set (&qfields::classname, game::Str (QSTR(54263, "item_health")));
	// ad_item.origin = self.origin - '0 0 20';
	Ent (ad_item).set (&qfields::origin, self->origin - glm::vec3(0.0f, 0.0f, 20.0f));
	// ad_item.ad_skin_override = ad_FALSE;
	Ent (ad_item).set (&qfields::ad_skin_override, 0.0f);
	// if (self.healamount == ad_HEAL_NORM) {
	if (self->healamount == G->IID_ROCKETS_)
	{
		// ad_item.ad_classtype = ad_CT_HEALNORM;
		Ent (ad_item).set (&qfields::ad_classtype, G->ad_CT_HEALNORM);
		// ad_item.healamount = floor((ad_HEAL_NORM/2) + (random()* ad_HEAL_NORM/2));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(12.5f + ((F(OFS_RETURN) * G->IID_ROCKETS_) / 2.0f));
		Ent (ad_item).set (&qfields::healamount, F(OFS_RETURN));
		// ad_item.noise = ad_SOUND_HEAL25;
		Ent (ad_item).set (&qfields::noise, game::Str (G->ad_SOUND_HEAL25));
		// if (ad_item_skintype(ad_item) == ad_SKIN_MEDIEVAL)
		F(OFS_RETURN) = qc::ad_item_skintype(ad_item);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// ad_item.mdl = "progs/health_25.mdl";
			Ent (ad_item).set (&qfields::mdl, game::Str (QSTR(66918, "progs/health_25.mdl")));
			// else ad_item.mdl = "progs/health_25b.mdl";
		}
		else
		{
			Ent (ad_item).set (&qfields::mdl, game::Str (QSTR(66919, "progs/health_25b.mdl")));
			// else {
			// ad_item.ad_classtype = ad_CT_HEALROT;
		}
	}
	else
	{
		Ent (ad_item).set (&qfields::ad_classtype, G->ad_CT_HEALROT);
		// ad_item.healamount = floor((ad_HEAL_ROT/2) + (random()* ad_HEAL_ROT/2));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::floor(7.5f + ((F(OFS_RETURN) * G->VR_GRAB_AMMO_POUCH_) / 2.0f));
		Ent (ad_item).set (&qfields::healamount, F(OFS_RETURN));
		// ad_item.noise = ad_SOUND_HEAL15;
		Ent (ad_item).set (&qfields::noise, game::Str (G->ad_SOUND_HEAL15));
		// if (ad_item_skintype(ad_item) == ad_SKIN_MEDIEVAL)
		F(OFS_RETURN) = qc::ad_item_skintype(ad_item);
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// ad_item.mdl = "progs/health_15.mdl";
			Ent (ad_item).set (&qfields::mdl, game::Str (QSTR(66916, "progs/health_15.mdl")));
			// else ad_item.mdl = "progs/health_15b.mdl";
		}
		else
		{
			Ent (ad_item).set (&qfields::mdl, game::Str (QSTR(66917, "progs/health_15b.mdl")));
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
	Ent (ad_item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// ad_item.solid = ad_SOLID_TRIGGER;
	Ent (ad_item).set (&qfields::solid, G->TRUE_);
	// ad_item.movetype = ad_MOVETYPE_TOSS;
	Ent (ad_item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (ad_item, ad_item.mdl);
	QBUILTIN(qb::setmodel, ad_item, E(ad_item)->mdl.bits ());
	// ad_item.ad_bbmins = ad_VEC_HEAL_MIN;
	Ent (ad_item).set (&qfields::ad_bbmins, G->ad_VEC_HEAL_MIN);
	// ad_item.ad_bbmaxs = ad_VEC_HEAL_MAX;
	Ent (ad_item).set (&qfields::ad_bbmaxs, G->ad_VEC_HEAL_MAX);
	// setsize(ad_item, ad_item.ad_bbmins, ad_item.ad_bbmaxs);
	QBUILTIN(qb::setsize, ad_item, E(ad_item)->ad_bbmins, E(ad_item)->ad_bbmaxs);
	// ad_item.touch = ad_item_touch;
	Ent (ad_item).set (&qfields::touch, G->ad_item_touch);
	// ad_item.ad_touch2 = ad_health_touch;
	Ent (ad_item).set (&qfields::ad_touch2, G->ad_health_touch);
	// ad_item.ad_respawn_time = 0;
	Ent (ad_item).set (&qfields::ad_respawn_time, 0.0f);
	// ad_item.angles_y = rint(random()*359);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(ad_item, fld::angles_y, 504015, F(OFS_RETURN));
	// if (coop == 0) ad_item.ad_item_expired = time + 120;
	if (G->coop == 0.0f)
	{
		Ent (ad_item).set (&qfields::ad_item_expired, G->time + 120.0f);
		// else ad_item.ad_item_expired = 0;
	}
	else
	{
		Ent (ad_item).set (&qfields::ad_item_expired, 0.0f);
		// ad_item.ad_item_flrcheck = fabs(ad_item.mins_z) + 16;
	}
	t0 = qbi::fabs(E(ad_item)->mins.z) + 16.0f;
	Ent (ad_item).set (&qfields::ad_item_flrcheck, t0);
	// ad_item.think = ad_item_thinkloop;  // Check floor
	Ent (ad_item).set (&qfields::think, G->ad_item_thinkloop);
	// ad_item.nextthink = time + 0.3;  // Let item drop first
	Ent (ad_item).set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// ad/ad_items.qc:4239
void ad_CacheHealthpacks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CacheHealthpacks, 2);
	// if (ad_healthcache) return;
	if (G->ad_healthcache != 0.0f)
	{
		return;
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
}

// ad/ad_items.qc:4262
void ad_weapon_hammer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_hammer, 1);
	// void() ad_weapon_hammer = { ad_weapon_upgrade_axe(); };
	QCPP_CALL(504053, 0, qct::ad_weapon_upgrade_axe);
}

// ad/ad_items.qc:4265
void ad_weapon_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_plasmagun, 1);
	// void() ad_weapon_plasmagun = { ad_weapon_upgrade_lg(); };
	QCPP_CALL(504055, 0, qct::ad_weapon_upgrade_lg);
}

// ad/ad_items.qc:4268
void ad_weapon_bomb ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_weapon_bomb, 2);
	// void() ad_weapon_bomb = { remove(self); }
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(504058, 1, 14); // remove
}

// ad/ad_items.qc:4271
void ad_item_artifact_trinity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_trinity, 1);
	// void() ad_item_artifact_trinity = { ad_item_artifact_nail_piercer(); };
	QCPP_CALL(504060, 0, qct::ad_item_artifact_nail_piercer);
}

// ad/ad_items.qc:4274
void ad_item_artifact_cross ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_artifact_cross, 1);
	// void() ad_item_artifact_cross = { ad_item_artifact_blastbelt(); };
	QCPP_CALL(504062, 0, qct::ad_item_artifact_blastbelt);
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
