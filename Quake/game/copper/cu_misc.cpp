// cu_misc.cpp -- the game code of QuakeC's copper/cu_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_misc.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int cu_strength = 4341;
constexpr int cu_cnt = 4334;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_info_null = 22606;
constexpr int cu_info_notnull = 22607;
constexpr int cu_misc_model_animate = 22608;
constexpr int cu_misc_model_use = 22609;
constexpr int cu_misc_model = 22610;
constexpr int cu_target_heal_setmax = 22611;
constexpr int cu_target_heal_do = 22612;
constexpr int cu_target_heal_use = 22613;
constexpr int cu_target_heal = 22614;
constexpr int cu_target_kill_remove = 22615;
constexpr int cu_target_kill_rando = 22616;
constexpr int cu_target_kill_go = 22617;
constexpr int cu_target_kill_use = 22618;
constexpr int cu_target_kill = 22619;
constexpr int cu_toggle_autosave = 22620;
constexpr int cu_target_autosave_use = 22621;
constexpr int cu_target_autosave = 22622;
constexpr int cu_lavaball_touch = 22623;
constexpr int cu_lavaball_fly = 22624;
constexpr int cu_lavaball_toggle = 22625;
constexpr int cu_lavaball_use = 22626;
constexpr int cu_lavaball_idle = 22627;
constexpr int cu_misc_fireball = 22628;
constexpr int cu_target_multiprint_use = 22629;
constexpr int cu_target_multiprint = 22630;
constexpr int cu_viewthing = 22631;
constexpr int cu_noclass = 22632;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm auto_ {57321}; // "auto"
constexpr game::StrImm autosaves_disabled_nl {76005}; // "Autosaves disabled\n"
constexpr game::StrImm autosaves_reenabled_nl {76006}; // "Autosaves reenabled\n"
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm misc_sav_wav {76008}; // "misc/sav.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm noclass_spawned_at {53878}; // "noclass spawned at"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm respawning_flag_set_skipping_autosave_nl {76007}; // "RESPAWNING flag set, skipping autosave\n"
constexpr game::StrImm target_autosave {76004}; // "target_autosave"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

/*cu:QUAKED info_null (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for spotlights, etc. Not present in game.
*/
// copper/cu_misc.qc:14
void cu_info_null (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_null);
	bi::remove (self);
}

/*cu:QUAKED info_notnull (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for lighting. Present in game.
*/
// copper/cu_misc.qc:32
void cu_info_notnull (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_notnull);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
}

// copper/cu_misc.qc:55
void cu_misc_model_animate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_model_animate);
	glm::vec3 cu_anim;
	if (self->state != 0.0f)
	{
		cu_anim = self->pos2;
	}
	else
	{
		cu_anim = self->pos1;
	}
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame > cu_anim.z)
	{
		self.set (&qfields::frame, cu_anim.x);
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MODEL_ANIMONCE) && !self->state)
		{
			self.set (&qfields::state, !self->state);
			self.set (&qfields::frame, self->pos1.y);
			self.set (&qfields::nextthink, G->time + self->speed);
			return;
		}
	}
	self.set (&qfields::nextthink, G->time + self->speed);
}

// copper/cu_misc.qc:76
void cu_misc_model_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_model_use);
	self.set (&qfields::state, !self->state);
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MODEL_TOGGLEVIS) != 0.0f)
	{
		if (self->state != 0.0f)
		{
			self.set (&qfields::modelindex, self->cu_oldstyle);
			bi::setmodel (self, self->model);
			bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
			if (qvnot (self->pos1))
			{
				return;
			}
			self.set (&qfields::nextthink, G->time + self->speed);
			self.set (&qfields::think, game::Fn (fnum::cu_misc_model_animate));
			return;
		}
		self.set (&qfields::cu_oldstyle, self->modelindex);
		self.set (&qfields::modelindex, 0.0f);
		self.set (&qfields::nextthink, 0.0f);
		return;
	}
	if (self->state != 0.0f)
	{
		self.set (&qfields::frame, self->pos2.y);
	}
	else
	{
		self.set (&qfields::frame, self->pos1.y);
	}
	self.set (&qfields::nextthink, G->time + self->speed);
	self.set (&qfields::think, game::Fn (fnum::cu_misc_model_animate));
}

