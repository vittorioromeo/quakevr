// ad_mon_shalrath.cpp -- the game code of QuakeC's ad/ad_mon_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_shalrath.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int spawnflags = 89;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_shal_stand = 12382;
constexpr int ad_shal_walk1 = 12383;
constexpr int ad_shal_walk2 = 12384;
constexpr int ad_shal_walk3 = 12385;
constexpr int ad_shal_walk4 = 12386;
constexpr int ad_shal_walk5 = 12387;
constexpr int ad_shal_walk6 = 12388;
constexpr int ad_shal_walk7 = 12389;
constexpr int ad_shal_walk8 = 12390;
constexpr int ad_shal_walk9 = 12391;
constexpr int ad_shal_walk10 = 12392;
constexpr int ad_shal_walk11 = 12393;
constexpr int ad_shal_walk12 = 12394;
constexpr int ad_shal_run1 = 12395;
constexpr int ad_shal_run2 = 12396;
constexpr int ad_shal_run3 = 12397;
constexpr int ad_shal_run4 = 12398;
constexpr int ad_shal_run5 = 12399;
constexpr int ad_shal_run6 = 12400;
constexpr int ad_shal_run7 = 12401;
constexpr int ad_shal_run8 = 12402;
constexpr int ad_shal_run9 = 12403;
constexpr int ad_shal_run10 = 12404;
constexpr int ad_shal_run11 = 12405;
constexpr int ad_shal_run12 = 12406;
constexpr int ad_shalrath_create_attachment = 12407;
constexpr int ad_shalrath_setup_attachment = 12408;
constexpr int ad_shalrath_finish_attachment = 12409;
constexpr int ad_shalrath_remove_attachment = 12410;
constexpr int ad_ShalMissile = 12411;
constexpr int ad_Setup_ShalHome = 12412;
constexpr int ad_shal_attack1 = 12413;
constexpr int ad_shal_attack2 = 12414;
constexpr int ad_shal_attack3 = 12415;
constexpr int ad_shal_attack4 = 12416;
constexpr int ad_shal_attack5 = 12417;
constexpr int ad_shal_attack6 = 12418;
constexpr int ad_shal_attack7 = 12419;
constexpr int ad_shal_attack8 = 12420;
constexpr int ad_shal_attack9 = 12421;
constexpr int ad_shal_attack10 = 12422;
constexpr int ad_shal_attack11 = 12423;
constexpr int ad_Setup_ShalrathEgg = 12424;
constexpr int ad_shal_minion1 = 12425;
constexpr int ad_shal_minion2 = 12426;
constexpr int ad_shal_minion3 = 12427;
constexpr int ad_shal_minion4 = 12428;
constexpr int ad_shal_minion5 = 12429;
constexpr int ad_shal_minion6 = 12430;
constexpr int ad_shal_minion7 = 12431;
constexpr int ad_shal_minion8 = 12432;
constexpr int ad_shal_minion9 = 12433;
constexpr int ad_shal_minion10 = 12434;
constexpr int ad_shal_minion11 = 12435;
constexpr int ad_shal_magic = 12436;
constexpr int ad_shal_pain1 = 12437;
constexpr int ad_shal_pain2 = 12438;
constexpr int ad_shal_pain3 = 12439;
constexpr int ad_shal_pain4 = 12440;
constexpr int ad_shal_pain5 = 12441;
constexpr int ad_shal_pain = 12442;
constexpr int ad_shal_death1 = 12443;
constexpr int ad_shal_death2 = 12444;
constexpr int ad_shal_death3 = 12445;
constexpr int ad_shal_death4 = 12446;
constexpr int ad_shal_death5 = 12447;
constexpr int ad_shal_death6 = 12448;
constexpr int ad_shal_death7 = 12449;
constexpr int ad_shal_die = 12450;
constexpr int ad_monster_shalrath = 12451;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_ShalCheckAttack = 10272;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_find_minion_template_nl {68800}; // ".......... Cannot find minion template!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_shalrathminion {57127}; // "monster_shalrathminion"
constexpr game::StrImm progs_h_shalrath_mdl {68801}; // "progs/h_shalrath.mdl"
constexpr game::StrImm progs_mon_shalrath_mdl {68589}; // "progs/mon_shalrath.mdl"
constexpr game::StrImm shalrath_attack2_wav {55606}; // "shalrath/attack2.wav"
constexpr game::StrImm shalrath_attack3_wav {68787}; // "shalrath/attack3.wav"
constexpr game::StrImm shalrath_attack_wav {55605}; // "shalrath/attack.wav"
constexpr game::StrImm shalrath_bounce_wav {67664}; // "shalrath/bounce.wav"
constexpr game::StrImm shalrath_death_wav {55607}; // "shalrath/death.wav"
constexpr game::StrImm shalrath_idle_wav {55608}; // "shalrath/idle.wav"
constexpr game::StrImm shalrath_pain_wav {55609}; // "shalrath/pain.wav"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm was_exploded_by_a_vore_nl {56663}; // " was exploded by a Vore\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_shalrath.qc:62
void ad_shalrath_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shalrath_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
	}
}

