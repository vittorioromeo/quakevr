// ad_mon_bossmammoth.cpp -- the game code of QuakeC's ad/ad_mon_bossmammoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossmammoth.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int ad_attack_speed = 3422;
constexpr int finalangle = 524;
constexpr int finalangle_y = 525;
constexpr int ad_attack_offset_x = 3428;
constexpr int ad_attack_offset_y = 3429;
constexpr int ad_walkframe = 3033;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int ad_attack_finished = 3034;
constexpr int ad_attack_frame = 3441;
constexpr int ad_attack_count = 3427;
constexpr int origin_z = 12;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_mammoth_FindTarget = 18478;
constexpr int ad_mammoth_WaveSetupHP = 18479;
constexpr int ad_mammoth_WaveCheck = 18480;
constexpr int ad_mammoth_shieldon = 18481;
constexpr int ad_mammoth_shieldoff = 18482;
constexpr int ad_mammothshield_finished = 18483;
constexpr int ad_mammothshield_disable = 18484;
constexpr int ad_mammothshield_enable = 18485;
constexpr int ad_mammothshield_switchoff = 18486;
constexpr int ad_mammothshield_update = 18487;
constexpr int ad_mammothshield_setup = 18488;
constexpr int ad_mammoth_devmarker = 18489;
constexpr int ad_mammoth_genericgibs = 18490;
constexpr int ad_mammoth_uniquegibs = 18491;
constexpr int ad_mammoth_smoke_think = 18492;
constexpr int ad_mammoth_spritesmoke = 18493;
constexpr int ad_mammoth_jet = 18494;
constexpr int ad_mammoth_jeteffects = 18495;
constexpr int ad_mammoth_frontlight = 18496;
constexpr int ad_mammoth_lightning = 18497;
constexpr int ad_mammoth_plasmabolt = 18498;
constexpr int ad_mammoth_explosions = 18499;
constexpr int ad_mammoth_tiltbody = 18500;
constexpr int ad_mammoth_CheckTether = 18501;
constexpr int ad_mammothCheckAttack = 18502;
constexpr int ad_mammoth_laser = 18503;
constexpr int ad_mammoth_rocket = 18504;
constexpr int ad_mammoth_grenade = 18505;
constexpr int ad_mammoth_coreattack = 18506;
constexpr int ad_mammoth_jetdump = 18507;
constexpr int ad_mammoth_jetexplosion = 18508;
constexpr int ad_mammoth_firewreck = 18509;
constexpr int ad_mammoth_fireprojectile = 18510;
constexpr int ad_mammoth_frame = 18511;
constexpr int ad_mammoth_framecheck = 18512;
constexpr int ad_mammoth_stand = 18513;
constexpr int ad_mammoth_walk = 18514;
constexpr int ad_mammoth_run = 18515;
constexpr int ad_mammoth_dump = 18516;
constexpr int ad_mammoth_range = 18517;
constexpr int ad_mammoth_phaseswitch = 18518;
constexpr int ad_mammoth_pain = 18519;
constexpr int ad_mammoth_die = 18520;
constexpr int ad_mammoth_wakeframe = 18521;
constexpr int ad_mammoth_wakeup = 18522;
constexpr int ad_mammoth_locked1 = 18523;
constexpr int ad_mammoth_start = 18524;
constexpr int ad_monster_mammoth = 18525;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68037}; // "....... "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm mammoth_arms_finish_wav {69866}; // "mammoth/arms_finish.wav"
constexpr game::StrImm mammoth_arms_start_wav {69865}; // "mammoth/arms_start.wav"
constexpr game::StrImm mammoth_core_attack_wav {69920}; // "mammoth/core_attack.wav"
constexpr game::StrImm mammoth_death1_wav {69975}; // "mammoth/death1.wav"
constexpr game::StrImm mammoth_elec_arch1_wav {69833}; // "mammoth/elec_arch1.wav"
constexpr game::StrImm mammoth_elec_arch2_wav {69834}; // "mammoth/elec_arch2.wav"
constexpr game::StrImm mammoth_explode_major_wav {69847}; // "mammoth/explode_major.wav"
constexpr game::StrImm mammoth_explode_minor_wav {69848}; // "mammoth/explode_minor.wav"
constexpr game::StrImm mammoth_flame_attack_wav {69867}; // "mammoth/flame_attack.wav"
constexpr game::StrImm mammoth_flame_explode_wav {69869}; // "mammoth/flame_explode.wav"
constexpr game::StrImm mammoth_flame_fire_wav {69868}; // "mammoth/flame_fire.wav"
constexpr game::StrImm mammoth_front_light1_wav {69832}; // "mammoth/front_light1.wav"
constexpr game::StrImm mammoth_front_light2_wav {69831}; // "mammoth/front_light2.wav"
constexpr game::StrImm mammoth_front_light3_wav {69830}; // "mammoth/front_light3.wav"
constexpr game::StrImm mammoth_grenade_fire_wav {69973}; // "mammoth/grenade_fire.wav"
constexpr game::StrImm mammoth_grenade_load_wav {69926}; // "mammoth/grenade_load.wav"
constexpr game::StrImm mammoth_idle1_wav {69972}; // "mammoth/idle1.wav"
constexpr game::StrImm mammoth_idledrone2_wav {69862}; // "mammoth/idledrone2.wav"
constexpr game::StrImm mammoth_pain1_wav {69974}; // "mammoth/pain1.wav"
constexpr game::StrImm mammoth_pole1 {69967}; // "mammoth_pole1"
constexpr game::StrImm mammoth_rocket_fire_wav {69861}; // "mammoth/rocket_fire.wav"
constexpr game::StrImm mammoth_rocket_hit_wav {67658}; // "mammoth/rocket_hit.wav"
constexpr game::StrImm mammoth_rocket_load_wav {69895}; // "mammoth/rocket_load.wav"
constexpr game::StrImm mammoth_shield_off_wav {69819}; // "mammoth/shield_off.wav"
constexpr game::StrImm mammoth_shield_on_wav {69818}; // "mammoth/shield_on.wav"
constexpr game::StrImm mammoth_sight1_wav {69976}; // "mammoth/sight1.wav"
constexpr game::StrImm mammoth_wake_start_wav {69966}; // "mammoth/wake_start.wav"
constexpr game::StrImm missing_trigger_name_nl {69984}; // ".............. Missing trigger name!\n"
constexpr game::StrImm movement_phase_not_detected_nl {69864}; // "......... Movement phase not detected!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm progs_gib_mammoth10_mdl {69829}; // "progs/gib_mammoth10.mdl"
constexpr game::StrImm progs_gib_mammoth1_mdl {69820}; // "progs/gib_mammoth1.mdl"
constexpr game::StrImm progs_gib_mammoth2_mdl {69821}; // "progs/gib_mammoth2.mdl"
constexpr game::StrImm progs_gib_mammoth3_mdl {69822}; // "progs/gib_mammoth3.mdl"
constexpr game::StrImm progs_gib_mammoth4_mdl {69823}; // "progs/gib_mammoth4.mdl"
constexpr game::StrImm progs_gib_mammoth5_mdl {69824}; // "progs/gib_mammoth5.mdl"
constexpr game::StrImm progs_gib_mammoth6_mdl {69825}; // "progs/gib_mammoth6.mdl"
constexpr game::StrImm progs_gib_mammoth7_mdl {69826}; // "progs/gib_mammoth7.mdl"
constexpr game::StrImm progs_gib_mammoth8_mdl {69827}; // "progs/gib_mammoth8.mdl"
constexpr game::StrImm progs_gib_mammoth9_mdl {69828}; // "progs/gib_mammoth9.mdl"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_mon_mammoth_glow_mdl {69970}; // "progs/mon_mammoth_glow.mdl"
constexpr game::StrImm progs_mon_mammoth_mdl {69968}; // "progs/mon_mammoth.mdl"
constexpr game::StrImm progs_mon_mammothb_mdl {69969}; // "progs/mon_mammothb.mdl"
constexpr game::StrImm progs_mon_mammothd_mdl {69971}; // "progs/mon_mammothd.mdl"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm was_obliterated_by_the_mammoth_nl {69980}; // " was obliterated by the Mammoth\n"
constexpr game::StrImm wave {69817}; // "...... Wave ("
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossmammoth.qc:224
float ad_mammoth_FindTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_FindTarget);
	float t0;
	int ad_client;
	// if (self.health < 1) return ad_FALSE;
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	// if (ad_intermission_running > 0) return ad_FALSE;
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_cinematic_running > 0) return ad_FALSE;
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	// ad_client = checkclient ();
	ad_client = bi::checkclient ().ofs ();
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		return 0.0f;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return ad_FALSE;
	if (!QI ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		return 0.0f;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E (ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return ad_FALSE;
	if ((float)((int)E (ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return 0.0f;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	// if (!ad_infront(ad_client)) return ad_FALSE;
	t0 = qc::ad_infront (self, Ent (ad_client));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// self.enemy = ad_client;
	self.set (&qfields::enemy, Ent (ad_client));
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// if (self.state == ad_MM_LOCKED) return ad_FALSE;
	if (self->state == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossmammoth.qc:264
void ad_mammoth_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_WaveSetupHP);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		self.set (&qfields::health, self->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (self->ad_bosswavetotal - self->ad_bosswave) + 1.0f;
		t0 = t0 * self->ad_bosswaveqty;
		self.set (&qfields::health, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = self->health - self->ad_bosswaveqty;
		self.set (&qfields::ad_bosswavetrig, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	// dprint(")\n");
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
	// };
}

// ad/ad_mon_bossmammoth.qc:290
float ad_mammoth_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_WaveCheck);
	const Ent self = game::self ();
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		// self.noise = "";
		self.set (&qfields::noise, qstr::empty);
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case (self->ad_bosswave))
		{
			case 1:
				self.set (&qfields::noise, self->noise1);
				// else if(self.ad_bosswave == 2) self.noise = self.noise2;
				break;
			case 2:
				self.set (&qfields::noise, self->noise2);
				// else if(self.ad_bosswave == 3) self.noise = self.noise3;
				break;
			case 3:
				self.set (&qfields::noise, self->noise3);
				// else if(self.ad_bosswave == 4) self.noise = self.noise4;
				break;
			case 4:
				self.set (&qfields::noise, self->noise4);
				// else if(self.ad_bosswave == 5) self.noise = self.ad_noise5;
				break;
			case 5:
				self.set (&qfields::noise, self->ad_noise5);
				break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		// ad_mammoth_WaveSetupHP();
		qc::ad_mammoth_WaveSetupHP (self);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossmammoth.qc:316
void ad_mammoth_shieldon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_shieldon);
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Reflect axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// sound (self, ad_CHAN_FEET, "mammoth/shield_on.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->AID_LAVA_NAILS_, qstr::mammoth_shield_on_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossmammoth.qc:331
void ad_mammoth_shieldoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_shieldoff);
	// self.takedamage = ad_DAMAGE_AIM; // Grenades can make contact
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Allow nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Reflect axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// if (self.style == ad_MM_PHASE3)
	if (self->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// { self.ad_resist_rockets = self.ad_resist_cells = 0.5; }
		self.set (&qfields::ad_resist_cells, 0.5f);
		self.set (&qfields::ad_resist_rockets, 0.5f);
		// else { self.ad_resist_rockets = self.ad_resist_cells = 0.75; }
	}
	else
	{
		self.set (&qfields::ad_resist_cells, 0.75f);
		self.set (&qfields::ad_resist_rockets, 0.75f);
		// sound (self, ad_CHAN_FEET, "mammoth/shield_off.wav", 1, ad_ATTN_NORM);
	}
	qc::sound (self, G->AID_LAVA_NAILS_, qstr::mammoth_shield_off_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossmammoth.qc:347
void ad_mammothshield_finished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_finished);
	// void() ad_mammothshield_finished = { if (self.ad_attachment) self.ad_attachment.ad_estate = ad_ESTATE_OFF;};
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	}
}

// ad/ad_mon_bossmammoth.qc:348
void ad_mammothshield_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_disable);
	// void() ad_mammothshield_disable = { if (self.ad_attachment) self.ad_attachment.ad_estate = ad_ESTATE_DISABLE;};
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
}

// ad/ad_mon_bossmammoth.qc:349
void ad_mammothshield_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_enable);
	// void() ad_mammothshield_enable = { if (self.ad_attachment) self.ad_attachment.ad_estate = ad_ESTATE_ON;};
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::ad_estate, G->TRUE_);
	}
}

// ad/ad_mon_bossmammoth.qc:350
void ad_mammothshield_switchoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_switchoff);
	// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	// self.model = ""; setmodel(self, self.model);
	self.set (&qfields::model, qstr::empty);
	bi::setmodel (self, self->model);
	// };
}

// ad/ad_mon_bossmammoth.qc:358
void ad_mammothshield_update (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_update);
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate == ad_ESTATE_OFF) { ad_mammothshield_switchoff(); return; }
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		qc::ad_mammothshield_switchoff (self);
		return;
	}
	// if (!self.ad_part_emitter) {
	if (!self->ad_part_emitter)
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
		self.set (&qfields::ad_part_active, G->IID_ROCKETS_);
		// self.ad_spr_frame = ad_PARTICLE_BURST_BLUE;
		self.set (&qfields::ad_spr_frame, G->FL_CLIENT_);
		// self.ad_part_vol = '32 32 16';  // Bounding box volume
		self.set (&qfields::ad_part_vol, glm::vec3 (32.0f, 32.0f, 16.0f));
		// self.ad_part_limit = 50;   // Medium amount of particles
		self.set (&qfields::ad_part_limit, 50.0f);
		// self.ad_part_life = 4;    // Longer lifetime
		self.set (&qfields::ad_part_life, 4.0f);
		// self.ad_part_ofs = '0 0 80';  // Top of mammoth body
		self.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 80.0f));
		// self.ad_part_vel = '0 0 4';  // Move upwards ... gradually
		self.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
		// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
		self.set (&qfields::ad_part_emitter, qc::ad_spawn_pemitter (self, self, self->ad_part_active, G->VR_ATT_DAGGER_));
	}
	// if (self.ad_estate == ad_ESTATE_DISABLE) ad_mammothshield_switchoff();
	if (self->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_mammothshield_switchoff (self);
		// else if (self.ad_estate == ad_ESTATE_ON) {
	}
	else if (self->ad_estate == G->TRUE_)
	{
		// if (self.model == "") {
		if (QCPP_SEQ (self->model, qstr::empty))
		{
			// self.model = self.owner.ad_weaponglow;
			self.set (&qfields::model, E (self->owner)->ad_weaponglow);
			// setmodel(self, self.model);
			bi::setmodel (self, self->model);
			// setsize(self,ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		}
		// setorigin(self, self.owner.origin);
		bi::setorigin (self, E (self->owner)->origin);
		// self.angles = self.owner.angles;
		v0 = E (self->owner)->angles;
		self.set (&qfields::angles, v0);
		// self.frame = self.owner.frame;
		self.set (&qfields::frame, E (self->owner)->frame);
		// if (self.owner.state == ad_MM_PAIN) self.alpha = random()*0.8;
		if (E (self->owner)->state == G->MG3_DEMON_DEATH1_)
		{
			t0 = qbi::random () * 0.800000012f;
			self.set (&qfields::alpha, t0);
			// else self.alpha = 0.7 + random()*0.3;
		}
		else
		{
			t0 = qbi::random () * 0.300000012f;
			self.set (&qfields::alpha, 0.699999988f + t0);
			// if (self.alpha < 0.5) self.alpha = 0.01;
		}
		if (self->alpha < 0.5f)
		{
			self.set (&qfields::alpha, 0.00999999978f);
		}
		// self.think = ad_mammothshield_update;
	}
	self.set (&qfields::think, G->ad_mammothshield_update);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_bossmammoth.qc:400
void ad_mammothshield_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_setup);
	// if (self.ad_attachment) return;
	if (self->ad_attachment)
	{
		return;
	}
	// self.ad_attachment = spawn();
	self.set (&qfields::ad_attachment, bi::spawn ());
	// self.ad_attachment.owner = self;
	self->ad_attachment.set (&qfields::owner, self);
	// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
	self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
	// self.ad_attachment.model = "";
	self->ad_attachment.set (&qfields::model, qstr::empty);
	// self.ad_attachment.origin = self.origin;
	self->ad_attachment.set (&qfields::origin, self->origin);
	// self.ad_attachment.ad_estate = ad_ESTATE_DISABLE;
	self->ad_attachment.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	self->ad_attachment.set (&qfields::solid, 0.0f);
	// self.ad_attachment.movetype = ad_MOVETYPE_NOCLIP;
	self->ad_attachment.set (&qfields::movetype, G->FL_CLIENT_);
	// self.ad_attachment.velocity = '0 0 0';
	self->ad_attachment.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_attachment.frame = 0;
	self->ad_attachment.set (&qfields::frame, 0.0f);
	// self.ad_attachment.skin = 0;
	self->ad_attachment.set (&qfields::skin, 0.0f);
	// self.ad_attachment.think = ad_mammothshield_update;
	self->ad_attachment.set (&qfields::think, G->ad_mammothshield_update);
	// self.ad_attachment.nextthink = time + 0.1;
	self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// ad/ad_mon_bossmammoth.qc:428
