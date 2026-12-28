// cu_triggers.cpp -- the game code of QuakeC's copper/cu_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_triggers.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int count = 527;
constexpr int target = 90;
constexpr int velocity = 16;
constexpr int targetname = 91;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_trigger_reactivate = 22409;
constexpr int cu_CheckValidTouch = 22410;
constexpr int cu_InitTrigger = 22411;
constexpr int cu_InitTriggerBounds = 22412;
constexpr int cu_InitTriggerSounds = 22413;
constexpr int cu_multi_wait = 22414;
constexpr int cu_multi_trigger = 22415;
constexpr int cu_multi_trigger_coop = 22416;
constexpr int cu_multi_killed = 22417;
constexpr int cu_multi_use = 22418;
constexpr int cu_multi_touch = 22419;
constexpr int cu_init_trigger_multiple = 22420;
constexpr int cu_trigger_multiple = 22421;
constexpr int cu_trigger_multiple_box = 22422;
constexpr int cu_trigger_once = 22423;
constexpr int cu_trigger_once_box = 22424;
constexpr int cu_secret_use = 22425;
constexpr int cu_trigger_secret_setup = 22426;
constexpr int cu_target_secret_check = 22427;
constexpr int cu_target_secret = 22428;
constexpr int cu_trigger_secret = 22429;
constexpr int cu_trigger_secret_box = 22430;
constexpr int cu_skill_set = 22431;
constexpr int cu_target_setskill_use = 22432;
constexpr int cu_target_setskill = 22433;
constexpr int cu_trigger_skill_touch = 22434;
constexpr int cu_trigger_setskill = 22435;
constexpr int cu_trigger_onlyregistered_touch = 22436;
constexpr int cu_trigger_onlyregistered = 22437;
constexpr int cu_hurt_on = 22438;
constexpr int cu_hurt_retouch = 22439;
constexpr int cu_hurt_touch = 22440;
constexpr int cu_trigger_hurt = 22441;
constexpr int cu_trigger_hurt_box = 22442;
constexpr int cu_trigger_push_touch = 22443;
constexpr int cu_trigger_push_find = 22444;
constexpr int cu_trigger_push = 22445;
constexpr int cu_trigger_monsterjump_touch = 22446;
constexpr int cu_trigger_monsterjump_init = 22447;
constexpr int cu_trigger_monsterjump = 22448;
constexpr int cu_trigger_monsterjump_box = 22449;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_windfly_wav {56865}; // "ambience/windfly.wav"
constexpr game::StrImm ammo {53584}; // "ammo"
constexpr game::StrImm armor {75732}; // "armor"
constexpr game::StrImm found_a_secret_area_nl {75942}; // " found a secret area\n"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm health {58767}; // "health"
constexpr game::StrImm init_trigger_allclients_and_health_don {
    75940}; // "init_trigger: allclients and health don't make sense toge..."
constexpr game::StrImm init_trigger_allclients_and_notouch_don {
    75941}; // "init_trigger: allclients and notouch don't make sense tog..."
constexpr game::StrImm init_trigger_health_and_notouch_don {75939}; // "init_trigger: health and notouch don't make sense together\n"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm target_secret_targeted_by_something_the {
    75944}; // "........ target_secret targeted by something the player m..."
constexpr game::StrImm trigger_hurt {62268}; // "trigger_hurt"
constexpr game::StrImm trigger_is_locked_not_firing_nl {75938}; // "  trigger is locked: not firing\n"
constexpr game::StrImm trigger_monsterjump {75945}; // "trigger_monsterjump"
constexpr game::StrImm trigger_secret {55125}; // "trigger_secret"
constexpr game::StrImm you_found_a_secret_area {75943}; // "You found a .... secret area!"
constexpr game::StrImm you_found_a_secret_area_2 {56848}; // "You found a secret area!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_triggers.qc:60
void cu_trigger_reactivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_reactivate);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_BBOX);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	self.set (&qfields::use, self->cu_think1);
	// make sure even still objects get hit
	G->force_retouch = 2.0f;
}

// copper/cu_triggers.qc:78
float cu_CheckValidTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckValidTouch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return 0.0f;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return 0.0f;
	}
	if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
	{
		return 0.0f;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::cu_CFL_LIMBO) != 0.0f)
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_triggers.qc:98
void cu_InitTrigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTrigger);
	if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::cu_SetMovedir (self);
	}
	if (!QI (self->health))
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	// set size and link into world
	bi::setmodel (self, self->model);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_FIRST) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::cu_think1, self->use);
		self.set (&qfields::use, game::Fn (fnum::cu_trigger_reactivate));
	}
	if (self->distance > 1.0f)
	{
		self.set (&qfields::distance, qc::cu_cos (self->distance / 2.0f));
	}
	self.set (&qfields::modelindex, 0.0f);
	self.set (&qfields::model, G->cu_string_null);
}