/*cu:QUAKED misc_model (0.6 0.7 0.8) (-8 -8 -8) (8 8 8) TOGGLE_VIS START_INVIS ANIM_ONCE
Display a model. Will not be solid! Use clip to block players/monsters, or a func_wall made of skip to block weapons.

"model" filename of model to stand in for this entity. can be a bsp or an mdl. 
"mangle" exact orientation of the model, values are 'pitch yaw roll', positive pitch is down
"frame" frame of model (0-ordinal)
"skin" skin index on model (0-ordinal)
"pos1" override frame with an animation (firstframe startframe lastframe)
"pos2" if triggerable, second animation to toggle to (firstframe startframe lastframe)
"ideal_yaw" randomly select yaw angle (for quickly scattering props)

TOGGLE_VIS show/hide when triggered
START_INVIS start hidden
ANIM_ONCE if second triggered animation, will play once when triggered (instead of switching loops)

dead player.mdl frame reference because we both know that's what you want:
axdeth: 49 (on back (with axe (duh)))
deatha: 60 (on face)
deathb: 69 (sat)
deathc: 84 (also on face)
deathd: 93 (also on face but arms under forehead as if sad)
deathe: 102 (on side)
*/
// copper/cu_misc.qc:162
void cu_misc_model (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_model);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, self->model);
	if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::angles, self->mangle);
	}
	else if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
		{
			self.set (&qfields::angles, glm::vec3 (-90.0f, 0.0f, 0.0f));
		}
		else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
		{
			self.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
		}
	}
	if (self->ideal_yaw != 0.0f)
	{
		QSETF (self, fld::angles_y, 808996, qbi::random () * 360.0f);
	}
	bi::setmodel (self, self->model);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	self.set (&qfields::solid, qk::SOLID_NOT);
	if (qvne (self->avelocity, qk::VEC_ORIGIN))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	}
	if (QCPP_SEQ (self->targetname, G->cu_string_null) && !self->impulse && qvnot (self->pos1) &&
	    qveq (self->avelocity, qk::VEC_ORIGIN))
	{
		bi::makestatic (self);
		return;
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 0.100000001f);
	}
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		self.set (&qfields::use, game::Fn (fnum::cu_misc_model_use));
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MODEL_STARTINVIS) != 0.0f)
		{
			self.set (&qfields::cu_oldstyle, self->modelindex);
			self.set (&qfields::modelindex, 0.0f);
			self.set (&qfields::state, 0.0f);
		}
		else
		{
			self.set (&qfields::state, 1.0f);
		}
	}
	if (!qvnot (self->pos1))
	{
		self.set (&qfields::frame, self->pos1.y);
		self.set (&qfields::think, game::Fn (fnum::cu_misc_model_animate));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// copper/cu_misc.qc:222
void cu_target_heal_setmax (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal_setmax);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::count, self->max_health - E (G->cu_activator)->health);
	}
	else
	{
		self.set (&qfields::count, E (G->cu_activator)->max_health - E (G->cu_activator)->health);
	}
	if (self->cu_strength > 0.0f)
	{
		self.set (&qfields::count, qbi::ceil (self->count * self->cu_strength));
	}
	self.set (&qfields::count, qc::cu_max (self->lip, self->count));
}