Ent ad_mammoth_devmarker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_devmarker);
	int ad_targ;
	// ad_targ = spawn();
	ad_targ = bi::spawn ().ofs ();
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	Ent (ad_targ).set (&qfields::movetype, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	Ent (ad_targ).set (&qfields::solid, 0.0f);
	// setmodel(ad_targ, ad_MODEL_BROKEN);
	bi::setmodel (Ent (ad_targ), Str (G->ad_MODEL_BROKEN));
	// setorigin(ad_targ, self.origin);
	bi::setorigin (Ent (ad_targ), self->origin);
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (Ent (ad_targ), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// return ad_targ;
	return Ent (ad_targ);
}

// ad/ad_mon_bossmammoth.qc:441
void ad_mammoth_genericgibs (Ent self, float ad_genqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_genericgibs);
	int t0;
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	self.set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_gib5mdl = "progs/gib_metal1.mdl";
	self.set (&qfields::ad_gib5mdl, qstr::progs_gib_metal1_mdl);
	// ad_ThrowGib(15, ad_genqty + rint(random()*ad_genqty));
	t0 = QI (ad_genqty + qbi::rint (qbi::random () * ad_genqty));
	qc::ad_ThrowGib (self, 15.0f, QF (t0));
	// };
}

// ad/ad_mon_bossmammoth.qc:450
void ad_mammoth_uniquegibs (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_uniquegibs);
	// if (self.state == ad_MM_PHASE2_3) {
	if (self->state == G->IID_EARTHQUAKE_)
	{
		// self.ad_gib1mdl = "progs/gib_mammoth1.mdl"; // Front light panel
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_mammoth1_mdl);
		// self.ad_gib2mdl = "progs/gib_mammoth2.mdl"; // Corner chunk 1
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_mammoth2_mdl);
		// self.ad_gib3mdl = "progs/gib_mammoth3.mdl"; // Arm piece
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_mammoth3_mdl);
		// self.ad_gib4mdl = "progs/gib_mammoth4.mdl"; // Front light panel
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_mammoth4_mdl);
		// self.ad_gib5mdl = "progs/gib_mammoth5.mdl"; // Arm piece
		self.set (&qfields::ad_gib5mdl, qstr::progs_gib_mammoth5_mdl);
		// ad_ThrowGib(12, 2);      // Extra corners
		qc::ad_ThrowGib (self, 12.0f, 2.0f);
		// ad_ThrowGib(13, 1); ad_ThrowGib(15, 1);  // two arms
		qc::ad_ThrowGib (self, 13.0f, 1.0f);
		qc::ad_ThrowGib (self, 15.0f, 1.0f);
		// else if (self.state == ad_MM_DEATH) {
	}
	else if (self->state == G->MG3_BASE_HEALTH_)
	{
		// self.ad_gib1mdl = "progs/gib_mammoth6.mdl"; // Back panel
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_mammoth6_mdl);
		// self.ad_gib2mdl = "progs/gib_mammoth7.mdl"; // Feet jet
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_mammoth7_mdl);
		// self.ad_gib3mdl = "progs/gib_mammoth8.mdl"; // Grenade panel
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_mammoth8_mdl);
		// self.ad_gib4mdl = "progs/gib_mammoth9.mdl"; // Corner chunk 2
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_mammoth9_mdl);
		// self.ad_gib5mdl = "progs/gib_mammoth10.mdl"; // Back Fan
		self.set (&qfields::ad_gib5mdl, qstr::progs_gib_mammoth10_mdl);
		// ad_ThrowGib(12, 2);      // three feet
		qc::ad_ThrowGib (self, 12.0f, 2.0f);
		// ad_ThrowGib(13, 1); ad_ThrowGib(14, 3);  // grenade panel + corners
		qc::ad_ThrowGib (self, 13.0f, 1.0f);
		qc::ad_ThrowGib (self, 14.0f, 3.0f);
	}
	// ad_ThrowGib(11, 1); ad_ThrowGib(12, 1);
	qc::ad_ThrowGib (self, 11.0f, 1.0f);
	qc::ad_ThrowGib (self, 12.0f, 1.0f);
	// ad_ThrowGib(13, 1); ad_ThrowGib(14, 1);
	qc::ad_ThrowGib (self, 13.0f, 1.0f);
	qc::ad_ThrowGib (self, 14.0f, 1.0f);
	// ad_ThrowGib(15, 1);
	qc::ad_ThrowGib (self, 15.0f, 1.0f);
	// };
}

// ad/ad_mon_bossmammoth.qc:483
void ad_mammoth_smoke_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_smoke_think);
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove (self);
		// };
		return;
	}
	// else self.nextthink = time + self.speed;
	self.set (&qfields::nextthink, G->time + self->speed);
	// };
}

// ad/ad_mon_bossmammoth.qc:491
void ad_mammoth_spritesmoke (glm::vec3 ad_smorg, glm::vec3 ad_smdir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_spritesmoke);
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F (OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		return;
	}
	// if (ad_ext_dppart) return;
	if (G->ad_ext_dppart != 0.0f)
	{
		return;
	}
	// ad_newmis = spawn();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	G->ad_newmis.set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_newmis.movetype = ad_MOVETYPE_FLY;
	G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// ad_newmis.solid = ad_SOLID_NOT;
	G->ad_newmis.set (&qfields::solid, 0.0f);
	// setorigin(ad_newmis, ad_smorg);
	bi::setorigin (G->ad_newmis, ad_smorg);
	// setmodel(ad_newmis, ad_SBURST_SMOKE);
	bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_SMOKE));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.alpha = 0.85;  // Slightly transparent
	G->ad_newmis.set (&qfields::alpha, 0.850000024f);
	// ad_newmis.effects = 32;  // Additive blending
	G->ad_newmis.set (&qfields::effects, 32.0f);
	// ad_newmis.count = 6;   // Total frames
	G->ad_newmis.set (&qfields::count, 6.0f);
	// ad_newmis.speed = 0.05;  // Frame speed
	G->ad_newmis.set (&qfields::speed, 0.0500000007f);
	// ad_newmis.velocity = ad_smdir; // Move downward
	G->ad_newmis.set (&qfields::velocity, ad_smdir);
	// ad_newmis.think = ad_mammoth_smoke_think;
	G->ad_newmis.set (&qfields::think, G->ad_mammoth_smoke_think);
	// ad_newmis.nextthink = time + ad_newmis.speed;
	G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
	// };
}

// ad/ad_mon_bossmammoth.qc:520
void ad_mammoth_jet (Ent self, float ad_start_angle, float ad_curr_angle, float ad_rnd_smoke)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_jet);
	float t1, t2, t3;
	glm::vec3 ad_feetangle, ad_feetvec, ad_feetdest, v0;
	// ad_feetangle = '0 0 0';
	ad_feetangle = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_feetangle_y = self.angles_y + ad_start_angle + (ad_curr_angle * ad_MM_FEETANGLE);
	ad_feetangle.y = (self->angles.y + ad_start_angle) + (ad_curr_angle * G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
	// makevectors (ad_feetangle);
	bi::makevectors (ad_feetangle);
	// ad_feetvec = self.origin + (v_forward * ad_MM_FEETHORZ) + (v_up * ad_MM_FEETVERT);
	v0 = self->origin + (G->v_forward * G->IID_NAILS_);
	ad_feetvec = v0 + (G->v_up * G->ad_MM_FEETVERT);
	// ad_feetdest = ad_feetvec + (v_forward * ad_MM_FEETHORZ) + ((v_up * ad_MM_FEETVERT)*4);
	ad_feetdest = (ad_feetvec + (G->v_forward * G->IID_NAILS_)) + ((G->v_up * G->ad_MM_FEETVERT) * 4.0f);
	// ad_particle_stream(ad_feetvec, ad_feetdest, random()*2, 0.5+random(), 1+random(), 6, ad_PARTICLE_BURST_YELLOW);
	t1 = qbi::random () * 2.0f;
	t2 = 0.5f + qbi::random ();
	t3 = 1.0f + qbi::random ();
	qc::ad_particle_stream (self, ad_feetvec, ad_feetdest, t1, t2, t3, 6.0f, G->TRUE_);
	// if (random() < ad_rnd_smoke) {
	t1 = qbi::random () < ad_rnd_smoke;
	if (QI (t1))
	{
		// ad_feetdest = ad_feetdest + ((v_up * ad_MM_FEETVERT) * 2);
		ad_feetdest = ad_feetdest + ((G->v_up * G->ad_MM_FEETVERT) * 2.0f);
		// ad_particle_DPsmoke(ad_feetvec, ad_feetdest, 1, 3, 2, 7 );
		qc::ad_particle_DPsmoke (ad_feetvec, ad_feetdest, 1.0f, 3.0f, 2.0f, 7.0f);
		// ad_feetdest = v_forward + (-v_up * (200 + random() * 100));
		v0 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up;
		t1 = qbi::random () * 100.0f;
		ad_feetdest = G->v_forward + (v0 * (200.0f + t1));
		// ad_mammoth_spritesmoke(ad_feetvec+(-v_up * 10), ad_feetdest);
		qc::ad_mammoth_spritesmoke (ad_feetvec + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 10.0f), ad_feetdest);
	}
	// };
}

// ad/ad_mon_bossmammoth.qc:547
void ad_mammoth_jeteffects (Ent self, float ad_jet_frame, float ad_smoke_override)
{
	const FnFrame frame (fnum::ad_mammoth_jeteffects);
	// ad_mammoth_jet(self.ad_meleeoffset_x, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet (self, self->ad_meleeoffset.x, ad_jet_frame, ad_smoke_override);
	// ad_mammoth_jet(self.ad_meleeoffset_y, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet (self, self->ad_meleeoffset.y, ad_jet_frame, ad_smoke_override);
	// ad_mammoth_jet(self.ad_meleeoffset_z, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet (self, self->ad_meleeoffset.z, ad_jet_frame, ad_smoke_override);
	// };
}

// ad/ad_mon_bossmammoth.qc:560
void ad_mammoth_frontlight (Ent self, float ad_litchance, float ad_litvolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_frontlight);
	float t0;
	// if (ad_litchance <= 0) ad_litchance =  random();
	if (ad_litchance <= 0.0f)
	{
		ad_litchance = qbi::random ();
	}
	// if (ad_litchance < 0.2) self.noise = "mammoth/front_light3.wav";
	if (ad_litchance < 0.200000003f)
	{
		self.set (&qfields::noise, qstr::mammoth_front_light3_wav);
		// else if (ad_litchance < 0.7) self.noise = "mammoth/front_light2.wav";
	}
	else if (ad_litchance < 0.699999988f)
	{
		self.set (&qfields::noise, qstr::mammoth_front_light2_wav);
		// else self.noise = "mammoth/front_light1.wav";
	}
	else
	{
		self.set (&qfields::noise, qstr::mammoth_front_light1_wav);
		// if (ad_litvolume <= 0) ad_litvolume = 0.25 + (random() * 0.65);
	}
	if (ad_litvolume <= 0.0f)
	{
		t0 = qbi::random () * 0.649999976f;
		ad_litvolume = 0.25f + t0;
	}
	// if (ad_litvolume > 1) ad_litvolume = 1;
	if (ad_litvolume > 1.0f)
	{
		ad_litvolume = 1.0f;
	}
	// sound (self, ad_CHAN_AUTO, self.noise, ad_litvolume, ad_ATTN_FEET);
	qc::sound (self, G->cVR_OffHand, self->noise, ad_litvolume, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_bossmammoth.qc:575
void ad_mammoth_lightning (Ent self, glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_lightning);
	float t4;
	glm::vec3 ad_startvec, ad_randvec, ad_finishvec;
	// ad_randvec = ad_vecrand(0,16,ad_TRUE);
	ad_randvec = qc::ad_vecrand (0.0f, 16.0f, G->TRUE_);
	// ad_startvec = self.origin + ad_offset + ad_randvec;
	ad_startvec = (self->origin + ad_offset) + ad_randvec;
	// ad_randvec = ad_vecrand(0,50,ad_TRUE);
	ad_randvec = qc::ad_vecrand (0.0f, 50.0f, G->TRUE_);
	// ad_randvec_z = ad_randvec_z + random()*25;
	t4 = qbi::random () * 25.0f;
	ad_randvec.z = ad_randvec.z + t4;
	// ad_finishvec = normalize(ad_randvec);
	ad_finishvec = qbi::normalize (ad_randvec);
	// traceline(ad_startvec, ad_startvec + ad_finishvec * 600, ad_FALSE, self);
	bi::traceline (ad_startvec, ad_startvec + (ad_finishvec * 600.0f), G->cVR_OffHand, self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_startvec_x);
	qc::WriteCoord (to::everyoneLossy (), ad_startvec.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_startvec_y);
	qc::WriteCoord (to::everyoneLossy (), ad_startvec.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_startvec_z);
	qc::WriteCoord (to::everyoneLossy (), ad_startvec.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	// if (random() < 0.5) sound (self, ad_CHAN_BODY, "mammoth/elec_arch1.wav", 1, ad_ATTN_NORM);
	t4 = qbi::random () < 0.5f;
	if (QI (t4))
	{
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_elec_arch1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_BODY, "mammoth/elec_arch2.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_elec_arch2_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossmammoth.qc:607
void ad_mammoth_plasmabolt (Ent self, glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_plasmabolt);
	glm::vec3 ad_org, ad_randvec, ad_dir, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_randvec = ad_vecrand(0,16,ad_TRUE);
	ad_randvec = qc::ad_vecrand (0.0f, 16.0f, G->TRUE_);
	// ad_org = self.origin + ad_attack_vector(ad_offset) + ad_randvec;
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (ad_offset);
	ad_org = v0 + ad_randvec;
	// ad_randvec = ad_vecrand(0,50,ad_TRUE);
	ad_randvec = qc::ad_vecrand (0.0f, 50.0f, G->TRUE_);
	// ad_dir = normalize(ad_randvec);
	ad_dir = qbi::normalize (ad_randvec);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHLAZ + (random() * ad_SPEED_MAMMOTHLAZSKILL);
	F (OFS_RETURN) = qbi::random ();
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + (F (OFS_RETURN) * G->MAX_CHARMER_DISTANCE_));
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONMAMMOTH, self.ad_attack_speed);
	qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_MONMAMMOTH, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossmammoth.qc:627
void ad_mammoth_explosions (Ent self, float ad_expl_type, float ad_expl_high, float ad_expl_size, float ad_expl_silent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_explosions);
	float t0, t3;
	int ad_expl_wav;
	glm::vec3 ad_expl_vec = QV (77253); // (read before written on a path: the VM's slot)
	glm::vec3 ad_expl_org, v0;
	// if (ad_expl_type == ad_MM_EXPL_LEFT) ad_expl_vec = '30 38 0';
	if (ad_expl_type == G->TRUE_)
	{
		ad_expl_vec = glm::vec3 (30.0f, 38.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_RIGHT) ad_expl_vec = '30 -38 0';
	}
	else if (ad_expl_type == G->VR_ATT_DAGGER_)
	{
		ad_expl_vec = glm::vec3 (30.0f, -38.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_MIDL) ad_expl_vec = '28 16 0';
	}
	else if (ad_expl_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ad_expl_vec = glm::vec3 (28.0f, 16.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_MIDC) ad_expl_vec = '28 0 0';
	}
	else if (ad_expl_type == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ad_expl_vec = glm::vec3 (28.0f, 0.0f, 0.0f);
		// else if (ad_expl_type == ad_MM_EXPL_MIDR) ad_expl_vec = '28 -16 0';
	}
	else if (ad_expl_type == G->AID_LAVA_NAILS_)
	{
		ad_expl_vec = glm::vec3 (28.0f, -16.0f, 0.0f);
	}
	// ad_expl_vec_y = ad_expl_vec_y + (ad_crandom() * 8);
	t0 = qc::ad_crandom () * 8.0f;
	ad_expl_vec.y = ad_expl_vec.y + t0;
	// ad_expl_vec_z = ad_expl_vec_z + ad_expl_high + (ad_crandom() * 8);
	t0 = ad_expl_vec.z + ad_expl_high;
	t3 = qc::ad_crandom () * 8.0f;
	ad_expl_vec.z = t0 + t3;
	// ad_expl_org = self.origin + ad_attack_vector(ad_expl_vec);
	v0 = self->origin;
	ad_expl_org = v0 + qc::ad_attack_vector (ad_expl_vec);
	// if (ad_expl_size == 1) ad_expl_wav = "mammoth/explode_major.wav";
	if (ad_expl_size == 1.0f)
	{
		ad_expl_wav = qstr::mammoth_explode_major_wav.id ();
		// else ad_expl_wav = "mammoth/explode_minor.wav";
	}
	else
	{
		ad_expl_wav = qstr::mammoth_explode_minor_wav.id ();
		// if (ad_expl_silent) ad_expl_wav = "";
	}
	if (ad_expl_silent != 0.0f)
	{
		ad_expl_wav = qstr::empty.id ();
	}
	// if (ad_expl_size == 1) {
	if (ad_expl_size == 1.0f)
	{
		// ad_SpawnExplosion(ad_EXPLODE_BIG, ad_expl_org, ad_expl_wav);
		qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, ad_expl_org, Str (ad_expl_wav));
		// ad_SpawnProjectileSmoke(ad_expl_org, 150, 50, 150);
		qc::ad_SpawnProjectileSmoke (ad_expl_org, 150.0f, 50.0f, 150.0f);
		// if (random() < 0.7)
		t0 = qbi::random () < 0.699999988f;
		if (!QI (t0))
		{
			return;
		}
		// ad_particle_dust(ad_expl_org, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = qbi::random () * 10.0f;
		qc::ad_particle_dust (self, ad_expl_org, 10.0f + t0, 16.0f, G->TRUE_);
		// };
		return;
	}
	// else ad_SpawnExplosion(ad_EXPLODE_MED, ad_expl_org, ad_expl_wav);
	qc::ad_SpawnExplosion (G->VR_ATT_DAGGER_, ad_expl_org, Str (ad_expl_wav));
	// };
}