// copper/cu_triggers.qc:132
void cu_InitTriggerBounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTriggerBounds);
	if (!QI (self->health))
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	bi::setorigin (self, self->origin);
	if (qvne (self->size, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::setsize (self, self->size * -0.5f, self->size * 0.5f);
	}
	else if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::setsize (self, self->mangle * -0.5f, self->mangle * 0.5f);
		// so setMoveDir doesn't think our mangle is our angle
		self.set (&qfields::mangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::cu_SetMovedir (self);
	}
	if (self->distance > 1.0f)
	{
		self.set (&qfields::distance, qc::cu_cos (self->distance / 2.0f));
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_FIRST) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::cu_think1, self->use);
		self.set (&qfields::use, game::Fn (fnum::cu_trigger_reactivate));
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
}

// copper/cu_triggers.qc:175
void cu_InitTriggerSounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitTriggerSounds);
	if (QCPP_SNOT (self->noise))
	{
		switch (qcpp_case (self->sounds))
		{
			case 1:
				self.set (&qfields::noise, qstr::misc_secret_wav);
				break;
			case 2:
				self.set (&qfields::noise, qstr::misc_talk_wav);
				break;
			case 3:
				self.set (&qfields::noise, qstr::misc_trigger1_wav);
				break;
		}
	}
	if (self->noise.id ())
	{
		qc::cu_precache_sound_safe (self->noise);
	}
	if (self->noise2.id ())
	{
		qc::cu_precache_sound_safe (self->noise2);
	}
}

// copper/cu_triggers.qc:196
void cu_multi_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_wait);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::solid, qk::SOLID_BBOX);
	}
}

// copper/cu_triggers.qc:209
float cu_multi_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_trigger);
	const Ent self = game::self ();
	if (self->nextthink > G->time)
	{
		// already been triggered
		return 0.0f;
	}
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return 0.0f;
	}
	G->cu_activator = self->enemy;
	if (QCPP_SEQ (self->classname, qstr::trigger_secret))
	{
		qc::cu_SUB_UseTargetsSilent ();
		qc::cu_secret_use (self);
		return 0.0f;
	}
	qc::cu_playercount_convert (self, fld::count);
	if (self->count > 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
		if (self->count == 0.0f)
		{
			bi::remove (G->self);
		}
	}
	qc::cu_SUB_UseTargets ();
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		qc::cu_sound_delayed (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM, self->delay);
	}
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	if (self->wait > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::cu_multi_wait));
		self.set (&qfields::nextthink, G->time + self->wait);
		return 1.0f;
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	qc::cu_SUB_RemoveSoon (self);
	return 1.0f;
}

// copper/cu_triggers.qc:262
float cu_multi_trigger_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_trigger_coop);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		bi::dprint (qstr::trigger_is_locked_not_firing_nl);
		return 0.0f;
	}
	if (G->time != self->cu_dmgtime)
	{
		if (G->time < self->cu_attack_finished)
		{
			return 0.0f;
		}
	}
	qc::cu_playercount_convert (self, fld::count);
	if (self->count > 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
		if (self->count == 0.0f)
		{
			bi::remove (G->self);
		}
	}
	G->cu_activator = self->enemy;
	qc::cu_SUB_UseTargets ();
	if (self->noise.id ())
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_ALL_CLIENTS) != 0.0f)
	{
		self.set (&qfields::cu_dmgtime, G->time);
	}
	self.set (&qfields::cu_attack_finished, G->time + self->wait);
	return 1.0f;
}

// copper/cu_triggers.qc:298
void cu_multi_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_killed);
	const Ent self = game::self ();
	self.set (&qfields::enemy, G->cu_damage_attacker);
	qc::cu_multi_trigger ();
}

// copper/cu_triggers.qc:304
void cu_multi_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_use);
	const Ent self = game::self ();
	self.set (&qfields::enemy, G->cu_activator);
	qc::cu_multi_trigger ();
}