// copper/cu_misc.qc:233
void cu_target_heal_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal_do);
	float cu_h, t0;
	int t1;
	int cu_tgt;
	if (self->count > 0.0f)
	{
		// only heal for what's left if we're almost dry
		cu_h = qc::cu_min (self->healamount, self->count);
	}
	else
	{
		cu_h = self->healamount;
	}
	if (QCPP_SEQ (self->target, G->cu_string_null) && QCPP_SEQ (self->cu_target2, G->cu_string_null) &&
	    QCPP_SEQ (self->cu_target3, G->cu_string_null) && QCPP_SEQ (self->cu_target4, G->cu_string_null))
	{
		cu_tgt = G->cu_activator.ofs ();
		t0 = (float)((int)self->spawnflags & (int)2.0f);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (QCPP_SNE (E (cu_tgt)->classname, qstr::player));
		}
		if (t0 && QF (t1))
		{
			// player only
			return;
		}
		if (qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f)) && (self->count > 0.0f))
		{
			self.set (&qfields::count, self->count - cu_h);
		}
		return;
	}
	if (QCPP_SEQ (self->target, G->cu_string_null))
	{
		return;
	}
	cu_tgt = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->target).ofs ();
		if (!cu_tgt)
		{
			break;
		}
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI ((t0 != 0.0f) && (self->count > 0.0f));
		if (!(t0 && QF (t1)))
			continue;
		self.set (&qfields::count, self->count - cu_h);
	}
	if (QCPP_SEQ (self->cu_target2, G->cu_string_null))
	{
		return;
	}
	cu_tgt = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->cu_target2).ofs ();
		if (!cu_tgt)
		{
			break;
		}
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI ((t0 != 0.0f) && (self->count > 0.0f));
		if (!(t0 && QF (t1)))
			continue;
		self.set (&qfields::count, self->count - cu_h);
	}
	if (QCPP_SEQ (self->cu_target3, G->cu_string_null))
	{
		return;
	}
	cu_tgt = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->cu_target3).ofs ();
		if (!cu_tgt)
		{
			break;
		}
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI ((t0 != 0.0f) && (self->count > 0.0f));
		if (!(t0 && QF (t1)))
			continue;
		self.set (&qfields::count, self->count - cu_h);
	}
	if (QCPP_SEQ (self->cu_target4, G->cu_string_null))
	{
		return;
	}
	cu_tgt = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->cu_target4).ofs ();
		if (!cu_tgt)
		{
			return;
		}
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI ((t0 != 0.0f) && (self->count > 0.0f));
		if (!(t0 && QF (t1)))
			continue;
		self.set (&qfields::count, self->count - cu_h);
	}
}

// copper/cu_misc.qc:285
void cu_target_heal_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal_use);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (self->count == 0.0f)
	{
		// we're dry
		return;
	}
	qc::cu_playercount_convert (self, fld::cu_strength);
	if (!QI (self->state))
	{
		self.set (&qfields::state, 1.0f);
		if ((float)((int)self->spawnflags & (int)8.0f) && (E (G->cu_activator)->health >= 0.0f) &&
		    E (G->cu_activator)->max_health)
		{
			qc::cu_target_heal_setmax (self);
		}
		return;
	}
	qc::cu_target_heal_do (self);
}

/*cu:QUAKED target_heal (0.75 0.25 0) (-8 -8 -8) (8 8 8) OVERHEAL PLAYER_ONLY TRIGGER_FIRST AUTO_AMT
Heals activator for 'healamount' when triggered. Use for healing pools, first aid dispensers, etc.
If it has any targets, it heals them instead, even doors and buttons. This will not reset 'dead' doors or buttons with a wait of -1.

Spawnflags:
OVERHEAL	will ignore target's max_health when healing
PLAYER_ONLY	will ignore any targets or activators which aren't clients
TRIGGER_FIRST	will treat its first trigger as an activation, then work normally after
AUTO_AMT	if trigger_first, will choose 'count' based on how much health the activator needs when first triggered, for dirty lazy automatic game balance

Keyvalues:
"healamount" amount to heal per use, default 5
"count" expire after healing this much in total, default -1 (never)
"strength" count will be multiplied by this much, default 1. -4 for the number of players.
  "lip" if auto, never set count less than this much, defaults to healamount
  "max_health" if auto, never set count to heal *target* above this much
*/
// copper/cu_misc.qc:349
void cu_target_heal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal);
	if (self->healamount <= 0.0f)
	{
		self.set (&qfields::healamount, 5.0f);
	}
	if (!QI (self->count))
	{
		self.set (&qfields::count, -1.0f);
	}
	if (!QI ((float)((int)self->spawnflags & (int)4.0f)))
	{
		self.set (&qfields::state, 1.0f);
	}
	if (!QI (self->cu_strength))
	{
		self.set (&qfields::cu_strength, 1.0f);
	}
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		if (!QI (self->lip))
		{
			self.set (&qfields::lip, self->healamount);
		}
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_heal_use));
}