// ad/ad_mon_bossmammoth.qc:672
void ad_mammoth_tiltbody (Ent self, float ad_startblock, float ad_endblock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_tiltbody);
	float ad_bodytilt, ad_startperc, ad_endperc;
	glm::vec3 ad_idealvec, ad_idealang;
	// ad_idealvec = ad_SUB_orgEnemyTarget() - self.origin;
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_idealvec = QV (OFS_RETURN) - self->origin;
	// ad_idealang = vectoangles(ad_idealvec);
	ad_idealang = bi::vectoangles (ad_idealvec);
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
		self.set (&qfields::ad_attack_angle, 360.0f - ad_idealang.x);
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
		self.set (&qfields::ad_attack_angle, 0.0f - ad_idealang.x);
		// self.finalangle = '0 0 0';
	}
	self.set (&qfields::finalangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.finalangle_y = ad_idealang_y;
	QSETF (self, fld::finalangle_y, 597468, ad_idealang.y);
	// makevectors (self.finalangle);
	bi::makevectors (self->finalangle);
	// ad_startperc = 1 / (ad_startblock + 1);
	ad_startperc = 1.0f / (ad_startblock + 1.0f);
	// ad_endperc = 1 / (ad_MM_ANIMBLOCK - ad_endblock);
	ad_endperc = 1.0f / (G->VR_MELEE_JUMP_ - ad_endblock);
	// if (self.ad_walkframe < ad_startblock) {
	if (self->ad_walkframe < ad_startblock)
	{
		// ad_bodytilt = (self.ad_walkframe + 1) * ad_startperc;
		ad_bodytilt = (self->ad_walkframe + 1.0f) * ad_startperc;
		// self.finalangle_x = ad_bodytilt * self.ad_attack_angle;
		QSETF (self, fld::finalangle, 597484, ad_bodytilt * self->ad_attack_angle);
		// else if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.finalangle_x = 0;
	}
	else if (self->ad_walkframe >= G->VR_MELEE_JUMP_)
	{
		QSETF (self, fld::finalangle, 597490, 0.0f);
		// else if (self.ad_walkframe > ad_endblock) {
	}
	else if (self->ad_walkframe > ad_endblock)
	{
		// ad_bodytilt = (ad_MM_ANIMBLOCK - self.ad_walkframe) * ad_endperc;
		ad_bodytilt = (G->VR_MELEE_JUMP_ - self->ad_walkframe) * ad_endperc;
		// self.finalangle_x = ad_bodytilt * self.ad_attack_angle;
		QSETF (self, fld::finalangle, 597501, ad_bodytilt * self->ad_attack_angle);
		// else self.finalangle_x = -self.ad_attack_angle;
	}
	else
	{
		QSETF (self, fld::finalangle, 597506, 0.0f - self->ad_attack_angle);
		// self.ideal_yaw = self.finalangle_y;
	}
	self.set (&qfields::ideal_yaw, self->finalangle.y);
	// ChangeYaw ();
	bi::ChangeYaw ();
	// self.angles = self.finalangle;
	self.set (&qfields::angles, self->finalangle);
	// self.fixangle = ad_TRUE;
	self.set (&qfields::fixangle, G->TRUE_);
	// };
}

// ad/ad_mon_bossmammoth.qc:737
float ad_mammoth_CheckTether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_CheckTether);
	float ad_currentdist;
	int t0;
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen (self->origin - E (self->ad_movelast)->origin);
	// if (ad_currentdist < self.ad_tetherrange) return ad_FALSE;
	if (ad_currentdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(ad_SUB_entEnemyTarget()) )
	t0 = QI (qc::ad_infront (self, self->ad_movelast));
	if (QF (t0) != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (self, Ent (QI (qc::ad_SUB_entEnemyTarget (self).bits ())));
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossmammoth.qc:756
void ad_mammothCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothCheckAttack);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 ad_armorg, ad_eorg, v0;
	// if (ad_mammoth_WaveCheck() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_mammoth_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET) {
	if (E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_TRUE);
	}
	F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (self).bits ();
	F (OFS_PARM1) = G->TRUE_;
	QCPP_CALL (597560, 2, qct::ad_range_distance);
	self.set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (ad_HazardProjectile_CheckLimit(self, self.ad_proj_attqty_z)) {
	t0 = qc::ad_HazardProjectile_CheckLimit (G->self, self->ad_proj_attqty.z) != 0.0f;
	if (QI (t0))
	{
		// if (self.ad_enemydist < ad_MONAI_MELEEMAMMOTH) {
		if (self->ad_enemydist < G->QVR_VRBITS0_MAINHAND_RELOADING_)
		{
			// self.ad_attack_state = ad_AS_MELEE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// self.ad_attack_sidedeny = ad_FALSE;
	}
	self.set (&qfields::ad_attack_sidedeny, 0.0f);
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_eorg = self.enemy.origin + self.enemy.view_ofs;
		v0 = E (self->enemy)->origin;
		ad_eorg = v0 + E (self->enemy)->view_ofs;
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// if (self.style == ad_MM_PHASE3) ad_armorg = self.origin + ad_attack_vector('30 24 46');
		if (self->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			v0 = self->origin;
			ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, 24.0f, 46.0f));
			// else ad_armorg = self.origin + ad_attack_vector('30 38 46');
		}
		else
		{
			v0 = self->origin;
			ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, 38.0f, 46.0f));
			// traceline (ad_armorg, ad_eorg, ad_TRUE, self);
		}
		bi::traceline (ad_armorg, ad_eorg, G->TRUE_, G->self);
		// if (trace_fraction == 1) ad_enemy_vis = ad_TRUE;
		if (G->trace_fraction == 1.0f)
		{
			G->ad_enemy_vis = G->TRUE_;
			// else {
			// if (self.style == ad_MM_PHASE3) ad_armorg = self.origin + ad_attack_vector('30 -24 46');
		}
		else
		{
			if (self->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				v0 = self->origin;
				ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, -24.0f, 46.0f));
				// else ad_armorg = self.origin + ad_attack_vector('30 -38 46');
			}
			else
			{
				v0 = self->origin;
				ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, -38.0f, 46.0f));
				// traceline (ad_armorg, ad_eorg, ad_TRUE, self);
			}
			bi::traceline (ad_armorg, ad_eorg, G->TRUE_, G->self);
			// if (trace_fraction == 1) ad_enemy_vis = ad_TRUE;
			if (G->trace_fraction == 1.0f)
			{
				G->ad_enemy_vis = G->TRUE_;
			}
			// if (ad_enemy_vis) self.ad_attack_sidedeny = ad_TRUE;
		}
		if (G->ad_enemy_vis != 0.0f)
		{
			self.set (&qfields::ad_attack_sidedeny, G->TRUE_);
		}
		// if (self.ad_attack_finished < time && ad_enemy_vis) {
	}
	if ((self->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		// if (ad_mammoth_CheckTether() || self.ad_enemydist < ad_MONAI_RANGEMAMMOTH) {
		t0 = qc::ad_mammoth_CheckTether (self);
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			t1 = QI (self->ad_enemydist < G->VR_TRAILER_CLEAN_RADIUS_);
		}
		if (t0 || QF (t1))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// if (ad_mammoth_CheckTether()) return;
	}
	t0 = qc::ad_mammoth_CheckTether (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_bossmammoth.qc:844
void ad_mammoth_laser (Ent self, glm::vec3 ad_offset, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_laser);
	float ad_sideoff;
	int t0, t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_offset);
	// if (ad_side < 0) {
	if (ad_side < 0.0f)
	{
		// if (self.ad_attack_offset_x <= 0) {
		if (self->ad_attack_offset.x <= 0.0f)
		{
			// ad_sideoff = ad_side * (3 + random() + random());
			t0 = QI (3.0f + qbi::random ());
			t0 = QI (QF (t0) + qbi::random ());
			ad_sideoff = ad_side * QF (t0);
			// self.ad_attack_offset_x = ad_sideoff;
			QSETF (self, fld::ad_attack_offset_x, 597697, ad_sideoff);
			// else ad_sideoff = self.ad_attack_offset_x;
		}
		else
		{
			ad_sideoff = self->ad_attack_offset.x;
			// else {
			// if (self.ad_attack_offset_y <= 0) {
		}
	}
	else if (self->ad_attack_offset.y <= 0.0f)
	{
		// ad_sideoff = ad_side * (3 + random() + random());
		t0 = QI (3.0f + qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		ad_sideoff = ad_side * QF (t0);
		// self.ad_attack_offset_y = ad_sideoff;
		QSETF (self, fld::ad_attack_offset_y, 597710, ad_sideoff);
		// else ad_sideoff = self.ad_attack_offset_y;
	}
	else
	{
		ad_sideoff = self->ad_attack_offset.y;
		// ad_dir = ad_SUB_orgEnemyTarget() + (v_up * 12) + (v_right * ad_sideoff);
	}
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = (QV (OFS_RETURN) + (G->v_up * 12.0f)) + (G->v_right * ad_sideoff);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHLAZ + (ad_skill * ad_SPEED_MAMMOTHLAZSKILL);
	t1 = QCPP_ADDRESS (self, fld::ad_attack_speed, 597724);
	QCPP_STOREP (t1, QI (G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_)));
	// if (self.ad_attack_rage) {
	if (self->ad_attack_rage != 0.0f)
	{
		// if (ad_skill <= ad_SKILL_HARD || self.state == ad_MM_ATTACKLASER1)
		t0 = QI (G->ad_skill <= G->VR_ATT_DAGGER_);
		if (!t0)
		{
			t1 = QI (self->state == G->VR_MELEE_JUMP_);
		}
		if (QF (t0) || QF (t1))
		{
			// self.ad_attack_sidestep = self.ad_walkframe;
			self.set (&qfields::ad_attack_sidestep, self->ad_walkframe);
		}
		// if (self.ad_walkframe == self.ad_attack_sidestep)
		if (self->ad_walkframe == self->ad_attack_sidestep)
		{
			// self.ad_attack_track = ad_SUB_Tracking(ad_SUB_orgEnemyTarget(), ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
			v0 = qc::ad_SUB_orgEnemyTarget (self);
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN, qc::ad_SUB_Tracking (self, v0, ad_offset, Ent (QI (F (OFS_RETURN))), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
			// else
			// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
		}
		else
		{
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN,
			       qc::ad_SUB_Tracking (self, self->ad_attack_track, ad_offset, Ent (QI (F (OFS_RETURN))), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
			// ad_vec = normalize(self.ad_attack_track - ad_org);
		}
		ad_vec = qbi::normalize (self->ad_attack_track - ad_org);
	}
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_vec, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossmammoth.qc:917
void ad_mammoth_rocket (Ent self, glm::vec3 ad_offset, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_rocket);
	float ad_sideoff;
	int t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "mammoth/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::mammoth_rocket_fire_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHROCK + (ad_skill * ad_SPEED_MAMMOTHROCKSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_DGQFB + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_offset);
	// if (ad_side < 0) {
	if (ad_side < 0.0f)
	{
		// if (self.ad_attack_offset_x <= 0) {
		if (self->ad_attack_offset.x <= 0.0f)
		{
			// ad_sideoff = ad_side * (3 + random() + random());
			t0 = QI (3.0f + qbi::random ());
			t0 = QI (QF (t0) + qbi::random ());
			ad_sideoff = ad_side * QF (t0);
			// self.ad_attack_offset_x = ad_sideoff;
			QSETF (self, fld::ad_attack_offset_x, 597808, ad_sideoff);
			// else ad_sideoff = self.ad_attack_offset_x;
		}
		else
		{
			ad_sideoff = self->ad_attack_offset.x;
			// else {
			// if (self.ad_attack_offset_y <= 0) {
		}
	}
	else if (self->ad_attack_offset.y <= 0.0f)
	{
		// ad_sideoff = ad_side * (3 + random() + random());
		t0 = QI (3.0f + qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		ad_sideoff = ad_side * QF (t0);
		// self.ad_attack_offset_y = ad_sideoff;
		QSETF (self, fld::ad_attack_offset_y, 597821, ad_sideoff);
		// else ad_sideoff = self.ad_attack_offset_y;
	}
	else
	{
		ad_sideoff = self->ad_attack_offset.y;
		// ad_dir = ad_SUB_orgEnemyTarget() + (v_right * ad_sideoff);
	}
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) + (G->v_right * ad_sideoff);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_MAMMOTH, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_vec, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_MAMMOTH, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossmammoth.qc:959
void ad_mammoth_grenade (Ent self, glm::vec3 ad_offset, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_grenade);
	float ad_enemy_vlen, ad_targetang;
	int t3;
	glm::vec3 ad_org, ad_eorg, ad_torg, ad_ang, ad_dir, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/grenade.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_PLAYGRENADE + (ad_crandom()*32);
	t3 = QI (qc::ad_crandom () * 32.0f);
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + QF (t3));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_offset);
	// ad_eorg = ad_SUB_orgEnemyTarget();
	ad_eorg = qc::ad_SUB_orgEnemyTarget (self);
	// ad_enemy_vlen = vlen(ad_eorg - self.origin);
	ad_enemy_vlen = qbi::vlen (ad_eorg - self->origin);
	// ad_torg = self.origin + (v_forward * ad_enemy_vlen);
	ad_torg = self->origin + (G->v_forward * ad_enemy_vlen);
	// ad_torg_z = ad_eorg_z + (ad_crandom()*16);
	t3 = QI (qc::ad_crandom () * 16.0f);
	ad_torg.z = ad_eorg.z + QF (t3);
	// ad_torg = ad_torg + (v_right * (ad_side * 8));
	ad_torg = ad_torg + (G->v_right * (ad_side * 8.0f));
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, self.ad_attack_speed);
	ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, ad_torg, self->ad_attack_speed);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = bi::vectoangles (ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * self->ad_attack_speed;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_GLMON);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_GLMON);
	// };
}