// copper/cu_triggers.qc:310
void cu_multi_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_multi_touch);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_MONSTERS) != 0.0f)
	{
		if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER)))
		{
			return;
		}
		t0 = E (G->other)->enemy != G->world;
		if (!QI (t0))
		{
			t1 = QI (E (G->other)->goalentity != G->world);
		}
		if (t0 || QF (t1))
			goto s802575;
		return;
	}
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
s802575:
	if (qvne (E (G->self)->movedir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (E (G->other)->v_angle);
		if (qdot (G->v_forward, E (G->self)->movedir) < E (G->self)->distance)
		{
			// not facing the right way
			return;
		}
	}
	game::self ().set (&qfields::enemy, G->other);
	if (!E (G->self)->cu_th_checkattack)
	{
		game::self ().set (&qfields::cu_th_checkattack, game::Fn (fnum::cu_multi_trigger));
	}
	QCALLD (E (G->self)->cu_th_checkattack);
}

// copper/cu_triggers.qc:341
void cu_init_trigger_multiple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_init_trigger_multiple);
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.200000003f);
	}
	self.set (&qfields::use, game::Fn (fnum::cu_multi_use));
	if (self->health != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
		{
			bi::objerror (qstr::init_trigger_health_and_notouch_don);
		}
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_ALL_CLIENTS) != 0.0f)
		{
			bi::objerror (qstr::init_trigger_allclients_and_health_don);
		}
		self.set (&qfields::max_health, self->health);
		self.set (&qfields::cu_th_die, game::Fn (fnum::cu_multi_killed));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::solid, qk::SOLID_BBOX);
		// make sure it links into the world
		bi::setorigin (self, self->origin);
		return;
	}
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_ALL_CLIENTS) != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
		{
			bi::objerror (qstr::init_trigger_allclients_and_notouch_don);
		}
		self.set (&qfields::cu_th_checkattack, game::Fn (fnum::cu_multi_trigger_coop));
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH)))
	{
		self.set (&qfields::touch, game::Fn (fnum::cu_multi_touch));
	}
}

/*cu:QUAKED trigger_multiple (.5 .0 .5) ? NOTOUCH ? TRIGGER_FIRST MONSTERS ALL_CLIENTS
Variable sized repeatable trigger.
Must be targeted at one or more entities.

Flags:
"notouch" only triggered by other entities, not by touching
"all_clients" will trigger once per client touching it on the same frame before waiting (default behavior is to trigger only for the first touch event, ie the lowest-numbered client). use if you want to trigger a target_items or target_heal and have every client in the trigger affected by the result.
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use 360 for angle 0.
"distance" degrees of tolerance on facing angle if 'angle' is set
"delay" delay before firing (after trigger)
"health" solid, must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
"wait" delay between triggerings (default: 0.2) (NOTE: wait -1 with all_clients will not work like you think.)
*/
// copper/cu_triggers.qc:415
void cu_trigger_multiple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_multiple);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTriggerSounds (self);
	qc::cu_init_trigger_multiple (self);
	qc::cu_InitTrigger (self);
}

/*cu:QUAKED trigger_multiple_box (.5 .5 0) (-8 -8 -8) (8 8 8) ? ? TRIGGER_FIRST MONSTERS ALL_CLIENTS
Trigger multiple. Variable sized repeatable trigger. Must be targeted at one or more entities.

Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.

Flags:
"all_clients" will trigger once per client touching it on the same frame before waiting (default behavior is to trigger only for the first touch event, ie the lowest-numbered client). use if you want to trigger a target_items or target_heal and have every client in the trigger affected by the result.
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use "360" for angle 0.
"distance" dot product result to compare "angle" against. 0 is 90 degrees off (default), 0.7 is 45 degrees.
"delay" delay before firing (after trigger)
"health" button must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
"wait" delay between triggerings (default: 0.2) (NOTE: wait -1 with all_clients will not work like you think.)
*/
// copper/cu_triggers.qc:468
void cu_trigger_multiple_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_multiple_box);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTriggerSounds (self);
	qc::cu_init_trigger_multiple (self);
	// make sure it links into the world
	bi::setorigin (self, self->origin);
	qc::cu_InitTriggerBounds (self);
}

/*cu:QUAKED trigger_once (.5 .0 .5) ? NOTOUCH ? TRIGGER_FIRST MONSTERS
Variable sized trigger. Triggers once, then removes itself. You must set the key "target" to the name of another object in the level that has a matching "targetname". If notouch is set, the trigger is only fired by other entities, not by touching.

Wait is always -1.

Flags:
"notouch" only triggered by other entities, not by touching
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use "360" for angle 0.
"distance" dot product result to compare "angle" against. 0 is 90 degrees off (default), 0.7 is 45 degrees.
"delay" delay before firing (after trigger)
"health" button must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
*/
// copper/cu_triggers.qc:517
void cu_trigger_once (Ent self)
{
	const FnFrame frame (fnum::cu_trigger_once);
	self.set (&qfields::wait, -1.0f);
	qc::cu_trigger_multiple (self);
}

