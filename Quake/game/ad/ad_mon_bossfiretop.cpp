// ad_mon_bossfiretop.cpp -- the game code of QuakeC's ad/ad_mon_bossfiretop.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossfiretop.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ftop_track = 18918;
constexpr int ad_ftop_idleframe = 18919;
constexpr int ad_ftop_attackframe = 18920;
constexpr int ad_ftop_fire = 18921;
constexpr int ad_ftop_lightning = 18922;
constexpr int ad_ftop_pain = 18923;
constexpr int ad_ftop_death1 = 18924;
constexpr int ad_ftop_death2 = 18925;
constexpr int ad_ftop_death3 = 18926;
constexpr int ad_ftop_death4 = 18927;
constexpr int ad_ftop_death5 = 18928;
constexpr int ad_ftop_death6 = 18929;
constexpr int ad_ftop_death7 = 18930;
constexpr int ad_ftop_death8 = 18931;
constexpr int ad_ftop_death9 = 18932;
constexpr int ad_ftop_death10 = 18933;
constexpr int ad_ftop_death11 = 18934;
constexpr int ad_ftop_shocka1 = 18935;
constexpr int ad_ftop_shocka2 = 18936;
constexpr int ad_ftop_shocka3 = 18937;
constexpr int ad_ftop_shocka4 = 18938;
constexpr int ad_ftop_shocka5 = 18939;
constexpr int ad_ftop_shocka6 = 18940;
constexpr int ad_ftop_shocka7 = 18941;
constexpr int ad_ftop_shocka8 = 18942;
constexpr int ad_ftop_shocka9 = 18943;
constexpr int ad_ftop_shocka10 = 18944;
constexpr int ad_ftop_shockb1 = 18945;
constexpr int ad_ftop_shockb2 = 18946;
constexpr int ad_ftop_shockb3 = 18947;
constexpr int ad_ftop_shockb4 = 18948;
constexpr int ad_ftop_shockb5 = 18949;
constexpr int ad_ftop_shockb6 = 18950;
constexpr int ad_ftop_shockb7 = 18951;
constexpr int ad_ftop_shockb8 = 18952;
constexpr int ad_ftop_shockb9 = 18953;
constexpr int ad_ftop_shockb10 = 18954;
constexpr int ad_ftop_shockc1 = 18955;
constexpr int ad_ftop_shockc2 = 18956;
constexpr int ad_ftop_shockc3 = 18957;
constexpr int ad_ftop_shockc4 = 18958;
constexpr int ad_ftop_shockc5 = 18959;
constexpr int ad_ftop_shockc6 = 18960;
constexpr int ad_ftop_shockc7 = 18961;
constexpr int ad_ftop_shockc8 = 18962;
constexpr int ad_ftop_shockc9 = 18963;
constexpr int ad_ftop_shockc10 = 18964;
constexpr int ad_ftop_deathsequence = 18965;
constexpr int ad_ftop_rise1 = 18966;
constexpr int ad_ftop_rise2 = 18967;
constexpr int ad_ftop_rise3 = 18968;
constexpr int ad_ftop_rise4 = 18969;
constexpr int ad_ftop_rise5 = 18970;
constexpr int ad_ftop_rise6 = 18971;
constexpr int ad_ftop_rise7 = 18972;
constexpr int ad_ftop_rise8 = 18973;
constexpr int ad_ftop_rise9 = 18974;
constexpr int ad_ftop_rise10 = 18975;
constexpr int ad_ftop_rise11 = 18976;
constexpr int ad_ftop_rise12 = 18977;
constexpr int ad_ftop_rise13 = 18978;
constexpr int ad_ftop_rise14 = 18979;
constexpr int ad_ftop_rise15 = 18980;
constexpr int ad_ftop_rise16 = 18981;
constexpr int ad_ftop_rise17 = 18982;
constexpr int ad_ftop_wakeup = 18983;
constexpr int ad_monster_firetopboss = 18984;
constexpr int ad_SUB_Null = 9730;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chthon_attack1_wav {69985}; // "chthon/attack1.wav"
constexpr game::StrImm chthon_death1_wav {69990}; // "chthon/death1.wav"
constexpr game::StrImm chthon_lavasplash_wav {69986}; // "chthon/lavasplash.wav"
constexpr game::StrImm chthon_pain1_wav {69989}; // "chthon/pain1.wav"
constexpr game::StrImm chthon_sight1_wav {69991}; // "chthon/sight1.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_mon_bosschthon_mdl {69988}; // "progs/mon_bosschthon.mdl"
constexpr game::StrImm tr_bosschthon {69998}; // "TR_BOSSCHTHON"
constexpr game::StrImm was_destroyed_by_the_firetop_guardian {70224}; // " was destroyed by the Firetop Guardian\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossfiretop.qc:37
void ad_ftop_track (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_track);
	if (self->enemy == G->world)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
		if (!self->enemy)
		{
			self.set (&qfields::enemy, G->world);
		}
	}
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	else if (E (self->enemy)->health < 1.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	bi::makevectors (self->angles);
	qc::ad_particle_debuff (self,
	                        self->origin + (G->v_forward * 32.0f),
	                        96.0f,
	                        qbi::rint (10.0f + (qbi::random () * 40.0f)),
	                        qk::ad_PARTICLE_BURST_FIRE);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->enemy == G->world)
	{
		if (self->state == qk::ad_FTOP_ATTACK)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		self.set (&qfields::think, self->ad_th_stand);
		return;
	}
	if (self->state == qk::ad_FTOP_IDLE)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	self.set (&qfields::think, self->ad_th_run);
}

