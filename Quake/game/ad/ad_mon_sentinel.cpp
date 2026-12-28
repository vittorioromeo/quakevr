// ad_mon_sentinel.cpp -- the game code of QuakeC's ad/ad_mon_sentinel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "projectile_speeds.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_sentinel.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_sent_update = 17055;
constexpr int ad_sent_stand = 17056;
constexpr int ad_sent_walk = 17057;
constexpr int ad_sent_run = 17058;
constexpr int ad_sent_attack = 17059;
constexpr int ad_sent_inpain = 17060;
constexpr int ad_sent_pain = 17061;
constexpr int ad_sent_die = 17062;
constexpr int ad_monster_sentinel = 17063;
constexpr int ad_SentinelCheckAttack = 10285;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm jim_explode_major_wav {69240}; // "jim/explode_major.wav"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_metal3_mdl {69038}; // "progs/gib_metal3.mdl"
constexpr game::StrImm progs_mon_sentinel_mdl {69479}; // "progs/mon_sentinel.mdl"
constexpr game::StrImm sentinel_laser_wav {69478}; // "sentinel/laser.wav"
constexpr game::StrImm sentinel_nail_wav {69477}; // "sentinel/nail.wav"
constexpr game::StrImm sentinel_widle1_wav {69480}; // "sentinel/widle1.wav"
constexpr game::StrImm sentinel_widle2_wav {69481}; // "sentinel/widle2.wav"
constexpr game::StrImm sentinel_wpain_wav {69482}; // "sentinel/wpain.wav"
constexpr game::StrImm sentinel_wsight_wav {69483}; // "sentinel/wsight.wav"
constexpr game::StrImm was_scorched_by_a_sentinel_nl {69484}; // " was scorched by a Sentinel\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_sentinel.qc:43
void ad_sent_update ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_update);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->ad_idletimer < G->time)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $idle1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 9.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	QSETF (G->self, fld::nextthink, 581579, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_sent_update));
	if (E (G->self)->ad_attack_timer == qk::ad_SENT_STAND)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
		if ((E (G->self)->velocity.x == 0.0f) && (E (G->self)->velocity.y == 0.0f))
		{
			if (E (G->self)->ad_attack_finished < G->time)
			{
				game::self ().set (&qfields::ad_attack_finished, G->time + 2.0f);
				if (E (G->self)->lip < 1.0f)
				{
					game::self ().set (&qfields::lip, 1.0f);
				}
				else
				{
					game::self ().set (&qfields::lip, -1.0f);
				}
				QSETF (G->self, fld::velocity_z, 581613, 2.0f * E (G->self)->lip);
			}
		}
		qc::ad_ai_stand ();
		return;
	}
	if (E (G->self)->ad_attack_timer == qk::ad_SENT_WALK)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		qc::ad_ai_walk (8.0f);
		return;
	}
	if (E (G->self)->ad_attack_timer == qk::ad_SENT_RUN)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		if (qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
		{
			game::self ().set (&qfields::ad_movespeed, -1.0f);
			qc::ad_ai_run (0.0f);
			return;
		}
		game::self ().set (&qfields::ad_movespeed, 1.0f);
		qc::ad_ai_run (8.0f);
	}
}

// ad/ad_mon_sentinel.qc:102
void ad_sent_stand ()
{
	const FnFrame frame (fnum::ad_sent_stand);
	game::self ().set (&qfields::ad_attack_timer, qk::ad_SENT_STAND);
	qc::ad_sent_update ();
}

// ad/ad_mon_sentinel.qc:103
void ad_sent_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_walk);
	game::self ().set (&qfields::ad_attack_timer, qk::ad_SENT_WALK);
	qc::ad_sent_update ();
}

// ad/ad_mon_sentinel.qc:104
void ad_sent_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_run);
	game::self ().set (&qfields::ad_attack_timer, qk::ad_SENT_RUN);
	qc::ad_sent_update ();
}