/*cu:QUAKED trigger_once_box (.5 .0 .5) ? ? ? TRIGGER_FIRST MONSTERS
Quoth2-style cache-saving bounding box triggers: define size with "mangle", as total dimensions in xyz - trigger volume will be that size centered on the trigger_multiple_box's origin.  otherwise acts like a normal trigger.

Wait is always -1.

Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.

Flags:
"trigger_first" won't be touchable until triggered once by something else
"monsters" monsters will fire this trigger (and count as activator, so be careful)

Keys:
"angle" the trigger will only fire when someone is facing the direction of the angle, use "360" for angle 0.
"distance" dot product result to compare "angle" against. 0 is 90 degrees off (default), 0.7 is 45 degrees.
"delay" delay before firing (after trigger)
"health" button must be killed to activate
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
"target"  entity to trigger (required)
"targetname"  entity name
*/
// copper/cu_triggers.qc:564
void cu_trigger_once_box (Ent self)
{
	const FnFrame frame (fnum::cu_trigger_once_box);
	self.set (&qfields::wait, -1.0f);
	qc::cu_trigger_multiple_box (self);
}

// copper/cu_triggers.qc:590
void cu_secret_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_use);
	if (QI (QCPP_SNE (E (G->cu_activator)->classname, qstr::player)))
	{
		return;
	}
	if (self->noise.id ())
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_SUPERSECRET) != 0.0f)
	{
		G->total_secrets = G->total_secrets + 1.0f;
		qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), qk::STAT_TOTALSECRETS);
		qc::WriteLong (to::everyone (), G->total_secrets);
	}
	G->found_secrets = G->found_secrets + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_FOUNDSECRET);
	qc::cu_SUB_PrintMessage (self);
	qc::cu_sprint2_to_others (Str (QI (E (G->cu_activator)->netname.bits ())), qstr::found_a_secret_area_nl, G->cu_activator);
	self.set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	qc::cu_SUB_RemoveSoon (self);
}

// copper/cu_triggers.qc:619
void cu_trigger_secret_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret_setup);
	if (!QI ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_SUPERSECRET)))
	{
		G->total_secrets = G->total_secrets + 1.0f;
	}
	// jic of old stale spawnflags 8
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, qk::cu_SPAWNFLAG_TRIGGER_MONSTERS));
	self.set (&qfields::wait, -1.0f);
	self.set (&qfields::classname, qstr::trigger_secret);
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_SUPERSECRET) != 0.0f)
		{
			self.set (&qfields::message, qstr::you_found_a_secret_area);
		}
		else
		{
			self.set (&qfields::message, qstr::you_found_a_secret_area_2);
		}
	}
	if (!QI (self->sounds))
	{
		self.set (&qfields::sounds, 1.0f);
	}
	qc::cu_InitTriggerSounds (self);
}

// copper/cu_triggers.qc:644
void cu_target_secret_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_secret_check);
	int cu_w = bi::find (G->world, fld::target, self->targetname).ofs ();
	if (cu_w)
	{
		if (QCPP_SEQ (E (cu_w)->cu_type, qstr::ammo) || QCPP_SEQ (E (cu_w)->cu_type, qstr::armor) ||
		    (QCPP_SEQ (E (cu_w)->cu_type, qstr::health) && !(float)((int)E (cu_w)->spawnflags & (int)2.0f)))
		{
			bi::dprint (qstr::target_secret_targeted_by_something_the);
		}
	}
}

/*cu:QUAKED target_secret (.65 .0 .65) (-8 -8 -8) (8 8 8) ? SUPERSECRET
Secret counter trigger.  Player gets a secret credit when triggered.  Note when using a target_secret: if triggered by touching an item, and the item can't be picked up (because of health/armor/ammo limits already being met, etc), it won't fire its targets and thus the target_secret won't give credit. Use a trigger in that case.

Set "SUPERSECRET" to hide its existence in the total until it's found. Think very carefully if you actually want to use this.
Keys:
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav
*/
// copper/cu_triggers.qc:675
void cu_target_secret (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_secret);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	qc::cu_trigger_secret_setup (self);
	self.set (&qfields::use, game::Fn (fnum::cu_secret_use));
	self.set (&qfields::think, game::Fn (fnum::cu_target_secret_check));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