// copper/cu_misc.qc:371
void cu_target_kill_remove (Ent cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_remove);
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) == 0.0f)
	{
		qc::cu_RemoveTarget (game::self (), cu_t);
		return;
	}
	if ((float)((int)E (cu_t)->flags & (int)qk::FL_MONSTER) && (E (cu_t)->deadflag == qk::DEAD_NO))
	{
		qc::cu_T_Damage (cu_t, G->cu_activator, G->self, E (cu_t)->health + 20.0f, qk::cu_DMGTYPE_SCRIPT);
		return;
	}
	if ((float)((int)E (cu_t)->cu_customflags & (int)qk::cu_CFL_SPAWNER) != 0.0f)
	{
		while (frame.turn () && (E (cu_t)->count > 0.0f))
		{
			G->killed_monsters = G->killed_monsters + 1.0f;
			qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
			cu_t.set (&qfields::count, E (cu_t)->count - 1.0f);
		}
		bi::remove (cu_t);
		return;
	}
	qc::cu_RemoveTarget (game::self (), cu_t);
}

// copper/cu_misc.qc:398
void cu_target_kill_rando ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_rando);
	qc::cu_SUB_CountTargets (game::self ());
	QSETF (G->self, fld::cu_cnt, 809376, E (G->self)->cu_cnt + E (G->self)->frags);
	if (!QI (E (G->self)->cu_cnt))
	{
		return;
	}
	float cu_randy = qbi::ceil (qbi::random () * E (G->self)->cu_cnt);
	int cu_t = G->world.ofs ();
	if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
	{
		while (frame.turn () && (cu_randy > 0.0f))
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->target).ofs ();
			if (!cu_t)
			{
				break;
			}
			cu_randy = cu_randy - 1.0f;
		}
	}
	if (QCPP_ENOT (cu_t) && QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null))
	{
		while (frame.turn () && (cu_randy > 0.0f))
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target2).ofs ();
			if (!cu_t)
			{
				break;
			}
			cu_randy = cu_randy - 1.0f;
		}
	}
	if (QCPP_ENOT (cu_t) && QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null))
	{
		while (frame.turn () && (cu_randy > 0.0f))
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target3).ofs ();
			if (!cu_t)
			{
				break;
			}
			cu_randy = cu_randy - 1.0f;
		}
	}
	if (QCPP_ENOT (cu_t) && QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null))
	{
		while (frame.turn () && (cu_randy > 0.0f))
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target4).ofs ();
			if (!cu_t)
			{
				break;
			}
			cu_randy = cu_randy - 1.0f;
		}
	}
	if (QCPP_ENOT (cu_t) && QCPP_SNE (E (G->self)->killtarget, G->cu_string_null))
	{
		while (frame.turn () && (cu_randy > 0.0f))
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->killtarget).ofs ();
			if (!cu_t)
			{
				break;
			}
			cu_randy = cu_randy - 1.0f;
		}
	}
	qc::cu_target_kill_remove (Ent (cu_t));
}

