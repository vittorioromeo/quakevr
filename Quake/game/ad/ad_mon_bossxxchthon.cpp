// ad_mon_bossxxchthon.cpp -- the game code of QuakeC's ad/ad_mon_bossxxchthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossxxchthon.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int oldorigin_z = 15;
constexpr int ad_exactskin = 3383;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_xxchthon_FindTarget = 18721;
constexpr int ad_xxchthon_WaveSetupHP = 18722;
constexpr int ad_xxchthon_WaveCheck = 18723;
constexpr int ad_xxchthon_WaveTrigger = 18724;
constexpr int ad_xxchthon_idleframe = 18725;
constexpr int ad_xxchthon_idle = 18726;
constexpr int ad_xxchthon_missile = 18727;
constexpr int ad_xxchthon_attackframe = 18728;
constexpr int ad_xxchthon_attack = 18729;
constexpr int ad_xxchthon_shakeattack = 18730;
constexpr int ad_xxchthon_shakeframe = 18731;
constexpr int ad_xxchthon_shake = 18732;
constexpr int ad_xxchthon_pain = 18733;
constexpr int ad_xxchthon_lavasplash = 18734;
constexpr int ad_xxchthon_explode = 18735;
constexpr int ad_xxchthon_explosion = 18736;
constexpr int ad_xxchthon_death1 = 18737;
constexpr int ad_xxchthon_death2 = 18738;
constexpr int ad_xxchthon_death3 = 18739;
constexpr int ad_xxchthon_death4 = 18740;
constexpr int ad_xxchthon_death5 = 18741;
constexpr int ad_xxchthon_death6 = 18742;
constexpr int ad_xxchthon_death7 = 18743;
constexpr int ad_xxchthon_death8 = 18744;
constexpr int ad_xxchthon_death9 = 18745;
constexpr int ad_xxchthon_die = 18746;
constexpr int ad_xxchthon_rise1 = 18747;
constexpr int ad_xxchthon_rise2 = 18748;
constexpr int ad_xxchthon_rise3 = 18749;
constexpr int ad_xxchthon_rise4 = 18750;
constexpr int ad_xxchthon_rise5 = 18751;
constexpr int ad_xxchthon_rise6 = 18752;
constexpr int ad_xxchthon_rise7 = 18753;
constexpr int ad_xxchthon_rise8 = 18754;
constexpr int ad_xxchthon_rise9 = 18755;
constexpr int ad_xxchthon_rise10 = 18756;
constexpr int ad_xxchthon_rise11 = 18757;
constexpr int ad_xxchthon_rise12 = 18758;
constexpr int ad_xxchthon_rise13 = 18759;
constexpr int ad_xxchthon_rise14 = 18760;
constexpr int ad_xxchthon_rise15 = 18761;
constexpr int ad_xxchthon_rise16 = 18762;
constexpr int ad_xxchthon_rise17 = 18763;
constexpr int ad_xxchthon_awake = 18764;
constexpr int ad_monster_chthon = 18765;
constexpr int ad_SUB_Null = 9730;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chthon_attack1_wav {69985}; // "chthon/attack1.wav"
constexpr game::StrImm chthon_bounce_wav {67666}; // "chthon/bounce.wav"
constexpr game::StrImm chthon_death1_wav {69990}; // "chthon/death1.wav"
constexpr game::StrImm chthon_idle1_wav {70024}; // "chthon/idle1.wav"
constexpr game::StrImm chthon_lavasplash_wav {69986}; // "chthon/lavasplash.wav"
constexpr game::StrImm chthon_pain1_wav {69989}; // "chthon/pain1.wav"
constexpr game::StrImm chthon_sight1_wav {69991}; // "chthon/sight1.wav"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {70032}; // "........ ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm force_wave_hp {70020}; // "...... Force Wave HP ("
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm missing_trigger_name_nl {70031}; // "........ Missing trigger name!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm no_monster_count_nl {68090}; // ") - no monster count\n"
constexpr game::StrImm progs_mon_bosschthon_mdl {69988}; // "progs/mon_bosschthon.mdl"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm te_lavasplash {70022}; // "TE_LAVASPLASH"
constexpr game::StrImm te_slimesplash {70021}; // "TE_SLIMESPLASH"
constexpr game::StrImm tr_bosschthon {69998}; // "TR_BOSSCHTHON"
constexpr game::StrImm tr_bosschthongrn {70023}; // "TR_BOSSCHTHONGRN"
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm was_blown_apart_by_chthon_nl {69999}; // " was blown apart by Chthon\n"
constexpr game::StrImm wave {69817}; // "...... Wave ("
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossxxchthon.qc:42
float ad_xxchthon_FindTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_FindTarget);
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
	if (self->ad_sight_nofront == 0.0f && !qc::ad_infront (self, Ent (ad_client)))
	{
		return 0.0f;
	}
	self.set (&qfields::enemy, Ent (ad_client));
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	return 1.0f;
}