// ad/ad_mon_bossfiretop.qc:72
void ad_ftop_idleframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_idleframe);
	if (self->deadflag > qk::DEAD_NO)
	{
		return;
	}
	self.set (&qfields::health, self->max_health);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::state, qk::ad_FTOP_IDLE);
	// self.frame = $walk1 + self.ad_walkframe;
	self.set (&qfields::frame, 17.0f + self->ad_walkframe);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 30.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	qc::ad_ftop_track (self);
}

// ad/ad_mon_bossfiretop.qc:94
void ad_ftop_attackframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_attackframe);
	if (self->deadflag > qk::DEAD_NO)
	{
		return;
	}
	self.set (&qfields::health, self->max_health);
	if (self->ad_pain_finished < G->time)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	self.set (&qfields::state, qk::ad_FTOP_ATTACK);
	// self.frame = $attack1 + self.ad_walkframe;
	self.set (&qfields::frame, 57.0f + self->ad_walkframe);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 22.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	if (self->ad_walkframe == 8.0f)
	{
		qc::ad_ftop_fire (self, glm::vec3 (100.0f, 50.0f, 250.0f));
	}
	else if (self->ad_walkframe == 19.0f)
	{
		qc::ad_ftop_fire (self, glm::vec3 (100.0f, -50.0f, 250.0f));
	}
	qc::ad_ftop_track (self);
	if (self->enemy)
	{
		qc::ad_ai_face (self);
	}
}

// ad/ad_mon_bossfiretop.qc:122
void ad_ftop_fire (Ent self, glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_fire);
	glm::vec3 ad_mdest;
	if (!self->enemy)
	{
		return;
	}
	if (self->deadflag > qk::DEAD_NO)
	{
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::chthon_attack1_wav, 1.0f, qk::ATTN_NORM);
	glm::vec3 ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	bi::makevectors (ad_offang);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_LAVABALL + (G->ad_skill * qk::ad_SPEED_LAVASKILL));
	if (G->ad_skill > qk::ad_SKILL_NORMAL)
	{
		float ad_projlen = qbi::vlen (E (self->enemy)->origin - ad_org) / self->ad_attack_speed;
		glm::vec3 ad_vec = E (self->enemy)->velocity;
		ad_vec.z = 0.0f;
		ad_mdest = E (self->enemy)->origin + (ad_projlen * ad_vec);
	}
	else
	{
		ad_mdest = E (self->enemy)->origin;
	}
	glm::vec3 ad_dir = qbi::normalize (ad_mdest - ad_org);
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_FIRETOP, self->ad_attack_speed);
}

// ad/ad_mon_bossfiretop.qc:156
void ad_ftop_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_lightning);
	if (!self->ad_movetarget2)
	{
		return;
	}
	if (!self->ad_movetarget3)
	{
		return;
	}
	glm::vec3 v0 = E (self->ad_movetarget2)->origin;
	self.set (&qfields::pos1, v0);
	v0 = E (self->ad_movetarget3)->origin;
	self.set (&qfields::pos2, v0);
	v0 = self->pos2;
	glm::vec3 v1 = qbi::normalize (self->pos2 - self->pos1) * 100.0f;
	self.set (&qfields::pos2, v0 - v1);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING3);
	qc::WriteEntity (to::everyoneLossy (), self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), self->pos1.x);
	qc::WriteCoord (to::everyoneLossy (), self->pos1.y);
	qc::WriteCoord (to::everyoneLossy (), self->pos1.z);
	qc::WriteCoord (to::everyoneLossy (), self->pos2.x);
	qc::WriteCoord (to::everyoneLossy (), self->pos2.y);
	qc::WriteCoord (to::everyoneLossy (), self->pos2.z);
}