// ad/ad_mon_bossmammoth.qc:1002
void ad_mammoth_coreattack (Ent self, glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_coreattack);
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_offset);
	// ad_dir = ad_SUB_orgEnemyTarget();
	ad_dir = qc::ad_SUB_orgEnemyTarget (self);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_MAMMOTHLAZ + (ad_skill * ad_SPEED_MAMMOTHLAZSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// if (ad_skill >= ad_SKILL_HARD) {
	if (G->ad_skill >= G->VR_ATT_DAGGER_)
	{
		// if (ad_skill <= ad_SKILL_HARD) self.ad_attack_sidestep = self.ad_walkframe;
		if (G->ad_skill <= G->VR_ATT_DAGGER_)
		{
			self.set (&qfields::ad_attack_sidestep, self->ad_walkframe);
		}
		// if (self.ad_walkframe == self.ad_attack_sidestep)
		if (self->ad_walkframe == self->ad_attack_sidestep)
		{
			// self.ad_attack_track = ad_SUB_Tracking(ad_SUB_orgEnemyTarget(), ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
			v0 = qc::ad_SUB_orgEnemyTarget (self);
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN, qc::ad_SUB_Tracking (self, v0, ad_offset, Ent (QI (F (OFS_RETURN))), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
			// else
			// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_offset, ad_SUB_entEnemyTarget(), self.ad_attack_speed);
		}
		else
		{
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN,
			       qc::ad_SUB_Tracking (self, self->ad_attack_track, ad_offset, Ent (QI (F (OFS_RETURN))), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
			// ad_vec = normalize(self.ad_attack_track - ad_org);
		}
		ad_vec = qbi::normalize (self->ad_attack_track - ad_org);
	}
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_RICLASER, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_vec, G->ad_CT_PROJ_RICLASER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossmammoth.qc:1040
void ad_mammoth_jetdump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_jetdump);
	float ad_targetang;
	int t3;
	glm::vec3 ad_org, ad_torg, ad_dir, ad_ang, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector('0 0 -24');
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (glm::vec3 (0.0f, 0.0f, -24.0f));
	// ad_torg = ad_SUB_orgEnemyTarget();
	ad_torg = qc::ad_SUB_orgEnemyTarget (self);
	// ad_torg_x = ad_torg_x + (ad_crandom() * 64);
	t3 = QI (qc::ad_crandom () * 64.0f);
	ad_torg.x = ad_torg.x + QF (t3);
	// ad_torg_y = ad_torg_y + (ad_crandom() * 64);
	t3 = QI (qc::ad_crandom () * 64.0f);
	ad_torg.y = ad_torg.y + QF (t3);
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, ad_org, ad_torg, ad_SPEED_FLAME);
	ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, ad_org, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = bi::vectoangles (ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = ( (v_forward * (1 + random()*0.5)) + (v_right * (ad_crandom()*0.1)) ) * ad_SPEED_FLAME;
	t3 = QI (qbi::random () * 0.5f);
	v0 = G->v_forward * (1.0f + QF (t3));
	t3 = QI (qc::ad_crandom () * 0.100000001f);
	ad_dir = (v0 + (G->v_right * QF (t3))) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_Launch_Flame (self, ad_org, ad_dir, ad_FLAME_RED, -1, -1, ad_SPEED_FLAME);
	qc::ad_Launch_Flame (self, ad_org, ad_dir, G->cVR_OffHand, -1.0f, -1.0f, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_bossmammoth.qc:1070
void ad_mammoth_jetexplosion (Ent self, float ad_fireqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_jetexplosion);
	float ad_targetang, ad_fire_loop, ad_fire_time, t3;
	glm::vec3 ad_torg, ad_dir, ad_ang, v0;
	// if (ad_fireqty <= 0) return;
	if (ad_fireqty <= 0.0f)
	{
		return;
	}
	// ad_fire_loop = ad_fireqty;
	ad_fire_loop = ad_fireqty;
	// while (ad_fire_loop > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_fire_loop > 0.0f))
			break;
		// ad_fire_loop = ad_fire_loop - 1;
		ad_fire_loop = ad_fire_loop - 1.0f;
		// ad_ang = '0 0 0';
		ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
		// ad_ang_y = rint(random()*360);
		ad_ang.y = qbi::rint (qbi::random () * 360.0f);
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_torg = self.origin + (v_forward * (10 + (random() * 10)));
		v0 = self->origin;
		t3 = qbi::random () * 10.0f;
		ad_torg = v0 + (G->v_forward * (10.0f + t3));
		// ad_torg_z = ad_torg_z + (random() * 16);
		t3 = qbi::random () * 16.0f;
		ad_torg.z = ad_torg.z + t3;
		// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_FLAME);
		ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_ang = vectoangles(ad_torg - self.origin);
		ad_ang = bi::vectoangles (ad_torg - self->origin);
		// ad_ang_x = -ad_targetang; // Negative = upwards angle
		ad_ang.x = 0.0f - ad_targetang;
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_dir = ( (v_forward * (0.5 + random() * 0.5)) ) * ad_SPEED_FLAME;
		t3 = qbi::random () * 0.5f;
		ad_dir = (G->v_forward * (0.5f + t3)) * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_fire_time = 8 + (random()*8);
		t3 = qbi::random () * 8.0f;
		ad_fire_time = 8.0f + t3;
		// ad_Launch_Flame (self, self.origin, ad_dir, ad_FLAME_RED, -1, ad_fire_time, ad_SPEED_FLAME);
		qc::ad_Launch_Flame (self, self->origin, ad_dir, G->cVR_OffHand, -1.0f, ad_fire_time, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// }
	// };
}

// ad/ad_mon_bossmammoth.qc:1104
void ad_mammoth_firewreck (Ent self, float ad_fireqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_firewreck);
	float ad_fire_loop, ad_fire_time, t0;
	glm::vec3 ad_org, v0, v1;
	// ad_fire_loop = ad_fireqty;
	ad_fire_loop = ad_fireqty;
	// while (ad_fire_loop > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_fire_loop > 0.0f))
			break;
		// ad_fire_loop = ad_fire_loop - 1;
		ad_fire_loop = ad_fire_loop - 1.0f;
		// ad_org = self.origin + ('24 24 0' * ad_crandom()) + ('0 0 8' * random());
		v0 = self->origin;
		v1 = glm::vec3 (24.0f, 24.0f, 0.0f) * qc::ad_crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 0.0f, 8.0f) * qbi::random ();
		ad_org = v0 + v1;
		// ad_fire_time = 16 + (random()*8);
		t0 = qbi::random () * 8.0f;
		ad_fire_time = 16.0f + t0;
		// ad_Launch_Flame (self, ad_org, '0 0 0', ad_FLAME_RED, -1, ad_fire_time, 0);
		qc::ad_Launch_Flame (self, ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand, -1.0f, ad_fire_time, 0.0f);
	}
	// }
	// };
}

// ad/ad_mon_bossmammoth.qc:1124
void ad_mammoth_fireprojectile (Ent self, float ad_proj_type, glm::vec3 ad_body_offset, float ad_robotside)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_fireprojectile);
	glm::vec3 ad_bodyorg;
	// if (ad_proj_type == ad_MM_PROJGREN) ad_bodyorg = ad_body_offset;
	if (ad_proj_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ad_bodyorg = ad_body_offset;
		// else ad_bodyorg = ad_mathlib_vectorotateY(ad_body_offset, self.ad_attack_angle);
	}
	else
	{
		ad_bodyorg = qc::ad_mathlib_vectorotateY (ad_body_offset, self->ad_attack_angle);
		// if (ad_proj_type == ad_MM_PROJLASER) ad_mammoth_laser(ad_bodyorg, ad_robotside);
	}
	if (ad_proj_type == G->TRUE_)
	{
		qc::ad_mammoth_laser (self, ad_bodyorg, ad_robotside);
		// };
		return;
	}
	// else if (ad_proj_type == ad_MM_PROJROCK) ad_mammoth_rocket(ad_bodyorg, ad_robotside);
	if (ad_proj_type == G->VR_ATT_DAGGER_)
	{
		qc::ad_mammoth_rocket (self, ad_bodyorg, ad_robotside);
		// };
		return;
	}
	// else if (ad_proj_type == ad_MM_PROJGREN) ad_mammoth_grenade(ad_bodyorg, ad_robotside);
	if (ad_proj_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_mammoth_grenade (self, ad_bodyorg, ad_robotside);
		// };
		return;
	}
	// else if (ad_proj_type == ad_MM_PROJCORE) ad_mammoth_coreattack(ad_bodyorg);
	if (ad_proj_type == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_mammoth_coreattack (self, ad_bodyorg);
	}
	// };
}