/*cu:QUAKED trigger_secret (.5 .0 .5) ? NOTOUCH SUPERSECRET TRIGGER_FIRST
Secret counter trigger.  Player gets a secret credit when touched.  Set "SUPERSECRET" to hide its existence in the total until found.
Keys:
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav

Flags:
"SUPERSECRET" hide its existence in the total until it's found
"trigger_first" won't be touchable until triggered once by something else
*/
// copper/cu_triggers.qc:710
void cu_trigger_secret (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
	{
		qc::cu_target_secret (self);
		return;
	}
	qc::cu_init_trigger_multiple (self);
	qc::cu_InitTrigger (self);
	qc::cu_trigger_secret_setup (self);
}

/*cu:QUAKED trigger_secret_box (.5 .0 .5) (-8 -8 -8) (8 8 8) ? SUPERSECRET TRIGGER_FIRST
Secret counter trigger.  Player gets a secret credit when touched.  Set "SUPERSECRET" to hide its existence in the total until found.

Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.

Keys:
"message" message to display when triggered
"sounds"
    1 = secret
    2 = beep beep
	3 = large switch
	4 = it is a mysteryyy
	-1 = silent
"noise"	choose your own .wav

Flags:
"SUPERSECRET" hide its existence in the total until it's found
"trigger_first" won't be touchable until triggered once by something else
*/
// copper/cu_triggers.qc:747
void cu_trigger_secret_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_secret_box);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	qc::cu_init_trigger_multiple (self);
	qc::cu_InitTriggerBounds (self);
	qc::cu_trigger_secret_setup (self);
}

// copper/cu_triggers.qc:767
void cu_skill_set (Str cu_sk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_skill_set);
	bi::cvar_set (qstr::skill, cu_sk);
	G->cu_skill_str = cu_sk;
}

// copper/cu_triggers.qc:774
void cu_target_setskill_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_setskill_use);
	qc::cu_skill_set (Str (QI (self->message.bits ())));
}

/*cu:QUAKED target_setskill (.65 .0 .65) (-8 -8 -8) (8 8 8)
Sets skill level to the value of "message". Only used on start map.

Keys:
"message"
    sets skill level
    0 = easy
    1 = normal
    2 = hard
    3 = nightmare
*/
// copper/cu_triggers.qc:804
void cu_target_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_setskill);
	self.set (&qfields::use, game::Fn (fnum::cu_target_setskill_use));
}

// copper/cu_triggers.qc:809
void cu_trigger_skill_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_skill_touch);
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	qc::cu_skill_set (self->message);
}

/*cu:QUAKED trigger_setskill (.5 .0 .5) ? ? ? TRIGGER_FIRST
Sets skill level to the value of "message". Only used on start map.

Flags:
"trigger_first" won't be touchable until triggered once by something else

Keys:
"message"
    sets skill level
    0 = easy
    1 = normal
    2 = hard
    3 = nightmare
*/
// copper/cu_triggers.qc:834
void cu_trigger_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_setskill);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_trigger_skill_touch));
}

// copper/cu_triggers.qc:844
void cu_trigger_onlyregistered_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_onlyregistered_touch);
	const Ent self = game::self ();
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if (self->cu_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::cu_attack_finished, G->time + 2.0f);
	if (bi::cvar (qstr::registered) != 0.0f)
	{
		self.set (&qfields::message, G->cu_string_null);
		G->cu_activator = G->other;
		qc::cu_SUB_UseTargets ();
		bi::remove (G->self);
		return;
	}
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		qc::centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_BODY, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
	}
}

/*cu:QUAKED trigger_onlyregistered (.5 .0 .5) ?
Only fires if playing the registered version, otherwise prints the message
*/
// copper/cu_triggers.qc:875
void cu_trigger_onlyregistered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_onlyregistered);
	qc::cu_precache_sound_safe (qstr::misc_talk_wav);
	qc::cu_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_trigger_onlyregistered_touch));
}

// copper/cu_triggers.qc:887
void cu_hurt_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_on);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::nextthink, -1.0f);
}

// copper/cu_triggers.qc:893
void cu_hurt_retouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_retouch);
	G->force_retouch = 2.0f;
}