// ad/ad_mon_bossfiretop.qc:179
void ad_ftop_pain (Ent self, Ent, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_pain);
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
}

// ad/ad_mon_bossfiretop.qc:186
static void ad_ftop_death1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_death1 = [$death1, ad_ftop_death2] {
	qc::ad_ftop_lightning (self);
	qc::sound (G->self, qk::CHAN_VOICE, self->ad_death_sound, 1.0f, qk::ATTN_NORM);
	if (QI (QCPP_SNE (self->noise3, qstr::empty)))
	{
		qc::ad_trigger_strs (self->noise3, G->self);
	}
}

// ad/ad_mon_bossfiretop.qc:198
static void ad_ftop_death9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_death9 = [$death9, ad_ftop_death10] {
	qc::sound (self, qk::CHAN_BODY, qstr::chthon_lavasplash_wav, 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
}

// ad/ad_mon_bossfiretop.qc:206
static void ad_ftop_death10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_death10 = [$death9, ad_ftop_death11] {
	G->killed_monsters = G->killed_monsters + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
	self.set (&qfields::health, -1.0f);
	qc::ad_entity_hide (self);
}

// ad/ad_mon_bossfiretop.qc:212
void ad_ftop_death11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_death11);
	bi::remove (self);
}

// ad/ad_mon_bossfiretop.qc:224
static void ad_ftop_shocka10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_shocka10 =[ $shocka10, ad_ftop_death1 ] {ad_ftop_lightning();
	qc::ad_ftop_lightning (self);
	if (self->ad_attack_finished > G->time)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_ftop_shocka1));
	}
}

// ad/ad_mon_bossfiretop.qc:237
static void ad_ftop_shockb10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_shockb10 =[ $shockb4, ad_ftop_death1 ] {ad_ftop_lightning();
	qc::ad_ftop_lightning (self);
	if (self->ad_attack_finished > G->time)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_ftop_shockb1));
	}
}

// ad/ad_mon_bossfiretop.qc:250
static void ad_ftop_shockc10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_shockc10 =[ $shockc10, ad_ftop_death1 ] {ad_ftop_lightning();
	qc::ad_ftop_lightning (self);
	if (self->ad_attack_finished > G->time)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_ftop_shockc1));
	}
}

// ad/ad_mon_bossfiretop.qc:255
void ad_ftop_deathsequence (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_deathsequence);
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::enemy, G->world);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::deadflag, qk::DEAD_DEAD);
	if (QI (QCPP_SNE (self->noise1, qstr::empty)))
	{
		self.set (&qfields::ad_movetarget2, bi::find (G->world, fld::targetname, self->noise1));
	}
	if (QI (QCPP_SNE (self->noise2, qstr::empty)))
	{
		self.set (&qfields::ad_movetarget3, bi::find (G->world, fld::targetname, self->noise2));
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::misc_power_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_finished, G->time + 1.5f);
	self.set (&qfields::lip, qbi::random ());
	if (self->lip < 0.300000012f)
	{
		game::playFrame (game::Fn (fnum::ad_ftop_shocka1), self);
		return;
	}
	if (self->lip < 0.600000024f)
	{
		game::playFrame (game::Fn (fnum::ad_ftop_shockb1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::ad_ftop_shockc1), self);
}

// ad/ad_mon_bossfiretop.qc:280
static void ad_ftop_rise2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_rise2 =[ $rise2, ad_ftop_rise3 ] {
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_VOICE;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (607392, 5, game::entry<qc::sound>);
}

// ad/ad_mon_bossfiretop.qc:296
static void ad_ftop_rise17_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ftop_rise17 =[ $rise17, ad_ftop_idleframe ] {
	self.set (&qfields::state, qk::ad_FTOP_IDLE);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_ftop_idleframe));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_ftop_attackframe));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_ftop_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_ftop_deathsequence));
}

// ad/ad_mon_bossfiretop.qc:307
void ad_ftop_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ftop_wakeup);
	// Dark lava skin
	self.set (&qfields::skin, 1.0f);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Setup model
	bi::setmodel (self, self->mdl);
	// Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// Setup trigger enemy
	self.set (&qfields::enemy, G->ad_activator);
	// Final death trigger event
	self.set (&qfields::use, game::Fn (fnum::ad_ftop_deathsequence));
	if (G->ad_ext_dppart != 0.0f)
	{
		self.set (&qfields::ad_traileffectnum, bi::particleeffectnum (qstr::tr_bosschthon));
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	game::playFrame (game::Fn (fnum::ad_ftop_rise1), self);
}