// ad/ad_mon_bossxxchthon.qc:79
void ad_xxchthon_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_WaveSetupHP);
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

// ad/ad_mon_bossxxchthon.qc:105
float ad_xxchthon_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_WaveCheck);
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
		}
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		qc::ad_xxchthon_WaveSetupHP (self);
		// Frenzy mode
		self.set (&qfields::style, qk::ad_CHTHON_PHASE3);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_mon_bossxxchthon.qc:130
void ad_xxchthon_WaveTrigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_WaveTrigger);
	qc::ad_T_Damage (G->self, G->self, G->self, (E (G->self)->health - E (G->self)->ad_bosswavetrig) + 1.0f, qk::ad_NOARMOR);
	game::dprint (qstr::force_wave_hp, E (G->self)->health, qstr::trig, E (G->self)->ad_bosswavetrig, qstr::nl);
}

// ad/ad_mon_bossxxchthon.qc:144
void ad_xxchthon_idleframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_idleframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 30.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_xxchthon_idleframe));
	// self.frame = $walk1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 17.0f + E (G->self)->ad_walkframe);
	if (qc::ad_xxchthon_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_jump);
	}
	else
	{
		if (qc::ad_xxchthon_FindTarget (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_missile);
		}
	}
	if (qbi::random () < 0.100000001f)
	{
		game::self ().set (&qfields::ad_sight_nofront, 1.0f);
		float t91 = qc::ad_anglemod ((E (G->self)->angles.y + 45.0f) + (qbi::random () * 90.0f));
		game::self ().set (&qfields::ideal_yaw, t91);
		bi::ChangeYaw ();
	}
}

// ad/ad_mon_bossxxchthon.qc:176
void ad_xxchthon_idle ()
{
	const FnFrame frame (fnum::ad_xxchthon_idle);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_xxchthon_idleframe ();
}

// ad/ad_mon_bossxxchthon.qc:182
void ad_xxchthon_missile (Ent self, glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_missile);
	glm::vec3 ad_mdest;
	if (!self->enemy)
	{
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::chthon_attack1_wav, 1.0f, qk::ATTN_NORM);
	glm::vec3 ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	bi::makevectors (ad_offang);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	self.set (&qfields::ad_attack_speed, self->pos1.x + (G->ad_skill * self->pos1.y));
	if (G->ad_skill > qk::ad_SKILL_HARD)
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
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_CHTHON, self->ad_attack_speed);
}

