// ad_mon_bossmammoth.cpp -- the game code of QuakeC's ad/ad_mon_bossmammoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Null_pain = 9732;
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
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	int ad_client = bi::checkclient ().ofs ();
	if (!ad_client)
	{
		return 0.0f;
	}
	if (!QI ((float)((int)E (ad_client)->flags & (int)qk::FL_CLIENT)))
	{
		return 0.0f;
	}
	if ((float)((int)E (ad_client)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return 0.0f;
	}
	if ((float)((int)E (ad_client)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
	{
		return 0.0f;
	}
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	if (!QI (qc::ad_infront (self, Ent (ad_client))))
	{
		return 0.0f;
	}
	self.set (&qfields::enemy, Ent (ad_client));
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	if (self->state == qk::ad_MM_LOCKED)
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_mon_bossmammoth.qc:264
void ad_mammoth_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_WaveSetupHP);
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		self.set (&qfields::health, self->ad_bosswaveqty);
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
	}
	else
	{
		self.set (&qfields::health, ((self->ad_bosswavetotal - self->ad_bosswave) + 1.0f) * self->ad_bosswaveqty);
		self.set (&qfields::ad_bosswavetrig, self->health - self->ad_bosswaveqty);
	}
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
}

// ad/ad_mon_bossmammoth.qc:290
float ad_mammoth_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_WaveCheck);
	const Ent self = game::self ();
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		self.set (&qfields::noise, qstr::empty);
		switch (qcpp_case (self->ad_bosswave))
		{
			case 1:
				self.set (&qfields::noise, self->noise1);
				break;
			case 2:
				self.set (&qfields::noise, self->noise2);
				break;
			case 3:
				self.set (&qfields::noise, self->noise3);
				break;
			case 4:
				self.set (&qfields::noise, self->noise4);
				break;
			case 5:
				self.set (&qfields::noise, self->ad_noise5);
				break;
		}
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		qc::ad_mammoth_WaveSetupHP (self);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_mon_bossmammoth.qc:316
void ad_mammoth_shieldon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_shieldon);
	// Grenades bounce off
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	// Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, 1.0f);
	// Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, 1.0f);
	// Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 1.0f);
	// Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 1.0f);
	// Reflect axe damage
	self.set (&qfields::ad_reflectaxe, 1.0f);
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	qc::sound (self, qk::ad_CHAN_FEET, qstr::mammoth_shield_on_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_bossmammoth.qc:331
void ad_mammoth_shieldoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_shieldoff);
	// Grenades can make contact
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// Allow nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 1.0f);
	// Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 1.0f);
	// Reflect axe damage
	self.set (&qfields::ad_reflectaxe, 1.0f);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	if (self->style == qk::ad_MM_PHASE3)
	{
		self.set (&qfields::ad_resist_cells, 0.5f);
		self.set (&qfields::ad_resist_rockets, 0.5f);
	}
	else
	{
		self.set (&qfields::ad_resist_cells, 0.75f);
		self.set (&qfields::ad_resist_rockets, 0.75f);
	}
	qc::sound (self, qk::ad_CHAN_FEET, qstr::mammoth_shield_off_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_bossmammoth.qc:347
void ad_mammothshield_finished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_finished);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
}

// ad/ad_mon_bossmammoth.qc:348
void ad_mammothshield_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_disable);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	}
}

// ad/ad_mon_bossmammoth.qc:349
void ad_mammothshield_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_enable);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
}

// ad/ad_mon_bossmammoth.qc:350
void ad_mammothshield_switchoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_switchoff);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	self.set (&qfields::model, qstr::empty);
	bi::setmodel (self, self->model);
}

// ad/ad_mon_bossmammoth.qc:358
void ad_mammothshield_update (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_update);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		qc::ad_mammothshield_switchoff (self);
		return;
	}
	if (!self->ad_part_emitter)
	{
		self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_FFIELD);
		self.set (&qfields::ad_spr_frame, qk::ad_PARTICLE_BURST_BLUE);
		// Bounding box volume
		self.set (&qfields::ad_part_vol, glm::vec3 (32.0f, 32.0f, 16.0f));
		// Medium amount of particles
		self.set (&qfields::ad_part_limit, 50.0f);
		// Longer lifetime
		self.set (&qfields::ad_part_life, 4.0f);
		// Top of mammoth body
		self.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 80.0f));
		// Move upwards ... gradually
		self.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
		self.set (&qfields::ad_part_emitter,
		          qc::ad_spawn_pemitter (self, self, self->ad_part_active, qk::ad_PARTICLE_START_ON));
	}
	if (self->ad_estate == qk::ad_ESTATE_DISABLE)
	{
		qc::ad_mammothshield_switchoff (self);
	}
	else if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		if (QCPP_SEQ (self->model, qstr::empty))
		{
			self.set (&qfields::model, E (self->owner)->ad_weaponglow);
			bi::setmodel (self, self->model);
			bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		}
		bi::setorigin (self, E (self->owner)->origin);
		self.set (&qfields::angles, E (self->owner)->angles);
		self.set (&qfields::frame, E (self->owner)->frame);
		if (E (self->owner)->state == qk::ad_MM_PAIN)
		{
			self.set (&qfields::alpha, qbi::random () * 0.800000012f);
		}
		else
		{
			self.set (&qfields::alpha, 0.699999988f + (qbi::random () * 0.300000012f));
		}
		if (self->alpha < 0.5f)
		{
			self.set (&qfields::alpha, 0.00999999978f);
		}
	}
	self.set (&qfields::think, game::Fn (fnum::ad_mammothshield_update));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_bossmammoth.qc:400
void ad_mammothshield_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothshield_setup);
	if (self->ad_attachment)
	{
		return;
	}
	self.set (&qfields::ad_attachment, bi::spawn ());
	self->ad_attachment.set (&qfields::owner, self);
	self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
	self->ad_attachment.set (&qfields::model, qstr::empty);
	self->ad_attachment.set (&qfields::origin, self->origin);
	self->ad_attachment.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	self->ad_attachment.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self->ad_attachment.set (&qfields::frame, 0.0f);
	self->ad_attachment.set (&qfields::skin, 0.0f);
	self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_mammothshield_update));
	self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_bossmammoth.qc:428
Ent ad_mammoth_devmarker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_devmarker);
	int ad_targ = bi::spawn ().ofs ();
	Ent (ad_targ).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (ad_targ).set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (Ent (ad_targ), Str (G->ad_MODEL_BROKEN));
	bi::setorigin (Ent (ad_targ), self->origin);
	bi::setsize (Ent (ad_targ), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	return Ent (ad_targ);
}

// ad/ad_mon_bossmammoth.qc:441
void ad_mammoth_genericgibs (Ent self, float ad_genqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_genericgibs);
	self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_METAL);
	self.set (&qfields::ad_gib5mdl, qstr::progs_gib_metal1_mdl);
	qc::ad_ThrowGib (self, 15.0f, ad_genqty + qbi::rint (qbi::random () * ad_genqty));
}

// ad/ad_mon_bossmammoth.qc:450
void ad_mammoth_uniquegibs (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_uniquegibs);
	if (self->state == qk::ad_MM_PHASE2_3)
	{
		// Front light panel
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_mammoth1_mdl);
		// Corner chunk 1
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_mammoth2_mdl);
		// Arm piece
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_mammoth3_mdl);
		// Front light panel
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_mammoth4_mdl);
		// Arm piece
		self.set (&qfields::ad_gib5mdl, qstr::progs_gib_mammoth5_mdl);
		// Extra corners
		qc::ad_ThrowGib (self, 12.0f, 2.0f);
		// two arms
		qc::ad_ThrowGib (self, 13.0f, 1.0f);
		qc::ad_ThrowGib (self, 15.0f, 1.0f);
	}
	else if (self->state == qk::ad_MM_DEATH)
	{
		// Back panel
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_mammoth6_mdl);
		// Feet jet
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_mammoth7_mdl);
		// Grenade panel
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_mammoth8_mdl);
		// Corner chunk 2
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_mammoth9_mdl);
		// Back Fan
		self.set (&qfields::ad_gib5mdl, qstr::progs_gib_mammoth10_mdl);
		// three feet
		qc::ad_ThrowGib (self, 12.0f, 2.0f);
		// grenade panel + corners
		qc::ad_ThrowGib (self, 13.0f, 1.0f);
		qc::ad_ThrowGib (self, 14.0f, 3.0f);
	}
	qc::ad_ThrowGib (self, 11.0f, 1.0f);
	qc::ad_ThrowGib (self, 12.0f, 1.0f);
	qc::ad_ThrowGib (self, 13.0f, 1.0f);
	qc::ad_ThrowGib (self, 14.0f, 1.0f);
	qc::ad_ThrowGib (self, 15.0f, 1.0f);
}

// ad/ad_mon_bossmammoth.qc:483
void ad_mammoth_smoke_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_smoke_think);
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + self->speed);
}

// ad/ad_mon_bossmammoth.qc:491
void ad_mammoth_spritesmoke (glm::vec3 ad_smorg, glm::vec3 ad_smdir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_spritesmoke);
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	if (G->ad_ext_dppart != 0.0f)
	{
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setorigin (G->ad_newmis, ad_smorg);
	bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_SMOKE));
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// Slightly transparent
	G->ad_newmis.set (&qfields::alpha, 0.850000024f);
	// Additive blending
	G->ad_newmis.set (&qfields::effects, 32.0f);
	// Total frames
	G->ad_newmis.set (&qfields::count, 6.0f);
	// Frame speed
	G->ad_newmis.set (&qfields::speed, 0.0500000007f);
	// Move downward
	G->ad_newmis.set (&qfields::velocity, ad_smdir);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_mammoth_smoke_think));
	G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
}