// ad/ad_mon_bossfiretop.qc:335
void ad_monster_firetopboss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_firetopboss);
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_bosschthon_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LAVA));
	bi::precache_sound (qstr::chthon_attack1_wav);
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	bi::precache_sound (qstr::misc_power_wav);
	self.set (&qfields::ad_pain_sound, qstr::chthon_pain1_wav);
	bi::precache_sound (self->ad_pain_sound);
	self.set (&qfields::ad_death_sound, qstr::chthon_death1_wav);
	bi::precache_sound (self->ad_death_sound);
	self.set (&qfields::ad_sight_sound, qstr::chthon_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	bi::precache_sound (qstr::chthon_lavasplash_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-128.0f, -128.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (128.0f, 128.0f, 256.0f));
	self.set (&qfields::ad_bboxtype, qk::ad_BBOX_CUSTOM);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, 1.0f);
	// Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_destroyed_by_the_firetop_guardian);
	// Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	qc::ad_setup_passivestate_boss (self);
	self.set (&qfields::max_health, qk::ad_MEGADEATH);
	self.set (&qfields::health, qk::ad_MEGADEATH);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::ad_classtype, qk::ad_CT_MONFIRETOP);
	self.set (&qfields::ad_classgroup, qk::ad_CG_BOSS);
	self.set (&qfields::ad_infightextra, 8.0f);
	self.set (&qfields::ad_pain_ignore, 1.0f);
	// Fast turner
	self.set (&qfields::yaw_speed, 20.0f);
	self.set (&qfields::deadflag, qk::DEAD_NO);
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	self.set (&qfields::ad_resist_cells, 0.899999976f);
	self.set (&qfields::ad_resist_rockets, 0.899999976f);
	self.set (&qfields::ad_bouncegrenade, 1.0f);
	self.set (&qfields::ad_reflectnails, 1.0f);
	G->total_monsters = G->total_monsters + 1.0f;
	self.set (&qfields::use, game::Fn (fnum::ad_ftop_wakeup));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossfiretop[] = {
	// ad/ad_mon_bossfiretop.qc:186
	{fnum::ad_ftop_death1, 48, fnum::ad_ftop_death2, ad_ftop_death1_act}, // $death1
	{fnum::ad_ftop_death2, 49, fnum::ad_ftop_death3, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $death2
	{fnum::ad_ftop_death3, 50, fnum::ad_ftop_death4, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $death3
	{fnum::ad_ftop_death4, 51, fnum::ad_ftop_death5}, // $death4
	{fnum::ad_ftop_death5, 52, fnum::ad_ftop_death6}, // $death5
	{fnum::ad_ftop_death6, 53, fnum::ad_ftop_death7}, // $death6
	{fnum::ad_ftop_death7, 54, fnum::ad_ftop_death8}, // $death7
	{fnum::ad_ftop_death8, 55, fnum::ad_ftop_death9}, // $death8
	{fnum::ad_ftop_death9, 56, fnum::ad_ftop_death10, ad_ftop_death9_act}, // $death9
	{fnum::ad_ftop_death10, 56, fnum::ad_ftop_death11, ad_ftop_death10_act}, // $death9

	// ad/ad_mon_bossfiretop.qc:215
	{fnum::ad_ftop_shocka1, 80, fnum::ad_ftop_shocka2, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka1
	{fnum::ad_ftop_shocka2, 81, fnum::ad_ftop_shocka3, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka2
	{fnum::ad_ftop_shocka3, 82, fnum::ad_ftop_shocka4, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka3
	{fnum::ad_ftop_shocka4, 83, fnum::ad_ftop_shocka5, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka4
	{fnum::ad_ftop_shocka5, 84, fnum::ad_ftop_shocka6, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka5
	{fnum::ad_ftop_shocka6, 85, fnum::ad_ftop_shocka7, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka6
	{fnum::ad_ftop_shocka7, 86, fnum::ad_ftop_shocka8, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka7
	{fnum::ad_ftop_shocka8, 87, fnum::ad_ftop_shocka9, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka8
	{fnum::ad_ftop_shocka9, 88, fnum::ad_ftop_shocka10, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shocka9
	{fnum::ad_ftop_shocka10, 89, fnum::ad_ftop_death1, ad_ftop_shocka10_act}, // $shocka10

	// ad/ad_mon_bossfiretop.qc:228
	{fnum::ad_ftop_shockb1, 90, fnum::ad_ftop_shockb2, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb1
	{fnum::ad_ftop_shockb2, 91, fnum::ad_ftop_shockb3, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb2
	{fnum::ad_ftop_shockb3, 92, fnum::ad_ftop_shockb4, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb3
	{fnum::ad_ftop_shockb4, 93, fnum::ad_ftop_shockb5, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb4
	{fnum::ad_ftop_shockb5, 94, fnum::ad_ftop_shockb6, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb5
	{fnum::ad_ftop_shockb6, 95, fnum::ad_ftop_shockb7, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb6
	{fnum::ad_ftop_shockb7, 90, fnum::ad_ftop_shockb8, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb1
	{fnum::ad_ftop_shockb8, 91, fnum::ad_ftop_shockb9, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb2
	{fnum::ad_ftop_shockb9, 92, fnum::ad_ftop_shockb10, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockb3
	{fnum::ad_ftop_shockb10, 93, fnum::ad_ftop_death1, ad_ftop_shockb10_act}, // $shockb4

	// ad/ad_mon_bossfiretop.qc:241
	{fnum::ad_ftop_shockc1, 96, fnum::ad_ftop_shockc2, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc1
	{fnum::ad_ftop_shockc2, 97, fnum::ad_ftop_shockc3, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc2
	{fnum::ad_ftop_shockc3, 98, fnum::ad_ftop_shockc4, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc3
	{fnum::ad_ftop_shockc4, 99, fnum::ad_ftop_shockc5, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc4
	{fnum::ad_ftop_shockc5, 100, fnum::ad_ftop_shockc6, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc5
	{fnum::ad_ftop_shockc6, 101, fnum::ad_ftop_shockc7, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc6
	{fnum::ad_ftop_shockc7, 102, fnum::ad_ftop_shockc8, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc7
	{fnum::ad_ftop_shockc8, 103, fnum::ad_ftop_shockc9, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc8
	{fnum::ad_ftop_shockc9, 104, fnum::ad_ftop_shockc10, [] (Ent self) { qc::ad_ftop_lightning (self); }}, // $shockc9
	{fnum::ad_ftop_shockc10, 105, fnum::ad_ftop_death1, ad_ftop_shockc10_act}, // $shockc10

	// ad/ad_mon_bossfiretop.qc:278
	{fnum::ad_ftop_rise1, 0, fnum::ad_ftop_rise2, [] (Ent self) { qc::sound (self, qk::CHAN_WEAPON, qstr::chthon_lavasplash_wav, 1.0f, qk::ATTN_NORM); }}, // $rise1
	{fnum::ad_ftop_rise2, 1, fnum::ad_ftop_rise3, ad_ftop_rise2_act}, // $rise2
	{fnum::ad_ftop_rise3, 2, fnum::ad_ftop_rise4}, // $rise3
	{fnum::ad_ftop_rise4, 3, fnum::ad_ftop_rise5}, // $rise4
	{fnum::ad_ftop_rise5, 4, fnum::ad_ftop_rise6}, // $rise5
	{fnum::ad_ftop_rise6, 5, fnum::ad_ftop_rise7}, // $rise6
	{fnum::ad_ftop_rise7, 6, fnum::ad_ftop_rise8}, // $rise7
	{fnum::ad_ftop_rise8, 7, fnum::ad_ftop_rise9}, // $rise8
	{fnum::ad_ftop_rise9, 8, fnum::ad_ftop_rise10}, // $rise9
	{fnum::ad_ftop_rise10, 9, fnum::ad_ftop_rise11}, // $rise10
	{fnum::ad_ftop_rise11, 10, fnum::ad_ftop_rise12}, // $rise11
	{fnum::ad_ftop_rise12, 11, fnum::ad_ftop_rise13}, // $rise12
	{fnum::ad_ftop_rise13, 12, fnum::ad_ftop_rise14}, // $rise13
	{fnum::ad_ftop_rise14, 13, fnum::ad_ftop_rise15}, // $rise14
	{fnum::ad_ftop_rise15, 14, fnum::ad_ftop_rise16}, // $rise15
	{fnum::ad_ftop_rise16, 15, fnum::ad_ftop_rise17}, // $rise16
	{fnum::ad_ftop_rise17, 16, fnum::ad_ftop_idleframe, ad_ftop_rise17_act}, // $rise17
};
// clang-format on
extern const game::FrameTable ad_mon_bossfiretop_frames {frames_ad_mon_bossfiretop,
                                                         (int)Q_COUNTOF (frames_ad_mon_bossfiretop)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