// ad/ad_mon_bossxxchthon.qc:215
void ad_xxchthon_attackframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_attackframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			break;
		case 7:
			qc::ad_xxchthon_missile (game::self (), glm::vec3 (100.0f, 100.0f, 200.0f));
			break;
		case 18:
			qc::ad_xxchthon_missile (game::self (), glm::vec3 (100.0f, -100.0f, 200.0f));
			break;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 22.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_xxchthon_attackframe));
	game::self ().set (&qfields::ad_sight_nofront, 0.0f);
	// self.frame = $attack1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 57.0f + E (G->self)->ad_walkframe);
	if (qc::ad_xxchthon_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_jump);
		return;
	}
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	else if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	else if ((float)((int)E (E (G->self)->enemy)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	if (!E (G->self)->enemy)
	{
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	qc::ad_ai_face (game::self ());
}

// ad/ad_mon_bossxxchthon.qc:254
void ad_xxchthon_attack ()
{
	const FnFrame frame (fnum::ad_xxchthon_attack);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_xxchthon_attackframe ();
}

// ad/ad_mon_bossxxchthon.qc:260
void ad_xxchthon_shakeattack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_shakeattack);
	self.set (&qfields::ad_attack_speed, self->ad_pos3.x);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->dest2);
	glm::vec3 ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_ang.y = qbi::rint (qbi::random () * 360.0f);
	bi::makevectors (ad_ang);
	glm::vec3 ad_dir = G->v_forward * self->ad_attack_speed;
	ad_dir.z = self->ad_pos3.y;
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_CHTHON2);
}

// ad/ad_mon_bossxxchthon.qc:285
void ad_xxchthon_shakeframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_shakeframe);
	if (qbi::random () < 0.75f)
	{
		qc::ad_xxchthon_shakeattack (self);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_xxchthon_shakeframe));
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 9.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
		self.set (&qfields::count, self->count + 1.0f);
		self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
		if (self->count > 1.0f)
		{
			qc::ad_Resist_ChangeType (self, 0.0f);
			self.set (&qfields::style, qk::ad_CHTHON_PHASE2);
			self.set (&qfields::think, self->ad_th_missile);
		}
		// if (self.ad_inpain == 0) self.frame = $shocka1 + self.ad_walkframe;
	}
	if (self->ad_inpain == 0.0f)
	{
		self.set (&qfields::frame, 80.0f + self->ad_walkframe);
		return;
	}
	// else self.frame = $shockc1 + self.ad_walkframe;
	self.set (&qfields::frame, 96.0f + self->ad_walkframe);
}

// ad/ad_mon_bossxxchthon.qc:316
void ad_xxchthon_shake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_shake);
	qc::sound (self, qk::CHAN_VOICE, self->ad_sight_sound, 1.0f, qk::ATTN_NORM);
	qc::ad_Resist_ChangeType (self, 1.0f);
	self.set (&qfields::ad_inpain, 0.0f);
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_xxchthon_shakeframe (self);
}

// ad/ad_mon_bossxxchthon.qc:328
void ad_xxchthon_pain (Ent ad_inflictor, Ent, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_pain);
	if (qc::ad_xxchthon_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_jump);
		return;
	}
	game::self ().set (&qfields::ad_pain_finished, (G->time + 2.0f) + (qbi::random () * 2.0f));
	qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 200.0f, 50.0f, 150.0f);
	if (ad_damage > 30.0f)
	{
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 200.0f, 50.0f, 250.0f);
	}
	if ((qbi::random () < 0.200000003f) && (ad_damage > 30.0f))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_mon_bossxxchthon.qc:345
void ad_xxchthon_lavasplash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_lavasplash);
	qc::sound (self, qk::CHAN_BODY, qstr::chthon_lavasplash_wav, 1.0f, qk::ATTN_NORM);
	if (G->ad_ext_dppart != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_CHTHON_GREEN) != 0.0f)
		{
			bi::particleeffectnum (qstr::te_slimesplash);
			bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			return;
		}
		bi::particleeffectnum (qstr::te_lavasplash);
		bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
}

// ad/ad_mon_bossxxchthon.qc:366
void ad_xxchthon_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_explode);
	qc::ad_entity_hide (self);
	self.set (&qfields::max_health, qk::ad_MON_GIBEXPLOSION);
	// lava explosions
	qc::ad_ThrowGib (self, 11.0f, 15.0f + qbi::rint (qbi::random () * 10.0f));
}