// ad/ad_mon_bossmammoth.qc:520
void ad_mammoth_jet (Ent self, float ad_start_angle, float ad_curr_angle, float ad_rnd_smoke)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_jet);
	glm::vec3 ad_feetangle = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_feetangle.y = (self->angles.y + ad_start_angle) + (ad_curr_angle * qk::ad_MM_FEETANGLE);
	bi::makevectors (ad_feetangle);
	glm::vec3 ad_feetvec = (self->origin + (G->v_forward * qk::ad_MM_FEETHORZ)) + (G->v_up * qk::ad_MM_FEETVERT);
	glm::vec3 ad_feetdest = (ad_feetvec + (G->v_forward * qk::ad_MM_FEETHORZ)) + ((G->v_up * qk::ad_MM_FEETVERT) * 4.0f);
	float t1 = qbi::random () * 2.0f;
	float t2 = 0.5f + qbi::random ();
	qc::ad_particle_stream (self, ad_feetvec, ad_feetdest, t1, t2, 1.0f + qbi::random (), 6.0f, qk::ad_PARTICLE_BURST_YELLOW);
	if (qbi::random () < ad_rnd_smoke)
	{
		ad_feetdest = ad_feetdest + ((G->v_up * qk::ad_MM_FEETVERT) * 2.0f);
		qc::ad_particle_DPsmoke (ad_feetvec, ad_feetdest, 1.0f, 3.0f, 2.0f, 7.0f);
		ad_feetdest = G->v_forward + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * (200.0f + (qbi::random () * 100.0f)));
		qc::ad_mammoth_spritesmoke (ad_feetvec + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 10.0f), ad_feetdest);
	}
}

// ad/ad_mon_bossmammoth.qc:547
void ad_mammoth_jeteffects (Ent self, float ad_jet_frame, float ad_smoke_override)
{
	const FnFrame frame (fnum::ad_mammoth_jeteffects);
	qc::ad_mammoth_jet (self, self->ad_meleeoffset.x, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet (self, self->ad_meleeoffset.y, ad_jet_frame, ad_smoke_override);
	qc::ad_mammoth_jet (self, self->ad_meleeoffset.z, ad_jet_frame, ad_smoke_override);
}

// ad/ad_mon_bossmammoth.qc:560
void ad_mammoth_frontlight (Ent self, float ad_litchance, float ad_litvolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_frontlight);
	if (ad_litchance <= 0.0f)
	{
		ad_litchance = qbi::random ();
	}
	if (ad_litchance < 0.200000003f)
	{
		self.set (&qfields::noise, qstr::mammoth_front_light3_wav);
	}
	else if (ad_litchance < 0.699999988f)
	{
		self.set (&qfields::noise, qstr::mammoth_front_light2_wav);
	}
	else
	{
		self.set (&qfields::noise, qstr::mammoth_front_light1_wav);
	}
	if (ad_litvolume <= 0.0f)
	{
		ad_litvolume = 0.25f + (qbi::random () * 0.649999976f);
	}
	if (ad_litvolume > 1.0f)
	{
		ad_litvolume = 1.0f;
	}
	qc::sound (self, qk::CHAN_AUTO, self->noise, ad_litvolume, qk::ad_ATTN_FEET);
}

// ad/ad_mon_bossmammoth.qc:575
void ad_mammoth_lightning (Ent self, glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_lightning);
	glm::vec3 ad_randvec = qc::ad_vecrand (0.0f, 16.0f, 1.0f);
	glm::vec3 ad_startvec = (self->origin + ad_offset) + ad_randvec;
	ad_randvec = qc::ad_vecrand (0.0f, 50.0f, 1.0f);
	ad_randvec.z = ad_randvec.z + (qbi::random () * 25.0f);
	glm::vec3 ad_finishvec = qbi::normalize (ad_randvec);
	bi::traceline (ad_startvec, ad_startvec + (ad_finishvec * 600.0f), 0.0f, self);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), ad_startvec.x);
	qc::WriteCoord (to::everyoneLossy (), ad_startvec.y);
	qc::WriteCoord (to::everyoneLossy (), ad_startvec.z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	if (qbi::random () < 0.5f)
	{
		qc::sound (self, qk::CHAN_BODY, qstr::mammoth_elec_arch1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_BODY, qstr::mammoth_elec_arch2_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_bossmammoth.qc:607
void ad_mammoth_plasmabolt (Ent self, glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_plasmabolt);
	bi::makevectors (self->angles);
	glm::vec3 ad_randvec = qc::ad_vecrand (0.0f, 16.0f, 1.0f);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = (v0 + qc::ad_attack_vector (ad_offset)) + ad_randvec;
	ad_randvec = qc::ad_vecrand (0.0f, 50.0f, 1.0f);
	glm::vec3 ad_dir = qbi::normalize (ad_randvec);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_MAMMOTHLAZ + (qbi::random () * qk::ad_SPEED_MAMMOTHLAZSKILL));
	qc::ad_launch_plasma (self, ad_org, ad_dir, qk::ad_CT_MONMAMMOTH, self->ad_attack_speed);
}

// ad/ad_mon_bossmammoth.qc:627
void ad_mammoth_explosions (Ent self, float ad_expl_type, float ad_expl_high, float ad_expl_size, float ad_expl_silent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_explosions);
	int ad_expl_wav;
	glm::vec3 ad_expl_vec = QV (77253); // (read before written on a path: the VM's slot)
	if (ad_expl_type == qk::ad_MM_EXPL_LEFT)
	{
		ad_expl_vec = glm::vec3 (30.0f, 38.0f, 0.0f);
	}
	else if (ad_expl_type == qk::ad_MM_EXPL_RIGHT)
	{
		ad_expl_vec = glm::vec3 (30.0f, -38.0f, 0.0f);
	}
	else if (ad_expl_type == qk::ad_MM_EXPL_MIDL)
	{
		ad_expl_vec = glm::vec3 (28.0f, 16.0f, 0.0f);
	}
	else if (ad_expl_type == qk::ad_MM_EXPL_MIDC)
	{
		ad_expl_vec = glm::vec3 (28.0f, 0.0f, 0.0f);
	}
	else if (ad_expl_type == qk::ad_MM_EXPL_MIDR)
	{
		ad_expl_vec = glm::vec3 (28.0f, -16.0f, 0.0f);
	}
	ad_expl_vec.y = ad_expl_vec.y + (qc::ad_crandom () * 8.0f);
	float t0 = ad_expl_vec.z + ad_expl_high;
	ad_expl_vec.z = t0 + (qc::ad_crandom () * 8.0f);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_expl_org = v0 + qc::ad_attack_vector (ad_expl_vec);
	if (ad_expl_size == 1.0f)
	{
		ad_expl_wav = qstr::mammoth_explode_major_wav.id ();
	}
	else
	{
		ad_expl_wav = qstr::mammoth_explode_minor_wav.id ();
	}
	if (ad_expl_silent != 0.0f)
	{
		ad_expl_wav = qstr::empty.id ();
	}
	if (ad_expl_size == 1.0f)
	{
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, ad_expl_org, Str (ad_expl_wav));
		qc::ad_SpawnProjectileSmoke (ad_expl_org, 150.0f, 50.0f, 150.0f);
		if (!(qbi::random () < 0.699999988f))
		{
			return;
		}
		qc::ad_particle_dust (self, ad_expl_org, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
		return;
	}
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_MED, ad_expl_org, Str (ad_expl_wav));
}