// copper/cu_triggers.qc:898
void cu_hurt_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hurt_touch);
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		QCPP_DONE ();
		return;
	}
	if (!QI (E (G->other)->takedamage))
	{
		QCPP_DONE ();
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
		{
			return;
		}
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)8.0f);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		QCPP_DONE ();
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)2.0f) && (E (G->other)->cu_radsuit_finished > G->time))
	{
		QCPP_DONE ();
		return;
	}
	if (G->time != E (G->self)->cu_dmgtime)
	{
		if (G->time < E (G->self)->cu_attack_finished)
		{
			QCPP_DONE ();
			return;
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		t0 = E (G->other)->health;
		t0 = t0 + qc::cu_min (E (G->other)->armorvalue, E (G->other)->health / E (G->other)->armortype);
		qc::cu_T_Damage (G->other, G->self, G->self, t0 + 5.0f, 0.0f);
	}
	else
	{
		qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, 0.0f);
	}
	game::self ().set (&qfields::cu_dmgtime, G->time);
	game::self ().set (&qfields::cu_attack_finished, G->time + E (G->self)->delay);
	if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::cu_hurt_retouch));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
	}
	QCPP_DONE ();
	return;
}

/*cu:QUAKED trigger_hurt (.5 .0 .5) ? KILL BIOSUIT TRIGGER_FIRST NO_MONSTERS
any entity touching this will be hurt / to see if it still feels

Keys:
"dmg" sets damage, default is 5
"delay" frequency of damage in seconds, default 1

Flags:
"kill" always do enough damage to kill instantly
"biosuit" the biosuit protects against this trigger
"trigger_first" won't be touchable until triggered once by something else
"no_monsters" trigger will only hurt players
*/
// copper/cu_triggers.qc:976
void cu_trigger_hurt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_hurt);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_hurt_touch));
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 5.0f));
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 1.0f);
	}
}

/*cu:QUAKED trigger_hurt_box (.5 .0 .5) (-8 -8 -8) (8 8 8) KILL BIOSUIT TRIGGER_FIRST NO_MONSTERS
Any creature touching this will be damaged.
Quoth2-style edict-saving bounding box trigger: define size with 'size', and the trigger volume will be that size centered on the trigger's origin.
Resist the urge to put a tiny one of these on every light_flame.

Keys:
"dmg" sets damage, default is 5
"delay" frequency of damage in seconds, default 1. use -1 for maximum host_framerate pain spam.

Flags:
"kill" always do enough damage to kill instantly
"biosuit" the biosuit protects against this trigger
"trigger_first" won't be touchable until triggered once by something else
"no_monsters" trigger will only hurt players
*/
// copper/cu_triggers.qc:1006
void cu_trigger_hurt_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_hurt_box);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTriggerBounds (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_hurt_touch));
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 5.0f));
	self.set (&qfields::delay, qc::cu_zeroconvertdefault (self->delay, 1.0f));
	self.set (&qfields::classname, qstr::trigger_hurt);
}

// copper/cu_triggers.qc:1024
void cu_trigger_push_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push_touch);
	if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
	{
		return;
	}
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	// suck up gibs too, why not
	if (!((E (G->other)->health > 0.0f) || QCPP_SEQ (E (G->other)->cu_type, qstr::grenade) ||
	      QCPP_SEQ (E (G->other)->cu_type, qstr::gib) || QCPP_SEQ (E (G->other)->cu_type, qstr::head)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_PUSH_ADD_VEL) != 0.0f)
	{
		if (G->time != self->cu_dmgtime)
		{
			if (G->time < self->cu_attack_finished)
			{
				return;
			}
		}
		if (self->speed2 > 0.0f)
		{
			float cu_overspeed = qdot (E (G->other)->velocity, self->movedir) - self->speed2;
			if (cu_overspeed < 0.0f)
			{
				float t90 = qc::cu_min (cu_overspeed * -1.0f, self->speed);
				G->other.set (&qfields::velocity, E (G->other)->velocity + (t90 * self->movedir));
			}
		}
		else
		{
			G->other.set (&qfields::velocity, E (G->other)->velocity + (self->speed * self->movedir));
		}
		self.set (&qfields::cu_dmgtime, G->time);
		self.set (&qfields::cu_attack_finished, G->time + 0.0500000007f);
	}
	else
	{
		G->other.set (&qfields::velocity, (self->speed * self->movedir) * 10.0f);
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		if (E (G->other)->cu_nextmovesound < G->time)
		{
			G->other.set (&qfields::cu_nextmovesound, G->time + 1.5f);
			qc::sound (G->other, qk::CHAN_AUTO, self->noise, 1.0f, qk::ATTN_NORM);
		}
		if ((float)((int)self->spawnflags & (int)qk::cu_PUSH_TUNNEL) != 0.0f)
		{
			QSETV (OFS_RETURN, qc::cu_BoundsCenter (self));
			glm::vec3 cu_suck = QV (OFS_RETURN) - E (G->other)->origin;
			cu_suck = cu_suck - (self->movedir * qdot (cu_suck, self->movedir));
			G->other.set (&qfields::velocity, E (G->other)->velocity + ((cu_suck * self->speed) * 0.100000001f));
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::PUSH_ONCE) != 0.0f)
	{
		qc::cu_SUB_Remove (self);
	}
}