// copper/cu_misc.qc:445
void cu_target_kill_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_go);
	int cu_t;
	if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		qc::cu_target_kill_rando ();
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
	{
		cu_t = G->world.ofs ();
		while (frame.turn ())
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->target).ofs ();
			if (!cu_t)
			{
				break;
			}
			qc::cu_target_kill_remove (Ent (cu_t));
		}
	}
	if (QI (QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null)))
	{
		cu_t = G->world.ofs ();
		while (frame.turn ())
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target2).ofs ();
			if (!cu_t)
			{
				break;
			}
			qc::cu_target_kill_remove (Ent (cu_t));
		}
	}
	if (QI (QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null)))
	{
		cu_t = G->world.ofs ();
		while (frame.turn ())
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target3).ofs ();
			if (!cu_t)
			{
				break;
			}
			qc::cu_target_kill_remove (Ent (cu_t));
		}
	}
	if (QI (QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null)))
	{
		cu_t = G->world.ofs ();
		while (frame.turn ())
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target4).ofs ();
			if (!cu_t)
			{
				break;
			}
			qc::cu_target_kill_remove (Ent (cu_t));
		}
	}
	if (QI (QCPP_SNE (E (G->self)->killtarget, G->cu_string_null)))
	{
		cu_t = G->world.ofs ();
		while (frame.turn ())
		{
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->killtarget).ofs ();
			if (!cu_t)
			{
				return;
			}
			qc::cu_target_kill_remove (Ent (cu_t));
		}
	}
}

// copper/cu_misc.qc:498
void cu_target_kill_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_use);
	if (!QI (E (G->self)->delay))
	{
		qc::cu_target_kill_go ();
		return;
	}
	int cu_killer = bi::spawn ().ofs ();
	qc::cu_SUB_CopyTargets (game::self (), Ent (cu_killer));
	Ent (cu_killer).set (&qfields::think, game::Fn (fnum::cu_target_kill_go));
	Ent (cu_killer).set (&qfields::nextthink, G->time + E (G->self)->delay);
}

/*cu:QUAKED target_kill (0.75 0.5 0) (-8 -8 -8) (8 8 8) MURDER RANDOM
Kills ALL of its targets (1-4) as well as killtargets when triggered. for targets you really don't like.

"delay" wait before killing

MURDER	monsters are damaged to death, and spawners will credit unspawned kills
RANDOM	randomly kill only one target out of all of them
*/
// copper/cu_misc.qc:534
void cu_target_kill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_kill_use));
}

// copper/cu_misc.qc:542
void cu_toggle_autosave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_toggle_autosave);
	float cu_printed;
	int cu_e;
	cu_e = G->world.ofs ();
	cu_printed = 0.0f;
	do
	{
		frame.loop ();
		cu_e = bi::find (Ent (cu_e), fld::classname, qstr::target_autosave).ofs ();
		if (!cu_e)
		{
			return;
		}
		if (E (cu_e)->use == game::Fn (fnum::cu_target_autosave_use))
		{
			Ent (cu_e).set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
			if (!QI (cu_printed))
			{
				bi::bprint (qstr::autosaves_disabled_nl);
				cu_printed = 1.0f;
			}
		}
		else
		{
			Ent (cu_e).set (&qfields::use, game::Fn (fnum::cu_target_autosave_use));
			if (!QI (cu_printed))
			{
				bi::bprint (qstr::autosaves_reenabled_nl);
				cu_printed = 1.0f;
			}
		}
	} while (cu_e != G->world.ofs ());
}

// copper/cu_misc.qc:570
void cu_target_autosave_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_autosave_use);
	if (G->time < self->cu_pain_finished)
	{
		return;
	}
	// fix for juzley double autosaving, the numpty
	self.set (&qfields::cu_pain_finished, G->time + 0.5f);
	if (self->enemy)
	{
		G->cu_activator = self->enemy;
		self.set (&qfields::enemy, G->world);
	}
	if (QI (QCPP_SNE (E (G->cu_activator)->classname, qstr::player)))
	{
		return;
	}
	// make sure an autosave fired from a player start doesn't happen too early
	if (G->time < 2.0f)
	{
		if ((float)((int)G->serverflags & (int)qk::cu_SVFL_RESPAWNING) != 0.0f)
		{
			bi::dprint (qstr::respawning_flag_set_skipping_autosave_nl);
			return;
		}
		self.set (&qfields::enemy, G->cu_activator);
		self.set (&qfields::think, game::Fn (fnum::cu_target_autosave_use));
		self.set (&qfields::nextthink, 2.0f);
		return;
	}
	qc::sound (G->cu_activator, qk::CHAN_VOICE, qstr::misc_sav_wav, 1.0f, qk::ATTN_NORM);
	qc::cu_autosave (G->cu_activator, self->message);
}