// ad/ad_mon_bossmammoth.qc:1147
void ad_mammoth_frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_frame);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.style != ad_MM_PHASE4) {
	if (E (G->self)->style != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (self.health < 1) return;
		if (E (G->self)->health < 1.0f)
		{
			return;
		}
		// ad_mammoth_jeteffects(self.ad_walkframe, 0.25);
		qc::ad_mammoth_jeteffects (game::self (), E (G->self)->ad_walkframe, 0.25f);
		// if (self.ad_waitmin3 < time) {
		if (E (G->self)->ad_waitmin3 < G->time)
		{
			// self.ad_waitmin3 = time + 1.3;
			game::self ().set (&qfields::ad_waitmin3, G->time + 1.29999995f);
			// sound (self, ad_CHAN_AUTO, "mammoth/idledrone2.wav", self.volume, ad_ATTN_NORM);
			qc::sound (G->self, G->cVR_OffHand, qstr::mammoth_idledrone2_wav, E (G->self)->volume, G->TRUE_);
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 598161);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_mammoth_frame;
	game::self ().set (&qfields::think, G->ad_mammoth_frame);
	// if (ad_mammoth_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F (OFS_RETURN) = qc::ad_mammoth_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.state == ad_MM_STAND || self.state == ad_MM_WALK || self.state == ad_MM_RUN) {
	t0 = E (G->self)->state == G->AID_LAVA_NAILS_;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->state == G->MOVETYPE_BOUNCE_);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->state == G->IID_WETSUIT_);
	}
	if (t0 || QF (t1))
	{
		// if (self.ad_walkframe == 5 || self.ad_walkframe == 8 || self.ad_walkframe == 12)
		t0 = E (G->self)->ad_walkframe == 5.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 8.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 12.0f);
		}
		if (t0 || QF (t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
		}
		// if (self.style == ad_MM_PHASE1) self.frame = $runA1 + self.ad_walkframe;
		if (E (G->self)->style == G->TRUE_)
		{
			game::self ().set (&qfields::frame, 111.0f + E (G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE2) self.frame = $runB1 + self.ad_walkframe;
		}
		else if (E (G->self)->style == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::frame, 221.0f + E (G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE3) self.frame = ($runC1 + self.ad_walkframe) - $blank2;
		}
		else if (E (G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			game::self ().set (&qfields::frame, (277.0f + E (G->self)->ad_walkframe) - 256.0f);
			// else dprint("\b[MAMMOTH]\b Movement phase not detected!\n");
		}
		else
		{
			bi::dprint (qstr::movement_phase_not_detected_nl);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598229);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
	}
	// if (self.state == ad_MM_STAND) {
	if (E (G->self)->state == G->AID_LAVA_NAILS_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_FLY;
		game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
		t0 = E (G->self)->velocity.x == 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->velocity.y == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// if (self.ad_attack_timer < time) {
			if (E (G->self)->ad_attack_timer < G->time)
			{
				// self.ad_attack_timer = time + 1;
				game::self ().set (&qfields::ad_attack_timer, G->time + 1.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E (G->self)->lip < 1.0f)
				{
					game::self ().set (&qfields::lip, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					game::self ().set (&qfields::lip, -1.0f);
					// self.velocity_z = 4 * self.lip;
				}
				t1 = QCPP_ADDRESS (G->self, fld::velocity_z, 598261);
				QCPP_STOREP (t1, QI (4.0f * E (G->self)->lip));
			}
			// else {
			// self.velocity = self.velocity * self.ad_velocityfriction;
		}
		else
		{
			v0 = E (G->self)->velocity * E (G->self)->ad_velocityfriction;
			game::self ().set (&qfields::velocity, v0);
			// if (self.velocity_x > -5 && self.velocity_x < 5) self.velocity_x = 0;
			t0 = E (G->self)->velocity.x > -5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.x < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (G->self, fld::velocity, 598276, 0.0f);
			}
			// if (self.velocity_y > -5 && self.velocity_y < 5) self.velocity_y = 0;
			t0 = E (G->self)->velocity.y > -5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.y < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (G->self, fld::velocity_y, 598285, 0.0f);
			}
			// if (self.velocity_z > -5 && self.velocity_z < 5) self.velocity_z = 0;
			t0 = E (G->self)->velocity.z > -5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.z < 5.0f);
			}
			if (t0 && QF (t1))
			{
				QSETF (G->self, fld::velocity_z, 598294, 0.0f);
			}
			// self.ad_attack_finished = time + 0.3;
			t1 = QCPP_ADDRESS (G->self, fld::ad_attack_finished, 598297);
			QCPP_STOREP (t1, QI (G->time + 0.300000012f));
			// if (ad_mammoth_FindTarget ()) ad_FoundTarget();
		}
		t0 = qc::ad_mammoth_FindTarget (game::self ()) != 0.0f;
		if (QI (t0))
		{
			qc::ad_FoundTarget (game::self ());
		}
		// else {
		// self.solid = ad_SOLID_SLIDEBOX;
	}
	else
	{
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if (self.state == ad_MM_WALK || self.state == ad_MM_RUN) {
	}
	t0 = E (G->self)->state == G->MOVETYPE_BOUNCE_;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->state == G->IID_WETSUIT_);
	}
	if (t0 || QF (t1))
	{
		// if (self.state == ad_MM_WALK) {
		if (E (G->self)->state == G->MOVETYPE_BOUNCE_)
		{
			// if (ad_mammoth_CheckTether()) { ad_ai_walk(0); ad_ai_face(); }
			t0 = qc::ad_mammoth_CheckTether (game::self ()) != 0.0f;
			if (QI (t0))
			{
				qc::ad_ai_walk (0.0f);
				qc::ad_ai_face (game::self ());
				// else ad_ai_walk(6);
			}
			else
			{
				qc::ad_ai_walk (6.0f);
				// else {
				// if (ad_mammoth_CheckTether()) { ad_ai_run(0); ad_ai_face(); }
			}
		}
		else
		{
			t0 = qc::ad_mammoth_CheckTether (game::self ()) != 0.0f;
			if (QI (t0))
			{
				qc::ad_ai_run (0.0f);
				qc::ad_ai_face (game::self ());
				// else ad_ai_run(6);
			}
			else
			{
				qc::ad_ai_run (6.0f);
				// else if (self.state == ad_MM_PHASE1_2) {
			}
		}
	}
	else if (E (G->self)->state == G->IID_ANTIGRAV_)
	{
		// if (self.ad_walkframe == 5 || self.ad_walkframe == 7 || self.ad_walkframe == 10)
		t0 = E (G->self)->ad_walkframe == 5.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 7.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 10.0f);
		}
		if (t0 || QF (t1))
		{
			// ad_mammoth_frontlight(ad_TRUE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->TRUE_, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 0)
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 0:
				// sound (self, ad_CHAN_BODY, "mammoth/arms_start.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_arms_start_wav, 1.0f, G->TRUE_);
				// else if (self.ad_walkframe == 14) ad_mammoth_frontlight(ad_TRUE, ad_TRUE);
				break;
			case 14:
				qc::ad_mammoth_frontlight (game::self (), G->TRUE_, G->TRUE_);
				// else if (self.ad_walkframe == 15)
				break;
			case 15:
				// sound (self, ad_CHAN_BODY, "mammoth/arms_finish.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_arms_finish_wav, 1.0f, G->TRUE_);
				break;
		}
		// ad_ai_face();
		qc::ad_ai_face (game::self ());
		// self.frame = $switch1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 141.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598390);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.state = ad_MM_RUN;
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
			// self.style = ad_MM_PHASE2;
			game::self ().set (&qfields::style, G->VR_ATT_DAGGER_);
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// ad_mammoth_shieldoff();  // Default resistance
			qc::ad_mammoth_shieldoff (game::self ());
			// ad_mammothshield_disable(); // Disable blue shield
			qc::ad_mammothshield_disable (game::self ());
		}
		// else if (self.state == ad_MM_PHASE2_3) {
	}
	else if (E (G->self)->state == G->IID_EARTHQUAKE_)
	{
		// ad_ai_face();
		qc::ad_ai_face (game::self ());
		// if (random() < 0.5) ad_mammoth_lightning('0 0 32');
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_mammoth_lightning (game::self (), glm::vec3 (0.0f, 0.0f, 32.0f));
		}
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// if (self.ad_walkframe == 0) {
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 0:
				// self.ad_gibdir = ad_MON_GIBFOUNTAIN;
				game::self ().set (&qfields::ad_gibdir, G->CONTENT_WATER_);
				// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 40, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->TRUE_, 40.0f, 0.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 52, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->VR_ATT_DAGGER_, 52.0f, 1.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 1) {
				break;
			case 1:
				// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 48, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->TRUE_, 48.0f, 1.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 24, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 24.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 2) {
				break;
			case 2:
				// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 40, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->VR_ATT_DAGGER_, 40.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 3) {
				break;
			case 3:
				// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 48, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->VR_ATT_DAGGER_, 48.0f, 1.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 24, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 24.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 4) {
				break;
			case 4:
				// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 48, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 48.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 5) {
				break;
			case 5:
				// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 64, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 64.0f, 1.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 32, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 32.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 6) {
				break;
			case 6:
				// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 48, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 48.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 7) {
				break;
			case 7:
				// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 40, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->VR_ATT_DAGGER_, 40.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 8) {
				break;
			case 8:
				// ad_mammoth_genericgibs(3);
				qc::ad_mammoth_genericgibs (game::self (), 3.0f);
				// ad_mammoth_explosions(ad_MM_EXPL_RIGHT, 48, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->VR_ATT_DAGGER_, 48.0f, 1.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 32, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 32.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 9) {
				break;
			case 9:
				// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 40, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->TRUE_, 40.0f, 0.0f, G->cVR_OffHand);
				// else if (self.ad_walkframe == 10) {
				break;
			case 10:
				// ad_mammoth_genericgibs(6);
				qc::ad_mammoth_genericgibs (game::self (), 6.0f);
				// ad_mammoth_uniquegibs();
				qc::ad_mammoth_uniquegibs (game::self ());
				// ad_mammoth_explosions(ad_MM_EXPL_LEFT, 50, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->TRUE_, 50.0f, 1.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 48, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 48.0f, 0.0f, G->cVR_OffHand);
				// setmodel(self, self.ad_mdl2);     // SWITCH model
				bi::setmodel (G->self, E (G->self)->ad_mdl2);
				// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
				bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
				// ad_mammoth_jetexplosion(self.ad_attack_expflame*0.5);
				qc::ad_mammoth_jetexplosion (game::self (), E (G->self)->ad_attack_expflame * 0.5f);
				// else if (self.ad_walkframe == 11) {
				break;
			case 11:
				// ad_mammothshield_finished();
				qc::ad_mammothshield_finished (game::self ());
				// ad_mammoth_genericgibs(3);
				qc::ad_mammoth_genericgibs (game::self (), 3.0f);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 72, 0, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 72.0f, 0.0f, G->cVR_OffHand);
				// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 48, 1, ad_FALSE);
				qc::ad_mammoth_explosions (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
				break;
		}
		// if (self.ad_walkframe >= 10)
		if (E (G->self)->ad_walkframe >= 10.0f)
		{
			// self.frame = ($swapB1 + self.ad_walkframe) - $blank2;
			game::self ().set (&qfields::frame, (257.0f + E (G->self)->ad_walkframe) - 256.0f);
			// else self.frame = $swapA1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 241.0f + E (G->self)->ad_walkframe);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598592);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.state = ad_MM_RUN;
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
			// self.style = ad_MM_PHASE3;
			game::self ().set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self.ad_walkframe = 0;
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// ad_mammoth_shieldoff(); // Phase 3 resistance setup
			qc::ad_mammoth_shieldoff (game::self ());
		}
		// else if (self.state == ad_MM_ATTACKDUMP) {
	}
	else if (E (G->self)->state == G->VR_GRAB_AMMO_POUCH_)
	{
		// if (self.style != ad_MM_PHASE3) {
		if (E (G->self)->style != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (self.ad_walkframe == 5  || self.ad_walkframe == 7 ||
			t0 = E (G->self)->ad_walkframe == 5.0f;
			if (!QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe == 7.0f);
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				// self.ad_walkframe == 9 || self.ad_walkframe == 11) {
				t1 = QI (E (G->self)->ad_walkframe == 9.0f);
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe == 11.0f);
			}
			if (t0 || QF (t1))
			{
				// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
				qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
			}
			// ad_ai_face();
		}
		qc::ad_ai_face (game::self ());
		// if (self.ad_walkframe == 0) {
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			// sound (self, ad_CHAN_BODY, "mammoth/flame_attack.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_flame_attack_wav, 1.0f, G->TRUE_);
			// else if (self.ad_walkframe >= 3 && self.ad_walkframe <= 16) {
		}
		else
		{
			t0 = E (G->self)->ad_walkframe >= 3.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe <= 16.0f);
			}
			if (t0 && QF (t1))
			{
				// if (self.ad_walkframe < 16)
				if (E (G->self)->ad_walkframe < 16.0f)
				{
					// sound (self, ad_CHAN_WEAPON, "mammoth/flame_fire.wav", 1, ad_ATTN_NORM);
					qc::sound (G->self, G->TRUE_, qstr::mammoth_flame_fire_wav, 1.0f, G->TRUE_);
					// else
					// sound (self, ad_CHAN_WEAPON, "mammoth/flame_explode.wav", 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound (G->self, G->TRUE_, qstr::mammoth_flame_explode_wav, 1.0f, G->TRUE_);
					// ad_mammoth_jetdump();
				}
				qc::ad_mammoth_jetdump (game::self ());
			}
			// if (self.style == ad_MM_PHASE1) self.frame = $dumpA1 + self.ad_walkframe;
		}
		if (E (G->self)->style == G->TRUE_)
		{
			game::self ().set (&qfields::frame, 91.0f + E (G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE2) self.frame = $dumpB1 + self.ad_walkframe;
		}
		else if (E (G->self)->style == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::frame, 161.0f + E (G->self)->ad_walkframe);
			// else self.frame = ($dumpC1 + self.ad_walkframe) - $blank2;
		}
		else
		{
			game::self ().set (&qfields::frame, (327.0f + E (G->self)->ad_walkframe) - 256.0f);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598687);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKLASER1) {
	}
	else if (E (G->self)->state == G->VR_MELEE_JUMP_)
	{
		// if (self.ad_walkframe == 4  || self.ad_walkframe == 7 ||
		t0 = E (G->self)->ad_walkframe == 4.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 7.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			// self.ad_walkframe == 12 || self.ad_walkframe == 15)
			t1 = QI (E (G->self)->ad_walkframe == 12.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 15.0f);
		}
		if (t0 || QF (t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(4, 15);
		qc::ad_mammoth_tiltbody (game::self (), 4.0f, 15.0f);
		// if (ad_skill >= ad_SKILL_HARD) {
		if (G->ad_skill >= G->VR_ATT_DAGGER_)
		{
			// self.ad_attack_rage = ad_TRUE;
			game::self ().set (&qfields::ad_attack_rage, G->TRUE_);
			// self.ad_attack_sidestep = 4;
			game::self ().set (&qfields::ad_attack_sidestep, 4.0f);
			// else self.ad_attack_rage = ad_FALSE;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_rage, 0.0f);
			// if (self.ad_walkframe == 4) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 38 40', 1);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 4:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (30.0f, 38.0f, 40.0f), 1.0f);
				// else if (self.ad_walkframe == 7) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 38 52', 1);
				break;
			case 7:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (30.0f, 38.0f, 52.0f), 1.0f);
				// else if (self.ad_walkframe == 12) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 -38 40', -1);
				break;
			case 12:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (30.0f, -38.0f, 40.0f), -1.0f);
				// else if (self.ad_walkframe == 15) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '30 -38 52', -1);
				break;
			case 15:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (30.0f, -38.0f, 52.0f), -1.0f);
				break;
		}
		// self.frame = $laserA1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 51.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598765);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.angles_x = 0;
			QSETF (G->self, fld::angles, 598770, 0.0f);
			// self.state = ad_MM_RUN;
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKLASER2) {
	}
	else if (E (G->self)->state == G->MGP_POISE_)
	{
		// if (self.ad_walkframe > 6 && self.ad_walkframe < 13)
		t0 = E (G->self)->ad_walkframe > 6.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe < 13.0f);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(6, 15);
		qc::ad_mammoth_tiltbody (game::self (), 6.0f, 15.0f);
		// if (ad_skill >= ad_SKILL_HARD) {
		if (G->ad_skill >= G->VR_ATT_DAGGER_)
		{
			// self.ad_attack_rage = ad_TRUE;
			game::self ().set (&qfields::ad_attack_rage, G->TRUE_);
			// self.ad_attack_sidestep = 7;
			game::self ().set (&qfields::ad_attack_sidestep, 7.0f);
			// else self.ad_attack_rage = ad_FALSE;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_rage, 0.0f);
			// if (self.ad_walkframe == 7) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 52', 1);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 7:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, 38.0f, 52.0f), 1.0f);
				// else if (self.ad_walkframe == 8) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 52', -1);
				break;
			case 8:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, -38.0f, 52.0f), -1.0f);
				// else if (self.ad_walkframe == 9) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 40', 1);
				break;
			case 9:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, 38.0f, 40.0f), 1.0f);
				// else if (self.ad_walkframe == 10) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 40', -1);
				break;
			case 10:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, -38.0f, 40.0f), -1.0f);
				// else if (self.ad_walkframe == 11) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 52', 1);
				break;
			case 11:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, 38.0f, 52.0f), 1.0f);
				// else if (self.ad_walkframe == 12) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 52', -1);
				break;
			case 12:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, -38.0f, 52.0f), -1.0f);
				// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 38 40', 1);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, 38.0f, 40.0f), 1.0f);
				// else if (self.ad_walkframe == 14) ad_mammoth_fireprojectile( ad_MM_PROJLASER, '33 -38 40', -1);
				break;
			case 14:
				qc::ad_mammoth_fireprojectile (game::self (), G->TRUE_, glm::vec3 (33.0f, -38.0f, 40.0f), -1.0f);
				break;
		}
		// self.frame = $laserB1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 71.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598869);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) {
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			// self.angles_x = 0;
			QSETF (G->self, fld::angles, 598874, 0.0f);
			// self.state = ad_MM_RUN;
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKROCK1) {
	}
	else if (E (G->self)->state == G->IID_ROCKETS_)
	{
		// if (self.ad_walkframe == 3  || self.ad_walkframe == 5 ||
		t0 = E (G->self)->ad_walkframe == 3.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 5.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			// self.ad_walkframe == 13 || self.ad_walkframe == 15)
			t1 = QI (E (G->self)->ad_walkframe == 13.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 15.0f);
		}
		if (t0 || QF (t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(3, 15);
		qc::ad_mammoth_tiltbody (game::self (), 3.0f, 15.0f);
		// if (self.ad_walkframe == 2) sound (self, ad_CHAN_WEAPON, "mammoth/rocket_load.wav", 1, ad_ATTN_NORM);
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 2:
				qc::sound (G->self, G->TRUE_, qstr::mammoth_rocket_load_wav, 1.0f, G->TRUE_);
				// else if (self.ad_walkframe == 3) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '28 40 36', 1);
				break;
			case 3:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (28.0f, 40.0f, 36.0f), 1.0f);
				// else if (self.ad_walkframe == 5) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '28 42 54', 1);
				break;
			case 5:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (28.0f, 42.0f, 54.0f), 1.0f);
				// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '28 -40 36', -1);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (28.0f, -40.0f, 36.0f), -1.0f);
				// else if (self.ad_walkframe == 15) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '26 -40 54', -1);
				break;
			case 15:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (26.0f, -40.0f, 54.0f), -1.0f);
				break;
		}
		// self.frame = $rocketA1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 181.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 598950);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKROCK2) {
	}
	else if (E (G->self)->state == G->IID_CELLS_)
	{
		// if (((self.ad_walkframe >= 4  && self.ad_walkframe <= 8) ||
		t0 = E (G->self)->ad_walkframe >= 4.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe <= 8.0f);
		}
		t0 = t0 && QF (t1);
		if (!QI (t0))
		{
			// self.ad_walkframe >= 11) && self.ad_walkframe <= 15)
			t1 = QI (E (G->self)->ad_walkframe >= 11.0f);
		}
		t0 = t0 || QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe <= 15.0f);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
		}
		// ad_mammoth_tiltbody(8, 15);
		qc::ad_mammoth_tiltbody (game::self (), 8.0f, 15.0f);
		// if (self.ad_walkframe == 3) sound (self, ad_CHAN_WEAPON, "mammoth/rocket_load.wav", 1, ad_ATTN_NORM);
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 3:
				qc::sound (G->self, G->TRUE_, qstr::mammoth_rocket_load_wav, 1.0f, G->TRUE_);
				// else if (self.ad_walkframe == 11) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '14 48 56', 1);
				break;
			case 11:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (14.0f, 48.0f, 56.0f), 1.0f);
				// else if (self.ad_walkframe == 12) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '14 -48 56', -1);
				break;
			case 12:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (14.0f, -48.0f, 56.0f), -1.0f);
				// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '20 48 38', 1);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (20.0f, 48.0f, 38.0f), 1.0f);
				// else if (self.ad_walkframe == 14) ad_mammoth_fireprojectile( ad_MM_PROJROCK, '20 -48 38', -1);
				break;
			case 14:
				qc::ad_mammoth_fireprojectile (game::self (), G->VR_ATT_DAGGER_, glm::vec3 (20.0f, -48.0f, 38.0f), -1.0f);
				break;
		}
		// self.frame = $rocketB1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 201.0f + E (G->self)->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 599029);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			game::self ().set (&qfields::state, G->IID_WETSUIT_);
		}
		// else if (self.state == ad_MM_ATTACKCORE1 || self.state == ad_MM_ATTACKCORE2) {
	}
	else
	{
		t0 = E (G->self)->state == G->IID_LAVA_NAILGUN_;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->state == G->IID_LAVA_SUPER_NAILGUN_);
		}
		if (t0 || QF (t1))
		{
			// if (self.ad_walkframe == 0)
			if (E (G->self)->ad_walkframe == 0.0f)
			{
				// sound (self, ad_CHAN_BODY, "mammoth/core_attack.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_core_attack_wav, 1.0f, G->TRUE_);
			}
			// ad_mammoth_tiltbody(5, 25);
			qc::ad_mammoth_tiltbody (game::self (), 5.0f, 25.0f);
			// self.finalangle = '30 0 56';
			game::self ().set (&qfields::finalangle, glm::vec3 (30.0f, 0.0f, 56.0f));
			// if (self.state == ad_MM_ATTACKCORE1) {
			if (E (G->self)->state == G->IID_LAVA_NAILGUN_)
			{
				// self.ad_attack_frame = 8;
				game::self ().set (&qfields::ad_attack_frame, 8.0f);
				// self.ad_attack_count = 12;
				game::self ().set (&qfields::ad_attack_count, 12.0f);
				// self.ad_attack_lifetime = self.ad_attack_frame + self.ad_attack_count;
				t0 = E (G->self)->ad_attack_frame + E (G->self)->ad_attack_count;
				game::self ().set (&qfields::ad_attack_lifetime, t0);
				// self.ad_frame_box = ($coreA1 + self.ad_walkframe) - $blank2;
				game::self ().set (&qfields::ad_frame_box, (297.0f + E (G->self)->ad_walkframe) - 256.0f);
				// else {
				// self.ad_attack_frame = 6;
			}
			else
			{
				game::self ().set (&qfields::ad_attack_frame, 6.0f);
				// self.ad_attack_count = 16;
				game::self ().set (&qfields::ad_attack_count, 16.0f);
				// self.ad_attack_lifetime = self.ad_attack_frame + self.ad_attack_count;
				t0 = E (G->self)->ad_attack_frame + E (G->self)->ad_attack_count;
				game::self ().set (&qfields::ad_attack_lifetime, t0);
				// self.ad_frame_box = ($coreB1 + self.ad_walkframe) - $blank2;
				game::self ().set (&qfields::ad_frame_box, (377.0f + E (G->self)->ad_walkframe) - 256.0f);
				// if (self.ad_walkframe >= self.ad_attack_frame && self.ad_walkframe <= self.ad_attack_lifetime) {
			}
			t1 = QI (E (G->self)->ad_attack_frame);
			t0 = E (G->self)->ad_walkframe >= QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe <= E (G->self)->ad_attack_lifetime);
			}
			if (t0 && QF (t1))
			{
				// self.finalangle_y = (self.ad_walkframe - self.ad_attack_frame) - (self.ad_attack_count * 0.5);
				t0 = E (G->self)->ad_walkframe - E (G->self)->ad_attack_frame;
				t0 = t0 - (E (G->self)->ad_attack_count * 0.5f);
				QSETF (G->self, fld::finalangle_y, 599105, t0);
				// if (self.state == ad_MM_ATTACKCORE2) self.finalangle_y = -self.finalangle_y;
				if (E (G->self)->state == G->IID_LAVA_SUPER_NAILGUN_)
				{
					QSETF (G->self, fld::finalangle_y, 599112, 0.0f - E (G->self)->finalangle.y);
				}
				// ad_mammoth_fireprojectile( ad_MM_PROJCORE, self.finalangle, 0 );
				qc::ad_mammoth_fireprojectile (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, E (G->self)->finalangle, 0.0f);
			}
			// self.frame = self.ad_frame_box;
			game::self ().set (&qfields::frame, E (G->self)->ad_frame_box);
			// self.ad_walkframe = self.ad_walkframe + 1;
			t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 599123);
			QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
			// if (self.ad_walkframe >= ad_MM_COREBLOCK) {
			if (E (G->self)->ad_walkframe >= G->IID_LAVA_NAILGUN_)
			{
				// self.state = ad_MM_RUN;
				game::self ().set (&qfields::state, G->IID_WETSUIT_);
				// self.ad_walkframe = 0;
				game::self ().set (&qfields::ad_walkframe, 0.0f);
			}
			// else if (self.state == ad_MM_ATTACKGREN1) {
		}
		else if (E (G->self)->state == G->ad_RND_OFFSET)
		{
			// ad_ai_face();
			qc::ad_ai_face (game::self ());
			// if (self.ad_walkframe == 2) sound (self, ad_CHAN_WEAPON, "mammoth/grenade_load.wav", 1, ad_ATTN_NORM);
			switch (qcpp_case (E (G->self)->ad_walkframe))
			{
				case 2:
					qc::sound (G->self, G->TRUE_, qstr::mammoth_grenade_load_wav, 1.0f, G->TRUE_);
					// else if (self.ad_walkframe == 6) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '30 12 88', 1);
					break;
				case 6:
					qc::ad_mammoth_fireprojectile (game::self (),
					                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					                               glm::vec3 (30.0f, 12.0f, 88.0f),
					                               1.0f);
					// else if (self.ad_walkframe == 9) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '30 -12 88', -1);
					break;
				case 9:
					qc::ad_mammoth_fireprojectile (game::self (),
					                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					                               glm::vec3 (30.0f, -12.0f, 88.0f),
					                               -1.0f);
					// else if (self.ad_walkframe == 13) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '32 15 84', 1);
					break;
				case 13:
					qc::ad_mammoth_fireprojectile (game::self (),
					                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					                               glm::vec3 (32.0f, 15.0f, 84.0f),
					                               1.0f);
					// else if (self.ad_walkframe == 15) ad_mammoth_fireprojectile( ad_MM_PROJGREN, '30 -19 85', -1);
					break;
				case 15:
					qc::ad_mammoth_fireprojectile (game::self (),
					                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					                               glm::vec3 (30.0f, -19.0f, 85.0f),
					                               -1.0f);
					break;
			}
			// self.frame = ($grenadeA1 + self.ad_walkframe) - $blank2;
			game::self ().set (&qfields::frame, (357.0f + E (G->self)->ad_walkframe) - 256.0f);
			// self.ad_walkframe = self.ad_walkframe + 1;
			t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 599185);
			QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
			// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
			if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
			{
				game::self ().set (&qfields::state, G->IID_WETSUIT_);
			}
			// else if (self.state == ad_MM_ATTACKGREN2) {
		}
		else if (E (G->self)->state == G->IID_LAVA_NAILS_)
		{
			// if (self.ad_walkframe <= 6) ad_ai_face();
			if (E (G->self)->ad_walkframe <= 6.0f)
			{
				qc::ad_ai_face (game::self ());
			}
			// if (self.ad_walkframe == 2) sound (self, ad_CHAN_WEAPON, "mammoth/grenade_load.wav", 1, ad_ATTN_NORM);
			if (E (G->self)->ad_walkframe == 2.0f)
			{
				qc::sound (G->self, G->TRUE_, qstr::mammoth_grenade_load_wav, 1.0f, G->TRUE_);
				// else if (self.ad_walkframe == 6) {
			}
			else if (E (G->self)->ad_walkframe == 6.0f)
			{
				// self.ad_attack_angle = self.angles_y;
				game::self ().set (&qfields::ad_attack_angle, E (G->self)->angles.y);
				// self.ideal_yaw = self.ad_attack_angle - 30;
				game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle - 30.0f);
				// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 10 88', 1);
				qc::ad_mammoth_fireprojectile (game::self (),
				                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
				                               glm::vec3 (28.0f, 10.0f, 88.0f),
				                               1.0f);
				// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -10 84', -1); }
				qc::ad_mammoth_fireprojectile (game::self (),
				                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
				                               glm::vec3 (28.0f, -10.0f, 84.0f),
				                               -1.0f);
				// else if (self.ad_walkframe >= 7 && self.ad_walkframe <= 8) ChangeYaw();
			}
			else
			{
				t0 = E (G->self)->ad_walkframe >= 7.0f;
				if (QI (t0))
				{
					t1 = QI (E (G->self)->ad_walkframe <= 8.0f);
				}
				if (t0 && QF (t1))
				{
					bi::ChangeYaw ();
					// else if (self.ad_walkframe == 9) {
				}
				else if (E (G->self)->ad_walkframe == 9.0f)
				{
					// self.ideal_yaw = self.ad_attack_angle;
					game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle);
					// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 16 88', 1);
					qc::ad_mammoth_fireprojectile (game::self (),
					                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					                               glm::vec3 (28.0f, 16.0f, 88.0f),
					                               1.0f);
					// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -10 88', -1); }
					qc::ad_mammoth_fireprojectile (game::self (),
					                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					                               glm::vec3 (28.0f, -10.0f, 88.0f),
					                               -1.0f);
					// else if (self.ad_walkframe >= 10 && self.ad_walkframe <= 11) ChangeYaw();
				}
				else
				{
					t0 = E (G->self)->ad_walkframe >= 10.0f;
					if (QI (t0))
					{
						t1 = QI (E (G->self)->ad_walkframe <= 11.0f);
					}
					if (t0 && QF (t1))
					{
						bi::ChangeYaw ();
						// else if (self.ad_walkframe == 12) {
					}
					else if (E (G->self)->ad_walkframe == 12.0f)
					{
						// self.ideal_yaw = self.ad_attack_angle + 30;
						game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle + 30.0f);
						// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 16 84', 1);
						qc::ad_mammoth_fireprojectile (game::self (),
						                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
						                               glm::vec3 (28.0f, 16.0f, 84.0f),
						                               1.0f);
						// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -16 88', -1); }
						qc::ad_mammoth_fireprojectile (game::self (),
						                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
						                               glm::vec3 (28.0f, -16.0f, 88.0f),
						                               -1.0f);
						// else if (self.ad_walkframe >= 13 && self.ad_walkframe <= 14) ChangeYaw();
					}
					else
					{
						t0 = E (G->self)->ad_walkframe >= 13.0f;
						if (QI (t0))
						{
							t1 = QI (E (G->self)->ad_walkframe <= 14.0f);
						}
						if (t0 && QF (t1))
						{
							bi::ChangeYaw ();
							// else if (self.ad_walkframe == 15) {
						}
						else if (E (G->self)->ad_walkframe == 15.0f)
						{
							// self.ideal_yaw = self.ad_attack_angle;
							game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle);
							// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 10 84', 1);
							qc::ad_mammoth_fireprojectile (game::self (),
							                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
							                               glm::vec3 (28.0f, 10.0f, 84.0f),
							                               1.0f);
							// ad_mammoth_fireprojectile( ad_MM_PROJGREN, '28 -16 84', -1); }
							qc::ad_mammoth_fireprojectile (game::self (),
							                               G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
							                               glm::vec3 (28.0f, -16.0f, 84.0f),
							                               -1.0f);
						}
						// self.frame = ($grenadeB1 + self.ad_walkframe) - $blank2;
					}
				}
			}
			game::self ().set (&qfields::frame, (407.0f + E (G->self)->ad_walkframe) - 256.0f);
			// self.ad_walkframe = self.ad_walkframe + 1;
			t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 599308);
			QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
			// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.state = ad_MM_RUN;
			if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
			{
				game::self ().set (&qfields::state, G->IID_WETSUIT_);
			}
			// if (self.state == ad_MM_PAIN) {
		}
	}
	if (E (G->self)->state == G->MG3_DEMON_DEATH1_)
	{
		// if (self.ad_walkframe == 1  || self.ad_walkframe == 4 ||
		t0 = E (G->self)->ad_walkframe == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 4.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			// self.ad_walkframe == 5 || self.ad_walkframe == 9) {
			t1 = QI (E (G->self)->ad_walkframe == 5.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 9.0f);
		}
		if (t0 || QF (t1))
		{
			// ad_mammoth_frontlight(ad_FALSE, ad_FALSE);
			qc::ad_mammoth_frontlight (game::self (), G->cVR_OffHand, G->cVR_OffHand);
		}
		// if (random() < 0.5) self.angles_x = random()*8;
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			t0 = qbi::random () * 8.0f;
			QSETF (G->self, fld::angles, 599341, t0);
		}
		// self.ad_attack_frame = 0.3 + (self.ad_attack_count * 0.1);
		t1 = QCPP_ADDRESS (G->self, fld::ad_attack_frame, 599346);
		QCPP_STOREP (t1, QI (0.300000012f + (E (G->self)->ad_attack_count * 0.100000001f)));
		// if (random() < self.ad_attack_frame) ad_mammoth_lightning('0 0 32');
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_frame)
		{
			qc::ad_mammoth_lightning (game::self (), glm::vec3 (0.0f, 0.0f, 32.0f));
			// else if ( random() < 0.4) ad_mammoth_plasmabolt('0 0 32');
		}
		else
		{
			t0 = qbi::random () < 0.400000006f;
			if (QI (t0))
			{
				qc::ad_mammoth_plasmabolt (game::self (), glm::vec3 (0.0f, 0.0f, 32.0f));
			}
			// if (self.ad_walkframe == 2 && random() < 0.4)
		}
		t0 = E (G->self)->ad_walkframe == 2.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::random () < 0.400000006f);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 32, 0, ad_FALSE);
			qc::ad_mammoth_explosions (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 32.0f, 0.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 3 && random() < self.ad_attack_frame)
		t0 = E (G->self)->ad_walkframe == 3.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::random ();
			t1 = QI (F (OFS_RETURN) < E (G->self)->ad_attack_frame);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 5 && random() < 0.4)
		t0 = E (G->self)->ad_walkframe == 5.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::random () < 0.400000006f);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 56, 0, ad_FALSE);
			qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 56.0f, 0.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 6 && random() < self.ad_attack_frame)
		t0 = E (G->self)->ad_walkframe == 6.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::random ();
			t1 = QI (F (OFS_RETURN) < E (G->self)->ad_attack_frame);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 32, 1, ad_FALSE);
			qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 32.0f, 1.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 8 && random() < 0.4)
		t0 = E (G->self)->ad_walkframe == 8.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::random () < 0.400000006f);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 16, 0, ad_FALSE);
			qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 16.0f, 0.0f, G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 9 && random() < self.ad_attack_frame)
		t0 = E (G->self)->ad_walkframe == 9.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::random ();
			t1 = QI (F (OFS_RETURN) < E (G->self)->ad_attack_frame);
		}
		if (t0 && QF (t1))
		{
			// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 48, 1, ad_FALSE);
			qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
		}
		// if (self.style == ad_MM_PHASE3)
		if (E (G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// self.frame = ($painC1 + self.ad_walkframe) - $blank2;
			game::self ().set (&qfields::frame, (347.0f + E (G->self)->ad_walkframe) - 256.0f);
			// else self.frame = $painA1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 131.0f + E (G->self)->ad_walkframe);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
		t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 599450);
		QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
		// if (self.ad_walkframe >= ad_MM_PAINBLOCK) {
		if (E (G->self)->ad_walkframe >= G->MOVETYPE_BOUNCE_)
		{
			// self.ad_walkframe = self.angles_x = 0;
			QSETF (G->self, fld::angles, 599455, 0.0f);
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.ad_attack_count = self.ad_attack_count - 1;
			t1 = QCPP_ADDRESS (G->self, fld::ad_attack_count, 599461);
			QCPP_STOREP (t1, QI (E (G->self)->ad_attack_count - 1.0f));
			// if (self.ad_attack_count <= 0) {
			if (E (G->self)->ad_attack_count <= 0.0f)
			{
				// if (self.style == ad_MM_PHASE1) self.state = ad_MM_PHASE1_2;
				if (E (G->self)->style == G->TRUE_)
				{
					game::self ().set (&qfields::state, G->IID_ANTIGRAV_);
					// else if (self.style == ad_MM_PHASE2) self.state = ad_MM_PHASE2_3;
				}
				else if (E (G->self)->style == G->VR_ATT_DAGGER_)
				{
					game::self ().set (&qfields::state, G->IID_EARTHQUAKE_);
					// else self.state = ad_MM_DEATH;
				}
				else
				{
					game::self ().set (&qfields::state, G->MG3_BASE_HEALTH_);
					// if (self.state == ad_MM_DEATH) {
				}
			}
		}
	}
	if (E (G->self)->state == G->MG3_BASE_HEALTH_)
	{
		// ad_mammoth_explosions(ad_MM_EXPL_MIDL, 48, 1, ad_FALSE);
		qc::ad_mammoth_explosions (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 48.0f, 1.0f, G->cVR_OffHand);
		// ad_mammoth_explosions(ad_MM_EXPL_MIDR, 32, 1, ad_FALSE);
		qc::ad_mammoth_explosions (game::self (), G->AID_LAVA_NAILS_, 32.0f, 1.0f, G->cVR_OffHand);
		// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 0, 0, ad_FALSE);
		qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 0.0f, G->cVR_OffHand);
		// ad_mammoth_explosions(ad_MM_EXPL_MIDC, 80, 1, ad_FALSE);
		qc::ad_mammoth_explosions (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 80.0f, 1.0f, G->cVR_OffHand);
		// ad_entity_stop (self);
		qc::ad_entity_stop (G->self);
		// self.ad_gibdir = ad_MON_GIBEXPLOSION;
		game::self ().set (&qfields::ad_gibdir, G->CONTENT_SLIME_);
		// self.health = -100; self.max_health = 0;
		game::self ().set (&qfields::health, -100.0f);
		game::self ().set (&qfields::max_health, 0.0f);
		// setmodel(self, self.ad_headmdl);
		bi::setmodel (G->self, E (G->self)->ad_headmdl);
		// self.frame = 0;
		game::self ().set (&qfields::frame, 0.0f);
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.ad_bbmaxs = '32 32 24';
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 24.0f));
		// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		// ad_mammoth_genericgibs(12);
		qc::ad_mammoth_genericgibs (game::self (), 12.0f);
		// ad_mammoth_uniquegibs();
		qc::ad_mammoth_uniquegibs (game::self ());
		// ad_mammoth_jetexplosion(self.ad_attack_expflame);
		qc::ad_mammoth_jetexplosion (game::self (), E (G->self)->ad_attack_expflame);
		// ad_mammoth_firewreck(6);
		qc::ad_mammoth_firewreck (game::self (), 6.0f);
		// self.pos1 = self.origin + '0 0 80';
		game::self ().set (&qfields::pos1, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 80.0f));
		// ad_SpawnProjectileSmoke(self.pos1, 64, 450, 100);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 64.0f, 450.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 96, 500, 100);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 96.0f, 500.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 64, 450, 100);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 64.0f, 450.0f, 100.0f);
		// ad_SpawnProjectileSmoke(self.pos1, 96, 400, 100);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 96.0f, 400.0f, 100.0f);
		// self.pos1 = self.origin + '0 0 64';
		game::self ().set (&qfields::pos1, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
		// if (ad_ext_dppart) te_explosion2(self.pos1, 192, 8);
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::te_explosion2 (E (G->self)->pos1, 192.0f, 8.0f);
			// else {
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
			qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
			// WriteCoord (ad_MSG_BROADCAST, self.pos1_x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->pos1.x);
			// WriteCoord (ad_MSG_BROADCAST, self.pos1_y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->pos1.y);
			// WriteCoord (ad_MSG_BROADCAST, self.pos1_z);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->pos1.z);
			// WriteByte (ad_MSG_BROADCAST, 192);
			qc::WriteByte (to::everyoneLossy (), 192.0f);
			// WriteByte (ad_MSG_BROADCAST, 8);
			qc::WriteByte (to::everyoneLossy (), 8.0f);
			// if (self.state != ad_MM_ATTACKCORE1 && self.state != ad_MM_ATTACKCORE2) {
		}
	}
	t0 = E (G->self)->state != G->IID_LAVA_NAILGUN_;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->state != G->IID_LAVA_SUPER_NAILGUN_);
	}
	if (t0 && QF (t1))
	{
		// if (self.ad_walkframe >= ad_MM_ANIMBLOCK) self.ad_walkframe = 0;
		if (E (G->self)->ad_walkframe >= G->VR_MELEE_JUMP_)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		// };
	}
}