// copper/cu_triggers.qc:1082
void cu_trigger_push_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push_find);
	int cu_n = bi::find (G->world, fld::targetname, self->target).ofs ();
	if (!cu_n)
	{
		return;
	}
	glm::vec3 v0 = E (cu_n)->origin;
	self.set (&qfields::movedir, qbi::normalize (v0 - qc::cu_BoundsCenter (self)));
}

/*cu:QUAKED trigger_push (.5 .0 .5) ? PUSH_ONCE ADD_VEL TRIGGER_FIRST TUNNEL
Pushes the player, grenades, and gibs.

Flags:
"push_once" removes itself after firing
"trigger_first" won't be touchable until triggered once by something else
"add_vel" add to the player's velocity rather than overriding it (player can still move around and push against the current)
"tunnel" suck players towards the center of the brush in the direction of travel to avoid getting hung up on corners

Keys:
"angle" direction of push (-2 is down, -1 up)
"angles" specify a more exact direction (pitch yaw roll, positive pitch is down)
"speed" speed of push (default: 1000)
"speed2" in ADD_VEL
"noise" replace default wind blow sound
*/
// copper/cu_triggers.qc:1126
void cu_trigger_push (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_push);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (qveq (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	qc::cu_InitTrigger (self);
	if (QCPP_SEQ (self->noise, G->cu_string_null))
	{
		self.set (&qfields::noise, qstr::ambience_windfly_wav);
	}
	qc::cu_precache_sound_safe (self->noise);
	self.set (&qfields::touch, game::Fn (fnum::cu_trigger_push_touch));
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 1000.0f);
	}
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		self.set (&qfields::think, game::Fn (fnum::cu_trigger_push_find));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// copper/cu_triggers.qc:1156
void cu_trigger_monsterjump_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_touch);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// if ( (other.flags & (cu_FL_MONSTER | cu_FL_FLY | cu_FL_SWIM)) != cu_FL_MONSTER )
	if ((float)((int)E (G->other)->flags & (int)35.0f) != qk::FL_MONSTER)
	{
		return;
	}
	if (G->time != self->cu_dmgtime)
	{
		if (G->time < self->cu_attack_finished)
		{
			return;
		}
	}
	// always allow this class/tname
	if (QCPP_SEQ (self->wad, G->cu_string_null) ||
	    (QCPP_SNE (E (G->other)->classname, self->wad.id ()) && QCPP_SNE (E (G->other)->targetname, self->wad)))
	{
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_NOLARGE) && (E (G->other)->maxs.x >= 24.0f))
		{
			return;
		}
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_NOSMALL) && (E (G->other)->maxs.x < 24.0f))
		{
			return;
		}
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_MELEES) &&
		    !(float)((int)E (G->other)->cu_customflags & (int)qk::cu_CFL_MELEEONLY))
		{
			return;
		}
		if (QI (QCPP_SNE (self->map, G->cu_string_null)))
		{
			// always exclude this class/tname
			if (QCPP_SEQ (self->map, E (G->other)->classname.id ()) || QCPP_SEQ (self->map, E (G->other)->targetname))
			{
				return;
			}
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ONLYBELOW) != 0.0f)
	{
		if (!E (G->other)->enemy)
		{
			return;
		}
		if (E (E (G->other)->enemy)->absmin.z > (E (G->other)->absmin.z - 16.0f))
		{
			return;
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ONLYFRONT) != 0.0f)
	{
		if (!E (G->other)->enemy)
		{
			return;
		}
		glm::vec3 cu_dir = E (E (G->other)->enemy)->origin - E (G->other)->origin;
		cu_dir.z = 0.0f;
		cu_dir = qbi::normalize (cu_dir);
		if (qdot (cu_dir, self->movedir) < self->distance)
		{
			return;
		}
	}
	if (self->wait == -1.0f)
	{
		qc::cu_SUB_RemoveSoon (self);
	}
	else
	{
		self.set (&qfields::cu_dmgtime, G->time);
		self.set (&qfields::cu_attack_finished, G->time + self->wait);
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ADDVEL) != 0.0f)
	{
		QSETF (G->other, fld::velocity, 803318, E (G->other)->velocity.x + (self->movedir.x * self->speed));
		QSETF (G->other, fld::velocity_y, 803325, E (G->other)->velocity.y + (self->movedir.y * self->speed));
	}
	else
	{
		QSETF (G->other, fld::velocity, 803331, self->movedir.x * self->speed);
		QSETF (G->other, fld::velocity_y, 803336, self->movedir.y * self->speed);
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND)))
	{
		if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_MJUMP_ADDVEL) != 0.0f)
		{
			QSETF (G->other, fld::velocity_z, 803348, E (G->other)->velocity.z + self->height);
		}
		else
		{
			return;
		}
	}
	float t90 = qc::cu_not (E (G->other)->flags, qk::FL_ONGROUND);
	G->other.set (&qfields::flags, t90);
	QSETF (G->other, fld::velocity_z, 803358, self->height);
}