// ad/ad_mon_bossxxchthon.qc:377
void ad_xxchthon_explosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_explosion);
	glm::vec3 v0 = self->origin;
	self.set (&qfields::oldorigin, v0 + qc::ad_vecrand (0.0f, 100.0f, 1.0f));
	QSETF (self, fld::oldorigin_z, 602569, (self->origin.z + 50.0f) + (qbi::random () * 100.0f));
	qc::ad_SpawnProjectileSmoke (self->oldorigin, 100.0f, 400.0f, 100.0f);
	if (qbi::random () < 0.5f)
	{
		self.set (&qfields::lip, qk::ad_EXPLODE_MED);
	}
	else
	{
		self.set (&qfields::lip, qk::ad_EXPLODE_BIG);
	}
	qc::ad_SpawnExplosion (self->lip, self->oldorigin, qstr::empty);
	qc::ad_ThrowGib (self, 11.0f, 1.0f);
}

// ad/ad_mon_bossxxchthon.qc:403
void ad_xxchthon_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_die);
	// Game Over for Chthon!
	self.set (&qfields::style, qk::ad_CHTHON_PHASE4);
	// the rock finally crashed
	self.set (&qfields::deadflag, qk::DEAD_DEAD);
	// Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// no longer need to block
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::max_health, qk::ad_MON_GIBEXPLOSION);
	qc::sound (self, qk::CHAN_VOICE, qstr::chthon_death1_wav, 1.0f, qk::ATTN_NORM);
	game::playFrame (game::Fn (fnum::ad_xxchthon_death1));
}

// ad/ad_mon_bossxxchthon.qc:418
static void ad_xxchthon_rise2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_xxchthon_rise2 =[ $rise2, ad_xxchthon_rise3 ] {
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_VOICE;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (602645, 5, game::entry<qc::sound>);
}

// ad/ad_mon_bossxxchthon.qc:434
static void ad_xxchthon_rise17_act (Ent self)
{
	QCPP_VM ();
	// void() ad_xxchthon_rise17 =[ $rise17, ad_xxchthon_attack ] {
	if (self->ad_bosswaveuse > 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::ad_xxchthon_WaveTrigger));
	}
	// Start fighting
	self.set (&qfields::style, qk::ad_CHTHON_PHASE2);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
}

// ad/ad_mon_bossxxchthon.qc:445
void ad_xxchthon_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_awake);
	// No more triggers
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Rising from Lava
	self.set (&qfields::style, qk::ad_CHTHON_PHASE1);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, self->ad_exactskin);
	// Setup model
	bi::setmodel (self, self->mdl);
	// Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// Still immune to damage
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Average Speed
	self.set (&qfields::yaw_speed, 20.0f);
	// Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// No infighting
	self.set (&qfields::ad_noinfighting, 1.0f);
	if (self->ad_delaymonstercount != 0.0f)
	{
		self.set (&qfields::ad_delaymonstercount, 0.0f);
		self.set (&qfields::ad_nomonstercount, 0.0f);
		G->total_monsters = G->total_monsters + 1.0f;
		qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
	}
	// Double check values
	qc::ad_Resist_CheckRange (self);
	// Save for Later
	qc::ad_Resist_Save (self);
	if (self->ad_bosswave < 1.0f)
	{
		self.set (&qfields::ad_bosswavetotal, 5.0f);
	}
	else
	{
		self.set (&qfields::ad_bosswavetotal, self->ad_bosswave);
	}
	self.set (&qfields::ad_bosswave, 1.0f);
	if (self->ad_bosswaveqty < 1.0f)
	{
		self.set (&qfields::ad_bosswaveqty, 500.0f);
	}
	self.set (&qfields::max_health, self->ad_bosswavetotal * self->ad_bosswaveqty);
	qc::ad_xxchthon_WaveSetupHP (self);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_xxchthon_idle));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_xxchthon_idle));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_xxchthon_idle));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_xxchthon_attack));
	self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_xxchthon_shake));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_xxchthon_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_xxchthon_die));
	// Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	self.set (&qfields::enemy, G->ad_activator);
	if (G->ad_ext_dppart != 0.0f)
	{
		self.set (&qfields::ad_traileffectnum, bi::particleeffectnum (self->ad_dpp_name));
	}
	game::playFrame (game::Fn (fnum::ad_xxchthon_rise1), self);
}