// ad/ad_mon_shalrath.qc:74
void ad_shalrath_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shalrath_setup_attachment);
	if (self->health < 1.0f)
	{
		return;
	}
	if (!self->ad_attachment)
	{
		qc::ad_shalrath_create_attachment (self);
	}
	self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_EMPTY));
	bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (self->ad_attachment, self->origin);
	self->ad_attachment.set (&qfields::angles, self->angles);
	float t0 = self->ad_attachment.bits ();
	self->ad_attachment.set (&qfields::skin, 0.0f);
	Ent (QI (t0)).set (&qfields::frame, 0.0f);
}

// ad/ad_mon_shalrath.qc:94
void ad_shalrath_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shalrath_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
}

// ad/ad_mon_shalrath.qc:103
void ad_shalrath_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shalrath_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_shalrath.qc:114
void ad_ShalMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShalMissile);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::shalrath_attack2_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_SHALMISSILE + (G->ad_skill * qk::ad_SPEED_SHALSKILL));
	qc::ad_Launch_HomingMissile (self,
	                             glm::vec3 (0.0f, 8.0f, 20.0f),
	                             glm::vec3 (0.0f, 0.0f, 10.0f),
	                             qk::ad_CT_PROJ_SHAL,
	                             self->ad_attack_speed);
}

// ad/ad_mon_shalrath.qc:130
void ad_Setup_ShalHome (Ent self, glm::vec3 ad_hmofs, float ad_hmframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_ShalHome);
	if (self->health < 1.0f)
	{
		return;
	}
	if (ad_hmframe == 0.0f)
	{
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		if (self->ad_poisonous != 0.0f)
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_SHOMEGRN));
		}
		else
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_SHOME));
		}
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	else if (E (self->ad_attachment)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_hmofs);
	bi::setorigin (self->ad_attachment, ad_org);
	self->ad_attachment.set (&qfields::angles, self->angles);
	self->ad_attachment.set (&qfields::frame, ad_hmframe);
}

// ad/ad_mon_shalrath.qc:186
void ad_Setup_ShalrathEgg (Ent self, glm::vec3 ad_eggofs, float ad_eggframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_ShalrathEgg);
	if (self->health < 1.0f)
	{
		return;
	}
	if (ad_eggframe == 0.0f)
	{
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		bi::setorigin (self->ad_attachment, self->origin);
		bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_SBALL));
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		qc::sound (self, qk::CHAN_WEAPON, qstr::shalrath_attack3_wav, 1.0f, qk::ATTN_NORM);
	}
	else if (E (self->ad_attachment)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_eggofs);
	bi::setorigin (self->ad_attachment, ad_org);
	self->ad_attachment.set (&qfields::angles, self->angles);
	self->ad_attachment.set (&qfields::frame, ad_eggframe);
}