// copper/cu_triggers.qc:1232
void cu_trigger_monsterjump_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_init);
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 200.0f));
	self.set (&qfields::height, qc::cu_zeroconvertdefault (self->height, 200.0f));
	if (!QI (self->distance))
	{
		self.set (&qfields::distance, 0.5f);
	}
	if (qveq (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_trigger_monsterjump_touch));
}

/*cu:QUAKED trigger_monsterjump (.5 .0 .5) ? NO_LARGE NO_SMALL TRIGGER_FIRST ONLY_MELEES ONLY_FRONT ONLY_BELOW ADD_VEL
Monsters that touch this will 'jump' in the direction of the trigger's angle, if they meet its conditions.

Flags:
NO_LARGE only monsters with 32x32 bounds
NO_SMALL only monsters with 64x64 bounds
TRIGGER_FIRST won't be touchable until triggered once by something else
ONLY_MELEES only monsters with no ranged attack (dogs/fiends/spawns)
ONLY_FRONT will only trigger if monster's enemy is in front of the monster relative to jump angle
ONLY_BELOW will only trigger if monster's enemy is below the monster
ADD_VEL add velocity to monster rather than setting it

Keys:
"angle" angle towards the monster jumps
"height" the speed thrown upwards (default: 200)
"speed" the speed thrown forward (default: 200)
"target"  entity to trigger
"targetname"  entity name
"include" allow this classname of monster, or monsters with this targetname, no matter what
"exclude" exclude this classname of monster, or monsters with this targetname, no matter what
"wait" don't allow a jump touch more often than this many seconds (-1 for once only)
"distance" width of cone (in degrees) that counts as 'in front' if ONLY_FRONT checked
*/
// copper/cu_triggers.qc:1289
void cu_trigger_monsterjump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_trigger_monsterjump_init (self);
	qc::cu_InitTrigger (self);
}

/*cu:QUAKED trigger_monsterjump_box (.5 .0 .5) (-8 -8 -8) (8 8 8) NO_LARGE NO_SMALL TRIGGER_FIRST ONLY_MELEES ONLY_FRONT ONLY_BELOW ADD_VEL
Monsters that touch this will 'jump' in the direction of the trigger's angle, if they meet its conditions.

Quoth2-style edict-saving bounding box trigger: define bounds size with 'size' - trigger volume will be centered on the trigger's origin.

Flags:
NO_LARGE only monsters with 32x32 bounds
NO_SMALL only monsters with 64x64 bounds
TRIGGER_FIRST won't be touchable until triggered once by something else
ONLY_MELEES only monsters with no ranged attack (dogs/fiends/spawns)
ONLY_FRONT will only trigger if monster's enemy is in front of the monster relative to jump angle
ONLY_BELOW will only trigger if monster's enemy is below the monster
ADD_VEL add velocity to monster rather than setting it

Keys:
"angle" angle towards the monster jumps
"height" the speed thrown upwards (default: 200)
"speed" the speed thrown forward (default: 200)
"target"  entity to trigger
"targetname"  entity name
"include" allow this classname of monster, or monsters with this targetname, no matter what
"exclude" exclude this classname of monster, or monsters with this targetname, no matter what
*/
// copper/cu_triggers.qc:1329
void cu_trigger_monsterjump_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_monsterjump_box);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_trigger_monsterjump_init (self);
	qc::cu_InitTriggerBounds (self);
	self.set (&qfields::classname, qstr::trigger_monsterjump);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_hurt_touch ()
{
	qc::cu_hurt_touch ();
}
} // namespace qct