/*cu:QUAKED target_autosave (1 .0 .5) (-8 -8 -8) (8 8 8)
Saves the game when triggered by a player. Never appears in multiplayer. 
the bprint tends to stomp any other prints on screen in most quake clients, so use a delayed trigger_relay if you fire this from an important pickup/trigger_counter/something else that puts text on screen more important than the autosave blurb.

Keys:
"message" change save file name, defaults to 'auto'
*/
// copper/cu_misc.qc:613
void cu_target_autosave (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_autosave);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	float t90 = qc::cu_not (self->spawnflags, qk::cu_SPAWN_COOPONLY);
	self.set (&qfields::spawnflags, (float)((int)t90 | (int)qk::cu_SPAWN_NOTCOOP));
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		self.set (&qfields::message, qstr::auto_);
	}
	bi::precache_sound2 (qstr::misc_sav_wav);
	self.set (&qfields::use, game::Fn (fnum::cu_target_autosave_use));
}

// copper/cu_misc.qc:637
void cu_lavaball_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_touch);
	if (qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f)
	{
		return;
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_hit_wav, 1.0f, qk::ATTN_IDLE);
		qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_LAVA);
	}
	bi::remove (G->self);
	QCPP_DONE ();
	return;
}

// copper/cu_misc.qc:648
void cu_lavaball_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_fly);
	glm::vec3 cu_vel = self->movedir * self->speed;
	float t90 = qc::cu_crandom ();
	cu_vel.x = cu_vel.x + (t90 * self->mangle.x);
	float t91 = qc::cu_crandom ();
	cu_vel.y = cu_vel.y + (t91 * self->mangle.y);
	float t92 = qc::cu_crandom ();
	cu_vel.z = cu_vel.z + (t92 * self->mangle.z);
	int cu_fireball = qc::cu_launch_lavamissile (self->origin, cu_vel).ofs ();
	Ent (cu_fireball).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (cu_fireball).set (&qfields::classname, qstr::fireball);
	if (!QI ((float)((int)self->spawnflags & (int)4.0f)))
	{
		Ent (cu_fireball).set (&qfields::touch, game::Fn (fnum::cu_lavaball_touch));
	}
	Ent (cu_fireball).set (&qfields::dmg, self->dmg);
}

// copper/cu_misc.qc:667
void cu_lavaball_toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_toggle);
	self.set (&qfields::state, !self->state);
	if (!QI (self->state))
	{
		self.set (&qfields::nextthink, 0.0f);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::cu_lavaball_idle));
	self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->healamount));
}

// copper/cu_misc.qc:679
void cu_lavaball_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_use);
	self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->healamount));
	self.set (&qfields::think, game::Fn (fnum::cu_lavaball_fly));
}

// copper/cu_misc.qc:685
void cu_lavaball_idle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_idle);
	qc::cu_lavaball_fly (self);
	self.set (&qfields::nextthink, (G->time + self->wait) + (qbi::random () * self->healamount));
}