// ad/ad_mon_bossxxchthon.qc:510
void ad_monster_chthon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_chthon);
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_bosschthon_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (Str (G->ad_MODEL_PROJ_CHTHON1));
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_CHTHON1));
	self.set (&qfields::ad_gib1frame, 9.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_CHTHON_GREEN) != 0.0f)
	{
		self.set (&qfields::ad_gib1skin, 2.0f);
		self.set (&qfields::skin, 2.0f);
		bi::precache_model (Str (G->ad_MODEL_PROJ_SLIME));
		self.set (&qfields::ad_dpp_name, qstr::tr_bosschthongrn);
		self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		self.set (&qfields::ad_poisonous, 1.0f);
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_CHTHON_RED) != 0.0f)
		{
			self.set (&qfields::ad_gib1skin, 1.0f);
			self.set (&qfields::skin, 1.0f);
		}
		bi::precache_model (Str (G->ad_MODEL_PROJ_LAVA));
		self.set (&qfields::ad_dpp_name, qstr::tr_bosschthon);
		self.set (&qfields::ad_poisonous, 0.0f);
	}
	self.set (&qfields::ad_idle_sound, qstr::chthon_idle1_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (qstr::chthon_attack1_wav);
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	bi::precache_sound (qstr::chthon_bounce_wav);
	self.set (&qfields::ad_pain_sound, qstr::chthon_pain1_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (qstr::chthon_death1_wav);
	self.set (&qfields::ad_sight_sound, qstr::chthon_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	bi::precache_sound (qstr::chthon_lavasplash_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-80.0f, -80.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (80.0f, 80.0f, 256.0f));
	self.set (&qfields::ad_bboxtype, qk::ad_BBOX_CUSTOM);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, 1.0f);
	self.set (&qfields::max_health, qk::ad_MEGADEATH);
	self.set (&qfields::health, qk::ad_MEGADEATH);
	self.set (&qfields::ad_pain_finished, qk::ad_LARGE_TIMER);
	// no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_blown_apart_by_chthon_nl);
	// Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	self.set (&qfields::frame, 0.0f);
	QSETF (self, fld::ad_exactskin, 602892, self->skin);
	qc::ad_setup_passivestate_boss (self);
	// Shambler level
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// Immune to damage
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// 360 degree wakeup
	self.set (&qfields::ad_sight_nofront, 1.0f);
	// used to stop death re-triggering
	self.set (&qfields::deadflag, qk::DEAD_NO);
	// Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	if (qc::ad_CheckZeroVector (self->pos1) != 0.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (250.0f, 50.0f, 0.0f));
	}
	if (qc::ad_CheckZeroVector (self->pos2) != 0.0f)
	{
		self.set (&qfields::pos2, qk::ad_DAMAGE_RLPLAYER);
	}
	if (qc::ad_CheckZeroVector (self->ad_pos3) != 0.0f)
	{
		self.set (&qfields::ad_pos3, glm::vec3 (300.0f, 500.0f, 40.0f));
	}
	if (qc::ad_CheckZeroVector (self->dest2) != 0.0f)
	{
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 96.0f));
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MONXXCHTHON);
	self.set (&qfields::ad_classgroup, qk::ad_CG_BOSS);
	self.set (&qfields::style, 0.0f);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_trigger_name_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	if ((self->ad_nomonstercount > 0.0f) || (self->ad_delaymonstercount > 0.0f))
	{
		if (E (G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->targetname, qstr::no_monster_count_nl);
		}
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
	}
	qc::ad_monster_devmarker (self);
	self.set (&qfields::use, game::Fn (fnum::ad_xxchthon_awake));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossxxchthon[] = {
	// ad/ad_mon_bossxxchthon.qc:391
	{fnum::ad_xxchthon_death1, 48, fnum::ad_xxchthon_death2}, // $death1
	{fnum::ad_xxchthon_death2, 49, fnum::ad_xxchthon_death3, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death2
	{fnum::ad_xxchthon_death3, 50, fnum::ad_xxchthon_death4, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death3
	{fnum::ad_xxchthon_death4, 51, fnum::ad_xxchthon_death5, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death4
	{fnum::ad_xxchthon_death5, 52, fnum::ad_xxchthon_death6, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death5
	{fnum::ad_xxchthon_death6, 53, fnum::ad_xxchthon_death7, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death6
	{fnum::ad_xxchthon_death7, 54, fnum::ad_xxchthon_death8, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death7
	{fnum::ad_xxchthon_death8, 55, fnum::ad_xxchthon_death9, [] (Ent self) { qc::ad_xxchthon_explosion (self); }}, // $death8
	{fnum::ad_xxchthon_death9, 56, fnum::ad_xxchthon_explode, [] (Ent self) { qc::ad_xxchthon_lavasplash (self); }}, // $death9

	// ad/ad_mon_bossxxchthon.qc:417
	{fnum::ad_xxchthon_rise1, 0, fnum::ad_xxchthon_rise2, [] (Ent self) { qc::ad_xxchthon_lavasplash (self); }}, // $rise1
	{fnum::ad_xxchthon_rise2, 1, fnum::ad_xxchthon_rise3, ad_xxchthon_rise2_act}, // $rise2
	{fnum::ad_xxchthon_rise3, 2, fnum::ad_xxchthon_rise4}, // $rise3
	{fnum::ad_xxchthon_rise4, 3, fnum::ad_xxchthon_rise5, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise4
	{fnum::ad_xxchthon_rise5, 4, fnum::ad_xxchthon_rise6}, // $rise5
	{fnum::ad_xxchthon_rise6, 5, fnum::ad_xxchthon_rise7, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise6
	{fnum::ad_xxchthon_rise7, 6, fnum::ad_xxchthon_rise8}, // $rise7
	{fnum::ad_xxchthon_rise8, 7, fnum::ad_xxchthon_rise9, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise8
	{fnum::ad_xxchthon_rise9, 8, fnum::ad_xxchthon_rise10}, // $rise9
	{fnum::ad_xxchthon_rise10, 9, fnum::ad_xxchthon_rise11, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise10
	{fnum::ad_xxchthon_rise11, 10, fnum::ad_xxchthon_rise12}, // $rise11
	{fnum::ad_xxchthon_rise12, 11, fnum::ad_xxchthon_rise13, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise12
	{fnum::ad_xxchthon_rise13, 12, fnum::ad_xxchthon_rise14}, // $rise13
	{fnum::ad_xxchthon_rise14, 13, fnum::ad_xxchthon_rise15, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise14
	{fnum::ad_xxchthon_rise15, 14, fnum::ad_xxchthon_rise16}, // $rise15
	{fnum::ad_xxchthon_rise16, 15, fnum::ad_xxchthon_rise17, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise16
	{fnum::ad_xxchthon_rise17, 16, fnum::ad_xxchthon_attack, ad_xxchthon_rise17_act}, // $rise17
};
// clang-format on
extern const game::FrameTable ad_mon_bossxxchthon_frames {frames_ad_mon_bossxxchthon,
                                                          (int)Q_COUNTOF (frames_ad_mon_bossxxchthon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