// ad/ad_mon_shalrath.qc:230
void ad_shal_magic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shal_magic);
	qc::ad_shalrath_create_attachment (self);
	float t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_SHALRATH_MINIONS);
	if (t0 && (t0 != 0.0f) && !self->ad_minion_active)
	{
		int ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_shalrathminion).ofs ();
		if (E (ad_miniondef)->ad_classtype == qk::ad_CT_CACHEVORELING)
		{
			qc::ad_setup_minionsupport (self);
		}
		else
		{
			bi::dprint (qstr::cannot_find_minion_template_nl);
			QSETF (self, fld::spawnflags, 545112, self->spawnflags - qk::ad_MON_SHALRATH_MINIONS);
		}
	}
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_SHALRATH_MINIONS) != 0.0f)
		{
			self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
			if ((self->ad_minion_baseattack > 0.0f) && (self->ad_enemydist < qk::ad_MON_RANGE_MELEE))
			{
				game::playFrame (game::Fn (fnum::ad_shal_attack1), self);
				return;
			}
			if (qc::ad_query_minionactive (self) == 1.0f)
			{
				game::playFrame (game::Fn (fnum::ad_shal_minion1), self);
				return;
			}
			self.set (&qfields::think, self->ad_th_run);
			return;
		}
		game::playFrame (game::Fn (fnum::ad_shal_attack1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::ad_shal_attack1), self);
}

// ad/ad_mon_shalrath.qc:282
void ad_shal_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shal_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	qc::ad_shalrath_finish_attachment (self);
	if (self->ad_pain_check > 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (game::Fn (fnum::ad_shal_pain1));
			return;
		}
		if (self->ad_pain_check == 2.0f)
		{
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			self.set (&qfields::ad_axhitme, 0.0f);
			game::playFrame (game::Fn (fnum::ad_shal_pain1));
		}
	}
}

// ad/ad_mon_shalrath.qc:314
void ad_shal_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_shal_die);
	qc::ad_monster_death_precheck ();
	qc::ad_shalrath_remove_attachment (game::self ());
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shalrath_death_wav, 1.0f, qk::ATTN_NORM);
		game::playFrame (game::Fn (fnum::ad_shal_death1));
	}
}