// ad/ad_mon_bossmammoth.qc:672
void ad_mammoth_tiltbody (Ent self, float ad_startblock, float ad_endblock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_tiltbody);
	float ad_bodytilt;
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	glm::vec3 ad_idealvec = QV (OFS_RETURN) - self->origin;
	glm::vec3 ad_idealang = bi::vectoangles (ad_idealvec);
	ad_idealang.z = 0.0f;
	if (ad_idealang.x > 180.0f)
	{
		// if (ad_idealang_x < (360 - ad_MM_ATTACKANGLE))
		if (ad_idealang.x < 325.0f)
		{
			// ad_idealang_x = 360 - ad_MM_ATTACKANGLE;
			ad_idealang.x = 325.0f;
		}
		self.set (&qfields::ad_attack_angle, 360.0f - ad_idealang.x);
	}
	else
	{
		if (ad_idealang.x > qk::ad_MM_ATTACKANGLE)
		{
			ad_idealang.x = qk::ad_MM_ATTACKANGLE;
		}
		self.set (&qfields::ad_attack_angle, 0.0f - ad_idealang.x);
	}
	self.set (&qfields::finalangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (self, fld::finalangle_y, 597468, ad_idealang.y);
	bi::makevectors (self->finalangle);
	float ad_startperc = 1.0f / (ad_startblock + 1.0f);
	float ad_endperc = 1.0f / (qk::ad_MM_ANIMBLOCK - ad_endblock);
	if (self->ad_walkframe < ad_startblock)
	{
		ad_bodytilt = (self->ad_walkframe + 1.0f) * ad_startperc;
		QSETF (self, fld::finalangle, 597484, ad_bodytilt * self->ad_attack_angle);
	}
	else if (self->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
	{
		QSETF (self, fld::finalangle, 597490, 0.0f);
	}
	else if (self->ad_walkframe > ad_endblock)
	{
		ad_bodytilt = (qk::ad_MM_ANIMBLOCK - self->ad_walkframe) * ad_endperc;
		QSETF (self, fld::finalangle, 597501, ad_bodytilt * self->ad_attack_angle);
	}
	else
	{
		QSETF (self, fld::finalangle, 597506, 0.0f - self->ad_attack_angle);
	}
	self.set (&qfields::ideal_yaw, self->finalangle.y);
	bi::ChangeYaw ();
	self.set (&qfields::angles, self->finalangle);
	self.set (&qfields::fixangle, 1.0f);
}

// ad/ad_mon_bossmammoth.qc:737
float ad_mammoth_CheckTether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_CheckTether);
	float ad_currentdist = qbi::vlen (self->origin - E (self->ad_movelast)->origin);
	if (ad_currentdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	int t0 = QI (qc::ad_infront (self, self->ad_movelast));
	if (QF (t0) != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (self, Ent (QI (qc::ad_SUB_entEnemyTarget (self).bits ())));
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_mon_bossmammoth.qc:756
void ad_mammothCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammothCheckAttack);
	const Ent self = game::self ();
	glm::vec3 ad_armorg;
	F (OFS_RETURN) = qc::ad_mammoth_WaveCheck ();
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	if (E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET)
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (self).bits ();
	F (OFS_PARM1) = 1.0f;
	QCPP_CALL (597560, 2, game::entrySelf<qc::ad_range_distance>);
	self.set (&qfields::ad_enemydist, F (OFS_RETURN));
	if (qc::ad_HazardProjectile_CheckLimit (G->self, self->ad_proj_attqty.z) != 0.0f)
	{
		if (self->ad_enemydist < qk::ad_MONAI_MELEEMAMMOTH)
		{
			self.set (&qfields::ad_attack_state, qk::AS_MELEE);
			return;
		}
	}
	self.set (&qfields::ad_attack_sidedeny, 0.0f);
	if (!QI (G->ad_enemy_vis))
	{
		glm::vec3 v0 = E (self->enemy)->origin;
		glm::vec3 ad_eorg = v0 + E (self->enemy)->view_ofs;
		bi::makevectors (self->angles);
		if (self->style == qk::ad_MM_PHASE3)
		{
			v0 = self->origin;
			ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, 24.0f, 46.0f));
		}
		else
		{
			v0 = self->origin;
			ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, 38.0f, 46.0f));
		}
		bi::traceline (ad_armorg, ad_eorg, 1.0f, G->self);
		if (G->trace_fraction == 1.0f)
		{
			G->ad_enemy_vis = 1.0f;
		}
		else
		{
			if (self->style == qk::ad_MM_PHASE3)
			{
				v0 = self->origin;
				ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, -24.0f, 46.0f));
			}
			else
			{
				v0 = self->origin;
				ad_armorg = v0 + qc::ad_attack_vector (glm::vec3 (30.0f, -38.0f, 46.0f));
			}
			bi::traceline (ad_armorg, ad_eorg, 1.0f, G->self);
			if (G->trace_fraction == 1.0f)
			{
				G->ad_enemy_vis = 1.0f;
			}
		}
		if (G->ad_enemy_vis != 0.0f)
		{
			self.set (&qfields::ad_attack_sidedeny, 1.0f);
		}
	}
	if ((self->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		if (qc::ad_mammoth_CheckTether (self) || (self->ad_enemydist < qk::ad_MONAI_RANGEMAMMOTH))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
	}
	if (qc::ad_mammoth_CheckTether (self) != 0.0f)
	{
		return;
	}
	if ((G->ad_enemy_range >= qk::RANGE_MID) || (!G->ad_enemy_vis))
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_mon_bossmammoth.qc:844
void ad_mammoth_laser (Ent self, glm::vec3 ad_offset, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_laser);
	float ad_sideoff;
	int t0;
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_offset);
	if (ad_side < 0.0f)
	{
		if (self->ad_attack_offset.x <= 0.0f)
		{
			t0 = QI (3.0f + qbi::random ());
			ad_sideoff = ad_side * (QF (t0) + qbi::random ());
			QSETF (self, fld::ad_attack_offset_x, 597697, ad_sideoff);
		}
		else
		{
			ad_sideoff = self->ad_attack_offset.x;
		}
	}
	else if (self->ad_attack_offset.y <= 0.0f)
	{
		t0 = QI (3.0f + qbi::random ());
		ad_sideoff = ad_side * (QF (t0) + qbi::random ());
		QSETF (self, fld::ad_attack_offset_y, 597710, ad_sideoff);
	}
	else
	{
		ad_sideoff = self->ad_attack_offset.y;
	}
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	glm::vec3 ad_dir = (QV (OFS_RETURN) + (G->v_up * 12.0f)) + (G->v_right * ad_sideoff);
	glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
	QSETF (self, fld::ad_attack_speed, 597724, qk::ad_SPEED_MAMMOTHLAZ + (G->ad_skill * qk::ad_SPEED_MAMMOTHLAZSKILL));
	if (self->ad_attack_rage != 0.0f)
	{
		if ((G->ad_skill <= qk::ad_SKILL_HARD) || (self->state == qk::ad_MM_ATTACKLASER1))
		{
			self.set (&qfields::ad_attack_sidestep, self->ad_walkframe);
		}
		if (self->ad_walkframe == self->ad_attack_sidestep)
		{
			v0 = qc::ad_SUB_orgEnemyTarget (self);
			int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN, qc::ad_SUB_Tracking (self, v0, ad_offset, Ent (t90), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
		}
		else
		{
			int t91 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN,
			       qc::ad_SUB_Tracking (self, self->ad_attack_track, ad_offset, Ent (t91), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
		}
		ad_vec = qbi::normalize (self->ad_attack_track - ad_org);
	}
	qc::ad_launch_projectile (self, ad_org, ad_vec, qk::ad_CT_PROJ_LASER, self->ad_attack_speed);
}

// ad/ad_mon_bossmammoth.qc:917
void ad_mammoth_rocket (Ent self, glm::vec3 ad_offset, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_rocket);
	float ad_sideoff;
	int t0;
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::mammoth_rocket_fire_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_MAMMOTHROCK + (G->ad_skill * qk::ad_SPEED_MAMMOTHROCKSKILL));
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_offset);
	if (ad_side < 0.0f)
	{
		if (self->ad_attack_offset.x <= 0.0f)
		{
			t0 = QI (3.0f + qbi::random ());
			ad_sideoff = ad_side * (QF (t0) + qbi::random ());
			QSETF (self, fld::ad_attack_offset_x, 597808, ad_sideoff);
		}
		else
		{
			ad_sideoff = self->ad_attack_offset.x;
		}
	}
	else if (self->ad_attack_offset.y <= 0.0f)
	{
		t0 = QI (3.0f + qbi::random ());
		ad_sideoff = ad_side * (QF (t0) + qbi::random ());
		QSETF (self, fld::ad_attack_offset_y, 597821, ad_sideoff);
	}
	else
	{
		ad_sideoff = self->ad_attack_offset.y;
	}
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	glm::vec3 ad_dir = QV (OFS_RETURN) + (G->v_right * ad_sideoff);
	glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
	qc::ad_Launch_Missile (self, ad_org, ad_vec, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_MAMMOTH, self->ad_attack_speed);
}

// ad/ad_mon_bossmammoth.qc:959
void ad_mammoth_grenade (Ent self, glm::vec3 ad_offset, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_grenade);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	int t3 = QI (qc::ad_crandom () * 32.0f);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_PLAYGRENADE + QF (t3));
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_offset);
	glm::vec3 ad_eorg = qc::ad_SUB_orgEnemyTarget (self);
	float ad_enemy_vlen = qbi::vlen (ad_eorg - self->origin);
	glm::vec3 ad_torg = self->origin + (G->v_forward * ad_enemy_vlen);
	t3 = QI (qc::ad_crandom () * 16.0f);
	ad_torg.z = ad_eorg.z + QF (t3);
	ad_torg = ad_torg + (G->v_right * (ad_side * 8.0f));
	float ad_targetang = qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, self->origin, ad_torg, self->ad_attack_speed);
	glm::vec3 ad_ang = bi::vectoangles (ad_torg - ad_org);
	// Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	bi::makevectors (ad_ang);
	glm::vec3 ad_dir = G->v_forward * self->ad_attack_speed;
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_GLMON);
}

// ad/ad_mon_bossmammoth.qc:1002
void ad_mammoth_coreattack (Ent self, glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_coreattack);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_offset);
	glm::vec3 ad_dir = qc::ad_SUB_orgEnemyTarget (self);
	glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_MAMMOTHLAZ + (G->ad_skill * qk::ad_SPEED_MAMMOTHLAZSKILL));
	if (G->ad_skill >= qk::ad_SKILL_HARD)
	{
		if (G->ad_skill <= qk::ad_SKILL_HARD)
		{
			self.set (&qfields::ad_attack_sidestep, self->ad_walkframe);
		}
		if (self->ad_walkframe == self->ad_attack_sidestep)
		{
			v0 = qc::ad_SUB_orgEnemyTarget (self);
			int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN, qc::ad_SUB_Tracking (self, v0, ad_offset, Ent (t90), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
		}
		else
		{
			int t91 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			QSETV (OFS_RETURN,
			       qc::ad_SUB_Tracking (self, self->ad_attack_track, ad_offset, Ent (t91), self->ad_attack_speed));
			self.set (&qfields::ad_attack_track, QV (OFS_RETURN));
		}
		ad_vec = qbi::normalize (self->ad_attack_track - ad_org);
	}
	qc::ad_launch_projectile (self, ad_org, ad_vec, qk::ad_CT_PROJ_RICLASER, self->ad_attack_speed);
}

// ad/ad_mon_bossmammoth.qc:1040
void ad_mammoth_jetdump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_jetdump);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (glm::vec3 (0.0f, 0.0f, -24.0f));
	glm::vec3 ad_torg = qc::ad_SUB_orgEnemyTarget (self);
	int t3 = QI (qc::ad_crandom () * 64.0f);
	ad_torg.x = ad_torg.x + QF (t3);
	t3 = QI (qc::ad_crandom () * 64.0f);
	ad_torg.y = ad_torg.y + QF (t3);
	float ad_targetang = qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, ad_org, ad_torg, qk::ad_SPEED_FLAME);
	glm::vec3 ad_ang = bi::vectoangles (ad_torg - ad_org);
	// Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	bi::makevectors (ad_ang);
	v0 = G->v_forward * (1.0f + (qbi::random () * 0.5f));
	t3 = QI (qc::ad_crandom () * 0.100000001f);
	glm::vec3 ad_dir = (v0 + (G->v_right * QF (t3))) * qk::ad_SPEED_FLAME;
	qc::ad_Launch_Flame (self, ad_org, ad_dir, qk::ad_FLAME_RED, -1.0f, -1.0f, qk::ad_SPEED_FLAME);
}