// ad/ad_mon_bossmammoth.qc:1741
void ad_mammoth_framecheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_framecheck);
	glm::vec3 v0;
	// setmodel(self, self.ad_mdl2);
	bi::setmodel (self, self->ad_mdl2);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// setorigin(self, self.origin+'0 0 64');
	bi::setorigin (self, self->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// self.nextthink = ad_LARGE_TIMER;
	self.set (&qfields::nextthink, G->ad_LARGE_TIMER);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.ad_finaldest = self.origin + ad_attack_vector('28 -16 84');
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (glm::vec3 (28.0f, -16.0f, 84.0f));
	self.set (&qfields::ad_finaldest, v0);
	// if (!self.ad_tno1) self.ad_tno1 = ad_mammoth_devmarker();
	if (!self->ad_tno1)
	{
		self.set (&qfields::ad_tno1, qc::ad_mammoth_devmarker (self));
	}
	// setorigin(self.ad_tno1, self.ad_finaldest);
	bi::setorigin (self->ad_tno1, self->ad_finaldest);
	// self.frame = 168;
	self.set (&qfields::frame, 168.0f);
	// };
}

// ad/ad_mon_bossmammoth.qc:1760
void ad_mammoth_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_stand);
	// self.ad_walkframe = 0;  // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599641, 0.0f);
	// self.state = ad_MM_STAND; // Change animation state
	game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1766