/*cu:QUAKED misc_fireball (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF BURST EXPLODE
Lavaball Launcher.
Fires randomly. Trigger to turn on/off. 

"wait" min pause between balls
"rand" max extra pause between balls (total pause is 'wait' + 'rand' * random())
"speed" launch velocity, defaults to 1000
"movedir" launch direction, defaults to straight up (0 0 1)
"mangle" amount of randomness to apply to velocity (x, y, z)
"dmg" damage on contact, default 20

Spawnflags
START_OFF start off
BURST fires "delay" seconds after being triggered
EXPLODE blow up on contact, does 'dmg' damage (default 20)
*/
// copper/cu_misc.qc:725
void cu_misc_fireball (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_fireball);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	bi::precache_model (qstr::progs_lavaball_mdl);
	self.set (&qfields::classname, qstr::fireball);
	self.set (&qfields::wait, qc::cu_zeroconvertdefault (self->wait, 3.0f));
	self.set (&qfields::healamount, qc::cu_zeroconvertdefault (self->healamount, 5.0f));
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 20.0f));
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		self.set (&qfields::think, game::Fn (fnum::cu_lavaball_idle));
		self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->healamount));
		// targeted
		// fire on trigger
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_lavaball_use));
		// toggle on trigger
	}
	else
	{
		self.set (&qfields::state, (float)((int)self->spawnflags & (int)1.0f));
		self.set (&qfields::use, game::Fn (fnum::cu_lavaball_toggle));
		qc::cu_lavaball_toggle (self);
	}
	if (qveq (self->mangle, qk::VEC_ORIGIN))
	{
		self.set (&qfields::mangle, glm::vec3 (50.0f, 50.0f, 100.0f));
	}
	if (qveq (self->movedir, qk::VEC_ORIGIN))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
	}
	else
	{
		self.set (&qfields::movedir, qbi::normalize (self->movedir));
	}
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 1000.0f));
}

// copper/cu_misc.qc:768
void cu_target_multiprint_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_multiprint_use);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		qc::cu_SUB_PrintMessage (self);
		if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
		{
			qc::sound (G->cu_activator, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
		}
		self.set (&qfields::message, self->noise);
		self.set (&qfields::noise, self->noise1);
		self.set (&qfields::noise1, self->noise2);
		self.set (&qfields::noise2, self->noise3);
		self.set (&qfields::noise3, self->noise4);
		self.set (&qfields::noise4, G->cu_string_null);
		return;
	}
	qc::cu_SUB_UseTargets ();
}

/*cu:QUAKED target_multiprint (.5 .5 .5) (-8 -8 -8) (8 8 8) SILENT
This entity will print a different string every time it's triggered.  Prints "message", 
"noise", "noise1", "noise2", "noise3", then "noise4."  Once all strings are used up, it will 
fire its targets instead (so several of these can be chained if you really need that 
many prints in a row).

SILENT: Don't play the beep wav when triggered.
*/
// copper/cu_misc.qc:823
void cu_target_multiprint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_multiprint);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_multiprint_use));
}

// copper/cu_misc.qc:840
void cu_viewthing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_viewthing);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::precache_model (qstr::progs_player_mdl);
	bi::setmodel (self, qstr::progs_player_mdl);
}

// copper/cu_misc.qc:853
void cu_noclass (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_noclass);
	qc::cu_dprint3 (qstr::noclass_spawned_at, game::Str (QI (bi::vtos (self->origin).bits ())), qstr::nl);
	bi::remove (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_lavaball_touch ()
{
	qc::cu_lavaball_touch ();
}
} // namespace qct

// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py).
/*cu:QUAKED misc_external_map (0.6 0.7 0.8) (-4 -4 -4) (4 4 4)

"_external_map"				Specifies the filename of the .map to import.
"_external_map_classname"	What entity you want the external map to turn in to. You can use internal qbsp entity types such as "func_detail", or a regular bmodel classname like "func_wall" or "func_door".
"_external_map_angles"		Rotation for the prefab, "pitch yaw roll" format. Negative pitch is UP.
"_external_map_angle"		Short version of "_external_map_angles" for when you want to specify just a yaw rotation.
"_external_map_scale"		Scale factor for the prefab, defaults to 1. Either specify a single value or three scales, "x y z".
*/