// ad/ad_mon_bossmammoth.qc:1070
void ad_mammoth_jetexplosion (Ent self, float ad_fireqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_jetexplosion);
	if (ad_fireqty <= 0.0f)
	{
		return;
	}
	float ad_fire_loop = ad_fireqty;
	while (frame.turn () && (ad_fire_loop > 0.0f))
	{
		ad_fire_loop = ad_fire_loop - 1.0f;
		glm::vec3 ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
		ad_ang.y = qbi::rint (qbi::random () * 360.0f);
		bi::makevectors (ad_ang);
		glm::vec3 ad_torg = self->origin + (G->v_forward * (10.0f + (qbi::random () * 10.0f)));
		ad_torg.z = ad_torg.z + (qbi::random () * 16.0f);
		float ad_targetang = qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, self->origin, ad_torg, qk::ad_SPEED_FLAME);
		ad_ang = bi::vectoangles (ad_torg - self->origin);
		// Negative = upwards angle
		ad_ang.x = 0.0f - ad_targetang;
		bi::makevectors (ad_ang);
		glm::vec3 ad_dir = (G->v_forward * (0.5f + (qbi::random () * 0.5f))) * qk::ad_SPEED_FLAME;
		float ad_fire_time = 8.0f + (qbi::random () * 8.0f);
		qc::ad_Launch_Flame (self, self->origin, ad_dir, qk::ad_FLAME_RED, -1.0f, ad_fire_time, qk::ad_SPEED_FLAME);
	}
}

// ad/ad_mon_bossmammoth.qc:1104
void ad_mammoth_firewreck (Ent self, float ad_fireqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_firewreck);
	float ad_fire_loop = ad_fireqty;
	while (frame.turn () && (ad_fire_loop > 0.0f))
	{
		ad_fire_loop = ad_fire_loop - 1.0f;
		glm::vec3 v0 = self->origin;
		v0 = v0 + (glm::vec3 (24.0f, 24.0f, 0.0f) * qc::ad_crandom ());
		glm::vec3 ad_org = v0 + (glm::vec3 (0.0f, 0.0f, 8.0f) * qbi::random ());
		float ad_fire_time = 16.0f + (qbi::random () * 8.0f);
		// ad_Launch_Flame (self, ad_org, '0 0 0', ad_FLAME_RED, -1, ad_fire_time, 0);
		qc::ad_Launch_Flame (self, ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, -1.0f, ad_fire_time, 0.0f);
	}
}

// ad/ad_mon_bossmammoth.qc:1124
void ad_mammoth_fireprojectile (Ent self, float ad_proj_type, glm::vec3 ad_body_offset, float ad_robotside)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_fireprojectile);
	glm::vec3 ad_bodyorg;
	if (ad_proj_type == qk::ad_MM_PROJGREN)
	{
		ad_bodyorg = ad_body_offset;
	}
	else
	{
		ad_bodyorg = qc::ad_mathlib_vectorotateY (ad_body_offset, self->ad_attack_angle);
	}
	if (ad_proj_type == qk::ad_MM_PROJLASER)
	{
		qc::ad_mammoth_laser (self, ad_bodyorg, ad_robotside);
		return;
	}
	if (ad_proj_type == qk::ad_MM_PROJROCK)
	{
		qc::ad_mammoth_rocket (self, ad_bodyorg, ad_robotside);
		return;
	}
	if (ad_proj_type == qk::ad_MM_PROJGREN)
	{
		qc::ad_mammoth_grenade (self, ad_bodyorg, ad_robotside);
		return;
	}
	if (ad_proj_type == qk::ad_MM_PROJCORE)
	{
		qc::ad_mammoth_coreattack (self, ad_bodyorg);
	}
}