void ad_mammoth_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_walk);
	// self.ad_walkframe = 0;  // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599649, 0.0f);
	// self.state = ad_MM_WALK; // Change animation state
	game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1772
void ad_mammoth_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_run);
	// self.ad_walkframe = 0;  // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599657, 0.0f);
	// self.state = ad_MM_RUN; // Change animation state
	game::self ().set (&qfields::state, G->IID_WETSUIT_);
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1779
void ad_mammoth_dump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_dump);
	// self.ad_walkframe = 0;    // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;    // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599665, 0.0f);
	// self.ad_pain_finished = time + 2; // No pain interruption
	game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.state = ad_MM_ATTACKDUMP;  // Change animation state
	game::self ().set (&qfields::state, G->VR_GRAB_AMMO_POUCH_);
	// ad_mammoth_frame();    // Back to main loop
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1788
void ad_mammoth_range ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_range);
	// self.ad_walkframe = 0;    // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;    // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599676, 0.0f);
	// self.ad_attack_offset = '0 0 0'; // Reset random arm side offset
	QSETV3 (G->self, fld::ad_attack_offset_x, 599678, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_pain_finished = time + 2; // no pain interruptions
	game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
	// if (self.style == ad_MM_PHASE1) {
	if (E (G->self)->style == G->TRUE_)
	{
		// if (self.ad_attack_sidedeny) self.ad_attack_chance = -1;
		if (E (G->self)->ad_attack_sidedeny != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_chance, -1.0f);
			// else self.ad_attack_chance = 0.9 - (ad_skill * 0.3);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f - (G->ad_skill * 0.300000012f));
			// if (random() > self.ad_attack_chance)
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
		{
			// self.state = ad_MM_ATTACKLASER2;
			game::self ().set (&qfields::state, G->MGP_POISE_);
			// else self.state = ad_MM_ATTACKLASER1;
		}
		else
		{
			game::self ().set (&qfields::state, G->VR_MELEE_JUMP_);
			// self.ad_attack_sidedeny = ad_FALSE;
		}
		game::self ().set (&qfields::ad_attack_sidedeny, 0.0f);
		// else if (self.style == ad_MM_PHASE2) {
	}
	else if (E (G->self)->style == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_sidedeny) self.ad_attack_chance = -1;
		if (E (G->self)->ad_attack_sidedeny != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_chance, -1.0f);
			// else self.ad_attack_chance = 0.8 - (ad_skill * 0.2);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.800000012f - (G->ad_skill * 0.200000003f));
			// if (random() > self.ad_attack_chance)
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
		{
			// self.state = ad_MM_ATTACKROCK2;
			game::self ().set (&qfields::state, G->IID_CELLS_);
			// else self.state = ad_MM_ATTACKROCK1;
		}
		else
		{
			game::self ().set (&qfields::state, G->IID_ROCKETS_);
			// self.ad_attack_sidedeny = ad_FALSE;
		}
		game::self ().set (&qfields::ad_attack_sidedeny, 0.0f);
		// else if (self.style == ad_MM_PHASE3) {
	}
	else if (E (G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.ad_attack_sidedeny) self.state = ad_MM_ATTACKGREN2;
		if (E (G->self)->ad_attack_sidedeny != 0.0f)
		{
			game::self ().set (&qfields::state, G->IID_LAVA_NAILS_);
			// else {
			// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_FALSE);
		}
		else
		{
			F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (599745, 2, qct::ad_range_distance);
			game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
			// if (self.ad_enemydist < ad_MONAI_COREMAMMOTH) self.ad_attack_chance = 0;
			if (E (G->self)->ad_enemydist < G->VR_BUZZ_FLING_)
			{
				game::self ().set (&qfields::ad_attack_chance, 0.0f);
				// else if (self.ad_enemydist > ad_MONAI_GRENMAMMOTH) self.ad_attack_chance = 1;
			}
			else if (E (G->self)->ad_enemydist > G->VR_SHOVE_FRICTION_)
			{
				game::self ().set (&qfields::ad_attack_chance, 1.0f);
				// else self.ad_attack_chance = 0.5;
			}
			else
			{
				game::self ().set (&qfields::ad_attack_chance, 0.5f);
				// if (random() > self.ad_attack_chance) {
			}
			F (OFS_RETURN) = qbi::random ();
			if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
			{
				// self.ad_attack_chance = 0.9 - (ad_skill * 0.3);
				game::self ().set (&qfields::ad_attack_chance, 0.899999976f - (G->ad_skill * 0.300000012f));
				// if (random() > self.ad_attack_chance)
				F (OFS_RETURN) = qbi::random ();
				if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
				{
					// self.state = ad_MM_ATTACKCORE2;
					game::self ().set (&qfields::state, G->IID_LAVA_SUPER_NAILGUN_);
					// else self.state = ad_MM_ATTACKCORE1;
				}
				else
				{
					game::self ().set (&qfields::state, G->IID_LAVA_NAILGUN_);
					// else {
					// self.ad_attack_chance = 0.8 - (ad_skill * 0.2);
				}
			}
			else
			{
				game::self ().set (&qfields::ad_attack_chance, 0.800000012f - (G->ad_skill * 0.200000003f));
				// if (random() > self.ad_attack_chance)
				F (OFS_RETURN) = qbi::random ();
				if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
				{
					// self.state = ad_MM_ATTACKGREN2;
					game::self ().set (&qfields::state, G->IID_LAVA_NAILS_);
					// else self.state = ad_MM_ATTACKGREN1;
				}
				else
				{
					game::self ().set (&qfields::state, G->ad_RND_OFFSET);
					// self.ad_attack_sidedeny = ad_FALSE;
				}
			}
		}
		game::self ().set (&qfields::ad_attack_sidedeny, 0.0f);
	}
	// ad_mammoth_frame();  // Back to main loop
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1853
void ad_mammoth_phaseswitch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_phaseswitch);
	// if (self.ad_bosswave == 2 || self.ad_bosswave == 4) return;
	if (E (G->self)->ad_bosswave == 2.0f || E (G->self)->ad_bosswave == 4.0f)
	{
		return;
	}
	// if (self.ad_bosswave == 6) return;
	if (E (G->self)->ad_bosswave == 6.0f)
	{
		return;
	}
	// self.ad_walkframe = 0;  // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599811, 0.0f);
	// if (self.ad_bosswave == 3 || self.ad_bosswave == 5) {
	if (E (G->self)->ad_bosswave == 3.0f || E (G->self)->ad_bosswave == 5.0f)
	{
		// ad_mammoth_shieldon();  // Default resistance
		qc::ad_mammoth_shieldon (game::self ());
		// ad_mammothshield_enable(); // Blue shield on
		qc::ad_mammothshield_enable (game::self ());
		// self.state = ad_MM_PAIN; self.ad_attack_count = self.style + 1;
		game::self ().set (&qfields::state, G->MG3_DEMON_DEATH1_);
		game::self ().set (&qfields::ad_attack_count, E (G->self)->style + 1.0f);
		// else self.state = ad_MM_RUN;
	}
	else
	{
		game::self ().set (&qfields::state, G->IID_WETSUIT_);
		// ad_mammoth_frame();  // Back to main loop
	}
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1874
void ad_mammoth_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_pain);
	// if (ad_mammoth_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F (OFS_RETURN) = qc::ad_mammoth_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0)
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_bossmammoth.qc:1889
void ad_mammoth_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_die);
	// self.deadflag = ad_DEAD_DEAD; // Mammoth kicks the bucket
	game::self ().set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	game::self ().set (&qfields::effects, 0.0f);
	// self.style = ad_MM_PHASE4;  // Used to stop motor drone sound
	game::self ().set (&qfields::style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_count = 6;  // Repeat pain 6 times
	game::self ().set (&qfields::ad_attack_count, 6.0f);
	// self.ad_walkframe = 0;  // Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.angles_x = 0;  // Turn off any tilt angle
	QSETF (G->self, fld::angles, 599862, 0.0f);
	// ad_mammoth_shieldon();  // Default resistance
	qc::ad_mammoth_shieldon (game::self ());
	// if(self.ad_noise6 != "") ad_trigger_strs(self.ad_noise6, self);
	if (QI (QCPP_SNE (E (G->self)->ad_noise6, qstr::empty)))
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_noise6.bits ())), G->self);
	}
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
	// self.state = ad_MM_PAIN;
	game::self ().set (&qfields::state, G->MG3_DEMON_DEATH1_);
	// ad_mammoth_frame();
	qc::ad_mammoth_frame ();
	// };
}