// ad/ad_mon_shalrath.qc:332
void ad_monster_shalrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shalrath);
	if (qc::ad_monster_checkrandomizer () == 1.0f)
	{
		return;
	}
	if (qc::ad_monster_checkspawn (game::self ()) == 1.0f)
	{
		return;
	}
	// Extra skin
	game::self ().set (&qfields::mdl, qstr::progs_mon_shalrath_mdl);
	// Matching new skin
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_shalrath_mdl);
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// Original - progs/v_spike.mdl
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHAL));
	// Homing missile growing 8 frames
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHOME));
	// ball growing 8 frames
	bi::precache_model (Str (G->ad_MODEL_PROJ_SBALL));
	// ball turned into egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_SEGG));
	// Gibs from Egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_SSHELL));
	game::self ().set (&qfields::ad_idle_sound, qstr::shalrath_idle_wav);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	bi::precache_sound (qstr::shalrath_death_wav);
	game::self ().set (&qfields::ad_pain_sound, qstr::shalrath_pain_wav);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// Start of attack
	bi::precache_sound (qstr::shalrath_attack_wav);
	// Firing missile
	bi::precache_sound (qstr::shalrath_attack2_wav);
	// Minions
	bi::precache_sound (qstr::shalrath_attack3_wav);
	// Egg bounce
	bi::precache_sound (qstr::shalrath_bounce_wav);
	game::self ().set (&qfields::ad_sight_sound, qstr::shalrath_sight_wav);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// precache gibs
		qc::ad_precache_poisongibs ();
		// Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		// Green voreball
		bi::precache_model (Str (G->ad_MODEL_PROJ_SHALGRN));
		// Expanding voreball
		bi::precache_model (Str (G->ad_MODEL_PROJ_SHOMEGRN));
	}
	// No interaction with world
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	// -32 -32 -24, 32 32 64
	game::self ().set (&qfields::ad_idmins, qk::VEC_HULL2_MIN);
	game::self ().set (&qfields::ad_idmaxs, qk::VEC_HULL2_MAX);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
	}
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, qk::ad_HP_MONSHALRATH);
	}
	// Rarely gib (explosives required)
	game::self ().set (&qfields::ad_gibhealth, -90.0f);
	// Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// take a lot of damage before pain
	game::self ().set (&qfields::ad_pain_flinch, 70.0f);
	// can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, 1.0f);
	// Really high pain tolerance
	game::self ().set (&qfields::ad_pain_timeout, 3.0f);
	// Light tap feet
	game::self ().set (&qfields::ad_steptype, qk::ad_FS_TYPELIGHT);
	// no humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, 1.0f);
	game::self ().set (&qfields::ad_deathstring, qstr::was_exploded_by_a_vore_nl);
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	game::self ().set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_ShalCheckAttack));
	game::self ().set (&qfields::ad_th_stand, game::Fn (fnum::ad_shal_stand));
	game::self ().set (&qfields::ad_th_walk, game::Fn (fnum::ad_shal_walk1));
	game::self ().set (&qfields::ad_th_run, game::Fn (fnum::ad_shal_run1));
	game::self ().set (&qfields::ad_th_missile, game::Fn (fnum::ad_shal_magic));
	game::self ().set (&qfields::ad_th_pain, game::Fn (fnum::ad_shal_pain));
	game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_shal_die));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SHALRATH_MINIONS) != 0.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 2.0f);
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONSHAL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_SPIDER);
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_shalrath[] = {
	// ad/ad_mon_shalrath.qc:27
	{fnum::ad_shal_stand, 23, fnum::ad_shal_stand, [] (Ent) { qc::ad_ai_stand (); }}, // $walk1

	// ad/ad_mon_shalrath.qc:30
	{fnum::ad_shal_walk1, 24, fnum::ad_shal_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (6.0f); }}, // $walk2
	{fnum::ad_shal_walk2, 25, fnum::ad_shal_walk3, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_shal_walk3, 26, fnum::ad_shal_walk4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (0.0f); }}, // $walk4
	{fnum::ad_shal_walk4, 27, fnum::ad_shal_walk5, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk5
	{fnum::ad_shal_walk5, 28, fnum::ad_shal_walk6, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk6
	{fnum::ad_shal_walk6, 29, fnum::ad_shal_walk7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (0.0f); }}, // $walk7
	{fnum::ad_shal_walk7, 30, fnum::ad_shal_walk8, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk8
	{fnum::ad_shal_walk8, 31, fnum::ad_shal_walk9, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk9
	{fnum::ad_shal_walk9, 32, fnum::ad_shal_walk10, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk10
	{fnum::ad_shal_walk10, 33, fnum::ad_shal_walk11, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (0.0f); }}, // $walk11
	{fnum::ad_shal_walk11, 34, fnum::ad_shal_walk12, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_shal_walk12, 23, fnum::ad_shal_walk1, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk1

	// ad/ad_mon_shalrath.qc:45
	{fnum::ad_shal_run1, 24, fnum::ad_shal_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (6.0f); }}, // $walk2
	{fnum::ad_shal_run2, 25, fnum::ad_shal_run3, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $walk3
	{fnum::ad_shal_run3, 26, fnum::ad_shal_run4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (0.0f); }}, // $walk4
	{fnum::ad_shal_run4, 27, fnum::ad_shal_run5, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $walk5
	{fnum::ad_shal_run5, 28, fnum::ad_shal_run6, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $walk6
	{fnum::ad_shal_run6, 29, fnum::ad_shal_run7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (0.0f); }}, // $walk7
	{fnum::ad_shal_run7, 30, fnum::ad_shal_run8, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $walk8
	{fnum::ad_shal_run8, 31, fnum::ad_shal_run9, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $walk9
	{fnum::ad_shal_run9, 32, fnum::ad_shal_run10, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (5.0f); }}, // $walk10
	{fnum::ad_shal_run10, 33, fnum::ad_shal_run11, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $walk11
	{fnum::ad_shal_run11, 34, fnum::ad_shal_run12, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $walk12
	{fnum::ad_shal_run12, 23, fnum::ad_shal_run1, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $walk1

	// ad/ad_mon_shalrath.qc:166
	{fnum::ad_shal_attack1, 0, fnum::ad_shal_attack2, [] (Ent self) { qc::ad_ai_face (self); qc::sound (self, qk::CHAN_WEAPON, qstr::shalrath_attack_wav, 1.0f, qk::ATTN_NORM); }}, // $attack1
	{fnum::ad_shal_attack2, 1, fnum::ad_shal_attack3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_shal_attack3, 2, fnum::ad_shal_attack4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_shal_attack4, 3, fnum::ad_shal_attack5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack4
	{fnum::ad_shal_attack5, 4, fnum::ad_shal_attack6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_shal_attack6, 5, fnum::ad_shal_attack7, [] (Ent self) { qc::ad_Setup_ShalHome (self, glm::vec3 (-26.0f, 12.0f, 20.0f), 0.0f); }}, // $attack6
	{fnum::ad_shal_attack7, 6, fnum::ad_shal_attack8, [] (Ent self) { qc::ad_Setup_ShalHome (self, glm::vec3 (-18.0f, 10.0f, 30.0f), 2.0f); }}, // $attack7
	{fnum::ad_shal_attack8, 7, fnum::ad_shal_attack9, [] (Ent self) { qc::ad_Setup_ShalHome (self, glm::vec3 (12.0f, 8.0f, 36.0f), 7.0f); }}, // $attack8
	{fnum::ad_shal_attack9, 8, fnum::ad_shal_attack10, [] (Ent self) { qc::ad_shalrath_finish_attachment (self); qc::ad_ShalMissile (self); }}, // $attack9
	{fnum::ad_shal_attack10, 9, fnum::ad_shal_attack11}, // $attack10
	{fnum::ad_shal_attack11, 10, fnum::ad_shal_run1}, // $attack11

	// ad/ad_mon_shalrath.qc:216
	{fnum::ad_shal_minion1, 0, fnum::ad_shal_minion2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack1
	{fnum::ad_shal_minion2, 1, fnum::ad_shal_minion3, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (2.0f, 24.0f, 18.0f), 0.0f); }}, // $attack2
	{fnum::ad_shal_minion3, 2, fnum::ad_shal_minion4, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (-8.0f, 24.0f, 18.0f), 1.0f); }}, // $attack3
	{fnum::ad_shal_minion4, 3, fnum::ad_shal_minion5, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (-18.0f, 22.0f, 17.0f), 1.0f); }}, // $attack4
	{fnum::ad_shal_minion5, 4, fnum::ad_shal_minion6, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (-28.0f, 18.0f, 16.0f), 2.0f); }}, // $attack5
	{fnum::ad_shal_minion6, 5, fnum::ad_shal_minion7, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (-26.0f, 12.0f, 20.0f), 3.0f); }}, // $attack6
	{fnum::ad_shal_minion7, 6, fnum::ad_shal_minion8, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (-18.0f, 10.0f, 30.0f), 4.0f); }}, // $attack7
	{fnum::ad_shal_minion8, 7, fnum::ad_shal_minion9, [] (Ent self) { qc::ad_Setup_ShalrathEgg (self, glm::vec3 (12.0f, 8.0f, 36.0f), 5.0f); }}, // $attack8
	{fnum::ad_shal_minion9, 8, fnum::ad_shal_minion10, [] (Ent self) { qc::ad_shalrath_finish_attachment (self); qc::ad_Create_Egg (self, glm::vec3 (12.0f, 8.0f, 36.0f)); }}, // $attack9
	{fnum::ad_shal_minion10, 9, fnum::ad_shal_minion11}, // $attack10
	{fnum::ad_shal_minion11, 10, fnum::ad_shal_run1}, // $attack11

	// ad/ad_mon_shalrath.qc:274
	{fnum::ad_shal_pain1, 11, fnum::ad_shal_pain2}, // $pain1
	{fnum::ad_shal_pain2, 12, fnum::ad_shal_pain3, [] (Ent self) { qc::ad_shalrath_finish_attachment (self); }}, // $pain2
	{fnum::ad_shal_pain3, 13, fnum::ad_shal_pain4}, // $pain3
	{fnum::ad_shal_pain4, 14, fnum::ad_shal_pain5}, // $pain4
	{fnum::ad_shal_pain5, 15, fnum::ad_shal_run1}, // $pain5

	// ad/ad_mon_shalrath.qc:303
	{fnum::ad_shal_death1, 16, fnum::ad_shal_death2}, // $death1
	{fnum::ad_shal_death2, 17, fnum::ad_shal_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_shal_death3, 18, fnum::ad_shal_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_shal_death4, 19, fnum::ad_shal_death5}, // $death4
	{fnum::ad_shal_death5, 20, fnum::ad_shal_death6}, // $death5
	{fnum::ad_shal_death6, 21, fnum::ad_shal_death7, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death6
	{fnum::ad_shal_death7, 22, fnum::ad_shal_death7, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death7
};
// clang-format on
extern const game::FrameTable ad_mon_shalrath_frames {frames_ad_mon_shalrath, (int)Q_COUNTOF (frames_ad_mon_shalrath)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