// ad/ad_mon_bossmammoth.qc:1147
void ad_mammoth_frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_frame);
	if (E (G->self)->style != qk::ad_MM_PHASE4)
	{
		if (E (G->self)->health < 1.0f)
		{
			return;
		}
		qc::ad_mammoth_jeteffects (game::self (), E (G->self)->ad_walkframe, 0.25f);
		if (E (G->self)->ad_waitmin3 < G->time)
		{
			game::self ().set (&qfields::ad_waitmin3, G->time + 1.29999995f);
			qc::sound (G->self, qk::CHAN_AUTO, qstr::mammoth_idledrone2_wav, E (G->self)->volume, qk::ATTN_NORM);
		}
	}
	QSETF (G->self, fld::nextthink, 598161, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_mammoth_frame));
	if (qc::ad_mammoth_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	if ((E (G->self)->state == qk::ad_MM_STAND) || (E (G->self)->state == qk::ad_MM_WALK) ||
	    (E (G->self)->state == qk::ad_MM_RUN))
	{
		if ((E (G->self)->ad_walkframe == 5.0f) || (E (G->self)->ad_walkframe == 8.0f) ||
		    (E (G->self)->ad_walkframe == 12.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
		}
		// if (self.style == ad_MM_PHASE1) self.frame = $runA1 + self.ad_walkframe;
		if (E (G->self)->style == qk::ad_MM_PHASE1)
		{
			game::self ().set (&qfields::frame, 111.0f + E (G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE2) self.frame = $runB1 + self.ad_walkframe;
		}
		else if (E (G->self)->style == qk::ad_MM_PHASE2)
		{
			game::self ().set (&qfields::frame, 221.0f + E (G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE3) self.frame = ($runC1 + self.ad_walkframe) - $blank2;
		}
		else if (E (G->self)->style == qk::ad_MM_PHASE3)
		{
			game::self ().set (&qfields::frame, (277.0f + E (G->self)->ad_walkframe) - 256.0f);
		}
		else
		{
			bi::dprint (qstr::movement_phase_not_detected_nl);
		}
		QSETF (G->self, fld::ad_walkframe, 598229, E (G->self)->ad_walkframe + 1.0f);
	}
	if (E (G->self)->state == qk::ad_MM_STAND)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
		if ((E (G->self)->velocity.x == 0.0f) && (E (G->self)->velocity.y == 0.0f))
		{
			if (E (G->self)->ad_attack_timer < G->time)
			{
				game::self ().set (&qfields::ad_attack_timer, G->time + 1.0f);
				if (E (G->self)->lip < 1.0f)
				{
					game::self ().set (&qfields::lip, 1.0f);
				}
				else
				{
					game::self ().set (&qfields::lip, -1.0f);
				}
				QSETF (G->self, fld::velocity_z, 598261, 4.0f * E (G->self)->lip);
			}
		}
		else
		{
			game::self ().set (&qfields::velocity, E (G->self)->velocity * E (G->self)->ad_velocityfriction);
			if ((E (G->self)->velocity.x > -5.0f) && (E (G->self)->velocity.x < 5.0f))
			{
				QSETF (G->self, fld::velocity, 598276, 0.0f);
			}
			if ((E (G->self)->velocity.y > -5.0f) && (E (G->self)->velocity.y < 5.0f))
			{
				QSETF (G->self, fld::velocity_y, 598285, 0.0f);
			}
			if ((E (G->self)->velocity.z > -5.0f) && (E (G->self)->velocity.z < 5.0f))
			{
				QSETF (G->self, fld::velocity_z, 598294, 0.0f);
			}
			QSETF (G->self, fld::ad_attack_finished, 598297, G->time + 0.300000012f);
		}
		if (qc::ad_mammoth_FindTarget (game::self ()) != 0.0f)
		{
			qc::ad_FoundTarget (game::self ());
		}
	}
	else
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if ((E (G->self)->state == qk::ad_MM_WALK) || (E (G->self)->state == qk::ad_MM_RUN))
	{
		if (E (G->self)->state == qk::ad_MM_WALK)
		{
			if (qc::ad_mammoth_CheckTether (game::self ()) != 0.0f)
			{
				qc::ad_ai_walk (0.0f);
				qc::ad_ai_face (game::self ());
			}
			else
			{
				qc::ad_ai_walk (6.0f);
			}
		}
		else
		{
			if (qc::ad_mammoth_CheckTether (game::self ()) != 0.0f)
			{
				qc::ad_ai_run (0.0f);
				qc::ad_ai_face (game::self ());
			}
			else
			{
				qc::ad_ai_run (6.0f);
			}
		}
	}
	else if (E (G->self)->state == qk::ad_MM_PHASE1_2)
	{
		if ((E (G->self)->ad_walkframe == 5.0f) || (E (G->self)->ad_walkframe == 7.0f) ||
		    (E (G->self)->ad_walkframe == 10.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 1.0f, 0.0f);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 0:
				qc::sound (G->self, qk::CHAN_BODY, qstr::mammoth_arms_start_wav, 1.0f, qk::ATTN_NORM);
				break;
			case 14:
				qc::ad_mammoth_frontlight (game::self (), 1.0f, 1.0f);
				break;
			case 15:
				qc::sound (G->self, qk::CHAN_BODY, qstr::mammoth_arms_finish_wav, 1.0f, qk::ATTN_NORM);
				break;
		}
		qc::ad_ai_face (game::self ());
		// self.frame = $switch1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 141.0f + E (G->self)->ad_walkframe);
		QSETF (G->self, fld::ad_walkframe, 598390, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
			game::self ().set (&qfields::style, qk::ad_MM_PHASE2);
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// Default resistance
			qc::ad_mammoth_shieldoff (game::self ());
			// Disable blue shield
			qc::ad_mammothshield_disable (game::self ());
		}
	}
	else if (E (G->self)->state == qk::ad_MM_PHASE2_3)
	{
		qc::ad_ai_face (game::self ());
		if (qbi::random () < 0.5f)
		{
			qc::ad_mammoth_lightning (game::self (), glm::vec3 (0.0f, 0.0f, 32.0f));
		}
		bi::makevectors (E (G->self)->angles);
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 0:
				game::self ().set (&qfields::ad_gibdir, qk::ad_MON_GIBFOUNTAIN);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_LEFT, 40.0f, 0.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_RIGHT, 52.0f, 1.0f, 0.0f);
				break;
			case 1:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_LEFT, 48.0f, 1.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 24.0f, 0.0f, 0.0f);
				break;
			case 2:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_RIGHT, 40.0f, 0.0f, 0.0f);
				break;
			case 3:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_RIGHT, 48.0f, 1.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDL, 24.0f, 0.0f, 0.0f);
				break;
			case 4:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 48.0f, 0.0f, 0.0f);
				break;
			case 5:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 64.0f, 1.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 32.0f, 0.0f, 0.0f);
				break;
			case 6:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 48.0f, 0.0f, 0.0f);
				break;
			case 7:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_RIGHT, 40.0f, 0.0f, 0.0f);
				break;
			case 8:
				qc::ad_mammoth_genericgibs (game::self (), 3.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_RIGHT, 48.0f, 1.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDL, 32.0f, 0.0f, 0.0f);
				break;
			case 9:
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_LEFT, 40.0f, 0.0f, 0.0f);
				break;
			case 10:
				qc::ad_mammoth_genericgibs (game::self (), 6.0f);
				qc::ad_mammoth_uniquegibs (game::self ());
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_LEFT, 50.0f, 1.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 48.0f, 0.0f, 0.0f);
				// SWITCH model
				bi::setmodel (G->self, E (G->self)->ad_mdl2);
				// Restore BB size
				bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
				qc::ad_mammoth_jetexplosion (game::self (), E (G->self)->ad_attack_expflame * 0.5f);
				break;
			case 11:
				qc::ad_mammothshield_finished (game::self ());
				qc::ad_mammoth_genericgibs (game::self (), 3.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 72.0f, 0.0f, 0.0f);
				qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDL, 48.0f, 1.0f, 0.0f);
				break;
		}
		if (E (G->self)->ad_walkframe >= 10.0f)
		{
			// self.frame = ($swapB1 + self.ad_walkframe) - $blank2;
			game::self ().set (&qfields::frame, (257.0f + E (G->self)->ad_walkframe) - 256.0f);
			// else self.frame = $swapA1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 241.0f + E (G->self)->ad_walkframe);
		}
		QSETF (G->self, fld::ad_walkframe, 598592, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
			game::self ().set (&qfields::style, qk::ad_MM_PHASE3);
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// Phase 3 resistance setup
			qc::ad_mammoth_shieldoff (game::self ());
		}
	}
	else if (E (G->self)->state == qk::ad_MM_ATTACKDUMP)
	{
		if (E (G->self)->style != qk::ad_MM_PHASE3)
		{
			if ((E (G->self)->ad_walkframe == 5.0f) || (E (G->self)->ad_walkframe == 7.0f) ||
			    (E (G->self)->ad_walkframe == 9.0f) || (E (G->self)->ad_walkframe == 11.0f))
			{
				qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
			}
		}
		qc::ad_ai_face (game::self ());
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::mammoth_flame_attack_wav, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			if ((E (G->self)->ad_walkframe >= 3.0f) && (E (G->self)->ad_walkframe <= 16.0f))
			{
				if (E (G->self)->ad_walkframe < 16.0f)
				{
					qc::sound (G->self, qk::CHAN_WEAPON, qstr::mammoth_flame_fire_wav, 1.0f, qk::ATTN_NORM);
				}
				else
				{
					qc::sound (G->self, qk::CHAN_WEAPON, qstr::mammoth_flame_explode_wav, 1.0f, qk::ATTN_NORM);
				}
				qc::ad_mammoth_jetdump (game::self ());
			}
			// if (self.style == ad_MM_PHASE1) self.frame = $dumpA1 + self.ad_walkframe;
		}
		if (E (G->self)->style == qk::ad_MM_PHASE1)
		{
			game::self ().set (&qfields::frame, 91.0f + E (G->self)->ad_walkframe);
			// else if (self.style == ad_MM_PHASE2) self.frame = $dumpB1 + self.ad_walkframe;
		}
		else if (E (G->self)->style == qk::ad_MM_PHASE2)
		{
			game::self ().set (&qfields::frame, 161.0f + E (G->self)->ad_walkframe);
			// else self.frame = ($dumpC1 + self.ad_walkframe) - $blank2;
		}
		else
		{
			game::self ().set (&qfields::frame, (327.0f + E (G->self)->ad_walkframe) - 256.0f);
		}
		QSETF (G->self, fld::ad_walkframe, 598687, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
		}
	}
	else if (E (G->self)->state == qk::ad_MM_ATTACKLASER1)
	{
		if ((E (G->self)->ad_walkframe == 4.0f) || (E (G->self)->ad_walkframe == 7.0f) ||
		    (E (G->self)->ad_walkframe == 12.0f) || (E (G->self)->ad_walkframe == 15.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
		}
		qc::ad_mammoth_tiltbody (game::self (), 4.0f, 15.0f);
		if (G->ad_skill >= qk::ad_SKILL_HARD)
		{
			game::self ().set (&qfields::ad_attack_rage, 1.0f);
			game::self ().set (&qfields::ad_attack_sidestep, 4.0f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_rage, 0.0f);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 4:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (30.0f, 38.0f, 40.0f), 1.0f);
				break;
			case 7:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (30.0f, 38.0f, 52.0f), 1.0f);
				break;
			case 12:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (30.0f, -38.0f, 40.0f), -1.0f);
				break;
			case 15:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (30.0f, -38.0f, 52.0f), -1.0f);
				break;
		}
		// self.frame = $laserA1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 51.0f + E (G->self)->ad_walkframe);
		QSETF (G->self, fld::ad_walkframe, 598765, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			QSETF (G->self, fld::angles, 598770, 0.0f);
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
		}
	}
	else if (E (G->self)->state == qk::ad_MM_ATTACKLASER2)
	{
		if ((E (G->self)->ad_walkframe > 6.0f) && (E (G->self)->ad_walkframe < 13.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
		}
		qc::ad_mammoth_tiltbody (game::self (), 6.0f, 15.0f);
		if (G->ad_skill >= qk::ad_SKILL_HARD)
		{
			game::self ().set (&qfields::ad_attack_rage, 1.0f);
			game::self ().set (&qfields::ad_attack_sidestep, 7.0f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_rage, 0.0f);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 7:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, 38.0f, 52.0f), 1.0f);
				break;
			case 8:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, -38.0f, 52.0f), -1.0f);
				break;
			case 9:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, 38.0f, 40.0f), 1.0f);
				break;
			case 10:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, -38.0f, 40.0f), -1.0f);
				break;
			case 11:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, 38.0f, 52.0f), 1.0f);
				break;
			case 12:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, -38.0f, 52.0f), -1.0f);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, 38.0f, 40.0f), 1.0f);
				break;
			case 14:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJLASER, glm::vec3 (33.0f, -38.0f, 40.0f), -1.0f);
				break;
		}
		// self.frame = $laserB1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 71.0f + E (G->self)->ad_walkframe);
		QSETF (G->self, fld::ad_walkframe, 598869, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			QSETF (G->self, fld::angles, 598874, 0.0f);
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
		}
	}
	else if (E (G->self)->state == qk::ad_MM_ATTACKROCK1)
	{
		if ((E (G->self)->ad_walkframe == 3.0f) || (E (G->self)->ad_walkframe == 5.0f) ||
		    (E (G->self)->ad_walkframe == 13.0f) || (E (G->self)->ad_walkframe == 15.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
		}
		qc::ad_mammoth_tiltbody (game::self (), 3.0f, 15.0f);
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 2:
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::mammoth_rocket_load_wav, 1.0f, qk::ATTN_NORM);
				break;
			case 3:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (28.0f, 40.0f, 36.0f), 1.0f);
				break;
			case 5:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (28.0f, 42.0f, 54.0f), 1.0f);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (28.0f, -40.0f, 36.0f), -1.0f);
				break;
			case 15:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (26.0f, -40.0f, 54.0f), -1.0f);
				break;
		}
		// self.frame = $rocketA1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 181.0f + E (G->self)->ad_walkframe);
		QSETF (G->self, fld::ad_walkframe, 598950, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
		}
	}
	else if (E (G->self)->state == qk::ad_MM_ATTACKROCK2)
	{
		if ((((E (G->self)->ad_walkframe >= 4.0f) && (E (G->self)->ad_walkframe <= 8.0f)) ||
		     (E (G->self)->ad_walkframe >= 11.0f)) &&
		    (E (G->self)->ad_walkframe <= 15.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
		}
		qc::ad_mammoth_tiltbody (game::self (), 8.0f, 15.0f);
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 3:
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::mammoth_rocket_load_wav, 1.0f, qk::ATTN_NORM);
				break;
			case 11:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (14.0f, 48.0f, 56.0f), 1.0f);
				break;
			case 12:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (14.0f, -48.0f, 56.0f), -1.0f);
				break;
			case 13:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (20.0f, 48.0f, 38.0f), 1.0f);
				break;
			case 14:
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJROCK, glm::vec3 (20.0f, -48.0f, 38.0f), -1.0f);
				break;
		}
		// self.frame = $rocketB1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 201.0f + E (G->self)->ad_walkframe);
		QSETF (G->self, fld::ad_walkframe, 599029, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			game::self ().set (&qfields::state, qk::ad_MM_RUN);
		}
	}
	else
	{
		if ((E (G->self)->state == qk::ad_MM_ATTACKCORE1) || (E (G->self)->state == qk::ad_MM_ATTACKCORE2))
		{
			if (E (G->self)->ad_walkframe == 0.0f)
			{
				qc::sound (G->self, qk::CHAN_BODY, qstr::mammoth_core_attack_wav, 1.0f, qk::ATTN_NORM);
			}
			qc::ad_mammoth_tiltbody (game::self (), 5.0f, 25.0f);
			game::self ().set (&qfields::finalangle, glm::vec3 (30.0f, 0.0f, 56.0f));
			if (E (G->self)->state == qk::ad_MM_ATTACKCORE1)
			{
				game::self ().set (&qfields::ad_attack_frame, 8.0f);
				game::self ().set (&qfields::ad_attack_count, 12.0f);
				game::self ().set (&qfields::ad_attack_lifetime, E (G->self)->ad_attack_frame + E (G->self)->ad_attack_count);
				// self.ad_frame_box = ($coreA1 + self.ad_walkframe) - $blank2;
				game::self ().set (&qfields::ad_frame_box, (297.0f + E (G->self)->ad_walkframe) - 256.0f);
			}
			else
			{
				game::self ().set (&qfields::ad_attack_frame, 6.0f);
				game::self ().set (&qfields::ad_attack_count, 16.0f);
				game::self ().set (&qfields::ad_attack_lifetime, E (G->self)->ad_attack_frame + E (G->self)->ad_attack_count);
				// self.ad_frame_box = ($coreB1 + self.ad_walkframe) - $blank2;
				game::self ().set (&qfields::ad_frame_box, (377.0f + E (G->self)->ad_walkframe) - 256.0f);
			}
			if ((E (G->self)->ad_walkframe >= E (G->self)->ad_attack_frame) &&
			    (E (G->self)->ad_walkframe <= E (G->self)->ad_attack_lifetime))
			{
				QSETF (G->self,
				       fld::finalangle_y,
				       599105,
				       (E (G->self)->ad_walkframe - E (G->self)->ad_attack_frame) - (E (G->self)->ad_attack_count * 0.5f));
				if (E (G->self)->state == qk::ad_MM_ATTACKCORE2)
				{
					QSETF (G->self, fld::finalangle_y, 599112, 0.0f - E (G->self)->finalangle.y);
				}
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJCORE, E (G->self)->finalangle, 0.0f);
			}
			game::self ().set (&qfields::frame, E (G->self)->ad_frame_box);
			QSETF (G->self, fld::ad_walkframe, 599123, E (G->self)->ad_walkframe + 1.0f);
			if (E (G->self)->ad_walkframe >= qk::ad_MM_COREBLOCK)
			{
				game::self ().set (&qfields::state, qk::ad_MM_RUN);
				game::self ().set (&qfields::ad_walkframe, 0.0f);
			}
		}
		else if (E (G->self)->state == qk::ad_MM_ATTACKGREN1)
		{
			qc::ad_ai_face (game::self ());
			switch (qcpp_case (E (G->self)->ad_walkframe))
			{
				case 2:
					qc::sound (G->self, qk::CHAN_WEAPON, qstr::mammoth_grenade_load_wav, 1.0f, qk::ATTN_NORM);
					break;
				case 6:
					qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (30.0f, 12.0f, 88.0f), 1.0f);
					break;
				case 9:
					qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (30.0f, -12.0f, 88.0f), -1.0f);
					break;
				case 13:
					qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (32.0f, 15.0f, 84.0f), 1.0f);
					break;
				case 15:
					qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (30.0f, -19.0f, 85.0f), -1.0f);
					break;
			}
			// self.frame = ($grenadeA1 + self.ad_walkframe) - $blank2;
			game::self ().set (&qfields::frame, (357.0f + E (G->self)->ad_walkframe) - 256.0f);
			QSETF (G->self, fld::ad_walkframe, 599185, E (G->self)->ad_walkframe + 1.0f);
			if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
			{
				game::self ().set (&qfields::state, qk::ad_MM_RUN);
			}
		}
		else if (E (G->self)->state == qk::ad_MM_ATTACKGREN2)
		{
			if (E (G->self)->ad_walkframe <= 6.0f)
			{
				qc::ad_ai_face (game::self ());
			}
			if (E (G->self)->ad_walkframe == 2.0f)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::mammoth_grenade_load_wav, 1.0f, qk::ATTN_NORM);
			}
			else if (E (G->self)->ad_walkframe == 6.0f)
			{
				game::self ().set (&qfields::ad_attack_angle, E (G->self)->angles.y);
				game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle - 30.0f);
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (28.0f, 10.0f, 88.0f), 1.0f);
				qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (28.0f, -10.0f, 84.0f), -1.0f);
			}
			else
			{
				if ((E (G->self)->ad_walkframe >= 7.0f) && (E (G->self)->ad_walkframe <= 8.0f))
				{
					bi::ChangeYaw ();
				}
				else if (E (G->self)->ad_walkframe == 9.0f)
				{
					game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle);
					qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (28.0f, 16.0f, 88.0f), 1.0f);
					qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (28.0f, -10.0f, 88.0f), -1.0f);
				}
				else
				{
					if ((E (G->self)->ad_walkframe >= 10.0f) && (E (G->self)->ad_walkframe <= 11.0f))
					{
						bi::ChangeYaw ();
					}
					else if (E (G->self)->ad_walkframe == 12.0f)
					{
						game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle + 30.0f);
						qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (28.0f, 16.0f, 84.0f), 1.0f);
						qc::ad_mammoth_fireprojectile (game::self (), qk::ad_MM_PROJGREN, glm::vec3 (28.0f, -16.0f, 88.0f), -1.0f);
					}
					else
					{
						if ((E (G->self)->ad_walkframe >= 13.0f) && (E (G->self)->ad_walkframe <= 14.0f))
						{
							bi::ChangeYaw ();
						}
						else if (E (G->self)->ad_walkframe == 15.0f)
						{
							game::self ().set (&qfields::ideal_yaw, E (G->self)->ad_attack_angle);
							qc::ad_mammoth_fireprojectile (game::self (),
							                               qk::ad_MM_PROJGREN,
							                               glm::vec3 (28.0f, 10.0f, 84.0f),
							                               1.0f);
							qc::ad_mammoth_fireprojectile (game::self (),
							                               qk::ad_MM_PROJGREN,
							                               glm::vec3 (28.0f, -16.0f, 84.0f),
							                               -1.0f);
						}
						// self.frame = ($grenadeB1 + self.ad_walkframe) - $blank2;
					}
				}
			}
			game::self ().set (&qfields::frame, (407.0f + E (G->self)->ad_walkframe) - 256.0f);
			QSETF (G->self, fld::ad_walkframe, 599308, E (G->self)->ad_walkframe + 1.0f);
			if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
			{
				game::self ().set (&qfields::state, qk::ad_MM_RUN);
			}
		}
	}
	if (E (G->self)->state == qk::ad_MM_PAIN)
	{
		if ((E (G->self)->ad_walkframe == 1.0f) || (E (G->self)->ad_walkframe == 4.0f) ||
		    (E (G->self)->ad_walkframe == 5.0f) || (E (G->self)->ad_walkframe == 9.0f))
		{
			qc::ad_mammoth_frontlight (game::self (), 0.0f, 0.0f);
		}
		if (qbi::random () < 0.5f)
		{
			QSETF (G->self, fld::angles, 599341, qbi::random () * 8.0f);
		}
		QSETF (G->self, fld::ad_attack_frame, 599346, 0.300000012f + (E (G->self)->ad_attack_count * 0.100000001f));
		if (qbi::random () < E (G->self)->ad_attack_frame)
		{
			qc::ad_mammoth_lightning (game::self (), glm::vec3 (0.0f, 0.0f, 32.0f));
		}
		else
		{
			if (qbi::random () < 0.400000006f)
			{
				qc::ad_mammoth_plasmabolt (game::self (), glm::vec3 (0.0f, 0.0f, 32.0f));
			}
		}
		if ((E (G->self)->ad_walkframe == 2.0f) && (qbi::random () < 0.400000006f))
		{
			qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDL, 32.0f, 0.0f, 0.0f);
		}
		if ((E (G->self)->ad_walkframe == 3.0f) && (qbi::random () < E (G->self)->ad_attack_frame))
		{
			qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDL, 48.0f, 1.0f, 0.0f);
		}
		if ((E (G->self)->ad_walkframe == 5.0f) && (qbi::random () < 0.400000006f))
		{
			qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 56.0f, 0.0f, 0.0f);
		}
		if ((E (G->self)->ad_walkframe == 6.0f) && (qbi::random () < E (G->self)->ad_attack_frame))
		{
			qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 32.0f, 1.0f, 0.0f);
		}
		if ((E (G->self)->ad_walkframe == 8.0f) && (qbi::random () < 0.400000006f))
		{
			qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 16.0f, 0.0f, 0.0f);
		}
		if ((E (G->self)->ad_walkframe == 9.0f) && (qbi::random () < E (G->self)->ad_attack_frame))
		{
			qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 48.0f, 1.0f, 0.0f);
		}
		if (E (G->self)->style == qk::ad_MM_PHASE3)
		{
			// self.frame = ($painC1 + self.ad_walkframe) - $blank2;
			game::self ().set (&qfields::frame, (347.0f + E (G->self)->ad_walkframe) - 256.0f);
			// else self.frame = $painA1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 131.0f + E (G->self)->ad_walkframe);
		}
		QSETF (G->self, fld::ad_walkframe, 599450, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_MM_PAINBLOCK)
		{
			QSETF (G->self, fld::angles, 599455, 0.0f);
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			QSETF (G->self, fld::ad_attack_count, 599461, E (G->self)->ad_attack_count - 1.0f);
			if (E (G->self)->ad_attack_count <= 0.0f)
			{
				if (E (G->self)->style == qk::ad_MM_PHASE1)
				{
					game::self ().set (&qfields::state, qk::ad_MM_PHASE1_2);
				}
				else if (E (G->self)->style == qk::ad_MM_PHASE2)
				{
					game::self ().set (&qfields::state, qk::ad_MM_PHASE2_3);
				}
				else
				{
					game::self ().set (&qfields::state, qk::ad_MM_DEATH);
				}
			}
		}
	}
	if (E (G->self)->state == qk::ad_MM_DEATH)
	{
		qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDL, 48.0f, 1.0f, 0.0f);
		qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDR, 32.0f, 1.0f, 0.0f);
		qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 0.0f, 0.0f, 0.0f);
		qc::ad_mammoth_explosions (game::self (), qk::ad_MM_EXPL_MIDC, 80.0f, 1.0f, 0.0f);
		qc::ad_entity_stop (G->self);
		game::self ().set (&qfields::ad_gibdir, qk::ad_MON_GIBEXPLOSION);
		game::self ().set (&qfields::health, -100.0f);
		game::self ().set (&qfields::max_health, 0.0f);
		bi::setmodel (G->self, E (G->self)->ad_headmdl);
		game::self ().set (&qfields::frame, 0.0f);
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 24.0f));
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		qc::ad_mammoth_genericgibs (game::self (), 12.0f);
		qc::ad_mammoth_uniquegibs (game::self ());
		qc::ad_mammoth_jetexplosion (game::self (), E (G->self)->ad_attack_expflame);
		qc::ad_mammoth_firewreck (game::self (), 6.0f);
		game::self ().set (&qfields::pos1, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 80.0f));
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 64.0f, 450.0f, 100.0f);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 96.0f, 500.0f, 100.0f);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 64.0f, 450.0f, 100.0f);
		qc::ad_SpawnProjectileSmoke (E (G->self)->pos1, 96.0f, 400.0f, 100.0f);
		game::self ().set (&qfields::pos1, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::te_explosion2 (E (G->self)->pos1, 192.0f, 8.0f);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->pos1.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->pos1.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->pos1.z);
			qc::WriteByte (to::everyoneLossy (), 192.0f);
			qc::WriteByte (to::everyoneLossy (), 8.0f);
		}
	}
	if ((E (G->self)->state != qk::ad_MM_ATTACKCORE1) && (E (G->self)->state != qk::ad_MM_ATTACKCORE2))
	{
		if (E (G->self)->ad_walkframe >= qk::ad_MM_ANIMBLOCK)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
	}
}