// ad/ad_mon_bossmammoth.qc:1912
void ad_mammoth_wakeframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_wakeframe);
	float t0;
	int t1;
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (self, fld::nextthink, 599882);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_mammoth_wakeframe;
	self.set (&qfields::think, G->ad_mammoth_wakeframe);
	// if (self.ad_walkframe > 31) ad_mammoth_jeteffects(self.ad_walkframe - 31, 0.25);
	if (self->ad_walkframe > 31.0f)
	{
		qc::ad_mammoth_jeteffects (self, self->ad_walkframe - 31.0f, 0.25f);
		// else if (self.ad_walkframe > 5) ad_mammoth_jeteffects(0, 1);
	}
	else if (self->ad_walkframe > 5.0f)
	{
		qc::ad_mammoth_jeteffects (self, 0.0f, 1.0f);
	}
	// if (self.ad_walkframe == 4)
	switch (qcpp_case (self->ad_walkframe))
	{
		case 4:
			// sound (self, ad_CHAN_VOICE, "mammoth/wake_start.wav", 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::mammoth_wake_start_wav, 1.0f, G->TRUE_);
			// else if (self.ad_walkframe == 30)
			break;
		case 30:
			// sound (self, ad_CHAN_BODY, "mammoth/arms_start.wav", 1, ad_ATTN_NORM);
			qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_arms_start_wav, 1.0f, G->TRUE_);
			// else if (self.ad_walkframe == 40)
			break;
		case 40:
			// sound (self, ad_CHAN_BODY, "mammoth/arms_finish.wav", 1, ad_ATTN_NORM);
			qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::mammoth_arms_finish_wav, 1.0f, G->TRUE_);
			break;
	}
	// if (self.ad_walkframe == 1 || self.ad_walkframe == 4 || self.ad_walkframe == 7)
	t0 = self->ad_walkframe == 1.0f;
	if (!QI (t0))
	{
		t1 = QI (self->ad_walkframe == 4.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (self->ad_walkframe == 7.0f);
	}
	if (t0 || QF (t1))
	{
		// ad_mammoth_frontlight(ad_TRUE, ad_FALSE);
		qc::ad_mammoth_frontlight (self, G->TRUE_, G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 8 || self.ad_walkframe == 22 || self.ad_walkframe == 36)
	t0 = self->ad_walkframe == 8.0f;
	if (!QI (t0))
	{
		t1 = QI (self->ad_walkframe == 22.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (self->ad_walkframe == 36.0f);
	}
	if (t0 || QF (t1))
	{
		// sound (self, ad_CHAN_AUTO, "mammoth/idledrone2.wav", self.volume, ad_ATTN_NORM);
		qc::sound (self, G->cVR_OffHand, qstr::mammoth_idledrone2_wav, self->volume, G->TRUE_);
	}
	// self.frame = $wake1 + self.ad_walkframe;
	self.set (&qfields::frame, 1.0f + self->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 4) {
	if (self->ad_walkframe > 4.0f)
	{
		// self.velocity_z = (ad_MM_WAKEBLOCK - self.ad_walkframe) * 0.5;
		QSETF (self, fld::velocity_z, 599974, (G->MG3_BASE_HEALTH_ - self->ad_walkframe) * 0.5f);
	}
	// if (self.ad_walkframe >= ad_MM_WAKEBLOCK) {
	if (self->ad_walkframe >= G->MG3_BASE_HEALTH_)
	{
		// ad_mammothshield_disable(); // Blue shield off
		qc::ad_mammothshield_disable (self);
		// ad_mammoth_shieldoff();  // Default resistance
		qc::ad_mammoth_shieldoff (self);
		// self.style = ad_MM_PHASE1;
		self.set (&qfields::style, G->TRUE_);
		// self.ad_th_summon = ad_mammoth_phaseswitch;
		self.set (&qfields::ad_th_summon, G->ad_mammoth_phaseswitch);
		// self.ad_th_stand = ad_mammoth_stand;
		self.set (&qfields::ad_th_stand, G->ad_mammoth_stand);
		// self.ad_th_walk = ad_mammoth_walk;
		self.set (&qfields::ad_th_walk, G->ad_mammoth_walk);
		// self.ad_th_run = ad_mammoth_run;
		self.set (&qfields::ad_th_run, G->ad_mammoth_run);
		// self.ad_th_melee = ad_mammoth_dump;
		self.set (&qfields::ad_th_melee, G->ad_mammoth_dump);
		// self.ad_th_missile = ad_mammoth_range;
		self.set (&qfields::ad_th_missile, G->ad_mammoth_range);
		// self.ad_th_pain = ad_mammoth_pain;
		self.set (&qfields::ad_th_pain, G->ad_mammoth_pain);
		// self.ad_th_die = ad_mammoth_die;
		self.set (&qfields::ad_th_die, G->ad_mammoth_die);
		// self.think = self.ad_th_stand;
		self.set (&qfields::think, self->ad_th_stand);
	}
	// };
}

// ad/ad_mon_bossmammoth.qc:1971
void ad_mammoth_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_wakeup);
	int t0;
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.flags = self.flags | ad_FL_FLY;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_mammoth_wakeframe();
	qc::ad_mammoth_wakeframe (self);
	// };
}

// ad/ad_mon_bossmammoth.qc:1986
void ad_mammoth_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_start);
	int t0;
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.state = ad_MM_LOCKED;   // Starting position
	self.set (&qfields::state, 0.0f);
	// self.style = ad_MM_PHASE0;   // Current boss phase
	self.set (&qfields::style, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.yaw_speed = 20;   // Average yaw rotation
	self.set (&qfields::yaw_speed, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_gibhealth = -1000;   // Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	// self.ad_pain_finished = self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::ad_pain_finished, 0.0f);
	// ad_mammoth_shieldon();    // Locked resistance
	qc::ad_mammoth_shieldon (self);
	// self.ad_bosswave = 1;
	self.set (&qfields::ad_bosswave, 1.0f);
	// self.ad_bosswavetotal = 6;
	self.set (&qfields::ad_bosswavetotal, 6.0f);
	// self.ad_bosswaveqty = 500;
	self.set (&qfields::ad_bosswaveqty, 500.0f);
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI (self->ad_bosswavetotal * self->ad_bosswaveqty);
	self.set (&qfields::max_health, QF (t0));
	// ad_mammoth_WaveSetupHP();
	qc::ad_mammoth_WaveSetupHP (self);
	// self.origin_z = self.origin_z + 1;
	QSETF (self, fld::origin_z, 600082, self->origin.z + 1.0f);
	// droptofloor();
	bi::droptofloor ();
	// if (!ad_walkmove(0,0)) {
	t0 = QI (qc::ad_walkmove (self, 0.0f, 0.0f));
	if (!t0)
	{
		// dprint ("\b[STUCK]\b "); dprint (self.classname);
		// dprint (" at "); dprint (vtos(self.origin));
		// dprint ("\n");
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->classname, qstr::at, self->origin, qstr::nl_2);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
	}
	// if (self.ad_tethertarget != "") {
	if (QI (QCPP_SNE (self->ad_tethertarget, qstr::empty)))
	{
		// self.ad_movelast = find( world, targetname, self.ad_tethertarget);
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_tethertarget));
		// if (!self.ad_movelast) self.ad_tethertarget = "";
		if (!self->ad_movelast)
		{
			self.set (&qfields::ad_tethertarget, qstr::empty);
		}
		// if (self.ad_tethertarget == "") {
	}
	if (QCPP_SEQ (self->ad_tethertarget, qstr::empty))
	{
		// self.ad_movelast = spawn();
		self.set (&qfields::ad_movelast, bi::spawn ());
		// self.ad_movelast.owner = self;
		self->ad_movelast.set (&qfields::owner, self);
		// self.ad_movelast.targetname = "mammoth_pole1";
		self->ad_movelast.set (&qfields::targetname, qstr::mammoth_pole1);
		// self.ad_tethertarget = self.ad_movelast.targetname;
		self.set (&qfields::ad_tethertarget, E (self->ad_movelast)->targetname);
		// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
		self->ad_movelast.set (&qfields::ad_classtype, G->ad_CT_TETHERENT);
		// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
		self->ad_movelast.set (&qfields::movetype, 0.0f);
		// self.ad_movelast.solid = ad_SOLID_NOT;
		self->ad_movelast.set (&qfields::solid, 0.0f);
		// self.ad_movelast.origin = self.origin;
		self->ad_movelast.set (&qfields::origin, self->origin);
		// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_movelast, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// ad_spawn_marker(self.ad_movelast.origin, ad_SPNMARK_RED);
	qc::ad_spawn_marker (E (self->ad_movelast)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_mammothshield_setup();
	qc::ad_mammothshield_setup (self);
	// ad_mammothshield_enable();
	qc::ad_mammothshield_enable (self);
	// if (!self.ad_tetherrange) self.ad_tetherrange = ad_MONAI_MAXMAMMOTH;
	if (!QI (self->ad_tetherrange))
	{
		self.set (&qfields::ad_tetherrange, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_tetherrange <= 64) self.ad_tetherrange = 64;
	if (self->ad_tetherrange <= 64.0f)
	{
		self.set (&qfields::ad_tetherrange, 64.0f);
	}
	// self.think = ad_mammoth_locked1;
	self.set (&qfields::think, G->ad_mammoth_locked1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.use = ad_mammoth_wakeup;
	self.set (&qfields::use, G->ad_mammoth_wakeup);
	// };
}

// ad/ad_mon_bossmammoth.qc:2073
void ad_monster_mammoth (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_mammoth);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_mammoth.mdl";   // Mammoth Phase 1+2
	self.set (&qfields::mdl, qstr::progs_mon_mammoth_mdl);
	// self.ad_mdl2 = "progs/mon_mammothb.mdl";  // Mammoth Phase 3
	self.set (&qfields::ad_mdl2, qstr::progs_mon_mammothb_mdl);
	// self.ad_weaponglow = "progs/mon_mammoth_glow.mdl"; // Blue shield
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_mammoth_glow_mdl);
	// self.ad_headmdl = "progs/mon_mammothd.mdl";  // Final dead chunk
	self.set (&qfields::ad_headmdl, qstr::progs_mon_mammothd_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_mdl2);
	bi::precache_model (self->ad_mdl2);
	// precache_model (self.ad_weaponglow);
	bi::precache_model (self->ad_weaponglow);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model ("progs/gib_mammoth1.mdl"); // Front light panel
	bi::precache_model (qstr::progs_gib_mammoth1_mdl);
	// precache_model ("progs/gib_mammoth2.mdl"); // Corner chunk 1
	bi::precache_model (qstr::progs_gib_mammoth2_mdl);
	// precache_model ("progs/gib_mammoth3.mdl"); // Arm piece
	bi::precache_model (qstr::progs_gib_mammoth3_mdl);
	// precache_model ("progs/gib_mammoth4.mdl"); // Front light panel
	bi::precache_model (qstr::progs_gib_mammoth4_mdl);
	// precache_model ("progs/gib_mammoth5.mdl"); // Arm piece
	bi::precache_model (qstr::progs_gib_mammoth5_mdl);
	// precache_model ("progs/gib_mammoth6.mdl"); // Back panel
	bi::precache_model (qstr::progs_gib_mammoth6_mdl);
	// precache_model ("progs/gib_mammoth7.mdl"); // Feet jet
	bi::precache_model (qstr::progs_gib_mammoth7_mdl);
	// precache_model ("progs/gib_mammoth8.mdl"); // Grenade panel
	bi::precache_model (qstr::progs_gib_mammoth8_mdl);
	// precache_model ("progs/gib_mammoth9.mdl"); // Corner chunk 2
	bi::precache_model (qstr::progs_gib_mammoth9_mdl);
	// precache_model ("progs/gib_mammoth10.mdl"); // Back Fan
	bi::precache_model (qstr::progs_gib_mammoth10_mdl);
	// precache_model ("progs/gib_metal1.mdl"); // Generic metal chunk
	bi::precache_model (qstr::progs_gib_metal1_mdl);
	// self.ad_gibtype = ad_GIBTYPE_METAL;    // All metal
	self.set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_gibdir = ad_MON_GIBFOUNTAIN;    // Velocity override
	self.set (&qfields::ad_gibdir, G->CONTENT_WATER_);
	// self.ad_idle_sound = "mammoth/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::mammoth_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("mammoth/idledrone2.wav");
	bi::precache_sound (qstr::mammoth_idledrone2_wav);
	// precache_sound ("mammoth/wake_start.wav");
	bi::precache_sound (qstr::mammoth_wake_start_wav);
	// precache_sound ("mammoth/arms_start.wav");
	bi::precache_sound (qstr::mammoth_arms_start_wav);
	// precache_sound ("mammoth/arms_finish.wav");
	bi::precache_sound (qstr::mammoth_arms_finish_wav);
	// precache_sound ("mammoth/front_light1.wav");
	bi::precache_sound (qstr::mammoth_front_light1_wav);
	// precache_sound ("mammoth/front_light2.wav");
	bi::precache_sound (qstr::mammoth_front_light2_wav);
	// precache_sound ("mammoth/front_light3.wav");
	bi::precache_sound (qstr::mammoth_front_light3_wav);
	// precache_model (ad_MODEL_PROJ_LASER);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	// precache_sound (ad_SOUND_LASER_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	// precache_sound (ad_SOUND_LASER_HIT);
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	// precache_sound (ad_SOUND_LASER_RIC);
	bi::precache_sound (Str (G->ad_SOUND_LASER_RIC));
	// precache_model (ad_MODEL_PROJ_ROCKET);
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	// precache_sound ("mammoth/rocket_load.wav");
	bi::precache_sound (qstr::mammoth_rocket_load_wav);
	// precache_sound ("mammoth/rocket_fire.wav");
	bi::precache_sound (qstr::mammoth_rocket_fire_wav);
	// precache_sound ("mammoth/rocket_hit.wav");
	bi::precache_sound (qstr::mammoth_rocket_hit_wav);
	// ad_PreCache_Flame();
	qc::ad_PreCache_Flame ();
	// precache_sound ("mammoth/flame_attack.wav");
	bi::precache_sound (qstr::mammoth_flame_attack_wav);
	// precache_sound ("mammoth/flame_fire.wav");
	bi::precache_sound (qstr::mammoth_flame_fire_wav);
	// precache_sound ("mammoth/flame_explode.wav");
	bi::precache_sound (qstr::mammoth_flame_explode_wav);
	// precache_sound ("mammoth/core_attack.wav");
	bi::precache_sound (qstr::mammoth_core_attack_wav);
	// precache_sound ("mammoth/grenade_load.wav");
	bi::precache_sound (qstr::mammoth_grenade_load_wav);
	// precache_sound ("mammoth/grenade_fire.wav");
	bi::precache_sound (qstr::mammoth_grenade_fire_wav);
	// self.ad_pain_sound = "mammoth/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::mammoth_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "mammoth/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::mammoth_death1_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("mammoth/explode_minor.wav");
	bi::precache_sound (qstr::mammoth_explode_minor_wav);
	// precache_sound ("mammoth/explode_major.wav");
	bi::precache_sound (qstr::mammoth_explode_major_wav);
	// precache_sound ("mammoth/elec_arch1.wav");
	bi::precache_sound (qstr::mammoth_elec_arch1_wav);
	// precache_sound ("mammoth/elec_arch2.wav");
	bi::precache_sound (qstr::mammoth_elec_arch2_wav);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// precache_sound ("mammoth/shield_on.wav");
	bi::precache_sound (qstr::mammoth_shield_on_wav);
	// precache_sound ("mammoth/shield_off.wav");
	bi::precache_sound (qstr::mammoth_shield_off_wav);
	// self.ad_sight_sound = "mammoth/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::mammoth_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 96';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 96.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was obliterated by the Mammoth\n";
	self.set (&qfields::ad_deathstring, qstr::was_obliterated_by_the_mammoth_nl);
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.ad_pain_finished = time + ad_LARGE_TIMER;
	self.set (&qfields::ad_pain_finished, G->time + G->ad_LARGE_TIMER);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Special explosion death
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;   // Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_infightextra = 16;   // Extremely high infighting damage
	self.set (&qfields::ad_infightextra, 16.0f);
	// self.ad_steptype = ad_FS_FLYING;  // Ninja robot feet (jets)
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleeoffset = '70 180 290';// Jet feet circular positions
	self.set (&qfields::ad_meleeoffset, glm::vec3 (70.0f, 180.0f, 290.0f));
	// self.ad_attack_offset = '0 0 0'; // Side (left/right) fire offset
	QSETV3 (self, fld::ad_attack_offset_x, 600340, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_attack_explosive = ad_TRUE; // Rockets = Phase 2, Grenades = Phase 3
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// if (!self.ad_attack_expflame) self.ad_attack_expflame = 24;
	if (!QI (self->ad_attack_expflame))
	{
		self.set (&qfields::ad_attack_expflame, 24.0f);
	}
	// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '0 0 14';
	t0 = qc::ad_CheckZeroVector (self->ad_proj_attqty) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_proj_attqty, glm::vec3 (0.0f, 0.0f, 14.0f));
	}
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	self.set (&qfields::ad_part_exitsound, G->TRUE_);
	self.set (&qfields::ad_part_exitpuff, G->TRUE_);
	// if (!self.height) self.height = 64; // Custom attack height (min = 32)
	if (!QI (self->height))
	{
		self.set (&qfields::height, 64.0f);
	}
	// if (self.height < 32) self.height = 32;
	if (self->height < 32.0f)
	{
		self.set (&qfields::height, 32.0f);
	}
	// if (!self.volume) self.volume = 1; // Drone volume (+range checks)
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	// if (self.volume < 0) self.volume = 0;
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	// if (self.volume > 1) self.volume = 1;
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.ad_th_checkattack = ad_mammothCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_mammothCheckAttack);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// self.ad_th_melee = self.ad_th_missile = self.ad_th_summon = ad_SUB_Null;
	self.set (&qfields::ad_th_summon, G->ad_SUB_Null);
	self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
	self.set (&qfields::ad_th_melee, G->ad_SUB_Null);
	// self.ad_th_die = ad_SUB_Null;
	self.set (&qfields::ad_th_die, G->ad_SUB_Null);
	// self.ad_th_pain = ad_SUB_Null_pain;
	self.set (&qfields::ad_th_pain, G->ad_SUB_Null_pain);
	// self.ad_classtype = ad_CT_MONMAMMOTH;
	self.set (&qfields::ad_classtype, G->ad_CT_MONMAMMOTH);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[MAMMOTH_BOSS]\b Missing trigger name!\n");
		bi::dprint (qstr::missing_trigger_name_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.think = ad_mammoth_start;
	self.set (&qfields::think, G->ad_mammoth_start);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossmammoth[] = {
	// ad/ad_mon_bossmammoth.qc:1982
	{fnum::ad_mammoth_locked1, 1, fnum::ad_mammoth_locked1}, // $wake1
};
// clang-format on
extern const game::FrameTable ad_mon_bossmammoth_frames {frames_ad_mon_bossmammoth,
                                                         (int)Q_COUNTOF (frames_ad_mon_bossmammoth)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_mammoth_FindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mammoth_FindTarget (game::self ());
}
void ad_mammoth_WaveSetupHP ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_WaveSetupHP (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_WaveCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mammoth_WaveCheck ();
}
void ad_mammoth_shieldon ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_shieldon (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_shieldoff ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_shieldoff (game::self ());
	QCPP_DONEG ();
}
void ad_mammothshield_finished ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothshield_finished (game::self ());
	QCPP_DONEG ();
}
void ad_mammothshield_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothshield_disable (game::self ());
	QCPP_DONEG ();
}
void ad_mammothshield_enable ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothshield_enable (game::self ());
	QCPP_DONEG ();
}
void ad_mammothshield_switchoff ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothshield_switchoff (game::self ());
	QCPP_DONEG ();
}
void ad_mammothshield_update ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothshield_update (game::self ());
	QCPP_DONEG ();
}
void ad_mammothshield_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothshield_setup (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_devmarker ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::ad_mammoth_devmarker (game::self ()).ofs ();
}
void ad_mammoth_genericgibs ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_genericgibs (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mammoth_uniquegibs ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_uniquegibs (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_smoke_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_smoke_think (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_spritesmoke ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_spritesmoke (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_jet ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_jet (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_mammoth_jeteffects ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_jeteffects (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_frontlight ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_frontlight (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_lightning (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mammoth_plasmabolt ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_plasmabolt (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mammoth_explosions ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_explosions (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_mammoth_tiltbody ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_tiltbody (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_CheckTether ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mammoth_CheckTether (game::self ());
}
void ad_mammothCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammothCheckAttack ();
	QCPP_DONEG ();
}
void ad_mammoth_laser ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_laser (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_rocket (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_grenade (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mammoth_coreattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_coreattack (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mammoth_jetdump ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_jetdump (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_jetexplosion ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_jetexplosion (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mammoth_firewreck ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_firewreck (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_mammoth_fireprojectile ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_fireprojectile (game::self (), F (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_mammoth_frame ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_frame ();
	QCPP_DONEG ();
}
void ad_mammoth_framecheck ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_framecheck (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_stand ();
	QCPP_DONEG ();
}
void ad_mammoth_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_walk ();
	QCPP_DONEG ();
}
void ad_mammoth_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_run ();
	QCPP_DONEG ();
}
void ad_mammoth_dump ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_dump ();
	QCPP_DONEG ();
}
void ad_mammoth_range ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_range ();
	QCPP_DONEG ();
}
void ad_mammoth_phaseswitch ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_phaseswitch ();
	QCPP_DONEG ();
}
void ad_mammoth_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_mammoth_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_die ();
	QCPP_DONEG ();
}
void ad_mammoth_wakeframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_wakeframe (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_mammoth_start ()
{
	float* const qg = qcvm->globals;
	qc::ad_mammoth_start (game::self ());
	QCPP_DONEG ();
}
void ad_monster_mammoth ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_mammoth (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