// ad/ad_mon_sentinel.qc:110
void ad_sent_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_attack);
	self.set (&qfields::think, game::Fn (fnum::ad_sent_run));
	int t1 = QCPP_ADDRESS (self, fld::nextthink, 581663);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	int t0 = self->enemy.ofs ();
	if (t0)
	{
		t1 = QI (self->health > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visxray (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 12.0f), 0.0f)))
		{
			return;
		}
		self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
		bi::makevectors (self->angles);
		glm::vec3 v0 = self->origin;
		glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
		glm::vec3 ad_dir = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
		glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
		self.set (&qfields::ad_attack_speed, qk::ad_SPEED_SENTPROJ + (G->ad_skill * qk::ad_SPEED_SENTPROJSKILL));
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_SENTINEL_NAIL) != 0.0f)
		{
			if (qbi::random () < 0.200000003f)
			{
				qc::sound (self, qk::CHAN_WEAPON, qstr::sentinel_nail_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_rocket1i_wav, 1.0f, qk::ATTN_NORM);
			}
			qc::ad_launch_projectile (self, ad_org, ad_vec, qk::ad_CT_PROJ_MONNG, self->ad_attack_speed * projectile::nailScale);
			return;
		}
		if (qbi::random () < 0.200000003f)
		{
			qc::sound (self, qk::CHAN_WEAPON, qstr::sentinel_laser_wav, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
		}
		qc::ad_launch_projectile (self, ad_org, ad_vec, qk::ad_CT_PROJ_LASER, self->ad_attack_speed);
	}
}

// ad/ad_mon_sentinel.qc:152
void ad_sent_inpain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_inpain);
	// self.frame = $pain1 + self.ad_inpain;
	self.set (&qfields::frame, 10.0f + self->ad_inpain);
	qc::ad_ai_backface (self, 5.0f - self->ad_inpain);
	self.set (&qfields::think, game::Fn (fnum::ad_sent_inpain));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->ad_inpain == 0.0f)
	{
		qc::ad_particle_dust (self, self->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	}
	else if (self->ad_inpain >= 5.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
}

// ad/ad_mon_sentinel.qc:178
void ad_sent_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_inpain, 0.0f);
	qc::ad_sent_inpain (self);
}

// ad/ad_mon_sentinel.qc:194
void ad_sent_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_die);
	qc::ad_monster_death_precheck ();
	qc::ad_particle_dust (game::self (), E (G->self)->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, E (G->self)->origin, Str (QI (E (G->self)->ad_death_sound.bits ())));
	qc::ad_entity_hide (G->self);
	game::self ().set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
	game::self ().set (&qfields::health, -100.0f);
	qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 5.0f, 1.0f);
	game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_METAL);
	qc::ad_ThrowGib (game::self (), 11.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 12.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
}

// ad/ad_mon_sentinel.qc:223
void ad_monster_sentinel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sentinel);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	// AD naming
	self.set (&qfields::mdl, qstr::progs_mon_sentinel_mdl);
	// Breakable metal
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_metal1_mdl);
	// Breakable metal
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_metal3_mdl);
	bi::precache_model (self->mdl);
	// Generic metal1_2
	bi::precache_model (self->ad_gib1mdl);
	// Generic metal1_2
	bi::precache_model (self->ad_gib2mdl);
	self.set (&qfields::ad_idle_sound, qstr::sentinel_widle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::sentinel_widle2_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	// Copy of enforcer laser
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	// Unique laser fire
	bi::precache_sound (qstr::sentinel_laser_wav);
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SENTINEL_NAIL) != 0.0f)
	{
		// Nail version
		self.set (&qfields::ad_exactskin, 1.0f);
		// Copy of freddie nails
		bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
		bi::precache_sound (qstr::weapons_rocket1i_wav);
		// Unique nail fire
		bi::precache_sound (qstr::sentinel_nail_wav);
	}
	self.set (&qfields::ad_pain_sound, qstr::sentinel_wpain_wav);
	bi::precache_sound (self->ad_pain_sound);
	self.set (&qfields::ad_death_sound, qstr::jim_explode_major_wav);
	bi::precache_sound (self->ad_death_sound);
	self.set (&qfields::ad_sight_sound, qstr::sentinel_wsight_wav);
	bi::precache_sound (self->ad_sight_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 75.0f);
	}
	// Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	self.set (&qfields::ad_gibbed, 0.0f);
	// Sometimes flinch
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// Silent feet
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// Custom height
	if (self->height == 0.0f)
	{
		self.set (&qfields::height, 32.0f);
	}
	// Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// Reset frame counter
	self.set (&qfields::ad_walkframe, 0.0f);
	// front/middle of body
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 14.0f));
	// Has no front facing
	self.set (&qfields::ad_sight_nofront, 1.0f);
	self.set (&qfields::ad_deathstring, qstr::was_scorched_by_a_sentinel_nl);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_SentinelCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_sent_stand));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_sent_walk));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_sent_run));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_sent_attack));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_sent_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_sent_die));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONSENTINEL);
	self.set (&qfields::ad_classgroup, qk::ad_CG_ROBOT);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	qc::ad_monster_start ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