// ad/ad_mon_bossmammoth.qc:1741
void ad_mammoth_framecheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_framecheck);
	bi::setmodel (self, self->ad_mdl2);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	bi::setorigin (self, self->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::nextthink, qk::ad_LARGE_TIMER);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (glm::vec3 (28.0f, -16.0f, 84.0f));
	self.set (&qfields::ad_finaldest, v0);
	if (!self->ad_tno1)
	{
		self.set (&qfields::ad_tno1, qc::ad_mammoth_devmarker (self));
	}
	bi::setorigin (self->ad_tno1, self->ad_finaldest);
	self.set (&qfields::frame, 168.0f);
}

// ad/ad_mon_bossmammoth.qc:1760
void ad_mammoth_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_stand);
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599641, 0.0f);
	// Change animation state
	game::self ().set (&qfields::state, qk::ad_MM_STAND);
	// Back to main loop
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1766
void ad_mammoth_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_walk);
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599649, 0.0f);
	// Change animation state
	game::self ().set (&qfields::state, qk::ad_MM_WALK);
	// Back to main loop
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1772
void ad_mammoth_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_run);
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599657, 0.0f);
	// Change animation state
	game::self ().set (&qfields::state, qk::ad_MM_RUN);
	// Back to main loop
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1779
void ad_mammoth_dump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_dump);
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599665, 0.0f);
	// No pain interruption
	game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
	// Change animation state
	game::self ().set (&qfields::state, qk::ad_MM_ATTACKDUMP);
	// Back to main loop
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1788
void ad_mammoth_range ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_range);
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599676, 0.0f);
	// Reset random arm side offset
	QSETV3 (G->self, fld::ad_attack_offset_x, 599678, glm::vec3 (0.0f, 0.0f, 0.0f));
	// no pain interruptions
	game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
	if (E (G->self)->style == qk::ad_MM_PHASE1)
	{
		if (E (G->self)->ad_attack_sidedeny != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_chance, -1.0f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f - (G->ad_skill * 0.300000012f));
		}
		if (qbi::random () > E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::state, qk::ad_MM_ATTACKLASER2);
		}
		else
		{
			game::self ().set (&qfields::state, qk::ad_MM_ATTACKLASER1);
		}
		game::self ().set (&qfields::ad_attack_sidedeny, 0.0f);
	}
	else if (E (G->self)->style == qk::ad_MM_PHASE2)
	{
		if (E (G->self)->ad_attack_sidedeny != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_chance, -1.0f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.800000012f - (G->ad_skill * 0.200000003f));
		}
		if (qbi::random () > E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::state, qk::ad_MM_ATTACKROCK2);
		}
		else
		{
			game::self ().set (&qfields::state, qk::ad_MM_ATTACKROCK1);
		}
		game::self ().set (&qfields::ad_attack_sidedeny, 0.0f);
	}
	else if (E (G->self)->style == qk::ad_MM_PHASE3)
	{
		if (E (G->self)->ad_attack_sidedeny != 0.0f)
		{
			game::self ().set (&qfields::state, qk::ad_MM_ATTACKGREN2);
		}
		else
		{
			F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (599745, 2, game::entrySelf<qc::ad_range_distance>);
			game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
			if (E (G->self)->ad_enemydist < qk::ad_MONAI_COREMAMMOTH)
			{
				game::self ().set (&qfields::ad_attack_chance, 0.0f);
			}
			else if (E (G->self)->ad_enemydist > qk::ad_MONAI_GRENMAMMOTH)
			{
				game::self ().set (&qfields::ad_attack_chance, 1.0f);
			}
			else
			{
				game::self ().set (&qfields::ad_attack_chance, 0.5f);
			}
			if (qbi::random () > E (G->self)->ad_attack_chance)
			{
				game::self ().set (&qfields::ad_attack_chance, 0.899999976f - (G->ad_skill * 0.300000012f));
				if (qbi::random () > E (G->self)->ad_attack_chance)
				{
					game::self ().set (&qfields::state, qk::ad_MM_ATTACKCORE2);
				}
				else
				{
					game::self ().set (&qfields::state, qk::ad_MM_ATTACKCORE1);
				}
			}
			else
			{
				game::self ().set (&qfields::ad_attack_chance, 0.800000012f - (G->ad_skill * 0.200000003f));
				if (qbi::random () > E (G->self)->ad_attack_chance)
				{
					game::self ().set (&qfields::state, qk::ad_MM_ATTACKGREN2);
				}
				else
				{
					game::self ().set (&qfields::state, qk::ad_MM_ATTACKGREN1);
				}
			}
		}
		game::self ().set (&qfields::ad_attack_sidedeny, 0.0f);
	}
	// Back to main loop
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1853
void ad_mammoth_phaseswitch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_phaseswitch);
	if (E (G->self)->ad_bosswave == 2.0f || E (G->self)->ad_bosswave == 4.0f)
	{
		return;
	}
	if (E (G->self)->ad_bosswave == 6.0f)
	{
		return;
	}
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599811, 0.0f);
	if (E (G->self)->ad_bosswave == 3.0f || E (G->self)->ad_bosswave == 5.0f)
	{
		// Default resistance
		qc::ad_mammoth_shieldon (game::self ());
		// Blue shield on
		qc::ad_mammothshield_enable (game::self ());
		game::self ().set (&qfields::state, qk::ad_MM_PAIN);
		game::self ().set (&qfields::ad_attack_count, E (G->self)->style + 1.0f);
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_MM_RUN);
		// Back to main loop
	}
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1874
void ad_mammoth_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_pain);
	if (qc::ad_mammoth_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_mon_bossmammoth.qc:1889
void ad_mammoth_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_die);
	// Mammoth kicks the bucket
	game::self ().set (&qfields::deadflag, qk::DEAD_DEAD);
	// Remove effects on death
	game::self ().set (&qfields::effects, 0.0f);
	// Used to stop motor drone sound
	game::self ().set (&qfields::style, qk::ad_MM_PHASE4);
	// Repeat pain 6 times
	game::self ().set (&qfields::ad_attack_count, 6.0f);
	// Reset animation block
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// Turn off any tilt angle
	QSETF (G->self, fld::angles, 599862, 0.0f);
	// Default resistance
	qc::ad_mammoth_shieldon (game::self ());
	if (QI (QCPP_SNE (E (G->self)->ad_noise6, qstr::empty)))
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_noise6.bits ())), G->self);
	}
	qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::state, qk::ad_MM_PAIN);
	qc::ad_mammoth_frame ();
}

// ad/ad_mon_bossmammoth.qc:1912
void ad_mammoth_wakeframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_wakeframe);
	QSETF (self, fld::nextthink, 599882, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_mammoth_wakeframe));
	if (self->ad_walkframe > 31.0f)
	{
		qc::ad_mammoth_jeteffects (self, self->ad_walkframe - 31.0f, 0.25f);
	}
	else if (self->ad_walkframe > 5.0f)
	{
		qc::ad_mammoth_jeteffects (self, 0.0f, 1.0f);
	}
	switch (qcpp_case (self->ad_walkframe))
	{
		case 4:
			qc::sound (self, qk::CHAN_VOICE, qstr::mammoth_wake_start_wav, 1.0f, qk::ATTN_NORM);
			break;
		case 30:
			qc::sound (self, qk::CHAN_BODY, qstr::mammoth_arms_start_wav, 1.0f, qk::ATTN_NORM);
			break;
		case 40:
			qc::sound (self, qk::CHAN_BODY, qstr::mammoth_arms_finish_wav, 1.0f, qk::ATTN_NORM);
			break;
	}
	if ((self->ad_walkframe == 1.0f) || (self->ad_walkframe == 4.0f) || (self->ad_walkframe == 7.0f))
	{
		qc::ad_mammoth_frontlight (self, 1.0f, 0.0f);
	}
	if ((self->ad_walkframe == 8.0f) || (self->ad_walkframe == 22.0f) || (self->ad_walkframe == 36.0f))
	{
		qc::sound (self, qk::CHAN_AUTO, qstr::mammoth_idledrone2_wav, self->volume, qk::ATTN_NORM);
	}
	// self.frame = $wake1 + self.ad_walkframe;
	self.set (&qfields::frame, 1.0f + self->ad_walkframe);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 4.0f)
	{
		QSETF (self, fld::velocity_z, 599974, (qk::ad_MM_WAKEBLOCK - self->ad_walkframe) * 0.5f);
	}
	if (self->ad_walkframe >= qk::ad_MM_WAKEBLOCK)
	{
		// Blue shield off
		qc::ad_mammothshield_disable (self);
		// Default resistance
		qc::ad_mammoth_shieldoff (self);
		self.set (&qfields::style, qk::ad_MM_PHASE1);
		self.set (&qfields::ad_th_summon, game::Fn (fnum::ad_mammoth_phaseswitch));
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_mammoth_stand));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_mammoth_walk));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_mammoth_run));
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_mammoth_dump));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_mammoth_range));
		self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_mammoth_pain));
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_mammoth_die));
		self.set (&qfields::think, self->ad_th_stand);
	}
}

// ad/ad_mon_bossmammoth.qc:1971
void ad_mammoth_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_wakeup);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_FLY));
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_mammoth_wakeframe (self);
}

// ad/ad_mon_bossmammoth.qc:1986
void ad_mammoth_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mammoth_start);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Starting position
	self.set (&qfields::state, qk::ad_MM_LOCKED);
	// self.style = ad_MM_PHASE0;   // Current boss phase
	self.set (&qfields::style, 0.0f);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// Setup model
	bi::setmodel (self, self->mdl);
	// Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	bi::setorigin (self, self->origin);
	// Average yaw rotation
	self.set (&qfields::yaw_speed, 20.0f);
	// Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// used to stop death re-triggering
	self.set (&qfields::deadflag, qk::DEAD_NO);
	// Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::ad_pain_finished, 0.0f);
	// Locked resistance
	qc::ad_mammoth_shieldon (self);
	self.set (&qfields::ad_bosswave, 1.0f);
	self.set (&qfields::ad_bosswavetotal, 6.0f);
	self.set (&qfields::ad_bosswaveqty, 500.0f);
	self.set (&qfields::max_health, self->ad_bosswavetotal * self->ad_bosswaveqty);
	qc::ad_mammoth_WaveSetupHP (self);
	QSETF (self, fld::origin_z, 600082, self->origin.z + 1.0f);
	bi::droptofloor ();
	if (!QI (qc::ad_walkmove (self, 0.0f, 0.0f)))
	{
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->classname, qstr::at, self->origin, qstr::nl_2);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
	}
	if (QI (QCPP_SNE (self->ad_tethertarget, qstr::empty)))
	{
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_tethertarget));
		if (!self->ad_movelast)
		{
			self.set (&qfields::ad_tethertarget, qstr::empty);
		}
	}
	if (QCPP_SEQ (self->ad_tethertarget, qstr::empty))
	{
		self.set (&qfields::ad_movelast, bi::spawn ());
		self->ad_movelast.set (&qfields::owner, self);
		self->ad_movelast.set (&qfields::targetname, qstr::mammoth_pole1);
		self.set (&qfields::ad_tethertarget, E (self->ad_movelast)->targetname);
		self->ad_movelast.set (&qfields::ad_classtype, qk::ad_CT_TETHERENT);
		self->ad_movelast.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_movelast.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_movelast.set (&qfields::origin, self->origin);
		bi::setsize (self->ad_movelast, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	qc::ad_spawn_marker (E (self->ad_movelast)->origin, qk::ad_SPNMARK_RED);
	qc::ad_mammothshield_setup (self);
	qc::ad_mammothshield_enable (self);
	if (!QI (self->ad_tetherrange))
	{
		self.set (&qfields::ad_tetherrange, qk::ad_MONAI_MAXMAMMOTH);
	}
	if (self->ad_tetherrange <= 64.0f)
	{
		self.set (&qfields::ad_tetherrange, 64.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_mammoth_locked1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::use, game::Fn (fnum::ad_mammoth_wakeup));
}

// ad/ad_mon_bossmammoth.qc:2073
void ad_monster_mammoth (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_mammoth);
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	// Mammoth Phase 1+2
	self.set (&qfields::mdl, qstr::progs_mon_mammoth_mdl);
	// Mammoth Phase 3
	self.set (&qfields::ad_mdl2, qstr::progs_mon_mammothb_mdl);
	// Blue shield
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_mammoth_glow_mdl);
	// Final dead chunk
	self.set (&qfields::ad_headmdl, qstr::progs_mon_mammothd_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_mdl2);
	bi::precache_model (self->ad_weaponglow);
	bi::precache_model (self->ad_headmdl);
	// Front light panel
	bi::precache_model (qstr::progs_gib_mammoth1_mdl);
	// Corner chunk 1
	bi::precache_model (qstr::progs_gib_mammoth2_mdl);
	// Arm piece
	bi::precache_model (qstr::progs_gib_mammoth3_mdl);
	// Front light panel
	bi::precache_model (qstr::progs_gib_mammoth4_mdl);
	// Arm piece
	bi::precache_model (qstr::progs_gib_mammoth5_mdl);
	// Back panel
	bi::precache_model (qstr::progs_gib_mammoth6_mdl);
	// Feet jet
	bi::precache_model (qstr::progs_gib_mammoth7_mdl);
	// Grenade panel
	bi::precache_model (qstr::progs_gib_mammoth8_mdl);
	// Corner chunk 2
	bi::precache_model (qstr::progs_gib_mammoth9_mdl);
	// Back Fan
	bi::precache_model (qstr::progs_gib_mammoth10_mdl);
	// Generic metal chunk
	bi::precache_model (qstr::progs_gib_metal1_mdl);
	// All metal
	self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_METAL);
	// Velocity override
	self.set (&qfields::ad_gibdir, qk::ad_MON_GIBFOUNTAIN);
	self.set (&qfields::ad_idle_sound, qstr::mammoth_idle1_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (qstr::mammoth_idledrone2_wav);
	bi::precache_sound (qstr::mammoth_wake_start_wav);
	bi::precache_sound (qstr::mammoth_arms_start_wav);
	bi::precache_sound (qstr::mammoth_arms_finish_wav);
	bi::precache_sound (qstr::mammoth_front_light1_wav);
	bi::precache_sound (qstr::mammoth_front_light2_wav);
	bi::precache_sound (qstr::mammoth_front_light3_wav);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	bi::precache_sound (Str (G->ad_SOUND_LASER_RIC));
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	bi::precache_sound (qstr::mammoth_rocket_load_wav);
	bi::precache_sound (qstr::mammoth_rocket_fire_wav);
	bi::precache_sound (qstr::mammoth_rocket_hit_wav);
	qc::ad_PreCache_Flame ();
	bi::precache_sound (qstr::mammoth_flame_attack_wav);
	bi::precache_sound (qstr::mammoth_flame_fire_wav);
	bi::precache_sound (qstr::mammoth_flame_explode_wav);
	bi::precache_sound (qstr::mammoth_core_attack_wav);
	bi::precache_sound (qstr::mammoth_grenade_load_wav);
	bi::precache_sound (qstr::mammoth_grenade_fire_wav);
	self.set (&qfields::ad_pain_sound, qstr::mammoth_pain1_wav);
	bi::precache_sound (self->ad_pain_sound);
	self.set (&qfields::ad_death_sound, qstr::mammoth_death1_wav);
	bi::precache_sound (self->ad_death_sound);
	bi::precache_sound (qstr::mammoth_explode_minor_wav);
	bi::precache_sound (qstr::mammoth_explode_major_wav);
	bi::precache_sound (qstr::mammoth_elec_arch1_wav);
	bi::precache_sound (qstr::mammoth_elec_arch2_wav);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	bi::precache_sound (qstr::mammoth_shield_on_wav);
	bi::precache_sound (qstr::mammoth_shield_off_wav);
	self.set (&qfields::ad_sight_sound, qstr::mammoth_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Special Size
	self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 96.0f));
	self.set (&qfields::ad_bboxtype, qk::ad_BBOX_CUSTOM);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, 1.0f);
	// Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_obliterated_by_the_mammoth_nl);
	self.set (&qfields::max_health, qk::ad_MEGADEATH);
	self.set (&qfields::health, qk::ad_MEGADEATH);
	self.set (&qfields::ad_pain_finished, G->time + qk::ad_LARGE_TIMER);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Special explosion death
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	self.set (&qfields::ad_gibbed, 0.0f);
	// Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// Extremely high infighting damage
	self.set (&qfields::ad_infightextra, 16.0f);
	// Ninja robot feet (jets)
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// Jet feet circular positions
	self.set (&qfields::ad_meleeoffset, glm::vec3 (70.0f, 180.0f, 290.0f));
	// Side (left/right) fire offset
	QSETV3 (self, fld::ad_attack_offset_x, 600340, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Rockets = Phase 2, Grenades = Phase 3
	self.set (&qfields::ad_attack_explosive, 1.0f);
	if (!QI (self->ad_attack_expflame))
	{
		self.set (&qfields::ad_attack_expflame, 24.0f);
	}
	if (qc::ad_CheckZeroVector (self->ad_proj_attqty) != 0.0f)
	{
		self.set (&qfields::ad_proj_attqty, glm::vec3 (0.0f, 0.0f, 14.0f));
	}
	self.set (&qfields::ad_part_exitsound, 1.0f);
	self.set (&qfields::ad_part_exitpuff, 1.0f);
	// Custom attack height (min = 32)
	if (!QI (self->height))
	{
		self.set (&qfields::height, 64.0f);
	}
	if (self->height < 32.0f)
	{
		self.set (&qfields::height, 32.0f);
	}
	// Drone volume (+range checks)
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	qc::ad_setup_passivestate_boss (self);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_mammothCheckAttack));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_summon, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_SUB_Null_pain));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONMAMMOTH);
	self.set (&qfields::ad_classgroup, qk::ad_CG_ROBOT);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_trigger_name_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	G->total_monsters = G->total_monsters + 1.0f;
	self.set (&qfields::think, game::Fn (fnum::ad_mammoth_start));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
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
